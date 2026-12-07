#ifndef LIBRARY_MODELS_H
#define LIBRARY_MODELS_H

#include <string>

#include "Date.h"
#include "Entity.h"

/// Tinh trang sach: 0 = san sang (moi them / da tra).
constexpr int BOOK_STATUS_AVAILABLE = 0;
/// Tinh trang phieu muon.
constexpr int LOAN_STATUS_RETURNED = 0;
constexpr int LOAN_STATUS_BORROWING = 1;
/// So phieu muon dau tien.
constexpr int FIRST_LOAN_NUMBER = 1;
/// Rang buoc mien gia tri cua sach.
constexpr long long MIN_BOOK_PRICE = 1;
constexpr long long MAX_BOOK_PRICE = 1000000000LL;
constexpr int MIN_PUBLISH_YEAR = 1000;
constexpr int MIN_PAGE_COUNT = 1;
constexpr int MAX_PAGE_COUNT = 100000;

// ============================================================================
// Admin
// ============================================================================

/// Tai khoan nhan vien quan li thu vien (Admin.txt: user|password).
class Admin : public Entity {
public:
    Admin();
    Admin(const std::string& user, const std::string& password);

    const std::string& getKey() const;
    const std::string& getUser() const;
    /// Kiem tra mat khau co khop hay khong.
    bool checkPassword(const std::string& password) const;

    std::string serialize() const override;
    std::string getEntityType() const override;

    /// Doc 1 dong file Admin.txt. Tra ve false neu dong khong hop le.
    static bool fromFileLine(const std::string& line, Admin& outAdmin);

private:
    std::string m_user;
    std::string m_password;
};

// ============================================================================
// Book
// ============================================================================

/// Thong tin mot cuon sach (Sach.txt).
class Book : public Entity {
public:
    Book();
    Book(const std::string& maSach, const std::string& tenSach, const std::string& tacGia,
         const std::string& nhaXuatBan, long long giaBan, int namPhatHanh, int soTrang,
         const Date& ngayNhapKho, int tinhTrang);

    const std::string& getKey() const;
    const std::string& getMaSach() const;
    const std::string& getTenSach() const;
    const std::string& getTacGia() const;
    const std::string& getNhaXuatBan() const;
    long long getGiaBan() const;
    int getNamPhatHanh() const;
    int getSoTrang() const;
    const Date& getNgayNhapKho() const;
    int getTinhTrang() const;
    /// Sach dang san sang cho muon (tinh trang = 0).
    bool isAvailable() const;

    /// Cap nhat tinh trang (0 hoac so phieu muon > 0). Tra ve false neu am.
    bool setTinhTrang(int tinhTrang);

    std::string serialize() const override;
    std::string getEntityType() const override;

    /// Doc 1 dong file Sach.txt va kiem tra rang buoc mien gia tri.
    static bool fromFileLine(const std::string& line, Book& outBook);

private:
    std::string m_maSach;
    std::string m_tenSach;
    std::string m_tacGia;
    std::string m_nhaXuatBan;
    long long m_giaBan;
    int m_namPhatHanh;
    int m_soTrang;
    Date m_ngayNhapKho;
    int m_tinhTrang;
};

// ============================================================================
// Reader
// ============================================================================

/// Thong tin ban doc (BanDoc.txt).
class Reader : public Entity {
public:
    Reader();
    Reader(const std::string& maBanDoc, const std::string& hoTen, const Date& ngayDangKy);

    const std::string& getKey() const;
    const std::string& getMaBanDoc() const;
    const std::string& getHoTen() const;
    const Date& getNgayDangKy() const;

    std::string serialize() const override;
    std::string getEntityType() const override;

    /// Doc 1 dong file BanDoc.txt.
    static bool fromFileLine(const std::string& line, Reader& outReader);

private:
    std::string m_maBanDoc;
    std::string m_hoTen;
    Date m_ngayDangKy;
};

// ============================================================================
// Loan
// ============================================================================

/// Phieu muon sach (PhieuMuon.txt).
class Loan : public Entity {
public:
    Loan();
    Loan(int soPhieuMuon, const std::string& maBanDoc, const std::string& maSach,
         const Date& ngayMuon, const Date& ngayPhaiTra, int tinhTrang);

    int getKey() const;
    int getSoPhieuMuon() const;
    const std::string& getMaBanDoc() const;
    const std::string& getMaSach() const;
    const Date& getNgayMuon() const;
    const Date& getNgayPhaiTra() const;
    int getTinhTrang() const;
    /// Phieu dang muon (tinh trang = 1).
    bool isBorrowing() const;

    /// Cap nhat tinh trang phieu (chi nhan 0 hoac 1).
    bool setTinhTrang(int tinhTrang);

    std::string serialize() const override;
    std::string getEntityType() const override;

    /// Doc 1 dong file PhieuMuon.txt.
    static bool fromFileLine(const std::string& line, Loan& outLoan);

private:
    int m_soPhieuMuon;
    std::string m_maBanDoc;
    std::string m_maSach;
    Date m_ngayMuon;
    Date m_ngayPhaiTra;
    int m_tinhTrang;
};

// ============================================================================
// ServiceResult
// ============================================================================

/// Ket qua tra ve cua mot nghiep vu: thanh cong/that bai kem thong bao.
class ServiceResult {
public:
    /// Tao ket qua thanh cong.
    static ServiceResult success(const std::string& message);
    /// Tao ket qua that bai.
    static ServiceResult failure(const std::string& message);

    bool isSuccess() const;
    const std::string& getMessage() const;

private:
    ServiceResult(bool isOk, const std::string& message);

    bool m_isSuccess;
    std::string m_message;
};

#endif  // LIBRARY_MODELS_H
