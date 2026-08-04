/**
  * @file       motion_service.h
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      MPU6050 姿态角解算服务。
  */

#ifndef _MOTION_SERVICE_H_
#define _MOTION_SERVICE_H_

/// @brief 融合后的姿态角结构体。
typedef struct
{
    float roll;    /* 横滚角（°） */
    float pitch;   /* 俯仰角（°） */
    float yaw;     /* 偏航角（°） */
} MotionAngle;

void MotionService_Init(void);
void MotionService_Update(void);
MotionAngle MotionService_GetAngle(void);

#endif