#pragma once

#include "include.hpp"
#include "company.hpp"
#include "../user/user.hpp"
#include "bot.hpp"

class Market {
public:
    Market();
    ~Market();
private:
    std::vector<Company> companies;
    User user;
    std::vector<Bot> bots;
};
