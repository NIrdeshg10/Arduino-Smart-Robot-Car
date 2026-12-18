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

    // Remember the last line position
    static float lastError = 0;
    static unsigned long lastSeen = millis();

    bool farLeft = farLeftSensor.detectBlackLine();
    bool left = leftSensor.detectBlackLine();
    bool center = centerSensor.detectBlackLine();
    bool right = rightSensor.detectBlackLine();
    bool farRight = farRightSensor.detectBlackLine();

    // Print sensor readings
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
    
    int total = farLeft + left + center + right + farRight;

   

    // Calculate line position
    float error = (-2 * farLeft - left + right + 2 * farRight)
                  / (float)total;

    // Remember the last nonzero direction
    if (error != 0) {
        lastError = error;
    }

    lastSeen = millis();

    int baseSpeed = 85;
    float Kp = 40;

    // Calculate steering correction
    int correction = Kp * error;

    int leftSpeed = constrain(baseSpeed + correction, 0, 120);
    int rightSpeed = constrain(baseSpeed - correction, 0, 120);

    car.setMotorSpeeds(leftSpeed, rightSpeed);

 

    // Search for the black line if it is lost
    if (total == 0) {

        if (millis() - lastSeen > 500) {
            car.stop();
            Serial.println("Line lost - stopped");
        }
        else if (lastError < 0) {
            car.setMotorSpeeds(0, 100);
            Serial.println("Searching left");
        }
        else if (lastError > 0) {
            car.setMotorSpeeds(100, 0);
            Serial.println("Searching right");
        }
        else {
            car.stop();
            Serial.println("No line direction");
        }

        return;
    }

    // Print motor speeds
    Serial.print("Error: ");
    Serial.print(error);

    Serial.print(" | Left Motor: ");
    Serial.print(leftSpeed);

    Serial.print(" | Right Motor: ");
    Serial.println(rightSpeed);
}