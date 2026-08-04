/**
  * @file       drv_i2c_soft.h
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      基于 STM32F10x 标准外设库 GPIO 的软件 I2C 总线驱动。
  */

#ifndef _DRV_I2C_SOFT_H_
#define _DRV_I2C_SOFT_H_

#include <stdint.h>

void DrvI2cSoft_Init(void);
void DrvI2cSoft_Start(void);
void DrvI2cSoft_Stop(void);
void DrvI2cSoft_SendByte(uint8_t byte);
uint8_t DrvI2cSoft_ReceiveByte(void);
void DrvI2cSoft_SendAck(uint8_t ackBit);
uint8_t DrvI2cSoft_ReceiveAck(void);

#endif