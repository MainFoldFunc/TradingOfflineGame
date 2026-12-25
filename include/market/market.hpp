#pragma once

#include "include.hpp"
#include "company.hpp"
#include "../user/user.hpp"
#include "../user/user_commands.hpp"
#include "bot.hpp"
#include "market_errors.hpp"
#include "market_orders.hpp"

template<class... Ts>
struct overloaded : Ts... { using Ts::operator()...; };


class Market {
public:

    Market();
    void AddCompany(const std::string &s, double money, std::vector<Share> shares);
    void SetupUser();

    ~Market();
    
    void Turn(); // Runs a game turn and reutrns zero if everything went well and other for errors

    void ProcessOrders(); // Processes every Market ordered made at the end of a game turn //

    int current_turn = 0; 
    bool game_stop = false;

private:
    void RegisterCommands();
    std::vector<std::string> Tokenize(const std::string &input);
    void ProcessUserQuery(const std::string &input);

    void PrintErrors();

    void FetchMarketInfo();
    void FetchPortfolioInfo();
    void FetchCompanyInfo(const std::string &s);

    bool CompanyExsists(const std::string &s);
    std::expected<Company*, MarketError> GetCompany(const std::string &s);
    std::expected<Portfolio*, MarketError> GetPortfolio(TraderId id);
    TraderId CreateId();

    std::expected<void, MarketError> BuyShares(const std::string &company, int max_willing_price, int amount, TraderId id);
    std::expected<void, MarketError> SellShares(const std::string &company, int sell_price, int amount, TraderId id);

    void PlaceOrder(Order order);


    bool turn_over_ = false;
    std::unordered_map<std::string, Command> commands_;
    std::vector<Company> companies_;
    User user_;
    std::vector<Bot> bots_;
    std::vector<MarketError> error_list_;
    TraderId id_possible_gen = 0;
    std::queue<Order> order_queue_;
};

size_t first_non_bought_index(const std::vector<Share>& vs);
