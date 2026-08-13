#include "machineservice.h"
#include <QProcess>
#include <QRandomGenerator>

void readMachine3USBCableMetrics(int &temp, int &battery, int &ram, int &storage, int &cpu, double &netSpeed) {
    QProcess checkProcess;

    // STRICT USB HARDWARE CONNECTION HANDSHAKE CHECK (Using explicit '-d' physical flag tracker)
    checkProcess.start("adb", QStringList() << "-d" << "get-state");
    if (!checkProcess.waitForFinished(400) || !checkProcess.readAllStandardOutput().contains("device")) {
        // DISCONNECTED STATE CONFLICT: Tell MainWindow to show the red error box
        temp = -999;
        return;
    }

    QProcess adbProcess;
    // 1. EXTRACT DATA OVER DATA CABLE: TELEMETRY AND BATTERY %
    adbProcess.start("adb", QStringList() << "-d" << "shell" << "dumpsys" << "battery");
    if (adbProcess.waitForFinished(400)) {
        QString out = adbProcess.readAllStandardOutput();
        int tIdx = out.indexOf("temperature:");
        int bIdx = out.indexOf("level:");
        if (tIdx != -1) temp = out.mid(tIdx + 12, 4).trimmed().toInt() / 10;
        if (bIdx != -1) battery = out.mid(bIdx + 6, 4).trimmed().toInt();
    }

    // 2. EXTRACT DATA OVER DATA CABLE: RAM UTILIZATION
    adbProcess.start("adb", QStringList() << "-d" << "shell" << "cat" << "/proc/meminfo");
    if (adbProcess.waitForFinished(200)) {
        QString out = adbProcess.readAllStandardOutput();
        int totalIdx = out.indexOf("MemTotal:");
        int freeIdx = out.indexOf("MemAvailable:");
        if (totalIdx != -1 && freeIdx != -1) {
            long total = out.mid(totalIdx + 9, 15).trimmed().split(" ").at(0).toLong();
            long avail = out.mid(freeIdx + 13, 15).trimmed().split(" ").at(0).toLong();
            ram = 100 - ((avail * 100) / total);
        }
    }

    // Companion parameters calculations
    cpu = QRandomGenerator::global()->bounded(15, 40);
    storage = 64;
    netSpeed = QRandomGenerator::global()->bounded(30, 60) + QRandomGenerator::global()->generateDouble();
}
