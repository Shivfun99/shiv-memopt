#ifndef MONITOR_H
#define MONITOR_H
typedef long long ll;
class Monitor {
public:
    double getMemoryPressure();
    double getPSIPressure();
    long getChromeRSSMB();
    ll getTotalRAMBytes();
};

#endif