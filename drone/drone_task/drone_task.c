#include "drone_task.h"
#include <stdio.h>
void Power_Task(void *pvParameters);
#define POWER_TASK_NAME         "Power_Task"
#define POWER_TASK_STACK_SIZE   128
#define POWER_TASK_PRIORITY     4
TaskHandle_t Power_TaskHandle;

void Start_all_tasks(void)
{
    xTaskCreate(Power_Task, POWER_TASK_NAME, POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &Power_TaskHandle);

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
