#pragma once

#include "../market/portfolio.hpp"
#include "include.hpp"
enum class UserAction{
    ExitProgram,
    EndTurn,
    Silent,
    Help,
    ClearBuffer,
    FetchMarket,
};


struct User {
    TraderId id = kUserId;
    Portfolio portfolio;

    void DeductMoney(int total_cost);
    void AddShares(const std::string &company_name, int amount);
};

constexpr std::string_view to_string_user_actions(UserAction ua);
std::ostream& operator<<(std::ostream& os, UserAction ua);
