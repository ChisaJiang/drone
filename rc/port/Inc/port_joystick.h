#ifndef __PORT_JOYSTICK_H
#define __PORT_JOYSTICK_H
#include "common_types.h"
#include "adc.h"

void port_joystick_init(void);
void port_joystick_get_raw(rc_data_t *rc_data);
#endif
