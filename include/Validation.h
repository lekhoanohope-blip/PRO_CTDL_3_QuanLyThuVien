#ifndef LIBRARY_VALIDATION_H
#define LIBRARY_VALIDATION_H

#include <limits>
#include <string>
#include <vector>

/// Ky tu phan cach cac truong trong file du lieu .txt.
constexpr char FIELD_DELIMITER = '|';
/// Co so he thap phan dung khi doc so nguyen.
constexpr int DECIMAL_BASE = 10;

/// Lop tien ich chuan hoa va kiem tra du lieu nhap vao.
class Validation {
public:
    /// Xoa khoang trang (space, tab, CR, LF) o dau va cuoi chuoi.
    static std::string trim(const std::string& text);

    /// Kiem tra chuoi rong hoac chi gom khoang trang.
    static bool isBlank(const std::string& text);

    /// Kiem tra chuoi co chua ky tu phan cach '|' hay khong.
    static bool containsDelimiter(const std::string& text);

    /// Truong van ban hop le: khong rong va khong chua '|'.
    static bool isValidTextField(const std::string& text);

    /// Chuyen chuoi ve chu thuong (ASCII).
    static std::string toLower(const std::string& text);

    /// Kiem tra keyword co nam trong text hay khong (khong phan biet hoa/thuong).
    static bool containsIgnoreCase(const std::string& text, const std::string& keyword);

    /// Tach mot dong thanh cac truong theo ky tu phan cach.
    static std::vector<std::string> splitLine(const std::string& line, char delimiter);

    /// Xoa ky tu '\r' o cuoi dong (file CRLF cua Windows).
    static std::string removeCarriageReturn(const std::string& line);

    /// Dinh dang so nguyen co dau cham phan cach hang nghin (vd: 125.000).
    static std::string formatThousands(long long value);
};

/// Function template: doc mot so nguyen kieu T tu chuoi va kiem tra nam trong [minVal, maxVal].
/// Tu choi chuoi rong, chu cai, ky tu la va so bi tran kieu du lieu.
template <typename T>
bool parseNumberInRange(const std::string& raw, T minVal, T maxVal, T& outVal) {
    const std::string text = Validation::trim(raw);
    if (text.empty()) {
        return false;
    }

    std::size_t position = 0;
    bool isNegative = false;
    if (text[position] == '-' || text[position] == '+') {
        isNegative = (text[position] == '-');
        ++position;
        if (position == text.size()) {
            return false;
        }
    }

    const T base = static_cast<T>(DECIMAL_BASE);
    T value = 0;
    for (; position < text.size(); ++position) {
        const char character = text[position];
        if (character < '0' || character > '9') {
            return false;
        }
        const T digit = static_cast<T>(character - '0');
        if (!isNegative) {
            if (value > (std::numeric_limits<T>::max() - digit) / base) {
                return false;
            }
            value = value * base + digit;
        } else {
            if (value < (std::numeric_limits<T>::min() + digit) / base) {
                return false;
            }
            value = value * base - digit;
        }
    }

    if (value < minVal || value > maxVal) {
        return false;
    }
    outVal = value;
    return true;
}

#endif  // LIBRARY_VALIDATION_H
