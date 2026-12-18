
#include "CarController.h"

CarController controller;

void setup() {
    controller.begin();
}

void loop() {
    controller.update();
}




























/*#include "RobotCar.h"
#include "PathFollower.h"

RobotCar car;

PathFollower pathFollower(car, A0, A1, A2, A3, A4);

void setup() {
    Serial.begin(115200);

    car.begin();
    pathFollower.begin();

    car.setSpeed(100);

    delay(3000);

    Serial.println("Line following started");
}

void loop() {
    pathFollower.followLine();

    delay(10);
}
*/

















/*#include "RobotCar.h"
#include "PathFollower.h"

RobotCar car;

void setup() {
    Serial.begin(9600);

    car.begin();
    car.setSpeed(150);

    delay(3000);

    // Test 1: Move forward
    car.moveForward();
    delay(2000);

    car.stop();
    delay(1000);

    // Test 2: Turn left
    car.turnLeft();
    delay(2000);

    car.stop();
    delay(1000);

    // Test 3: Turn right
    car.turnRight();
    delay(2000);

    car.stop();
    delay(1000);

    // Test 4: Change speed
    car.setSpeed(100);
    car.moveForward();
    delay(2000);

    

    // Test 5: Stop
    car.stop();

    Serial.println(" Test completed");
}

void loop() {
    // Empty 
}
*/

