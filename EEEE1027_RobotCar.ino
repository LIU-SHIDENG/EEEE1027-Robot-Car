/*
  EEEE1027 - Autonomous Line-Following Robot Car
  Board: Arduino Uno

  Assumed hardware:
  - L298N dual H-bridge motor driver
  - Three analogue-output IR reflectance sensors
  - HC-SR04 ultrasonic range sensor
  - MPU-6050 IMU (I2C address 0x68)
  - Two-channel incremental rotary encoder

  IMPORTANT: Check README.md and Config.h before connecting power.
  This is a configurable example, not a verified copy of your lab wiring.
*/

#include "Config.h"
#include "RotaryEncoder.h"
#include "HCSR04.h"
#include "MPU6050Sensor.h"
#include "LineSensor.h"
#include "MotorControl.h"

RotaryEncoder encoder;
HCSR04Sensor ultrasonic(ULTRASONIC_TRIG_PIN, ULTRASONIC_ECHO_PIN);
MPU6050Sensor imu(MPU6050_I2C_ADDRESS);
LineSensor lineSensors(IR_LEFT_PIN, IR_CENTRE_PIN, IR_RIGHT_PIN,
                       IR_LEFT_THRESHOLD, IR_CENTRE_THRESHOLD,
                       IR_RIGHT_THRESHOLD, IR_LINE_IS_DARKER_READING);
MotorControl motors(MOTOR_LEFT_EN_PIN, MOTOR_LEFT_IN1_PIN, MOTOR_LEFT_IN2_PIN,
                    MOTOR_RIGHT_EN_PIN, MOTOR_RIGHT_IN1_PIN, MOTOR_RIGHT_IN2_PIN,
                    LEFT_MOTOR_INVERTED, RIGHT_MOTOR_INVERTED);

bool imuReady = false;
unsigned long lastTelemetryTime = 0;

void printTelemetry(const LineReadings &line, float distanceCm) {
    if (millis() - lastTelemetryTime < TELEMETRY_INTERVAL_MS) {
        return;
    }
    lastTelemetryTime = millis();

    Serial.print(F("Encoder count: "));
    Serial.print(encoder.getCount());
    Serial.print(F(" | Distance (m): "));
    Serial.print(encoder.distanceMetres(WHEEL_DIAMETER_M), 3);

    Serial.print(F(" | HC-SR04 (cm): "));
    if (distanceCm < 0.0f) Serial.print(F("No echo"));
    else Serial.print(distanceCm, 1);

    Serial.print(F(" | IR raw L/C/R: "));
    Serial.print(line.leftRaw);
    Serial.print('/');
    Serial.print(line.centreRaw);
    Serial.print('/');
    Serial.print(line.rightRaw);

    if (imuReady) {
        MotionData motion;
        if (imu.readMotion(motion)) {
            Serial.print(F(" | Accel g X/Y/Z: "));
            Serial.print(motion.axG, 2); Serial.print('/');
            Serial.print(motion.ayG, 2); Serial.print('/');
            Serial.print(motion.azG, 2);
            Serial.print(F(" | Gyro dps X/Y/Z: "));
            Serial.print(motion.gxDps, 1); Serial.print('/');
            Serial.print(motion.gyDps, 1); Serial.print('/');
            Serial.print(motion.gzDps, 1);
        }
    }
    Serial.println();
}

void followLine(const LineReadings &line) {
    // Simple three-sensor steering logic.
    // Tune the speeds after checking the real track and sensor polarity.
    if (line.leftOnLine && line.centreOnLine && line.rightOnLine) {
        motors.setSpeeds(BASE_MOTOR_SPEED, BASE_MOTOR_SPEED);
    } else if (line.centreOnLine && line.leftOnLine) {
        motors.setSpeeds(TURN_INNER_SPEED, TURN_OUTER_SPEED);
    } else if (line.centreOnLine && line.rightOnLine) {
        motors.setSpeeds(TURN_OUTER_SPEED, TURN_INNER_SPEED);
    } else if (line.leftOnLine) {
        motors.setSpeeds(TURN_INNER_SPEED, TURN_OUTER_SPEED);
    } else if (line.rightOnLine) {
        motors.setSpeeds(TURN_OUTER_SPEED, TURN_INNER_SPEED);
    } else if (line.centreOnLine) {
        motors.setSpeeds(BASE_MOTOR_SPEED, BASE_MOTOR_SPEED);
    } else {
        // Safe behaviour if the line is lost. A search routine can be
        // added after the direction and track layout are confirmed.
        motors.stop();
    }
}

void setup() {
    Serial.begin(115200);

    motors.begin();
    lineSensors.begin();
    ultrasonic.begin();
    encoder.begin(ENCODER_A_PIN, ENCODER_B_PIN,
                  ENCODER_COUNTS_PER_WHEEL_REV);

    imuReady = imu.begin();
    if (imuReady) {
        Serial.println(F("MPU-6050 detected. Keep robot still for gyro calibration."));
        imu.calibrateGyroscope(MPU_GYRO_CALIBRATION_SAMPLES);
        Serial.println(F("MPU-6050 calibration complete."));
    } else {
        Serial.println(F("WARNING: MPU-6050 not detected. Check SDA/SCL, power and address."));
    }

    Serial.println(F("Robot car initialised. Keep wheels raised for the first motor test."));
    motors.stop();
    delay(500);
}

void loop() {
    const float obstacleDistanceCm = ultrasonic.readDistanceCm();

    // Stop if a valid ultrasonic reading is inside the safety threshold.
    if (obstacleDistanceCm > 0.0f &&
        obstacleDistanceCm < OBSTACLE_STOP_DISTANCE_CM) {
        motors.stop();
        LineReadings currentLine = lineSensors.read();
        printTelemetry(currentLine, obstacleDistanceCm);
        delay(60);
        return;
    }

    const LineReadings line = lineSensors.read();
    followLine(line);
    printTelemetry(line, obstacleDistanceCm);

    delay(20);
}
