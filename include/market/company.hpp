#pragma once

#include "include.hpp"

struct Company {
    std::string name;
    ll market_value; // In milions of dollars
    ll shares;       // Amount of shares published by the company
    ll open_shares;  // Amount of not yet bought shares
};

