#include "market/company.hpp"

#include <algorithm>
#include <utility>

Company::Company(TraderId id, double budget, std::string name, double shares_amount, std::vector<Share> shares)
    : id(id),
      portfolio{ .positions = {}, .money = budget, },
      name(std::move(name)),
      market_value(budget),
      shares_amount(shares_amount),
      shares(std::move(shares))
{
    assign_shares();
    sort_shares();
    market_value = get_company_value();
}

std::pair<double, double> Company::get_sell_buy_value() const {

    double sell_v = std::numeric_limits<double>::max();
    double buy_v  = std::numeric_limits<double>::min();

    for (const auto &share : this->shares) {
        if (share.to_sell && share.bought_by != this->id) {
            sell_v = std::min(sell_v, share.price);
        }
        if (share.to_sell && share.bought_by == this->id) {
            buy_v = std::max(buy_v, share.price);
        }
    }
    if (sell_v == std::numeric_limits<double>::max() && buy_v != std::numeric_limits<double>::min()) {
        return {-1, buy_v}; 
    }
    if (sell_v != std::numeric_limits<double>::max() && buy_v == std::numeric_limits<double>::min()) {
        return {sell_v, -1}; 
    }
    if (sell_v == std::numeric_limits<double>::max() && buy_v == std::numeric_limits<double>::min()) {
        return {-1, -1}; 
    }
    return {sell_v, buy_v};
}

double Company::get_company_value() const {
    double value = portfolio.money;
    for (const auto& share : shares) {
        if (share.bought_by == this->id) {
            value += share.price;
        }
    }
    return value;
}

void Company::sort_shares() {
    std::sort(shares.begin(), shares.end(),
              [](const Share& a, const Share& b) {
                  return a.price < b.price;
              });
}

void Company::assign_shares() {
    for (auto& share : shares) {
        share.bought_by = id; // Change to share.owner if you renamed it in share.hpp
        share.to_sell = true;
    }

    portfolio.positions[to_lower(name)] = Position{
        .quantity = static_cast<int>(shares.size()),
        .total_cost = 0.0
    };
}

double Company::get_min_share_price() const {
    for (const auto &share : this->shares) {
        if (share.to_sell && share.bought_by.has_value()) {
            return share.price;
        }
    }
    return -1.00; // Hell yeah
}
int Company::get_to_buy_shares_amount() const {
    int i = 0;
    for (const auto &share : this->shares) {
        if (share.bought_by == this->id) {
            i++;
        }
    }
    return i;
}
