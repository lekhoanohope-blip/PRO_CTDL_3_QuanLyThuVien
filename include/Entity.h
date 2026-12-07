#ifndef LIBRARY_ENTITY_H
#define LIBRARY_ENTITY_H

#include <string>

/// Lop co so truu tuong cho moi thuc the luu tru trong file .txt
/// (Admin, Book, Reader, Loan). Cung cap giao dien da hinh chung.
class Entity {
public:
    Entity() = default;
    Entity(const Entity&) = default;
    Entity& operator=(const Entity&) = default;
    Entity(Entity&&) = default;
    Entity& operator=(Entity&&) = default;

    /// Huy ao de giai phong dung qua con tro lop co so.
    virtual ~Entity() = default;

    /// Chuyen doi tuong thanh 1 dong du lieu (cac truong phan cach bang '|').
    virtual std::string serialize() const = 0;

    /// Ten loai thuc the (dung khi hien thi / ghi log).
    virtual std::string getEntityType() const = 0;
};

#endif  // LIBRARY_ENTITY_H
