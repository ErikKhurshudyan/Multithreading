# Advanced C++17 Thread Pool Library

## Overview
A production-ready, high-performance Thread Pool implementation in C++17. This project provides a robust concurrency framework that allows for asynchronous task execution, efficient thread management, and seamless result retrieval using modern C++ features. 

It is designed to eliminate the overhead of frequent thread creation and destruction by reusing a fixed pool of worker threads, making it ideal for high-throughput, CPU-bound applications.

## 🚀 Key Features
* **Variadic Templates & Perfect Forwarding:** Accepts any callable object (functions, lambdas, bind expressions) with any number of arguments without type restrictions.
* **Asynchronous Results:** Fully integrated with `std::future` and `std::packaged_task`, allowing the main thread to safely retrieve return values or catch exceptions from the worker threads.
* **Thread-Safe Task Queue:** Utilizes `std::mutex` and `std::condition_variable` to ensure completely synchronized, race-condition-free task distribution.
* **Graceful Shutdown (RAII):** The destructor safely signals all threads to finish their pending tasks and gracefully joins them, guaranteeing zero memory leaks or hanging threads.
* **Comprehensive Unit Testing:** Covered by Google Test (GTest), including basic execution validations, return value checks, and concurrent stress tests (1000+ tasks).

## 🏗️ Project Structure
```text
├── headers/
│   └── ThreadPool.hpp       # Template interface, std::future wrapping logic
├── templates/
│   └── ThreadPool.cpp       # Worker lifecycle management and destructor
├── main_utest.cpp           # Google Test suite covering various scenarios
└── Makefile                 # Build configuration

Usage Example

#include <iostream>
#include "headers/ThreadPool.hpp"

int main() {
    // Initialize a pool with 4 worker threads
    ThreadPool pool(4);

    // Enqueue a task that returns a string
    auto future_result = pool.enqueue([](const std::string& name) {
        return "Task completed by: " + name;
    }, "Worker 1");

    // Do other work in the main thread...

    // Retrieve the result (blocks until the worker finishes)
    std::cout << future_result.get() << std::endl;

    return 0; // Pool is safely destroyed here
}

Compilation and Execution
Ensure you have a C++17 compatible compiler (GCC/Clang) and the Google Test library installed on your system.

Compile the project:
g++ -std=c++17 -pthread src/ThreadPool.cpp main_utest.cpp -lgtest -lgtest_main -o threadpool_test

Run the test suite:
    ./threadpool_test

Expected Output

[==========] Running 3 tests from 1 test suite.
[----------] Global test environment set-up.
[----------] 3 tests from ThreadPoolTest
[ RUN      ] ThreadPoolTest.BasicTaskExecution
[       OK ] ThreadPoolTest.BasicTaskExecution (50 ms)
[ RUN      ] ThreadPoolTest.FutureReturnValues
[       OK ] ThreadPoolTest.FutureReturnValues (0 ms)
[ RUN      ] ThreadPoolTest.ConcurrentExecution
[       OK ] ThreadPoolTest.ConcurrentExecution (18 ms)
[----------] 3 tests from ThreadPoolTest (68 ms total)
[==========] 3 tests from 1 test suite ran. (68 ms total)
[  PASSED  ] 3 tests.