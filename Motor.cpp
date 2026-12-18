#include "Motor.h"
#include <Arduino.h>

Motor::Motor(int enablePin, int in1, int in2) {
    this->enablePin = enablePin;
    this->in1 = in1;
    this->in2 = in2;
    speed = 150;
    running = false;
}

void Motor::begin() {
    pinMode(enablePin, OUTPUT);
    pinMode(in1, OUTPUT);
    pinMode(in2, OUTPUT);
    stop();
}

void Motor::setSpeed(int speed) {
    this->speed = constrain(speed, 0, 255);

    if (running) {
        analogWrite(enablePin, this->speed);
    }
}

void Motor::start() {
    digitalWrite(in1, HIGH);
    
    digitalWrite(in2, LOW);
    analogWrite(enablePin, speed);
    running = true;
}

void Motor::stop() {
    analogWrite(enablePin, 0);
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    running = false;
}

bool Motor::isRunning() {
    return running;
}

void Motor::reverse() {
    analogWrite(enablePin, 0);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(enablePin, speed);
    running = true;
}

