#include <iostream>
#include <string>
#include <cstdlib>
#include "../include/utils.h"
#include "../include/zram.h"

namespace ZRAM {

static bool enabled = false;

void enable(long long totalRAMBytes) {

    if (enabled) return;   // 🔥 Prevent re-enabling

    long long size = totalRAMBytes / 2;

    system("modprobe zram");

    writeFile("/sys/block/zram0/reset", "1");
    writeFile("/sys/block/zram0/disksize",
              std::to_string(size));

    system("mkswap /dev/zram0");
    system("swapon /dev/zram0");

    enabled = true;

    std::cout << "ZRAM enabled\n";
}

void disable() {

    if (!enabled) return;  // Prevent double disable

    system("swapoff /dev/zram0");
    writeFile("/sys/block/zram0/reset", "1");

    enabled = false;

    std::cout << "ZRAM disabled\n";
}

}