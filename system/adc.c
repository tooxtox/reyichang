// adc.c
#include "adc.h"

void ADC_InitConfig(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;
  ADC_InitTypeDef ADC_InitStruct;
  
  // 使能时钟
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
  
  // PA0 模拟输入
  GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
  GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;
  GPIO_Init(GPIOA, &GPIO_InitStruct);
  
  // ADC1配置
  RCC_ADCCLKConfig(RCC_PCLK2_Div6);  // ADC时钟=72/6=12MHz
  ADC_InitStruct.ADC_Mode = ADC_Mode_Independent;
  ADC_InitStruct.ADC_ScanConvMode = DISABLE;
  ADC_InitStruct.ADC_ContinuousConvMode = ENABLE;
  ADC_InitStruct.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
  ADC_InitStruct.ADC_DataAlign = ADC_DataAlign_Right;
  ADC_InitStruct.ADC_NbrOfChannel = 1;
  ADC_Init(ADC1, &ADC_InitStruct);
  
  // 配置通道
  ADC_RegularChannelConfig(ADC1, LIGHT_ADC_CHANNEL, 1, ADC_SampleTime_239Cycles5);
  
  // 使能ADC并校准
  ADC_Cmd(ADC1, ENABLE);
  ADC_ResetCalibration(ADC1);
  while(ADC_GetResetCalibrationStatus(ADC1));
  ADC_StartCalibration(ADC1);
  while(ADC_GetCalibrationStatus(ADC1));
  
  // 启动ADC转换
  ADC_SoftwareStartConvCmd(ADC1, ENABLE);
}

uint16_t ADC_GetLightValue(void)
{
  while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC));  // 等待转换完成
  return ADC_GetConversionValue(ADC1);
}

uint8_t ADC_CheckNoLight(void)
{
  uint16_t light_val = ADC_GetLightValue();
  return (light_val < LIGHT_THRESHOLD) ? 1 : 0;
}