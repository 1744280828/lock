#ifndef __DRI_NVS_H__
#define __DRI_NVS_H__
#include "nvs_flash.h"


//1.初始化NVS-(flash)
void Dri_NVS_Init(void);

//2.增加账户的方法-字符串
esp_err_t Dri_NVS_WriteStr(char * key,char * value);
//增加账户的方法-u8数字类型
esp_err_t Dri_NVS_WriteU8(char * key,uint8_t value);

//3.查询账户信息的方法-字符串+u8类型
esp_err_t Dri_NVS_ReadStr(char * key, char * value,size_t * length);
esp_err_t Dri_NVS_ReadU8(char * key,uint8_t * buffers);

//4.删除账户
esp_err_t Dri_NVS_DelKey(char * key);
//5.删除全部账户
esp_err_t Dri_NVS_DelAllKey(void);


//6.通过KEY查询用户是否存在
esp_err_t Dri_NVS_IsKeyExit(char * key);


//
#endif /* __DRI_NVS_H__ */

/**
  NVS(FLASH):Non-Volatile Storage 非易失性存储器,ESP32自带的FLASH大小位4M字节.
  用于存储智能门锁的密码
  SRAM:400KB
---管理员身份需要一个
     key:"admin"
     value:"000000"
---普通用户需要多个
     key:"111111"
     value:0
     key:"222222"
     value:0
 **/