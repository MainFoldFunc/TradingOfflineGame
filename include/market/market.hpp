#pragma once

#include "include.hpp"
#include "company.hpp"
#include "../user/user.hpp"
#include "../user/user_commands.hpp"
#include "bot.hpp"

struct UnknownCommand{};
struct NoSuchCompany{};
struct InvalidAmountToBuy{};
struct IncorrectSharesAmount{};
struct IncorrectPrice{};
struct IncorrectUsage{};
struct NoSuchShares{};
struct NotEnoughtShares{
    int possible_shares;
};
struct NotEnoughMoney {
    double gap;
};

using MarketError = std::variant<
    InvalidAmountToBuy,
    NoSuchCompany,
    IncorrectSharesAmount,
    IncorrectPrice,
    IncorrectUsage,
    NoSuchShares,
    NotEnoughtShares,
    NotEnoughMoney,
    UnknownCommand
>;


class Market {
public:
    Market(std::vector<Company> starting_companies = {});
    ~Market();
    
    void Turn(); // Runs a game turn and reutrns zero if everything went well and other for errors

    void PrintErrors();

    int current_turn = 0; 
    bool game_stop = false;
private:
    void ProcessUserQuery(const std::string &input);

    void FetchMarketInfo();
    void FetchPortfolioInfo();
    void FetchCompanyInfo(const std::string &s);

    void RegisterCommands();
    std::vector<std::string> Tokenize(const std::string &input);
   
    bool CompanyExsists(const std::string &s);
    std::expected<Company*, MarketError> GetCompany(const std::string &s);
    std::expected<void, MarketError> BuyShares(const std::string &company, int max_willing_price, int amount); // Only users uses this method, not bots //

    bool turn_over_ = false;
    std::unordered_map<std::string, Command> commands_;
    std::vector<Company> companies_;
    User user_;
    std::vector<Bot> bots_;

    std::vector<MarketError> error_list_;
};


