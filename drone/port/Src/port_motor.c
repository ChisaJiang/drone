#include "port_motor.h"

motor_handle_t motor_left_top       = {.htim = &htim2, .channel = TIM_CHANNEL_1};
motor_handle_t motor_left_bottom    = {.htim = &htim2, .channel = TIM_CHANNEL_2};
motor_handle_t motor_right_top      = {.htim = &htim2, .channel = TIM_CHANNEL_3};
motor_handle_t motor_right_bottom   = {.htim = &htim2, .channel = TIM_CHANNEL_4};

void port_motor_init(void)
{
    HAL_TIM_PWM_Start(motor_left_top.htim, motor_left_top.channel);
    HAL_TIM_PWM_Start(motor_left_bottom.htim, motor_left_bottom.channel);
    HAL_TIM_PWM_Start(motor_right_top.htim, motor_right_top.channel);
    HAL_TIM_PWM_Start(motor_right_bottom.htim, motor_right_bottom.channel);
}
void port_motor_update_speed(motor_handle_t *motor_handle)
{
    __HAL_TIM_SET_COMPARE(motor_handle->htim, motor_handle->channel, motor_handle->speed);
}
