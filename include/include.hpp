#pragma once

#include <vector>
#include <iostream>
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
std::string to_lower(std::string s);
void run_unix(std::string s);
void present_help();
