#ifndef DATE_H
#define DATE_H

#include <string>
#include <iostream>

/*
 * Date Class
 * ----------
 * A small utility class used throughout the Library Management System
 * to represent calendar dates (issue date, due date, return date).
 *
 * Demonstrates:
 *  - Encapsulation (private members, public interface)
 *  - Constructor overloading (default + parameterized)
 *  - Operator overloading (compile-time polymorphism): operator-, operator<, operator==, operator<<
 */
class Date {
private:
    int day;
    int month;
    int year;

    static long toJulianDayNumber(int d, int m, int y);
    static void fromJulianDayNumber(long jdn, int &d, int &m, int &y);

public:
    // Default constructor -> sets today's date
    Date();

    // Parameterized constructor
    Date(int d, int m, int y);

    int getDay() const;
    int getMonth() const;
    int getYear() const;

    void setDate(int d, int m, int y);

    bool isValid() const;

    // Returns a new Date that is 'days' ahead of this date
    Date addDays(int days) const;

    // Operator overloading: difference between two dates, in days
    int operator-(const Date &other) const;

    bool operator<(const Date &other) const;
    bool operator==(const Date &other) const;

    std::string toString() const; // DD-MM-YYYY

    friend std::ostream& operator<<(std::ostream &os, const Date &d);

    static Date getCurrentDate();
    static Date fromString(const std::string &s); // parses DD-MM-YYYY
};

#endif // DATE_H
