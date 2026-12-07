#ifndef __INT_LED_H__
#define __INT_LED_H__
#include "main.h"

typedef struct {
    GPIO_TypeDef *gpiox;
    uint16_t gpio_pin;
} LED_Handle_t;

extern const LED_Handle_t led_left_top;
extern const LED_Handle_t led_right_top;
extern const LED_Handle_t led_right_bottom;
extern const LED_Handle_t led_left_bottom;

void Int_LED_On(const LED_Handle_t *led_handle);
void Int_LED_Off(const LED_Handle_t *led_handle);
void Int_LED_Toggle(const LED_Handle_t *led_handle);
#endif

