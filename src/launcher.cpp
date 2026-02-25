#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fstream>
#include <iostream>

static const std::string CGROUP = "/sys/fs/cgroup/memopt";

void launchChrome() {

    pid_t pid = fork();

    if (pid == 0) {
        // Child process

        // Move this process into cgroup BEFORE exec
        std::ofstream procs(CGROUP + "/cgroup.procs");
        if (procs.is_open())
            procs << getpid();

        execlp("google-chrome", "google-chrome", NULL);

        exit(1); // if exec fails
    }

    std::cout << "Chrome launched inside memopt cgroup\n";
}