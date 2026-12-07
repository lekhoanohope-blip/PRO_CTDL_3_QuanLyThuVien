#include "Date.h"

#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

#include "Validation.h"

using namespace std;

namespace {

constexpr int DEFAULT_DAY = 1;
constexpr int DEFAULT_MONTH = 1;
constexpr int DEFAULT_YEAR = 2000;

constexpr int FEBRUARY = 2;
constexpr int APRIL = 4;
constexpr int JUNE = 6;
constexpr int SEPTEMBER = 9;
constexpr int NOVEMBER = 11;

constexpr int DAYS_IN_LONG_MONTH = 31;
constexpr int DAYS_IN_SHORT_MONTH = 30;
constexpr int DAYS_IN_FEBRUARY_LEAP = 29;
constexpr int DAYS_IN_FEBRUARY_COMMON = 28;

constexpr int LEAP_CYCLE = 4;
constexpr int CENTURY_CYCLE = 100;
constexpr int GREGORIAN_CYCLE = 400;

constexpr int TM_BASE_YEAR = 1900;
constexpr int TM_MONTH_OFFSET = 1;

constexpr char DATE_SEPARATOR = '/';
constexpr size_t DATE_PARTS = 3;
constexpr size_t DAY_PART = 0;
constexpr size_t MONTH_PART = 1;
constexpr size_t YEAR_PART = 2;
constexpr size_t MAX_DAY_MONTH_DIGITS = 2;
constexpr size_t YEAR_DIGITS = 4;
constexpr int TWO_DIGIT_WIDTH = 2;
constexpr int FOUR_DIGIT_WIDTH = 4;

}  // namespace

Date::Date() : m_day(DEFAULT_DAY), m_month(DEFAULT_MONTH), m_year(DEFAULT_YEAR) {}

Date::Date(int day, int month, int year) : m_day(day), m_month(month), m_year(year) {
    if (!isValid(day, month, year)) {
        throw invalid_argument("Ngay khong hop le");
    }
}

Date Date::today() {
    const time_t now = time(nullptr);
    tm localTime = {};
#ifdef _MSC_VER
    localtime_s(&localTime, &now);
#else
    localTime = *localtime(&now);
#endif
    return Date(localTime.tm_mday, localTime.tm_mon + TM_MONTH_OFFSET,
                localTime.tm_year + TM_BASE_YEAR);
}

bool Date::isLeapYear(int year) {
    return (year % LEAP_CYCLE == 0 && year % CENTURY_CYCLE != 0) || (year % GREGORIAN_CYCLE == 0);
}

int Date::daysInMonth(int month, int year) {
    if (month == FEBRUARY) {
        return isLeapYear(year) ? DAYS_IN_FEBRUARY_LEAP : DAYS_IN_FEBRUARY_COMMON;
    }
    if (month == APRIL || month == JUNE || month == SEPTEMBER || month == NOVEMBER) {
        return DAYS_IN_SHORT_MONTH;
    }
    return DAYS_IN_LONG_MONTH;
}

bool Date::isValid(int day, int month, int year) {
    if (year < MIN_VALID_YEAR || year > MAX_VALID_YEAR) {
        return false;
    }
    if (month < FIRST_MONTH || month > LAST_MONTH) {
        return false;
    }
    return day >= FIRST_DAY_OF_MONTH && day <= daysInMonth(month, year);
}

bool Date::fromString(const string& text, Date& outDate) {
    const vector<string> parts = Validation::splitLine(Validation::trim(text), DATE_SEPARATOR);
    if (parts.size() != DATE_PARTS) {
        return false;
    }
    if (parts[DAY_PART].empty() || parts[DAY_PART].size() > MAX_DAY_MONTH_DIGITS ||
        parts[MONTH_PART].empty() || parts[MONTH_PART].size() > MAX_DAY_MONTH_DIGITS ||
        parts[YEAR_PART].size() != YEAR_DIGITS) {
        return false;
    }

    int day = 0;
    int month = 0;
    int year = 0;
    if (!parseNumberInRange<int>(parts[DAY_PART], FIRST_DAY_OF_MONTH, DAYS_IN_LONG_MONTH, day) ||
        !parseNumberInRange<int>(parts[MONTH_PART], FIRST_MONTH, LAST_MONTH, month) ||
        !parseNumberInRange<int>(parts[YEAR_PART], MIN_VALID_YEAR, MAX_VALID_YEAR, year)) {
        return false;
    }
    if (!isValid(day, month, year)) {
        return false;
    }
    outDate = Date(day, month, year);
    return true;
}

Date Date::addDays(int days) const {
    int day = m_day;
    int month = m_month;
    int year = m_year;
    for (int step = 0; step < days; ++step) {
        ++day;
        if (day > daysInMonth(month, year)) {
            day = FIRST_DAY_OF_MONTH;
            ++month;
            if (month > LAST_MONTH) {
                month = FIRST_MONTH;
                ++year;
            }
        }
    }
    return Date(day, month, year);
}

string Date::toString() const {
    ostringstream stream;
    stream << setfill('0') << setw(TWO_DIGIT_WIDTH) << m_day << DATE_SEPARATOR
           << setw(TWO_DIGIT_WIDTH) << m_month << DATE_SEPARATOR
           << setw(FOUR_DIGIT_WIDTH) << m_year;
    return stream.str();
}

int Date::getDay() const {
    return m_day;
}

int Date::getMonth() const {
    return m_month;
}

int Date::getYear() const {
    return m_year;
}

bool Date::operator==(const Date& other) const {
    return m_day == other.m_day && m_month == other.m_month && m_year == other.m_year;
}

bool Date::operator!=(const Date& other) const {
    return !(*this == other);
}

bool Date::operator<(const Date& other) const {
    if (m_year != other.m_year) {
        return m_year < other.m_year;
    }
    if (m_month != other.m_month) {
        return m_month < other.m_month;
    }
    return m_day < other.m_day;
}

bool Date::operator<=(const Date& other) const {
    return !(other < *this);
}

bool Date::operator>(const Date& other) const {
    return other < *this;
}

bool Date::operator>=(const Date& other) const {
    return !(*this < other);
}
