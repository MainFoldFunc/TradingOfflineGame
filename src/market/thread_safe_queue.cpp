#include "market/thread_safe_queue.hpp"

template <typename T>
void ThreadSafeQueue<T>::Push(T item) {
    std::scoped_lock lock(mtx_);
    queue_.push(std::move(item));
}
template <typename T>
std::optional<T> ThreadSafeQueue<T>::TryPop() {
    std::scoped_lock lock(mtx_);
    if (queue_.empty()) return std::nullopt;
    T item = std::move(queue_.front());
    queue_.pop();
    return item;
}
template class ThreadSafeQueue<std::string>;
