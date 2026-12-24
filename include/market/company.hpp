#pragma once

#include "include.hpp"
#include "share.hpp"

struct Company {
    double budget = 1000.0;
    std::string name;
    double market_value = budget;    // In milions of dollars
    double shares_amount;       // Amount of shares published by the company
    std::vector<Share> shares;
};
double get_company_value(const Company &c);
void sort_shares(Company &c);
void assign_shares(Company &c);
