#include "market/market.hpp"



void Market::PrintErrors() {
    if (error_list_.empty()) {
        return;
    }

    for (const auto& error : error_list_) {
        std::visit(overloaded{
            [](const UnkownError&) {
                std::println("Error: Unknown");
            },
            [](const InvalidAmountToSell&) {
                std::println("Error: You don't have this many shares to sell");
            },
            [](const NotEnoughSharesToSell&e) {
                std::println("Error: Not enough Shares in portfolio to sell you can sell: {}", e.possible_to_sell);
            },
            [](const UnknownCommand&) {
                std::println("Error: Command is unknown to the terminal.");
            },
            [](const NoSuchCompany&) {
                std::println("Error: That company does not exist.");
            },
            [](const InvalidAmountToBuy&) {
                std::println("Error: Invalid amount to buy.");
            },
            [](const IncorrectSharesAmount&) {
                std::println("Error: Incorrect number of shares.");
            },
            [](const IncorrectPrice&) {
                std::println("Error: Incorrect price.");
            },
            [](const IncorrectUsage&) {
                std::println("Error: Incorrect command usage.");
            },
            [](const NoSuchShares&) {
                std::println("Error: Those shares were not found.");
            },
            [](const NotEnoughtShares& e) {
                std::println("Error: Not enough shares available. You can buy up to {} share(s).", e.possible_shares);
            },
            [](const NotEnoughMoney& e) {
                std::println("Error: Not enough money. You need {:.2f} more.", e.gap);
            },
            [](const NoSuchPortfolio& e) {
                std::println("Error: No Such Portfolio with that user id: {}", e.id);
            }
        }, error);
    }

    error_list_.clear();
}
