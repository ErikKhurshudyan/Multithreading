#include <iostream>
#include <thread>
#include <functional> // std::ref-ի համար

// Ուշադրություն: Ընդունում ենք հղումով (&)
void
addBonus(int& score) 
{
    score += 100;
}

int
 main() 
{
   int myScore = 50;

    // ❌ ՍԽԱԼ Է: Կոմպիլյատորը թույլ չի տա, որովհետև վախենում է, որ myScore-ը կջնջվի մինչ հոսքի ավարտը
    // std::thread t(addBonus, myScore); 

    // ✅ ՃԻՇՏ Է: Մենք հատուկ հրամայում ենք՝ "Փոխանցիր հղումով"
    std::thread t(addBonus, std::ref(myScore)); 

    t.join();
    
    std::cout << "Վերջնական միավորը: " << myScore << "\n"; // Կտպի 150
    return 0;
}
