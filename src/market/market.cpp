#include "market/market.hpp"

constexpr std::string_view to_string_turn_codes(TurnCodes tc) {
    switch (tc) {
        case TurnCodes::ExitProgram: return "ExitProgram";
        case TurnCodes::Silent: return "Silent";
    }
    return "Unknown";
}

std::ostream &operator<<(std::ostream &os, TurnCodes tc) {
    return os << "TurnCode::" << to_string_turn_codes(tc);
}

Market::Market(std::vector<Company> starting_companies) {
    for (const auto &c : starting_companies) companies_.push_back(c);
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
    std::cout << command << "\n";
    std::cout << command_specifiers << "\n";
    if (command == "exit") return UserAction::ExitProgram;
    if (command == "clear") return UserAction::ClearBuffer;
    if (command == "help") return UserAction::Help;
    if (command == "fetch") {
        if (command_specifiers == "(\"market\")") return UserAction::FetchMarket;
    }
    return UserAction::Silent;
}


void Market::FetchMarketInfo() {
    std::cout << "======== GENERAL MARKET INFO ========\n";
    std::cout << "List of companies available to fetch: \n";
    for (const auto &company: companies_) {
        std::cout << "Name: " << company.name << "\n";
    }
}

TurnCodes Market::Turn() {
    std::cout << "(terminal):  ";
    std::string user_query;
    std::getline(std::cin, user_query);
    UserAction ua = Market::ProcessUserQuery(user_query);
    std::cout << ua << "\n";
    if (ua == UserAction::ExitProgram) return TurnCodes::ExitProgram;
    if (ua == UserAction::ClearBuffer) run_unix("clear");
    if (ua == UserAction::Help) present_help();
    if (ua == UserAction::FetchMarket) Market::FetchMarketInfo();
    return TurnCodes::Silent;
}

