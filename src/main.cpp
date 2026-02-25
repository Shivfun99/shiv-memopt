#include <iostream>
#include <algorithm>
#include <unistd.h>
#include <filesystem>
#include <fstream>
#include <sys/stat.h>

#include "../include/controller.h"
#include "../include/monitor.h"
#include "../include/utils.h"

static const std::string CGROUP = "/sys/fs/cgroup/memopt";

/* -------------------- Setup cgroup -------------------- */

void setupCgroup() {

    // Enable memory controller (ignore if already enabled)
    writeFile("/sys/fs/cgroup/cgroup.subtree_control", "+memory");

    if (!fileExists(CGROUP)) {
        mkdir(CGROUP.c_str(), 0755);
    }

    writeFile(CGROUP + "/memory.high", "max");
    writeFile(CGROUP + "/memory.max",  "max");
}

/* ------------- Move Chrome processes ---------------- */

void moveExistingChromeToCgroup() {

    for (const auto& entry : std::filesystem::directory_iterator("/proc")) {

        if (!entry.is_directory()) continue;

        std::string pid = entry.path().filename();

        if (!std::all_of(pid.begin(), pid.end(), ::isdigit))
            continue;

        std::ifstream file("/proc/" + pid + "/comm");
        if (!file.is_open()) continue;

        std::string name;
        file >> name;

        if (name.find("chrome") != std::string::npos ||
            name.find("google-chrome") != std::string::npos) {

            writeFile(CGROUP + "/cgroup.procs", pid);
        }
    }
}

/* ------------------------- MAIN ------------------------- */

int main() {

    if (geteuid() != 0) {
        std::cerr << "Run with sudo\n";
        return 1;
    }

    setupCgroup();

    // Move memopt itself into its cgroup
    writeFile(CGROUP + "/cgroup.procs",
              std::to_string(getpid()));

    Monitor monitor;
    Controller controller;

    long long totalRAM = monitor.getTotalRAMBytes();   // Get once (RAM doesn't change)

    std::cout << "memopt started.\n";
    std::cout << "Total RAM: " << totalRAM / (1024 * 1024 * 1024)
              << " GB\n\n";

    while (true) {

        moveExistingChromeToCgroup();

        double pressure = monitor.getMemoryPressure();
        long chromeRSS  = monitor.getChromeRSSMB();

        Mode previous = controller.getMode();
        Mode current  = controller.decide(pressure);

        if (current != previous) {
            controller.applyMode(current, totalRAM);
            std::cout << "Mode changed -> " << current << "\n";
        }

        std::cout << "Pressure: "
                  << pressure
                  << "% | Chrome RSS: "
                  << chromeRSS
                  << " MB\n";

        sleep(1);
    }

    return 0;
}