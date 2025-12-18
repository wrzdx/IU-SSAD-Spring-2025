#include <algorithm>
#include <cmath> // For abs
#include <iostream>
#include <vector>

using namespace std;

/**
 * @class Date
 * @brief Represents a date with day, month, and year, using Julian Day Numbers
 * for calculations. Class to store and manipulate dates, with validation and
 * day difference.
 */
class Date {
private:
    int day; ///< The day of the month (1-31, depending on the month and year).
    int month; ///< The month of the year (1-12).
    int year; ///< The year (positive integer).

    /**
     * @brief Gets the number of days in a given month for a specific year.
     * @param m The month (1-12).
     * @param y The year.
     * @return int Number of days in the month, handles Feb and leap years
     * casually.
     */
    static int daysInMonth(const int m, const int y) {
        if (m == 4 || m == 6 || m == 9 || m == 11)
            return 30;
        if (m == 2) {
            if (isLeapYear(y))
                return 29; // Leap year
            return 28; // Regular year
        }
        return 31;
    }

    /**
     * @brief Checks if a year is a leap year.
     * @param y The year to check.
     * @return bool True if it’s a leap year, false otherwise.
     */
    static bool isLeapYear(int y) {
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    /**
     * @brief Converts the date to a Julian Day Number for easy difference
     * calculations.
     * @return int The Julian Day Number for this date.
     */
    int toJulianDay() const {
        const int a = (14 - month) / 12; // Adjust for month in the formula.
        const int y =
                year + 4800 - a; // Year adjustment for the JDN calculation.
        const int m = month + 12 * a - 3; // Month adjustment for the JDN.

        const int jdn = day + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 +
                        y / 400 - 32045; // Julian Day Number formula
        return jdn;
    }

public:
    /**
     * @brief Constructs a Date object with specific day, month, and year.
     * @param d The day (1-31, validated later).
     * @param m The month (1-12, validated later).
     * @param y The year (positive, validated later).
     */
    Date(const int d, const int m, const int y) : day(d), month(m), year(y) {}

    /**
     * @brief Default constructor for Date, sets to a safe default (Jan 1, 1).
     */
    Date() : Date(1, 1, 1) {}

    /**
     * @brief Checks if the date is valid according to common calendar rules.
     * @return bool True if the date is valid, false otherwise.
     */
    bool isValid() const {
        if (month < 1 || month > 12 || day < 1 || year < 1)
            return false;
        return day <= daysInMonth(month, year); // Check if day fits the month,
                                                // leap years included.
    }

    /**
     * @brief Calculates the absolute difference in days between this date and
     * another. 
     * @param other The other Date to compare with.
     * @return int The absolute difference in days.
     * 
     * Uses Julian Day Numbers to figure out how many days between dates
     */
    int operator-(const Date &other) const {
        return abs(toJulianDay() -
                   other.toJulianDay());
    }

    /**
     * @brief Gets the day of the date.
     * @return int The day (1-31).
     */
    int getDay() const { return day; }

    /**
     * @brief Gets the month of the date.
     * @return int The month (1-12).
     */
    int getMonth() const { return month; }

    /**
     * @brief Gets the year of the date.
     * @return int The year (positive).
     */
    int getYear() const { return year; }
};

/**
 * @brief Comparator function to sort Date objects chronologically.
 * @param a First Date to compare.
 * @param b Second Date to compare.
 * @return bool True if a should come before b, false otherwise.
 */
bool cmp(const Date &a, const Date &b) {
    if (a.getYear() != b.getYear())
        return a.getYear() < b.getYear();
    if (a.getMonth() != b.getMonth())
        return a.getMonth() < b.getMonth();
    return a.getDay() < b.getDay();
}

int main() {
    int d1, m1, y1, d2, m2, y2, d3, m3, y3;
    cin >> d1 >> m1 >> y1 >> d2 >> m2 >> y2 >> d3 >> m3 >> y3;

    Date a(d1, m1, y1);
    Date b(d2, m2, y2);
    Date c(d3, m3, y3);

    vector<Date> v = {a, b, c};

    if (!a.isValid() || !b.isValid() || !c.isValid()) {
        cout << "Invalid Input" << endl;
        return 0;
    }

    // define your comparator function globally
    sort(v.begin(), v.end(), cmp);

    // overload the - operator for this to work
    cout << v[2] - v[0] << endl;
    return 0;
}
