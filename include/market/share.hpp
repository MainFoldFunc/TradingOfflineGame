#pragma once

#include "include.hpp"

struct Share {
    bool bought;    // Bought == true ? Bought : Not bought
    double price;
    Date buy_date;
};
