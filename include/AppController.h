#ifndef LIBRARY_APP_CONTROLLER_H
#define LIBRARY_APP_CONTROLLER_H

#include <string>
#include <vector>

#include "ConsoleUI.h"
#include "LibraryService.h"

/// So lan dang nhap sai toi da truoc khi tu dong thoat.
constexpr int MAX_LOGIN_ATTEMPTS = 3;

/// Lop dieu phoi luong chuong trinh: Dang nhap -> Menu chinh -> Menu con.
/// Ket noi tang giao dien (ConsoleUI) voi tang nghiep vu (LibraryService).
class AppController {
public:
    AppController(LibraryService& service, ConsoleUI& ui);

    /// Chay chuong trinh. startupMessage: thong tin nap du lieu hien o man hinh dang nhap.
    /// Tra ve ma thoat cua chuong trinh.
    int run(const std::string& startupMessage);

private:
    enum class MainMenuOption { EXIT = 0, BOOKS = 1, LOANS = 2, READERS = 3 };
    enum class BookMenuOption { BACK = 0, DISPLAY = 1, ADD = 2, REMOVE = 3, SEARCH = 4 };
    enum class SearchOption { BACK = 0, BY_CODE = 1, BY_TITLE = 2, BY_AUTHOR = 3 };
    enum class LoanMenuOption { BACK = 0, DISPLAY = 1, BORROW = 2, RETURN = 3 };
    enum class ReaderMenuOption { BACK = 0, DISPLAY = 1, ADD = 2 };
    enum class ContinueOption { EXIT_PROGRAM = 0, CONTINUE = 1 };

    // ---- Luong chinh ----
    bool login(const std::string& startupMessage);
    void runMainMenu();
    void runBookMenu();
    void runLoanMenu();
    void runReaderMenu();

    /// Doc lua chon menu trong [0, maxOption]. Tra ve -1 neu sai, 0 neu nhan ESC.
    int readMenuChoice(int maxOption) const;
    /// Hoi nguoi dung tiep tuc chuc nang khac hay thoat chuong trinh.
    void askContinueOrExit();
    /// Xu ly ket qua nhap lieu: tra ve true neu hop le, nguoc lai in thong bao huy.
    bool isInputAccepted(InputResult result) const;
    /// In ket qua nghiep vu (xanh la neu thanh cong, do neu loi).
    void printResult(const ServiceResult& result) const;

    // ---- Quan li sach ----
    void displayBooks() const;
    void addBook();
    void removeBook();
    void searchBooks() const;
    void printBookTable(const std::vector<const Book*>& books) const;

    // ---- Quan li phieu muon ----
    void displayLoans() const;
    void borrowBook();
    void returnBook();
    void printLoanTable(const std::vector<const Loan*>& loans) const;

    // ---- Quan li ban doc ----
    void displayReaders() const;
    void addReader();
    void printReaderTable(const std::vector<const Reader*>& readers) const;

    LibraryService& m_service;
    ConsoleUI& m_ui;
    bool m_isRunning;
    std::string m_currentUser;
};

#endif  // LIBRARY_APP_CONTROLLER_H
