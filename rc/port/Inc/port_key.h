#ifndef __PORT_KEY_H__
#define __PORT_KEY_H__
#include "main.h"

typedef enum {
    KEY_LEFT_X,         // 左上角按键
    KEY_RIGHT_X,        // 右上角按键
    KEY_UP,             // 上按键
    KEY_DOWN,           // 下按键
    KEY_LEFT,           // 左按键
    KEY_RIGHT,          // 右按键
    KEY_LEFT_X_LONG,    // 左上角按键长按
    KEY_RIGHT_X_LONG,   // 右上角按键长按
    KEY_NONE            // 无按键触发
} key_type_e;

typedef struct {
    GPIO_TypeDef    *gpiox      ;
    uint16_t        gpio_pin    ;

    uint8_t         down        ;       // 稳定按下标志
    uint8_t         cnt         ;       // 消抖计数器
    uint32_t        tick        ;       // 按下时间
    uint8_t         long_done   ;       // 长按标志
} key_status_t;


key_type_e port_key_scan(void);

#endif

