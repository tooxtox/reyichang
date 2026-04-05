#include "delay.h"

/**
  * @brief  初始化 SysTick
  * @param  无
  * @retval 无
  */
void Delay_Init(void)
{
    SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK);
}

/**
  * @brief  毫秒延时
  * @param  ms 延时毫秒数
  * @retval 无
  */
void Delay_ms(uint32_t ms)
{
    while(ms--)
    {
        SysTick->LOAD = 72000 - 1;   // 72MHz → 1ms
        SysTick->VAL  = 0;
        SysTick->CTRL = 5;          // 使能 SysTick，使用 HCLK

        while(!(SysTick->CTRL & (1 << 16))); // 等待 COUNTFLAG
        SysTick->CTRL = 0;          // 关闭 SysTick
    }
}
