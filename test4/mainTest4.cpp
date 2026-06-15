#include <iostream>
#include <thread>
#include <mutex> // Ավելացնում ենք mutex գրադարանը

int shared_counter = 0;
int shared_counter1 = 0;
std::mutex mtx; // Ստեղծում ենք ընդհանուր կողպեք (գրիչ)

void
work()
{
    for (int i = 0; i < 100000; ++i) {
        mtx.lock();       // 1. Վերցնում ենք գրիչը (ԿՈՂՊՈՒՄ ԵՆՔ)
        shared_counter++; // 2. Անվտանգ փոփոխում ենք արժեքը
        mtx.unlock();     // 3. Վայր ենք դնում գրիչը (ԲԱՑՈՒՄ ԵՆՔ)
    }
}

void 
work1()
 {
    for (int i = 0; i < 100000; ++i) {
        // Ստեղծվելիս ավտոմատ անում է mtx.lock()
        std::lock_guard<std::mutex> guard(mtx); 
        
        shared_counter1++; 
        
    } // Այստեղ for ցիկլի բլոկն ավարտվում է, guard-ը ոչնչանում է և ավտոմատ կանչում է mtx.unlock()
}
int
 main()
{
    std::thread t1(work);
    std::thread t2(work);

    t1.join();
    t2.join();

    // Այժմ ՄԻՇՏ հաստատակամ կտպի ճիշտ 200,000
    std::cout << "Վերջնական արժեքը: " << shared_counter << "\n";
    
    /// Կամ կարող ենք օգտագործել std::lock_guard, որը ավտոմատ կերպով կառավարվում է և ապահովում է, որ գրիչը միշտ բացվի, նույնիսկ եթե ինչ-որ բան սխալ է լինում:
    
    std::thread t3(work1);
    std::thread t4(work1);

    t3.join();
    t4.join();

    // Այժմ ՄԻՇՏ հաստատակամ կտպի ճիշտ 200,000
    std::cout << "Վերջնական արժեքը: " << shared_counter1 << "\n";
    return 0;
}
