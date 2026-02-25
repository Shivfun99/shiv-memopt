#include <fstream>
#include <ctime>
#include <string>
#include "../include/logger.h"

long getKSMShared() {
    std::ifstream file("/sys/kernel/mm/ksm/pages_shared");
    long value = 0;
    file >> value;
    return value;
}

double getZramRatio() {
    std::ifstream file("/sys/block/zram0/mm_stat");

    long orig_data = 0;
    long compr_data = 0;

    if (file >> orig_data >> compr_data) {
        if (compr_data == 0)
            return 1.0;
        return (double)orig_data / compr_data;
    }

    return 1.0;
}

Logger::Logger(const std::string& path) : filePath(path) {

    std::ofstream file(filePath, std::ios::app);

    // If file is empty, add header
    if (file.tellp() == 0) {
        file << "timestamp,pressure,mode,chrome_rss_kb,ksm_shared,zram_ratio\n";
    }
}

void Logger::log(double pressure, Mode mode, long chromeMem) {

    std::ofstream file(filePath, std::ios::app);

    std::time_t now = std::time(nullptr);

    long shared = getKSMShared();
    double ratio = getZramRatio();

    file << now << ","
         << pressure << ","
         << mode << ","
         << chromeMem << ","
         << shared << ","
         << ratio
         << "\n";
}