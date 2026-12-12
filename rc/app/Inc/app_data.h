#ifndef __APP_DATA_H
#define __APP_DATA_H

#include "common_types.h"
#include "port_key.h"
#include "port_joystick.h"
#include "port_si24r1.h"

#define ATGUIGU_DRONE_ADDR0     0x67
#define ATGUIGU_DRONE_ADDR1     0x76
#define ATGUIGU_DRONE_ADDR2     0x87

// app处理操纵杆
void app_data_processjoystick(rc_data_t *rcdata);
// app处理按键
void app_data_processkey(rc_data_t *rcdata);

void app_data_send(rc_data_t *rcdata);
#endif
