#include "port_joystick.h"

static uint16_t joystick_raw[4] = {0, 0, 0, 0};

void port_joystick_init(void)
{
    // 启动ADC自动校准
    HAL_ADCEx_Calibration_Start(&hadc1);    

    HAL_ADC_Start_DMA(&hadc1, (uint32_t*)joystick_raw, 4);
}
void port_joystick_get_raw(rc_data_t *rc_data)
{
    rc_data->throttle   = joystick_raw[0];
    rc_data->pitch      = joystick_raw[1];
    rc_data->roll       = joystick_raw[2];
    rc_data->yaw        = joystick_raw[3];
}
