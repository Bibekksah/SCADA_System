#ifndef MACHINESERVICE_H
#define MACHINESERVICE_H

// Machine 1: Baseline simulated factory data loop
void readMachine1Data(int &temp, int &press);

// Machine 2: Reads local laptop hardware core files natively
int readMachine2Temperature();

// Machine 3: STRICTLY PHYSICAL USB CABLE DATA STREAM PIPELINE
void readMachine3USBCableMetrics(int &temp, int &battery, int &ram, int &storage, int &cpu, double &netSpeed);

// Machine 4: Queries calculation averages out of database table rows
int readMachine4Temperature();

// Machine 5: STRICTLY WIRELESS BLUETOOTH / AIR TELEMETRY PIPELINE
void readMachine5BluetoothMetrics(int &temp, int &battery, int &ram, int &storage, int &cpu, double &netSpeed);

#endif // MACHINESERVICE_H
