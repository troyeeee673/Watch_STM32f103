/**
  * @file       drv_mpu6050.h
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      基于软件 I2C 的 MPU6050 寄存器驱动。
  */

#ifndef _DRV_MPU6050_H_
#define _DRV_MPU6050_H_

#include <stdint.h>

/// @brief MPU6050 原始六轴数据结构体。
typedef struct
{
    int16_t accX;    /* X 轴加速度原始值 */
    int16_t accY;    /* Y 轴加速度原始值 */
    int16_t accZ;    /* Z 轴加速度原始值 */
    int16_t gyroX;   /* X 轴角速度原始值 */
    int16_t gyroY;   /* Y 轴角速度原始值 */
    int16_t gyroZ;   /* Z 轴角速度原始值 */
} DrvMpu6050RawData;

void DrvMpu6050_Init(void);
void DrvMpu6050_WriteReg(uint8_t regAddress, uint8_t data);
uint8_t DrvMpu6050_ReadReg(uint8_t regAddress);
uint8_t DrvMpu6050_GetId(void);
void DrvMpu6050_ReadRaw(DrvMpu6050RawData *data);

#endif