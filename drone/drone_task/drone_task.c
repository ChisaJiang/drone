#include "drone_task.h"
#include <stdio.h>
#include "common_types.h"
#include "Int_LED.h"
/* ========================================= */
RC_Status_e     RC_Status       = eRC_UNCONNECTED   ;
DRONE_Status_e  DRONE_Status    = eDRONE_IDLE       ;
/* ========================================= */


void Power_Task(void *pvParameters);
#define POWER_TASK_NAME         "Power_Task"
#define POWER_TASK_STACK_SIZE   128
#define POWER_TASK_PRIORITY     4
TaskHandle_t Power_TaskHandle;

// led任务
void LED_Task(void *pvParameters);
#define LED_TASK_NAME           "LED_Task"
#define LED_TASK_STACK_SIZE     128
#define LED_TASK_PRIORITY       3
TaskHandle_t LED_TaskHandle;

void Start_all_tasks(void)
{
    xTaskCreate(Power_Task, POWER_TASK_NAME, POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &Power_TaskHandle);
    xTaskCreate(LED_Task, LED_TASK_NAME, LED_TASK_STACK_SIZE, NULL, LED_TASK_PRIORITY, &LED_TaskHandle);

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

void LED_Task(void *pvParameters)
{
    printf("led task start\n");
    uint32_t botton_led_last_toggle_tick = 0;
    while (1)
    {
        switch (RC_Status)
        {
            case eRC_UNCONNECTED:   Int_LED_Off(&led_left_top); Int_LED_Off(&led_right_top);    break;
            case eRC_CONNECTED:     Int_LED_On(&led_left_top);  Int_LED_On(&led_right_top);     break;
        }

        switch (DRONE_Status)
        {
            // 定高状态：下面两个灯常亮
            case eDRONE_HOLD_HIGHT:  
                Int_LED_On(&led_left_bottom);   Int_LED_On(&led_right_bottom);   
            break;
            // 失败状态：下面两个灯闪烁
            case eDRONE_FAULT:     
                Int_LED_Off(&led_left_bottom);  Int_LED_Off(&led_right_bottom);  
            break;
            // 空闲状态：下面两个灯慢闪
            case eDRONE_IDLE:
                if (xTaskGetTickCount() - botton_led_last_toggle_tick >= 1000)
                {
                    Int_LED_Toggle(&led_left_bottom);   Int_LED_Toggle(&led_right_bottom);
                    botton_led_last_toggle_tick = xTaskGetTickCount();
                }
            break;
            // 正常状态：下面两个灯快闪
            case eDRONE_NORMAL:
                if (xTaskGetTickCount() - botton_led_last_toggle_tick >= 100)
                {
                    Int_LED_Toggle(&led_left_bottom);   Int_LED_Toggle(&led_right_bottom);
                    botton_led_last_toggle_tick = xTaskGetTickCount();
                }
            break;
        }

        vTaskDelay(50);
    }
}
