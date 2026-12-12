#include "rc_task.h"
#include <stdio.h>

rc_data_t rc_data = {0};

void power_task(void *pvParameters);
#define POWER_TASK_NAME         "power_task"
#define POWER_TASK_STACK_SIZE   128
#define POWER_TASK_PRIORITY     4
TaskHandle_t power_taskhandle;

// 按键任务
void key_task(void *pvParameters);
#define KEY_TASK_NAME           "key_task"
#define KEY_TASK_STACK_SIZE     128
#define KEY_TASK_PRIORITY       2
TaskHandle_t key_taskhandle;

// 摇杆任务
void joystick_task(void *pvParameters);
#define JOYSTICK_TASK_NAME          "joystick_task"
#define JOYSTICK_TASK_STACK_SIZE    128
#define JOYSTICK_TASK_PRIORITY      2
TaskHandle_t joystick_taskhandle;

// 通讯任务
void comm_task(void *pvParameters);
#define COMM_TASK_NAME          "comm_task"
#define COMM_TASK_STACK_SIZE    128
#define COMM_TASK_PRIORITY      3
TaskHandle_t comm_taskhandle;
void Start_all_tasks(void)
{
    HAL_Delay(400);
    // 初始化摇杆
    port_joystick_init();
    // 将 2.4G 芯片配置成发送模式
    port_si24r1_init(TX_MODE);
    xTaskCreate(power_task, POWER_TASK_NAME, POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &power_taskhandle);
    xTaskCreate(key_task, KEY_TASK_NAME, KEY_TASK_STACK_SIZE, NULL, KEY_TASK_PRIORITY, &key_taskhandle);
    xTaskCreate(joystick_task, JOYSTICK_TASK_NAME, JOYSTICK_TASK_STACK_SIZE, NULL, JOYSTICK_TASK_PRIORITY, &joystick_taskhandle);
    xTaskCreate(comm_task, COMM_TASK_NAME, COMM_TASK_STACK_SIZE, NULL, COMM_TASK_PRIORITY, &comm_taskhandle);

    // 调度器启动
    vTaskStartScheduler();
}

// 电源任务
void power_task(void *pvParameters)
{
    printf("power task start\n");
    while (1)
    {
        HAL_GPIO_WritePin(IP5305T_KEY_GPIO_Port, IP5305T_KEY_Pin, GPIO_PIN_RESET);
        vTaskDelay(100);
        HAL_GPIO_WritePin(IP5305T_KEY_GPIO_Port, IP5305T_KEY_Pin, GPIO_PIN_SET);
        vTaskDelay(10000);
    }
}


void key_task(void *pvParameters)
{
    printf("key task start\n");
    TickType_t last = xTaskGetTickCount();
    while (1)
    {
        app_data_processkey(&rc_data);

        // 采样率为10ms，不要改哦
        vTaskDelayUntil(&last, pdMS_TO_TICKS(10));
    }
}

void joystick_task(void *pvParameters)
{
    printf("joystick task start\n");
   
    while (1)
    {
        app_data_processjoystick(&rc_data);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}



void comm_task(void *pvParameters)
{
    printf("comm task start\n");
    uint32_t last_tick = xTaskGetTickCount();
    while (1)
    {
        last_tick = xTaskGetTickCount();
        app_data_send(&rc_data);
        vTaskDelayUntil(&last_tick, pdMS_TO_TICKS(10));
    }
}


