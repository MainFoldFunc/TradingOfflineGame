#include "market/market.hpp"

Market::Market(std::vector<Company> starting_companies) {
    RegisterCommands();
    for (auto &c : starting_companies) {
        c.market_value = get_company_value(c);
        sort_shares(c);
        companies_.push_back(c);
    }
    user_.portfolio.money = 1000;
}

bool Market::CompanyExsists(std::string s) {
    bool is = false;
    for (const auto &c : companies_) {
        if (to_lower(c.name) == to_lower(s)) {
            is = true;
        }
    }
    return is;
}

std::expected<Company*, MarketError> Market::GetCompany(std::string s) {
    for (auto &c : companies_) {
        if (to_lower(c.name) == to_lower(s)) {
            return &c;
        }
    }
    return std::unexpected(NoSuchCompany{});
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
    commands_["buy_share"] = {
        "Buys a share with specific values given by the user",
        [this](const auto &args) {
            if (args.size() < 2) {
                std::println("Usage: buy_share <\"Company name\"> <max_willing_price> <amount>");
                error_list_.push_back(IncorrectUsage{});
            }
            if (!CompanyExsists(args.at(0))) {
                error_list_.push_back(NoSuchCompany{});
            }
            if (stoi(args.at(1)) < 0) {
                error_list_.push_back(IncorrectPrice{});
            }
            if (stoi(args.at(2)) < 0) {
                error_list_.push_back(IncorrectSharesAmount{});
            }
            auto res = BuyShares(args.at(0), stoi(args.at(1)), stoi(args.at(2)));
            if (res) {
                std::vector<Share*> ss = *res;
                for (auto &s : ss) {
                    user_.portfolio.shares.push_back(s);
                }
            } else {
                error_list_.push_back(res.error());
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


size_t first_non_bought_index(std::vector<Share> &vs) {
    size_t i = 0;
    while (i < vs.size()) {
        if (vs.at(i).bought == false) return i;
        i++;
    }
    return -1;
}


std::expected<std::vector<Share*>, MarketError> 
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
    int total_price = 0;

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

    user_.portfolio.money -= total_price;
    for (Share* s : shares_to_buy) {
        s->bought = true;
    }

    return shares_to_buy;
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
        error_list_.push_back(UnknownCommand{});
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
    if (!found) error_list_.push_back(NoSuchCompany{});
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
        PrintErrors();
    }
    current_turn++;
    return;
}


template<class... Ts>
struct overloaded : Ts... { using Ts::operator()...; };

void Market::PrintErrors() {
    if (error_list_.empty()) {
        return;
    }

    for (const auto& error : error_list_) {
        std::visit(overloaded{
            [](const UnknownCommand&) {
                std::println("Error: Command is unkown to the terminal.");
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
                std::println("Error: Not enough money. You need {} more.", e.gap);
            }
        }, error);
    }

    error_list_.clear();
}

