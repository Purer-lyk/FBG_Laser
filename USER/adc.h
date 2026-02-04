#ifndef __ADC_H
#define __ADC_H

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx.h"
#include <stdio.h>

#define ADCx                      ADC3
#define ADC_CHANNEL               ADC_Channel_9
#define ADCx_CLK                  RCC_APB2Periph_ADC3
#define ADCx_CHANNEL_GPIO_CLK     RCC_AHB1Periph_GPIOF
#define GPIO_PIN                  GPIO_Pin_3
#define GPIO_PORT                 GPIOF
#define DMA_CHANNELx              DMA_Channel_2
#define DMA_STREAMx               DMA2_Stream0
#define ADCx_DR_ADDRESS           ((uint32_t)0x4001224C)

#define ADC_L1									 	ADC3
#define ADC_L1_CHANNEL           	ADC_Channel_0
#define ADC_L1_CLK							 	RCC_APB2Periph_ADC3
#define ADC_L1_CHANNEL_GPIO_CLK   RCC_AHB1Periph_GPIOA
#define GPIO_L1_PIN               GPIO_Pin_0
#define GPIO_L1_PORT              GPIOA
#define DMA_CHANNEL_L1            DMA_Channel_2
#define DMA_STREAM_L1             DMA2_Stream0
#define ADC_L1_DR_ADDRESS         ((uint32_t)0x4001224C)

#define ADC_L2									 	ADC3
#define ADC_L2_CHANNEL           	ADC_Channel_10
#define ADC_L2_CLK							 	RCC_APB2Periph_ADC3
#define ADC_L2_CHANNEL_GPIO_CLK   RCC_AHB1Periph_GPIOC
#define GPIO_L2_PIN               GPIO_Pin_0
#define GPIO_L2_PORT              GPIOC
#define DMA_CHANNEL_L2            DMA_Channel_2
#define DMA_STREAM_L2             DMA2_Stream0
#define ADC_L2_DR_ADDRESS         ((uint32_t)0x4001224C)

#define ADC_L3									 	ADC3
#define ADC_L3_CHANNEL           	ADC_Channel_2
#define ADC_L3_CLK							 	RCC_APB2Periph_ADC3
#define ADC_L3_CHANNEL_GPIO_CLK   RCC_AHB1Periph_GPIOA
#define GPIO_L3_PIN               GPIO_Pin_2
#define GPIO_L3_PORT              GPIOA
#define DMA_CHANNEL_L3            DMA_Channel_2
#define DMA_STREAM_L3             DMA2_Stream0
#define ADC_L3_DR_ADDRESS         ((uint32_t)0x4001224C)

#define ADC_L4									 	ADC3
#define ADC_L4_CHANNEL           	ADC_Channel_3
#define ADC_L4_CLK							 	RCC_APB2Periph_ADC3
#define ADC_L4_CHANNEL_GPIO_CLK   RCC_AHB1Periph_GPIOA
#define GPIO_L4_PIN               GPIO_Pin_3
#define GPIO_L4_PORT              GPIOA
#define DMA_CHANNEL_L4            DMA_Channel_2
#define DMA_STREAM_L4             DMA2_Stream0
#define ADC_L4_DR_ADDRESS         ((uint32_t)0x4001224C)

void ADC_Config(void);
void ADC_L1_Config(void);
void ADC_L2_Config(void);
u16 Monitor_Thermister(u16 ADCRead);
u16 adcCh1(u16 ADCRead);

extern u8 DMA2_CLK_OPEN;
extern uint8_t gNewDataReady;
extern __IO uint16_t uhADCxConvertedValue;
//extern __IO ADC_Result_t uADCConvertedvalues;
extern __IO uint16_t uADCConvertedvalues[4];

#endif /* __ADC_H */
