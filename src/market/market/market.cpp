#include "market/market.hpp"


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
    // Bot decision logic goes here — bots call PlaceOrder(...)
}

void Market::StepWorldEvents() {
    // Random world event logic goes here
}

void Market::RunRealTime() {
    using namespace std::chrono;
    constexpr auto kTick = 100ms;

    std::print("(terminal) ({}): ", current_day);
    std::fflush(stdout);

    std::thread input_thread([this] {
        std::string line;
        while (!game_stop.load() && std::getline(std::cin, line)) {
            const bool is_quit = (line == "quit" || line == "exit");
            raw_command_queue_.Push(std::move(line));
            if (is_quit) {
                break;
            }
        }
        if (std::cin.eof()) {
            game_stop.store(true);
        }
    });

    auto next_tick = steady_clock::now();
    int tick_count = 0;

    while (!game_stop.load()) {
        bool handled_input = false;

        while (auto cmd = raw_command_queue_.TryPop()) {
            ProcessUserQuery(*cmd);
            handled_input = true;
        }

        if (tick_count > 0 && tick_count % 5 == 0) {
            StepBots();
        }
        if (tick_count > 0 && tick_count % 50 == 0) {
            StepWorldEvents();
        }

        ProcessOrders();

        if (handled_input) {
            PrintErrors();
            if (!game_stop.load()) {
                std::print("(terminal) ({}): ", current_day);
                std::fflush(stdout);
            }
        }

        ++tick_count;
        if (tick_count % 50 == 0) {
            current_day++;
        }
        next_tick += kTick;
        std::this_thread::sleep_until(next_tick);
    }

    if (input_thread.joinable()) {
        input_thread.join();
    }
}
