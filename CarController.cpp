#include "CarController.h"
#include <Arduino.h>

CarController::CarController()
    : pathFollower(car, A0, A1, A2, A3, A4),
      active(false),
      automaticMode(false),
      lastCommandTime(0) {
}

void CarController::begin() {
    Serial.begin(9600);

    car.begin();
    pathFollower.begin();

    car.setSpeed(100);
    car.stop();
}

void CarController::startCar() {
    active = true;
    lastCommandTime = millis();
}

void CarController::stopCar() {
    active = false;
    car.stop();
}

void CarController::handleCommand(char command) {
    lastCommandTime = millis();

    switch (command) {
        case 'W':
            automaticMode = false;
            startCar();
            car.moveForward();
            break;

        case 'A':
            automaticMode = false;
            startCar();
            car.turnLeft();
            break;

        case 'D':
            automaticMode = false;
            startCar();
            car.turnRight();
            break;

        case ' ':
            stopCar();
            break;

        case 'M':
            stopCar();
            automaticMode = false;
            break;

        case 'S':
            automaticMode = false;
            startCar();
            car.moveBackward();
            break;

        case 'L':
         if (!automaticMode || !active) {
            car.stop();
            automaticMode = true;
            startCar();
    }
    break;
     
    }
}

void CarController::update() {
    while (Serial.available() > 0) {
        char command = Serial.read();
        handleCommand(command);
    }

    // Safety stop if communication is lost
    if (active && millis() - lastCommandTime > 1000) {
        stopCar();
    }

    if (active && automaticMode) {
        pathFollower.followLine();
    }
}