#include "market/company.hpp"

double get_company_value(const Company &c) {
    double value = c.budget;
    for (const auto &share : c.shares) {
        value += share.price;
    }
    return value;
}
void sort_shares(Company &c) {
    std::sort(c.shares.begin(), c.shares.end(),
              [](const Share &a, const Share &b){
                return a.price < b.price;
    });
}
void assign_shares(Company &c) {
    for (auto &share : c.shares) {
        share.company = &c;
        share.bought_by = &c;
        share.to_sell = true;
    }
}
