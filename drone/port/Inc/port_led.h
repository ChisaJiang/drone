#ifndef __PORT_LED_H__
#define __PORT_LED_H__
#include "main.h"

typedef struct {
    GPIO_TypeDef *gpiox;
    uint16_t gpio_pin;
} led_handle_t;

extern const led_handle_t led_left_top;
extern const led_handle_t led_right_top;
extern const led_handle_t led_right_bottom;
extern const led_handle_t led_left_bottom;

void port_led_on(const led_handle_t *led_handle);
void port_led_off(const led_handle_t *led_handle);
void port_led_toggle(const led_handle_t *led_handle);
#endif

