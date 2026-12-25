#include "market/market.hpp"

void Market::RegisterCommands() {
    commands_["exit"] = {
        "Exits the program",
        [this](const auto&) {
            game_stop = true;
            turn_over_ = true;
        }
    };
    commands_["clear"] = {
        "Clears the screen",
        [](const auto&) {
            run_unix("clear");
        }
    };
    commands_["end_turn"] = {
        "Ends user's turn",
        [this](const auto&) {
            turn_over_ = true;
        }
    };
    commands_["help"] = {
        "Shows available help",
        [this](const auto&) {
            for (const auto& [name, cmd] : commands_) {
                std::println("  {:12} - {}", name, cmd.desc);
            }
        }
    };
    commands_["sell_share"] = {
        "Places a sell share order from your portfolio",
        [this](const auto &args) {
            if (args.size() < 3) {
                std::println("Usage: sell_share <\"Company name\"> <selling_price> <amount>");
                error_list_.push_back(IncorrectUsage{});
                return ;
            }
            double price = 0;
            int amount = 0;
            try {
                price = std::stod(args.at(1));
                amount = std::stoi(args.at(2));
            } catch (const std::exception&) {
                error_list_.push_back(IncorrectUsage{});
                return;
            }

            if (price < 0) {
                error_list_.push_back(IncorrectPrice{});
                return;
            }
            if (amount <= 0) {
                error_list_.push_back(IncorrectSharesAmount{});
                return;
            }
            PlaceOrder(SellSharesS{
                    .id = kUserId,
                    .s = args.at(0),
                    .amount = amount,
                    .price = price
            });
        }
    },
    commands_["buy_share"] = {
        "Buys a share with specific values given by the user",
        [this](const auto& args) {
            if (args.size() < 3) {
                std::println("Usage: buy_share <\"Company name\"> <max_willing_price> <amount>");
                error_list_.push_back(IncorrectUsage{});
                return; // Prevent crash on args.at(1) / args.at(2)
            }

            double max_price = 0;
            int amount = 0;
            try {
                max_price = std::stod(args.at(1));
                amount = std::stoi(args.at(2));
            } catch (const std::exception&) {
                error_list_.push_back(IncorrectUsage{});
                return;
            }

            if (max_price < 0) {
                error_list_.push_back(IncorrectPrice{});
                return;
            }
            if (amount <= 0) {
                error_list_.push_back(IncorrectSharesAmount{});
                return;
            }

            PlaceOrder(BuySharesS{ 
                .id = kUserId,
                .s = args.at(0),
                .amount = amount,
                .max_willing_price = (double)max_price
            });
        }
    };
    commands_["fetch"] = {
        "Fetches info about stuff",
        [this](const auto& args) {
            if (args.empty()) {
                std::println("Usage: fetch <market | portfolio | \"Company name\">");
                return;
            }
            if (to_lower(args[0]) == "market") {
                FetchMarketInfo();
            } else if (to_lower(args[0]) == "portfolio") {
                FetchPortfolioInfo();
            } else {
                FetchCompanyInfo(args[0]);
            }
        }
    };
}

std::vector<std::string> Market::Tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::string current;
    bool in_quotes = false;

    for (char ch : input) {
        if (ch == '"') {
            in_quotes = !in_quotes;
        } else if (std::isspace(static_cast<unsigned char>(ch)) && !in_quotes) {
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

void Market::ProcessUserQuery(const std::string& input) {
    auto tokens = Tokenize(input);
    if (tokens.empty()) return;

    std::string cmd_name = to_lower(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (auto it = commands_.find(cmd_name); it != commands_.end()) {
        it->second.execute(args);
    } else {
        error_list_.push_back(UnknownCommand{});
    }
}
