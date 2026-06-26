#include <gtest/gtest.h>
#include "headers/ThreadPool.hpp"
#include <atomic>
#include <chrono>
#include <vector>

TEST(ThreadPoolTest, BasicTaskExecution)
{
    ThreadPool pool(2);
    std::atomic<bool> task_executed{false};

    pool.enqueue([&task_executed]() {
        task_executed = true;
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    EXPECT_TRUE(task_executed) << "Error: Task was not executed.";
}

TEST(ThreadPoolTest, FutureReturnValues)
{
    ThreadPool pool(4);

    auto add_func = [](int a, int b) -> int {
        return a + b;
    };

    std::future<int> res1 = pool.enqueue(add_func, 10, 20);
    std::future<int> res2 = pool.enqueue(add_func, 100, 50);
    
    std::future<std::string> res3 = pool.enqueue([](const std::string& s) {
        return "Hello " + s;
    }, "Ero");

    EXPECT_EQ(res1.get(), 30);
    EXPECT_EQ(res2.get(), 150);
    EXPECT_EQ(res3.get(), "Hello Ero");
}

TEST(ThreadPoolTest, ConcurrentExecution)
{
    ThreadPool pool(4);
    std::atomic<int> counter{0};
    const int NUM_TASKS = 1000;

    for (int i = 0; i < NUM_TASKS; ++i) {
        pool.enqueue([&counter]() {
            std::this_thread::sleep_for(std::chrono::microseconds(1));
            counter++;
        });
    }

    auto start_time = std::chrono::steady_clock::now();
    while (counter < NUM_TASKS) {
        auto current_time = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::seconds>(current_time - start_time).count() > 2) {
            break; // Timeout
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    EXPECT_EQ(counter, NUM_TASKS) << "Error: Concurrent execution failed.";
}

int
main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
