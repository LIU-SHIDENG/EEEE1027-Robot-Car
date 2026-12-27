#include "HCSR04.h"

HCSR04Sensor::HCSR04Sensor(uint8_t triggerPin, uint8_t echoPin)
    : trigPin(triggerPin), echoPin(echoPin) {}

void HCSR04Sensor::begin() {
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    digitalWrite(trigPin, LOW);
}

float HCSR04Sensor::readDistanceCm() {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Timeout prevents the program from waiting indefinitely.
    const unsigned long echoTimeUs = pulseIn(echoPin, HIGH, 25000UL);
    if (echoTimeUs == 0UL) {
        return -1.0f; // No valid echo received.
    }

    // Approximate speed of sound at room temperature: 0.0343 cm/us.
    return (echoTimeUs * 0.0343f) / 2.0f;
}
