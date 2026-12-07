#include "AppController.h"

#include <cstdlib>

#include "Validation.h"

using namespace std;

namespace {

constexpr int INVALID_CHOICE = -1;
constexpr int NO_OPTION = 0;

// Do rong cot bang sach (9 cot) - tong 118 ky tu, vua khung console 120 cot.
const vector<int> BOOK_COLUMN_WIDTHS = {7, 17, 13, 11, 9, 4, 5, 10, 13};
const vector<string> BOOK_HEADERS = {"Ma sach", "Ten sach", "Tac gia", "Nha XB", "Gia ban",
                                     "Nam", "Trang", "Ngay nhap", "Tinh trang"};
// Bang phieu muon (6 cot).
const vector<int> LOAN_COLUMN_WIDTHS = {7, 11, 9, 10, 13, 13};
const vector<string> LOAN_HEADERS = {"So phieu", "Ma ban doc", "Ma sach",
                                     "Ngay muon", "Ngay phai tra", "Tinh trang"};
// Bang ban doc (3 cot).
const vector<int> READER_COLUMN_WIDTHS = {11, 30, 13};
const vector<string> READER_HEADERS = {"Ma ban doc", "Ho ten", "Ngay dang ky"};

const string CONFIRM_YES_UPPER = "Y";
const string CONFIRM_YES_LOWER = "y";
const string ESC_HINT = "(Nhan ESC de huy chuc nang bat ky luc nao)";

/// Parser cho truong van ban: khong rong, khong chua '|'.
bool parseTextField(const string& raw, string& outValue) {
    outValue = Validation::trim(raw);
    return Validation::isValidTextField(outValue);
}

/// Parser cho truong ngay: Enter de lay ngay hom nay, ngay phai <= hom nay.
bool parseDateNotAfterToday(const string& raw, Date& outValue) {
    const Date today = Date::today();
    if (Validation::isBlank(raw)) {
        outValue = today;
        return true;
    }
    Date parsed;
    if (!Date::fromString(raw, parsed) || parsed > today) {
        return false;
    }
    outValue = parsed;
    return true;
}

/// Function template: chuyen gia tri enum lua chon menu thanh phim hien thi ("1", "2"...).
template <typename Option>
string toKey(Option option) {
    return to_string(static_cast<int>(option));
}

TableCell cell(const string& text, ConsoleColor color = ConsoleColor::WHITE) {
    return TableCell{text, color};
}

}  // namespace

AppController::AppController(LibraryService& service, ConsoleUI& ui)
    : m_service(service), m_ui(ui), m_isRunning(true) {}

int AppController::run(const string& startupMessage) {
    m_ui.setWindowTitle("QUAN LY THU VIEN - PRO_CTDL_3");
    if (!login(startupMessage)) {
        m_ui.printHint("Chuong trinh da ket thuc.");
        return EXIT_SUCCESS;
    }
    runMainMenu();
    m_ui.clearScreen();
    m_ui.printTitleBox("TAM BIET");
    m_ui.printSuccess("Cam on " + m_currentUser + " da su dung chuong trinh quan ly thu vien!");
    m_ui.printEmptyLine();
    return EXIT_SUCCESS;
}

// ============================================================================
// Luong chinh
// ============================================================================

bool AppController::login(const string& startupMessage) {
    string lastError;
    for (int attempt = 1; attempt <= MAX_LOGIN_ATTEMPTS; ++attempt) {
        m_ui.clearScreen();
        m_ui.printTitleBox("DANG NHAP HE THONG");
        m_ui.printHint(startupMessage);
        m_ui.printHint("(Nhan ESC de thoat chuong trinh)");
        m_ui.printEmptyLine();
        if (!lastError.empty()) {
            m_ui.printError(lastError);
            m_ui.printEmptyLine();
        }

        string user;
        if (!m_ui.readLine("User:      ", user)) {
            m_ui.printWarning("Ban da nhan ESC - thoat chuong trinh.");
            return false;
        }
        m_ui.printEmptyLine();
        string password;
        if (!m_ui.readLine("Password:  ", password, true)) {
            m_ui.printWarning("Ban da nhan ESC - thoat chuong trinh.");
            return false;
        }

        if (m_service.authenticate(user, password)) {
            m_currentUser = Validation::trim(user);
            m_ui.printEmptyLine();
            m_ui.printSuccess("Dang nhap thanh cong! Xin chao " + m_currentUser + ".");
            m_ui.waitForKey();
            return true;
        }

        const int remaining = MAX_LOGIN_ATTEMPTS - attempt;
        lastError = "Sai user hoac password! Con " + to_string(remaining) + " lan thu.";
    }
    m_ui.printEmptyLine();
    m_ui.printError("Ban da nhap sai " + to_string(MAX_LOGIN_ATTEMPTS) +
                    " lan. Chuong trinh tu dong thoat.");
    return false;
}

int AppController::readMenuChoice(int maxOption) const {
    m_ui.printEmptyLine();
    string raw;
    if (!m_ui.readLine("Nhap lua chon: ", raw)) {
        return NO_OPTION;  // ESC = quay lai / thoat
    }
    int choice = INVALID_CHOICE;
    if (!parseNumberInRange<int>(raw, NO_OPTION, maxOption, choice)) {
        m_ui.printError("Lua chon khong hop le. Vui long nhap so tu 0 den " +
                        to_string(maxOption) + ".");
        m_ui.waitForKey();
        return INVALID_CHOICE;
    }
    return choice;
}

void AppController::askContinueOrExit() {
    while (true) {
        m_ui.printEmptyLine();
        m_ui.printLine("Ban muon lam gi tiep theo?", ConsoleColor::LIGHT_CYAN);
        m_ui.printMenuItem(toKey(ContinueOption::CONTINUE), "Tiep tuc chon chuc nang khac");
        m_ui.printMenuItem(toKey(ContinueOption::EXIT_PROGRAM), "Thoat chuong trinh");
        string raw;
        if (!m_ui.readLine("Nhap lua chon: ", raw)) {
            return;  // ESC = tiep tuc
        }
        int choice = INVALID_CHOICE;
        if (parseNumberInRange<int>(raw, static_cast<int>(ContinueOption::EXIT_PROGRAM),
                                    static_cast<int>(ContinueOption::CONTINUE), choice)) {
            if (static_cast<ContinueOption>(choice) == ContinueOption::EXIT_PROGRAM) {
                m_isRunning = false;
            }
            return;
        }
        m_ui.printError("Vui long nhap 1 hoac 0.");
    }
}

bool AppController::isInputAccepted(InputResult result) const {
    if (result == InputResult::ACCEPTED) {
        return true;
    }
    if (result == InputResult::CANCELLED) {
        m_ui.printWarning("Ban da huy chuc nang dang thuc hien.");
    } else {
        m_ui.printWarning("Du lieu khong hop le - da huy chuc nang dang thuc hien.");
    }
    return false;
}

void AppController::printResult(const ServiceResult& result) const {
    if (result.isSuccess()) {
        m_ui.printSuccess(result.getMessage());
    } else {
        m_ui.printError(result.getMessage());
        m_ui.printWarning("Da huy chuc nang dang thuc hien.");
    }
}

void AppController::runMainMenu() {
    const int maxOption = static_cast<int>(MainMenuOption::READERS);
    while (m_isRunning) {
        m_ui.clearScreen();
        m_ui.printTitleBox("MENU CHINH - QUAN LY THU VIEN");
        m_ui.printHint("Nguoi dung: " + m_currentUser + "   |   Hom nay: " +
                       Date::today().toString());
        m_ui.printEmptyLine();
        m_ui.printMenuItem(toKey(MainMenuOption::BOOKS), "Quan li sach");
        m_ui.printMenuItem(toKey(MainMenuOption::LOANS), "Quan li phieu muon");
        m_ui.printMenuItem(toKey(MainMenuOption::READERS), "Quan li ban doc");
        m_ui.printMenuItem(toKey(MainMenuOption::EXIT), "Thoat chuong trinh");

        const int choice = readMenuChoice(maxOption);
        if (choice == INVALID_CHOICE) {
            continue;
        }
        switch (static_cast<MainMenuOption>(choice)) {
            case MainMenuOption::BOOKS:
                runBookMenu();
                break;
            case MainMenuOption::LOANS:
                runLoanMenu();
                break;
            case MainMenuOption::READERS:
                runReaderMenu();
                break;
            case MainMenuOption::EXIT:
                m_isRunning = false;
                break;
        }
    }
}

void AppController::runBookMenu() {
    const int maxOption = static_cast<int>(BookMenuOption::SEARCH);
    while (m_isRunning) {
        m_ui.clearScreen();
        m_ui.printTitleBox("QUAN LI SACH");
        m_ui.printMenuItem(toKey(BookMenuOption::DISPLAY), "Hien thi thong tin sach");
        m_ui.printMenuItem(toKey(BookMenuOption::ADD), "Them sach");
        m_ui.printMenuItem(toKey(BookMenuOption::REMOVE), "Xoa sach");
        m_ui.printMenuItem(toKey(BookMenuOption::SEARCH), "Tim kiem sach");
        m_ui.printMenuItem(toKey(BookMenuOption::BACK), "Quay lai menu chinh");

        const int choice = readMenuChoice(maxOption);
        if (choice == INVALID_CHOICE) {
            continue;
        }
        const BookMenuOption option = static_cast<BookMenuOption>(choice);
        if (option == BookMenuOption::BACK) {
            return;
        }
        switch (option) {
            case BookMenuOption::DISPLAY:
                displayBooks();
                break;
            case BookMenuOption::ADD:
                addBook();
                break;
            case BookMenuOption::REMOVE:
                removeBook();
                break;
            case BookMenuOption::SEARCH:
                searchBooks();
                break;
            case BookMenuOption::BACK:
                break;
        }
        askContinueOrExit();
    }
}

void AppController::runLoanMenu() {
    const int maxOption = static_cast<int>(LoanMenuOption::RETURN);
    while (m_isRunning) {
        m_ui.clearScreen();
        m_ui.printTitleBox("QUAN LI PHIEU MUON");
        m_ui.printMenuItem(toKey(LoanMenuOption::DISPLAY), "Hien thi thong tin cac phieu muon");
        m_ui.printMenuItem(toKey(LoanMenuOption::BORROW), "Muon sach");
        m_ui.printMenuItem(toKey(LoanMenuOption::RETURN), "Tra sach");
        m_ui.printMenuItem(toKey(LoanMenuOption::BACK), "Quay lai menu chinh");

        const int choice = readMenuChoice(maxOption);
        if (choice == INVALID_CHOICE) {
            continue;
        }
        const LoanMenuOption option = static_cast<LoanMenuOption>(choice);
        if (option == LoanMenuOption::BACK) {
            return;
        }
        switch (option) {
            case LoanMenuOption::DISPLAY:
                displayLoans();
                break;
            case LoanMenuOption::BORROW:
                borrowBook();
                break;
            case LoanMenuOption::RETURN:
                returnBook();
                break;
            case LoanMenuOption::BACK:
                break;
        }
        askContinueOrExit();
    }
}

void AppController::runReaderMenu() {
    const int maxOption = static_cast<int>(ReaderMenuOption::ADD);
    while (m_isRunning) {
        m_ui.clearScreen();
        m_ui.printTitleBox("QUAN LI BAN DOC");
        m_ui.printMenuItem(toKey(ReaderMenuOption::DISPLAY), "Hien thi danh sach ban doc");
        m_ui.printMenuItem(toKey(ReaderMenuOption::ADD), "Them ban doc");
        m_ui.printMenuItem(toKey(ReaderMenuOption::BACK), "Quay lai menu chinh");

        const int choice = readMenuChoice(maxOption);
        if (choice == INVALID_CHOICE) {
            continue;
        }
        const ReaderMenuOption option = static_cast<ReaderMenuOption>(choice);
        if (option == ReaderMenuOption::BACK) {
            return;
        }
        switch (option) {
            case ReaderMenuOption::DISPLAY:
                displayReaders();
                break;
            case ReaderMenuOption::ADD:
                addReader();
                break;
            case ReaderMenuOption::BACK:
                break;
        }
        askContinueOrExit();
    }
}

// ============================================================================
// Quan li sach
// ============================================================================

void AppController::printBookTable(const vector<const Book*>& books) const {
    vector<vector<TableCell>> rows;
    size_t borrowedCount = 0;
    for (const Book* book : books) {
        const bool isAvailable = book->isAvailable();
        if (!isAvailable) {
            ++borrowedCount;
        }
        const string status = isAvailable
                                  ? to_string(BOOK_STATUS_AVAILABLE) + " - San sang"
                                  : to_string(book->getTinhTrang()) + " - Dang muon";
        rows.push_back({cell(book->getMaSach(), ConsoleColor::LIGHT_YELLOW),
                        cell(book->getTenSach()), cell(book->getTacGia()),
                        cell(book->getNhaXuatBan()),
                        cell(Validation::formatThousands(book->getGiaBan())),
                        cell(to_string(book->getNamPhatHanh())),
                        cell(to_string(book->getSoTrang())),
                        cell(book->getNgayNhapKho().toString()),
                        cell(status, isAvailable ? ConsoleColor::LIGHT_GREEN
                                                 : ConsoleColor::LIGHT_RED)});
    }
    m_ui.printTable(BOOK_HEADERS, BOOK_COLUMN_WIDTHS, rows);
    m_ui.printInfo("Tong so sach: " + to_string(books.size()) +
                   " (San sang: " + to_string(books.size() - borrowedCount) +
                   ", Dang muon: " + to_string(borrowedCount) + ")");
}

void AppController::displayBooks() const {
    m_ui.clearScreen();
    m_ui.printTitleBox("DANH SACH SACH TRONG THU VIEN");
    const vector<const Book*> books = m_service.getAllBooks();
    if (books.empty()) {
        m_ui.printWarning("Thu vien chua co sach nao.");
        return;
    }
    printBookTable(books);
}

void AppController::addBook() {
    m_ui.clearScreen();
    m_ui.printTitleBox("THEM SACH MOI");
    m_ui.printHint(ESC_HINT);
    m_ui.printEmptyLine();

    string maSach;
    if (!isInputAccepted(m_ui.readValidatedField(
            "Ma sach: ", parseTextField, maSach,
            "Ma sach khong duoc de trong va khong duoc chua ky tu '|'"))) {
        return;
    }
    if (m_service.bookExists(maSach)) {
        m_ui.printError("Sach da ton tai (ma sach " + maSach + " da co trong thu vien).");
        m_ui.printWarning("Khong them sach. Da huy chuc nang dang thuc hien.");
        return;
    }

    string tenSach;
    string tacGia;
    string nhaXuatBan;
    if (!isInputAccepted(m_ui.readValidatedField(
            "Ten sach: ", parseTextField, tenSach,
            "Ten sach khong duoc de trong va khong duoc chua ky tu '|'")) ||
        !isInputAccepted(m_ui.readValidatedField(
            "Tac gia: ", parseTextField, tacGia,
            "Tac gia khong duoc de trong va khong duoc chua ky tu '|'")) ||
        !isInputAccepted(m_ui.readValidatedField(
            "Nha xuat ban: ", parseTextField, nhaXuatBan,
            "Nha xuat ban khong duoc de trong va khong duoc chua ky tu '|'"))) {
        return;
    }

    long long giaBan = 0;
    const auto parsePrice = [](const string& raw, long long& outValue) {
        return parseNumberInRange<long long>(raw, MIN_BOOK_PRICE, MAX_BOOK_PRICE, outValue);
    };
    if (!isInputAccepted(m_ui.readValidatedField(
            "Gia ban (VND): ", parsePrice, giaBan,
            "Gia ban phai la so nguyen duong (> 0), khong chua chu cai"))) {
        return;
    }

    const int currentYear = Date::today().getYear();
    int namPhatHanh = 0;
    const auto parseYear = [currentYear](const string& raw, int& outValue) {
        return parseNumberInRange<int>(raw, MIN_PUBLISH_YEAR, currentYear, outValue);
    };
    if (!isInputAccepted(m_ui.readValidatedField(
            "Nam phat hanh: ", parseYear, namPhatHanh,
            "Nam phat hanh phai la so trong khoang " + to_string(MIN_PUBLISH_YEAR) + " - " +
                to_string(currentYear)))) {
        return;
    }

    int soTrang = 0;
    const auto parsePages = [](const string& raw, int& outValue) {
        return parseNumberInRange<int>(raw, MIN_PAGE_COUNT, MAX_PAGE_COUNT, outValue);
    };
    if (!isInputAccepted(m_ui.readValidatedField(
            "So trang: ", parsePages, soTrang, "So trang phai la so nguyen duong (> 0)"))) {
        return;
    }

    Date ngayNhapKho;
    if (!isInputAccepted(m_ui.readValidatedField(
            "Ngay nhap kho (dd/mm/yyyy, Enter = hom nay): ", parseDateNotAfterToday,
            ngayNhapKho,
            "Ngay nhap kho khong hop le hoac sau ngay hien tai (dinh dang dd/mm/yyyy)"))) {
        return;
    }

    const Book book(maSach, tenSach, tacGia, nhaXuatBan, giaBan, namPhatHanh, soTrang,
                    ngayNhapKho, BOOK_STATUS_AVAILABLE);
    m_ui.printEmptyLine();
    printResult(m_service.addBook(book));
}

void AppController::removeBook() {
    m_ui.clearScreen();
    m_ui.printTitleBox("XOA SACH");
    m_ui.printHint(ESC_HINT);
    m_ui.printEmptyLine();

    string maSach;
    if (!isInputAccepted(m_ui.readValidatedField(
            "Nhap ma sach can xoa: ", parseTextField, maSach,
            "Ma sach khong duoc de trong va khong duoc chua ky tu '|'"))) {
        return;
    }
    const Book* book = m_service.findBookByCode(maSach);
    if (book == nullptr) {
        printResult(ServiceResult::failure("Khong tim thay sach co ma " + maSach +
                                           " trong danh sach"));
        return;
    }
    printBookTable(vector<const Book*>{book});
    if (!book->isAvailable()) {
        printResult(m_service.removeBook(maSach));
        return;
    }

    string confirm;
    if (!m_ui.readLine("Ban chac chan muon xoa sach nay? (Y/N): ", confirm)) {
        isInputAccepted(InputResult::CANCELLED);
        return;
    }
    confirm = Validation::trim(confirm);
    if (confirm != CONFIRM_YES_UPPER && confirm != CONFIRM_YES_LOWER) {
        m_ui.printWarning("Da huy xoa sach.");
        return;
    }
    printResult(m_service.removeBook(maSach));
}

void AppController::searchBooks() const {
    m_ui.clearScreen();
    m_ui.printTitleBox("TIM KIEM SACH");
    m_ui.printMenuItem(toKey(SearchOption::BY_CODE), "Tim theo ma sach");
    m_ui.printMenuItem(toKey(SearchOption::BY_TITLE), "Tim theo ten sach");
    m_ui.printMenuItem(toKey(SearchOption::BY_AUTHOR), "Tim theo tac gia");
    m_ui.printMenuItem(toKey(SearchOption::BACK), "Quay lai");

    const int choice = readMenuChoice(static_cast<int>(SearchOption::BY_AUTHOR));
    if (choice == INVALID_CHOICE || static_cast<SearchOption>(choice) == SearchOption::BACK) {
        m_ui.printWarning("Da huy tim kiem.");
        return;
    }

    string keyword;
    if (!isInputAccepted(m_ui.readValidatedField(
            "Nhap tu khoa tim kiem: ", parseTextField, keyword,
            "Tu khoa khong duoc de trong va khong duoc chua ky tu '|'"))) {
        return;
    }

    vector<const Book*> results;
    switch (static_cast<SearchOption>(choice)) {
        case SearchOption::BY_CODE: {
            const Book* book = m_service.findBookByCode(keyword);
            if (book != nullptr) {
                results.push_back(book);
            }
            break;
        }
        case SearchOption::BY_TITLE:
            results = m_service.searchBooksByTitle(keyword);
            break;
        case SearchOption::BY_AUTHOR:
            results = m_service.searchBooksByAuthor(keyword);
            break;
        case SearchOption::BACK:
            break;
    }

    m_ui.printEmptyLine();
    if (results.empty()) {
        m_ui.printWarning("Khong tim thay sach nao phu hop voi \"" + keyword + "\".");
        return;
    }
    m_ui.printSuccess("Tim thay " + to_string(results.size()) + " sach phu hop:");
    printBookTable(results);
}

// ============================================================================
// Quan li phieu muon
// ============================================================================

void AppController::printLoanTable(const vector<const Loan*>& loans) const {
    const Date today = Date::today();
    vector<vector<TableCell>> rows;
    size_t borrowingCount = 0;
    for (const Loan* loan : loans) {
        const bool isBorrowing = loan->isBorrowing();
        if (isBorrowing) {
            ++borrowingCount;
        }
        const bool isOverdue = isBorrowing && loan->getNgayPhaiTra() < today;
        const string status = isBorrowing ? to_string(LOAN_STATUS_BORROWING) + " - Dang muon"
                                          : to_string(LOAN_STATUS_RETURNED) + " - Da tra";
        rows.push_back({cell(to_string(loan->getSoPhieuMuon()), ConsoleColor::LIGHT_YELLOW),
                        cell(loan->getMaBanDoc()), cell(loan->getMaSach()),
                        cell(loan->getNgayMuon().toString()),
                        cell(loan->getNgayPhaiTra().toString(),
                             isOverdue ? ConsoleColor::YELLOW : ConsoleColor::WHITE),
                        cell(status, isBorrowing ? ConsoleColor::LIGHT_RED
                                                 : ConsoleColor::LIGHT_GREEN)});
    }
    m_ui.printTable(LOAN_HEADERS, LOAN_COLUMN_WIDTHS, rows);
    m_ui.printInfo("Tong so phieu: " + to_string(loans.size()) +
                   " (Dang muon: " + to_string(borrowingCount) +
                   ", Da tra: " + to_string(loans.size() - borrowingCount) + ")");
}

void AppController::displayLoans() const {
    m_ui.clearScreen();
    m_ui.printTitleBox("DANH SACH PHIEU MUON");
    const vector<const Loan*> loans = m_service.getAllLoans();
    if (loans.empty()) {
        m_ui.printWarning("Chua co phieu muon nao.");
        return;
    }
    printLoanTable(loans);
    m_ui.printHint("Ngay phai tra mau vang: phieu da qua han tra sach.");
}

void AppController::borrowBook() {
    m_ui.clearScreen();
    m_ui.printTitleBox("MUON SACH");
    m_ui.printHint(ESC_HINT);
    m_ui.printEmptyLine();

    string maSach;
    if (!isInputAccepted(m_ui.readValidatedField(
            "Nhap ma sach: ", parseTextField, maSach,
            "Ma sach khong duoc de trong va khong duoc chua ky tu '|'"))) {
        return;
    }
    const Book* book = m_service.findBookByCode(maSach);
    if (book == nullptr) {
        printResult(ServiceResult::failure("Khong tim thay sach co ma " + maSach));
        return;
    }
    if (!book->isAvailable()) {
        printResult(ServiceResult::failure("Sach \"" + book->getTenSach() +
                                           "\" dang duoc muon (phieu so " +
                                           to_string(book->getTinhTrang()) +
                                           "), khong the tao phieu muon moi"));
        return;
    }
    m_ui.printInfo("Sach: " + book->getTenSach() + " - " + book->getTacGia());

    string maBanDoc;
    if (!isInputAccepted(m_ui.readValidatedField(
            "Nhap ma ban doc: ", parseTextField, maBanDoc,
            "Ma ban doc khong duoc de trong va khong duoc chua ky tu '|'"))) {
        return;
    }
    const Reader* reader = m_service.findReaderByCode(maBanDoc);
    if (reader == nullptr) {
        printResult(ServiceResult::failure("Khong tim thay ban doc co ma " + maBanDoc +
                                           " trong danh sach ban doc"));
        return;
    }
    m_ui.printInfo("Ban doc: " + reader->getHoTen());

    int soPhieuMuon = 0;
    const ServiceResult result = m_service.borrowBook(maSach, maBanDoc, soPhieuMuon);
    m_ui.printEmptyLine();
    printResult(result);
    if (result.isSuccess()) {
        const Loan* loan = m_service.findLoanByNumber(soPhieuMuon);
        if (loan != nullptr) {
            printLoanTable(vector<const Loan*>{loan});
        }
        m_ui.printHint("Da cap nhat file Sach.txt va PhieuMuon.txt.");
    }
}

void AppController::returnBook() {
    m_ui.clearScreen();
    m_ui.printTitleBox("TRA SACH");
    m_ui.printHint(ESC_HINT);
    m_ui.printEmptyLine();

    int soPhieuMuon = 0;
    const auto parseLoanNumber = [](const string& raw, int& outValue) {
        return parseNumberInRange<int>(raw, FIRST_LOAN_NUMBER, numeric_limits<int>::max(),
                                       outValue);
    };
    if (!isInputAccepted(m_ui.readValidatedField("Nhap so phieu muon: ", parseLoanNumber,
                                                 soPhieuMuon,
                                                 "So phieu muon phai la so nguyen duong"))) {
        return;
    }
    const Loan* loan = m_service.findLoanByNumber(soPhieuMuon);
    if (loan != nullptr) {
        printLoanTable(vector<const Loan*>{loan});
    }

    const ServiceResult result = m_service.returnBook(soPhieuMuon);
    m_ui.printEmptyLine();
    printResult(result);
    if (result.isSuccess()) {
        m_ui.printHint("Da cap nhat file Sach.txt va PhieuMuon.txt.");
    }
}

// ============================================================================
// Quan li ban doc
// ============================================================================

void AppController::printReaderTable(const vector<const Reader*>& readers) const {
    vector<vector<TableCell>> rows;
    for (const Reader* reader : readers) {
        rows.push_back({cell(reader->getMaBanDoc(), ConsoleColor::LIGHT_YELLOW),
                        cell(reader->getHoTen()), cell(reader->getNgayDangKy().toString())});
    }
    m_ui.printTable(READER_HEADERS, READER_COLUMN_WIDTHS, rows);
    m_ui.printInfo("Tong so ban doc: " + to_string(readers.size()));
}

void AppController::displayReaders() const {
    m_ui.clearScreen();
    m_ui.printTitleBox("DANH SACH BAN DOC");
    const vector<const Reader*> readers = m_service.getAllReaders();
    if (readers.empty()) {
        m_ui.printWarning("Chua co ban doc nao.");
        return;
    }
    printReaderTable(readers);
}

void AppController::addReader() {
    m_ui.clearScreen();
    m_ui.printTitleBox("THEM BAN DOC MOI");
    m_ui.printHint(ESC_HINT);
    m_ui.printEmptyLine();

    string maBanDoc;
    if (!isInputAccepted(m_ui.readValidatedField(
            "Ma ban doc: ", parseTextField, maBanDoc,
            "Ma ban doc khong duoc de trong va khong duoc chua ky tu '|'"))) {
        return;
    }
    if (m_service.readerExists(maBanDoc)) {
        m_ui.printError("Ban doc da ton tai (ma " + maBanDoc + ").");
        m_ui.printWarning("Khong them ban doc. Da huy chuc nang dang thuc hien.");
        return;
    }

    string hoTen;
    if (!isInputAccepted(m_ui.readValidatedField(
            "Ho ten: ", parseTextField, hoTen,
            "Ho ten khong duoc de trong va khong duoc chua ky tu '|'"))) {
        return;
    }

    Date ngayDangKy;
    if (!isInputAccepted(m_ui.readValidatedField(
            "Ngay dang ky (dd/mm/yyyy, Enter = hom nay): ", parseDateNotAfterToday, ngayDangKy,
            "Ngay dang ky khong hop le hoac sau ngay hien tai (dinh dang dd/mm/yyyy)"))) {
        return;
    }

    m_ui.printEmptyLine();
    printResult(m_service.addReader(Reader(maBanDoc, hoTen, ngayDangKy)));
}
