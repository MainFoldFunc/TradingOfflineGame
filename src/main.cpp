#include "main.hpp"

Market M = Market();

Date current_date() {
    return Date{.turn = M.current_day};
}

int main() {
    M.SetupUser();
    M.AddCompany("General Motors", 1000.00, {
        Share(50.00, current_date()),
        Share(50.00, current_date()),
    });

    M.RunRealTime();
    return 0;
}

