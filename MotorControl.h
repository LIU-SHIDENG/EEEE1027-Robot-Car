#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <Arduino.h>

class MotorControl {
public:
    MotorControl(uint8_t leftEnable, uint8_t leftIn1, uint8_t leftIn2,
                 uint8_t rightEnable, uint8_t rightIn1, uint8_t rightIn2,
                 bool leftInverted, bool rightInverted);
    void begin();
    void setSpeeds(int leftSpeed, int rightSpeed);
    void stop();

private:
    void driveOneMotor(uint8_t enablePin, uint8_t in1Pin, uint8_t in2Pin,
                       int speed, bool inverted);
    uint8_t leftEnablePin, leftIn1Pin, leftIn2Pin;
    uint8_t rightEnablePin, rightIn1Pin, rightIn2Pin;
    bool leftInverted;
    bool rightInverted;
};

#endif
