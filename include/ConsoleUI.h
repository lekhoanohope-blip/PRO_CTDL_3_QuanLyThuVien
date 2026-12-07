#ifndef LIBRARY_CONSOLE_UI_H
#define LIBRARY_CONSOLE_UI_H

#include <string>
#include <vector>

/// Bang mau Windows Console (gia tri thuoc tinh cua SetConsoleTextAttribute).
enum class ConsoleColor {
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    YELLOW = 6,
    LIGHT_GRAY = 7,
    GRAY = 8,
    LIGHT_BLUE = 9,
    LIGHT_GREEN = 10,
    LIGHT_CYAN = 11,
    LIGHT_RED = 12,
    LIGHT_MAGENTA = 13,
    LIGHT_YELLOW = 14,
    WHITE = 15,
    WHITE_ON_BLUE = 0x1F
};

/// Ket qua cua mot lan nhap lieu.
enum class InputResult {
    ACCEPTED,   ///< Du lieu hop le.
    CANCELLED,  ///< Nguoi dung nhan ESC de huy.
    INVALID     ///< Du lieu sai rang buoc (da in thong bao loi).
};

/// Mot o trong bang hien thi: noi dung + mau chu.
struct TableCell {
    std::string text;
    ConsoleColor color;
};

/// Lop giao dien Console: mau sac, khung tieu de, bang, nhap lieu (che mat khau, ESC).
/// Moi lenh phu thuoc Windows (<windows.h>, <conio.h>) chi nam trong ConsoleUI.cpp.
class ConsoleUI {
public:
    ConsoleUI();
    ~ConsoleUI();
    ConsoleUI(const ConsoleUI&) = delete;
    ConsoleUI& operator=(const ConsoleUI&) = delete;

    /// Doi mau chu cho cac lan in tiep theo.
    void setColor(ConsoleColor color) const;
    /// Tra ve mau mac dinh (xam nhat tren nen den).
    void resetColor() const;
    /// Xoa man hinh.
    void clearScreen() const;
    /// Dat tieu de cua so console.
    void setWindowTitle(const std::string& title) const;

    /// In khung dau '*' kem tieu de o giua (vd: DANG NHAP HE THONG).
    void printTitleBox(const std::string& title) const;
    /// In 1 dong voi mau chi dinh.
    void printLine(const std::string& text, ConsoleColor color) const;
    void printEmptyLine() const;
    /// Thong bao thanh cong (xanh la).
    void printSuccess(const std::string& message) const;
    /// Thong bao loi (do).
    void printError(const std::string& message) const;
    /// Canh bao (vang).
    void printWarning(const std::string& message) const;
    /// Thong tin (xanh lo).
    void printInfo(const std::string& message) const;
    /// Goi y phim tat (xam).
    void printHint(const std::string& message) const;
    /// In 1 muc menu dang [key] text.
    void printMenuItem(const std::string& key, const std::string& text) const;

    /// In bang can cot: tieu de chu trang nen xanh duong, duong ke mau xam.
    void printTable(const std::vector<std::string>& headers, const std::vector<int>& widths,
                    const std::vector<std::vector<TableCell>>& rows) const;

    /// Doc 1 dong tu ban phim. isMasked = true thi hien '*' (nhap mat khau).
    /// Ho tro Backspace, bo qua phim mui ten / F1-F12.
    /// Tra ve false neu nguoi dung nhan ESC.
    bool readLine(const std::string& prompt, std::string& outText, bool isMasked = false) const;

    /// Cho nguoi dung nhan 1 phim bat ky.
    void waitForKey() const;

    /// Function template: doc 1 truong va kiem tra bang parser (bool parser(raw, outValue)).
    /// Neu sai rang buoc thi in errorMessage va tra ve INVALID de huy chuc nang.
    template <typename T, typename Parser>
    InputResult readValidatedField(const std::string& prompt, Parser parser, T& outValue,
                                   const std::string& errorMessage) const {
        std::string raw;
        if (!readLine(prompt, raw)) {
            return InputResult::CANCELLED;
        }
        if (!parser(raw, outValue)) {
            printError(errorMessage);
            return InputResult::INVALID;
        }
        return InputResult::ACCEPTED;
    }

    /// Cat chuoi cho vua do rong cot (them "..." neu qua dai).
    static std::string fitText(const std::string& text, int width);

private:
    /// Doc 1 phim (khong hien thi). Tra ve ma phim.
    int readKey() const;
};

#endif  // LIBRARY_CONSOLE_UI_H
