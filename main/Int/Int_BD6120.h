#ifndef __INT_BD6120_H__
#define __INT_BD6120_H__
#include "driver/gpio.h"
#include "esp_task.h"
//此模块为电机模块
//宏定义引脚
#define INA  GPIO_NUM_4 
#define INB  GPIO_NUM_5

//1.初始化方法
void Int_BD6120_Init(void);

//2.开始的方法
void Int_BD6120_OpenLock(void);

#endif /* __INT_BD6120_H__ */