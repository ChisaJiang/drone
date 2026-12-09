#include "app_data.h"

int16_t throttle_offset = 0;
int16_t pitch_offset    = 0;
int16_t roll_offset     = 0;
int16_t yaw_offset      = 0;

int16_t pitch_adjust = 0;
int16_t roll_adjust  = 0;


void app_data_processjoystick(rc_data_t *rc_data)
{
    // fix: 临界区保护
    taskENTER_CRITICAL();
    port_joystick_get_raw(rc_data);

    // 解决反向问题
    rc_data->pitch      = 4095 - rc_data->pitch;
    rc_data->roll       = 4095 - rc_data->roll;
    rc_data->yaw        = 4095 - rc_data->yaw;
    rc_data->throttle   = 4095 - rc_data->throttle;

    // 值域 0-1000
    rc_data->throttle   = rc_data->throttle * 1000 / 4095;
    rc_data->pitch      = rc_data->pitch    * 1000 / 4095;
    rc_data->roll       = rc_data->roll     * 1000 / 4095;
    rc_data->yaw        = rc_data->yaw      * 1000 / 4095;

    // 减去校验值
    rc_data->throttle   -= throttle_offset;
    rc_data->pitch      -= pitch_offset;
    rc_data->roll       -= roll_offset;
    rc_data->yaw        -= yaw_offset;

    // 限幅保护
    rc_data->throttle   = LIMIT(rc_data->throttle   , 0, 1000);
    rc_data->pitch      = LIMIT(rc_data->pitch      , 0, 1000);
    rc_data->roll       = LIMIT(rc_data->roll       , 0, 1000);
    rc_data->yaw        = LIMIT(rc_data->yaw        , 0, 1000);
    
    taskEXIT_CRITICAL();
    //printf("throttle: %d, pitch: %d, roll: %d, yaw: %d\n", rc_data->throttle, rc_data->pitch, rc_data->roll, rc_data->yaw);
}


void app_data_processkey(rc_data_t *rc_data)
{
    key_type_e key = port_key_scan();
    if (key == KEY_RIGHT_X_LONG)
    {
        pitch_offset    = rc_data->pitch - 500;
        roll_offset     = rc_data->roll  - 500;
        yaw_offset      = rc_data->yaw   - 500;
        throttle_offset = rc_data->throttle - 0;
    } 
    else if (key == KEY_UP)
    {
        pitch_adjust += 5;
    }
    else if (key == KEY_DOWN)
    {
        pitch_adjust -= 5;
    }
    else if (key == KEY_RIGHT)
    {
        roll_adjust += 5;
    }
    else if (key == KEY_LEFT)
    {
        roll_adjust -= 5;
    }
    else if (key == KEY_LEFT_X)
    {
        rc_data->off = 1;
    }
    else if (key == KEY_RIGHT_X)
    {
        rc_data->hold_height = 1;
    }
}
