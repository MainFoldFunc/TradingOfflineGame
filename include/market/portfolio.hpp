#pragma once

#include "include.hpp"
#include "share.hpp"

struct Position {
    int quantity = 0;
    double total_cost = 0.0;

    double average_price() const {
        return quantity > 0 ? total_cost / quantity : 0.0;
    }
};

struct Portfolio {
    std::unordered_map<std::string, Position> positions;
    double money = 0.0;
};
