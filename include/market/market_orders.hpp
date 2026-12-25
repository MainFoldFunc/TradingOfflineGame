#pragma once

#include "include.hpp"

struct BuySharesS{
    TraderId id;
    std::string s;
    int amount;
    double max_willing_price;
};

struct SellSharesS {
    TraderId id;
    std::string s;
    int amount;
    double price;
};

using Order = std::variant<
    BuySharesS,
    SellSharesS
>;
