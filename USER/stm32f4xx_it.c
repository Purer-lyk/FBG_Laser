/**
  ******************************************************************************
  * @file    Project/STM32F4xx_StdPeriph_Templates/stm32f4xx_it.c 
  * @author  MCD Application Team
  * @version V1.8.1
  * @date    27-January-2022
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and 
  *          peripherals interrupt service routine.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_it.h"
#include "main.h"

/** @addtogroup Template_Project
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/


/* Private macro -------------------------------------------------------------*/
#define countof(a)   (sizeof(a) / sizeof(*(a)))

/* Private variables ---------------------------------------------------------*/

uint8_t aRxBuffer[15];
uint8_t ReceEndFlag = 0;
uint8_t gNewDataReady = 0;

__IO uint8_t ubTxCounter = 0; 
__IO uint8_t uhRxCounter = 0; 

/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/******************************************************************************/
/*            Cortex-M4 Processor Exceptions Handlers                         */
/******************************************************************************/

/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{
}

/******************************************************************************/
/*                 STM32F4xx Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32f4xx.s).                                               */
/******************************************************************************/

/**
  * @brief  This function handles USARTx global interrupt request.
  * @param  None
  * @retval None
  */
void USART1_IRQHandler(void)
{
//	int i;
	/* USART in Receiver mode */
	if(USART_GetITStatus(USART1, USART_IT_RXNE) == SET)//判断开启的中断是否接收到了相关信息，当该寄存器是1时，表示有数据接收到了
	{
		uint8_t getData = USART_ReceiveData(USART1);
		
		aRxBuffer[uhRxCounter] = getData;
		uhRxCounter++;
    
    if (aRxBuffer[1] == 0xFE)
    {
      uhRxCounter--;
      aRxBuffer[0] = 0xFE;
    }
    
		if (uhRxCounter == 15) 
		{
      ReceEndFlag = 1;
			uhRxCounter = 0;
      
      if (aRxBuffer[1] == 0x1A)  // 开光
      {
          Open_Or_Close = 0xAA;
      }
      if (aRxBuffer[1] == 0x4A)  // 关光
      {
          Open_Or_Close = 0x55;
      }       
       
      if (aRxBuffer[1] == 0xAA)   // 轮询模式
      {
          Read_Or_Write = 0xAA;
      }
      else if (aRxBuffer[1] == 0x55)   // 手动调试模式
      {
					
          Read_Or_Write = 0x55;
      }
		}
	}
}

void DMA2_Stream0_IRQHandler(void){
	if(DMA_GetITStatus(DMA2_Stream0, DMA_IT_TCIF0))
	{
		
			DMA_ClearITPendingBit(DMA2_Stream0, DMA_IT_TCIF0);
		
//			uhADCxConvertedValue = uADCConvertedvalues[0];
//			uSyncConvertedvalues.temperate = uADCConvertedvalues[0];
			uSyncConvertedvalues[0] = uADCConvertedvalues[0]>>8&0xFF;
			uSyncConvertedvalues[1] = uADCConvertedvalues[0]&0xFF;
			uSyncConvertedvalues[2] = uADCConvertedvalues[1]>>8&0xFF;
			uSyncConvertedvalues[3] = uADCConvertedvalues[1]&0xFF;
			uSyncConvertedvalues[4] = uADCConvertedvalues[2]>>8&0xFF;
			uSyncConvertedvalues[5] = uADCConvertedvalues[2]&0xFF;
			uSyncConvertedvalues[6] = uADCConvertedvalues[3]>>8&0xFF;
			uSyncConvertedvalues[7] = uADCConvertedvalues[3]&0xFF;
	}
}

void DMA2_Stream7_IRQHandler(void){
	if(DMA_GetFlagStatus(DMA2_Stream7, DMA_FLAG_TCIF7)){
		DMA_ClearFlag(DMA2_Stream7, DMA_FLAG_TCIF7);
		dma_transfer_complete = 1;
		//DMA_Cmd(DMA2_Stream7, DISABLE);
	}
}

/**
  * @brief  This function handles RCC interrupt request. 
  * @param  None
  * @retval None
  */
//void RCC_IRQHandler(void)
//{
//  if(RCC_GetITStatus(RCC_IT_HSERDY) != RESET)
//  { 
//    /* Clear HSERDY interrupt pending bit */
//    RCC_ClearITPendingBit(RCC_IT_HSERDY);
//    
//    /* Check if the HSE clock is still available */
//    if (RCC_GetFlagStatus(RCC_FLAG_HSERDY) != RESET)
//    { 
//      /* Select HSE as system clock source */
//      RCC_SYSCLKConfig(RCC_SYSCLKSource_HSE);
//      
//      /* Enable PLL: once the PLL is ready the PLLRDY interrupt is generated */ 
//      RCC_PLLCmd(ENABLE);    
//    }
//  }
//  
//  if(RCC_GetITStatus(RCC_IT_PLLRDY) != RESET)
//  { 
//    /* Clear PLLRDY interrupt pending bit */
//    RCC_ClearITPendingBit(RCC_IT_PLLRDY);
//    
//    /* Check if the PLL is still locked */
//    if (RCC_GetFlagStatus(RCC_FLAG_PLLRDY) != RESET)
//    { 
//      /* Select PLL as system clock source */
//      RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
//    }
//  }
//}

/**
  * @}
  */ 


