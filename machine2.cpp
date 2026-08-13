#include "machineservice.h"
#include <QFile>
#include <QTextStream>
#include <QRandomGenerator>

int readMachine2Temperature() {
    // Read your host laptop's thermal monitoring zone natively
    QFile tempFile("/sys/class/thermal/thermal_zone0/temp");
    if (tempFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&tempFile);
        int rawTemp = in.readAll().trimmed().toInt();
        tempFile.close();
        if (rawTemp > 0) return rawTemp / 1000; // Converts millidegrees to standard Celsius
    }
    // Fallback room temp scale if file access layer hits security sandbox locks
    return QRandomGenerator::global()->bounded(45, 55);
}
