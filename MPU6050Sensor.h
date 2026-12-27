#ifndef MPU6050_SENSOR_H
#define MPU6050_SENSOR_H

#include <Arduino.h>
#include <Wire.h>

struct MotionData {
    float axG;
    float ayG;
    float azG;
    float gxDps;
    float gyDps;
    float gzDps;
};

class MPU6050Sensor {
public:
    explicit MPU6050Sensor(uint8_t address = 0x68);
    bool begin();
    void calibrateGyroscope(uint16_t sampleCount);
    bool readMotion(MotionData &data);

private:
    bool writeRegister(uint8_t reg, uint8_t value);
    bool readRegisters(uint8_t startRegister, uint8_t *buffer,
                       uint8_t length);

    uint8_t deviceAddress;
    float gyroBiasX;
    float gyroBiasY;
    float gyroBiasZ;
};

#endif
