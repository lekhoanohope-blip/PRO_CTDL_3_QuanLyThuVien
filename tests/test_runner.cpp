// Bo kiem thu tu dong (Unit + Integration) - khong phu thuoc giao dien Console.
// Bien dich: g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/Date.cpp src/Validation.cpp
//            src/Models.cpp src/LibraryService.cpp tests/test_runner.cpp -o build/test_runner.exe

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Date.h"
#include "LibraryService.h"
#include "Models.h"
#include "Repository.h"
#include "Validation.h"

using namespace std;
namespace fs = filesystem;

namespace {

const string COLOR_GREEN = "\033[92m";
const string COLOR_RED = "\033[91m";
const string COLOR_CYAN = "\033[96m";
const string COLOR_RESET = "\033[0m";

/// Bat che do mau ANSI cho cua so console Windows 10+ (de in PASS/FAIL co mau).
void enableAnsiColors() {
#ifdef _WIN32
    const DWORD enableVirtualTerminal = 0x0004;
    const HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(output, &mode)) {
        SetConsoleMode(output, mode | enableVirtualTerminal);
    }
#endif
}

/// Lop dem va in ket qua kiem thu.
class TestRunner {
public:
    TestRunner() : m_passed(0), m_failed(0) {}

    void section(const string& name) const {
        cout << '\n' << COLOR_CYAN << "== " << name << " ==" << COLOR_RESET << '\n';
    }

    void check(bool condition, const string& name) {
        if (condition) {
            ++m_passed;
            cout << COLOR_GREEN << "  [PASS] " << COLOR_RESET << name << '\n';
        } else {
            ++m_failed;
            cout << COLOR_RED << "  [FAIL] " << COLOR_RESET << name << '\n';
        }
    }

    int summary() const {
        cout << "\n========================================\n";
        cout << "Tong: " << (m_passed + m_failed) << " | " << COLOR_GREEN << "Pass: " << m_passed
             << COLOR_RESET << " | " << (m_failed > 0 ? COLOR_RED : COLOR_GREEN)
             << "Fail: " << m_failed << COLOR_RESET << '\n';
        return m_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
    }

private:
    int m_passed;
    int m_failed;
};

string readWholeFile(const string& path) {
    ifstream input(path.c_str(), ios::in | ios::binary);
    ostringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}

vector<string> readNonEmptyLines(const string& path) {
    ifstream input(path.c_str());
    vector<string> lines;
    string line;
    while (getline(input, line)) {
        line = Validation::removeCarriageReturn(line);
        if (!Validation::isBlank(line)) {
            lines.push_back(line);
        }
    }
    return lines;
}

void writeFile(const string& path, const string& content) {
    ofstream output(path.c_str(), ios::out | ios::binary | ios::trunc);
    output << content;
}

/// Tao thu muc du lieu tam sach cho moi nhom test.
string prepareDataDirectory(const string& name) {
    const fs::path directory = fs::temp_directory_path() / ("library_test_" + name);
    fs::remove_all(directory);
    fs::create_directories(directory);
    const string dir = directory.string();
    writeFile(dir + "/Admin.txt", "admin|123456\r\nuser1|12345678\r\n");
    writeFile(dir + "/Sach.txt",
              "S001|De Men phieu luu ky|To Hoai|Kim Dong|45000|1941|144|15/03/2025|0\n"
              "S002|Nha gia kim|Paulo Coelho|Hoi Nha van|79000|1988|228|20/03/2025|0\n");
    writeFile(dir + "/BanDoc.txt", "BD001|Nguyen Van An|05/01/2026\n");
    writeFile(dir + "/PhieuMuon.txt", "");
    return dir;
}

// ============================================================================
// 1. Date
// ============================================================================
void testDate(TestRunner& runner) {
    runner.section("Lop Date");
    Date date;
    runner.check(Date::fromString("29/02/2024", date) && date.toString() == "29/02/2024",
                 "29/02/2024 hop le (nam nhuan)");
    runner.check(!Date::fromString("29/02/2025", date), "29/02/2025 khong hop le");
    runner.check(!Date::fromString("31/04/2026", date), "31/04/2026 khong hop le");
    runner.check(!Date::fromString("00/12/2026", date), "00/12/2026 khong hop le");
    runner.check(!Date::fromString("12/13/2026", date), "Thang 13 khong hop le");
    runner.check(!Date::fromString("abc", date), "Chuoi rac khong hop le");
    runner.check(!Date::fromString("01/01/999", date), "Nam 3 chu so khong hop le");
    runner.check(!Date::fromString("1a/01/2026", date), "Ngay chua chu cai khong hop le");
    runner.check(Date::isLeapYear(2000) && !Date::isLeapYear(1900) && Date::isLeapYear(2024),
                 "Quy tac nam nhuan 2000 / 1900 / 2024");

    runner.check(Date(28, 12, 2026).addDays(LOAN_DURATION_DAYS).toString() == "04/01/2027",
                 "28/12/2026 + 7 = 04/01/2027 (chuyen nam)");
    runner.check(Date(25, 2, 2024).addDays(LOAN_DURATION_DAYS).toString() == "03/03/2024",
                 "25/02/2024 + 7 = 03/03/2024 (nam nhuan)");
    runner.check(Date(25, 2, 2026).addDays(LOAN_DURATION_DAYS).toString() == "04/03/2026",
                 "25/02/2026 + 7 = 04/03/2026");
    runner.check(Date(26, 4, 2026).addDays(LOAN_DURATION_DAYS).toString() == "03/05/2026",
                 "26/04/2026 + 7 = 03/05/2026 (thang 30 ngay)");

    runner.check(Date(1, 1, 2026) < Date(2, 1, 2026) && Date(1, 1, 2026) <= Date(1, 1, 2026) &&
                     Date(31, 12, 2025) < Date(1, 1, 2026) && Date(5, 5, 2026) == Date(5, 5, 2026),
                 "Toan tu so sanh <, <=, ==");

    bool threw = false;
    try {
        Date invalid(31, 2, 2026);
        (void)invalid;
    } catch (const invalid_argument&) {
        threw = true;
    }
    runner.check(threw, "Constructor nem exception khi ngay 31/02 khong hop le");
}

// ============================================================================
// 2. Validation + Function Template parseNumberInRange<T>
// ============================================================================
void testValidation(TestRunner& runner) {
    runner.section("Validation & Function Template parseNumberInRange<T>");
    runner.check(Validation::trim("  abc \t\r\n") == "abc", "trim xoa khoang trang 2 dau");
    runner.check(Validation::containsDelimiter("a|b") && !Validation::containsDelimiter("ab"),
                 "Phat hien ky tu '|'");
    runner.check(!Validation::isValidTextField("   ") && !Validation::isValidTextField("x|y") &&
                     Validation::isValidTextField("Sach hay"),
                 "Truong van ban: khong rong, khong chua '|'");
    runner.check(Validation::containsIgnoreCase("Nha Gia Kim", "gIA"),
                 "Tim chuoi con khong phan biet hoa/thuong");
    runner.check(Validation::formatThousands(1250000) == "1.250.000" &&
                     Validation::formatThousands(999) == "999" &&
                     Validation::formatThousands(1000) == "1.000",
                 "Dinh dang so co dau cham hang nghin");

    int intValue = 0;
    long long longValue = 0;
    runner.check(parseNumberInRange<int>(" 42 ", 1, 100, intValue) && intValue == 42,
                 "parseNumberInRange<int> doc ' 42 '");
    runner.check(!parseNumberInRange<int>("12a", 1, 100, intValue), "Tu choi chuoi co chu cai");
    runner.check(!parseNumberInRange<int>("-5", 1, 100, intValue), "Tu choi so am khi min = 1");
    runner.check(!parseNumberInRange<int>("0", 1, 100, intValue), "Tu choi so 0 khi min = 1");
    runner.check(!parseNumberInRange<int>("101", 1, 100, intValue), "Tu choi vuot bien tren");
    runner.check(!parseNumberInRange<int>("", 1, 100, intValue) &&
                     !parseNumberInRange<int>("+", 1, 100, intValue),
                 "Tu choi chuoi rong / chi co dau");
    runner.check(!parseNumberInRange<int>("99999999999", 1, numeric_limits<int>::max(), intValue),
                 "Tu choi tran so kieu int");
    runner.check(parseNumberInRange<long long>("9223372036854775807", 1,
                                               numeric_limits<long long>::max(), longValue) &&
                     longValue == numeric_limits<long long>::max(),
                 "parseNumberInRange<long long> doc gia tri lon nhat");
    runner.check(!parseNumberInRange<long long>("9223372036854775808", 1,
                                                numeric_limits<long long>::max(), longValue),
                 "Tu choi tran so kieu long long");
}

// ============================================================================
// 3. Entity & Models
// ============================================================================
void testModels(TestRunner& runner) {
    runner.section("Entity & cac lop thuc the (Admin, Book, Reader, Loan)");
    const Book book("S100", "Ten sach", "Tac gia", "NXB", 125000, 2020, 300, Date(1, 2, 2026), 7);
    Book parsedBook;
    runner.check(Book::fromFileLine(book.serialize(), parsedBook) &&
                     parsedBook.serialize() == book.serialize() && parsedBook.getTinhTrang() == 7,
                 "Book: serialize -> fromFileLine giu nguyen 100%");
    runner.check(Book::fromFileLine(book.serialize() + "\r", parsedBook),
                 "Book: doc duoc dong co CRLF");
    runner.check(!Book::fromFileLine("S1|Ten|TG|NXB|1000|2020|100|01/01/2026", parsedBook),
                 "Book: tu choi dong thieu cot");
    runner.check(!Book::fromFileLine("S1|Ten|TG|NXB|abc|2020|100|01/01/2026|0", parsedBook),
                 "Book: tu choi gia ban khong phai so");
    runner.check(!Book::fromFileLine("S1|Ten|TG|NXB|-5|2020|100|01/01/2026|0", parsedBook),
                 "Book: tu choi gia ban am");
    runner.check(!Book::fromFileLine("S1|Ten|TG|NXB|1000|2020|100|32/01/2026|0", parsedBook),
                 "Book: tu choi ngay nhap kho sai");
    runner.check(!Book::fromFileLine("|Ten|TG|NXB|1000|2020|100|01/01/2026|0", parsedBook),
                 "Book: tu choi ma sach rong");

    const Reader reader("BD9", "Nguyen Van A", Date(3, 3, 2026));
    Reader parsedReader;
    runner.check(Reader::fromFileLine(reader.serialize(), parsedReader) &&
                     parsedReader.serialize() == reader.serialize(),
                 "Reader: round-trip");

    const Loan loan(5, "BD9", "S100", Date(1, 3, 2026), Date(8, 3, 2026), LOAN_STATUS_BORROWING);
    Loan parsedLoan;
    runner.check(Loan::fromFileLine(loan.serialize(), parsedLoan) &&
                     parsedLoan.serialize() == loan.serialize(),
                 "Loan: round-trip");
    runner.check(!Loan::fromFileLine("5|BD9|S100|01/03/2026|08/03/2026|2", parsedLoan),
                 "Loan: tu choi tinh trang khac 0/1");

    const Admin admin("user1", "12345678");
    Admin parsedAdmin;
    runner.check(Admin::fromFileLine(admin.serialize(), parsedAdmin) &&
                     parsedAdmin.checkPassword("12345678") && !parsedAdmin.checkPassword("x"),
                 "Admin: round-trip & kiem tra mat khau");

    vector<unique_ptr<Entity>> entities;
    entities.push_back(unique_ptr<Entity>(new Admin(admin)));
    entities.push_back(unique_ptr<Entity>(new Book(book)));
    entities.push_back(unique_ptr<Entity>(new Reader(reader)));
    entities.push_back(unique_ptr<Entity>(new Loan(loan)));
    string types;
    for (const unique_ptr<Entity>& entity : entities) {
        types += entity->getEntityType() + ";";
    }
    runner.check(types == "Admin;Sach;BanDoc;PhieuMuon;",
                 "Da hinh: goi getEntityType() qua con tro lop co so Entity");
}

// ============================================================================
// 4. Class Template Repository<T, KeyType>
// ============================================================================
void testRepository(TestRunner& runner) {
    runner.section("Class Template Repository<T, KeyType>");
    Repository<Book, string> books;
    const Book first("A1", "Lap trinh C++", "Tac gia A", "NXB", 1000, 2020, 10, Date(1, 1, 2026),
                     0);
    const Book second("A2", "Cau truc du lieu", "Tac gia B", "NXB", 2000, 2021, 20,
                      Date(1, 1, 2026), 0);
    runner.check(books.add(first) && books.add(second) && books.size() == 2, "Them 2 phan tu");
    runner.check(!books.add(first), "Tu choi khoa trung");
    runner.check(books.exists("A1") && books.findByKey("A2") != nullptr &&
                     books.findByKey("A9") == nullptr,
                 "exists / findByKey qua std::map");
    runner.check(books.findWhere([](const Book& b) {
                          return Validation::containsIgnoreCase(b.getTenSach(), "c++");
                      }).size() == 1,
                 "findWhere<Predicate> loc theo dieu kien");

    Repository<Book, string> copy = books;
    copy.findByKey("A1")->setTinhTrang(9);
    runner.check(books.findByKey("A1")->getTinhTrang() == 0 &&
                     copy.findByKey("A1")->getTinhTrang() == 9,
                 "Copy constructor tao ban sao doc lap (dung cho rollback)");

    runner.check(books.removeByKey("A1") && !books.exists("A1") && books.size() == 1 &&
                     books.findByKey("A2") != nullptr,
                 "removeByKey xoa O(1), phan tu con lai van tra cuu duoc");
    runner.check(!books.removeByKey("A1"), "Xoa khoa khong ton tai tra ve false");

    Repository<Loan, int> loans;
    runner.check(loans.add(Loan(3, "BD1", "S1", Date(1, 1, 2026), Date(8, 1, 2026), 1)) &&
                     loans.exists(3) && !loans.exists(4),
                 "Repository<Loan, int> dung khoa so nguyen");

    const string dir = prepareDataDirectory("repository");
    const string path = dir + "/Sach.txt";
    writeFile(path,
              "\r\nB1|Ten 1|TG|NXB|1000|2020|10|01/01/2026|0\r\n\r\nDONG LOI\r\n"
              "B2|Ten 2|TG|NXB|2000|2020|10|01/01/2026|0");
    Repository<Book, string> loaded;
    size_t skipped = 0;
    runner.check(loaded.loadFromFile(path, skipped) && loaded.size() == 2 && skipped == 1,
                 "loadFromFile: xu ly CRLF, dong trong, bo qua dong loi");

    const Book third("B3", "Ten 3", "TG", "NXB", 3000, 2020, 10, Date(1, 1, 2026), 0);
    runner.check(loaded.appendToFile(path, third), "appendToFile ghi noi thanh cong");
    const vector<string> lines = readNonEmptyLines(path);
    runner.check(lines.size() == 4 && lines.back() == third.serialize(),
                 "appendToFile tu them '\\n' khi file thieu xuong dong cuoi");

    Repository<Book, string> reloaded;
    loaded.add(third);
    runner.check(loaded.saveAllToFile(path) && reloaded.loadFromFile(path, skipped) &&
                     reloaded.size() == 3 && skipped == 0 &&
                     readWholeFile(path) == "B1|Ten 1|TG|NXB|1000|2020|10|01/01/2026|0\n"
                                            "B2|Ten 2|TG|NXB|2000|2020|10|01/01/2026|0\n"
                                            "B3|Ten 3|TG|NXB|3000|2020|10|01/01/2026|0\n",
                 "saveAllToFile ghi de va tai lai khop 100%");
    size_t ignored = 0;
    runner.check(!reloaded.loadFromFile(dir + "/khong_ton_tai.txt", ignored),
                 "loadFromFile tra ve false khi file khong ton tai");
}

// ============================================================================
// 5. LibraryService - End to End
// ============================================================================
void testLibraryService(TestRunner& runner) {
    runner.section("LibraryService - Dang nhap");
    const string dir = prepareDataDirectory("service");
    LibraryService service(dir);
    runner.check(service.loadAll().isSuccess(), "loadAll nap 4 file thanh cong");
    runner.check(service.authenticate("user1", "12345678"), "Dang nhap dung user/password");
    runner.check(!service.authenticate("user1", "sai"), "Sai password bi tu choi");
    runner.check(!service.authenticate("khongco", "123456"), "User khong ton tai bi tu choi");

    LibraryService missing(dir + "/khong_co_thu_muc");
    runner.check(!missing.loadAll().isSuccess(), "Thieu Admin.txt -> loadAll that bai");

    runner.section("LibraryService - Quan li sach");
    const Date today = Date::today();
    const Book newBook("S100", "Lap trinh C++ nang cao", "Nguyen Van B", "Giao duc", 150000, 2024,
                       350, today, 99);
    runner.check(service.addBook(newBook).isSuccess(), "Them sach moi thanh cong");
    runner.check(readNonEmptyLines(dir + "/Sach.txt").back() ==
                     "S100|Lap trinh C++ nang cao|Nguyen Van B|Giao duc|150000|2024|350|" +
                         today.toString() + "|0",
                 "Sach moi duoc ghi noi vao cuoi Sach.txt voi tinh trang = 0");
    const ServiceResult duplicate = service.addBook(newBook);
    runner.check(!duplicate.isSuccess() &&
                     duplicate.getMessage().find("Sach da ton tai") != string::npos,
                 "Them trung ma sach -> 'Sach da ton tai'");
    runner.check(!service.addBook(Book("S101", "T", "TG", "NXB", 0, 2020, 10, today, 0))
                      .isSuccess(),
                 "Chan gia ban = 0");
    runner.check(!service.addBook(Book("S101", "T", "TG", "NXB", 1000, 2020, 0, today, 0))
                      .isSuccess(),
                 "Chan so trang = 0");
    runner.check(!service.addBook(Book("S101", "T", "TG", "NXB", 1000, today.getYear() + 1, 10,
                                       today, 0))
                      .isSuccess(),
                 "Chan nam phat hanh o tuong lai");
    runner.check(!service.addBook(Book("S101", "T", "TG", "NXB", 1000, 2020, 10,
                                       today.addDays(1), 0))
                      .isSuccess(),
                 "Chan ngay nhap kho o tuong lai");
    runner.check(!service.addBook(Book("S1|01", "T", "TG", "NXB", 1000, 2020, 10, today, 0))
                      .isSuccess(),
                 "Chan ma sach chua ky tu '|'");
    runner.check(!service.bookExists("S101"), "Cac lan them loi khong lam thay doi du lieu");

    runner.check(service.findBookByCode("S002") != nullptr, "Tim theo ma sach (O(log n))");
    runner.check(service.searchBooksByTitle("NHA GIA").size() == 1,
                 "Tim theo ten sach khong phan biet hoa/thuong");
    runner.check(service.searchBooksByAuthor("to hoai").size() == 1, "Tim theo tac gia");
    runner.check(service.searchBooksByTitle("khong co").empty(), "Tim khong thay tra ve rong");

    runner.section("LibraryService - Quan li ban doc");
    runner.check(service.addReader(Reader("BD002", "Tran Thi Binh", today)).isSuccess(),
                 "Them ban doc moi thanh cong");
    runner.check(readNonEmptyLines(dir + "/BanDoc.txt").size() == 2,
                 "Ban doc moi duoc ghi noi vao BanDoc.txt");
    runner.check(!service.addReader(Reader("BD002", "Ten khac", today)).isSuccess(),
                 "Chan trung ma ban doc");
    runner.check(!service.addReader(Reader("BD003", "  ", today)).isSuccess(),
                 "Chan ho ten rong");

    runner.section("LibraryService - Muon sach");
    int soPhieu = 0;
    runner.check(service.getNextLoanNumber() == FIRST_LOAN_NUMBER, "So phieu dau tien = 1");
    runner.check(service.borrowBook("S100", "BD002", soPhieu).isSuccess() && soPhieu == 1,
                 "Muon sach tao phieu so 1");
    const Loan* loan = service.findLoanByNumber(1);
    runner.check(loan != nullptr && loan->getNgayMuon() == today &&
                     loan->getNgayPhaiTra() == today.addDays(LOAN_DURATION_DAYS) &&
                     loan->getTinhTrang() == LOAN_STATUS_BORROWING,
                 "Ngay muon = hom nay, ngay phai tra = +7, tinh trang = 1");
    runner.check(service.findBookByCode("S100")->getTinhTrang() == 1,
                 "Tinh trang sach = so phieu muon");
    runner.check(service.borrowBook("S001", "BD001", soPhieu).isSuccess() && soPhieu == 2,
                 "So phieu tiep theo tang len 2");
    runner.check(!service.borrowBook("S100", "BD001", soPhieu).isSuccess(),
                 "Chan muon sach dang duoc muon");
    runner.check(!service.borrowBook("S002", "BD999", soPhieu).isSuccess(),
                 "Chan muon khi ma ban doc khong ton tai");
    runner.check(!service.borrowBook("S999", "BD001", soPhieu).isSuccess(),
                 "Chan muon khi ma sach khong ton tai");
    const ServiceResult removeBorrowed = service.removeBook("S100");
    const string expectedMessage = "Khong the xoa sach do sach dang duoc muon";
    runner.check(!removeBorrowed.isSuccess() &&
                     removeBorrowed.getMessage().find(expectedMessage) != string::npos,
                 "Chan xoa sach dang duoc muon");

    {
        LibraryService reloaded(dir);
        reloaded.loadAll();
        runner.check(reloaded.getAllLoans().size() == 2 &&
                         reloaded.findBookByCode("S100")->getTinhTrang() == 1 &&
                         reloaded.findBookByCode("S001")->getTinhTrang() == 2,
                     "Tai lai tu file: Sach.txt & PhieuMuon.txt dong bo");
    }

    runner.section("LibraryService - Tra sach & Xoa sach");
    runner.check(service.returnBook(1).isSuccess(), "Tra sach phieu so 1 thanh cong");
    runner.check(service.findLoanByNumber(1)->getTinhTrang() == LOAN_STATUS_RETURNED &&
                     service.findBookByCode("S100")->getTinhTrang() == BOOK_STATUS_AVAILABLE,
                 "Phieu va sach deu ve tinh trang 0");
    runner.check(!service.returnBook(1).isSuccess(), "Chan tra lai phieu da tra");
    runner.check(!service.returnBook(99).isSuccess(), "Chan tra phieu khong ton tai");
    {
        LibraryService reloaded(dir);
        reloaded.loadAll();
        runner.check(reloaded.findLoanByNumber(1)->getTinhTrang() == LOAN_STATUS_RETURNED &&
                         reloaded.findBookByCode("S100")->isAvailable(),
                     "Tai lai tu file sau khi tra sach khop");
    }
    runner.check(service.removeBook("S100").isSuccess(), "Xoa sach da tra thanh cong");
    runner.check(readWholeFile(dir + "/Sach.txt").find("S100|") == string::npos &&
                     readNonEmptyLines(dir + "/Sach.txt").size() == 2,
                 "Sach.txt da duoc ghi de, khong con sach S100");
    runner.check(!service.removeBook("S100").isSuccess(), "Xoa sach khong ton tai bao loi");

    runner.section("LibraryService - Rollback khi ghi file loi");
    fs::remove(dir + "/PhieuMuon.txt");
    fs::create_directories(dir + "/PhieuMuon.txt");  // bien file thanh thu muc -> ghi that bai
    const size_t loanCountBefore = service.getAllLoans().size();
    runner.check(!service.borrowBook("S002", "BD001", soPhieu).isSuccess(),
                 "Muon sach that bai khi khong ghi duoc PhieuMuon.txt");
    runner.check(service.getAllLoans().size() == loanCountBefore &&
                     service.findBookByCode("S002")->isAvailable(),
                 "RAM duoc rollback: khong them phieu, sach van san sang");
    bool isBookRestoredOnDisk = false;
    for (const string& line : readNonEmptyLines(dir + "/Sach.txt")) {
        if (line.rfind("S002|", 0) == 0) {
            isBookRestoredOnDisk = (line.substr(line.size() - 2) == "|0");
        }
    }
    runner.check(isBookRestoredOnDisk, "Sach.txt duoc ghi lai trang thai cu (S002 tinh trang 0)");
    fs::remove_all(fs::temp_directory_path() / "library_test_service");
    fs::remove_all(fs::temp_directory_path() / "library_test_repository");
}

}  // namespace

int main() {
    enableAnsiColors();
    TestRunner runner;
    cout << "BO KIEM THU TU DONG - PRO_CTDL_3 (QUAN LY THU VIEN)\n";
    testDate(runner);
    testValidation(runner);
    testModels(runner);
    testRepository(runner);
    testLibraryService(runner);
    return runner.summary();
}
