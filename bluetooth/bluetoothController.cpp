#include "bluetoothController.h"
#include <iostream>

BluetoothController::BluetoothController() {
    bluetooth = INVALID_HANDLE_VALUE;
}

BluetoothController::~BluetoothController() {
    disconnect();
}

bool BluetoothController::connect() {
    bluetooth = CreateFileA(
        "\\\\.\\COM4",
        GENERIC_READ | GENERIC_WRITE,
        0,
        nullptr,
        OPEN_EXISTING,
        0,
        nullptr
    );

    if (bluetooth == INVALID_HANDLE_VALUE) {
        std::cout << "Bluetooth connection failed\n";
        std::cout << "Error code: " << GetLastError() << "\n";
        return false;
    }

    DCB settings = {};
    settings.DCBlength = sizeof(settings);

    if (!GetCommState(bluetooth, &settings)) {
        disconnect();
        return false;
    }

    settings.BaudRate = CBR_9600;
    settings.ByteSize = 8;
    settings.StopBits = ONESTOPBIT;
    settings.Parity = NOPARITY;
    settings.fOutxCtsFlow = FALSE;
    settings.fOutxDsrFlow = FALSE;
    settings.fOutX = FALSE;
    settings.fInX = FALSE;

    if (!SetCommState(bluetooth, &settings)) {
        disconnect();
        return false;
    }

    COMMTIMEOUTS timeouts = {};
    timeouts.WriteTotalTimeoutConstant = 500;

    if (!SetCommTimeouts(bluetooth, &timeouts)) {
        disconnect();
        return false;
    }

    std::cout << "Bluetooth connected\n";

    Sleep(2000);
    return true;
}

bool BluetoothController::sendCommand(char command) {
    if (bluetooth == INVALID_HANDLE_VALUE) {
        return false;
    }

    DWORD bytesWritten = 0;

    return WriteFile(
        bluetooth,
        &command,
        1,
        &bytesWritten,
        nullptr
    ) && bytesWritten == 1;
}

void BluetoothController::run() {
    std::cout << "W - Forward\n";
    std::cout << "A - Left\n";
    std::cout << "S - Backward\n";
    std::cout << "D - Right\n";
    std::cout << "L - Line following\n";
    std::cout << "M - Manual mode\n";
    std::cout << "SPACE - Stop\n";
    std::cout << "ESC - Exit\n";

    bool automaticMode = false;
    char lastCommand = '\0';

    while (true) {
        char command = ' ';

        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
            break;
        }
        else if (GetAsyncKeyState(VK_SPACE) & 0x8000) {
            automaticMode = false;
            command = ' ';
        }
        else if (GetAsyncKeyState('W') & 0x8000) {
            automaticMode = false;
            command = 'W';
        }
        else if (GetAsyncKeyState('A') & 0x8000) {
            automaticMode = false;
            command = 'A';
        }
        else if (GetAsyncKeyState('S') & 0x8000) {
            automaticMode = false;
            command = 'S';
        }
        else if (GetAsyncKeyState('D') & 0x8000) {
            automaticMode = false;
            command = 'D';
        }
        else if (GetAsyncKeyState('M') & 0x8000) {
            automaticMode = false;
            command = 'M';
        }
        else if (GetAsyncKeyState('L') & 0x8000) {
            automaticMode = true;
            command = 'L';
        }
        else if (automaticMode) {
            command = 'L';
        }

        if (!sendCommand(command)) {
            std::cout << "Bluetooth communication failed\n";
            break;
        }
        if (command != lastCommand) {

        switch (command) {

        case 'W':
            std::cout << "W - Moving forward\n";
            break;

        case 'S':
            std::cout << "S - Moving backward\n";
            break;

        case 'A':
            std::cout << "A - Turning left\n";
            break;

        case 'D':
            std::cout << "D - Turning right\n";
            break;

        case ' ':
            std::cout << "Car stopped\n";
            break;

        case 'L':
            std::cout << "Automatic line following\n";
            break;

        case 'M':
            std::cout << "Manual mode activated\n";
            break;
    }

    lastCommand = command;
    }

        Sleep(100);
    }

    sendCommand(' ');
}

void BluetoothController::disconnect() {
    if (bluetooth != INVALID_HANDLE_VALUE) {
        sendCommand(' ');
        CloseHandle(bluetooth);
        bluetooth = INVALID_HANDLE_VALUE;
    }
}