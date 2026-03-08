#include <stdio.h>
#include "esp_task.h"
#include "App_IO.h"
#include "App_Com.h"
#include "Dri_wifi.h"

// 按键任务回调
void touchKey_Task(void *params);
// 按键任务的句柄
TaskHandle_t touchKey_Handler;

// 指纹模块任务参数
//  按键任务回调
void figer_Task(void *params);
// 按键任务的句柄
TaskHandle_t figer_Handler;

void app_main(void)
{

    // 1.应用初始化方法
    App_IO_Init();
    // 2.应用层初始化蓝牙
    App_Com_Init();
    // 2.创建按键扫描的任务,ESP32已经自动开启调度器不需要开启调度器
    xTaskCreate(touchKey_Task, "touchKey_Task", 4096, NULL, 4, &touchKey_Handler);

    // 3.持续判断手指是否按下,因此使用任务
    xTaskCreate(figer_Task, "figer_Task", 2048, NULL, 4, &figer_Handler);
}
// 按键任务的回调
void touchKey_Task(void *params)
{
    // 存储用户按键信息
    uint8_t str[20] = {0};
    while (1)
    {
        // 持续判断按键情况
        Com_Status status = App_IO_TouchKeys(str);
        switch (status)
        {
        case Com_ERROR:
            sayIllegalOperation();
            break;
        case Com_OK:
            App_IO_TouchKeyHandler(str);
            break;
        case Com_TIMEOUT:
            // 超时关闭全部彩灯
            Int_WS2812_LedOffAll();
            break;
        default:
            break;
        }
        memset(str, 0, strlen((char *)str));
        vTaskDelay(50);
    }
}

// 指纹模块任务的回调
void figer_Task(void *params)
{

    while (1)
    {
        App_IO_FigerHandler();
        vTaskDelay(50);
    }
}