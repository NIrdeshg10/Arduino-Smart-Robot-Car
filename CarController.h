#ifndef CARCONTROLLER_H
#define CARCONTROLLER_H

#include "RobotCar.h"
#include "PathFollower.h"

class CarController {
private:
    RobotCar car;
    PathFollower pathFollower;

    bool active;
    bool automaticMode;
    unsigned long lastCommandTime;

public:
    CarController();

    void begin();
    void startCar();
    void stopCar();
    void update();
    void handleCommand(char command);
};

#endif