#ifndef DATETIME_H
#define DATETIME_H

#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include <chrono>
#include <stdexcept>

// Represents a specific point in time (Year, Month, Day, Hour, Minute).
class DateTime {
private:
    int year, month, day, hour, minute;

    // Helper functions for validation
    bool isLeapYear(int y) const;
    int getDaysInMonth(int y, int m) const;
    bool isValid() const;

public:
    // Constructors
    DateTime();
    DateTime(int y, int m, int d, int h, int min);
    DateTime(const std::string& dateTimeStr);

    // Comparison operators
    bool operator<(const DateTime& other) const;
    bool operator<=(const DateTime& other) const;
    bool operator>(const DateTime& other) const;
    bool operator>=(const DateTime& other) const;
    bool operator==(const DateTime& other) const;
    bool operator!=(const DateTime& other) const;

    // Utility functions
    std::string toString() const;
    long long toMinutes() const; // Converts date to total minutes from an epoch for comparison
    int getDurationInMinutes(const DateTime& other) const;

    // Getters
    int getYear() const { return year; }
    int getMonth() const { return month; }
    int getDay() const { return day; }
    int getHour() const { return hour; }
    int getMinute() const { return minute; }

    // Friend function for stream output
    friend std::ostream& operator<<(std::ostream& os, const DateTime& dt);
};

#endif
