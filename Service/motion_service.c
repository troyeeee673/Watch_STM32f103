/**
  * @file       motion_service.c
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      MPU6050 姿态角解算服务。
  */

#include "motion_service.h"
#include "drv_mpu6050.h"
#include "project_config.h"
#include "Delay.h"
#include <math.h>

/// @brief 当前融合后的姿态角。
static MotionAngle s_stAngle;

/// @brief 初始化姿态服务。
void MotionService_Init(void)
{
    DrvMpu6050_Init();
    s_stAngle.roll = 0.0f;
    s_stAngle.pitch = 0.0f;
    s_stAngle.yaw = 0.0f;
}

/// @brief 从 MPU6050 原始数据更新融合姿态角。
void MotionService_Update(void)
{
    DrvMpu6050RawData stRaw;
    float fRollAcc;
    float fPitchAcc;
    float fRollGyro;
    float fPitchGyro;
    float fYawGyro;

    Delay_ms(5);
    DrvMpu6050_ReadRaw(&stRaw);

    /* 陀螺仪积分：角度 += 角速度 × 采样周期 */
    fRollGyro = s_stAngle.roll + (float)stRaw.gyroX * MOTION_DELTA_T;
    fPitchGyro = s_stAngle.pitch + (float)stRaw.gyroY * MOTION_DELTA_T;
    fYawGyro = s_stAngle.yaw + (float)stRaw.gyroZ * MOTION_DELTA_T;

    /* 加速度计反算倾角 */
    fPitchAcc = atan2((-1) * stRaw.accX, stRaw.accZ) * 180.0f / MOTION_PI;
    fRollAcc = atan2(stRaw.accY, stRaw.accZ) * 180.0f / MOTION_PI;

    /* 互补滤波：陀螺仪高频 + 加速度计低频 */
    s_stAngle.roll  = MOTION_FILTER_A * fRollGyro  + (1.0f - MOTION_FILTER_A) * fRollAcc;
    s_stAngle.pitch = MOTION_FILTER_A * fPitchGyro + (1.0f - MOTION_FILTER_A) * fPitchAcc;
    s_stAngle.yaw   = MOTION_FILTER_A * fYawGyro;  /* 偏航角仅靠陀螺仪积分 */
}

/// @brief 获取当前融合姿态角。
///
/// @retval 当前横滚角、俯仰角和偏航角。
MotionAngle MotionService_GetAngle(void)
{
    return s_stAngle;
}