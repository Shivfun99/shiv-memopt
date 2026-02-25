#include <fstream>
#include <string>
#include <algorithm>
#include <filesystem>
#include <cstdio>
#include "../include/monitor.h"

double Monitor::getMemoryPressure() {

    std::ifstream file("/proc/meminfo");
    std::string key;
    long value;
    std::string unit;

    long total = 0, available = 0;

    while (file >> key >> value >> unit) {
        if (key == "MemTotal:")
            total = value;
        if (key == "MemAvailable:")
            available = value;
    }

    if (total == 0) return 0;

    return (double)(total - available) / total * 100.0;
}

long Monitor::getChromeRSSMB() {

    long totalKB = 0;

    for (const auto& entry : std::filesystem::directory_iterator("/proc")) {

        if (!entry.is_directory()) continue;

        std::string pid = entry.path().filename();

        if (!std::all_of(pid.begin(), pid.end(), ::isdigit))
            continue;

        std::ifstream comm("/proc/" + pid + "/comm");
        if (!comm.is_open()) continue;

        std::string name;
        comm >> name;

        if (name.find("chrome") == std::string::npos)
            continue;

        std::ifstream status("/proc/" + pid + "/status");
        if (!status.is_open()) continue;

        std::string line;

        while (std::getline(status, line)) {
            if (line.find("VmRSS:") != std::string::npos) {
                long value = 0;
                sscanf(line.c_str(), "VmRSS: %ld kB", &value);
                totalKB += value;
                break;
            }
        }
    }

    return totalKB / 1024;
}

double Monitor::getPSIPressure() {

    std::ifstream file("/proc/pressure/memory");
    std::string line;

    while (std::getline(file, line)) {
        if (line.find("some") != std::string::npos) {
            size_t pos = line.find("avg10=");
            if (pos != std::string::npos)
                return std::stod(line.substr(pos + 6));
        }
    }
    return 0.0;
}
long long Monitor::getTotalRAMBytes() {

    std::ifstream file("/proc/meminfo");
    std::string key;
    long value;
    std::string unit;

    while (file >> key >> value >> unit) {
        if (key == "MemTotal:")
            return value * 1024LL; // convert kB → bytes
    }

    return 0;
}