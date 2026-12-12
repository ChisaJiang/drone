#ifndef __APP_DATA_H__
#define __APP_DATA_H__ 

#include "common_types.h"
#include "port_led.h"
#include "port_si24r1.h"

#define ATGUIGU_DRONE_ADDR0     0x67
#define ATGUIGU_DRONE_ADDR1     0x76
#define ATGUIGU_DRONE_ADDR2     0x87

data_valid_e app_data_receive(rc_data_t *rcdata);
thr_status_e app_data_unclock(rc_data_t *rcdata);

void app_data_process_dronestate(rc_data_t *rcdata, drone_status_e *drone_state, rc_status_e rc_state);
#endif
