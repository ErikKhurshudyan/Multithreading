#include <iostream>
#include <thread>
#include <string>

void 
assistantWork(const std::string& orderName, const int count)
 {
    std::cout << "Օգնական. Ստացա պատվերը: Պատրաստում եմ " 
              << count << " հատ " << orderName << "...\n";
}

int
main()
  {
    std::cout << "Գլխավոր հոսք. Տալիս ենք հանձնարարություններ:\n";

    // Ստեղծում ենք հոսք: 
    // 1-ին արգումենտ՝ ֆունկցիայի անունը (assistantWork)
    // 2-րդ արգումենտ՝ պատվերի անունը ("Սուրճ")
    // 3-րդ արգումենտ՝ քանակը (3)
    std::thread assistant1(assistantWork, "Սուրճ", 3);
    
    // Կարող ենք անգամ 2-րդ օգնականին կանչել լրիվ ուրիշ թվերով
    std::thread assistant2(assistantWork, "Թեյ", 5);

    // Պարտադիր սպասում ենք, որ երկուսն էլ ավարտեն իրենց գործը
    assistant1.join();
    assistant2.join();

    std::cout << "Գլխավոր հոսք. Բոլոր պատվերները պատրաստ են:\n";
    return 0;
}
