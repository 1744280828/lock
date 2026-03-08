#ifndef __INT_SC12B_H__
#define __INT_SC12B_H__
#include "driver/i2c.h"
#include "driver/gpio.h"
#include "Com_Config.h"
#define SC12B_INT GPIO_NUM_0
#define SC12B_SCL GPIO_NUM_1
#define SC12B_SDA GPIO_NUM_2
#define SC12B_ADDR 0x42
// 对外暴露按键是否按下自定义标志位
extern uint8_t sc12b_key_flag;
// 此模块智能门锁的电容按键模块-利用I2C
// 1.I2C初始化方法
void Int_SC12B_Init(void);
// 2.判断用户按下按键编码
Touch_Key Int_SC12B_GetKeyNum(void);
#endif /* __INT_SC12B_H__ */