#include "Models.h"

#include <vector>

#include "Validation.h"

using namespace std;

namespace {

constexpr size_t ADMIN_FIELD_COUNT = 2;
constexpr size_t BOOK_FIELD_COUNT = 9;
constexpr size_t READER_FIELD_COUNT = 3;
constexpr size_t LOAN_FIELD_COUNT = 6;

constexpr int MIN_STATUS_VALUE = 0;
constexpr int MAX_LOAN_NUMBER = 1000000000;

/// Noi cac truong thanh 1 dong, phan cach bang FIELD_DELIMITER.
string joinFields(const vector<string>& fields) {
    string line;
    for (size_t index = 0; index < fields.size(); ++index) {
        if (index > 0) {
            line += FIELD_DELIMITER;
        }
        line += fields[index];
    }
    return line;
}

/// Tach dong va trim tung truong; tra ve false neu so truong sai.
bool splitAndTrim(const string& line, size_t expectedCount, vector<string>& outFields) {
    outFields = Validation::splitLine(Validation::removeCarriageReturn(line), FIELD_DELIMITER);
    if (outFields.size() != expectedCount) {
        return false;
    }
    for (string& field : outFields) {
        field = Validation::trim(field);
    }
    return true;
}

}  // namespace

// ============================================================================
// Admin
// ============================================================================

Admin::Admin() = default;

Admin::Admin(const string& user, const string& password) : m_user(user), m_password(password) {}

const string& Admin::getKey() const {
    return m_user;
}

const string& Admin::getUser() const {
    return m_user;
}

bool Admin::checkPassword(const string& password) const {
    return m_password == password;
}

string Admin::serialize() const {
    return joinFields({m_user, m_password});
}

string Admin::getEntityType() const {
    return "Admin";
}

bool Admin::fromFileLine(const string& line, Admin& outAdmin) {
    enum AdminField { USER_NAME, PASSWORD };

    vector<string> fields;
    if (!splitAndTrim(line, ADMIN_FIELD_COUNT, fields)) {
        return false;
    }
    if (fields[USER_NAME].empty() || fields[PASSWORD].empty()) {
        return false;
    }
    outAdmin = Admin(fields[USER_NAME], fields[PASSWORD]);
    return true;
}

// ============================================================================
// Book
// ============================================================================

Book::Book()
    : m_giaBan(MIN_BOOK_PRICE),
      m_namPhatHanh(MIN_PUBLISH_YEAR),
      m_soTrang(MIN_PAGE_COUNT),
      m_ngayNhapKho(),
      m_tinhTrang(BOOK_STATUS_AVAILABLE) {}

Book::Book(const string& maSach, const string& tenSach, const string& tacGia,
           const string& nhaXuatBan, long long giaBan, int namPhatHanh, int soTrang,
           const Date& ngayNhapKho, int tinhTrang)
    : m_maSach(maSach),
      m_tenSach(tenSach),
      m_tacGia(tacGia),
      m_nhaXuatBan(nhaXuatBan),
      m_giaBan(giaBan),
      m_namPhatHanh(namPhatHanh),
      m_soTrang(soTrang),
      m_ngayNhapKho(ngayNhapKho),
      m_tinhTrang(tinhTrang) {}

const string& Book::getKey() const {
    return m_maSach;
}

const string& Book::getMaSach() const {
    return m_maSach;
}

const string& Book::getTenSach() const {
    return m_tenSach;
}

const string& Book::getTacGia() const {
    return m_tacGia;
}

const string& Book::getNhaXuatBan() const {
    return m_nhaXuatBan;
}

long long Book::getGiaBan() const {
    return m_giaBan;
}

int Book::getNamPhatHanh() const {
    return m_namPhatHanh;
}

int Book::getSoTrang() const {
    return m_soTrang;
}

const Date& Book::getNgayNhapKho() const {
    return m_ngayNhapKho;
}

int Book::getTinhTrang() const {
    return m_tinhTrang;
}

bool Book::isAvailable() const {
    return m_tinhTrang == BOOK_STATUS_AVAILABLE;
}

bool Book::setTinhTrang(int tinhTrang) {
    if (tinhTrang < MIN_STATUS_VALUE) {
        return false;
    }
    m_tinhTrang = tinhTrang;
    return true;
}

string Book::serialize() const {
    return joinFields({m_maSach, m_tenSach, m_tacGia, m_nhaXuatBan, to_string(m_giaBan),
                       to_string(m_namPhatHanh), to_string(m_soTrang), m_ngayNhapKho.toString(),
                       to_string(m_tinhTrang)});
}

string Book::getEntityType() const {
    return "Sach";
}

bool Book::fromFileLine(const string& line, Book& outBook) {
    enum BookField { MA, TEN, TAC_GIA, NXB, GIA, NAM, SO_TRANG, NGAY_NHAP, TINH_TRANG };

    vector<string> fields;
    if (!splitAndTrim(line, BOOK_FIELD_COUNT, fields)) {
        return false;
    }
    if (fields[MA].empty() || fields[TEN].empty() || fields[TAC_GIA].empty() ||
        fields[NXB].empty()) {
        return false;
    }

    long long giaBan = 0;
    int namPhatHanh = 0;
    int soTrang = 0;
    int tinhTrang = 0;
    Date ngayNhapKho;
    if (!parseNumberInRange<long long>(fields[GIA], MIN_BOOK_PRICE, MAX_BOOK_PRICE, giaBan) ||
        !parseNumberInRange<int>(fields[NAM], MIN_PUBLISH_YEAR, MAX_VALID_YEAR, namPhatHanh) ||
        !parseNumberInRange<int>(fields[SO_TRANG], MIN_PAGE_COUNT, MAX_PAGE_COUNT, soTrang) ||
        !parseNumberInRange<int>(fields[TINH_TRANG], MIN_STATUS_VALUE, MAX_LOAN_NUMBER,
                                 tinhTrang) ||
        !Date::fromString(fields[NGAY_NHAP], ngayNhapKho)) {
        return false;
    }

    outBook = Book(fields[MA], fields[TEN], fields[TAC_GIA], fields[NXB], giaBan, namPhatHanh,
                   soTrang, ngayNhapKho, tinhTrang);
    return true;
}

// ============================================================================
// Reader
// ============================================================================

Reader::Reader() = default;

Reader::Reader(const string& maBanDoc, const string& hoTen, const Date& ngayDangKy)
    : m_maBanDoc(maBanDoc), m_hoTen(hoTen), m_ngayDangKy(ngayDangKy) {}

const string& Reader::getKey() const {
    return m_maBanDoc;
}

const string& Reader::getMaBanDoc() const {
    return m_maBanDoc;
}

const string& Reader::getHoTen() const {
    return m_hoTen;
}

const Date& Reader::getNgayDangKy() const {
    return m_ngayDangKy;
}

string Reader::serialize() const {
    return joinFields({m_maBanDoc, m_hoTen, m_ngayDangKy.toString()});
}

string Reader::getEntityType() const {
    return "BanDoc";
}

bool Reader::fromFileLine(const string& line, Reader& outReader) {
    enum ReaderField { MA, HO_TEN, NGAY_DANG_KY };

    vector<string> fields;
    if (!splitAndTrim(line, READER_FIELD_COUNT, fields)) {
        return false;
    }
    Date ngayDangKy;
    if (fields[MA].empty() || fields[HO_TEN].empty() ||
        !Date::fromString(fields[NGAY_DANG_KY], ngayDangKy)) {
        return false;
    }
    outReader = Reader(fields[MA], fields[HO_TEN], ngayDangKy);
    return true;
}

// ============================================================================
// Loan
// ============================================================================

Loan::Loan()
    : m_soPhieuMuon(FIRST_LOAN_NUMBER),
      m_ngayMuon(),
      m_ngayPhaiTra(),
      m_tinhTrang(LOAN_STATUS_BORROWING) {}

Loan::Loan(int soPhieuMuon, const string& maBanDoc, const string& maSach, const Date& ngayMuon,
           const Date& ngayPhaiTra, int tinhTrang)
    : m_soPhieuMuon(soPhieuMuon),
      m_maBanDoc(maBanDoc),
      m_maSach(maSach),
      m_ngayMuon(ngayMuon),
      m_ngayPhaiTra(ngayPhaiTra),
      m_tinhTrang(tinhTrang) {}

int Loan::getKey() const {
    return m_soPhieuMuon;
}

int Loan::getSoPhieuMuon() const {
    return m_soPhieuMuon;
}

const string& Loan::getMaBanDoc() const {
    return m_maBanDoc;
}

const string& Loan::getMaSach() const {
    return m_maSach;
}

const Date& Loan::getNgayMuon() const {
    return m_ngayMuon;
}

const Date& Loan::getNgayPhaiTra() const {
    return m_ngayPhaiTra;
}

int Loan::getTinhTrang() const {
    return m_tinhTrang;
}

bool Loan::isBorrowing() const {
    return m_tinhTrang != LOAN_STATUS_RETURNED;
}

bool Loan::setTinhTrang(int tinhTrang) {
    if (tinhTrang != LOAN_STATUS_RETURNED && tinhTrang != LOAN_STATUS_BORROWING) {
        return false;
    }
    m_tinhTrang = tinhTrang;
    return true;
}

string Loan::serialize() const {
    return joinFields({to_string(m_soPhieuMuon), m_maBanDoc, m_maSach, m_ngayMuon.toString(),
                       m_ngayPhaiTra.toString(), to_string(m_tinhTrang)});
}

string Loan::getEntityType() const {
    return "PhieuMuon";
}

bool Loan::fromFileLine(const string& line, Loan& outLoan) {
    enum LoanField { SO_PHIEU, MA_BAN_DOC, MA_SACH, NGAY_MUON, NGAY_PHAI_TRA, TINH_TRANG };

    vector<string> fields;
    if (!splitAndTrim(line, LOAN_FIELD_COUNT, fields)) {
        return false;
    }
    int soPhieuMuon = 0;
    int tinhTrang = 0;
    Date ngayMuon;
    Date ngayPhaiTra;
    if (fields[MA_BAN_DOC].empty() || fields[MA_SACH].empty() ||
        !parseNumberInRange<int>(fields[SO_PHIEU], FIRST_LOAN_NUMBER, MAX_LOAN_NUMBER,
                                 soPhieuMuon) ||
        !parseNumberInRange<int>(fields[TINH_TRANG], LOAN_STATUS_RETURNED, LOAN_STATUS_BORROWING,
                                 tinhTrang) ||
        !Date::fromString(fields[NGAY_MUON], ngayMuon) ||
        !Date::fromString(fields[NGAY_PHAI_TRA], ngayPhaiTra) || ngayPhaiTra < ngayMuon) {
        return false;
    }
    outLoan = Loan(soPhieuMuon, fields[MA_BAN_DOC], fields[MA_SACH], ngayMuon, ngayPhaiTra,
                   tinhTrang);
    return true;
}

// ============================================================================
// ServiceResult
// ============================================================================

ServiceResult::ServiceResult(bool isOk, const string& message)
    : m_isSuccess(isOk), m_message(message) {}

ServiceResult ServiceResult::success(const string& message) {
    return ServiceResult(true, message);
}

ServiceResult ServiceResult::failure(const string& message) {
    return ServiceResult(false, message);
}

bool ServiceResult::isSuccess() const {
    return m_isSuccess;
}

const string& ServiceResult::getMessage() const {
    return m_message;
}
