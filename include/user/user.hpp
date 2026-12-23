#pragma once

#include "../market/portfolio.hpp"

enum class UserAction{
    ExitProgram,
    EndTurn,
    Silent,
    Help,
    ClearBuffer,
    FetchMarket,
};


struct User {
    Portfolio portfolio_;
};

constexpr std::string_view to_string_user_actions(UserAction ua);
std::ostream& operator<<(std::ostream& os, UserAction ua);
