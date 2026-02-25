#include "../include/utils.h"
#include "../include/ksm.h"
#include <iostream>

namespace KSM {

void enable(int level) {

    writeFile("/sys/kernel/mm/ksm/run", "1");

    if (level == 1) {
        writeFile("/sys/kernel/mm/ksm/pages_to_scan", "100");
        writeFile("/sys/kernel/mm/ksm/sleep_millisecs", "100");
    }
    else if (level == 2) {
        writeFile("/sys/kernel/mm/ksm/pages_to_scan", "500");
        writeFile("/sys/kernel/mm/ksm/sleep_millisecs", "50");
    }
    else if (level == 3) {
        writeFile("/sys/kernel/mm/ksm/pages_to_scan", "1000");
        writeFile("/sys/kernel/mm/ksm/sleep_millisecs", "10");
    }

    std::cout << "KSM enabled (level " << level << ")\n";
}

void disable() {

    writeFile("/sys/kernel/mm/ksm/run", "0");

    std::cout << "KSM disabled\n";
}

}