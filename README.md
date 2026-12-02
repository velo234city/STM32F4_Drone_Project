# UAV with BLDC Motor Control for Smart Surveillance

Undergraduate thesis project, Hainan Normal University, Department of Automation (2026).

**Goal:** a quadcopter with BLDC motor control and camera-based surveillance.

**Status:** the drone was built and bench-tested, but it did not fly, and object detection was not implemented. The hardware stayed at my university in China, so the results here come from the original test sessions.

## Completed works of the projects

| Part | Result |
|---|---|
| PWM for ESC (STM32F411 Black Pill) | 50 Hz, 1-2 ms signal from TIM3, checked on an oscilloscope (1500 us = 7.5% expected, 7.52% measured) |
| IMU calibration (MPU6050) | Gyro and accelerometer offset calibration, values printed over UART |
| FOC demo | RoboMaster board sends current commands over CAN to a DJI C620 ESC and M3508 motor. The FOC loop runs inside the ESC |
| Custom PCB | STM32 Black Pill carrier board with the MPU6050 |
| Quadcopter build | F450 frame, four 2212 920KV motors, LittleBee 30A ESCs, RoboMaster board as flight controller, DR16 RC link |
| ESP32-CAM | Camera setup (QVGA JPEG), Wi-Fi and ThingsBoard telemetry |

## Future works

- Flight and hover tests (the PID gains are untuned starting values)
- Object detection and the link to the flight controller
- Sensor fusion (no complementary or Kalman filter)

## Problems encountered and their solutions

- **ESC would not start at 1100 us.** It started reliably at about 1275 us.
- **ESP32-CAM was unstable.** A 100 uF capacitor on the 5 V line fixed it.
- **Black Pill could not read the inverted SBUS signal.** I moved the design to the RoboMaster board.

## Pictures

![PWM signal on oscilloscope](Images/PWM_signal.jpg)


PWM signal view fig.1.

![IMU serial output](Images/Serial_monitor_Result.jpg)


Data viewed in serial monitor fig.2

![ESP32-CAM serial log](Images/Camera_calibiration.jpg)


ESP-CAM status in serial terminal fig.3

![Custom PCB](Images/Custom_pcb%20board.jpg)


Custom PCB board fig.4


![Quadcopter](Images/drone_pic.jpg)


UAV PIcture fig.5

![RoboMaster board](Images/RoboMaster_Development_board_TypeC.jpg)


Robomaster board fig.6

## Demo video

[Watch the demo video]-(https://drive.google.com/file/d/18r92qxSppIZ-Mh_LTe5AHoCfvWIsPfrc/view?usp=drive_link)

## Folders

- [Firmware/Motor_Test](Firmware/Motor_Test): PWM and ESC test (Keil)
- [Firmware/Imu_Test](Firmware/Imu_Test): MPU6050 calibration (Keil)
- [Firmware/Core](Firmware/Core): shared motor and IMU code
- [ESP32_CAM](ESP32_CAM): camera, Wi-Fi and ThingsBoard code (PlatformIO)
- [Images](Images): photos and test screenshots

## Notes

- Remove propellers before any motor test.
- Wi-Fi and ThingsBoard values in the ESP32 code are placeholders. Add your own.
- Open the Keil projects from the `MDK-ARM` folders. The `Drivers` folder can be recreated from the `.ioc` file with STM32CubeMX.
