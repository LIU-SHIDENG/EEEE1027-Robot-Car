#include "MotorControl.h"

MotorControl::MotorControl(uint8_t leftEnable, uint8_t leftIn1,
                           uint8_t leftIn2, uint8_t rightEnable,
                           uint8_t rightIn1, uint8_t rightIn2,
                           bool invertLeft, bool invertRight)
    : leftEnablePin(leftEnable), leftIn1Pin(leftIn1), leftIn2Pin(leftIn2),
      rightEnablePin(rightEnable), rightIn1Pin(rightIn1),
      rightIn2Pin(rightIn2), leftInverted(invertLeft),
      rightInverted(invertRight) {}

void MotorControl::begin() {
    pinMode(leftEnablePin, OUTPUT);
    pinMode(leftIn1Pin, OUTPUT);
    pinMode(leftIn2Pin, OUTPUT);
    pinMode(rightEnablePin, OUTPUT);
    pinMode(rightIn1Pin, OUTPUT);
    pinMode(rightIn2Pin, OUTPUT);
    stop();
}

void MotorControl::driveOneMotor(uint8_t enablePin, uint8_t in1Pin,
                                 uint8_t in2Pin, int speed,
                                 bool inverted) {
    speed = constrain(speed, -255, 255);
    if (inverted) speed = -speed;

    if (speed > 0) {
        digitalWrite(in1Pin, HIGH);
        digitalWrite(in2Pin, LOW);
    } else if (speed < 0) {
        digitalWrite(in1Pin, LOW);
        digitalWrite(in2Pin, HIGH);
    } else {
        digitalWrite(in1Pin, LOW);
        digitalWrite(in2Pin, LOW);
    }

    analogWrite(enablePin, abs(speed));
}

void MotorControl::setSpeeds(int leftSpeed, int rightSpeed) {
    driveOneMotor(leftEnablePin, leftIn1Pin, leftIn2Pin,
                  leftSpeed, leftInverted);
    driveOneMotor(rightEnablePin, rightIn1Pin, rightIn2Pin,
                  rightSpeed, rightInverted);
}

void MotorControl::stop() {
    setSpeeds(0, 0);
}
