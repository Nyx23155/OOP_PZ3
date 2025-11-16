#pragma once
#include <string>
using namespace std;

class Date {
private:
    int year;
    int month;
    int day;

public:
    Date(int y, int m, int d) : year(y), month(m), day(d) {}

    // Парсинг из строки 2013/03/01
    Date(const string& dateStr) {
        int y, m, d;
        int ret = sscanf_s(dateStr.c_str(), "%d/%d/%d", &y, &m, &d);
        if (ret == 3) {
            year = y;
            month = m;
            day = d;
        } else {
            year = 0;
            month = 0;
            day = 0;
        }
    }

    // Сравнение ,сортировка
    bool operator<(const Date& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day < other.day;
    }

    // Вывод
    string toString() const {
        return to_string(year) + "/" +
            (month < 10 ? "0" : "") + to_string(month) + "/" +
            (day < 10 ? "0" : "") + to_string(day);
    }
};