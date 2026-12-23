#include "user/user.hpp"

constexpr std::string_view to_string_user_actions(UserAction ua) {
    switch (ua) {
        case UserAction::ExitProgram: return "ExitProgram";
        case UserAction::Silent: return "Silent";
        case UserAction::ClearBuffer: return "ClearBuffer";
        case UserAction::FetchMarket: return "FetchMarket";
        case UserAction::Help: return "Help";
        case UserAction::EndTurn: return "EndTurn";
    }
    return "Unknown";
}

std::ostream &operator<<(std::ostream &os, UserAction ua) {
    return os << "UserAction::" << to_string_user_actions(ua);
}

