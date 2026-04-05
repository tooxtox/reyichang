// vs1053.h
#ifndef __VS1053_H
#define __VS1053_H

#include "spi.h"

#define VS1053_REG_MODE      0x00
#define VS1053_REG_STATUS    0x01
#define VS1053_REG_BASS      0x02
#define VS1053_REG_CLOCKF    0x03
#define VS1053_REG_DECODETIME 0x04
#define VS1053_REG_AUDATA    0x05

#define VS1053_MODE_SM_DIFF  0x0001
#define VS1053_MODE_SM_LAYER12 0x0002
#define VS1053_MODE_SM_RESET 0x0004
#define VS1053_MODE_SM_CANCEL 0x0008
#define VS1053_MODE_SM_EARSPEAKER_LO 0x0010
#define VS1053_MODE_SM_EARSPEAKER_HI 0x0020
#define VS1053_MODE_SM_LINE1  0x0040
#define VS1053_MODE_SM_CLK_RANGE 0x0080

void VS1053_Init(void);
void VS1053_WriteReg(uint8_t reg, uint16_t value);
uint16_t VS1053_ReadReg(uint8_t reg);
void VS1053_SendData(uint8_t *buf, uint16_t len);
uint8_t VS1053_CheckDREQ(void);
void VS1053_PlayMusic(uint8_t *data, uint32_t len);
void VS1053_StopPlay(void);

#endif