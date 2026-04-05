// adc.h
#ifndef __ADC_H
#define __ADC_H

#include "stm32f10x.h"

#define LIGHT_ADC_CHANNEL ADC_Channel_0  // PA0
#define LIGHT_THRESHOLD 500              // 无光阈值（0-4095）

void ADC_InitConfig(void);
uint16_t ADC_GetLightValue(void);
uint8_t ADC_CheckNoLight(void);  // 1=无光，0=有光

#endif