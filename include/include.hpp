#pragma once

#include <vector>
#include <iostream>
#include <ctime>
#include <print>
#include <functional>
#include <expected>
#include <variant>
#include <algorithm>
#include <limits>
#include <queue>
#include <mutex>
#include <optional>
#include <utility>
#include <queue>
#include <atomic>
#include <thread>
#include <chrono>

#define ll long long

struct Date {
    int turn;
};

using TraderId = int;
inline constexpr TraderId kUserId = 0;


std::string to_lower(std::string s);
void run_unix(std::string s);
void present_help();
