#include "market/market.hpp"

Market::Market(std::vector<Company> starting_companies) {
    RegisterCommands();
    for (auto &c : starting_companies) {
        c.market_value = get_company_value(c);
        companies_.push_back(c);
    }
}

void Market::RegisterCommands() {
    commands_["exit"] = {
        "Exits the program",
        [this](const auto &) {
            game_stop = true;
            turn_over_ = true;
        }
    };
    commands_["clear"] = {
        "Clears the screen",
        [](const auto &) {
            run_unix("clear");
        }
    };
    commands_["end_turn"] = {
        "Ends users turn",
        [this](const auto &) {
            turn_over_ = true;
        }
    };
    commands_["help"] = {
        "Shows availble help",
        [this](const auto &) {
            for (const auto &[name, cmd] : commands_) {
                std::println("  {:12} - {}", name, cmd.desc);
            }
        }
    };
    commands_["fetch"] = {
        "Fetches info about stuff",
        [this](const auto &args) {
            if (args.empty()) {
                std::println("Usage: fetch <market | \"Company name\">");
                return ;
            }
            if (to_lower(args[0]) == "market") {
                FetchMarketInfo();
            } else {
                FetchCompanyInfo(args[0]);
            }
        }
    };
}

std::vector<std::string> Market::Tokenize(const std::string &input) {
    std::vector<std::string> tokens;
    std::string current;
    bool in_quotes = false;

    for (char ch : input) {
        if (ch == '"') in_quotes = !in_quotes;
        else if (std::isspace(static_cast<unsigned char>(ch)) && !in_quotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current += ch;
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

void Market::ProcessUserQuery(const std::string &input) {
    auto tokens = Tokenize(input);
    if (tokens.empty()) return ;
    
    std::string cmd_name = to_lower(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (auto it = commands_.find(cmd_name); it != commands_.end()) {
        it->second.execute(args);
    } else {
        std::println("(terminal) (error): Unknown command {}. Type 'help' for a list of available commands", cmd_name);
    }

}

Market::~Market() {
    companies_.clear(); // Saving the game data in the future
}



void Market::FetchCompanyInfo(std::string s) {
    std::string name = to_lower(s);
    bool found = false;
    for (auto &company : companies_) {
        if (to_lower(company.name) == name) {
            found = true;
            std::println("====== COMPANY ======");
            std::println("Name: {}", company.name);
            std::println("Current Price: {:.2f}", company.market_value);
            std::println("Amount of shares: {:.2f}", company.shares_amount);
            std::println("Global value: {:.2f}", get_company_value(company));
        }
    }
    if (!found) std::println("(terminal) (error): No such company with that name, fetch market for all companies\n");
}

void Market::FetchMarketInfo() {
    std::println("======== GENERAL MARKET INFO ========");
    std::println("List of companies available to fetch: ");
    for (const auto &company: companies_) {
        std::println("Name: {}", company.name);
    }
}

void Market::Turn() {
    turn_over_ = false;
    while (turn_over_ != true) {
        std::print("(terminal) ({}):  ", current_turn);
        std::string user_query;
        std::getline(std::cin, user_query);
        Market::ProcessUserQuery(user_query);
    }
    current_turn++;
    return;
}

