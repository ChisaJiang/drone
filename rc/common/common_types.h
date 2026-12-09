#ifndef __COMMON_TYPES_H__
#define __COMMON_TYPES_H__
#include <stdint.h>

// 限幅宏
#define LIMIT(x, min, max)  ((x < min) ? min : ((x > max) ? max : x))



typedef struct {
    int16_t throttle;  // 油门
    int16_t pitch;     // 俯仰
    int16_t roll;      // 横滚
    int16_t yaw;       // 偏航
} rc_data_t;


#endif
