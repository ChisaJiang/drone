#include "port_key.h"

#define DEBOUNCE_CNT    3U      // 30ms消抖
#define LONG_TIME       800U

static key_status_t key[] = {
    {KEY_LEFT_X_GPIO_Port   , KEY_LEFT_X_Pin    , 0, 0, 0, 0},
    {KEY_RIGHT_X_GPIO_Port  , KEY_RIGHT_X_Pin   , 0, 0, 0, 0},
    {KEY_UP_GPIO_Port       , KEY_UP_Pin        , 0, 0, 0, 0},
    {KEY_DOWN_GPIO_Port     , KEY_DOWN_Pin      , 0, 0, 0, 0},
    {KEY_LEFT_GPIO_Port     , KEY_LEFT_Pin      , 0, 0, 0, 0},
    {KEY_RIGHT_GPIO_Port    , KEY_RIGHT_Pin     , 0, 0, 0, 0},
};

key_type_e port_key_scan(void)
{
    uint32_t now = HAL_GetTick();
    for (uint8_t i = 0; i < sizeof(key) / sizeof(key[0]); i++)
    {
        uint8_t raw = (HAL_GPIO_ReadPin(key[i].gpiox, key[i].gpio_pin) == GPIO_PIN_RESET) ? 1 : 0;
        // 当前采样与稳定状态一致，说明没有变化
        if (raw == key[i].down)
        {
            key[i].cnt = 0;
        }
        else
        {
            key[i].cnt++;
            if (key[i].cnt >= DEBOUNCE_CNT)
            {
                key[i].cnt = 0;
                key[i].down = raw;

                if (raw)
                {
                    key[i].tick = now;
                    key[i].long_done = 0;
                    if (i == 2) return KEY_UP;
                    if (i == 3) return KEY_DOWN;
                    if (i == 4) return KEY_LEFT;
                    if (i == 5) return KEY_RIGHT;
                }
                else
                {
                    if (i == 0 && key[i].long_done == 0)
                        return KEY_LEFT_X;
                    if (i == 1 && key[i].long_done == 0)
                        return KEY_RIGHT_X;
                }
            }
        }
        if (i < 2 && key[i].down && key[i].long_done == 0)
        {
            if ((uint32_t)(now - key[i].tick) >= LONG_TIME)
            {
                key[i].long_done = 1;

                if (i == 0)
                    return KEY_LEFT_X_LONG;
                else
                    return KEY_RIGHT_X_LONG;
            }
        }
    }
    return KEY_NONE;
}
