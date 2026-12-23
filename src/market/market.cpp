#include "market/market.hpp"

Market::Market(std::vector<Company> starting_companies) {
    for (auto &c : starting_companies) {
        c.market_value = get_company_value(c);
        companies_.push_back(c);
    }
}

Market::~Market() {
    companies_.clear(); // Saving the game data in the future
}

/*
 * Possible commands:
 *      1. exit // Exits the program
 *      2. clear // Clears the buffer
 *      3. fetch ("Market") // Fetches all of general info about a market
 *      4. fetch (CompanyName) // Fetches all of information on a company named CompanyName
 */
UserAction Market::ProcessUserQuery(std::string s) {
    s = to_lower(s);
    size_t space_pos = s.find(' ');
    std::string command;
    std::string command_specifiers;
    if (space_pos == std::string::npos) {
        command = s;
    } else {
        command = s.substr(0, space_pos);
        command_specifiers = s.substr(space_pos+1);
    }
    if (command == "exit()") return UserAction::ExitProgram;
    if (command == "clear()") return UserAction::ClearBuffer;
    if (command == "help()") return UserAction::Help;
    if (command == "end_turn()") return UserAction::EndTurn;
    if (command == "fetch") {
        if (command_specifiers == "(\"market\")") return UserAction::FetchMarket;
        else {
            Market::FetchCompanyInfo(command_specifiers);
        }
    }
    return UserAction::Silent;
}


void Market::FetchCompanyInfo(std::string s) {
    size_t quote_start = s.find('\"'); 
    size_t quote_end   = s.find('\"', quote_start+1); 
    if (quote_start == std::string::npos || quote_end == std::string::npos) {
        std::println("(terminal): Invalid syntax, no \"");
        return;
    }
    std::string name = s.substr(quote_start+1, quote_end-2);
    for (auto &company : companies_) {
        if (to_lower(company.name) == name) {
            std::println("====== COMPANY ======");
            std::println("Name: {}", company.name);
            std::println("Current Price: {:.2f}", company.market_value);
            std::println("Amount of shares: {:.2f}", company.shares_amount);
            std::println("Global value: {:.2f}", get_company_value(company));
        }
    }
}

void Market::FetchMarketInfo() {
    std::println("======== GENERAL MARKET INFO ========");
    std::println("List of companies available to fetch: ");
    for (const auto &company: companies_) {
        std::println("Name: {}", company.name);
    }
}

void Market::Turn() {
    bool turn_over = false;
    while (turn_over != true) {
        std::print("(terminal):  ");
        std::string user_query;
        std::getline(std::cin, user_query);
        UserAction ua = Market::ProcessUserQuery(user_query);
        if (ua == UserAction::ExitProgram) {
            game_stop = true;
            current_turn++;
            return;
        }
        if (ua == UserAction::ClearBuffer) run_unix("clear");
        if (ua == UserAction::Help) present_help();
        if (ua == UserAction::FetchMarket) Market::FetchMarketInfo();
        if (ua == UserAction::EndTurn) turn_over = true;
    }
    current_turn++;
    return;
}

