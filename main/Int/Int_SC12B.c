#include "Int_SC12B.h"

// 用于判断按键是否按下的标志位
uint8_t sc12b_key_flag = 0;
void sc12b_isr_handler(void *gpio_pin);
// 写入寄存器方法
static void Int_SC12B_WriteRegister(uint8_t reg_addr, uint8_t data)
{
    // 保存写入寄存器的地址,与写入的数据
    uint8_t write_buf[2] = {reg_addr, data};
    // 1.I2C的编号 2.从机地址 3.写入的数据 4.写入数据多少字节 5.超时的时间
    i2c_master_write_to_device(I2C_NUM_0, SC12B_ADDR, write_buf, sizeof(write_buf), 1000);
}

// 读取寄存器的方法
static uint16_t Int_SC12B_ReadRegister(uint8_t reg_addr)
{
    uint8_t data = 0;
    i2c_master_write_read_device(I2C_NUM_0, SC12B_ADDR, &reg_addr, 1, &data, 1, 1000);
    return data;
}

// 1.I2C初始化方法
void Int_SC12B_Init(void)
{
    // 1.ESP32C3片上驱动I2C初始化
    i2c_config_t i2c_conf = {
        .mode = I2C_MODE_MASTER,    // I2C模式,此模式为主模式
        .sda_io_num = SC12B_SDA,    // 配置I2C的数据线引脚
        .scl_io_num = SC12B_SCL,    // 配置I2C的主设备的时钟线
        .sda_pullup_en = true,      // I2C设置引脚SDA需要加上上拉
        .scl_pullup_en = true,      // I2C设置引脚SCL需要加上上拉
        .master.clk_speed = 100000, // 标准传输速度100KB、快速400000KB
    };

    // 2.配置I2C参数
    // 1.第一个参数,使用单片哪一个I2C片内外设
    i2c_param_config(I2C_NUM_0, &i2c_conf);

    // 3.使能I2C片内外设
    // 1.激活哪一个I2C  2.当前ESP32设置为主模式 3.对于从设备而言不需要接受、发送缓冲区 4.I2C中断配置,主机模式默认配置0
    i2c_driver_install(I2C_NUM_0, i2c_conf.mode, 0, 0, 0);

    // 4.灵敏度的设置:降低灵敏度因为收到语音模块的印象
    Int_SC12B_WriteRegister(0x00, 0x25);
    Int_SC12B_WriteRegister(0x01, 0x25);

    // 5.配置ESP32的中断,通过ESP32的引脚(中断)判断按键是否按下
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_POSEDGE,   // 中断的检测触发的信号类型:由于SC12B,有按键时输出高电平， 无按键时输出低电平
        .pin_bit_mask = (1 << SC12B_INT), // 引脚触发
        .mode = GPIO_MODE_INPUT,          // 输入
        .pull_down_en = true,             // 需要下拉
        .pull_up_en = false,              // 不需要上拉
    };
    gpio_config(&io_conf);
    // 5.1开启中断使能
    // 在ESP32中，gpio_install_isr_service()方法的核心作用是安装GPIO中断服务（ISR），为每个GPIO引脚提供独立的中断处理能力
    gpio_install_isr_service(0);

    // 5.2添加中断服务程序
    // 3.第三个参数,注入中断服务程序的
    gpio_isr_handler_add(SC12B_INT, sc12b_isr_handler, (void *)SC12B_INT);
}
// 2.判断用户按下按键编码
Touch_Key Int_SC12B_GetKeyNum(void)
{
    // 判断按下按键的编号
    Touch_Key keyNumber = KEY_NO;
    if (sc12b_key_flag)
    {
        // 读取存储按键是否按下寄存器的户数
        uint16_t value = (Int_SC12B_ReadRegister(0x08) << 8 | Int_SC12B_ReadRegister(0x09));
        // 文心提示:由于硬件连接给的原理图不对,需要同学确认实际连线情况,主次判断！
        switch (value)
        {
        case 0x8000:
            keyNumber = KEY_0;
            break;
        case 0x4000:
            keyNumber = KEY_1;
            break;
        case 0x2000:
            keyNumber = KEY_2;
            break;
        case 0x1000:
            keyNumber = KEY_3;
            break;
        case 0x0800:
            keyNumber = KEY_7;
            break;
        case 0x0400:
            keyNumber = KEY_5;
            break;
        case 0x0200:
            keyNumber = KEY_6;
            break;
        case 0x0100:
            keyNumber = KEY_4;
            break;
        case 0x0080:
            keyNumber = KEY_M;
            break;
        case 0x0040:
            keyNumber = KEY_8;
            break;
        case 0x0020:
            keyNumber = KEY_9;
            break;
        case 0x0010:
            keyNumber = KEY_SHARP;
            break;
        default:
            break;
        }
        sc12b_key_flag = 0;
    }

    return keyNumber;
}

// 3.ESP32中断服务程序
void sc12b_isr_handler(void *gpio_pin)
{
    // 1.中断标志位ESP32已经清除
    // 2.中断内调试程序,esp_rom_printf否则有可能有问题
    sc12b_key_flag = 1;
}