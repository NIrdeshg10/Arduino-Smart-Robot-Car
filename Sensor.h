
#ifndef SENSOR_H
#define SENSOR_H

class Sensor {
private:
    int sensorPin;

public:
    Sensor(int pin);

    void begin();
    int read();
    bool detectBlackLine();
};

#endif
