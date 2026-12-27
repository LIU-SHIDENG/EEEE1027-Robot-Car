#include "MPU6050Sensor.h"

static int16_t combineBytes(uint8_t highByte, uint8_t lowByte) {
    const uint16_t value = ((uint16_t)highByte << 8) | (uint16_t)lowByte;
    return (int16_t)value;
}

MPU6050Sensor::MPU6050Sensor(uint8_t address)
    : deviceAddress(address), gyroBiasX(0.0f),
      gyroBiasY(0.0f), gyroBiasZ(0.0f) {}

bool MPU6050Sensor::writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(deviceAddress);
    Wire.write(reg);
    Wire.write(value);
    return Wire.endTransmission() == 0;
}

bool MPU6050Sensor::readRegisters(uint8_t startRegister,
                                  uint8_t *buffer, uint8_t length) {
    Wire.beginTransmission(deviceAddress);
    Wire.write(startRegister);
    if (Wire.endTransmission(false) != 0) {
        return false;
    }

    const uint8_t received = Wire.requestFrom(deviceAddress, length, true);
    if (received != length) {
        while (Wire.available()) {
            Wire.read();
        }
        return false;
    }

    for (uint8_t i = 0; i < length; i++) {
        buffer[i] = (uint8_t)Wire.read();
    }
    return true;
}

bool MPU6050Sensor::begin() {
    Wire.begin();
    Wire.setClock(100000UL); // Standard 100 kHz I2C for a simple setup.

    uint8_t whoAmI = 0;
    if (!readRegisters(0x75, &whoAmI, 1)) {
        return false;
    }

    // Wake device, select +/-250 deg/s gyro and +/-2 g accelerometer.
    if (!writeRegister(0x6B, 0x00)) return false; // PWR_MGMT_1
    if (!writeRegister(0x1B, 0x00)) return false; // GYRO_CONFIG
    if (!writeRegister(0x1C, 0x00)) return false; // ACCEL_CONFIG
    if (!writeRegister(0x1A, 0x03)) return false; // DLPF_CONFIG
    delay(100);
    return true;
}

void MPU6050Sensor::calibrateGyroscope(uint16_t sampleCount) {
    if (sampleCount == 0) return;

    long sumX = 0;
    long sumY = 0;
    long sumZ = 0;
    uint16_t validSamples = 0;

    // Keep the robot still and level during this calibration.
    for (uint16_t i = 0; i < sampleCount; i++) {
        uint8_t buffer[14];
        if (readRegisters(0x3B, buffer, 14)) {
            const int16_t rawGx = combineBytes(buffer[8], buffer[9]);
            const int16_t rawGy = combineBytes(buffer[10], buffer[11]);
            const int16_t rawGz = combineBytes(buffer[12], buffer[13]);
            sumX += rawGx;
            sumY += rawGy;
            sumZ += rawGz;
            validSamples++;
        }
        delay(5);
    }

    if (validSamples > 0) {
        gyroBiasX = (float)sumX / validSamples;
        gyroBiasY = (float)sumY / validSamples;
        gyroBiasZ = (float)sumZ / validSamples;
    }
}

bool MPU6050Sensor::readMotion(MotionData &data) {
    uint8_t buffer[14];
    if (!readRegisters(0x3B, buffer, 14)) {
        return false;
    }

    const int16_t rawAx = combineBytes(buffer[0], buffer[1]);
    const int16_t rawAy = combineBytes(buffer[2], buffer[3]);
    const int16_t rawAz = combineBytes(buffer[4], buffer[5]);
    const int16_t rawGx = combineBytes(buffer[8], buffer[9]);
    const int16_t rawGy = combineBytes(buffer[10], buffer[11]);
    const int16_t rawGz = combineBytes(buffer[12], buffer[13]);

    // Sensitivity factors for +/-2 g and +/-250 degrees/second.
    data.axG = (float)rawAx / 16384.0f;
    data.ayG = (float)rawAy / 16384.0f;
    data.azG = (float)rawAz / 16384.0f;
    data.gxDps = ((float)rawGx - gyroBiasX) / 131.0f;
    data.gyDps = ((float)rawGy - gyroBiasY) / 131.0f;
    data.gzDps = ((float)rawGz - gyroBiasZ) / 131.0f;
    return true;
}
