// vs1053.c
#include "vs1053.h"
#include "delay.h"  // 引入标准库的延时头文件，替换HAL_Delay

void VS1053_Init(void)
{
  // 硬件复位
  VS1053_RST_LOW();
  Delay_ms(100);  // 替换HAL_Delay(100)
  VS1053_RST_HIGH();
  Delay_ms(100);  // 替换HAL_Delay(100)

  // 软件复位
  VS1053_WriteReg(VS1053_REG_MODE, VS1053_MODE_SM_RESET);
  Delay_ms(100);  // 替换HAL_Delay(100)

  // 配置时钟（12.288MHz晶振，倍频到49.152MHz）
  VS1053_WriteReg(VS1053_REG_CLOCKF, 0x8000);
  // 配置音量（0x00FF最大，0x0000静音）
  VS1053_WriteReg(0x0B, 0x00FF);
  // 配置低音增强
  VS1053_WriteReg(VS1053_REG_BASS, 0x00FF);
}

// 写VS1053寄存器
void VS1053_WriteReg(uint8_t reg, uint16_t value)
{
  VS1053_DCS_HIGH();
  VS1053_CS_LOW();
  SPI1_TransmitReceive(0x02);  // 写寄存器命令
  SPI1_TransmitReceive(reg);   // 寄存器地址
  SPI1_TransmitReceive((value >> 8) & 0xFF);  // 高8位
  SPI1_TransmitReceive(value & 0xFF);         // 低8位
  VS1053_CS_HIGH();
  Delay_ms(1);  // 替换HAL_Delay(1)
}

// 读VS1053寄存器
uint16_t VS1053_ReadReg(uint8_t reg)
{
  uint16_t value;
  VS1053_DCS_HIGH();
  VS1053_CS_LOW();
  SPI1_TransmitReceive(0x03);  // 读寄存器命令
  SPI1_TransmitReceive(reg);   // 寄存器地址
  value = SPI1_TransmitReceive(0xFF) << 8;  // 高8位
  value |= SPI1_TransmitReceive(0xFF);      // 低8位
  VS1053_CS_HIGH();
  return value;
}

// 发送音频数据到VS1053
void VS1053_SendData(uint8_t *buf, uint16_t len)
{
  VS1053_CS_LOW();
  VS1053_DCS_LOW();
  for(uint16_t i=0; i<len; i++)
  {
    SPI1_TransmitReceive(buf[i]);
  }
  VS1053_DCS_HIGH();
  VS1053_CS_HIGH();
}

// 检查DREQ（数据请求）：1=可以发送数据
uint8_t VS1053_CheckDREQ(void)
{
  return (VS1053_ReadReg(VS1053_REG_STATUS) & 0x0008) ? 1 : 0;
}

// 播放音乐数据
void VS1053_PlayMusic(uint8_t *data, uint32_t len)
{
  uint32_t i=0;
  while(i < len)
  {
    if(VS1053_CheckDREQ())
    {
      uint16_t send_len = (len - i) > 32 ? 32 : (len - i);  // 每次发送32字节
      VS1053_SendData(&data[i], send_len);
      i += send_len;
    }
  }
}

// 停止播放
void VS1053_StopPlay(void)
{
  VS1053_WriteReg(VS1053_REG_MODE, VS1053_MODE_SM_RESET);
}