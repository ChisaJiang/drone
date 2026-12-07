#include "rc_task.h"
#include <stdio.h>
#include "int_key.h"

void Power_Task(void *pvParameters);
#define POWER_TASK_NAME         "Power_Task"
#define POWER_TASK_STACK_SIZE   128
#define POWER_TASK_PRIORITY     4
TaskHandle_t Power_TaskHandle;

// 按键任务
void Key_Task(void *pvParameters);
#define KEY_TASK_NAME           "Key_Task"
#define KEY_TASK_STACK_SIZE     128
#define KEY_TASK_PRIORITY       3
TaskHandle_t Key_TaskHandle;

void Start_all_tasks(void)
{
    xTaskCreate(Power_Task, POWER_TASK_NAME, POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &Power_TaskHandle);
    xTaskCreate(Key_Task, KEY_TASK_NAME, KEY_TASK_STACK_SIZE, NULL, KEY_TASK_PRIORITY, &Key_TaskHandle);

    // 调度器启动
    vTaskStartScheduler();
}

// 电源任务
void Power_Task(void *pvParameters)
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


void Key_Task(void *pvParameters)
{
    printf("key task start\n");
    TickType_t last = xTaskGetTickCount();
    while (1)
    {
        KEY_Type_e key = Key_Scan();
        /* 下方是逻辑 */




        // 采样率为10ms，不要改哦
        vTaskDelayUntil(&last, pdMS_TO_TICKS(10));
    }
}
