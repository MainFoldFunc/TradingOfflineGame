#include "../include/market/market.hpp"

Market::Market(std::vector<Company> starting_companies) {
    for (const auto &c : starting_companies) companies_.push_back(c);
}

Market::~Market() {
    companies_.clear(); // Saving the game data in the future
}


UserAction Market::ProcessUserQuery(std::string s) {
    if (to_lower(s) == "exit") return UserAction::ExitProgram;
    if (to_lower(s) == "clear") return UserAction::ClearBuffer;
    return UserAction::Silent;
}

TurnCodes Market::Turn() {
    std::cout << "(terminal):  ";
    std::string user_query;
    std::getline(std::cin, user_query);
    UserAction ua = Market::ProcessUserQuery(user_query);
    if (ua == UserAction::ExitProgram) return TurnCodes::ExitProgram;
    if (ua == UserAction::ClearBuffer) run_unix("clear");
    return TurnCodes::Silent;
}
