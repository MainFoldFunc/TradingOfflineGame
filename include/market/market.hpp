#pragma once

#include "include.hpp"
#include "company.hpp"
#include "../user/user.hpp"
#include "bot.hpp"

enum class TurnCodes {
    ExitProgram,
    Silent,
};


class Market {
public:
    Market(std::vector<Company> starting_companies = {});
    ~Market();
    
    TurnCodes Turn(); // Runs a game turn and reutrns zero if everything went well and other for errors
    
    bool game_stop = false;
private:

    UserAction ProcessUserQuery(std::string s);
    void FetchMarketInfo();
    std::vector<Company> companies_;
    User user_;
    std::vector<Bot> bots_;
};


constexpr std::string_view to_string_turn_codes(TurnCodes tc);
std::ostream& operator<<(std::ostream& os, TurnCodes tc);
