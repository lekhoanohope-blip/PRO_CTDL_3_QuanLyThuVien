#ifndef LIBRARY_DATE_H
#define LIBRARY_DATE_H

#include <string>

/// So ngay toi thieu cua mot thang / ngay dau tien cua thang.
constexpr int FIRST_DAY_OF_MONTH = 1;
/// Thang dau tien va thang cuoi cung trong nam.
constexpr int FIRST_MONTH = 1;
constexpr int LAST_MONTH = 12;
/// Gioi han nam hop le cua lop Date (dinh dang yyyy 4 chu so).
constexpr int MIN_VALID_YEAR = 1000;
constexpr int MAX_VALID_YEAR = 9999;

/// Lop gia tri dai dien cho mot ngay lich (dd/mm/yyyy).
/// Dam bao luon hop le theo lich thuc te, ke ca nam nhuan.
class Date {
public:
    /// Tao ngay mac dinh 01/01/2000.
    Date();

    /// Tao ngay tu ngay/thang/nam. Nem std::invalid_argument neu ngay khong hop le.
    Date(int day, int month, int year);

    /// Lay ngay hien tai cua he thong.
    static Date today();

    /// Kiem tra nam nhuan theo lich Gregory.
    static bool isLeapYear(int year);

    /// So ngay cua thang trong nam cho truoc.
    static int daysInMonth(int month, int year);

    /// Kiem tra bo (ngay, thang, nam) co hop le hay khong.
    static bool isValid(int day, int month, int year);

    /// Doc ngay tu chuoi dd/mm/yyyy. Tra ve false neu sai dinh dang hoac ngay khong ton tai.
    static bool fromString(const std::string& text, Date& outDate);

    /// Tra ve ngay moi sau khi cong them so ngay (days >= 0).
    Date addDays(int days) const;

    /// Chuyen ngay thanh chuoi dd/mm/yyyy.
    std::string toString() const;

    int getDay() const;
    int getMonth() const;
    int getYear() const;

    bool operator==(const Date& other) const;
    bool operator!=(const Date& other) const;
    bool operator<(const Date& other) const;
    bool operator<=(const Date& other) const;
    bool operator>(const Date& other) const;
    bool operator>=(const Date& other) const;

private:
    int m_day;
    int m_month;
    int m_year;
};

#endif  // LIBRARY_DATE_H
