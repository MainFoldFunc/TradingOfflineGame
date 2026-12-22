#include "include.hpp"


int correct_date(Date &d) {
    if (d.year < 0 || d.year > 2027) return -1;
    if (d.month < 0 || d.month > 12) return -1;
    if (d.day < 0 || d.day > 31 || (d.month % 2 == 0 && d.day == 31) || (d.month == 2 && d.day > 28)) return -1;
    if (d.hour < 0 || d.hour > 24) return -1;
    if (d.minute < 0 || d.minute > 60) return -1;
    if (d.second < 0 || d.second > 60) return -1;
    return 0;
}

std::string to_lower(std::string s) {
    for (char &c : s) {
        if (c >= 'A' && c <= 'Z') {
            c+=32;
        }
    }
    return s;
}

void run_unix(const std::string s) {
    system(s.c_str());
}
