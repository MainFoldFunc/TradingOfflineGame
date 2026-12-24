#pragma once

#include "include.hpp"
#include "share.hpp"

struct Portfolio {
    std::vector<Share*> shares;
    int money;
};
