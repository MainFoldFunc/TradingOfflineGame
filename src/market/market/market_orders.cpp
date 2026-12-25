#include "market/market.hpp"

void Market::PlaceOrder(Order order) {
    order_queue_.push(std::move(order));
}

void Market::ProcessOrders() {
    while (!order_queue_.empty()) {
        auto order = order_queue_.front();
        auto result = std::visit(overloaded{
            [this](const BuySharesS &bs) {
                return BuyShares(bs.s, bs.max_willing_price, bs.amount, bs.id);
            },
            [this](const SellSharesS &ss) {
                return SellShares(ss.s, ss.price, ss.amount, ss.id);
            }
        }, order);
        if (!result) {
            error_list_.push_back((result.error()));
        }
        order_queue_.pop();
    }
    return ;
}

