#pragma once

#include "include.hpp"

struct Command {
    std::string desc;
    std::function<void(const std::vector<std::string> &args)> execute;
};

