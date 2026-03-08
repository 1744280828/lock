#include "App_Com.h"
#define TAG "ota"
void App_Com_Init(void)
{
    Dri_BLE_Init();
}

// À¶ÑÀÌí¼ÓÃÜÂë
static void App_Com_AddUser(uint8_t data[])
{
    esp_err_t res = Dri_NVS_WriteU8((char *)data, 1);
    if (res == ESP_OK)
    {
        sayAddSucc();
    }
    else
    {
        sayAddFail();
    }
}

// À¶ÑÀÉ¾³ýÃÜÂë
static void App_Com_DelUser(uint8_t data[])
{
    esp_err_t res = Dri_NVS_DelKey((char *)data);
    if (res == ESP_OK)
    {
        sayDelUser();
    }
    else
    {
        sayDelFail();
    }
}

// À¶ÑÀ¿ªÃÅ
static void App_Com_OpenDoor(uint8_t data[])
{
    esp_err_t res = Dri_NVS_IsKeyExit((char *)data);
    if (res == ESP_OK)
    {
        sayWithoutInt();
        sayVerifySucc();
        sayWithoutInt();
        sayDoorOpen();
        Int_BD6120_OpenLock();
    }
    else
    {
        sayFail();
    }
}

// À¶ÑÀÄ£¿éÈõÊµÏÖ·½·¨
void App_Communication_RecvDataCb(uint8_t *data, uint16_t dataLen)
{
    /**
     * 0+666666 Ìí¼ÓÃÜÂë    1+666666É¾³ýÃÜÂë 2+666666¿ªÃÅ
     * **/
    uint8_t pwd[20] = {20};
    memcpy(pwd, &data[2], strlen((char *)data) - 2);

    switch (data[0])
    {
    case '0':
        App_Com_AddUser(pwd);
        break;
    case '1':
        App_Com_DelUser(pwd);
        break;
    case '2':
        App_Com_OpenDoor(pwd);
        break;

    default:
        break;
    }
}


esp_err_t _http_event_handler(esp_http_client_event_t *evt)
{
    switch (evt->event_id)
    {
    case HTTP_EVENT_ERROR:
        ESP_LOGD(TAG, "HTTP_EVENT_ERROR");
        break;
    case HTTP_EVENT_ON_CONNECTED:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_CONNECTED");
        break;
    case HTTP_EVENT_HEADER_SENT:
        ESP_LOGD(TAG, "HTTP_EVENT_HEADER_SENT");
        break;
    case HTTP_EVENT_ON_HEADER:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_HEADER, key=%s, value=%s", evt->header_key, evt->header_value);
        break;
    case HTTP_EVENT_ON_DATA:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_DATA, len=%d", evt->data_len);
        break;
    case HTTP_EVENT_ON_FINISH:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_FINISH");
        break;
    case HTTP_EVENT_DISCONNECTED:
        ESP_LOGD(TAG, "HTTP_EVENT_DISCONNECTED");
        break;
    case HTTP_EVENT_REDIRECT:
        ESP_LOGD(TAG, "HTTP_EVENT_REDIRECT");
        break;
    }
    return ESP_OK;
}

static void print_sha256(const uint8_t *image_hash, const char *label)
{
    char hash_print[HASH_LEN * 2 + 1];
    hash_print[HASH_LEN * 2] = 0;
    for (int i = 0; i < HASH_LEN; ++i)
    {
        sprintf(&hash_print[i * 2], "%02x", image_hash[i]);
    }
    ESP_LOGI(TAG, "%s %s", label, hash_print);
}

static void get_sha256_of_partitions(void)
{
    uint8_t sha_256[HASH_LEN] = {0};
    esp_partition_t partition;

    // get sha256 digest for bootloader
    partition.address = ESP_BOOTLOADER_OFFSET;
    partition.size = ESP_PARTITION_TABLE_OFFSET;
    partition.type = ESP_PARTITION_TYPE_APP;
    esp_partition_get_sha256(&partition, sha_256);
    print_sha256(sha_256, "SHA-256 for bootloader: ");

    // get sha256 digest for running partition
    esp_partition_get_sha256(esp_ota_get_running_partition(), sha_256);
    print_sha256(sha_256, "SHA-256 for current firmware: ");
}

void App_Com_OTA_Init(void)
{

    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);
    get_sha256_of_partitions();

    // Á´½Ówifi
    Dri_WIFI_Init();

    // ÅäÖÃota²ÎÊý
    esp_http_client_config_t config = {
        .url = "http://192.168.16.112:8080/Hello.bin",
        .crt_bundle_attach = esp_crt_bundle_attach,
        .event_handler = NULL,
        .keep_alive_enable = true,
    };

    esp_https_ota_config_t ota_config = {
        .http_config = &config,
    };

    esp_https_ota(&ota_config);
}