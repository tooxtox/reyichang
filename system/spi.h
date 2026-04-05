// spi.h 中只保留声明，删除函数定义
#ifndef __SPI_H
#define __SPI_H

#include "stm32f10x.h"

// 引脚定义（不变）
#define SPI1_CS_VS1053_PIN GPIO_Pin_4    // PA4
#define SPI1_CS_SD_PIN     GPIO_Pin_12   // PB12
#define VS1053_DCS_PIN     GPIO_Pin_0    // PB0
#define VS1053_RESET_PIN   GPIO_Pin_1    // PB1

// 引脚操作宏（不变）
#define VS1053_CS_LOW()    GPIO_ResetBits(GPIOA, SPI1_CS_VS1053_PIN)
#define VS1053_CS_HIGH()   GPIO_SetBits(GPIOA, SPI1_CS_VS1053_PIN)
#define VS1053_DCS_LOW()   GPIO_ResetBits(GPIOB, VS1053_DCS_PIN)
#define VS1053_DCS_HIGH()  GPIO_SetBits(GPIOB, VS1053_DCS_PIN)
#define VS1053_RST_LOW()   GPIO_ResetBits(GPIOB, VS1053_RESET_PIN)
#define VS1053_RST_HIGH()  GPIO_SetBits(GPIOB, VS1053_RESET_PIN)
#define SD_CS_LOW()        GPIO_ResetBits(GPIOB, SPI1_CS_SD_PIN)
#define SD_CS_HIGH()       GPIO_SetBits(GPIOB, SPI1_CS_SD_PIN)

// 函数声明（修改Delay_ms为extern）
void SPI1_InitConfig(void);
uint8_t SPI1_TransmitReceive(uint8_t data);
extern void Delay_ms(uint32_t ms);  // 声明为外部函数，实际定义在delay.c中

#endif