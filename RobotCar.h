#ifndef ROBOTCAR_H
#define ROBOTCAR_H

#include "Motor.h"

class RobotCar {
private:
    Motor leftMotor;
    Motor rightMotor;
    int speed;

public:
    RobotCar();
    void begin();
    void moveForward();
    void turnLeft();
    void turnRight();
    void stop();
    void setSpeed(int speed);
};

#endif