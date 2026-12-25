#include "include.hpp"

struct InvalidAmountToSell{};
struct UnknownCommand{};
struct NoSuchPortfolio{
    TraderId id;
};
struct NoSuchCompany{};
struct InvalidAmountToBuy{};
struct IncorrectSharesAmount{};
struct IncorrectPrice{};
struct IncorrectUsage{};
struct NoSuchShares{};
struct NotEnoughSharesToSell {
    int possible_to_sell;
};
struct NotEnoughtShares{
    int possible_shares;
};
struct NotEnoughMoney {
    double gap;
};

using MarketError = std::variant<
    NotEnoughSharesToSell,
    InvalidAmountToSell,
    InvalidAmountToBuy,
    NoSuchCompany,
    NoSuchPortfolio,
    IncorrectSharesAmount,
    IncorrectPrice,
    IncorrectUsage,
    NoSuchShares,
    NotEnoughtShares,
    NotEnoughMoney,
    UnknownCommand
>;
