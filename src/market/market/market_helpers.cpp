#include "market/market.hpp"

size_t first_non_bought_index(const std::vector<Share>& vs) {
    for (size_t i = 0; i < vs.size(); ++i) {
        if (!vs.at(i).bought && vs.at(i).to_sell == true) {
            return i;
        }
    }
    return vs.size(); // Safe sentinel instead of -1
}

bool Market::CompanyExsists(const std::string& s) {
    const std::string target = to_lower(s);
    for (const auto& c : companies_) {
        if (to_lower(c.name) == target) {
            return true;
        }
    }
    return false;
}

std::expected<Company*, MarketError> Market::GetCompany(const std::string& s) {
    const std::string target = to_lower(s);
    for (auto& c : companies_) {
        if (to_lower(c.name) == target) {
            return &c;
        }
    }
    return std::unexpected(NoSuchCompany{});
}

std::expected<Portfolio*, MarketError> Market::GetPortfolio(TraderId id) {
    if (id == kUserId) {
        return &user_.portfolio;
    } else {
        for (auto &b : bots_) {
            if (b.id == id) {
                return &b.portfolio;
            }
        }
        for (auto &c : companies_) {
            if (c.id == id) {
                return &c.portfolio;
            }
        }
    }
    return std::unexpected(NoSuchPortfolio{.id = id});
}
TraderId Market::CreateId() {
    id_possible_gen++;
    return id_possible_gen;
}
