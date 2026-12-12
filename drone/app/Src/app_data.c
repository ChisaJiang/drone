#include "app_data.h"

uint8_t rx_buffer[17];
data_valid_e app_data_receive(rc_data_t *rcdata)
{
    uint8_t res = port_si24r1_rxpacket(rx_buffer);
    if (res == 0)
    {
        if((rx_buffer[10] == ATGUIGU_DRONE_ADDR0) 
            && (rx_buffer[11] == ATGUIGU_DRONE_ADDR1)
            && (rx_buffer[12] == ATGUIGU_DRONE_ADDR2))
        {
            uint8_t check_sum = 0;
            for (uint8_t i = 0; i < 13; i++)
            {
                check_sum += rx_buffer[i];
            }

            if (check_sum == (rx_buffer[13] << 24 
                | rx_buffer[14] << 16 
                | rx_buffer[15] << 8 
                | rx_buffer[16]))
            {
                rcdata->throttle    = (rx_buffer[0] << 8 | rx_buffer[1]);
                rcdata->pitch       = (rx_buffer[2] << 8 | rx_buffer[3]);
                rcdata->roll        = (rx_buffer[4] << 8 | rx_buffer[5]);
                rcdata->yaw         = (rx_buffer[6] << 8 | rx_buffer[7]);
                rcdata->off         = rx_buffer[8];
                rcdata->hold_height = rx_buffer[9];
                return eDATA_VALID;
            }
        }
    }
    return eDATA_INVALID;
}

thr_status_e current_thr_state = eFREE;
uint32_t enter_emax_tick = 0;
uint32_t enter_emin_tick = 0;
thr_status_e app_data_unclock(rc_data_t *rcdata)
{
    switch (current_thr_state)
    {
        case eFREE:
            if (rcdata->throttle >= 900)
            {
                current_thr_state = eMAX;
                enter_emax_tick = xTaskGetTickCount();
            }
            break;
        case eMAX:
            if (rcdata->throttle < 900)
            {
                if (xTaskGetTickCount() - enter_emax_tick >= 1000)
                {
                    current_thr_state = eLEAVE_MAX;
                } 
                else 
                {
                    current_thr_state = eFREE;
                }
            }
            break;
        case eLEAVE_MAX:
            if (rcdata->throttle <= 100)
            {
                current_thr_state = eMIN;
                enter_emin_tick = xTaskGetTickCount();
            }
            break;
        case eMIN:
            if (rcdata->throttle > 100)
            {
                if (xTaskGetTickCount() - enter_emin_tick < 1000)
                {
                    current_thr_state = eFREE;
                }
            }
            else
            {
                if (xTaskGetTickCount() - enter_emin_tick >= 1000)
                {
                    current_thr_state = eUNLOCK;
                }
            }
            break;
        case eUNLOCK:
            // .....
            break;
    }
    return current_thr_state;
}

// 无人机状态
void app_data_process_dronestate(rc_data_t *rcdata, drone_status_e *drone_state, rc_status_e rc_state)
{
    switch (*drone_state)
    {
        case eDRONE_IDLE:
            if (app_data_unclock(rcdata) == eUNLOCK)
            {
                *drone_state = eDRONE_NORMAL;
            }
            break;

        case eDRONE_NORMAL:
            if (rc_state == eRC_UNCONNECTED)
            {
                *drone_state = eDRONE_FAULT;
            }
            else
            {
                if (rcdata->hold_height == 1)
                {
                    *drone_state = eDRONE_HOLD_HIGHT;
                }
            }
            break;

        case eDRONE_HOLD_HIGHT:
            if (rc_state == eRC_UNCONNECTED)
            {
                *drone_state = eDRONE_FAULT;
            }
            else
            {
                if (rcdata->hold_height == 0)
                {
                    *drone_state = eDRONE_NORMAL;
                }
            }
            break;

        case eDRONE_FAULT:
            if (rc_state == eRC_CONNECTED)
            {
                *drone_state = eDRONE_NORMAL;
            }
            break;
    }
}
