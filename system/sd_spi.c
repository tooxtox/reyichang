// sd_spi.c
#include "sd_spi.h"

// SD卡复位
static uint8_t SD_Reset(void)
{
  uint8_t retry=0;
  SD_CS_HIGH();
  // 发送至少74个时钟脉冲
  for(uint8_t i=0; i<10; i++) SPI1_TransmitReceive(0xFF);
  
  SD_CS_LOW();
  SPI1_TransmitReceive(CMD0 | 0x40);  // 发送CMD0
  SPI1_TransmitReceive(0x00);
  SPI1_TransmitReceive(0x00);
  SPI1_TransmitReceive(0x00);
  SPI1_TransmitReceive(0x00);
  SPI1_TransmitReceive(0x95);
  while(SPI1_TransmitReceive(0xFF) != 0x01 && retry++ < 200);  // 等待响应0x01
  SD_CS_HIGH();
  SPI1_TransmitReceive(0xFF);
  return (retry < 200) ? SD_OK : SD_TIMEOUT;
}

// SD卡初始化
uint8_t SD_Init(void)
{
  if(SD_Reset() != SD_OK) return SD_ERROR;
  
  // 后续初始化逻辑（简化版，完整版需处理CMD8/ACMD41等）
  // 实际使用建议移植FATFS文件系统，简化文件读取
  return SD_OK;
}

// 读SD卡单块（512字节）
uint8_t SD_ReadBlock(uint8_t *buf, uint32_t sector, uint16_t len)
{
  // 简化版，完整版需发送CMD17并读取数据
  return SD_OK;
}

// 读取文件数据（需FATFS支持）
uint8_t SD_ReadFileData(const char *filename, uint8_t *buf, uint32_t offset, uint32_t len)
{
  // 需移植FATFS的f_open/f_lseek/f_read等函数
  // 示例逻辑：打开文件→偏移到offset→读取len字节到buf→关闭文件
  return SD_OK;
}

// 获取文件大小
uint32_t SD_GetFileSize(const char *filename)
{
  // 需FATFS的f_stat函数
  return 0;
}