#include "market/market.hpp"

std::expected<void, MarketError>
Market::BuyShares(const std::string& company, int max_willing_price, int amount, TraderId id) {
    if (amount <= 0) {
        return std::unexpected(InvalidAmountToBuy{});
    }

    auto buyer_res = GetPortfolio(id);
    if (!buyer_res) {
        return std::unexpected(buyer_res.error());
    }
    Portfolio* buyer = *buyer_res;

    auto company_res = GetCompany(company);
    if (!company_res) {
        return std::unexpected(company_res.error());
    }
    Company* c = *company_res;

    // Gather all purchasable shares within the buyer's price limit
    std::vector<Share*> candidates;
    for (Share& s : c->shares) {
        const bool is_unowned = !s.bought_by.has_value();
        const bool is_listed_by_other = s.bought_by.has_value() && s.to_sell && (*s.bought_by != id);

        if ((is_unowned || is_listed_by_other) && s.price <= max_willing_price) {
            candidates.push_back(&s);
        }
    }

    if (candidates.empty()) {
        return std::unexpected(NoSuchShares{});
    }

    if (static_cast<int>(candidates.size()) < amount) {
        return std::unexpected(NotEnoughtShares{
            .possible_shares = static_cast<int>(candidates.size())
        });
    }

    // Select the cheapest matching shares first
    std::ranges::partial_sort(
        candidates,
        candidates.begin() + amount,
        [](const Share* a, const Share* b) { return a->price < b->price; }
    );
    candidates.resize(amount);

    double total_price = 0.0;
    for (const Share* s : candidates) {
        total_price += s->price;
    }

    if (total_price > buyer->money) {
        return std::unexpected(NotEnoughMoney{
            .gap = total_price - buyer->money
        });
    }

    const std::string key = to_lower(c->name);
    buyer->money -= total_price;

    Position& buyer_pos = buyer->positions[key];
    buyer_pos.quantity += amount;
    buyer_pos.total_cost += total_price;

    for (Share* s : candidates) {
        if (s->bought_by.has_value()) {
            // Secondary trade: pay the seller and reduce their position
            if (auto seller_res = GetPortfolio(*s->bought_by)) {
                Portfolio* seller = *seller_res;
                seller->money += s->price;

                Position& seller_pos = seller->positions[key];
                seller_pos.total_cost -= seller_pos.average_price();
                seller_pos.quantity -= 1;
                if (seller_pos.quantity <= 0) {
                    seller->positions.erase(key);
                }
            }
        } else {
            // Primary trade: share came directly from the company
            c->shares_amount -= 1;
        }

        s->bought = true;
        s->bought_by = id;
        s->buy_date = Date{.turn = this->current_day};
        s->to_sell = false;
    }

    return {};
}

