#ifndef MOTOR_H
#define MOTOR_H

#include "stm32f4xx_hal.h"   // for HAL_Delay, etc.

void motor_arm(void);
void motor_ramp_test(void);
void motor_set_speed(uint16_t pulse);

#endif