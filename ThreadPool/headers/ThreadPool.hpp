#ifndef __THREAD_POOL_HPP__
#define __THREAD_POOL_HPP__

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <future>
#include <functional>
#include <stdexcept>
#include <memory>

class ThreadPool
{
public:
    explicit ThreadPool(const size_t threads);
    
    ~ThreadPool();

    template<class F, class... Args>
    auto enqueue(F&& f, Args&&... args) -> std::future<typename std::invoke_result<F, Args...>::type>;

private:
    std::vector<std::thread> workers;          
    std::queue<std::function<void()>> tasks;   
    
    std::mutex queue_mutex;                    
    std::condition_variable condition;
    bool stop;                                
};

#include "templates/ThreadPool.cpp"

#endif /// __THREAD_POOL_HPP__
