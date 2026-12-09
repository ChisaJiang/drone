#ifndef __APP_DATA_H
#define __APP_DATA_H

#include "common_types.h"
#include "port_key.h"
#include "port_joystick.h"
// app处理操纵杆
void app_data_processjoystick(rc_data_t *rc_data);
// app处理按键
void app_data_processkey(rc_data_t *rc_data);

#endif
