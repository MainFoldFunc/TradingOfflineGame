#pragma once

#include "include.hpp"
#include "share.hpp"
#include "market/portfolio.hpp"

struct Company {

    TraderId id;
    Portfolio portfolio;
    std::string name;
    double market_value = portfolio.money;    // In milions of dollars
    double shares_amount;       // Amount of shares published by the company
    std::vector<Share> shares;

    Company(TraderId id, double budget, std::string name, double shares_amount, std::vector<Share>);
    std::pair<double, double> get_sell_buy_value() const;
    double get_company_value() const;
    int get_to_buy_shares_amount() const;
    void sort_shares();
    void assign_shares();
    double get_min_share_price() const;
};
