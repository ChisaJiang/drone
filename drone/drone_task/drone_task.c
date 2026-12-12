#include "drone_task.h"
#include <stdio.h>

/* ========================================= */
rc_status_e     rc_status       = eRC_UNCONNECTED   ;
drone_status_e  drone_status    = eDRONE_IDLE       ;
rc_data_t       rc_data;
/* ========================================= */


void power_task(void *pvParameters);
#define POWER_TASK_NAME         "power_task"
#define POWER_TASK_STACK_SIZE   128
#define POWER_TASK_PRIORITY     4
TaskHandle_t power_taskhandle;

// led任务
void led_task(void *pvParameters);
#define LED_TASK_NAME           "led_task"
#define LED_TASK_STACK_SIZE     128
#define LED_TASK_PRIORITY       1
TaskHandle_t led_taskhandle;

// 通讯任务
void comm_task(void *pvParameters);
#define COMM_TASK_NAME          "comm_task"
#define COMM_TASK_STACK_SIZE    128
#define COMM_TASK_PRIORITY      3
TaskHandle_t comm_taskhandle;

// 电机任务
void motor_task(void *pvParameters);
#define MOTOR_TASK_NAME         "motor_task"
#define MOTOR_TASK_STACK_SIZE   128
#define MOTOR_TASK_PRIORITY     2
TaskHandle_t motor_taskhandle;

void Start_all_tasks(void)
{
    HAL_Delay(400); // 延时 400ms 保证供电稳定
    port_mpu6050_init();
    port_motor_init();
    port_si24r1_init(RX_MODE);
    xTaskCreate(power_task, POWER_TASK_NAME, POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &power_taskhandle);
    xTaskCreate(led_task, LED_TASK_NAME, LED_TASK_STACK_SIZE, NULL, LED_TASK_PRIORITY, &led_taskhandle);

    // 调度器启动
    vTaskStartScheduler();
}

// 电源任务
void power_task(void *pvParameters)
{
    printf("power task start\n");
    while (1)
    {
        uint32_t res = ulTaskNotifyTake(pdTRUE, 10000);
        if (res == 0)
        {
            HAL_GPIO_WritePin(IP5305T_KEY_GPIO_Port, IP5305T_KEY_Pin, GPIO_PIN_RESET);
            vTaskDelay(100);
            HAL_GPIO_WritePin(IP5305T_KEY_GPIO_Port, IP5305T_KEY_Pin, GPIO_PIN_SET);
        }
        else if (res == 1)
        {
            HAL_GPIO_WritePin(IP5305T_KEY_GPIO_Port, IP5305T_KEY_Pin, GPIO_PIN_RESET);
            HAL_Delay(100);
            HAL_GPIO_WritePin(IP5305T_KEY_GPIO_Port, IP5305T_KEY_Pin, GPIO_PIN_SET);
            HAL_Delay(500);
            HAL_GPIO_WritePin(IP5305T_KEY_GPIO_Port, IP5305T_KEY_Pin, GPIO_PIN_RESET);
            HAL_Delay(100);
            HAL_GPIO_WritePin(IP5305T_KEY_GPIO_Port, IP5305T_KEY_Pin, GPIO_PIN_SET);
        }
    }
}

void led_task(void *pvParameters)
{
    printf("led task start\n");
    uint32_t botton_led_last_toggle_tick = 0;
    while (1)
    {
        switch (rc_status)
        {
            case eRC_UNCONNECTED:   port_led_off(&led_left_top); port_led_off(&led_right_top);    break;
            case eRC_CONNECTED:     port_led_on(&led_left_top);  port_led_on(&led_right_top);     break;
        }

        switch (drone_status)
        {
            // 定高状态：下面两个灯常亮
            case eDRONE_HOLD_HIGHT:  
                port_led_on(&led_left_bottom);   port_led_on(&led_right_bottom);   
            break;
            // 失败状态：下面两个灯闪烁
            case eDRONE_FAULT:     
                port_led_off(&led_left_bottom);  port_led_off(&led_right_bottom);  
            break;
            // 空闲状态：下面两个灯慢闪
            case eDRONE_IDLE:
                if (xTaskGetTickCount() - botton_led_last_toggle_tick >= 1000)
                {
                    port_led_toggle(&led_left_bottom);   port_led_toggle(&led_right_bottom);
                    botton_led_last_toggle_tick = xTaskGetTickCount();
                }
            break;
            // 正常状态：下面两个灯快闪
            case eDRONE_NORMAL:
                if (xTaskGetTickCount() - botton_led_last_toggle_tick >= 100)
                {
                    port_led_toggle(&led_left_bottom);   port_led_toggle(&led_right_bottom);
                    botton_led_last_toggle_tick = xTaskGetTickCount();
                }
            break;
        }

        vTaskDelay(50);
    }
}

void comm_task(void *pvParameters)
{
    printf("comm task start\n");
    uint32_t last_tick = xTaskGetTickCount();
    uint8_t invalid_count = 0;
    while (1)
    {
        last_tick = xTaskGetTickCount();
        // 1. 处理遥控器的连接状态
        data_valid_e res = app_data_receive(&rc_data);
        if (res == eDATA_VALID)
        {
            invalid_count = 0;
            rc_status = eRC_CONNECTED;      // 遥控器连接中/成功
            // printf("roll: %d, pitch: %d, yaw: %d, throttle: %d", rc_data.roll, rc_data.pitch, rc_data.yaw, rc_data.throttle);
        }
        else if (res == eDATA_INVALID)
        {
            invalid_count++;
            if (invalid_count > 50)
            {
                rc_status = eRC_UNCONNECTED;   // 遥控器未连接/断开

            }
        }

        // 2. 判断 offset 是否为 1 ， 为 1 则执行关机指令
        if (rc_data.off == 1)
        {
            // 启动 power_task
            xTaskNotifyGive(power_taskhandle);
        }

        // 3. 无人机状态处理
        app_data_process_dronestate(&rc_data, &drone_status, rc_status);

        vTaskDelayUntil(&last_tick, 10);
    }
}


void motor_task(void *pvParameters)
{
    printf("motor task start\n");
    while (1)
    {
       if (drone_status == eDRONE_IDLE)
        {
            motor_left_bottom.speed = 0;
            motor_right_bottom.speed = 0;
            motor_left_top.speed = 0;
            motor_right_top.speed = 0;
        }
        else if (drone_status == eDRONE_NORMAL)
        {
            // 实现一个算法 根据遥控器数据 控制飞机的姿态
            motor_left_bottom.speed = rc_data.throttle;
            motor_right_bottom.speed = rc_data.throttle;
            motor_left_top.speed = rc_data.throttle;
            motor_right_top.speed = rc_data.throttle;
        }
        else if (drone_status == eDRONE_HOLD_HIGHT)
        {
            // 再实现一个算法 将飞高度控制住
            motor_left_bottom.speed = rc_data.throttle;
            motor_right_bottom.speed = rc_data.throttle;
            motor_left_top.speed = rc_data.throttle;
            motor_right_top.speed = rc_data.throttle;
        }
        else if (drone_status == eDRONE_FAULT)
        {
            // 故障处理
            motor_left_bottom.speed = 0;
            motor_right_bottom.speed = 0;
            motor_left_top.speed = 0;
            motor_right_top.speed = 0;
        }

        port_motor_update_speed(&motor_left_bottom);
        port_motor_update_speed(&motor_right_bottom);
        port_motor_update_speed(&motor_left_top);
        port_motor_update_speed(&motor_right_top);
        vTaskDelay(10);
    }
}
