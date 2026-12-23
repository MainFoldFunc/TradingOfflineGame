#include "market/company.hpp"

double get_company_value(Company &c) {
    double value = 0;
    for (const auto &share : c.shares) {
        value += share.price;
    }
    return value;
}
