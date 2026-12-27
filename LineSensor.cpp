#include "LineSensor.h"

LineSensor::LineSensor(uint8_t left, uint8_t centre, uint8_t right,
                       int leftLimit, int centreLimit, int rightLimit,
                       bool lowerReadingMeansLine)
    : leftPin(left), centrePin(centre), rightPin(right),
      leftThreshold(leftLimit), centreThreshold(centreLimit),
      rightThreshold(rightLimit), lineIsLowerReading(lowerReadingMeansLine) {}

void LineSensor::begin() {
    pinMode(leftPin, INPUT);
    pinMode(centrePin, INPUT);
    pinMode(rightPin, INPUT);
}

bool LineSensor::isLine(int reading, int threshold) const {
    return lineIsLowerReading ? (reading < threshold) : (reading > threshold);
}

LineReadings LineSensor::read() {
    LineReadings result;
    result.leftRaw = analogRead(leftPin);
    result.centreRaw = analogRead(centrePin);
    result.rightRaw = analogRead(rightPin);
    result.leftOnLine = isLine(result.leftRaw, leftThreshold);
    result.centreOnLine = isLine(result.centreRaw, centreThreshold);
    result.rightOnLine = isLine(result.rightRaw, rightThreshold);
    return result;
}
