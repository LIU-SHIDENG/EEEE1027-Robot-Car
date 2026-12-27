#ifndef LINE_SENSOR_H
#define LINE_SENSOR_H

#include <Arduino.h>

struct LineReadings {
    int leftRaw;
    int centreRaw;
    int rightRaw;
    bool leftOnLine;
    bool centreOnLine;
    bool rightOnLine;
};

class LineSensor {
public:
    LineSensor(uint8_t leftPin, uint8_t centrePin, uint8_t rightPin,
               int leftThreshold, int centreThreshold, int rightThreshold,
               bool lineIsLowerReading);
    void begin();
    LineReadings read();

private:
    bool isLine(int reading, int threshold) const;
    uint8_t leftPin;
    uint8_t centrePin;
    uint8_t rightPin;
    int leftThreshold;
    int centreThreshold;
    int rightThreshold;
    bool lineIsLowerReading;
};

#endif
