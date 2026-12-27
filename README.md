# EEEE1027 Robot Car - Arduino Uno

Public source-code repository for an EEEE1027 autonomous line-following robot car.

## 1. Hardware assumptions - CHECK BEFORE USE

This project is written for the following example configuration:

- Arduino Uno
- L298N dual H-bridge motor driver
- Three analogue-output IR reflectance sensors
- HC-SR04 ultrasonic sensor
- MPU-6050 IMU with AD0 LOW (I2C address `0x68`)
- Two-channel incremental rotary encoder
- Two DC motors

The supplied coursework files identify the sensor types but do not identify every board, motor driver, pin, wheel size, encoder resolution or sensor output polarity. Therefore, these settings are examples and must be checked against the robot used in the laboratory. Do not claim that this example has been tested on the physical robot until it has been uploaded and tested.

## 2. Example Arduino Uno wiring

| Device | Signal | Arduino Uno pin |
|---|---|---|
| Encoder | Channel A | D2 (interrupt) |
| Encoder | Channel B | D3 |
| HC-SR04 | TRIG | D12 |
| HC-SR04 | ECHO | D11 |
| MPU-6050 | SDA | A4 |
| MPU-6050 | SCL | A5 |
| IR sensors | Left analogue output | A0 |
| IR sensors | Centre analogue output | A1 |
| IR sensors | Right analogue output | A2 |
| L298N | ENA / left PWM | D5 |
| L298N | IN1 / IN2 | D7 / D8 |
| L298N | ENB / right PWM | D6 |
| L298N | IN3 / IN4 | D9 / D10 |

All grounds must share a common reference. Use a suitable motor power supply. Do not power motors directly from the Arduino 5 V pin. Check the actual breakout-board voltage requirements before connecting power. If using an L298N, remove the ENA/ENB jumpers when using the Arduino PWM pins for speed control.

## 3. Important configuration

Open `Config.h` and check these values:

1. `ENCODER_COUNTS_PER_WHEEL_REV`: count recorded for one complete wheel revolution using this program's A-channel RISING-edge method. Include gearbox ratio if the encoder is on the motor shaft.
2. `WHEEL_DIAMETER_M`: measure the real wheel diameter in metres.
3. `IR_*_THRESHOLD`: read analogue values over the actual black line and background, then choose suitable thresholds for each sensor.
4. `IR_LINE_IS_DARKER_READING`: set `true` if the ADC reading is lower over the black line, otherwise set `false`.
5. `LEFT_MOTOR_INVERTED` and `RIGHT_MOTOR_INVERTED`: change only after a low-speed test with the wheels raised.
6. `BASE_MOTOR_SPEED`, `TURN_INNER_SPEED`, `TURN_OUTER_SPEED` and `OBSTACLE_STOP_DISTANCE_CM`: tune safely on the real track.

If your line sensors provide only digital outputs, this analogue-input implementation must be adapted. If your motor driver is not an L298N, the motor wiring and control code must also be changed.

## 4. Software modules

- `EEEE1027_RobotCar.ino`: main program and integrated control loop.
- `RotaryEncoder.h/.cpp`: interrupt pulse counting and wheel-distance estimate.
- `HCSR04.h/.cpp`: ultrasonic distance measurement with timeout.
- `MPU6050Sensor.h/.cpp`: I2C setup, gyro calibration and motion readings.
- `LineSensor.h/.cpp`: analogue IR readings and line detection.
- `MotorControl.h/.cpp`: L298N direction and PWM control.
- `Config.h`: editable pin assignments and calibration constants.

## 5. Arduino IDE steps

1. Download this repository as a ZIP or download all source files.
2. Keep all files in one folder. Rename the extracted project folder to `EEEE1027_RobotCar` so it matches the main sketch file `EEEE1027_RobotCar.ino`. Keep the `.h` and `.cpp` files in that same folder.
3. Open `EEEE1027_RobotCar.ino` in Arduino IDE.
4. Select **Tools > Board > Arduino Uno** and the correct COM port.
5. Compile before connecting the motors. Then test sensors and motors safely with the wheels raised.
6. Calibrate thresholds, encoder counts and motor speed on the actual robot.

The program uses the standard Arduino `Wire` library and does not require an additional MPU-6050 library.

## 6. Safety and test notes

- Raise the wheels for the first motor direction test.
- Keep hands, cables and clothing away from rotating wheels.
- Use a suitable external motor supply and common ground.
- Test each sensor separately before running the full robot.
- Record actual experimental data for the coursework report; do not invent readings.

## 7. Coursework report mapping

| Report section | Source file |
|---|---|
| Rotary encoder distance | `RotaryEncoder.h/.cpp` |
| HC-SR04 range | `HCSR04.h/.cpp` |
| MPU-6050 motion | `MPU6050Sensor.h/.cpp` |
| Infrared line following | `LineSensor.h/.cpp` |
| Hardware/software and motor control | `EEEE1027_RobotCar.ino`, `MotorControl.h/.cpp`, `Config.h` |
