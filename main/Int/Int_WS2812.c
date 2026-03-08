#include "Int_WS2812.h"
// 句柄
led_strip_handle_t led_strip;
/* 定义几种常见颜色 */
uint8_t black[3] = {0, 0, 0};
uint8_t white[3] = {255, 255, 255};
uint8_t red[3] = {0, 255, 0};
uint8_t green[3] = {255, 0, 0};
uint8_t blue[3] = {0, 0, 255};
uint8_t cyan[3] = {255, 0, 255};   /* 青色 */
uint8_t purple[3] = {0, 255, 255}; /* 紫色 */
// 2.全色灯的初始化方法
void Int_WS2812_Init(void)
{

    led_strip_config_t strip_config = {
        .strip_gpio_num = WS2812_PIN,                                // 控制灯的引脚
        .max_leds = LED_STRIP_LED_COUNT,                             // 灯的数量
        .led_model = LED_MODEL_WS2812,                               // 灯的型号
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_RGB, // 灯的数据格式
        .flags = {
            .invert_out = false, // 不需要翻转输出
        }};

    // ESP32的RMT外设,ESP32 的 RMT（Remote Control）模块是一个专用于生成/接收高精度时序信号的硬件外设，最初设计用于红外遥控，现广泛应用于需要精准时序控制的场景（如驱动WS2812 LED、步进电机控制等）?
    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = LED_STRIP_RMT_RES_HZ,
        .mem_block_symbols = LED_STRIP_MEMORY_BLOCK_WORDS,
        .flags = {
            .with_dma = LED_STRIP_USE_DMA,
        }};
    // 使能RMT红外模块
    led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip);
}

// 3.点亮某一个按键的背景颜色灯
void Int_WS2812_LedOn(Touch_Key keyNumber, uint8_t color[])
{
    // 开灯
    led_strip_set_pixel(led_strip, keyNumber, color[0], color[1], color[2]);
    led_strip_refresh(led_strip);
}

// 4.关闭灯
void Int_WS2812_LedOffAll(void)
{
    // 关闭全部的灯
    led_strip_clear(led_strip);
    led_strip_refresh(led_strip);
}