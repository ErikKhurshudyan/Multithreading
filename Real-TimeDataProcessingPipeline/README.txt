# Real-Time Data Processing Pipeline with Unit Tests

A high-performance, production-ready multithreaded C++ data processing pipeline simulating an industrial IoT system. This project demonstrates advanced concurrent programming patterns, strict memory optimization, and automated unit testing using Google Test (GTest).

## 🏗️ Project Structure

The project follows a modular, clean production layout:

├── headers/
│   ├── DataPacket.hpp          # Structural definition of data payloads
│   └── ThreadSafeQueue.hpp     # Template interface for the thread-safe queue
├── templates/
│   └── ThreadSafeQueue.cpp     # Template implementation/instantiation
├── main_utest.cpp              # Core pipeline execution wrapped in Google Test
└── Makefile                    # Automated build configuration

## 🚀 Key Architectural Features

* Thread-Safe Generic Queue: A custom synchronization primitive leveraging std::mutex and std::condition_variable to coordinate safe concurrent data exchanges between arbitrary numbers of production and consumption threads.
* Zero-Copy Move Semantics: Data packets containing dynamic heap-allocated arrays (std::vector<double>) are safely moved across thread boundaries using std::move(), avoiding heavy allocations and runtime overhead.
* Modern C++17 Standards: Fully utilizes type-safe std::optional for non-blocking or conditional content inspection, <chrono> for monotonic precision timing, and <random> (std::mt19937) to guarantee thread-isolated entropy generation.
* Graceful Lifecycle Shutdown: Implements the "Poison Pill" pattern to systematically signal thread termination, ensuring all pending tasks in the pipeline finish processing gracefully without data loss or deadlocks.
* Automated Unit Testing: Integrated with Google Test (GTest) to validate pipeline integration, synchronization correctness, and runtime stability under realistic concurrent loads.

## 🛠️ Compilation and Execution

The project includes a robust Makefile configured for Linux/Ubuntu environments (including WSL).

### Build the Project
To compile the test suite and production pipeline components with standard C++17 conformance and POSIX thread optimizations:

make

### Run the Application and Tests
Execute the compiled test binary directly:

./project_utest

### Clean Build Artifacts
To wipe compiled binaries, object files, and preprocessed outputs:

make clean

## 📊 Sample Output Workflow

Upon running the executable, you will see real-time asynchronous logging as concurrent workers intercept and process simulated sensor payloads:

[ RUN      ] RealTimeDataProcessingPipeline.Play
--- Սկսում ենք իրական ժամանակի տվյալների մշակումը ---
[Consumer 1] մշակեց փաթեթ 0 Սենսոր 2-ից: Գումարը՝ 154.23
[Consumer 2] մշակեց փաթեթ 0 Սենսոր 1-ից: Գումարը՝ 112.45
...
--- Բոլոր սենսորները ավարտեցին աշխատանքը: Ուղարկում ենք Poison Pills ---
Consumer 1 ստացավ ավարտի ազդանշան և փակվում է։
Consumer 2 ստացավ ավարտի ազդանշան և փակվում է։
--- Համակարգը հաջողությամբ և անվտանգ ավարտեց աշխատանքը ---
[       OK ] RealTimeDataProcessingPipeline.Play (167 ms)
