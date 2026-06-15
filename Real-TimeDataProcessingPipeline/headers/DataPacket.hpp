#include <vector>
#include <chrono>
#include <random>
#include <thread>
#include <iostream>

struct DataPacket {
    int packet_id;
    int sensor_id;
    std::chrono::system_clock::time_point timestamp;
    std::vector<double> payload;
};
