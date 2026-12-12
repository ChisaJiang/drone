#ifndef __DRONE_TASK_H__
#define __DRONE_TASK_H__
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"

#include "common_types.h"
#include "port_led.h"
#include "port_si24r1.h"
#include "port_motor.h"
#include "port_mpu6050.h"
#include "app_data.h"
void Start_all_tasks(void);

#endif
