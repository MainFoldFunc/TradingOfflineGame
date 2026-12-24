#pragma once

#include "include.hpp"

struct User;
struct Bot;
struct Company;

using BoughtBy = std::variant<
    std::monostate,
    User*,
    Bot*
>;

struct Share {
    Company *company = nullptr;
    bool bought;    // Bought == true ? Bought : Not bought
    BoughtBy bought_by;
    double price;
    Date buy_date;
};
