#pragma once

#include "include.hpp"
#include "share.hpp"

struct Company {
    std::string name;
    double market_value = 0;    // In milions of dollars
    double shares_amount;       // Amount of shares published by the company
    std::vector<Share> shares;
};

double get_company_value(const Company &c);
void sort_shares(Company &c);
void assign_shares(Company &c);
