Motor Test 1 – Single ESC with STM32
Date:2026-03-08
Goal: Verify PWM generation and motor control

Hardware Setup
- STM32F411 Black Pill
- LittleBee 30A ESC
- 2212 920KV motor
- 3S LiPo battery + smoke stopper

Connections
- ESC white → PA8
- ESC black → GND
- ESC power → battery (via smoke stopper)

Code Used
[Link to motor_test/main.c](firmware/motor_test/)

 Observations
- LED blink test:  working
- ESC beeps on power-up:  yes
- Initial 1000µs arming: motor silent for 3s
- 1200µs pulse: motor spun smoothly
- 1100µs after running: motor stopped, needed re-arm

Issues Encountered
1. Motor stopped when dropping from 1200→1100
   - Cause: ESC lost sync, entered fault state
   - Solution: Always return to 1000µs for 2s before restarting

2. No response first time
   - Cause: Signal ground missing
   - Solution: Connected ESC black to STM32 GND

Next Steps
- Test all 4 motors
- Verify rotation directions