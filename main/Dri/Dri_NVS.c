#include "Dri_NVS.h"
nvs_handle_t my_handle;
// 1.初始化NVS
void Dri_NVS_Init(void)
{
    // 1.初始化FLASH:底层C++实现的初始化
    esp_err_t err = nvs_flash_init();
    // 初始化的判断,判断NVS的FLASH内存不够、或者flash操作有新的语法,此版本不能使用此方法
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        // flash擦除数据
        nvs_flash_erase();
        // 重新初始化
        nvs_flash_init();
    }

    // 2.打开一个NVS命名空间并返回操作句柄，以便后续进行数据的读写操作！本质即为申请操作的内存空间
    err = nvs_open("test", NVS_READWRITE, &my_handle);
    if (err == ESP_OK)
    {
        printf("NVS_CREATE\r\n");
    }
    else
    {
        printf("NVS_FAILE\r\n");
    }
}

/**添加用户的方法**/
esp_err_t Dri_NVS_WriteStr(char *key, char *value)
{

    return nvs_set_str(my_handle, key, value);
}
esp_err_t Dri_NVS_WriteU8(char *key, uint8_t value)
{
    return nvs_set_u8(my_handle, key, value);
}

/**查询用户信息方法**/
/**
   第三个参数是char* out_value（指向字符数组的指针），但数组的大小必须通过额外参数（size_t* length）传递。
   NVS通过length参数获取缓冲区大小，确保写入时不会越界。
   第三个参数务必传递的是数组形式,不能传递指针,需要指明接受缓冲区的大小
 **/
esp_err_t Dri_NVS_ReadStr(char *key, char *value, size_t *length)
{
    if (nvs_find_key(my_handle, key, NULL) == ESP_OK)
    {

        return nvs_get_str(my_handle, key, value, length);
    }
    else
    {
        return ESP_FAIL;
    }
}
esp_err_t Dri_NVS_ReadU8(char *key, uint8_t *buffers)
{
    return nvs_get_u8(my_handle, key, buffers);
}

/**删除账户***/
esp_err_t Dri_NVS_DelKey(char *key)
{
    return nvs_erase_key(my_handle, key);
}
esp_err_t Dri_NVS_DelAllKey(void)
{
    return nvs_erase_all(my_handle);
}

/**查询用户信息通过key方式***/
esp_err_t Dri_NVS_IsKeyExit(char *key)
{

    return nvs_find_key(my_handle, key, NULL);
}