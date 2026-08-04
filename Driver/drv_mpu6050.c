/**
  * @file       drv_mpu6050.c
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      基于软件 I2C 的 MPU6050 寄存器驱动。
  */

#include "drv_mpu6050.h"
#include "drv_i2c_soft.h"
#include "MPU6050_Reg.h"

#define MPU6050_ADDRESS                                0xD0  /* MPU6050 7 位地址左移一位后的写地址 */

/// @brief 写一个 MPU6050 寄存器。
///
/// @param regAddress    寄存器地址。
/// @param data          寄存器数据。
void DrvMpu6050_WriteReg(uint8_t regAddress, uint8_t data)
{
    DrvI2cSoft_Start();
    DrvI2cSoft_SendByte(MPU6050_ADDRESS);       /* 发送设备地址 + 写标志 */
    DrvI2cSoft_ReceiveAck();
    DrvI2cSoft_SendByte(regAddress);            /* 发送寄存器地址 */
    DrvI2cSoft_ReceiveAck();
    DrvI2cSoft_SendByte(data);                  /* 发送数据 */
    DrvI2cSoft_ReceiveAck();
    DrvI2cSoft_Stop();
}

/// @brief 读一个 MPU6050 寄存器。
///
/// @param regAddress    寄存器地址。
///
/// @retval 寄存器数据。
uint8_t DrvMpu6050_ReadReg(uint8_t regAddress)
{
    uint8_t ucData;

    /* 先写寄存器地址 */
    DrvI2cSoft_Start();
    DrvI2cSoft_SendByte(MPU6050_ADDRESS);
    DrvI2cSoft_ReceiveAck();
    DrvI2cSoft_SendByte(regAddress);
    DrvI2cSoft_ReceiveAck();

    /* 重复起始，切换为读操作 */
    DrvI2cSoft_Start();
    DrvI2cSoft_SendByte(MPU6050_ADDRESS | 0x01);  /* 发送设备地址 + 读标志 */
    DrvI2cSoft_ReceiveAck();
    ucData = DrvI2cSoft_ReceiveByte();
    DrvI2cSoft_SendAck(1);                        /* 发送 NACK，结束读取 */
    DrvI2cSoft_Stop();

    return ucData;
}

/// @brief 初始化 MPU6050。
void DrvMpu6050_Init(void)
{
    DrvI2cSoft_Init();

    /* 解除睡眠模式，选择 PLL X 轴为时钟源 */
    DrvMpu6050_WriteReg(MPU6050_PWR_MGMT_1, 0x01);
    /* 使能所有轴 */
    DrvMpu6050_WriteReg(MPU6050_PWR_MGMT_2, 0x00);
    /* 采样率分频：1kHz / (1 + 4) = 200Hz */
    DrvMpu6050_WriteReg(MPU6050_SMPLRT_DIV, 0x04);
    /* 低通滤波：5Hz */
    DrvMpu6050_WriteReg(MPU6050_CONFIG, 0x06);
    /* 陀螺仪量程：±2000°/s */
    DrvMpu6050_WriteReg(MPU6050_GYRO_CONFIG, 0x18);
    /* 加速度计量程：±16g */
    DrvMpu6050_WriteReg(MPU6050_ACCEL_CONFIG, 0x18);
}

/// @brief 读取 MPU6050 WHO_AM_I 寄存器。
///
/// @retval 设备 ID。
uint8_t DrvMpu6050_GetId(void)
{
    return DrvMpu6050_ReadReg(MPU6050_WHO_AM_I);
}

/// @brief 读取原始加速度计和陀螺仪数据。
///
/// @param data    输出原始数据指针。
void DrvMpu6050_ReadRaw(DrvMpu6050RawData *data)
{
    uint8_t ucDataH;
    uint8_t ucDataL;

    /* 读取三轴加速度计数据 */
    ucDataH = DrvMpu6050_ReadReg(MPU6050_ACCEL_XOUT_H);
    ucDataL = DrvMpu6050_ReadReg(MPU6050_ACCEL_XOUT_L);
    data->accX = (ucDataH << 8) | ucDataL;

    ucDataH = DrvMpu6050_ReadReg(MPU6050_ACCEL_YOUT_H);
    ucDataL = DrvMpu6050_ReadReg(MPU6050_ACCEL_YOUT_L);
    data->accY = (ucDataH << 8) | ucDataL;

    ucDataH = DrvMpu6050_ReadReg(MPU6050_ACCEL_ZOUT_H);
    ucDataL = DrvMpu6050_ReadReg(MPU6050_ACCEL_ZOUT_L);
    data->accZ = (ucDataH << 8) | ucDataL;

    /* 读取三轴陀螺仪数据 */
    ucDataH = DrvMpu6050_ReadReg(MPU6050_GYRO_XOUT_H);
    ucDataL = DrvMpu6050_ReadReg(MPU6050_GYRO_XOUT_L);
    data->gyroX = (ucDataH << 8) | ucDataL;

    ucDataH = DrvMpu6050_ReadReg(MPU6050_GYRO_YOUT_H);
    ucDataL = DrvMpu6050_ReadReg(MPU6050_GYRO_YOUT_L);
    data->gyroY = (ucDataH << 8) | ucDataL;

    ucDataH = DrvMpu6050_ReadReg(MPU6050_GYRO_ZOUT_H);
    ucDataL = DrvMpu6050_ReadReg(MPU6050_GYRO_ZOUT_L);
    data->gyroZ = (ucDataH << 8) | ucDataL;
}