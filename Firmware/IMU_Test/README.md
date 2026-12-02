# IMU Test 1 – MPU6050 Calibration with STM32

Date: 2026-03-10 
Goal: Read the MPU6050 over I2C, calibrate its offsets and stream the corrected values over UART

## Hardware Setup
- STM32F411 Black Pill
- MPU6050 IMU module
- USB-to-TTL adapter for serial output 
- ST-Link for flashing 
- Breadboard and jumper wires

## Connections
- MPU6050 VCC → 3.3V 
- MPU6050 GND → GND
- MPU6050 SCL → PB6 (I2C clock pin)
- MPU6050 SDA → PB7 (I2C data pin)
- UART_TX → PA2,PA9
- UART_RX → PA3,PA10
- User button → starts each calibration step (pin-PC13)

## Code Used
[Link to Imu_Test main.c](Core/Src/main.c)

## How the Calibration Works
1. The program initializes the MPU6050 over I2C (it checks the WHO_AM_I register, then wakes the sensor and sets the configuration).
2. The serial monitor asks: "Place board FLAT and STILL, then press USER button."
3. Gyro calibration runs while the board stays still, and the gyro offsets are printed.
4. The serial monitor asks again, and accelerometer calibration runs, and the accel offsets are printed.
5. After "Calibration complete!", the program streams the corrected values (acceleration in g, rotation in deg/s, temperature in °C).



## Observations
- IMU initialized: yes
- Gyro offsets measured: -200, -18, 40 (raw units)
- Accel offsets measured: 205, -8, 136 (raw units)
- Calibration completed and the data stream started: yes
- Example corrected reading after calibration: Ax -0.024 g, Ay 0.001 g, Az 0.047 g; Gx 2.87, Gy 0.26, Gz -0.58 deg/s; Temp about 23.7 °C
- Az is close to 0 g after calibration. 
- Gx was still about 2.8 deg/s in the first lines after calibration. 

video demonstration link-(https://drive.google.com/file/d/18r92qxSppIZ-Mh_LTe5AHoCfvWIsPfrc/view?usp=drive_link)

## Issues Encountered

1. Problem: I encountered "HAL_I2C_ERROR_AF (error code 4) or IsDeviceReady always returns HAL_ERROR" error
   - Cause: passing address 0x68 to the function HAL_I2C_Mem_Read().
   - Solution: left shifting 0x68 by 1 bit,( i.e  0xD0) 



## Limitations
### IMU Calibration and Testing Observations

- Calibration requires the board to remain stationary during gyroscope calibration. A flat and level surface is required for accelerometer calibration.
- Calibration steps are initiated through button presses in the application.
- Gyroscope offset calibration is implemented by averaging multiple stationary sensor readings. The driver also includes a 44 Hz internal digital low-pass filter and 16-sample moving average filters for both accelerometer and gyroscope measurements.
- No sensor fusion algorithm, such as a complementary or Kalman filter, is implemented in the provided IMU driver.
- The custom PCB incorporating the MPU6050 sensor was later replaced by the RoboMaster board, which features a built-in BMI088 IMU.

## Result
MPU6050 was read over I2C, calibrated, and streamed over UART as shown in the figure above.

