#ifndef __INIT_H
#define __INIT_H

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx.h"


// SPI 管教定义
//#define sSPI_CLR   GPIO_Pin_11
//#define sSPI_NSS   GPIO_Pin_4
//#define sSPI_SCK   GPIO_Pin_2
//#define sSPI_MISO  GPIO_Pin_5
//#define sSPI_MOSI  GPIO_Pin_6

// 软件SPI 管教定义
#define sSPI_CLR   GPIO_Pin_3  // 新原理图更换管教
#define sSPI_NSS   GPIO_Pin_12
#define sSPI_SCK   GPIO_Pin_13
#define sSPI_MISO  GPIO_Pin_14
#define sSPI_MOSI  GPIO_Pin_15

/* Select sFLASH: Chip Select pin low */
#define SPI_CS_LOW()       GPIO_WriteBit(GPIOE, sSPI_NSS, Bit_RESET)
/* Deselect sFLASH: Chip Select pin high */
#define SPI_CS_HIGH()      GPIO_WriteBit(GPIOE, sSPI_NSS, Bit_SET)  



/////////////////////////////////////////////////////////////////////////

/* M25P FLASH SPI Interface pins  */  
#define sFLASH_SPI                           SPI4
#define sFLASH_SPI_CLK                       RCC_APB2Periph_SPI4
#define sFLASH_SPI_CLK_INIT                  RCC_APB2PeriphClockCmd

#define sFLASH_SPI_SCK_PIN                   GPIO_Pin_2
#define sFLASH_SPI_SCK_GPIO_PORT             GPIOE
#define sFLASH_SPI_SCK_GPIO_CLK              RCC_AHB1Periph_GPIOE
#define sFLASH_SPI_SCK_SOURCE                GPIO_PinSource2
#define sFLASH_SPI_SCK_AF                    GPIO_AF_SPI4

#define sFLASH_SPI_MISO_PIN                  GPIO_Pin_5
#define sFLASH_SPI_MISO_GPIO_PORT            GPIOE
#define sFLASH_SPI_MISO_GPIO_CLK             RCC_AHB1Periph_GPIOE
#define sFLASH_SPI_MISO_SOURCE               GPIO_PinSource5
#define sFLASH_SPI_MISO_AF                   GPIO_AF_SPI4

#define sFLASH_SPI_MOSI_PIN                  GPIO_Pin_6
#define sFLASH_SPI_MOSI_GPIO_PORT            GPIOE
#define sFLASH_SPI_MOSI_GPIO_CLK             RCC_AHB1Periph_GPIOE
#define sFLASH_SPI_MOSI_SOURCE               GPIO_PinSource6
#define sFLASH_SPI_MOSI_AF                   GPIO_AF_SPI4

#define sFLASH_CS_PIN                        GPIO_Pin_4
#define sFLASH_CS_GPIO_PORT                  GPIOE
#define sFLASH_CS_GPIO_CLK                   RCC_AHB1Periph_GPIOE

/* Exported macro ------------------------------------------------------------*/
/* Select sFLASH: Chip Select pin low */
#define sFLASH_CS_LOW()       GPIO_ResetBits(sFLASH_CS_GPIO_PORT, sFLASH_CS_PIN)
/* Deselect sFLASH: Chip Select pin high */
#define sFLASH_CS_HIGH()      GPIO_SetBits(sFLASH_CS_GPIO_PORT, sFLASH_CS_PIN) 
/////////////////////////////////////////////////////////////////////////

#define USART_DMA_CHANNEL                            DMA_Channel_4
#define USART_DMA_STREAM                             DMA2_Stream7

void Clock_Init(void);
void NVIC_Config(void);

void USART_Config(void);
void USART_DMA_Send(uint8_t *data, uint16_t length);

void delay(__IO uint32_t nCount);
void delay2(__IO uint32_t nCount);
void delay_us(__IO uint32_t us);
void delay_ms(__IO uint32_t ms);
void delay_s(__IO uint32_t s);

void SPI_Config(void);
u8 SPI2_ReadWriteByte(u8 WriteData);
void SPI2_WriteWriteByte(u16 WriteData);

extern uint8_t tx_buffer[512];

#endif /* __MAIN_H */

