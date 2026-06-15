#include "headers/ThreadSafeQueue.hpp"

template <typename T>
void 
ThreadSafeQueue<T>::push(const T value)
{
    std::lock_guard<std::mutex> lock(mutex_);
    queue_.push(std::move(value));
    cond_var_.notify_one();
}

template <typename T>
std::optional<T> 
ThreadSafeQueue<T>::pop()
{
    std::unique_lock<std::mutex> lock(mutex_);
    cond_var_.wait(lock, [this] { return !queue_.empty(); });  

    const T value = std::move(queue_.front());
    queue_.pop();
    return value;
}

template <typename T>
bool 
ThreadSafeQueue<T>::empty() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return queue_.empty();
}
