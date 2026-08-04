/**
  * @file       project_config.h
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      项目级配置参数集中管理。
  */

#ifndef _PROJECT_CONFIG_H_
#define _PROJECT_CONFIG_H_

/* 布尔值定义 */
#define TRUE                                            1
#define FALSE                                           0

/* 按键设备配置 */
#define KEY_DEV_NUM                                     3       /* 按键设备数量 */
#define KEY_PREV                                        emKeyDevNum0  /* 上一项按键设备号 */
#define KEY_NEXT                                        emKeyDevNum1  /* 下一项按键设备号 */
#define KEY_OK                                          emKeyDevNum2  /* 确认按键设备号 */

/* LED 设备配置 */
#define LED_DEV_NUM                                     1       /* LED 设备数量 */
#define LED_BOARD                                       emLedDevNum0  /* 板载 LED 设备号 */

/* 输入服务配置 */
#define INPUT_SERVICE_SCAN_INTERVAL_MS                  20      /* 按键扫描间隔（ms） */
#define INPUT_SERVICE_LONG_PRESS_THRESHOLD_MS           1000    /* 长按判定阈值（ms） */

/* 电池服务配置 */
#define BATTERY_SAMPLE_COUNT                            3000    /* ADC 均值滤波采样次数 */
#define BATTERY_RAW_EMPTY                               3276    /* 电量 0% 对应 ADC 原始值 */
#define BATTERY_RAW_FULL                                4095    /* 电量 100% 对应 ADC 原始值 */
#define BATTERY_ADC_REFERENCE_VOLTAGE                   3.3f    /* ADC 参考电压（V） */
#define BATTERY_ADC_FULL_SCALE                          4095.0f /* ADC 满量程值（12 位） */

/* 姿态解算配置 */
#define MOTION_FILTER_A                                 0.9f    /* 互补滤波系数（陀螺仪权重） */
#define MOTION_DELTA_T                                  0.005f  /* 采样周期（s） */
#define MOTION_PI                                       3.1415927f  /* 圆周率 */

#endif