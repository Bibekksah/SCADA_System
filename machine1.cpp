#include "machineservice.h"
#include <QRandomGenerator>

void readMachine1Data(int &temp, int &press) {
    // 1. Calculate live dynamic telemetry variations
    temp += QRandomGenerator::global()->bounded(-3, 6);
    if (temp < 40) temp = 45; // Baseline floor limit

    // 2. Calculate Pressure scales
    press += QRandomGenerator::global()->bounded(-4, 5);
    if (press < 10) press = 15;
}
