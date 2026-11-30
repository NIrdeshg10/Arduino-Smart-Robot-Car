
#ifndef PATHFOLLOWER_H
#define PATHFOLLOWER_H

#include "RobotCar.h"
#include "Sensor.h"

class PathFollower {
    
private:

    RobotCar& car;

    Sensor farLeftSensor;
    Sensor leftSensor;
    Sensor centerSensor;
    Sensor rightSensor;
    Sensor farRightSensor;

public:
    PathFollower(RobotCar& robot,
                 int farLeftPin,
                 int leftPin,
                 int centerPin,
                 int rightPin,
                 int farRightPin);

    void begin();
    void followLine();
};

#endif