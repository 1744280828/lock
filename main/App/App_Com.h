#ifndef __APP_COM_H__
#define __APP_COM_H__
#include "Dri_BLE.h"
#include "Dri_NVS.h"
#include "Int_WTN6170.h"
#include "Int_BD6120.h"
#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_http_client.h"
#include "esp_https_ota.h"
#include "string.h"
#include "nvs.h"
#include "nvs_flash.h"
#include <sys/socket.h>
#include "Dri_wifi.h"
#include "esp_crt_bundle.h"
#include "esp_log.h"
#define HASH_LEN 32

void App_Com_Init(void);


//ota≥ı ºªØ
void App_Com_OTA_Init(void);

#endif /* __APP_COM_H__ */