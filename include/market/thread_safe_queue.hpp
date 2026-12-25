#pragma once

#include "include.hpp"

template <typename T>
class ThreadSafeQueue {
public:
    void Push(T item);
    std::optional<T> TryPop();

private:
    std::mutex mtx_;
    std::queue<T> queue_;
};

