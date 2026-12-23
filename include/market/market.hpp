#pragma once

#include "include.hpp"
#include "company.hpp"
#include "../user/user.hpp"
#include "../user/user_commands.hpp"
#include "bot.hpp"



class Market {
public:
    Market(std::vector<Company> starting_companies = {});
    ~Market();
    
    void Turn(); // Runs a game turn and reutrns zero if everything went well and other for errors

    int current_turn = 0; 
    bool game_stop = false;
private:
    void ProcessUserQuery(const std::string &input);
    void FetchMarketInfo();
    void FetchCompanyInfo(std::string s);

    void RegisterCommands();
    std::vector<std::string> Tokenize(const std::string &input);
    
    bool turn_over_ = false;
    std::unordered_map<std::string, Command> commands_;
    std::vector<Company> companies_;
    User user_;
    std::vector<Bot> bots_;
};


