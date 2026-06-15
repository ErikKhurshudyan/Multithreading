#include <iostream>
#include <thread>
#include <atomic> // Ավելացնում ենք գրադարանը

// Ոչ մի mutex պետք չէ: Պարզապես int-ի փոխարեն գրում ենք atomic<int>
std::atomic<int> shared_counter(0); 

void
work()
{
    for (int i = 0; i < 100000; ++i) {
        // Այս պարզ գումարումն արդեն 100% ապահով է հազարավոր հոսքերի դեպքում:
        // Պրոցեսորն ինքը թույլ չի տա, որ իրար խանգարեն:
        shared_counter++; 
    }
}

int
main()
{
    std::thread t1(work);
    std::thread t2(work);

    t1.join();
    t2.join();

    // Միշտ ապահով կտպի 200,000, իսկ ծրագիրը կաշխատի շատ անգամ ավելի արագ, քան mutex-ով
    std::cout << "Ատոմային վերջնական արժեքը: " << shared_counter << "\n"; 
    return 0;
}
