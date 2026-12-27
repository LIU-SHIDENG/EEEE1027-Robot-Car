#ifndef EEEE1027_CONFIG_H
#define EEEE1027_CONFIG_H

#include <Arduino.h>

// ============================================================
// EEEE1027 Autonomous Line-Following Robot Car
// Example configuration for Arduino Uno + L298N + 3 analogue
// IR reflectance sensors + HC-SR04 + MPU-6050 + quadrature encoder.
// CHANGE THESE VALUES to match the hardware actually used.
// ============================================================

// Rotary encoder: Arduino Uno external interrupt pins D2 and D3.
const uint8_t ENCODER_A_PIN = 2;
const uint8_t ENCODER_B_PIN = 3;

// IMPORTANT: Set this to the number of counted A-channel rising edges
// for ONE FULL WHEEL REVOLUTION (after any gearbox ratio).
const float ENCODER_COUNTS_PER_WHEEL_REV = 20.0f; // CALIBRATE THIS VALUE
const float WHEEL_DIAMETER_M = 0.065f;            // MEASURE YOUR WHEEL

// HC-SR04. Echo is connected to D11; standard HC-SR04 Echo is 5 V.
const uint8_t ULTRASONIC_TRIG_PIN = 12;
const uint8_t ULTRASONIC_ECHO_PIN = 11;
const float OBSTACLE_STOP_DISTANCE_CM = 15.0f;

// MPU-6050 uses I2C: SDA=A4, SCL=A5 on Arduino Uno.
// AD0 LOW normally selects address 0x68; AD0 HIGH selects 0x69.
const uint8_t MPU6050_I2C_ADDRESS = 0x68;

// Three analogue-output IR sensors connected to A0, A1 and A2.
const uint8_t IR_LEFT_PIN = A0;
const uint8_t IR_CENTRE_PIN = A1;
const uint8_t IR_RIGHT_PIN = A2;

// These are STARTING thresholds only. Read the serial output over
// black and white surfaces, then tune each threshold experimentally.
const int IR_LEFT_THRESHOLD = 500;
const int IR_CENTRE_THRESHOLD = 500;
const int IR_RIGHT_THRESHOLD = 500;

// Many analogue reflectance boards give a LOWER value over black.
// Set to false if your sensor gives a HIGHER value over the black line.
const bool IR_LINE_IS_DARKER_READING = true;

// L298N motor driver example wiring. Remove ENA/ENB jumpers if PWM
// speed control is required through these enable pins.
const uint8_t MOTOR_LEFT_EN_PIN = 5;  // PWM
const uint8_t MOTOR_LEFT_IN1_PIN = 7;
const uint8_t MOTOR_LEFT_IN2_PIN = 8;
const uint8_t MOTOR_RIGHT_EN_PIN = 6; // PWM
const uint8_t MOTOR_RIGHT_IN1_PIN = 9;
const uint8_t MOTOR_RIGHT_IN2_PIN = 10;

// Reverse one side if the physical motor wiring makes forward commands
// turn that wheel backwards. Change only after a low-speed wheel test.
const bool LEFT_MOTOR_INVERTED = false;
const bool RIGHT_MOTOR_INVERTED = false;

const int BASE_MOTOR_SPEED = 135; // 0 to 255; start at a safe low speed
const int TURN_INNER_SPEED = 75;
const int TURN_OUTER_SPEED = 150;

// MPU-6050 calibration and diagnostic interval.
const uint16_t MPU_GYRO_CALIBRATION_SAMPLES = 200;
const unsigned long TELEMETRY_INTERVAL_MS = 500;

#endif
