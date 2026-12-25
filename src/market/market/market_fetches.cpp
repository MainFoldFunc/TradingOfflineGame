#include "market/market.hpp"


void Market::FetchCompanyInfo(const std::string& s) {
    const std::string name = to_lower(s);
    bool found = false;
    for (const auto& company : companies_) {
        if (to_lower(company.name) == name) {
            found = true;
            std::println("====== COMPANY ======");
            std::println("Name: {}", company.name);
            std::println("Id: {}", company.id);
            std::println("Current Share buy price: {:.2f}", company.get_sell_buy_value().second);
            std::println("Current Share sell price: {:.2f}", company.get_sell_buy_value().first);
            std::println("Amount of shares: {}", company.get_to_buy_shares_amount());
            std::println("Global value: {:.2f}",company.get_company_value());
            std::println("Budget: {:.2f}", company.portfolio.money);
            std::println("====== SHARES ======");
            size_t i = 0;
            for (const auto &share : company.shares) {
                std::println("Share number {}: ", i);
                std::println("  Value: {}", share.price);
                std::print("  Owner: ");
                if (share.bought_by.has_value()) {
                    std::print("{}\n", *share.bought_by);
                } else {
                    std::print("No one\n");
                }
                std::println("  Buy turn: {}", share.buy_date.turn);
                std::println("  To sell: {}", share.to_sell);
                i++;
            }
        }
    }
    if (!found) error_list_.push_back(NoSuchCompany{});
}

void Market::FetchMarketInfo() {
    std::println("======== GENERAL MARKET INFO ========");
    std::println("List of companies available to fetch:");
    for (const auto& company : companies_) {
        std::println("Name: {}", company.name);
    }
}

void Market::FetchPortfolioInfo() {
    const Portfolio& p = user_.portfolio;
    std::println("====== PORTFOLIO ======");
    std::println("Amount of money: {:.2f}", p.money);
    std::println("Shares:");
    for (const auto& [company_name, pos] : p.positions) {
        std::println("{}: {} share(s) | Avg buy price: {:.2f}",
                     company_name, pos.quantity, pos.average_price());
    }
}
