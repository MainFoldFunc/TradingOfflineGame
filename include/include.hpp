#pragma once

#include <vector>
#include <iostream>
#include <ctime>
#include <print>
#include <functional>
#include <expected>
#include <variant>

#define ll long long

struct Date {
    int turn;
};


std::string to_lower(std::string s);
void run_unix(std::string s);
void present_help();
