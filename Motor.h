#ifndef MOTOR_H
#define MOTOR_H

class Motor {
private:
    int enablePin;
    int in1;
    int in2;
    int speed;
    bool running;

public:
    Motor(int enablePin, int in1, int in2);
    void begin();
    void setSpeed(int speed);
    void start();
    void stop();
    bool isRunning();
    void reverse();

    
};

#endif