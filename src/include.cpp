#include "include.hpp"

std::string to_lower(std::string s) {
    for (char &c : s) {
        if (c >= 'A' && c <= 'Z') {
            c+=32;
        }
    }
    return s;
}

void run_unix(const std::string s) {
    system(s.c_str());
}

void present_help() {
    std::println("Currently available commands: ");
    std::println("exit // Leaves the progam");
    std::println("clear // Clears the buffer");
    std::println("help // shows help");
    std::println("fetch (\"Market\") // Presents general info about the market");
    return;
}

