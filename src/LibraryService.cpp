#include "LibraryService.h"

#include <fstream>

#include "Validation.h"

using namespace std;

namespace {

const string PATH_SEPARATOR = "/";

/// Tao file rong neu file chua ton tai (de cac lan ghi sau khong loi).
bool ensureFileExists(const string& filePath) {
    ifstream check(filePath.c_str());
    if (check.is_open()) {
        return true;
    }
    ofstream create(filePath.c_str());
    return create.is_open();
}

}  // namespace

LibraryService::LibraryService(const string& dataDirectory) : m_dataDirectory(dataDirectory) {}

string LibraryService::getFilePath(const string& fileName) const {
    if (m_dataDirectory.empty()) {
        return fileName;
    }
    return m_dataDirectory + PATH_SEPARATOR + fileName;
}

ServiceResult LibraryService::loadAll() {
    size_t skippedAdmins = 0;
    if (!m_admins.loadFromFile(getFilePath(ADMIN_FILE_NAME), skippedAdmins)) {
        return ServiceResult::failure("Khong doc duoc file " + getFilePath(ADMIN_FILE_NAME));
    }
    if (m_admins.empty()) {
        return ServiceResult::failure("File Admin.txt khong co tai khoan hop le nao");
    }

    const string bookPath = getFilePath(BOOK_FILE_NAME);
    const string readerPath = getFilePath(READER_FILE_NAME);
    const string loanPath = getFilePath(LOAN_FILE_NAME);
    if (!ensureFileExists(bookPath) || !ensureFileExists(readerPath) ||
        !ensureFileExists(loanPath)) {
        return ServiceResult::failure("Khong tao duoc file du lieu trong thu muc " +
                                      m_dataDirectory);
    }

    size_t skippedBooks = 0;
    size_t skippedReaders = 0;
    size_t skippedLoans = 0;
    if (!m_books.loadFromFile(bookPath, skippedBooks) ||
        !m_readers.loadFromFile(readerPath, skippedReaders) ||
        !m_loans.loadFromFile(loanPath, skippedLoans)) {
        return ServiceResult::failure(
            "Khong doc duoc cac file du lieu sach / ban doc / phieu muon");
    }

    const size_t totalSkipped = skippedAdmins + skippedBooks + skippedReaders + skippedLoans;
    string message = "Da nap " + to_string(m_books.size()) + " sach, " +
                     to_string(m_readers.size()) + " ban doc, " + to_string(m_loans.size()) +
                     " phieu muon.";
    if (totalSkipped > 0) {
        message += " Bo qua " + to_string(totalSkipped) + " dong du lieu khong hop le.";
    }
    return ServiceResult::success(message);
}

// ============================================================================
// Dang nhap
// ============================================================================

bool LibraryService::authenticate(const string& user, const string& password) const {
    const Admin* admin = m_admins.findByKey(Validation::trim(user));
    return admin != nullptr && admin->checkPassword(password);
}

// ============================================================================
// Quan li sach
// ============================================================================

vector<const Book*> LibraryService::getAllBooks() const {
    return m_books.getAll();
}

bool LibraryService::bookExists(const string& maSach) const {
    return m_books.exists(Validation::trim(maSach));
}

const Book* LibraryService::findBookByCode(const string& maSach) const {
    return m_books.findByKey(Validation::trim(maSach));
}

vector<const Book*> LibraryService::searchBooksByTitle(const string& keyword) const {
    return m_books.findWhere([&keyword](const Book& book) {
        return Validation::containsIgnoreCase(book.getTenSach(), keyword);
    });
}

vector<const Book*> LibraryService::searchBooksByAuthor(const string& keyword) const {
    return m_books.findWhere([&keyword](const Book& book) {
        return Validation::containsIgnoreCase(book.getTacGia(), keyword);
    });
}

ServiceResult LibraryService::validateNewBook(const Book& book) const {
    const Date today = Date::today();
    if (!Validation::isValidTextField(book.getMaSach())) {
        return ServiceResult::failure("Ma sach khong duoc de trong va khong duoc chua ky tu '|'");
    }
    if (m_books.exists(book.getMaSach())) {
        return ServiceResult::failure("Sach da ton tai (ma sach " + book.getMaSach() +
                                      " da co trong thu vien)");
    }
    if (!Validation::isValidTextField(book.getTenSach())) {
        return ServiceResult::failure("Ten sach khong duoc de trong va khong duoc chua ky tu '|'");
    }
    if (!Validation::isValidTextField(book.getTacGia())) {
        return ServiceResult::failure("Tac gia khong duoc de trong va khong duoc chua ky tu '|'");
    }
    if (!Validation::isValidTextField(book.getNhaXuatBan())) {
        return ServiceResult::failure(
            "Nha xuat ban khong duoc de trong va khong duoc chua ky tu '|'");
    }
    if (book.getGiaBan() < MIN_BOOK_PRICE || book.getGiaBan() > MAX_BOOK_PRICE) {
        return ServiceResult::failure("Gia ban phai la so nguyen duong (> 0)");
    }
    if (book.getNamPhatHanh() < MIN_PUBLISH_YEAR || book.getNamPhatHanh() > today.getYear()) {
        return ServiceResult::failure("Nam phat hanh phai trong khoang " +
                                      to_string(MIN_PUBLISH_YEAR) + " - " +
                                      to_string(today.getYear()));
    }
    if (book.getSoTrang() < MIN_PAGE_COUNT || book.getSoTrang() > MAX_PAGE_COUNT) {
        return ServiceResult::failure("So trang phai la so nguyen duong (> 0)");
    }
    if (book.getNgayNhapKho() > today) {
        return ServiceResult::failure("Ngay nhap kho khong duoc sau ngay hien tai (" +
                                      today.toString() + ")");
    }
    if (book.getNgayNhapKho().getYear() < book.getNamPhatHanh()) {
        return ServiceResult::failure("Ngay nhap kho khong duoc truoc nam phat hanh");
    }
    return ServiceResult::success("Hop le");
}

ServiceResult LibraryService::addBook(const Book& book) {
    const Book normalized(Validation::trim(book.getMaSach()), Validation::trim(book.getTenSach()),
                          Validation::trim(book.getTacGia()),
                          Validation::trim(book.getNhaXuatBan()), book.getGiaBan(),
                          book.getNamPhatHanh(), book.getSoTrang(), book.getNgayNhapKho(),
                          BOOK_STATUS_AVAILABLE);

    const ServiceResult validation = validateNewBook(normalized);
    if (!validation.isSuccess()) {
        return validation;
    }

    m_books.add(normalized);
    if (!m_books.appendToFile(getFilePath(BOOK_FILE_NAME), normalized)) {
        m_books.removeByKey(normalized.getMaSach());
        return ServiceResult::failure("Loi ghi file Sach.txt - da huy thao tac them sach");
    }
    return ServiceResult::success("Them sach \"" + normalized.getTenSach() +
                                  "\" thanh cong (da ghi noi vao cuoi Sach.txt)");
}

ServiceResult LibraryService::removeBook(const string& maSach) {
    const string key = Validation::trim(maSach);
    const Book* book = m_books.findByKey(key);
    if (book == nullptr) {
        return ServiceResult::failure("Khong tim thay sach co ma " + key + " trong danh sach");
    }
    if (!book->isAvailable()) {
        return ServiceResult::failure("Khong the xoa sach do sach dang duoc muon (phieu muon so " +
                                      to_string(book->getTinhTrang()) + ")");
    }

    const string tenSach = book->getTenSach();
    const Repository<Book, string> backup = m_books;
    m_books.removeByKey(key);
    if (!m_books.saveAllToFile(getFilePath(BOOK_FILE_NAME))) {
        m_books = backup;
        return ServiceResult::failure("Loi ghi file Sach.txt - da khoi phuc du lieu");
    }
    return ServiceResult::success("Xoa sach \"" + tenSach +
                                  "\" thanh cong (da ghi de toan bo Sach.txt)");
}

// ============================================================================
// Quan li ban doc
// ============================================================================

vector<const Reader*> LibraryService::getAllReaders() const {
    return m_readers.getAll();
}

bool LibraryService::readerExists(const string& maBanDoc) const {
    return m_readers.exists(Validation::trim(maBanDoc));
}

const Reader* LibraryService::findReaderByCode(const string& maBanDoc) const {
    return m_readers.findByKey(Validation::trim(maBanDoc));
}

ServiceResult LibraryService::addReader(const Reader& reader) {
    const Reader normalized(Validation::trim(reader.getMaBanDoc()),
                            Validation::trim(reader.getHoTen()), reader.getNgayDangKy());

    if (!Validation::isValidTextField(normalized.getMaBanDoc())) {
        return ServiceResult::failure(
            "Ma ban doc khong duoc de trong va khong duoc chua ky tu '|'");
    }
    if (m_readers.exists(normalized.getMaBanDoc())) {
        return ServiceResult::failure("Ban doc da ton tai (ma " + normalized.getMaBanDoc() + ")");
    }
    if (!Validation::isValidTextField(normalized.getHoTen())) {
        return ServiceResult::failure("Ho ten khong duoc de trong va khong duoc chua ky tu '|'");
    }
    if (normalized.getNgayDangKy() > Date::today()) {
        return ServiceResult::failure("Ngay dang ky khong duoc sau ngay hien tai");
    }

    m_readers.add(normalized);
    if (!m_readers.appendToFile(getFilePath(READER_FILE_NAME), normalized)) {
        m_readers.removeByKey(normalized.getMaBanDoc());
        return ServiceResult::failure("Loi ghi file BanDoc.txt - da huy thao tac them ban doc");
    }
    return ServiceResult::success("Them ban doc \"" + normalized.getHoTen() +
                                  "\" thanh cong (da ghi noi vao cuoi BanDoc.txt)");
}

// ============================================================================
// Quan li phieu muon
// ============================================================================

vector<const Loan*> LibraryService::getAllLoans() const {
    return m_loans.getAll();
}

const Loan* LibraryService::findLoanByNumber(int soPhieuMuon) const {
    return m_loans.findByKey(soPhieuMuon);
}

int LibraryService::getNextLoanNumber() const {
    int maxNumber = FIRST_LOAN_NUMBER - 1;
    for (const Loan* loan : m_loans.getAll()) {
        if (loan->getSoPhieuMuon() > maxNumber) {
            maxNumber = loan->getSoPhieuMuon();
        }
    }
    return maxNumber + 1;
}

bool LibraryService::saveBooksAndLoans() const {
    const bool booksSaved = m_books.saveAllToFile(getFilePath(BOOK_FILE_NAME));
    const bool loansSaved = m_loans.saveAllToFile(getFilePath(LOAN_FILE_NAME));
    return booksSaved && loansSaved;
}

ServiceResult LibraryService::borrowBook(const string& maSach, const string& maBanDoc,
                                         int& outSoPhieuMuon) {
    const string bookKey = Validation::trim(maSach);
    const string readerKey = Validation::trim(maBanDoc);

    Book* book = m_books.findByKey(bookKey);
    if (book == nullptr) {
        return ServiceResult::failure("Khong tim thay sach co ma " + bookKey);
    }
    if (!book->isAvailable()) {
        return ServiceResult::failure("Sach " + bookKey + " dang duoc muon (phieu muon so " +
                                      to_string(book->getTinhTrang()) + "), khong the muon");
    }
    if (!m_readers.exists(readerKey)) {
        return ServiceResult::failure("Khong tim thay ban doc co ma " + readerKey +
                                      " trong danh sach ban doc");
    }

    const int soPhieuMuon = getNextLoanNumber();
    const Date ngayMuon = Date::today();
    const Date ngayPhaiTra = ngayMuon.addDays(LOAN_DURATION_DAYS);
    const Loan loan(soPhieuMuon, readerKey, bookKey, ngayMuon, ngayPhaiTra,
                    LOAN_STATUS_BORROWING);

    const Repository<Book, string> bookBackup = m_books;
    const Repository<Loan, int> loanBackup = m_loans;

    m_loans.add(loan);
    book->setTinhTrang(soPhieuMuon);

    if (!saveBooksAndLoans()) {
        m_books = bookBackup;
        m_loans = loanBackup;
        saveBooksAndLoans();
        return ServiceResult::failure(
            "Loi ghi file Sach.txt / PhieuMuon.txt - da huy phieu muon va khoi phuc du lieu");
    }

    outSoPhieuMuon = soPhieuMuon;
    return ServiceResult::success("Tao phieu muon so " + to_string(soPhieuMuon) +
                                  " thanh cong. Ngay muon: " + ngayMuon.toString() +
                                  ", ngay phai tra: " + ngayPhaiTra.toString());
}

ServiceResult LibraryService::returnBook(int soPhieuMuon) {
    Loan* loan = m_loans.findByKey(soPhieuMuon);
    if (loan == nullptr) {
        return ServiceResult::failure("Khong tim thay phieu muon so " + to_string(soPhieuMuon));
    }
    if (!loan->isBorrowing()) {
        return ServiceResult::failure("Phieu muon so " + to_string(soPhieuMuon) +
                                      " da duoc tra truoc do (tinh trang = 0)");
    }

    const Repository<Book, string> bookBackup = m_books;
    const Repository<Loan, int> loanBackup = m_loans;

    loan->setTinhTrang(LOAN_STATUS_RETURNED);
    Book* book = m_books.findByKey(loan->getMaSach());
    if (book != nullptr && book->getTinhTrang() == soPhieuMuon) {
        book->setTinhTrang(BOOK_STATUS_AVAILABLE);
    }

    if (!saveBooksAndLoans()) {
        m_books = bookBackup;
        m_loans = loanBackup;
        saveBooksAndLoans();
        return ServiceResult::failure(
            "Loi ghi file Sach.txt / PhieuMuon.txt - da huy tra sach va khoi phuc du lieu");
    }
    return ServiceResult::success("Tra sach thanh cong cho phieu muon so " +
                                  to_string(soPhieuMuon) + " (sach " + loan->getMaSach() +
                                  " da san sang cho muon)");
}
