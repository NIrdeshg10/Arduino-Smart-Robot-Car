
#include "RobotCar.h"
#include <Arduino.h>

RobotCar::RobotCar()
    : leftMotor(5, 7, 8),
      rightMotor(6, 9, 10) {
    speed = 150;
}

void RobotCar::begin() {
    leftMotor.begin();
    rightMotor.begin();
    setSpeed(speed);
}

void RobotCar::moveForward() {
    leftMotor.setSpeed(speed);
    rightMotor.setSpeed(speed);

    leftMotor.start();
    rightMotor.start();

    Serial.println("Moving forward");
}

void RobotCar::slightLeft() {
    leftMotor.setSpeed(speed * 0.8);
    rightMotor.setSpeed(speed);

    leftMotor.start();
    rightMotor.start();

    Serial.println("Slight left");
}

void RobotCar::slightRight() {
    leftMotor.setSpeed(speed);
    rightMotor.setSpeed(speed * 0.8);

    leftMotor.start();
    rightMotor.start();

    Serial.println("Slight right");
}

void RobotCar::turnLeft() {
    leftMotor.stop();

    rightMotor.setSpeed(speed);
    rightMotor.start();

    Serial.println("Turning left");
}

void RobotCar::turnRight() {
    rightMotor.stop();

    leftMotor.setSpeed(speed);
    leftMotor.start();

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
void RobotCar::setMotorSpeeds(int leftSpeed, int rightSpeed) {
    leftMotor.setSpeed(leftSpeed);
    rightMotor.setSpeed(rightSpeed);

    if (leftSpeed > 0)
        leftMotor.start();
    else
        leftMotor.stop();

    if (rightSpeed > 0)
        rightMotor.start();
    else
        rightMotor.stop();
}
void RobotCar::moveBackward() {
    leftMotor.reverse();
    rightMotor.reverse();
}
