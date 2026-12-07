#ifndef LIBRARY_REPOSITORY_H
#define LIBRARY_REPOSITORY_H

#include <cstddef>
#include <fstream>
#include <list>
#include <map>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "Entity.h"
#include "Validation.h"

/// Class Template: kho luu tru tong quat dung chung cho moi thuc the (Admin, Book, Reader, Loan).
///
/// Ket hop 2 cau truc du lieu:
///  - std::list<T>: danh sach lien ket kep, giu dung thu tu ban ghi nhu trong file,
///    xoa O(1) ma khong lam mat hieu luc cac iterator con lai.
///  - std::map<KeyType, iterator>: cay tim kiem can bang (Red-Black Tree),
///    tra cuu theo khoa chinh O(log n) va dam bao khoa duy nhat.
///
/// Yeu cau voi T: ke thua Entity, co ham getKey(), serialize() va
/// static bool fromFileLine(const std::string&, T&).
template <typename T, typename KeyType>
class Repository {
    static_assert(std::is_base_of<Entity, T>::value, "T phai ke thua lop Entity");

public:
    Repository() = default;

    /// Sao chep: copy danh sach roi xay dung lai chi muc (iterator cu khong dung duoc).
    Repository(const Repository& other) : m_items(other.m_items) {
        rebuildIndex();
    }

    Repository& operator=(const Repository& other) {
        if (this != &other) {
            m_items = other.m_items;
            rebuildIndex();
        }
        return *this;
    }

    Repository(Repository&& other) : m_items(std::move(other.m_items)) {
        rebuildIndex();
        other.clear();
    }

    Repository& operator=(Repository&& other) {
        if (this != &other) {
            m_items = std::move(other.m_items);
            rebuildIndex();
            other.clear();
        }
        return *this;
    }

    ~Repository() = default;

    /// Them phan tu moi. Tra ve false neu khoa da ton tai.
    bool add(const T& item) {
        const KeyType key = item.getKey();
        if (exists(key)) {
            return false;
        }
        m_items.push_back(item);
        typename std::list<T>::iterator last = m_items.end();
        --last;
        m_index[key] = last;
        return true;
    }

    /// Kiem tra khoa co ton tai - O(log n).
    bool exists(const KeyType& key) const {
        return m_index.find(key) != m_index.end();
    }

    /// Tim phan tu theo khoa (chi doc). Tra ve nullptr neu khong co.
    const T* findByKey(const KeyType& key) const {
        const typename IndexMap::const_iterator found = m_index.find(key);
        return found == m_index.end() ? nullptr : &(*found->second);
    }

    /// Tim phan tu theo khoa (cho phep sua thuoc tinh khong phai khoa).
    T* findByKey(const KeyType& key) {
        const typename IndexMap::iterator found = m_index.find(key);
        return found == m_index.end() ? nullptr : &(*found->second);
    }

    /// Xoa phan tu theo khoa - tim O(log n), xoa khoi list O(1).
    bool removeByKey(const KeyType& key) {
        const typename IndexMap::iterator found = m_index.find(key);
        if (found == m_index.end()) {
            return false;
        }
        m_items.erase(found->second);
        m_index.erase(found);
        return true;
    }

    /// Member function template: loc cac phan tu thoa man dieu kien predicate.
    template <typename Predicate>
    std::vector<const T*> findWhere(Predicate predicate) const {
        std::vector<const T*> results;
        for (const T& item : m_items) {
            if (predicate(item)) {
                results.push_back(&item);
            }
        }
        return results;
    }

    /// Lay toan bo phan tu theo dung thu tu luu tru.
    std::vector<const T*> getAll() const {
        std::vector<const T*> results;
        for (const T& item : m_items) {
            results.push_back(&item);
        }
        return results;
    }

    std::size_t size() const {
        return m_items.size();
    }

    bool empty() const {
        return m_items.empty();
    }

    void clear() {
        m_items.clear();
        m_index.clear();
    }

    /// Doc toan bo file vao kho (xoa du lieu cu). Bo qua dong trong, xu ly CRLF/LF.
    /// skippedLines: so dong sai dinh dang hoac trung khoa bi bo qua.
    /// Tra ve false neu khong mo duoc file.
    bool loadFromFile(const std::string& filePath, std::size_t& skippedLines) {
        skippedLines = 0;
        std::ifstream input(filePath.c_str());
        if (!input.is_open()) {
            return false;
        }
        clear();
        std::string line;
        while (std::getline(input, line)) {
            line = Validation::removeCarriageReturn(line);
            if (Validation::isBlank(line)) {
                continue;
            }
            T item;
            if (!T::fromFileLine(line, item) || !add(item)) {
                ++skippedLines;
            }
        }
        return true;
    }

    /// Ghi de (overwrite) toan bo kho ra file.
    bool saveAllToFile(const std::string& filePath) const {
        std::ofstream output(filePath.c_str(), std::ios::out | std::ios::trunc);
        if (!output.is_open()) {
            return false;
        }
        for (const T& item : m_items) {
            const Entity& entity = item;  // goi da hinh qua lop co so
            output << entity.serialize() << '\n';
        }
        output.flush();
        return output.good();
    }

    /// Ghi noi (append) 1 phan tu vao cuoi file.
    /// Neu file khong rong va chua ket thuc bang '\n' thi tu them '\n' truoc.
    bool appendToFile(const std::string& filePath, const T& item) const {
        bool needsNewLine = false;
        {
            std::ifstream input(filePath.c_str(), std::ios::in | std::ios::binary);
            if (input.is_open()) {
                input.seekg(0, std::ios::end);
                const std::streamoff fileSize = input.tellg();
                if (fileSize > 0) {
                    input.seekg(fileSize - 1, std::ios::beg);
                    char lastCharacter = '\0';
                    input.get(lastCharacter);
                    needsNewLine = (lastCharacter != '\n');
                }
            }
        }

        std::ofstream output(filePath.c_str(), std::ios::out | std::ios::app);
        if (!output.is_open()) {
            return false;
        }
        if (needsNewLine) {
            output << '\n';
        }
        const Entity& entity = item;
        output << entity.serialize() << '\n';
        output.flush();
        return output.good();
    }

private:
    typedef std::map<KeyType, typename std::list<T>::iterator> IndexMap;

    /// Xay dung lai chi muc map tu danh sach list.
    void rebuildIndex() {
        m_index.clear();
        for (typename std::list<T>::iterator it = m_items.begin(); it != m_items.end(); ++it) {
            m_index[it->getKey()] = it;
        }
    }

    std::list<T> m_items;
    IndexMap m_index;
};

#endif  // LIBRARY_REPOSITORY_H
