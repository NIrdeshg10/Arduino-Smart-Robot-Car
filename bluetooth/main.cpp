
#include "bluetoothController.h"

int main() {
    BluetoothController controller;

    if (!controller.connect()) {
        return 1;
    }

    controller.run();

    return 0;
}