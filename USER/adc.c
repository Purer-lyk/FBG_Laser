#include "main.h"

u8 DMA2_CLK_OPEN = 0;
__IO uint16_t uhADCxConvertedValue = 0;
__IO uint16_t uADCConvertedvalues[4] = {0,0,0,0};


/**
  * @brief  ADC3 channel09 with DMA configuration
  * @note   This function Configure the ADC peripheral  
            1) Enable peripheral clocks
            2) DMA2_Stream0 channel2 configuration
            3) Configure ADC Channel9 pin as analog input
            4) Configure ADC3 Channel9 
  * @param  None
  * @retval None
  */
void ADC_Config(void)
{
  ADC_InitTypeDef       ADC_InitStructure;
  ADC_CommonInitTypeDef ADC_CommonInitStructure;
  DMA_InitTypeDef       DMA_InitStructure;
  GPIO_InitTypeDef      GPIO_InitStructure;
	NVIC_InitTypeDef      NVIC_InitStructure;

  /* Enable ADCx, DMA and GPIO clocks ****************************************/ 
  if(!DMA2_CLK_OPEN){
		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);
		DMA2_CLK_OPEN=1;
	}
  RCC_AHB1PeriphClockCmd(ADCx_CHANNEL_GPIO_CLK, ENABLE);  
	RCC_AHB1PeriphClockCmd(ADC_L1_CHANNEL_GPIO_CLK, ENABLE);
	RCC_AHB1PeriphClockCmd(ADC_L2_CHANNEL_GPIO_CLK, ENABLE);
  RCC_APB2PeriphClockCmd(ADCx_CLK, ENABLE);
  
  /* DMA2 Stream0 channel2 configuration **************************************/
  DMA_InitStructure.DMA_Channel = DMA_CHANNELx;  
  DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)ADCx_DR_ADDRESS;
  DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)&uADCConvertedvalues;
  DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;
  DMA_InitStructure.DMA_BufferSize = 4;
  DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
  DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
  DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
  DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
  DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
  DMA_InitStructure.DMA_Priority = DMA_Priority_High;
  DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;         
  DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;
  DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
  DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
  DMA_Init(DMA_STREAMx, &DMA_InitStructure);
  DMA_Cmd(DMA_STREAMx, ENABLE);
	
	/* Configure DMA IT*/
	DMA_ITConfig(DMA_STREAMx, DMA_IT_TC, ENABLE);
	NVIC_InitStructure.NVIC_IRQChannel=DMA2_Stream0_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=0;
	NVIC_Init(&NVIC_InitStructure);

  /* Configure ADC3 Channel9 pin as analog input ******************************/
//  GPIO_InitStructure.GPIO_Pin = GPIO_PIN; 
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL ;
//  GPIO_Init(GPIO_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_L1_PIN | GPIO_L3_PIN | GPIO_L4_PIN;
	GPIO_Init(GPIO_L1_PORT, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_L2_PIN;
	GPIO_Init(GPIO_L2_PORT, &GPIO_InitStructure);

  /* ADC Common Init **********************************************************/
  ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;
  ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div2;
  ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled;
  ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;
  ADC_CommonInit(&ADC_CommonInitStructure);

  /* ADC3 Init ****************************************************************/
  ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;
  ADC_InitStructure.ADC_ScanConvMode = ENABLE;//scan mode
  ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;//transfer mode
  ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;
  ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_T1_CC1;
  ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
  ADC_InitStructure.ADC_NbrOfConversion = 4;//transfer counts
  ADC_Init(ADCx, &ADC_InitStructure);

  /* ADC3 regular channel9 configuration **************************************/
//  ADC_RegularChannelConfig(ADCx, ADC_CHANNEL, 1, ADC_SampleTime_3Cycles);
	ADC_RegularChannelConfig(ADCx, ADC_L1_CHANNEL, 1, ADC_SampleTime_3Cycles);
	ADC_RegularChannelConfig(ADCx, ADC_L2_CHANNEL, 2, ADC_SampleTime_3Cycles);
	ADC_RegularChannelConfig(ADCx, ADC_L3_CHANNEL, 3, ADC_SampleTime_3Cycles);
	ADC_RegularChannelConfig(ADCx, ADC_L4_CHANNEL, 4, ADC_SampleTime_3Cycles);

 /* Enable DMA request after last transfer (Single-ADC mode) */
  ADC_DMARequestAfterLastTransferCmd(ADCx, ENABLE);

  /* Enable ADC3 DMA */
  ADC_DMACmd(ADCx, ENABLE);

  /* Enable ADC3 */
  ADC_Cmd(ADCx, ENABLE);
}

/*****************************************************************************
*
*  Description:     温度传感器采样
*
*****************************************************************************/

u16 Monitor_Thermister(u16 ADCRead)
{
  //u16 ADCRead = 0;
  float Rth = 0.0;
  float TEC_Vol = 0.0;
  
  TEC_Vol = (float)ADCRead;
  TEC_Vol = (TEC_Vol * 2.4 / 4095.0);    // ADC 12bit
  //TEC_Vol = (TEC_Vol * 3.3 / 4095.0);
  Rth = 25000 * TEC_Vol / (2.5 - TEC_Vol);
  TEC_Vol = 256 * (1 / (0.001129241 + 0.0002341077 * (log(Rth)) + 0.00000008775468 * (pow(log(Rth),3))) - 273.15);//	ADvalue = (unsigned short)(Rth * 1000)

  return (u16)TEC_Vol;
}


u16 adcCh1(u16 ADCRead)
{
  //u16 ADCRead = 0;
  float Rth = 0.0;
  float TEC_Vol = 0.0;
  
  TEC_Vol = (float)ADCRead;
  TEC_Vol = (TEC_Vol * 3 / 4095.0);    // ADC 12bit

  return (u16)TEC_Vol;
}


































