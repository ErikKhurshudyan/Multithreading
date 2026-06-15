#include "gtest/gtest.h"
#include "headers/DataPacket.hpp"
#include "headers/ThreadSafeQueue.hpp"
#include <thread>

void 
consumer_task(const int consumer_id, ThreadSafeQueue<DataPacket>& queue)
{
    while (true) {
        std::optional<DataPacket> packet_opt = queue.pop();
        
        if (packet_opt.has_value()) {
            DataPacket packet = std::move(packet_opt.value());

            if (packet.sensor_id == -1) {
                std::cout << "Consumer " << consumer_id << " ստացավ ավարտի ազդանշան և փակվում է։\n";
                break; 
            }

            double sum = 0;
            for (double val : packet.payload) {
                sum += val;
            }

            std::cout << "[Consumer "     << consumer_id << "] մշակեց փաթեթ " 
                      << packet.packet_id << " Սենսոր "  << packet.sensor_id 
                      << "-ից: Գումարը՝ " << sum         << "\n";
        }
    }
}

void 
producer_task(const int sensor_id, ThreadSafeQueue<DataPacket>& queue, const int packets_to_generate)
{
    std::mt19937 rng(sensor_id); 
    std::uniform_real_distribution<double> value_dist(20.0, 80.0); 
    std::uniform_int_distribution<int> sleep_dist(10, 50);

    for (int i = 0; i < packets_to_generate; ++i) {
        DataPacket packet;
        packet.packet_id = i;
        packet.sensor_id = sensor_id;
        packet.timestamp = std::chrono::system_clock::now();
        
        for (int j = 0; j < 3; ++j) {
            packet.payload.push_back(value_dist(rng));
        }

        queue.push(std::move(packet));

        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_dist(rng)));
    }
}

TEST(RealTimeDataProcessingPipeline, Play) 
{
    const int NUM_PRODUCERS = 3; 
    const int NUM_CONSUMERS = 2;   
    const int PACKETS_PER_PRODUCER = 5; 

    ThreadSafeQueue<DataPacket> queue;
    std::vector<std::thread> producers;
    std::vector<std::thread> consumers;

    std::cout << "--- Սկսում ենք իրական ժամանակի տվյալների մշակումը ---\n";

    
    for (int i = 0; i < NUM_CONSUMERS; ++i) {
        consumers.emplace_back(consumer_task, i + 1, std::ref(queue));
    }

    for (int i = 0; i < NUM_PRODUCERS; ++i) {
        producers.emplace_back(producer_task, i + 1, std::ref(queue), PACKETS_PER_PRODUCER);
    }

    for (auto& prod : producers) {
        prod.join();
    }
    std::cout << "--- Բոլոր սենսորները ավարտեցին աշխատանքը: Ուղարկում ենք Poison Pills ---\n";

    for (int i = 0; i < NUM_CONSUMERS; ++i) {
        DataPacket poison_pill;
        poison_pill.sensor_id = -1;
        queue.push(std::move(poison_pill));
    }

    for (auto& cons : consumers) {
        cons.join();
    }

    std::cout << "--- Համակարգը հաջողությամբ և անվտանգ ավարտեց աշխատանքը ---\n";    
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
