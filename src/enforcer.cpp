#include <filesystem>
#include <fstream>
#include <thread>
#include <chrono>
#include <algorithm>
#include "../include/enforcer.h"
#include "../include/utils.h"

static const std::string CGROUP = "/sys/fs/cgroup/memopt";

bool isChrome(const std::string &pid) {

    std::ifstream file("/proc/" + pid + "/cmdline");
    if (!file.is_open()) return false;

    std::string cmd;
    std::getline(file, cmd);

    return cmd.find("chrome") != std::string::npos;
}

void Enforcer::run() {

    while (true) {

        for (auto &entry :
             std::filesystem::directory_iterator("/proc")) {

            if (!entry.is_directory()) continue;

            std::string pid =
                entry.path().filename();

            if (!std::all_of(pid.begin(),
                             pid.end(),
                             ::isdigit))
                continue;

            if (isChrome(pid))
                writeFile(CGROUP + "/cgroup.procs",
                          pid);
        }

        std::this_thread::sleep_for(
            std::chrono::seconds(2));
    }
}