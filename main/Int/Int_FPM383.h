#ifndef __INT_FPM383_H__
#define __INT_FPM383_H__
#include "driver/gpio.h"
#include "driver/uart.h"
#include "Com_Config.h"
#include <string.h>
// 定义当前模块使用到的引脚,需要注意查看原理图(u0rx,u0tx)才是esp32的引脚
#define FPM383_RX_PIN GPIO_NUM_20
#define FPM383_TX_PIN GPIO_NUM_21
// 当前引脚是FPM383中断引脚,对外输出(ESP32C3输入采集),默认低电平,手指放上去输出高电平
// 进入睡眠模式,中断引脚拉低,在开启中断!FPM383每一次发送完命令都需要进入睡眠模式(省电)，对应的引脚拉低！
#define FPM383_TOUCH_PIN GPIO_NUM_10
// 1.FPM383指纹模块的初始化-串口的初始化
void Int_FPM383_Init(void);
// 2.进入睡眠模式
void Int_FPM383_EnterSleep(void);
// 3.获取设备唯一的ID标识
void Int_FPM383_GetUniqID(void);

// 4.添加指纹方法
Com_Status Int_FPM383_AddFiger(uint16_t id);
// 5.获取当前索引表当中最小的ID
uint16_t Int_FPM383_GetMinID(void);
// 6.取消指令
void Int_FPM383_CancelDir(void);

// 7.自动验证指纹
Com_Status Int_FPM383_AutoIdentify(void);

// 获取删除指纹的ID
int32_t Int_FPM383_GetDelFigerID(void);
// 删除某一个指纹
Com_Status Int_FPM383_DelFiger(uint16_t id);

// 删除全部指纹
Com_Status Int_FPM383_DelAllFiger(void);

#endif /* __INT_FPM383_H__ */

/**
 * 一、此模块指纹管理模块,涉及添加指纹、删除指纹、指纹开锁功能等
 * 二、此模块使用到串口1通信
 * 三、此芯片支持最多100枚指纹,且拼接最多六次特征(采集手指区域最多六个)!防止指纹的不同角度时候出现误差！
 *
 **/