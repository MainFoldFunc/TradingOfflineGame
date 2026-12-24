#include "main.hpp"


Market M = Market({Company{
        .name = "General Motors",
        .shares_amount = 1,
        .shares = {Share{
            .bought = false,
            .bought_by = std::monostate(),
            .price = 50.00,
            .buy_date = current_date(),
            .to_sell = true,
        }},
}});

Date current_date() {
    return Date{.turn = M.current_turn};
}

int main() {
    while (M.game_stop != true) {
        M.Turn();
    }
    return 0;
}
