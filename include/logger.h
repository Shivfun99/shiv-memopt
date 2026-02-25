#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include "controller.h"

class Logger {
private:
    std::string filePath;

public:
    Logger(const std::string& path);
    void log(double pressure, Mode mode, long chromeMem);
};

#endif