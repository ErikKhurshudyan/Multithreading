#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

std::mutex mtx;
std::condition_variable cv;
bool is_ready = false; // Սա մեր դրոշակն է (պայմանը)

// ՀՈՍՔ 1: Օգնական (Արտադրող)
void 
assistantWork()
{
    std::cout << "Օգնական. Կտրատում եմ բանջարեղենը (կտևի 3 վայրկյան)...\n";
    std::this_thread::sleep_for(std::chrono::seconds(3)); 

    {
        // Կողպում ենք, որպեսզի անվտանգ փոխենք is_ready փոփոխականը
        std::lock_guard<std::mutex> lock(mtx);
        is_ready = true; 
    }
    
    std::cout << "Օգնական. Պատրաստ է: Ազդանշան եմ տալիս խոհարարին!\n";
    cv.notify_one(); // ՍԱ ԱՐԹՆԱՑՆՈՒՄ Է ՔՆԱԾ ԽՈՀԱՐԱՐԻՆ
}

// ՀՈՍՔ 2: Գլխավոր խոհարար (Սպառող)
void
chefWork() 
{
  std::cout << "Խոհարար. Ես սպասում եմ բանջարեղենին...\n";
  
  std::unique_lock<std::mutex> lock(mtx);

  cv.wait(lock, [] { return is_ready; });

  std::cout << "Խոհարար. Ստացա ազդանշանը, սկսում եմ եփել սուպը!\n";
}

int
main() 
{
    // Ստեղծում ենք հոսքերը միաժամանակ
    std::thread chef(chefWork);
    std::thread assistant(assistantWork);

    chef.join();
    assistant.join();

    std::cout << "Ծրագիրն ավարտվեց:\n";
    return 0;
}
