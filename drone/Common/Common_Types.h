#ifndef __COMMON_TYPES_H__
#define __COMMON_TYPES_H__
#include "FreeRTOS.h"
#include "task.h"
#include <stdint.h>

// 遥控器连接状态
typedef enum {
    eRC_UNCONNECTED,    // 遥控器未连接
    eRC_CONNECTED       // 遥控器已连接
} rc_status_e;

// 无人机状态
typedef enum {
    eDRONE_IDLE,        // 无人机空闲/上锁
    eDRONE_NORMAL,      // 无人机正常
    eDRONE_HOLD_HIGHT,  // 无人机定高
    eDRONE_FAULT        // 无人机故障
} drone_status_e;

// 数据有效状态
typedef enum {
    eDATA_VALID,        // 数据有效
    eDATA_INVALID       // 数据无效
} data_valid_e;

// 油门解锁状态
typedef enum {
    eFREE,              // 空闲
    eMAX,               // 最大
    eLEAVE_MAX,         // 离开最大
    eMIN,               // 最小
    eUNLOCK             // 解锁
} thr_status_e;

// 遥控器数据结构
typedef struct {
    int16_t throttle;       // 油门
    int16_t pitch;          // 俯仰
    int16_t roll;           // 横滚
    int16_t yaw;            // 偏航
    uint8_t off;            // 关机信号量
    uint8_t hold_height;    // 定高信号量
} rc_data_t;

typedef struct {
    int16_t accel_x;        // x轴加速度
    int16_t accel_y;        // y轴加速度
    int16_t accel_z;        // z轴加速度
} accel_t;

typedef struct {
    int16_t gyro_x;         // x轴陀螺仪
    int16_t gyro_y;         // y轴陀螺仪
    int16_t gyro_z;         // z轴陀螺仪
} gyro_t;


#endif
