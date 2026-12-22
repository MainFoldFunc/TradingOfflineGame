#pragma once

#include <vector>

#define ll long long

struct Date {
    ll year;
    ll month;
    ll day;
    ll hour;
    ll minute;
    ll second;
};

int correct_date(Date &d); // Returns -1 if date is incorrect
