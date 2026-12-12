#ifndef __PORT_MOTOR_H__
#define __PORT_MOTOR_H__ 
#include "tim.h"

typedef struct {
    TIM_HandleTypeDef *htim;
    uint32_t channel;
    uint16_t speed;
} motor_handle_t;

extern motor_handle_t motor_left_top;
extern motor_handle_t motor_left_bottom;
extern motor_handle_t motor_right_top;
extern motor_handle_t motor_right_bottom;

void port_motor_init(void);
void port_motor_update_speed(motor_handle_t *motor_handle);

#endif
