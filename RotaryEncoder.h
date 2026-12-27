#ifndef ROTARY_ENCODER_H
#define ROTARY_ENCODER_H

#include <Arduino.h>

class RotaryEncoder {
public:
    RotaryEncoder();
    void begin(uint8_t channelAPin, uint8_t channelBPin,
               float countsPerWheelRevolution);
    long getCount() const;
    void reset();
    float distanceMetres(float wheelDiameterMetres) const;

private:
    static RotaryEncoder* activeEncoder;
    static void interruptHandler();
    void handlePulse();

    volatile long pulseCount;
    uint8_t channelBPin;
    float countsPerRevolution;
};

#endif
