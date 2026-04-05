#include "stm32f10x.h"
#include "delay.h"

// 蜂鸣器引脚（PA8）
#define BUZZER_GPIO_PORT    GPIOA
#define BUZZER_GPIO_PIN     GPIO_Pin_8
#define BUZZER_GPIO_CLK     RCC_APB2Periph_GPIOA

// 音阶频率定义（i=高音1，其余为中音）
#define DO_5    523  // 中音1
#define RE_5    587  // 中音2
#define MI_5    659  // 中音3
#define FA_5    698  // 中音4
#define SOL_5   784  // 中音5
#define LA_5    880  // 中音6
#define SI_5    988  // 中音7
#define DO_6    1047 // 高音1（对应乐谱中的i）
#define REST    0    // 休止符

// 音符时长（新增十二分音符NOTE_12TH）
#define NOTE_QUARTER  400  // 四分音符
#define NOTE_8TH      200  // 八分音符（第2、4段使用）
#define NOTE_12TH     133  // 十二分音符（第5-8段使用，400/3≈133）
#define NOTE_16TH     100  // 十六分音符（保留，兼容原有定义）

/**
  * @brief  蜂鸣器初始化
  */
void Buzzer_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(BUZZER_GPIO_CLK, ENABLE);
    
    GPIO_InitStructure.GPIO_Pin = BUZZER_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(BUZZER_GPIO_PORT, &GPIO_InitStructure);
    
    GPIO_ResetBits(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN);
}

/**
  * @brief  播放单个音符
  */
void Buzzer_PlayNote(uint16_t freq, uint32_t duration)
{
    uint32_t period;
    uint32_t count;
    
    if(freq == REST)
    {
        GPIO_ResetBits(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN);
        Delay_ms(duration);
        return;
    }
    
    period = 1000000 / freq;
    count = (duration * 1000) / period;
    
    for(uint32_t i = 0; i < count; i++)
    {
        GPIO_SetBits(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN);
        SysTick->LOAD = (72 * period / 2) - 1;
        SysTick->VAL = 0;
        SysTick->CTRL = 5;
        while(!(SysTick->CTRL & (1 << 16)));
        SysTick->CTRL = 0;
        
        GPIO_ResetBits(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN);
        SysTick->LOAD = (72 * period / 2) - 1;
        SysTick->VAL = 0;
        SysTick->CTRL = 5;
        while(!(SysTick->CTRL & (1 << 16)));
        SysTick->CTRL = 0;
    }
    Delay_ms(5); // 短停顿，避免连音模糊
}

/**
  * @brief  播放主旋律（第5-8段改为十二分音符）
  */
void Play_MainMelody(void)
{
    // ---------------------- 第1段 ----------------------

    uint16_t notes1[] = {DO_6, SOL_5, DO_6, SI_5, SOL_5, MI_5, RE_5, MI_5, RE_5, MI_5};
    uint32_t durations1[] = {NOTE_QUARTER, NOTE_QUARTER, NOTE_QUARTER, NOTE_QUARTER, NOTE_QUARTER, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH};
    uint16_t count1 = sizeof(notes1) / sizeof(notes1[0]);
    for(uint16_t i = 0; i < count1; i++)
    {
        Buzzer_PlayNote(notes1[i], durations1[i]);
    }
    Delay_ms(3000); 
 
    uint16_t notes2[] = {RE_5, MI_5, RE_5, MI_5, RE_5, RE_5, MI_5, SOL_5, SOL_5, LA_5};
    uint32_t durations2[] = {NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH};
    uint16_t count2 = sizeof(notes2) / sizeof(notes2[0]);
    for(uint16_t i = 0; i < count2; i++)
    {
        Buzzer_PlayNote(notes2[i], durations2[i]);
    }
    Delay_ms(3000);

    uint16_t notes3[] = {SOL_5, DO_6, DO_6, SI_5, LA_5, SOL_5, MI_5, RE_5, MI_5, FA_5, MI_5};
    uint32_t durations3[] = {NOTE_QUARTER, NOTE_QUARTER, NOTE_QUARTER, NOTE_QUARTER, NOTE_QUARTER, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH};
    uint16_t count3 = sizeof(notes3) / sizeof(notes3[0]);
    for(uint16_t i = 0; i < count3; i++)
    {
        Buzzer_PlayNote(notes3[i], durations3[i]);
    }
    Delay_ms(3000); // 第3段结尾3秒停顿

    uint16_t notes4[] = {MI_5, RE_5, MI_5, RE_5, MI_5, RE_5, MI_5, SOL_5, MI_5, RE_5, DO_6, SI_5, LA_5};
    uint32_t durations4[] = {NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH, NOTE_8TH};
    uint16_t count4 = sizeof(notes4) / sizeof(notes4[0]);
    for(uint16_t i = 0; i < count4; i++)
    {
        Buzzer_PlayNote(notes4[i], durations4[i]);
		if(i==7){Delay_ms(500);}
    }
    Delay_ms(2000); 

    uint16_t notes5_8[] = {
        // 5. 3 2 2 2 2 3 2 2 2 3 2 2 2 3 2 2 2 5 3 4 3 i
        MI_5, RE_5, RE_5, RE_5, RE_5, MI_5, RE_5, RE_5, RE_5, MI_5, RE_5, RE_5, RE_5, MI_5, RE_5, RE_5, RE_5, SOL_5, MI_5, FA_5, MI_5, DO_6,
        // 6. 3 2 2 2 2 3 2 2 2 3 2 2 2 3 2 2 2 6 5 3 i
        MI_5, RE_5, RE_5, RE_5, RE_5, MI_5, RE_5, RE_5, RE_5, MI_5, RE_5, RE_5, RE_5, MI_5, RE_5, RE_5, RE_5, LA_5, SOL_5, MI_5, DO_6,
        // 7. 3 2 2 2 2 3 2 2 2 3 2 2 2 3 2 2 2 3
        MI_5, RE_5, RE_5, RE_5, RE_5, MI_5, RE_5, RE_5, RE_5, MI_5, RE_5, RE_5, RE_5, MI_5, RE_5, RE_5, RE_5, MI_5,
        // 8. 2 2 2 3 2 2 2 3 2 2 2 3 2 2 2 2 2 7 5 (6)
        RE_5, RE_5, RE_5, MI_5, RE_5, RE_5, RE_5, MI_5, RE_5, RE_5, RE_5, MI_5, RE_5, RE_5, RE_5, RE_5, RE_5, SI_5, SOL_5, LA_5, REST
    };
    

    uint32_t durations5_8[] = {
        // 5段：22个音符
        NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH,
        // 6段：21个音符
        NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH,
        // 7段：18个音符
        NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH,
        // 8段：21个音符
        NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH, NOTE_12TH
    };
    
    // 播放第5-8段
    uint16_t count5_8 = sizeof(notes5_8) / sizeof(notes5_8[0]);
    for(uint16_t i = 0; i < count5_8; i++)
    {
        Buzzer_PlayNote(notes5_8[i], durations5_8[i]);
    }
}


int main(void)
{
    Delay_Init();
    Buzzer_Init();
    
    while(1)
    {
        Play_MainMelody();
        Delay_ms(2000); 
    }
}
