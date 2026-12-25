#include "market/market.hpp"

std::expected<void, MarketError> Market::SellShares(const std::string &company, int sell_price, int amount, TraderId id) {
    if (amount <= 0) {
        return std::unexpected(InvalidAmountToSell{});
    }
    auto company_res = GetCompany(company);
    if (!company_res) {
        return std::unexpected(company_res.error());
    }
    Company *c = *company_res;
    std::vector<Share*> candidates;
    for (auto &share : c->shares) {
        if (share.bought_by == id && static_cast<int>(candidates.size()) < amount) {
            candidates.push_back(&share);
        }
    }
    if (static_cast<int>(candidates.size()) < amount) {
        return std::unexpected(NotEnoughSharesToSell{.possible_to_sell = static_cast<int>(candidates.size())});
    }
    for (auto &share : candidates) {
        share->to_sell = true;
        share->price = sell_price;
    }
    return {};
}
