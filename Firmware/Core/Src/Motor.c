#include "motor.h"
#include "tim.h"          // so we can access htim1 (declared as extern in tim.h)

void motor_set_speed(uint16_t pulse)
{
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, pulse);
}

void motor_arm(void)
{
    motor_set_speed(1000);   // minimum throttle
    HAL_Delay(3000);         // wait for ESC to arm
}

void motor_ramp_test(void)
{
    // Ramp up slowly to 1200
    for (int i = 1000; i <= 1200; i += 5) {
        motor_set_speed(i);
        HAL_Delay(50);
    }
    HAL_Delay(3000);          // hold at 1200

    // Ramp down slowly to 1000
    for (int i = 1200; i >= 1000; i -= 5) {
        motor_set_speed(i);
        HAL_Delay(50);
    }
}