
#ifndef BLUETOOTHCONTROLLER_H
#define BLUETOOTHCONTROLLER_H

#include <windows.h>

class BluetoothController {
private:
    HANDLE bluetooth;

public:
    BluetoothController();
    ~BluetoothController();

    bool connect();
    bool sendCommand(char command);
    void run();
    void disconnect();
};

#endif