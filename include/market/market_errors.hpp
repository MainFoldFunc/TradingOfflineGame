#include "include.hpp"
struct UnkownError{};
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
    UnkownError,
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
