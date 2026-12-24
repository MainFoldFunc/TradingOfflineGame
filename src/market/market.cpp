#include "market/market.hpp"

template<class... Ts>
struct overloaded : Ts... { using Ts::operator()...; };

Market::Market(std::vector<Company> starting_companies) {
    RegisterCommands();
    for (auto& c : starting_companies) {
        c.market_value = get_company_value(c);
        sort_shares(c);
        assign_shares(c);
        companies_.push_back(std::move(c));
    }
    user_.portfolio.money = 1000.0;
}

bool Market::CompanyExsists(const std::string& s) {
    const std::string target = to_lower(s);
    for (const auto& c : companies_) {
        if (to_lower(c.name) == target) {
            return true;
        }
    }
    return false;
}

std::expected<Company*, MarketError> Market::GetCompany(const std::string& s) {
    const std::string target = to_lower(s);
    for (auto& c : companies_) {
        if (to_lower(c.name) == target) {
            return &c;
        }
    }
    return std::unexpected(NoSuchCompany{});
}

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
    commands_["buy_share"] = {
        "Buys a share with specific values given by the user",
        [this](const auto& args) {
            if (args.size() < 3) {
                std::println("Usage: buy_share <\"Company name\"> <max_willing_price> <amount>");
                error_list_.push_back(IncorrectUsage{});
                return; // Prevent crash on args.at(1) / args.at(2)
            }

            int max_price = 0;
            int amount = 0;
            try {
                max_price = std::stoi(args.at(1));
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

            auto res = BuyShares(args.at(0), max_price, amount);
            if (!res) {
                error_list_.push_back(res.error());
                return;
            }
            // BuyShares already updates user_.portfolio.positions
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

size_t first_non_bought_index(const std::vector<Share>& vs) {
    for (size_t i = 0; i < vs.size(); ++i) {
        if (!vs.at(i).bought && vs.at(i).to_sell == true) {
            return i;
        }
    }
    return vs.size(); // Safe sentinel instead of -1
}

std::expected<void, MarketError>
Market::BuyShares(const std::string& company, int max_willing_price, int amount) {
    if (amount <= 0) {
        return std::unexpected(InvalidAmountToBuy{});
    }

    auto res = GetCompany(company);
    if (!res) {
        return std::unexpected(res.error());
    }

    Company* c = *res;
    if (c->shares_amount < amount) {
        return std::unexpected(InvalidAmountToBuy{});
    }

    size_t i = first_non_bought_index(c->shares);
    if (i >= c->shares.size() || c->shares.at(i).price > max_willing_price) {
        return std::unexpected(NoSuchShares{});
    }

    std::vector<Share*> shares_to_buy;
    double total_price = 0.0; // Changed from int to double

    while (i < c->shares.size() &&
           static_cast<int>(shares_to_buy.size()) < amount &&
           c->shares.at(i).price <= max_willing_price) {
        shares_to_buy.push_back(&c->shares.at(i));
        total_price += c->shares.at(i).price;
        ++i;
    }

    if (static_cast<int>(shares_to_buy.size()) < amount) {
        return std::unexpected(NotEnoughtShares{
            .possible_shares = static_cast<int>(shares_to_buy.size())
        });
    }

    if (total_price > user_.portfolio.money) {
        return std::unexpected(NotEnoughMoney{
            .gap = total_price - user_.portfolio.money
        });
    }

    // Commit state only after every check passes
    user_.portfolio.money -= total_price;
    c->shares_amount -= amount;

    Position& pos = user_.portfolio.positions[to_lower(c->name)];
    pos.quantity += amount;
    pos.total_cost += total_price;

    for (Share* s : shares_to_buy) {
        s->bought = true;
        s->bought_by = &user_;
        s->buy_date = Date{.turn = current_turn};
        s->to_sell = false;
    }

    return {};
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

Market::~Market() {
    companies_.clear();
}

void Market::FetchPortfolioInfo() {
    const Portfolio& p = user_.portfolio;
    std::println("====== PORTFOLIO ======");
    std::println("Amount of money: {:.2f}", p.money);
    std::println("Shares:");
    for (const auto& [company_name, pos] : p.positions) {
        std::println("{}: {} share(s) | Avg buy price: {:.2f}",
                     company_name, pos.quantity, pos.average_price());
    }
}

void Market::FetchCompanyInfo(const std::string& s) {
    const std::string name = to_lower(s);
    bool found = false;
    for (const auto& company : companies_) {
        if (to_lower(company.name) == name) {
            found = true;
            std::println("====== COMPANY ======");
            std::println("Name: {}", company.name);
            std::println("Current Price: {:.2f}", company.market_value);
            std::println("Amount of shares: {}", company.shares_amount);
            std::println("Global value: {:.2f}", get_company_value(company));
            std::println("Budget: {:.2f}", company.budget);
            std::println("====== SHARES ======");
            size_t i = 0;
            for (const auto &share : company.shares) {
                std::println("Share number {}: ", i);
                std::println("  Value: {}", share.price);
                std::print("  Owner: ");
                std::visit(overloaded{
                        [](std::monostate) { std::print("No one\n");      },
                        [](Company *c)     { std::print("{}\n", c->name); },
                        [](User *)         { std::print("User\n");        },
                        [](Bot *)          { std::print("Bot\n");         }
                }, share.bought_by);
                std::println("  Buy turn: {}", share.buy_date.turn);
                std::println("  To sell: {}", share.to_sell);
                i++;
            }
        }
    }
    if (!found) error_list_.push_back(NoSuchCompany{});
}

void Market::FetchMarketInfo() {
    std::println("======== GENERAL MARKET INFO ========");
    std::println("List of companies available to fetch:");
    for (const auto& company : companies_) {
        std::println("Name: {}", company.name);
    }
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


void Market::PrintErrors() {
    if (error_list_.empty()) {
        return;
    }

    for (const auto& error : error_list_) {
        std::visit(overloaded{
            [](const UnknownCommand&) {
                std::println("Error: Command is unknown to the terminal.");
            },
            [](const NoSuchCompany&) {
                std::println("Error: That company does not exist.");
            },
            [](const InvalidAmountToBuy&) {
                std::println("Error: Invalid amount to buy.");
            },
            [](const IncorrectSharesAmount&) {
                std::println("Error: Incorrect number of shares.");
            },
            [](const IncorrectPrice&) {
                std::println("Error: Incorrect price.");
            },
            [](const IncorrectUsage&) {
                std::println("Error: Incorrect command usage.");
            },
            [](const NoSuchShares&) {
                std::println("Error: Those shares were not found.");
            },
            [](const NotEnoughtShares& e) {
                std::println("Error: Not enough shares available. You can buy up to {} share(s).", e.possible_shares);
            },
            [](const NotEnoughMoney& e) {
                std::println("Error: Not enough money. You need {:.2f} more.", e.gap);
            }
        }, error);
    }

    error_list_.clear();
}

