#ifndef __INT_WS2812_H__
#define __INT_WS2812_H__
#include "driver/gpio.h"
#include "Int_SC12B.h"
#include "led_strip.h"
// 1.此模块为全色LED模块,需要注意,安装第三方依赖后需要把build删除重新构建才会出现!
#define WS2812_PIN GPIO_NUM_6
#define LED_STRIP_LED_COUNT 12                  // 灯的个数
#define LED_STRIP_RMT_RES_HZ (10 * 1000 * 1000) // ESP32红外模块的频率
#define LED_STRIP_MEMORY_BLOCK_WORDS 0          // ESP32 红外模块通道所占内存大小
#define LED_STRIP_USE_DMA 0
extern uint8_t black[3];
extern uint8_t white[3];
extern uint8_t red[3];
extern uint8_t green[3];
extern uint8_t blue[3];
extern uint8_t cyan[3];
extern uint8_t purple[3];
// 2.全色灯的初始化方法
void Int_WS2812_Init(void);
// 3.点亮某一个按键的背景颜色灯
void Int_WS2812_LedOn(Touch_Key keyNumber, uint8_t color[]);
// 4.关闭灯
void Int_WS2812_LedOffAll(void);

#endif /* __INT_WS2812_H__ */