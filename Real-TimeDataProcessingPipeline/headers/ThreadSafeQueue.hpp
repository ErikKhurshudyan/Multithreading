#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>

template <typename T>
class ThreadSafeQueue 
{
public:
    ThreadSafeQueue() = default;

    ThreadSafeQueue(const ThreadSafeQueue& rhv) = delete;
    ThreadSafeQueue& operator=(const ThreadSafeQueue& rhv) = delete;

    void push(const T value);
    std::optional<T> pop();

    bool empty() const;

private:
    std::queue<T> queue_;
    mutable std::mutex mutex_;
    std::condition_variable cond_var_;
};

#include "templates/ThreadSafeQueue.cpp"
