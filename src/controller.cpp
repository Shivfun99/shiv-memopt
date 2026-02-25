#include "../include/controller.h"
#include "../include/utils.h"
#include <string>
#include "../include/zram.h"
#include "../include/ksm.h"

static const std::string CGROUP = "/sys/fs/cgroup/memopt";

Mode Controller::getMode() const {
    return currentMode;
}

Mode Controller::decide(double pressure) {

    switch (currentMode) {

        case NORMAL:
            if (pressure > 55)
                currentMode = MODERATE;
            break;

        case MODERATE:
            if (pressure > 75)
                currentMode = AGGRESSIVE;
            else if (pressure < 50)
                currentMode = NORMAL;
            break;

        case AGGRESSIVE:
            // Updated threshold here
            if (pressure > 82)
                currentMode = EMERGENCY;
            else if (pressure < 65)
                currentMode = MODERATE;
            break;

        case EMERGENCY:
            if (pressure < 75)
                currentMode = AGGRESSIVE;
            break;
    }

    return currentMode;
}

void Controller::applyMode(Mode mode,
                           long long totalRAM) {

    long long high80 = totalRAM * 80 / 100;
    long long high70 = totalRAM * 70 / 100;
    long long high60 = totalRAM * 60 / 100;

    switch(mode) {

        case NORMAL:
            writeFile(CGROUP + "/memory.high", "max");
            writeFile(CGROUP + "/memory.max",  "max");
            ZRAM::disable();
            KSM::disable();
            break;

        case MODERATE:
            writeFile(CGROUP + "/memory.high",
                      std::to_string(high80));
            writeFile(CGROUP + "/memory.max", "max");
            ZRAM::enable(totalRAM);
            KSM::enable(1);
            break;

        case AGGRESSIVE:
            writeFile(CGROUP + "/memory.high",
                      std::to_string(high70));
            writeFile(CGROUP + "/memory.max",
                      std::to_string(high80));
            ZRAM::enable(totalRAM);
            KSM::enable(2);
            break;

        case EMERGENCY:
            writeFile(CGROUP + "/memory.high",
                      std::to_string(high60));
            writeFile(CGROUP + "/memory.max",
                      std::to_string(high70));
            writeFile(CGROUP + "/memory.reclaim", "1G");
            ZRAM::enable(totalRAM);
            KSM::enable(3);
            break;
    }
}