#include "market/market.hpp"

#include <utility>

Market::Market() {
    RegisterCommands();
}

Market::~Market() = default;

void Market::AddCompany(const std::string& s, double money, std::vector<Share> shares) {
    const auto share_count = static_cast<double>(shares.size());
    companies_.emplace_back(CreateId(), money, s, share_count, std::move(shares));
}

void Market::SetupUser() {
    user_.id = CreateId();
    user_.portfolio.money = 1000.00;
}

void Market::StepBots() {
}

void Market::StepWorldEvents() {
}

void Market::Step() {
    if (game_stop) {
        return;
    }

    if (tick_count_ > 0 && tick_count_ % 5 == 0) {
        StepBots();
    }
    if (tick_count_ > 0 && tick_count_ % 50 == 0) {
        StepWorldEvents();
    }

    ProcessOrders();

    ++tick_count_;
    if (tick_count_ % 50 == 0) {
        ++current_day;
    }
}

void Market::SubmitCommand(const std::string& input) {
    ProcessUserQuery(input);
}

