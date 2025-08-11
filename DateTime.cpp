#include "DateTime.h"
#include <cstdio> // Required for sscanf

// Default constructor
DateTime::DateTime() : year(2025), month(1), day(1), hour(0), minute(0) {}

// Parameterized constructor
DateTime::DateTime(int y, int m, int d, int h, int min)
    : year(y), month(m), day(d), hour(h), minute(min) {
    if (!isValid()) {
        throw std::invalid_argument("Invalid date or time values provided.");
    }
}

/**
 * @brief Constructor from a formatted string.
 * This version uses sscanf for strict, reliable parsing of the fixed format.
 * @param dateTimeStr The string to parse, expected as "YYYY-MM-DD HH:MM".
 */
DateTime::DateTime(const std::string& dateTimeStr) {
    // Using sscanf for stricter format matching. It's often more reliable
    // for fixed formats than iostream extraction operators.
    int items_scanned = sscanf(dateTimeStr.c_str(), "%d-%d-%d %d:%d",
                               &year, &month, &day, &hour, &minute);

    // sscanf should return 5 if it successfully parsed all five integer values.
    if (items_scanned != 5) {
        throw std::invalid_argument("Invalid date/time string format. Expected YYYY-MM-DD HH:MM");
    }

    // After successful parsing, we still need to validate the range of the values.
    if (!isValid()) {
        throw std::invalid_argument("Date/time values are out of range (e.g., month > 12) in string: " + dateTimeStr);
    }
}

bool DateTime::isLeapYear(int y) const {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int DateTime::getDaysInMonth(int y, int m) const {
    if (m < 1 || m > 12) return 0;
    static const int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeapYear(y)) {
        return 29;
    }
    return daysInMonth[m];
}

bool DateTime::isValid() const {
    if (year < 1970 || year > 3000) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > getDaysInMonth(year, month)) return false;
    if (hour < 0 || hour > 23) return false;
    if (minute < 0 || minute > 59) return false;
    return true;
}

// Operator overloads are based on the total minutes conversion
bool DateTime::operator<(const DateTime& other) const {
    return toMinutes() < other.toMinutes();
}

bool DateTime::operator<=(const DateTime& other) const {
    return toMinutes() <= other.toMinutes();
}

bool DateTime::operator>(const DateTime& other) const {
    return toMinutes() > other.toMinutes();
}

bool DateTime::operator>=(const DateTime& other) const {
    return toMinutes() >= other.toMinutes();
}

bool DateTime::operator==(const DateTime& other) const {
    return toMinutes() == other.toMinutes();
}

bool DateTime::operator!=(const DateTime& other) const {
    return !(*this == other);
}

std::string DateTime::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << year << "-"
        << std::setw(2) << month << "-"
        << std::setw(2) << day << " "
        << std::setw(2) << hour << ":"
        << std::setw(2) << minute;
    return oss.str();
}

// This conversion is complex but necessary for accurate comparisons and durations.
// It calculates the total number of minutes from a fixed point (the Unix epoch year 1970).
long long DateTime::toMinutes() const {
    long long totalMinutes = 0;

    // Add minutes for full years since 1970
    for (int y = 1970; y < year; ++y) {
        totalMinutes += (isLeapYear(y) ? 366 : 365) * 24 * 60;
    }

    // Add minutes for full months in the current year
    for (int m = 1; m < month; ++m) {
        totalMinutes += getDaysInMonth(year, m) * 24 * 60;
    }

    // Add minutes for days, hours, and minutes
    totalMinutes += (long long)(day - 1) * 24 * 60;
    totalMinutes += (long long)hour * 60;
    totalMinutes += minute;

    return totalMinutes;
}

int DateTime::getDurationInMinutes(const DateTime& other) const {
    return static_cast<int>(std::abs(other.toMinutes() - this->toMinutes()));
}

std::ostream& operator<<(std::ostream& os, const DateTime& dt) {
    os << dt.toString();
    return os;
}
