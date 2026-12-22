#include "main.hpp"
int main() {
    Market m = Market({Company{
            .name = "General Motors",
            .market_value = 100, 
            .shares = {}, 
            .open_shares = {}
    }});
    while (m.game_stop != true) {
        if (m.Turn() == TurnCodes::ExitProgram) m.game_stop = true;
    }
    return 0;
}
