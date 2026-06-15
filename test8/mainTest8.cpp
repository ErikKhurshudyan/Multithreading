#include <iostream>
#include <thread>
#include <semaphore>
#include <vector>

// Ստեղծում ենք սեմաֆոր, որը միաժամանակ թույլ կտա ՄԻԱՅՆ 3 հոսքի մուտք
std::counting_semaphore<3> smph(3); 

void 
accessServer(int id)
{
    std::cout << "Հոսք " << id << "-ը սպասում է մուտքի...\n";
    
    // Վերցնում ենք 1 տեղ (եթե 0 է՝ կսպասի)
    smph.acquire(); 
    
    std::cout << "[+] Հոսք " << id << "-ը մտավ սերվեր: Աշխատում է...\n";
    std::this_thread::sleep_for(std::chrono::seconds(2)); // Նմանակում ենք աշխատանք
    std::cout << "[-] Հոսք " << id << "-ը ավարտեց և ազատում է տեղը:\n";
    
    // Վերադարձնում ենք տեղը, որ մյուսները կարողանան մտնել
    smph.release(); 
}

int
main() {
    std::vector<std::thread> threads;
    
    // Գործարկում ենք 10 հոսք, բայց միաժամանակ միայն 3-ը կկարողանան աշխատել
    for (int i = 1; i <= 10; ++i) {
        threads.push_back(std::thread(accessServer, i));
    }
  
    for (auto& t : threads) {
        t.join();
    }

    return 0;
}
