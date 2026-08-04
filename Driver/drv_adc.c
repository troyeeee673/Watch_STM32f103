/**
  * @file       drv_adc.c
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      基于 STM32F10x 标准外设库的 ADC1 单通道驱动。
  */

#include "drv_adc.h"
#include "stm32f10x.h"

/// @brief 初始化 ADC1 通道 0（PA0）。
void DrvAdc_Init(void)
{
    GPIO_InitTypeDef stGpioInit;
    ADC_InitTypeDef stAdcInit;

    /* 使能 ADC1 和 GPIOA 时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    /* ADC 时钟 6 分频（72MHz / 6 = 12MHz） */
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);

    /* 配置 PA0 为模拟输入 */
    stGpioInit.GPIO_Mode = GPIO_Mode_AIN;
    stGpioInit.GPIO_Pin = GPIO_Pin_0;
    stGpioInit.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &stGpioInit);

    /* 配置规则通道：ADC 通道 0，采样时间 55.5 周期 */
    ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);

    /* 配置 ADC 工作模式 */
    stAdcInit.ADC_Mode = ADC_Mode_Independent;              /* 独立模式 */
    stAdcInit.ADC_DataAlign = ADC_DataAlign_Right;          /* 数据右对齐 */
    stAdcInit.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;  /* 软件触发 */
    stAdcInit.ADC_ContinuousConvMode = DISABLE;             /* 单次转换 */
    stAdcInit.ADC_ScanConvMode = DISABLE;                   /* 非扫描模式 */
    stAdcInit.ADC_NbrOfChannel = 1;                         /* 转换通道数 */
    ADC_Init(ADC1, &stAdcInit);

    /* 使能 ADC1 */
    ADC_Cmd(ADC1, ENABLE);

    /* 校准 ADC */
    ADC_ResetCalibration(ADC1);
    while (ADC_GetResetCalibrationStatus(ADC1) == SET);
    ADC_StartCalibration(ADC1);
    while (ADC_GetCalibrationStatus(ADC1) == SET);
}

/// @brief 读取一次 ADC 原始值。
///
/// @retval ADC 转换结果，范围 0-4095。
uint16_t DrvAdc_ReadRaw(void)
{
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);
    while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
    return ADC_GetConversionValue(ADC1);
}