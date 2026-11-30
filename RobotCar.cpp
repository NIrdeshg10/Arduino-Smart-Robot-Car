#include "RobotCar.h"
#include <Arduino.h>

RobotCar::RobotCar()
    : leftMotor(6, 9, 10),
      rightMotor(5, 7, 8) {
    speed = 150;
}

void RobotCar::begin() {
    leftMotor.begin();
    rightMotor.begin();
    setSpeed(speed);
}

void RobotCar::moveForward() {
    leftMotor.start();
    rightMotor.start();
    Serial.println("Moving forward");
}

void RobotCar::turnLeft() {
    leftMotor.stop();
    rightMotor.start();
    Serial.println("Turning left");
}

void RobotCar::turnRight() {
    leftMotor.start();
    rightMotor.stop();
    Serial.println("Turning right");
}

void RobotCar::stop() {
    leftMotor.stop();
    rightMotor.stop();
    Serial.println("Car stopped");
}

void RobotCar::setSpeed(int speed) {
    this->speed = constrain(speed, 0, 255);
    leftMotor.setSpeed(this->speed);
    rightMotor.setSpeed(this->speed);
}