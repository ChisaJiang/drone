#include "rc_task.h"
#include <stdio.h>

rc_data_t rc_data = {0};

void power_task(void *pvParameters);
#define POWER_TASK_NAME         "Power_Task"
#define POWER_TASK_STACK_SIZE   128
#define POWER_TASK_PRIORITY     4
TaskHandle_t Power_TaskHandle;

// 按键任务
void key_task(void *pvParameters);
#define KEY_TASK_NAME           "Key_Task"
#define KEY_TASK_STACK_SIZE     128
#define KEY_TASK_PRIORITY       3
TaskHandle_t Key_TaskHandle;

// 摇杆任务
void joystick_task(void *pvParameters);
#define JOYSTICK_TASK_NAME          "Joystick_Task"
#define JOYSTICK_TASK_STACK_SIZE    128
#define JOYSTICK_TASK_PRIORITY      3
TaskHandle_t Joystick_TaskHandle;

void Start_all_tasks(void)
{
    // 初始化摇杆
    port_joystick_init();
    
    xTaskCreate(power_task, POWER_TASK_NAME, POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &Power_TaskHandle);
    xTaskCreate(key_task, KEY_TASK_NAME, KEY_TASK_STACK_SIZE, NULL, KEY_TASK_PRIORITY, &Key_TaskHandle);
    xTaskCreate(joystick_task, JOYSTICK_TASK_NAME, JOYSTICK_TASK_STACK_SIZE, NULL, JOYSTICK_TASK_PRIORITY, &Joystick_TaskHandle);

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
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}
