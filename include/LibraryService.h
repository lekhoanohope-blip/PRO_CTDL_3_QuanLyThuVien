#ifndef LIBRARY_LIBRARY_SERVICE_H
#define LIBRARY_LIBRARY_SERVICE_H

#include <string>
#include <vector>

#include "Models.h"
#include "Repository.h"

/// So ngay duoc muon sach: ngay phai tra = ngay muon + 7.
constexpr int LOAN_DURATION_DAYS = 7;

/// Ten 4 file du lieu trong thu muc data/.
const char* const ADMIN_FILE_NAME = "Admin.txt";
const char* const BOOK_FILE_NAME = "Sach.txt";
const char* const READER_FILE_NAME = "BanDoc.txt";
const char* const LOAN_FILE_NAME = "PhieuMuon.txt";

/// Lop nghiep vu loi cua he thong quan li thu vien.
/// Khong dung cin/cout: moi ket qua tra ve qua ServiceResult de kiem thu tu dong.
class LibraryService {
public:
    /// dataDirectory: thu muc chua 4 file .txt (vd: "data").
    explicit LibraryService(const std::string& dataDirectory);

    /// Nap 4 file du lieu. That bai neu khong doc duoc Admin.txt.
    /// Sach.txt / BanDoc.txt / PhieuMuon.txt neu chua co se duoc tao rong.
    ServiceResult loadAll();

    // ---------------- Dang nhap ----------------

    /// Kiem tra cap (user, password) co ton tai trong Admin.txt.
    bool authenticate(const std::string& user, const std::string& password) const;

    // ---------------- Quan li sach ----------------

    std::vector<const Book*> getAllBooks() const;
    bool bookExists(const std::string& maSach) const;
    /// Tim chinh xac theo ma sach - O(log n) qua std::map.
    const Book* findBookByCode(const std::string& maSach) const;
    /// Tim theo ten sach (chuoi con, khong phan biet hoa/thuong).
    std::vector<const Book*> searchBooksByTitle(const std::string& keyword) const;
    /// Tim theo tac gia (chuoi con, khong phan biet hoa/thuong).
    std::vector<const Book*> searchBooksByAuthor(const std::string& keyword) const;
    /// Them sach moi (tinh trang = 0), ghi noi vao cuoi Sach.txt.
    ServiceResult addBook(const Book& book);
    /// Xoa sach co tinh trang = 0, ghi de toan bo Sach.txt.
    ServiceResult removeBook(const std::string& maSach);

    // ---------------- Quan li ban doc ----------------

    std::vector<const Reader*> getAllReaders() const;
    bool readerExists(const std::string& maBanDoc) const;
    const Reader* findReaderByCode(const std::string& maBanDoc) const;
    /// Them ban doc moi, ghi noi vao cuoi BanDoc.txt.
    ServiceResult addReader(const Reader& reader);

    // ---------------- Quan li phieu muon ----------------

    std::vector<const Loan*> getAllLoans() const;
    const Loan* findLoanByNumber(int soPhieuMuon) const;
    /// So phieu muon tiep theo = so phieu lon nhat hien co + 1 (bat dau tu 1).
    int getNextLoanNumber() const;
    /// Lap phieu muon moi; cap nhat dong bo Sach.txt va PhieuMuon.txt (rollback neu loi ghi file).
    /// outSoPhieuMuon: so phieu vua tao khi thanh cong.
    ServiceResult borrowBook(const std::string& maSach, const std::string& maBanDoc,
                             int& outSoPhieuMuon);
    /// Tra sach theo so phieu; cap nhat dong bo 2 file (rollback neu loi ghi file).
    ServiceResult returnBook(int soPhieuMuon);

    /// Duong dan day du toi file du lieu.
    std::string getFilePath(const std::string& fileName) const;

private:
    /// Kiem tra rang buoc mien gia tri cua sach truoc khi them.
    ServiceResult validateNewBook(const Book& book) const;
    /// Ghi dong bo Sach.txt va PhieuMuon.txt.
    bool saveBooksAndLoans() const;

    std::string m_dataDirectory;
    Repository<Admin, std::string> m_admins;
    Repository<Book, std::string> m_books;
    Repository<Reader, std::string> m_readers;
    Repository<Loan, int> m_loans;
};

#endif  // LIBRARY_LIBRARY_SERVICE_H
