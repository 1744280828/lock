#include "App_IO.h"

// 存储用户按键信息数组
uint8_t first_Buffers[20];
uint8_t second_Buffers[20];

extern TaskHandle_t figer_Handler;

extern uint8_t fig_touch_flag;

extern TaskHandle_t fingerprint_Task_Handler;
extern uint8_t touch_flag;
// 清除保存按键信息数组的方法
static void App_IO_ResetBuffer(void)
{

    memset(first_Buffers, 0, strlen((char *)first_Buffers));
    memset(second_Buffers, 0, strlen((char *)second_Buffers));
}

// 1.删除管理员、添加普通用户、删除普通用户都需要管理身份的验证
static Com_Status App_IO_CheckAdmin(void)
{
    // 管理员存在提示输入密码
    sayInputAdminPassword();
    Com_Status status = App_IO_TouchKeys(first_Buffers);
    // 判断输入管理员密码合法性
    switch (status)
    {
    case Com_ERROR:
        // 非法操作
        sayIllegalOperation();
        App_IO_ResetBuffer();
        return Com_ERROR;
    case Com_OK:
        size_t length = 20;
        esp_err_t err = Dri_NVS_ReadStr(ADMIN, (char *)second_Buffers, &length);
        if (err == ESP_OK)
        {
            if (strcmp((char *)first_Buffers, (char *)second_Buffers) == 0)
            {
                sayVerifySucc();
                App_IO_ResetBuffer();
                return Com_OK;
            }
            else
            {
                sayVerifyFail();
                App_IO_ResetBuffer();
                return Com_ERROR;
            }
        }
        else
        {
            App_IO_ResetBuffer();
            return Com_ERROR;
        }
        break;

    case Com_TIMEOUT:
        sayRetry();
        App_IO_ResetBuffer();
        return Com_ERROR;

    default:
        break;
    }
    App_IO_ResetBuffer();
    return Com_ERROR;
}

// 添加管理员方法
static void App_IO_AddAdmin(void)
{
    // 1.先判断管理员是否存在
    esp_err_t err = Dri_NVS_IsKeyExit(ADMIN);
    // 2.管理员已经存在
    if (err == ESP_OK)
    {
        // 如果管理员已经存在了,提示管理员已满
        sayAdminFull();
        return;
    }
    else
    {
        // 1. 管理员不存在,请添加管理员
        //  语音提示:请添加管理密码
        sayWithoutInt();
        sayAddAdmin();
        sayWithoutInt();
        sayInputAdminPassword();
        // 2.添加管理员密码,一连串数字,务必大于2位置
        Com_Status status = App_IO_TouchKeys(first_Buffers);
        switch (status)
        {
        case Com_ERROR:
            // 输入管理员密码,当前输入M非法操作
            sayIllegalOperation();
            break;
        case Com_OK:
            // 第一次管理员密码正确,接下来判断第二次
            sayInputAdminPasswordAgain();
            status = App_IO_TouchKeys(second_Buffers);
            switch (status)
            {
            case Com_ERROR:
                sayIllegalOperation();
                break;
            case Com_OK:
                // 第二次输出成功,需要判断两个密码是否一致
                // 一致
                if (strcmp((char *)first_Buffers, (char *)second_Buffers) == 0)
                {
                    // 添加成功
                    Dri_NVS_WriteStr(ADMIN, (char *)first_Buffers);
                    // 语音提示
                    sayAddSucc();
                }
                else
                {
                    // 不一致
                    sayAddFail();
                }
                break;
            case Com_TIMEOUT:
                sayRetry();
                break;

            default:
                break;
            }

            break;
        case Com_TIMEOUT:
            sayRetry();
            break;
        default:
            break;
        }
    }
    // 清除数据
    App_IO_ResetBuffer();
}

// 删除管理员方案
static void App_IO_DelAdmin(void)
{
    // 1.先判断管理员是否存在
    if (Dri_NVS_IsKeyExit(ADMIN) != ESP_OK)
    {
        // 管理员不存在操作无效
        sayInvalid();
        return;
    }
    else
    {
        Com_Status status = App_IO_CheckAdmin();
        // 校验成功-删除管理员
        if (status == Com_OK)
        {
            esp_err_t err = Dri_NVS_DelKey(ADMIN);
            if (err == ESP_OK)
            {
                sayDelAdmin();
            }
            else
            {
                sayDelFail();
            }
        }
        else
        {
            sayFail();
        }
    }
}

// 添加普通用户
static void App_IO_AddUser()
{
    // 1.先判断管理员是否存在
    if (Dri_NVS_IsKeyExit(ADMIN) != ESP_OK)
    {
        sayInvalid();
        return;
    }
    else
    {
        // 管理员存在-校验用户输入管理员账户是否正确
        sayWithoutInt();
        sayAddUser();
        sayWithoutInt();
        sayInputAdminPassword();
        // 校验管理员是否正确
        Com_Status status = App_IO_CheckAdmin();
        if (status == Com_OK)
        {
            // 管理员密码校验成功-提示用户输入密码
            sayInputUserPassword();
            status = App_IO_TouchKeys(first_Buffers);

            // 需要判断用户密码是否存在
            esp_err_t err = Dri_NVS_IsKeyExit((char *)first_Buffers);
            if (err == ESP_OK)
            {
                // 当前普通用户的密码已经存在
                sayAddFail();
                return;
            }
            else
            {

                // 第一次输入普通用于密码信息
                switch (status)
                {
                case Com_ERROR:
                    sayIllegalOperation();
                    App_IO_ResetBuffer();
                    break;
                case Com_OK:
                    // 第二次输入信息判断
                    sayInputUserPasswordAgain();
                    status = App_IO_TouchKeys(second_Buffers);
                    switch (status)
                    {
                    case Com_ERROR:
                        sayIllegalOperation();
                        App_IO_ResetBuffer();
                        break;
                    case Com_OK:
                        // 两次比较结果
                        if (strcmp((char *)first_Buffers, (char *)second_Buffers) == 0)
                        {
                            esp_err_t err = Dri_NVS_WriteU8((char *)first_Buffers, 0);
                            if (err == ESP_OK)
                            {
                                sayAddSucc();
                            }
                            else
                            {
                                sayAddFail();
                            }
                            App_IO_ResetBuffer();
                        }
                        break;

                    default:
                        break;
                    }

                    break;
                default:
                    break;
                }
            }
        }
        else
        {
            // 校验失败
            sayFail();
        }
    }
}

// 删除普通用户
static void App_IO_DelUser(void)
{
    // 1.先判断管理员是否存在
    if (Dri_NVS_IsKeyExit(ADMIN) != ESP_OK)
    {
        sayInvalid();
        return;
    }
    else
    {
        // 管理员存在,让管理员输入密码
        sayWithoutInt();
        sayDelUser();
        sayWithoutInt();
        sayInputAdminPassword();
        Com_Status status = App_IO_CheckAdmin();
        // 校验管理员结果
        if (status == Com_OK)
        {
            // 管理员教程成功,提示请输入密码
            sayInputUserPassword();
            Com_Status status = App_IO_TouchKeys(first_Buffers);
            switch (status)
            {
            case Com_ERROR:
                sayIllegalOperation();
                App_IO_ResetBuffer();
                break;
            case Com_OK:
                sayInputUserPasswordAgain();
                status = App_IO_TouchKeys(second_Buffers);
                switch (status)
                {
                case Com_ERROR:
                    sayIllegalOperation();
                    App_IO_ResetBuffer();
                    break;
                case Com_OK:
                    if (strcmp((char *)first_Buffers, (char *)second_Buffers) == 0)
                    {
                        esp_err_t err = Dri_NVS_DelKey((char *)first_Buffers);
                        if (err == ESP_OK)
                        {
                            sayDelSucc();
                        }
                        else
                        {
                            sayDelFail();
                        }
                        App_IO_ResetBuffer();
                    }
                    break;
                default:
                    break;
                }
                break;
            default:
                break;
            }
        }
        else
        {
            sayFail();
        }
    }
}

static void App_IO_OpenLock(uint8_t keysInfos[])
{
    // 1.判断当前密码是否存在
    esp_err_t err = Dri_NVS_IsKeyExit((char *)keysInfos);
    if (err == ESP_OK)
    {
        sayWithoutInt();
        sayWaterDrop();
        sayWithoutInt();
        sayDoorOpen();
        // 开门
        Int_BD6120_OpenLock();
    }
    else
    {

        sayVerifyFail();
    }
}

void App_IO_Init(void)
{
    // 1.初始化电机
    Int_BD6120_Init();
    // 2.初始化按键
    Int_SC12B_Init();
    // 3.初始化全色灯
    Int_WS2812_Init();
    // 4.初始化语音
    Int_WTN6170_Init();
    // 5.初始化FLASH
    Dri_NVS_Init();

    // 指纹模块的初始化
    Int_FPM383_Init();
}
/**
 * 2.按键情况的判断
 * ___如果连续的输入收集用户输入密码
 * ———如果按键按到#,表示输入密码动作结束
 * ———如果按下按键M,表示删除全部信息
 * ____还有一种可能用户长时间没有按下按键
 **/
Com_Status App_IO_TouchKeys(uint8_t KeysInfos[])
{
    // 持续判断按键是否按下
    // 1.存储判断用户是否超时
    uint8_t tick_count = 0;
    // 2.存储用户按键信息
    uint8_t index = 0;
    while (1)
    {
        // 3.判断用户是否按下
        Touch_Key keyNumber = Int_SC12B_GetKeyNum();
        // 4.先判断用户是超时按下按键,如果用户5s没有按下即为超时
        if (keyNumber == KEY_NO)
        {
            tick_count++;
            // 超出5s没有按下按键
            if (tick_count >= 100)
            {
                return Com_TIMEOUT;
            }
        }
        else
        {
            // 3.按下按键处理
            tick_count = 0;
            // 不同按键情况判断
            sayWaterDrop();                    // 当有按下按键情况水滴声音
            Int_WS2812_LedOffAll();            // 关闭全部的灯
            Int_WS2812_LedOn(keyNumber, blue); // 按下的按键的灯打开
            if (keyNumber == KEY_SHARP)
            {
                // 按下#表示结束
                return Com_OK;
            }
            if (keyNumber == KEY_M)
            {
                // 按下M按键清除全部数据
                return Com_ERROR;
            }
            // 输入其余连续输入存储的是字符的ASSIC数值
            //{'1','2','3'} {1,2,3}不等,因此全部转换为assic字符
            KeysInfos[index++] = keyNumber + 48;
        }

        vTaskDelay(50);
    }
}

/**3:根据按键不同情况,分情况处理**/
void App_IO_TouchKeyHandler(uint8_t KeysInfos[])
{
    // 1.获取用户输入信息长度
    uint8_t UserInputLength = strlen((char *)KeysInfos);

    // 2.判断用户输入信息的长度
    // 长度小于两位非法操作
    if (UserInputLength < 2)
    {
        // 4.语音提示-非法操作
        sayIllegalOperation();
    }
    else if (UserInputLength == 2)
    { // 处理指令
        if (KeysInfos[0] == '0' && KeysInfos[1] == '0')
        {
            // 添加管理员
            App_IO_AddAdmin();
        }
        else if (KeysInfos[0] == '0' && KeysInfos[1] == '1')
        {
            // 删除管理员
            App_IO_DelAdmin();
        }
        else if (KeysInfos[0] == '1' && KeysInfos[1] == '0')
        {
            // 添加普通用户
            App_IO_AddUser();
        }
        else if (KeysInfos[0] == '1' && KeysInfos[1] == '1')
        {
            // 删除普通用户
            App_IO_DelUser();
        }
        else if (KeysInfos[0] == '9' && KeysInfos[1] == '9')
        {
            // 删除全部用户
            sayDelAllUser();
            Dri_NVS_DelAllKey();
        }
        else if (KeysInfos[0] == '3' && KeysInfos[1] == '3')
        {
            App_Com_OTA_Init();
        }
        else if (KeysInfos[0] == '2' && KeysInfos[1] == '0')
        {
            // 添加指纹
            sayWithoutInt();
            sayAddUserFingerprint();
            sayWithoutInt();
            sayInputAdminPassword();
            // 验证管理员是否正确
            Com_Status status = App_IO_CheckAdmin();

            if (status == Com_OK)
            {
                // 通知指纹任务
                xTaskNotify(figer_Handler, (uint32_t)1, eSetValueWithOverwrite);
            }
            else
            {
                sayVerifyFail();
            }
        }
        else if (KeysInfos[0] == '2' && KeysInfos[1] == '1')
        {
            // 添加指纹
            sayWithoutInt();
            sayDelUserFingerprint();
            sayWithoutInt();
            sayInputAdminPassword();
            // 验证管理员是否正确
            Com_Status status = App_IO_CheckAdmin();

            if (status == Com_OK)
            {
                // 通知指纹任务
                xTaskNotify(figer_Handler, (uint32_t)2, eSetValueWithOverwrite);
            }
            else
            {
                sayVerifyFail();
            }
        }
        else if (KeysInfos[0] == '8' && KeysInfos[1] == '8')
        {
            // 删除全部指纹
            sayWithoutInt();
            sayDelUserFingerprint();
            Com_Status res = Int_FPM383_DelAllFiger();
            if (res == Com_OK)
            {
                sayWithoutInt();
                sayDelSucc();
            }
            else
            {
                sayWithoutInt();
                sayDelFail();
            }
        }
    }
    else
    {
        // 处理开锁问题
        App_IO_OpenLock(KeysInfos);
    }
}

// 初始指纹
void App_IO_FigerHandler(void)
{
    uint32_t val = 0;
    // 1.接受消息
    xTaskNotifyWait(UINT32_MAX, UINT32_MAX, &val, 0);

    // printf("%d\r\n",fig_touch_flag);
    // 关闭中断
    // 添加指纹、删除指纹
    if (val != 0)
    {
        // printf("+++++1111\r\n");
        gpio_intr_disable(FPM383_TOUCH_PIN);
        // 添加指纹
        if (val == 1)
        {
            // 请放置你的指纹
            sayWithoutInt();
            sayPlaceFinger();

            // 查询最小ID
            uint16_t id = Int_FPM383_GetMinID();
            // 添加指纹
            Com_Status res = Int_FPM383_AddFiger(id);

            if (res == Com_OK)
            {
                sayWithoutInt();
                sayFingerprintAddSucc();
            }
            else
            {
                sayWithoutInt();
                sayFingerprintAddFail();
            }
        }
        else if (val == 2)
        {
            // 请放置你的指纹
            sayWithoutInt();
            sayPlaceFinger();
            // 获取删除指纹ID
            int32_t id = Int_FPM383_GetDelFigerID();
            printf("DELDELid:%ld\r\n", id);
            // 删除指纹
            Com_Status res = Int_FPM383_DelFiger(id);
            if (res == Com_OK)
            {
                sayWithoutInt();
                sayDelUserFingerprint();
            }
            else
            {
                sayWithoutInt();
                sayDelFail();
            }
        }
        esp_restart();
    }
    else
    {
        // 指纹开锁
        // printf("-----2222\r\n");

        if (fig_touch_flag)
        {
            // 清零
            fig_touch_flag = 0;
            // 验证指纹
            Com_Status status = Int_FPM383_AutoIdentify();
            if (status == Com_OK)
            {
                sayWithoutInt();
                sayVerifySucc();
                sayWithoutInt();
                sayDoorOpen();
                Int_BD6120_OpenLock();
            }
            else
            {
                sayWithoutInt();
                sayVerifyFail();
            }
            // 重启ESP32让FPM383进入睡眠模式
            esp_restart();
        }
    }

    // 温馨提示:不管是添加还是删除多测试
}