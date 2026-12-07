#include "int_led.h"

const LED_Handle_t led_left_top       = {.gpiox = LED1_GPIO_Port, .gpio_pin = LED1_Pin};
const LED_Handle_t led_right_top      = {.gpiox = LED2_GPIO_Port, .gpio_pin = LED2_Pin};
const LED_Handle_t led_right_bottom   = {.gpiox = LED3_GPIO_Port, .gpio_pin = LED3_Pin};
const LED_Handle_t led_left_bottom    = {.gpiox = LED4_GPIO_Port, .gpio_pin = LED4_Pin};

void Int_LED_On(const LED_Handle_t *led_handle)
{
    HAL_GPIO_WritePin(led_handle->gpiox, led_handle->gpio_pin, GPIO_PIN_SET);
}


void Int_LED_Off(const LED_Handle_t *led_handle)
{
    HAL_GPIO_WritePin(led_handle->gpiox, led_handle->gpio_pin, GPIO_PIN_RESET);
}

void Int_LED_Toggle(const LED_Handle_t *led_handle)
{
    HAL_GPIO_TogglePin(led_handle->gpiox, led_handle->gpio_pin);
}
