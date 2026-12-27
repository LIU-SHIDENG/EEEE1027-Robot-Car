# Key Code Listings for EEEE1027 Report

Use these short listings in the relevant report chapters. The full source files are in this repository. Check all snippets against the final tested code before submission.

## Listing 1 - Rotary encoder pulse counting

```cpp
void RotaryEncoder::handlePulse() {
    if (digitalRead(channelBPin) == HIGH) {
        pulseCount++;
    } else {
        pulseCount--;
    }
}

float RotaryEncoder::distanceMetres(float wheelDiameterMetres) const {
    const float revolutions = (float)getCount() / countsPerRevolution;
    return fabs(revolutions * PI * wheelDiameterMetres);
}
```

## Listing 2 - HC-SR04 distance calculation

```cpp
const unsigned long echoTimeUs = pulseIn(echoPin, HIGH, 25000UL);
if (echoTimeUs == 0UL) {
    return -1.0f;
}
return (echoTimeUs * 0.0343f) / 2.0f;
```

## Listing 3 - MPU-6050 data conversion

```cpp
data.axG = (float)rawAx / 16384.0f;
data.ayG = (float)rawAy / 16384.0f;
data.azG = (float)rawAz / 16384.0f;
data.gxDps = ((float)rawGx - gyroBiasX) / 131.0f;
data.gyDps = ((float)rawGy - gyroBiasY) / 131.0f;
data.gzDps = ((float)rawGz - gyroBiasZ) / 131.0f;
```

## Listing 4 - Infrared line detection

```cpp
bool LineSensor::isLine(int reading, int threshold) const {
    return lineIsLowerReading ? (reading < threshold) : (reading > threshold);
}
```

## Listing 5 - Motor control for line following

```cpp
if (line.centreOnLine) {
    motors.setSpeeds(BASE_MOTOR_SPEED, BASE_MOTOR_SPEED);
} else if (line.leftOnLine) {
    motors.setSpeeds(TURN_INNER_SPEED, TURN_OUTER_SPEED);
} else if (line.rightOnLine) {
    motors.setSpeeds(TURN_OUTER_SPEED, TURN_INNER_SPEED);
} else {
    motors.stop();
}
```

**GitHub repository:** https://github.com/LIU-SHIDENG/EEEE1027-Robot-Car
