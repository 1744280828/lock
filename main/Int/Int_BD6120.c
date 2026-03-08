#include "Int_BD6120.h"
// 前进状态
static void Int_BD6210_Forward(void)
{
    // 设置引脚的电平
    gpio_set_level(INA, 1);
    gpio_set_level(INB, 0);
}
// 后退
static void Int_BD6210_Back(void)
{
    // 设置引脚的电平
    gpio_set_level(INA, 0);
    gpio_set_level(INB, 1);
}
//刹车 
static void Int_BD6210_Break(void)
{
    // 设置引脚的电平
    gpio_set_level(INA, 1);
    gpio_set_level(INB, 1);
}
// 1.初始化方法
void Int_BD6120_Init(void)
{
    // 1.引脚配置
    gpio_config_t io_conf = {};
    // 2.引脚的中断禁用
    io_conf.intr_type = GPIO_INTR_DISABLE;
    // 3.设置引脚的工作模式:输出模式
    io_conf.mode = GPIO_MODE_OUTPUT;
    // 4.配置的引脚
    io_conf.pin_bit_mask = ((1 << INA) | (1 << INB));
    // 5.引脚不需要上拉、下拉
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    // 6.配置引脚工作模式
    gpio_config(&io_conf);

    // 7.进入刹车状态
    Int_BD6210_Break();
}

// 2.开始的方法
void Int_BD6120_OpenLock(void)
{
    // 前进
    Int_BD6210_Forward();
    vTaskDelay(1000);

    // 刹车
    Int_BD6210_Break();
    vTaskDelay(1000);

    // 后退
    Int_BD6210_Back();
    vTaskDelay(1000);
    //刹车状态
    Int_BD6210_Break();
}