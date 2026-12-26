#include "main.hpp"
#include "window.hpp"

Market M;

Date current_date() {
    return Date{.turn = M.current_day}; // Change `.turn` to `.day` if you renamed it in Date
}

int main() {
    M.SetupUser();
    M.AddCompany("General Motors", 1000.00, {
        Share(50.00, current_date()),
        Share(50.00, current_date()),
    });

    gui::Window window;
    if (!window.init(1280, 720, "Market Terminal")) {
        return 1;
    }

    using clock = std::chrono::steady_clock;
    constexpr auto kMarketTick = std::chrono::milliseconds(100);
    auto last_tick = clock::now();
    float change = 0.01;
    while (!window.should_close() && !M.game_stop) {
        window.poll_events();

        const auto now = clock::now();
        int steps = 0;
        while (now - last_tick >= kMarketTick && steps < 5) {
            M.Step();
            last_tick += kMarketTick;
            ++steps;
        }
        if (steps == 5) {
            last_tick = now;
        }

        window.begin_frame(0.08f, 0.09f, 0.12f);
        window.end_frame();
    }

    return 0;
}

