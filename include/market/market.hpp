#pragma once

#include "include.hpp"
#include "company.hpp"
#include "../user/user.hpp"
#include "bot.hpp"



class Market {
public:
    Market(std::vector<Company> starting_companies = {});
    ~Market();
    
    void Turn(); // Runs a game turn and reutrns zero if everything went well and other for errors
    int current_turn = 0; 
    bool game_stop = false;
private:

    UserAction ProcessUserQuery(std::string s);
    void FetchMarketInfo();
    void FetchCompanyInfo(std::string s);
    std::vector<Company> companies_;
    User user_;
    std::vector<Bot> bots_;
};


