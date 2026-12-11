#include "port_led.h"

const led_handle_t led_left_top       = {.gpiox = LED1_GPIO_Port, .gpio_pin = LED1_Pin};
const led_handle_t led_right_top      = {.gpiox = LED2_GPIO_Port, .gpio_pin = LED2_Pin};
const led_handle_t led_right_bottom   = {.gpiox = LED3_GPIO_Port, .gpio_pin = LED3_Pin};
const led_handle_t led_left_bottom    = {.gpiox = LED4_GPIO_Port, .gpio_pin = LED4_Pin};

void port_led_on(const led_handle_t *led_handle)
{
    HAL_GPIO_WritePin(led_handle->gpiox, led_handle->gpio_pin, GPIO_PIN_SET);
}


void port_led_off(const led_handle_t *led_handle)
{
    HAL_GPIO_WritePin(led_handle->gpiox, led_handle->gpio_pin, GPIO_PIN_RESET);
}

void port_led_toggle(const led_handle_t *led_handle)
{
    HAL_GPIO_TogglePin(led_handle->gpiox, led_handle->gpio_pin);
}
