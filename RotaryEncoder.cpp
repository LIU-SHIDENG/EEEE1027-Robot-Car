#include "RotaryEncoder.h"
#include <math.h>

RotaryEncoder* RotaryEncoder::activeEncoder = nullptr;

RotaryEncoder::RotaryEncoder()
    : pulseCount(0), channelBPin(3), countsPerRevolution(1.0f) {}

void RotaryEncoder::begin(uint8_t channelAPin, uint8_t channelB,
                          float countsPerWheelRevolution) {
    channelBPin = channelB;
    countsPerRevolution = countsPerWheelRevolution;
    pinMode(channelAPin, INPUT_PULLUP);
    pinMode(channelBPin, INPUT_PULLUP);
    activeEncoder = this;
    attachInterrupt(digitalPinToInterrupt(channelAPin),
                    RotaryEncoder::interruptHandler, RISING);
}

void RotaryEncoder::interruptHandler() {
    if (activeEncoder != nullptr) {
        activeEncoder->handlePulse();
    }
}

void RotaryEncoder::handlePulse() {
    // Direction is determined from channel B when channel A rises.
    // If the measured direction is reversed, swap A/B or reverse the
    // increment/decrement logic after checking the encoder datasheet.
    if (digitalRead(channelBPin) == HIGH) {
        pulseCount++;
    } else {
        pulseCount--;
    }
}

long RotaryEncoder::getCount() const {
    noInterrupts();
    long currentCount = pulseCount;
    interrupts();
    return currentCount;
}

void RotaryEncoder::reset() {
    noInterrupts();
    pulseCount = 0;
    interrupts();
}

float RotaryEncoder::distanceMetres(float wheelDiameterMetres) const {
    if (countsPerRevolution <= 0.0f || wheelDiameterMetres <= 0.0f) {
        return 0.0f;
    }
    const float revolutions = (float)getCount() / countsPerRevolution;
    return fabs(revolutions * PI * wheelDiameterMetres);
}
