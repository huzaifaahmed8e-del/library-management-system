#include "Date.h"
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cmath>

// ---- Julian Day Number helpers (used for accurate date-difference math) ----
long Date::toJulianDayNumber(int d, int m, int y) {
    int a = (14 - m) / 12;
    int yy = y + 4800 - a;
    int mm = m + 12 * a - 3;
    return d + (153 * mm + 2) / 5 + 365L * yy + yy / 4 - yy / 100 + yy / 400 - 32045;
}

void Date::fromJulianDayNumber(long jdn, int &d, int &m, int &y) {
    long a = jdn + 32044;
    long b = (4 * a + 3) / 146097;
    long c = a - (146097 * b) / 4;
    long dd = (4 * c + 3) / 1461;
    long e = c - (1461 * dd) / 4;
    long mm = (5 * e + 2) / 153;

    d = (int)(e - (153 * mm + 2) / 5 + 1);
    m = (int)(mm + 3 - 12 * (mm / 10));
    y = (int)(100 * b + dd - 4800 + mm / 10);
}

Date::Date() {
    *this = getCurrentDate();
}

Date::Date(int d, int m, int y) : day(d), month(m), year(y) {}

int Date::getDay() const { return day; }
int Date::getMonth() const { return month; }
int Date::getYear() const { return year; }

void Date::setDate(int d, int m, int y) {
    day = d;
    month = m;
    year = y;
}

bool Date::isValid() const {
    if (year < 2000 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1) return false;

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (leap) daysInMonth[1] = 29;

    return day <= daysInMonth[month - 1];
}

Date Date::addDays(int days) const {
    long jdn = toJulianDayNumber(day, month, year) + days;
    int d, m, y;
    fromJulianDayNumber(jdn, d, m, y);
    return Date(d, m, y);
}

int Date::operator-(const Date &other) const {
    return (int)(toJulianDayNumber(day, month, year) - toJulianDayNumber(other.day, other.month, other.year));
}

bool Date::operator<(const Date &other) const {
    return toJulianDayNumber(day, month, year) < toJulianDayNumber(other.day, other.month, other.year);
}

bool Date::operator==(const Date &other) const {
    return day == other.day && month == other.month && year == other.year;
}

std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << day << "-"
        << std::setfill('0') << std::setw(2) << month << "-"
        << year;
    return oss.str();
}

std::ostream& operator<<(std::ostream &os, const Date &d) {
    os << d.toString();
    return os;
}

Date Date::getCurrentDate() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    return Date(ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year);
}

Date Date::fromString(const std::string &s) {
    // Expects DD-MM-YYYY
    int d, m, y;
    char dash;
    std::istringstream iss(s);
    iss >> d >> dash >> m >> dash >> y;
    return Date(d, m, y);
}
