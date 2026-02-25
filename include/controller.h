#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <string>

enum Mode {
    NORMAL = 0,
    MODERATE,
    AGGRESSIVE,
    EMERGENCY
};

class Controller {
private:
    Mode currentMode = NORMAL;

public:
    Mode decide(double pressure);
    void applyMode(Mode mode, long long totalRAM);
    Mode getMode() const;
};

#endif