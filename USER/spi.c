#include "main.h"

//CLR --- PB11
//CS --- PB12
//CLK --- PB13
//DO(MISO) --- PB14
//DI(MOSI) --- PB15
 
//输出引脚配置为推挽输出，输入引脚配置为浮空或上拉输入
void MySPI_Init(void)
{
		GPIO_InitTypeDef GPIO_InitStructure;
			
		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
			
		GPIO_InitStructure.GPIO_Mode=GPIO_Mode_OUT;   //模式需要设置为输出
		GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;  //设置为推挽输出
		GPIO_InitStructure.GPIO_Pin=sSPI_CLR | sSPI_NSS | sSPI_SCK | sSPI_MOSI; //分别对应输出CLR、CS、CLK、DI
		GPIO_InitStructure.GPIO_PuPd=GPIO_PuPd_UP;
		GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
		GPIO_Init(GPIOB,&GPIO_InitStructure);
			
		GPIO_WriteBit(GPIOB, sSPI_CLR, Bit_RESET); //初始化CLR信号线设置为低电平
		GPIO_WriteBit(GPIOB, sSPI_NSS, Bit_SET);   //初始化片选信号线设置为高电平，表示主机SPI处于空闲状态
		GPIO_WriteBit(GPIOB, sSPI_SCK, Bit_RESET); //初始化CLK低电平，表示空闲状态下，SCK为低电平，也就是CPOL=0；
																							//CPHA=0表示SCK第一个边沿移入数据，第二个边沿移出数据
}



//通讯开始
void MySPI_Start(void)
{
		GPIO_WriteBit(GPIOB, sSPI_NSS, Bit_RESET);//片选信号线拉低，表示SPI通讯的开始
}



//通讯结束
void MySPI_Stop(void)
{
		GPIO_WriteBit(GPIOB, sSPI_NSS, Bit_SET);//片选信号线拉高，表示SPI通讯的结束
}



//设置CLR为高电平
void MySPI_CLR_H(void)
{
		GPIO_WriteBit(GPIOE, sSPI_CLR, Bit_SET); //初始化CLR信号线设置为低电平
}



//设置CLR为低电平
void MySPI_CLR_L(void)
{
		GPIO_WriteBit(GPIOE, sSPI_CLR, Bit_RESET); //初始化CLR信号线设置为低电平
}



//读数据
u16 MySPI_ReadData(u8 addr)
{
	  u8 i;
		u8 SendData;
		u16 ByteReceive = 0x00;
		
		SendData = ((addr << 1) | 0x01); // 读操作
	
		MySPI_CLR_L();
		MySPI_CLR_H();
		delay(1);
		MySPI_CLR_L();
	
	  MySPI_Start();
	  delay(1);

	  // delay2(10); 频率为9KHz
    //交换的原则就是根据SCK高低电平的变换，将MOSI和MISO数据线上数据进行移入和移出
    for(i = 0; i < 8; i++)
    {
			  GPIO_WriteBit(GPIOB,sSPI_SCK,Bit_SET); //SCK置高电平
			  if ((SendData & (0x80 >> i)) != 0)
						GPIO_WriteBit(GPIOB,sSPI_MOSI, Bit_SET); //初始化SCK低电平，所以SCK低电平期间，主机取出要发送数据的最高位放在MOSI数据线上
				else
						GPIO_WriteBit(GPIOB,sSPI_MOSI, Bit_RESET); //初始化SCK低电平，所以SCK低电平期间，主机取出要发送数据的最高位放在MOSI数据线上
			  delay2(10); 
				GPIO_WriteBit(GPIOB,sSPI_SCK,Bit_RESET); //SCK置低电平，完成一位的发送接收
			  delay2(10);
    }
		
		for(i = 0; i < 16; i++)
    {
			  GPIO_WriteBit(GPIOB,sSPI_SCK,Bit_SET); //SCK置高电平
			  delay2(10); 
				GPIO_WriteBit(GPIOB,sSPI_SCK,Bit_RESET); //SCK置低电平，完成一位的发送接收
			  delay2(10);
				if(GPIO_ReadInputDataBit(GPIOB, sSPI_MISO) == 1)                                     
        {
            ByteReceive = ByteReceive | (0x8000 >> i);//将接收的这一位放至变量ByteReceive的最高位，依次移位，获取完成的一个字节
        }
    }
	
		MySPI_Stop();
		
    return ByteReceive;
}



//写数据
void MySPI_WriteData(u8 addr, u16 data)
{
		u8 i;
		u8 SendData;
		
		SendData = ((addr << 1) | 0x00); // 写操作
	
		MySPI_CLR_L();
		MySPI_CLR_H();
		delay(1);
		MySPI_CLR_L();
	
	  MySPI_Start();
	  delay(1);

	  // delay2(10); 频率为9KHz
    //交换的原则就是根据SCK高低电平的变换，将MOSI和MISO数据线上数据进行移入和移出
    for(i = 0; i < 8; i++)
    {
			  GPIO_WriteBit(GPIOB,sSPI_SCK,Bit_SET); //SCK置高电平
			  if ((SendData & (0x80 >> i)) != 0)
						GPIO_WriteBit(GPIOB,sSPI_MOSI, Bit_SET); //初始化SCK低电平，所以SCK低电平期间，主机取出要发送数据的最高位放在MOSI数据线上
				else
						GPIO_WriteBit(GPIOB,sSPI_MOSI, Bit_RESET); //初始化SCK低电平，所以SCK低电平期间，主机取出要发送数据的最高位放在MOSI数据线上
			  delay2(10); 
				GPIO_WriteBit(GPIOB,sSPI_SCK,Bit_RESET); //SCK置低电平，完成一位的发送接收
			  delay2(10);
    }	
		
		// 写数据
		for(i = 0; i < 16; i++)
    {
			  GPIO_WriteBit(GPIOB,sSPI_SCK,Bit_SET); //SCK置高电平
				if ((data & (0x8000 >> i)) != 0)
						GPIO_WriteBit(GPIOB,sSPI_MOSI, Bit_SET); //初始化SCK低电平，所以SCK低电平期间，主机取出要发送数据的最高位放在MOSI数据线上
				else
						GPIO_WriteBit(GPIOB,sSPI_MOSI, Bit_RESET); //初始化SCK低电平，所以SCK低电平期间，主机取出要发送数据的最高位放在MOSI数据线上	
				delay2(10); 
				GPIO_WriteBit(GPIOB,sSPI_SCK,Bit_RESET); //SCK置低电平，完成一位的发送接收
			  delay2(10);
    }
	
		MySPI_Stop();
		
		//结束后手动拉高
		delay2(10);
		GPIO_WriteBit(GPIOB,sSPI_MOSI, Bit_SET);
}


