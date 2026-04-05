// sd_spi.h
#ifndef __SD_SPI_H
#define __SD_SPI_H

#include "spi.h"

#define SD_OK         0
#define SD_ERROR      1
#define SD_TIMEOUT    2

// SD卡命令
#define CMD0   0x00  // 复位
#define CMD8   0x08  // 检查电压
#define CMD17  0x11  // 读单块
#define CMD55  0x37  // 前缀命令
#define ACMD41 0x29  // 初始化

uint8_t SD_Init(void);
uint8_t SD_ReadBlock(uint8_t *buf, uint32_t sector, uint16_t len);
uint32_t SD_GetFileSize(const char *filename);  // 简化版：需移植FATFS（见备注）
uint8_t SD_ReadFileData(const char *filename, uint8_t *buf, uint32_t offset, uint32_t len);

#endif