#include "Int_WTN6170.h"
// 1.初始化配置,ESP32C3引脚相关配置
void Int_WTN6170_Init(void)
{
    // 1.引脚的配置
    gpio_config_t io_config = {
        .intr_type = GPIO_INTR_DISABLE,        // 禁止中断
        .mode = GPIO_MODE_OUTPUT,              // 输出模式
        .pull_down_en = GPIO_PULLDOWN_DISABLE, // 禁止下拉输入
        .pull_up_en = GPIO_PULLUP_DISABLE,     // 禁止上拉输入
        .pin_bit_mask = (1 << WTN6170_DATA)};
    gpio_config(&io_config);
    // 2.空闲状态为高电平
    WTN6170_DATA_H;

    // 3.初始化大概需要100ms
    vTaskDelay(100);
}

// 2.发送命令
void Int_WTN6170_SendCMD(uint8_t cmd)
{
    // 通信协议
    WTN6170_DATA_L;
    // 官方手册说的是5ms,不行哦！
    vTaskDelay(10);

    // 循环发送数据:低位先行
    for (uint8_t i = 0; i < 8; i++)
    {
        // 发送高电平
        if (cmd & 0x01)
        {
            // 高电平与低电平3:1,表示高电平
            WTN6170_DATA_H;
            usleep(600);
            WTN6170_DATA_L;
            usleep(200);
        }
        else
        {
            // 高电平与低电平1:3,表示低电平
            WTN6170_DATA_H;
            usleep(200);
            WTN6170_DATA_L;
            usleep(600);
        }
        cmd >>= 1;
    }
    WTN6170_DATA_H;
    vTaskDelay(5);
}