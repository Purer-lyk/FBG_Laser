#include "main.h"

uint8_t tx_buffer[512] = {0};

/**
  * @brief  Sets System clock frequency to 180MHz and configure HCLK, PCLK2 
  *         and PCLK1 prescalers. 
  * @param  None
  * @retval None
  */
void SetSysClockTo180(void)
{
	ErrorStatus HSEStartUpStatus;
	
  /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration -----------------------------*/   
  /* RCC system reset(for debug purpose) */
  RCC_DeInit();
  
  /* Enable HSE */
  RCC_HSEConfig(RCC_HSE_ON);
  
  /* Wait till HSE is ready */
  HSEStartUpStatus = RCC_WaitForHSEStartUp();
  
  if (HSEStartUpStatus == SUCCESS)
  {
    /* Enable Prefetch Buffer */
    FLASH_PrefetchBufferCmd(ENABLE);
    
    /* Flash 2 wait state */
    FLASH_SetLatency(FLASH_Latency_5);
    
    /* PLL configuration */
		// HSE = 25MHz,25/5*72/2=180
    RCC_PLLConfig(RCC_PLLSource_HSE, 25, 360, 2, 7);
		
    /* Enable PLL */ 
    RCC_PLLCmd(ENABLE);
    
    /* Wait till PLL is ready */
    while (RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET)
    {
    }
    
    /* Select PLL as system clock source */
    RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
    
    /* Wait till PLL is used as system clock source */
    while(RCC_GetSYSCLKSource() != 0x08)
    {
    }
  }
  else
  { /* If HSE fails to start-up, the application will have wrong clock configuration.
    User can add here some code to deal with this error */    
    
    /* Go to infinite loop */
    while (1)
    {
    }
  }
}

void Clock_Init(void)
{
//	GPIO_InitTypeDef GPIO_InitStructure;
//	NVIC_InitTypeDef NVIC_InitStructure;
	RCC_ClocksTypeDef RCC_ClockFreq;
	
	SetSysClockTo180();
	
	/* This function fills the RCC_ClockFreq structure with the current
  frequencies of different on chip clocks (for debug purpose) **************/
  RCC_GetClocksFreq(&RCC_ClockFreq);
	
  /* Enable Clock Security System(CSS): this will generate an NMI exception
  when HSE clock fails *****************************************************/
  RCC_ClockSecuritySystemCmd(ENABLE);	
	
  /* Enable and configure RCC global IRQ channel, will be used to manage HSE ready 
  and PLL ready interrupts. 
  These interrupts are enabled in stm32f4xx_it.c file **********************/
//  NVIC_InitStructure.NVIC_IRQChannel = RCC_IRQn;
//  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
//  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;  
//  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//  NVIC_Init(&NVIC_InitStructure);

	RCC_HCLKConfig(RCC_SYSCLK_Div1);
	
	RCC_PCLK1Config(RCC_HCLK_Div4);
	
	RCC_PCLK2Config(RCC_HCLK_Div2);


  /* Output HSE clock on MCO1 pin(PA8) ****************************************/ 
  
//  /* Enable the GPIOA peripheral */ 
//  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
//  
//  /* Configure MCO1 pin(PA8) in alternate function */
//  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
//  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
//  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
//  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
//  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;  
//  GPIO_Init(GPIOA, &GPIO_InitStructure);
//  
//  /* HSE clock selected to output on MCO1 pin(PA8)*/
//  RCC_MCO1Config(RCC_MCO1Source_PLLCLK, RCC_MCO1Div_1);
}

/**
  * @brief  Configures the nested vectored interrupt controller.
  * @param  None
  * @retval None
  */
void NVIC_Config(void)
{
  /* Configure the Priority Group to 2 bits */
  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
}

/**
  * @brief  Configures the USART Peripheral.
  * @param  None
  * @retval None
  */
void USART_Config(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;//设置GPIOA结构体变量
	USART_InitTypeDef USART_InitStructure;//设置串口结构体变量
	NVIC_InitTypeDef NVIC_InitStructure;//设置中断优先级NVIC结构体变量
	DMA_InitTypeDef DMA_InitStructure;//USART_DMA
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);//使能串口1时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);//GPIOA使能
	
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource9,GPIO_AF_USART1);//PA9引脚映射为串口1
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_USART1);//PA10引脚映射为串口1

	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_9;//初始化引脚
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF;//设置模式为复用功能
	GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;//推挽输出
	GPIO_InitStructure.GPIO_PuPd=GPIO_PuPd_UP;//上拉
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_100MHz;//速度
	GPIO_Init(GPIOA,&GPIO_InitStructure);//GPIOA初始化
	
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_10;//初始化引脚
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF;//设置模式为复用功能
	GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;//推挽输出
	GPIO_InitStructure.GPIO_PuPd=GPIO_PuPd_UP;//上拉
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_100MHz;//速度
	GPIO_Init(GPIOA,&GPIO_InitStructure);//GPIOA初始化
	
	USART_InitStructure.USART_BaudRate=2000000;//设置波特率
	USART_InitStructure.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;//设置串口模式使能Tx/Rx
	USART_InitStructure.USART_Parity=USART_Parity_No;//设置奇偶校验位
	USART_InitStructure.USART_StopBits=USART_StopBits_1;//设置停止位
	USART_InitStructure.USART_HardwareFlowControl=USART_HardwareFlowControl_None;//硬件流控制
	USART_InitStructure.USART_WordLength=USART_WordLength_8b;//设置8位字长(设置9位字长通常最后一位是奇偶校验位)
	USART_Init(USART1,&USART_InitStructure);//串口初始化
	USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE);
	USART_Cmd(USART1,ENABLE);//使能串口1
	
	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);//开启相关中断   USART_IT_RXNE使能非空
	NVIC_InitStructure.NVIC_IRQChannel=USART1_IRQn;//串口1中断通道
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;//IQR通道使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0;//抢占优先级1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=0;//子优先级1
	NVIC_Init(&NVIC_InitStructure);//初始化NVIC中断优先级
	
	DMA_InitStructure.DMA_Channel = USART_DMA_CHANNEL;  
  DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&(USART1->DR);
  DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)tx_buffer;
  DMA_InitStructure.DMA_DIR = DMA_DIR_MemoryToPeripheral;
  DMA_InitStructure.DMA_BufferSize = 8;
  DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
  DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
  DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
  DMA_InitStructure.DMA_MemoryDataSize = DMA_PeripheralDataSize_Byte;
  DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
  DMA_InitStructure.DMA_Priority = DMA_Priority_High;
//  DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;         
//  DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;
  DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
  DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
  DMA_Init(USART_DMA_STREAM, &DMA_InitStructure);
  DMA_Cmd(USART_DMA_STREAM, ENABLE);
	
	NVIC_InitStructure.NVIC_IRQChannel = DMA2_Stream7_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	DMA_ITConfig(USART_DMA_STREAM, DMA_IT_TC, ENABLE);
}

void USART_DMA_Send(uint8_t *data, uint16_t length){
	while(!dma_transfer_complete && DMA_GetCmdStatus(DMA2_Stream7));
	
	dma_transfer_complete = 0;
	
	memcpy(tx_buffer, data, length);
	
	DMA_SetCurrDataCounter(DMA2_Stream7, length);
	
	DMA_ClearFlag(DMA2_Stream7, 
								DMA_FLAG_TCIF7 | DMA_FLAG_HTIF7 | DMA_FLAG_TEIF7 |
								DMA_FLAG_DMEIF7 | DMA_FLAG_FEIF7);
	
	DMA_Cmd(DMA2_Stream7, ENABLE);
}

/**
  * @brief  Configures the SPI Peripheral.
  * @param  None
  * @retval None
  */
void SPI_Config(void)
{
////	//SPI2、SPI3是APB1上的设备，最高通信速率为22.5Mbits/s
////	//SPI4是APB2上的设备，最高通信速率为45Mbits/s
////	
////  GPIO_InitTypeDef GPIO_InitStructure;
////	SPI_InitTypeDef  SPI_InitStructure;

////  /* Peripheral Clock Enable -------------------------------------------------*/
////  /* Enable the SPI clock */
////	RCC_APB1PeriphResetCmd(RCC_APB1Periph_SPI3, ENABLE);
////  RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI4, ENABLE);
////  
////  /* Enable GPIO clocks */
////  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

////  /* Enable GPIO clocks */
////  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);	
////	
////  /* Connect SPI pins to AF5 */  
////	//GPIO_PinAFConfig(GPIOE, sSPI_NSS, GPIO_AF_SPI4);
////  GPIO_PinAFConfig(GPIOE, sSPI_SCK, GPIO_AF_SPI4);
////  GPIO_PinAFConfig(GPIOE, sSPI_MISO, GPIO_AF_SPI4);    
////  GPIO_PinAFConfig(GPIOE, sSPI_MOSI, GPIO_AF_SPI4);	
////	
//////	GPIO_InitStructure.GPIO_Pin = sSPI_SCK | sSPI_MISO | sSPI_MOSI;
//////  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
//////  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//////  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
//////  GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_DOWN;
//////  GPIO_Init(GPIOE, &GPIO_InitStructure);
////	
////  /* SPI GPIO Configuration --------------------------------------------------*/
////  GPIO_InitStructure.GPIO_Pin = sSPI_SCK;
////  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
////	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
////  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
////  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
////  GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_DOWN;
////  GPIO_Init(GPIOE, &GPIO_InitStructure);

////	GPIO_InitStructure.GPIO_Pin = sSPI_MISO;
////  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
////	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
////  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
////  GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
////  GPIO_Init(GPIOE, &GPIO_InitStructure);

////	GPIO_InitStructure.GPIO_Pin = sSPI_MOSI;
////  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
////	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
////  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
////  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
////  GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
////  GPIO_Init(GPIOE, &GPIO_InitStructure);


////	
////  // 初始化GPIOE4，也就是SPI_NSS信号线
////	GPIO_InitStructure.GPIO_Pin=sSPI_NSS;
////	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_OUT;
////	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
////	GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;
////	GPIO_InitStructure.GPIO_PuPd=GPIO_PuPd_UP;
////	GPIO_Init(GPIOE,&GPIO_InitStructure);
////	
////	// 初始化GPIOB11，也就是CLR信号线
////	GPIO_InitStructure.GPIO_Pin=sSPI_CLR;
////	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_OUT;  
////	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
////	GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;
////	GPIO_InitStructure.GPIO_PuPd=GPIO_PuPd_UP;
////	GPIO_Init(GPIOB,&GPIO_InitStructure);
////	


////	/* SPI configuration -------------------------------------------------------*/
////  //SPI_I2S_DeInit(SPI4);
////  SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
////	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
////  SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
////  SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;      // 空闲为低电平 
////  SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;    // 表示从第一个跳变沿开始采样
////  SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
////  SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;
////  SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
////  SPI_InitStructure.SPI_CRCPolynomial = 7;
////  SPI_Init(SPI4, &SPI_InitStructure);
////	
////	/* Enable the SPI peripheral */
////  SPI_Cmd(SPI4, ENABLE);
////	
////	SPI_CS_HIGH();




  SPI_InitTypeDef  SPI_InitStructure;
  GPIO_InitTypeDef GPIO_InitStructure;

  /*!< Enable the SPI clock */
  sFLASH_SPI_CLK_INIT(sFLASH_SPI_CLK, ENABLE);

  /*!< Enable GPIO clocks */
  RCC_AHB1PeriphClockCmd(sFLASH_SPI_SCK_GPIO_CLK | sFLASH_SPI_MISO_GPIO_CLK | 
                         sFLASH_SPI_MOSI_GPIO_CLK | sFLASH_CS_GPIO_CLK, ENABLE);
  
  /*!< SPI pins configuration *************************************************/

  /*!< Connect SPI pins to AF5 */  
  GPIO_PinAFConfig(sFLASH_SPI_SCK_GPIO_PORT, sFLASH_SPI_SCK_SOURCE, sFLASH_SPI_SCK_AF);
  GPIO_PinAFConfig(sFLASH_SPI_MISO_GPIO_PORT, sFLASH_SPI_MISO_SOURCE, sFLASH_SPI_MISO_AF);
  GPIO_PinAFConfig(sFLASH_SPI_MOSI_GPIO_PORT, sFLASH_SPI_MOSI_SOURCE, sFLASH_SPI_MOSI_AF);

  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;  
        
  /*!< SPI SCK pin configuration */
  GPIO_InitStructure.GPIO_Pin = sFLASH_SPI_SCK_PIN;
  GPIO_Init(sFLASH_SPI_SCK_GPIO_PORT, &GPIO_InitStructure);

  /*!< SPI MOSI pin configuration */
  GPIO_InitStructure.GPIO_Pin =  sFLASH_SPI_MOSI_PIN;
  GPIO_Init(sFLASH_SPI_MOSI_GPIO_PORT, &GPIO_InitStructure);

  /*!< SPI MISO pin configuration */
  GPIO_InitStructure.GPIO_Pin =  sFLASH_SPI_MISO_PIN;
  GPIO_Init(sFLASH_SPI_MISO_GPIO_PORT, &GPIO_InitStructure);

  /*!< Configure sFLASH Card CS pin in output pushpull mode ********************/
  GPIO_InitStructure.GPIO_Pin = sFLASH_CS_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
  GPIO_Init(sFLASH_CS_GPIO_PORT, &GPIO_InitStructure);


  //////////////////////////////////////////////////////
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
  // 初始化GPIOE3，也就是CLR信号线
  GPIO_InitStructure.GPIO_Pin=sSPI_CLR;
  GPIO_InitStructure.GPIO_Mode=GPIO_Mode_OUT;  
  GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd=GPIO_PuPd_UP;
  GPIO_Init(GPIOE,&GPIO_InitStructure);
  //////////////////////////////////////////////////////

  /*!< Deselect the FLASH: Chip Select high */
  sFLASH_CS_HIGH();

  /*!< SPI configuration */
  SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
  SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
  SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
  SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;
  SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;
  SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
  SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_32;//镀金杜邦线16达到2MHZ，跳线128达到600KHZ，最新板子32达到2.6MHZ
  SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
  SPI_InitStructure.SPI_CRCPolynomial = 7;
  SPI_Init(sFLASH_SPI, &SPI_InitStructure);

  /*!< Enable the sFLASH_SPI  */
  SPI_Cmd(sFLASH_SPI, ENABLE);
}

//SPI2读写一个字节
//WriteData:要写入的字节
//返回值：读到的字节
u8 SPI2_ReadWriteByte(u8 WriteData)
{
	while(SPI_I2S_GetFlagStatus(SPI4, SPI_I2S_FLAG_TXE) == RESET);  
	
	SPI_I2S_SendData(SPI4, WriteData);  
	
	while(SPI_I2S_GetFlagStatus(SPI4, SPI_I2S_FLAG_RXNE) == RESET);
	
	//RXNE是用来判断接收缓存区是否为空的状态位，其状态位标志和TXE相同
	return SPI_I2S_ReceiveData(SPI4); //返回通过SPI接收的数据
}

////SPI2读写一个字节
////WriteData:要写入的字节
////返回值：读到的字节
//void SPI2_WriteWriteByte(u16 WriteData)
//{
//	//while(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_TXE) == RESET);  //通过之前的学习，TXE为状态位用来判断缓存寄存器是否为空
//	//TXE若为0，则表示缓存寄存器非空；TXE若为1，则表示缓存寄存器空，只要跳出while循环，意味着TXE=1，缓存寄存器为空，可以写入下一个数值了
//	SPI_I2S_SendData(SPI2, WriteData);  //通过SPI1发送一个字节的数据
//}

/**
  * @brief  Inserts a delay time
  * @param  nCount: specifies the delay time length
  * @retval None
  */
void delay(__IO uint32_t nCount)
{
  __IO uint32_t index = 0; 
  for(index = (100000 * nCount); index != 0; index--)
  {
  }
}

/**
  * @brief  Inserts a delay time
  * @param  nCount: specifies the delay time length
  * @retval None  1=0.00001823
  */
void delay2(__IO uint32_t nCount)
{
  __IO uint32_t index = 0; 
  for(index = (1 * nCount); index != 0; index--)//18.23us?
  {
  }
}

void delay_us(__IO uint32_t us){
	uint32_t i;
	SysTick_Config(SystemCoreClock/1000000);
	for(i=0;i<us;i++){
		while(!((SysTick->CTRL)&(1<<16)));
	}
	SysTick->CTRL &=(~SysTick_CTRL_ENABLE_Msk);
}

void delay_ms(__IO uint32_t ms){
	delay_us(ms*1000);
}

void delay_s(__IO uint32_t s){
	delay_us(s*1000000);
}






