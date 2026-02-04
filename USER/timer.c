#include "main.h"


void TIM2_Init(void) {
    TIM_TimeBaseInitTypeDef timerInit;
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    
    timerInit.TIM_Prescaler = 72 - 1;      // 72分频，计数频率=1MHz
    timerInit.TIM_CounterMode = TIM_CounterMode_Up;
    timerInit.TIM_Period = 0xFFFFFFFF;     // 最大计数值
    timerInit.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM2, &timerInit);
    TIM_Cmd(TIM2, ENABLE);                 // 启动定时器
}

uint32_t Get_Micros(void) {
    return TIM_GetCounter(TIM2); // 返回微秒值
}
