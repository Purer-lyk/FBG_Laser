/**
  ******************************************************************************
  * @file    Project/STM32F4xx_StdPeriph_Templates/main.c 
  * @author  MCD Application Team
  * @version V1.8.1
  * @date    27-January-2022
  * @brief   Main program body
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
#include "main.h"



/** @addtogroup Template_Project
  * @{
  */ 

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/


/* Private function prototypes -----------------------------------------------*/
u8  Read_Or_Write = 0x55;   // 0xAA表示不更新波长数据，0x55表示更新波长数据
u8  Open_Or_Close = 0xAA;   // 0xAA表示关光，0x55表示开光（默认关闭发射光功率）

u32 start_us = 0;
uint8_t uSyncConvertedvalues[8] = {0,0,0,0,0,0,0,0};
uint8_t dma_transfer_complete = 1;
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Main program
  * @param  None
  * @retval None
  */
int main(void)
{
//	uint16_t t = 8;
//	u8 data1, data2;
//	u8 addr;
//  u16 data;
              
	/* Clock configuration */
	Clock_Init();
	
	/* NVIC configuration */
  NVIC_Config();
  
  /* USART configuration */
  USART_Config();  
	
	/* SPI configuration */
	//MySPI_Init();  // 不使用模拟接口
	
  /* SPI configuration */
	SPI_Config();    // 使用硬件接口
	
  /* ADC configuration */
  ADC_Config();
	//ADC_L1_Config();
	//ADC_L2_Config();#xie_gai
  
  /* Start ADC Software Conversion */ 
  ADC_SoftwareStartConv(ADCx);
	//ADC_SoftwareStartConv(ADC_L1);
  
  
	//USART_SendData(USART1, t);//将res在发送给串口1

	//Init_Max5113();
	
	//addr = 0x0E;                     // 软件SPI地址
	//addr = ((0x0E << 1) | 0x01);       // 硬件SPI地址
	
	TIM2_Init();
	
	Init_Max5113();

//		MySPI_CLR_L();
//		MySPI_CLR_H();-
//		delay2(1);       // 1->0.5us    
//		MySPI_CLR_L();	
//		
//		sFLASH_CS_LOW();
//		delay2(1);
//		
//		SPI2_ReadWriteByte(addr);
//		data1 = SPI2_ReadWriteByte(sFLASH_DUMMY_BYTE);
//		data2 = SPI2_ReadWriteByte(sFLASH_DUMMY_BYTE);
//		delay2(1);
//		sFLASH_CS_HIGH();
//		delay2(2000);
	
	Read_Or_Write = 0xAA;
  Open_Or_Close = 0xAA;
	start_us = Get_Micros();
	//u32 kk=0;
  
  /* Infinite loop */
  while (1)
  {
      //delay(1000); // 5.556s
      //delay(500);  // 2.778s
      //delay(540);  // 3s    
    
      // 关光
      if (Open_Or_Close == 0x55)
      {
          CloseOpwer();
        
          delay(540); // 3s
      }
      else // 开光
      {
          if (Read_Or_Write == 0xAA)
          {
              Test_Write_Max5113_2();
          }
          else if(Read_Or_Write == 0x55)
					{
							AnalysisUartData();
					}
      }
//				delay_ms(5);
//				USART_DMA_Send();
    


			
		//--------------TEC温度，在25度左右算正常------------------//
		//串口显示数据
//		data1 = ((uhADCxConvertedValue >> 8) & 0xFF);
//		data2 = ((uhADCxConvertedValue >> 0) & 0xFF);
//		USART_SendData(USART1, data1);//将res在发送给串口1
//		delay(100);
//		USART_SendData(USART1, data2);//将res在发送给串口1
//		delay(100);	   
    
//    data = Monitor_Thermister(uhADCxConvertedValue);
//    data1 = ((data >> 8) & 0xFF);
//		data2 = ((data >> 0) & 0xFF);
//		USART_SendData(USART1, data1);//将res在发送给串口1
//		delay(100);
//		USART_SendData(USART1, data2);//将res在发送给串口1
//		delay(100);	 
//--------------------------------------------------------------//		  
		
		
		  
		
				//-------------硬件SPI---------------------------------------
//		MySPI_CLR_L();
//		MySPI_CLR_H();
//		delay2(200);         
//		MySPI_CLR_L();	
//		
//		sFLASH_CS_LOW();
//		delay2(90);
//		
//		SPI2_ReadWriteByte(addr);
//		data1 = SPI2_ReadWriteByte(sFLASH_DUMMY_BYTE);
//		data2 = SPI2_ReadWriteByte(sFLASH_DUMMY_BYTE);
//		delay2(1);
//		sFLASH_CS_HIGH();
//		delay2(2000);
		//-----------------------------------------------------------

		
		//--------------软件SPI--------------------------------------//
//		addr = 0x0E;
//		data = MySPI_ReadData(addr);

//		//串口显示数据
//		data1 = ((data >> 8) & 0xFF);
//		data2 = ((data >> 0) & 0xFF);
//		USART_SendData(USART1, data1);//将res在发送给串口1
//		delay(100);
//		USART_SendData(USART1, data2);//将res在发送给串口1
//		delay(100);		
//--------------------------------------------------------------//

// 串口发送数据测试
//		USART_SendData(USART1, t);//将res在发送给串口1
		
		
		//AnalysisUartData();
		
		//Read_Max5113();
  }
}


#ifdef  USE_FULL_ASSERT

/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{ 
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

  /* Infinite loop */
  while (1)
  {
  }
}
#endif

/**
  * @}
  */


