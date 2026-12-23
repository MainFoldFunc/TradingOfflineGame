#pragma once

#include "include.hpp"
#include "share.hpp"

struct Company {
    std::string name;
    double market_value = 0; // In milions of dollars
    double shares_amount;       // Amount of shares published by the company
    double open_shares;  // Amount of not yet bought shares
    std::vector<Share> shares;
};

double get_company_value(Company &c);
