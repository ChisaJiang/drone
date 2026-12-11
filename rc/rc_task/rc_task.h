#ifndef __RC_TASK_H__
#define __RC_TASK_H__
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"

#include "common_types.h"
#include "port_key.h"
#include "port_joystick.h"
#include "port_si24r1.h"
#include "app_data.h"

void Start_all_tasks(void);

#endif
