#pragma once

#include "../market/portfolio.hpp"

enum class UserAction{
    ExitProgram,
    Silent,
    ClearBuffer,
};


struct User {
    Portfolio portfolio_;
};
