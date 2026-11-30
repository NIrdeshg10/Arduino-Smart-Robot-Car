
#include "Sensor.h"
#include <Arduino.h>

Sensor::Sensor(int pin) {
    sensorPin = pin;
}

void Sensor::begin() {
    pinMode(sensorPin, INPUT);
}

int Sensor::read() {
    return digitalRead(sensorPin);
}

bool Sensor::detectBlackLine() {
    return read() == LOW;
}