#ifndef __COMMON_TYPES_H__
#define __COMMON_TYPES_H__
#include "FreeRTOS.h"
#include "task.h"
#include <stdint.h>

// 限幅宏
#define LIMIT(x, min, max)  ((x < min) ? min : ((x > max) ? max : x))



typedef struct {
    int16_t throttle;       // 油门
    int16_t pitch;          // 俯仰
    int16_t roll;           // 横滚
    int16_t yaw;            // 偏航
    uint8_t off;            // 关机信号量
    uint8_t hold_height;    // 定高信号量
} rc_data_t;


#endif
