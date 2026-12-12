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

