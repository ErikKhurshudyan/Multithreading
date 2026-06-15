#include <iostream>
#include <future> // std::async-ի և std::future-ի համար
#include <chrono>
#include <thread>

// Սա այն ծանր ֆունկցիան է, որը պետք է արդյունք (int) վերադարձնի
int
complexCalculation() 
{
    std::cout << "Ֆոնային հոսք. Սկսեցի բարդ հաշվարկը (կտևի 2 վայրկյան)...\n";
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    return 42; // Վերադարձնում ենք պատասխանը
}

int
main()
{
    std::cout << "Գլխավոր հոսք. Հանձնարարում եմ առաջադրանքը:\n";

    // std::async-ը սկսում է աշխատանքը և միանգամից մեզ է տալիս future օբյեկտ
    // std::launch::async-ը ստիպում է անպայման առանձին հոսք ստեղծել
    std::future<int> result_ticket = std::async(std::launch::async, complexCalculation);

    std::cout << "Գլխավոր հոսք. Մինչ խնդիրը լուծվում է, ես կարող եմ ուրիշ գործ անել:\n";
    // ... այստեղ կարող ես այլ գործողություններ գրել ...

    std::cout << "Գլխավոր հոսք. Հիմա ինձ պետք է պատասխանը: Սպասում եմ...\n";

    // .get() ֆունկցիան ԿԱՆԳՆԵՑՆՈՒՄ Է գլխավոր հոսքը այնքան ժամանակ, մինչև պատասխանը պատրաստ լինի:
    // Եթե պատասխանն արդեն պատրաստ է, այն կվերադարձնի այն ակնթարթորեն:
    const int answer = result_ticket.get(); 

    std::cout << "Գլխավոր հոսք. Վերջնական պատասխանը ստացված է: " << answer << "\n";

    return 0;
}
