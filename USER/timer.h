#ifndef TIMER_H
#define TIMER_H

#include "stm32f4xx.h"
#include <stdio.h>


void TIM2_Init(void);
uint32_t Get_Micros(void);


#endif
