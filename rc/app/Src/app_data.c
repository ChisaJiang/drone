#include "app_data.h"

int16_t throttle_offset = 0;
int16_t pitch_offset    = 0;
int16_t roll_offset     = 0;
int16_t yaw_offset      = 0;

int16_t pitch_adjust = 0;
int16_t roll_adjust  = 0;


void app_data_processjoystick(rc_data_t *rcdata)
{
    // fix: 临界区保护
    taskENTER_CRITICAL();
    port_joystick_get_raw(rcdata);

    // 解决反向问题
    rcdata->pitch      = 4095 - rcdata->pitch;
    rcdata->roll       = 4095 - rcdata->roll;
    rcdata->yaw        = 4095 - rcdata->yaw;
    rcdata->throttle   = 4095 - rcdata->throttle;

    // 值域 0-1000
    rcdata->throttle   = rcdata->throttle * 1000 / 4095;
    rcdata->pitch      = rcdata->pitch    * 1000 / 4095;
    rcdata->roll       = rcdata->roll     * 1000 / 4095;
    rcdata->yaw        = rcdata->yaw      * 1000 / 4095;

    // 减去校验值
    rcdata->throttle   -= throttle_offset;
    rcdata->pitch      -= pitch_offset;
    rcdata->roll       -= roll_offset;
    rcdata->yaw        -= yaw_offset;

    // 限幅保护
    rcdata->throttle   = LIMIT(rcdata->throttle   , 0, 1000);
    rcdata->pitch      = LIMIT(rcdata->pitch      , 0, 1000);
    rcdata->roll       = LIMIT(rcdata->roll       , 0, 1000);
    rcdata->yaw        = LIMIT(rcdata->yaw        , 0, 1000);
    
    taskEXIT_CRITICAL();
    //printf("throttle: %d, pitch: %d, roll: %d, yaw: %d\n", rcdata->throttle, rcdata->pitch, rcdata->roll, rcdata->yaw);
}


void app_data_processkey(rc_data_t *rcdata)
{
    key_type_e key = port_key_scan();
    if (key == KEY_RIGHT_X_LONG)
    {
        pitch_offset    = rcdata->pitch - 500;
        roll_offset     = rcdata->roll  - 500;
        yaw_offset      = rcdata->yaw   - 500;
        throttle_offset = rcdata->throttle - 0;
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
        rcdata->off = 1;
    }
    else if (key == KEY_RIGHT_X)
    {
        rcdata->hold_height ^= 1;
    }
}

uint8_t tx_buffer[17];
void app_data_send(rc_data_t *rcdata)
{
    tx_buffer[0] = rcdata->throttle >> 8;
    tx_buffer[1] = rcdata->throttle & 0xff;
    tx_buffer[2] = rcdata->pitch >> 8;
    tx_buffer[3] = rcdata->pitch & 0xff;
    tx_buffer[4] = rcdata->roll >> 8;
    tx_buffer[5] = rcdata->roll & 0xff;
    tx_buffer[6] = rcdata->yaw >> 8;
    tx_buffer[7] = rcdata->yaw & 0xff;
    tx_buffer[8] = rcdata->off;
    tx_buffer[9] = rcdata->hold_height;

    tx_buffer[10] = ATGUIGU_DRONE_ADDR0;
    tx_buffer[11] = ATGUIGU_DRONE_ADDR1;
    tx_buffer[12] = ATGUIGU_DRONE_ADDR2;

    uint32_t check_sum = 0;
    for (uint8_t i = 0; i < 13; i++)
    {
        check_sum += tx_buffer[i];
    }
    tx_buffer[13] = check_sum >> 24;
    tx_buffer[14] = check_sum >> 16;
    tx_buffer[15] = check_sum >> 8;
    tx_buffer[16] = check_sum & 0xff;

    uint8_t res = port_si24r1_txpacket(tx_buffer);
    if (res == TX_DS)
    {
        rcdata->off = 0;
    }
}
