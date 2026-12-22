#include "main.hpp"
int main() {
    Market m = Market();
    while (m.game_stop != true) {
        if (m.Turn() == TurnCodes::ExitProgram) m.game_stop = true;
    }
    return 0;
}
