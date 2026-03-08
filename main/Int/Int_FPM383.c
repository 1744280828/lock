#include "Int_FPM383.h"
// 接受缓冲区的大小
static const int RX_BUF_SIZE = 1024;
// 判断手指是否按下
uint8_t fig_touch_flag = 0;
// 接受FPM383回复的应答数据
uint8_t FPM383_Receive_Buffers[100] = {1};

// FPM383对应的中断服务程序,用于判断是否按下手指
static void FPM383_isr_handler(void *params)
{
    fig_touch_flag = 1;
    // 需要切记,使用这个打印需要+\r\n
    esp_rom_printf("fig touch down\r\n");

   
}

// 串口发送数据
static Com_Status Int_FPM383_SendData(uint8_t cmdArr[], uint16_t sizes)
{
    // 返回的发送数据的长度
    int res = uart_write_bytes(UART_NUM_1, cmdArr, sizes);
    if (res == sizes)
    {
        return Com_OK;
    }
    else
    {
        return Com_ERROR;
    }
}

// 串口接受数据
static Com_Status Int_FPM383_ReceiveData(uint32_t length, TickType_t wait)
{
    memset(FPM383_Receive_Buffers, 0, sizeof(FPM383_Receive_Buffers));
    int res = uart_read_bytes(UART_NUM_1, FPM383_Receive_Buffers, length, wait);
    if (res == length)
    {
        return Com_OK;
    }
    else
    {
        return Com_ERROR;
    }
}

// 计算校验和
static void Int_FPM383_CheckSum(uint8_t arr[], uint16_t sizes)
{
    // 校验和是包标识到校验和之和(不包含校验和)
    uint16_t checkSum = 0;
    for (uint16_t i = 6; i < sizes - 2; i++)
    {
        checkSum += arr[i];
    }
    arr[sizes - 2] = (checkSum >> 8);
    arr[sizes - 1] = checkSum;
}

// FPM383初始化方法
void Int_FPM383_Init(void)
{
    printf("init\r\n");
    // 1.串口的相关配置
    const uart_config_t uart_config = {
        .baud_rate = 57600,                    // 串口的波特率
        .data_bits = UART_DATA_8_BITS,         // 数据位八位
        .parity = UART_PARITY_DISABLE,         // 不需要校验位
        .stop_bits = UART_STOP_BITS_1,         // 停止位一位
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE, // 硬件流控制不使用
        .source_clk = UART_SCLK_DEFAULT,       // 使用默认的时钟源(内部的高速晶振:40MHZ)
    };

    // 2.配置串口相关参数
    uart_param_config(UART_NUM_1, &uart_config);

    // 3.设置串口的收发引脚,后面参数表示当前串口不使用硬件流
    uart_set_pin(UART_NUM_1, FPM383_TX_PIN, FPM383_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    // 4.ESP32的串口驱动使能
    // 1.串口的端口号 2.接受缓冲区的大小 3.发送缓冲区大小为零,表示直接硬件发送 4.不需要事件队列 5.句柄 6.中断配置,默认零(中断优先级、触发的方式ESP32都配置完毕)
    uart_driver_install(UART_NUM_1, RX_BUF_SIZE * 2, 0, 0, NULL, 0);

    /*********************五、设置GPIO10引脚的中断******************************************************/
    // 5.配置ESP32对应的与FPM383引脚的中断
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_POSEDGE,          // 上升
        .pin_bit_mask = (1 << FPM383_TOUCH_PIN), // 引脚触发
        .mode = GPIO_MODE_INPUT,                 // 输入
        .pull_down_en = 1,                       // 需要下拉
        .pull_up_en = 0,                         // 不需要上拉
    };
    gpio_config(&io_conf);
    // 5.1开启中断使能
    // 在ESP32中，gpio_install_isr_service()方法的核心作用是安装GPIO中断服务（ISR），为每个GPIO引脚提供独立的中断处理能力
    gpio_install_isr_service(0);

    // 5.2添加中断服务程序
    // 3.第三个参数,注入中断服务程序的
    gpio_isr_handler_add(FPM383_TOUCH_PIN, FPM383_isr_handler, (void *)FPM383_TOUCH_PIN);

    // 6.FPM383手册建议进入睡眠模式以后再开启中断
    gpio_intr_disable(FPM383_TOUCH_PIN);

    // 7.进入睡眠模式
    Int_FPM383_EnterSleep();
}

// 进入睡眠模式
void Int_FPM383_EnterSleep(void)
{
    // 1.准备进入睡眠模式命令
    uint8_t cmdArr[12] = {
        0xEF, 0x01,             // 包头
        0xff, 0xff, 0xff, 0xff, // 设备地址
        0x01,                   // 包标识,表示命令
        0x00, 0x03,             // 包长度
        0x33,                   // 指令码
        0x00, 0x37              // 校验和
    };

    // 坑:进入睡眠命令需要发送多次
    do
    {
        // 2.发送睡眠命令
        Int_FPM383_SendData(cmdArr, sizeof(cmdArr));
        // 3.接受应答包
        Int_FPM383_ReceiveData(12, 1000);
    } while (FPM383_Receive_Buffers[9] != 0x00);
    // 进入睡眠模式,且把中断开启!任意的指令的都可以唤醒!
    printf("enter sleep\r\n");
    gpio_intr_enable(FPM383_TOUCH_PIN);
}

// 获取当前设备的ID
void Int_FPM383_GetUniqID(void)
{
    // 1.获取设备ID的命令包
    uint8_t cmdArr[13] = {
        0xEF, 0x01,             // 包头
        0xff, 0xff, 0xff, 0xff, // 设备地址
        0x01,                   // 包标识,表示命令
        0x00, 0x04,             // 包长度
        0x34,                   // 指令码
        0x00,                   // 参数
        0x00, 0x39              // 校验和
    };

    // 2.发送命令
    Int_FPM383_SendData(cmdArr, 13);

    // 3.接受应答数据
    Int_FPM383_ReceiveData(44, 2000);

    if (FPM383_Receive_Buffers[9] == 0x00)
    {
        // 表示输出这个字符串的长度为32位,如果获取不到删除一下编译文件
        printf("device id =%.32s\r\n", &FPM383_Receive_Buffers[10]);
    }
    else
    {
        printf("fetch id faile\r\n");
    }
}

// 4.添加指纹方法
Com_Status Int_FPM383_AddFiger(uint16_t id)
{
    // 1.准备添加指纹命令数据包
    uint8_t cmdArr[17] = {
        0xEF, 0x01,             // 包头
        0xff, 0xff, 0xff, 0xff, // 设备地址
        0x01,                   // 包标识,表示命令
        0x00, 0x08,             // 包长度
        0x31,                   // 指令码
        '\0', '\0',             // ID号
        0x01,                   // 录入次数
        0x00, 0x33,             // 参数
        '\0', '\0'              // 校验和
    };

    // 获取最小ID
    uint16_t minID = Int_FPM383_GetMinID();
    cmdArr[10] = (minID >> 8);
    cmdArr[11] = minID;

    // 校验和
    Int_FPM383_CheckSum(cmdArr, 17);

    // 坑:注册命令前线取消命令,防止命令冲突
    Int_FPM383_CancelDir();
    Int_FPM383_CancelDir();
    Int_FPM383_CancelDir();
    Int_FPM383_CancelDir();

    // 发送注册指纹命令
    Int_FPM383_SendData(cmdArr, 17);

    // 判断注册成功获取失败
    do
    {
        // 只要前面有一个应答包不是0x00即为失败
        Int_FPM383_ReceiveData(14, 2000);
        if (FPM383_Receive_Buffers[9] != 0x00)
        {
            return Com_OK;
        }
    } while (FPM383_Receive_Buffers[10] != 0x06);

    if (FPM383_Receive_Buffers[9] == 0x00)
    {
        return Com_OK;
    }
    else
    {
        return Com_ERROR;
    }
}
// 5.获取当前索引表当中最小的ID
uint16_t Int_FPM383_GetMinID(void)
{
    // 1.准备获取索引表命令数据包
    uint8_t cmdArr[13] = {
        0xEF, 0x01,             // 包头
        0xff, 0xff, 0xff, 0xff, // 设备地址
        0x01,                   // 包标识,表示命令
        0x00, 0x04,             // 包长度
        0x1f,                   // 指令码
        0x00,                   // 页码
        '\0', '\0'              // 校验和
    };

    // 2.添加校验和
    Int_FPM383_CheckSum(cmdArr, 13);

    // 3.发送命令
    Int_FPM383_SendData(cmdArr, 13);

    // 4.接受应答包
    Int_FPM383_ReceiveData(44, 3000);

    // 应答成功在返回
    if (FPM383_Receive_Buffers[9] == 0x00)
    {
        // 获取最小ID
        for (uint8_t i = 0; i < 32; i++)
        {

            uint8_t indexByte = FPM383_Receive_Buffers[i + 10];

            for (uint8_t j = 0; j < 8; j++)
            {
                if (indexByte & 0x01)
                {

                    indexByte >>= 1;
                }
                else
                {

                    return 8 * i + j;
                }
            }
        }
    }

    // 默认返回0
    return 0;
}

// 6.取消指令
void Int_FPM383_CancelDir(void)
{
    // 准备取消指令
    uint8_t cmdArr[12] = {
        0xEF, 0x01,             // 包头
        0xff, 0xff, 0xff, 0xff, // 设备地址
        0x01,                   // 包标识,表示命令
        0x00, 0x03,             // 包长度
        0x30,                   // 指令码
        '\0', '\0'              // 校验和
    };
    Int_FPM383_CheckSum(cmdArr, 12);

    do
    {
        // 发送取消命令-多次取消
        Int_FPM383_SendData(cmdArr, 12);

        Int_FPM383_ReceiveData(12, 1000);
        /* code */
    } while (FPM383_Receive_Buffers[9] != 0x00);

    printf("cancel suc\r\n");
}

// 7.验证指纹
Com_Status Int_FPM383_AutoIdentify(void)
{

    // 验证指纹命令数据包
    uint8_t cmdArr[17] = {
        0xEF, 0x01,             // 包头
        0xff, 0xff, 0xff, 0xff, // 设备地址
        0x01,                   // 包标识,表示命令
        0x00, 0x08,             // 包长度
        0x32,                   // 指令码
        0x03,                   // 分数等级,即为验证等级
        0xff, 0xff,             // 与指纹库匹配
        0x00, 0x07,             // 参数
        '\0', '\0'};

    Int_FPM383_CheckSum(cmdArr, 17);

    // 发送命令
    Int_FPM383_SendData(cmdArr, 17);

    // 等待应答结果
    Int_FPM383_ReceiveData(17, 2000);

    if (FPM383_Receive_Buffers[9] == 0x00)
    {
        printf("ver id:%d\r\n", FPM383_Receive_Buffers[12]);
        return Com_OK;
    }
    else
    {
        return Com_ERROR;
    }
}

// 获取删除指纹的ID
int32_t Int_FPM383_GetDelFigerID(void)
{

    // 验证指纹命令数据包
    uint8_t cmdArr[17] = {
        0xEF, 0x01,             // 包头
        0xff, 0xff, 0xff, 0xff, // 设备地址
        0x01,                   // 包标识,表示命令
        0x00, 0x08,             // 包长度
        0x32,                   // 指令码
        0x03,                   // 分数等级,即为验证等级
        0xff, 0xff,             // 与指纹库匹配
        0x00, 0x07,             // 参数
        '\0', '\0'};

    Int_FPM383_CheckSum(cmdArr, 17);

    // 发送命令
    Int_FPM383_SendData(cmdArr, 17);

    // 等待应答结果
    Int_FPM383_ReceiveData(17, 2000);

    if (FPM383_Receive_Buffers[9] == 0x00)
    {
        return FPM383_Receive_Buffers[12];
    }
    else
    {
        return -1;
    }
}

// 删除某一个指纹
Com_Status Int_FPM383_DelFiger(uint16_t id)
{
    // 验证指纹命令数据包
    uint8_t cmdArr[16] = {
        0xEF, 0x01,             // 包头
        0xff, 0xff, 0xff, 0xff, // 设备地址
        0x01,                   // 包标识,表示命令
        0x00, 0x07,             // 包长度
        0x0c,                   // 指令码
        '\0', '\0',             // 删除指纹的ID
        0x00, 0x01,             // 删除指纹数量
        '\0', '\0'};

    // 删除指纹的ID
    cmdArr[10] = (id >> 8);
    cmdArr[11] = id;

    // 校验和
    Int_FPM383_CheckSum(cmdArr, 16);

    // 发送删除命令
    Int_FPM383_SendData(cmdArr, 16);

    // 接受应答
    Int_FPM383_ReceiveData(12, 2000);

    if (FPM383_Receive_Buffers[9] == 0x00)
    {
        printf("del id=%d\r\n",id);
        return Com_OK;
    }
    else
    {
        return Com_ERROR;
    }
}

// 删除全部指纹
Com_Status Int_FPM383_DelAllFiger(void)
{

    // 删除全部指纹
    uint8_t cmdArr[12] = {
        0xEF, 0x01,             // 包头
        0xff, 0xff, 0xff, 0xff, // 设备地址
        0x01,                   // 包标识,表示命令
        0x00, 0x03,             // 包长度
        0x0d,                   // 指令码
        0x00, 0x11,             // 校验和
    };

    Int_FPM383_SendData(cmdArr, 12);

    Int_FPM383_ReceiveData(12,2000);

    if (FPM383_Receive_Buffers[9] == 0x00)
    {
        printf("clear all figer\r\n");
        return Com_OK;
    }
    else
    {
        return Com_ERROR;
    }
}