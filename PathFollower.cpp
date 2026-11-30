#include "PathFollower.h"
#include <Arduino.h>

PathFollower::PathFollower(RobotCar& robot,
                           int farLeftPin,
                           int leftPin,
                           int centerPin,
                           int rightPin,
                           int farRightPin)
    : car(robot),
      farLeftSensor(farLeftPin),
      leftSensor(leftPin),
      centerSensor(centerPin),
      rightSensor(rightPin),
      farRightSensor(farRightPin) {
}

void PathFollower::begin() {
    farLeftSensor.begin();
    leftSensor.begin();
    centerSensor.begin();
    rightSensor.begin();
    farRightSensor.begin();
}

void PathFollower::followLine() {
    bool farLeft = farLeftSensor.detectBlackLine();
    bool left = leftSensor.detectBlackLine();
    bool center = centerSensor.detectBlackLine();
    bool right = rightSensor.detectBlackLine();
    bool farRight = farRightSensor.detectBlackLine();

    Serial.print(farLeft);
    Serial.print(" ");
    Serial.print(left);
    Serial.print(" ");
    Serial.print(center);
    Serial.print(" ");
    Serial.print(right);
    Serial.print(" ");
    Serial.print(farRight);
    Serial.print(" | ");

    if (left && !right) {
        car.turnLeft();
    }
    else if (right && !left) {
        car.turnRight();
    }
    else if (center) {
        car.moveForward();
    }
    else if (farLeft) {
        car.turnLeft();
    }
    else if (farRight) {
        car.turnRight();
    }
    else {
        car.stop();
    }
}