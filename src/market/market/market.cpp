#include "market/market.hpp"


Market::Market() {
    RegisterCommands();
}

void Market::AddCompany(const std::string &s, double money, std::vector<Share> shares) {
    companies_.push_back(Company(CreateId(), money, s, shares.size(), shares));
}

void Market::SetupUser() {
    user_.portfolio.money = 1000.00;
}

Market::~Market() {
    companies_.clear();
}


void Market::Turn() {
    turn_over_ = false;
    while (!turn_over_) {
        std::print("(terminal) ({}):  ", current_turn);
        std::string user_query;
        std::getline(std::cin, user_query);
        ProcessUserQuery(user_query);
        PrintErrors();
    }
    current_turn++;
}
