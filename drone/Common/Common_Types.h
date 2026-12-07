#ifndef __COMMON_TYPES_H__
#define __COMMON_TYPES_H__

typedef enum {
    eRC_UNCONNECTED,    // 遥控器未连接
    eRC_CONNECTED       // 遥控器已连接
} RC_Status_e;

typedef enum {
    eDRONE_IDLE,        // 无人机空闲/上锁
    eDRONE_NORMAL,      // 无人机正常
    eDRONE_HOLD_HIGHT,  // 无人机定高
    eDRONE_FAULT        // 无人机故障
} DRONE_Status_e;


#endif
