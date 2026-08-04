/**
  * @file       drv_i2c_soft.c
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      基于 STM32F10x 标准外设库 GPIO 的软件 I2C 总线驱动。
  */

#include "drv_i2c_soft.h"
#include "stm32f10x.h"
#include "Delay.h"

/// @brief 输出 SCL 电平。
///
/// @param bitValue    目标 SCL 电平。
static void s_vI2cSoftWriteScl(uint8_t bitValue)
{
    GPIO_WriteBit(GPIOB, GPIO_Pin_10, (BitAction)bitValue);
    Delay_us(10);
}

/// @brief 输出 SDA 电平。
///
/// @param bitValue    目标 SDA 电平。
static void s_vI2cSoftWriteSda(uint8_t bitValue)
{
    GPIO_WriteBit(GPIOB, GPIO_Pin_11, (BitAction)bitValue);
    Delay_us(10);
}

/// @brief 读取 SDA 输入电平。
///
/// @retval 当前 SDA 电平。
static uint8_t s_ucI2cSoftReadSda(void)
{
    uint8_t ucBitValue;

    ucBitValue = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11);
    Delay_us(10);
    return ucBitValue;
}

/// @brief 初始化软件 I2C GPIO 引脚。
void DrvI2cSoft_Init(void)
{
    GPIO_InitTypeDef stGpioInit;

    /* 使能 GPIOB 时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    /* 配置 PB10(SCL) 和 PB11(SDA) 为开漏输出 */
    stGpioInit.GPIO_Mode = GPIO_Mode_Out_OD;
    stGpioInit.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
    stGpioInit.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &stGpioInit);

    /* 初始状态：总线空闲，SCL 和 SDA 均拉高 */
    GPIO_SetBits(GPIOB, GPIO_Pin_10 | GPIO_Pin_11);
}

/// @brief 产生 I2C 起始条件。
void DrvI2cSoft_Start(void)
{
    s_vI2cSoftWriteSda(1);
    s_vI2cSoftWriteScl(1);
    s_vI2cSoftWriteSda(0);   /* SCL 高电平期间 SDA 下降沿 */
    s_vI2cSoftWriteScl(0);
}

/// @brief 产生 I2C 停止条件。
void DrvI2cSoft_Stop(void)
{
    s_vI2cSoftWriteSda(0);
    s_vI2cSoftWriteScl(1);
    s_vI2cSoftWriteSda(1);   /* SCL 高电平期间 SDA 上升沿 */
}

/// @brief 通过软件 I2C 总线发送一个字节。
///
/// @param byte    待发送的数据字节。
void DrvI2cSoft_SendByte(uint8_t byte)
{
    uint8_t ucIndex;

    /* 从高位到低位依次发送 */
    for (ucIndex = 0; ucIndex < 8; ucIndex++)
    {
        s_vI2cSoftWriteSda(!!(byte & (0x80 >> ucIndex)));
        s_vI2cSoftWriteScl(1);  /* SCL 上升沿锁存数据 */
        s_vI2cSoftWriteScl(0);
    }
}

/// @brief 从软件 I2C 总线接收一个字节。
///
/// @retval 接收到的数据字节。
uint8_t DrvI2cSoft_ReceiveByte(void)
{
    uint8_t ucIndex;
    uint8_t ucByte = 0x00;

    /* 释放 SDA，由从机控制 */
    s_vI2cSoftWriteSda(1);
    for (ucIndex = 0; ucIndex < 8; ucIndex++)
    {
        s_vI2cSoftWriteScl(1);
        if (s_ucI2cSoftReadSda())
        {
            ucByte |= (0x80 >> ucIndex);  /* 从高位到低位组装 */
        }
        s_vI2cSoftWriteScl(0);
    }

    return ucByte;
}

/// @brief 发送应答/非应答位。
///
/// @param ackBit    应答位，0 表示 ACK，1 表示 NACK。
void DrvI2cSoft_SendAck(uint8_t ackBit)
{
    s_vI2cSoftWriteSda(ackBit);
    s_vI2cSoftWriteScl(1);
    s_vI2cSoftWriteScl(0);
}

/// @brief 接收应答/非应答位。
///
/// @retval 应答位，0 为 ACK，1 为 NACK。
uint8_t DrvI2cSoft_ReceiveAck(void)
{
    uint8_t ucAckBit;

    s_vI2cSoftWriteSda(1);
    s_vI2cSoftWriteScl(1);
    ucAckBit = s_ucI2cSoftReadSda();
    s_vI2cSoftWriteScl(0);

    return ucAckBit;
}