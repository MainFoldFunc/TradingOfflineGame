#pragma once

#include "include.hpp"

struct User;
struct Bot;
struct Company;


struct Share {
    Company *company = nullptr;
    bool bought;    // Bought == true ? Bought : Not bought
    std::optional<TraderId> bought_by = std::nullopt;
    double price;
    Date buy_date;
    bool to_sell;
    Share(double price, Date buy_date);
};
