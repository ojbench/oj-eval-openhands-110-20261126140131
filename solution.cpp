#include <iostream>
#include <cstdlib>
#include <cstdio>
using namespace std;

const int month_days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

class Date
{
private:
    int _year;
    int _month;
    int _day;

    bool isLeap(int y) const
    {
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    bool isValid(int y, int m, int d) const
    {
        if (m < 1 || m > 12) return false;
        if (d < 1) return false;
        int maxDay = month_days[m];
        if (m == 2 && isLeap(y)) maxDay = 29;
        if (d > maxDay) return false;
        return true;
    }

    int daysFromEpoch() const
    {
        // Count days from 1900-1-1 to this date
        int days = 0;
        for (int y = 1900; y < _year; y++)
            days += isLeap(y) ? 366 : 365;
        for (int m = 1; m < _month; m++)
        {
            days += month_days[m];
            if (m == 2 && isLeap(_year)) days++;
        }
        days += _day - 1;
        return days;
    }

public:
    // Default constructor: 1900-1-1
    Date() : _year(1900), _month(1), _day(1) {}

    // Parameterized constructor
    Date(int yy, int mm, int dd)
    {
        if (isValid(yy, mm, dd))
        {
            _year = yy;
            _month = mm;
            _day = dd;
        }
        else
        {
            _year = 1900;
            _month = 1;
            _day = 1;
        }
    }

    // Check if this date is valid
    bool valid() const
    {
        return isValid(_year, _month, _day);
    }

    // Add days to this date (modifies in place)
    void addDays(int n)
    {
        int totalDays = daysFromEpoch() + n;
        // Convert totalDays back to year/month/day
        // totalDays is days since 1900-1-1 (where 1900-1-1 = 0)
        int y = 1900;
        while (true)
        {
            int yearDays = isLeap(y) ? 366 : 365;
            if (totalDays < yearDays) break;
            totalDays -= yearDays;
            y++;
        }
        _year = y;
        int m = 1;
        while (true)
        {
            int mdays = month_days[m];
            if (m == 2 && isLeap(y)) mdays = 29;
            if (totalDays < mdays) break;
            totalDays -= mdays;
            m++;
        }
        _month = m;
        _day = totalDays + 1;
    }

    // Pre-increment: ++d (next day)
    Date& operator++()
    {
        addDays(1);
        return *this;
    }

    // Post-increment: d++ (next day, returns old value)
    Date operator++(int)
    {
        Date temp = *this;
        addDays(1);
        return temp;
    }

    // Pre-decrement: --d (previous day)
    Date& operator--()
    {
        addDays(-1);
        return *this;
    }

    // Post-decrement: d-- (previous day, returns old value)
    Date operator--(int)
    {
        Date temp = *this;
        addDays(-1);
        return temp;
    }

    // Date + days
    Date operator+(int days) const
    {
        Date temp = *this;
        temp.addDays(days);
        return temp;
    }

    // Date - days
    Date operator-(int days) const
    {
        Date temp = *this;
        temp.addDays(-days);
        return temp;
    }

    // Less than comparison: returns 1 or 0
    int operator<(const Date& other) const
    {
        if (_year < other._year) return 1;
        if (_year > other._year) return 0;
        if (_month < other._month) return 1;
        if (_month > other._month) return 0;
        if (_day < other._day) return 1;
        return 0;
    }

    // Date - Date: absolute difference in days
    int operator-(const Date& other) const
    {
        int diff = daysFromEpoch() - other.daysFromEpoch();
        return abs(diff);
    }

    // Output operator friend
    friend ostream& operator<<(ostream& os, const Date& d)
    {
        os << d._year << "-" << d._month << "-" << d._day;
        return os;
    }

    // out() function for output
    void out() const
    {
        cout << _year << "-" << _month << "-" << _day << endl;
    }
};

void Test()
{
    int op;
    cin >> op;
    int yy, mm, dd;
    if (op == 1 || op == 0)
    {
        Date d0;
        Date d1(2000, 2, 29);
        Date d2(1900, 2, 29);
        cout << d0 << endl;
        cout << d1 << endl;
        cout << d2 << endl;
        //d0.out(); d1.out(); d2.out();
    }
    if (op == 2 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        for (int i=0;i<5;++i) cout << ++d0 << endl; //(++d0).out();
        for (int i=0;i<5;++i) cout << d0++ << endl; //(d0++).out();
        for (int i=0;i<5;++i) cout << d0-- << endl; //(d0--).out();
        for (int i=0;i<2;++i) cout << --d0 << endl; //(--d0).out();
        cout << d0 << endl;
        //d0.out();
    }
    if (op == 3 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        cout << d0 + 100 << endl;
        // (d0+100).out();
        cout << d0 - 1000 << endl;
        // (d0-1000).out();
    }
    if (op == 4 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        Date d1(2020, 12, 21);
        cout << (d0 < d1) << endl;
    }
    if (op == 5 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        Date d1(1912, 6, 23);
        cout << d0 - d1 << endl;
    }
}
int main()
{
    Test();
    return 0;
}
