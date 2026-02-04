#ifndef __SPI_H
#define __SPI_H

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx.h"

void MySPI_Init(void);
u16 MySPI_ReadData(u8 ByteSend);
void MySPI_WriteData(u8 addr, u16 data);
void MySPI_CLR_H(void);
void MySPI_CLR_L(void);

#endif /* __MAIN_H */



