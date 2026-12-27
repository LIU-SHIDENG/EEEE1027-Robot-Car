#ifndef HC_SR04_SENSOR_H
#define HC_SR04_SENSOR_H

#include <Arduino.h>

class HCSR04Sensor {
public:
    HCSR04Sensor(uint8_t triggerPin, uint8_t echoPin);
    void begin();
    // Returns distance in cm. Returns -1.0 when no echo is received.
    float readDistanceCm();

private:
    uint8_t trigPin;
    uint8_t echoPin;
};

#endif
