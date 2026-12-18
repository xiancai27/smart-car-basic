/*
用中断代替阻塞
                                                           	
使用流程
	接线
		PA2（TX）  → RX
		PA3（RX） ← TX
		STATE：配对成功.输出高电平
	测试连接
		蓝牙模块与CH340相连
		串口助手设置波特率，数据位8，停止位1，无校验，文本模式
		发送AT，换行，接收OK即配对成功
	手机端调试软件连接蓝牙模块
拓展
	EN接3.3v/长按按键，进入AT模式
	查表，发送AT指令

*/

#include "stm32f10x.h"                  // Device header

#define BAUD_RATE		9600			// HC-04：9600		HC-05：38400		

uint8_t Serial_RxData;		
volatile uint8_t Serial_RxFlag;	                          

/* 串口初始化 */
void Serial_Init(void)
{
	//打开时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);				// USART1和USART2挂载的时钟不同
	
	//GPIO初始化	
	GPIO_InitTypeDef GPIO_Initstructure;		
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;	
	GPIO_Initstructure.GPIO_Pin = GPIO_Pin_2;							// PA2：USART2_TX
	GPIO_Init(GPIOA, &GPIO_Initstructure);	
	
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Initstructure.GPIO_Pin = GPIO_Pin_3;							// PA3：USART2_RX
	GPIO_Init(GPIOA, &GPIO_Initstructure);	
	
	//USART初始化
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = BAUD_RATE;						// 波特率	传输1bit需1/BAUD_RATEs
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;		// TX，RX
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART2, &USART_InitStructure);
	
	//开启中断：不同外设使能中断的函数不同，都以 XXX_ITConfig 开头（外部中断除外）
	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);						// RXNE：每收到一个字节触发中断
	
	//NVIC初始化
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);						// 分组	
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;					// 不能用 | 合并			
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;			// 抢占
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;					// 响应	
	NVIC_Init(&NVIC_InitStructure);
	
	//使能
	USART_Cmd(USART2, ENABLE);
}

/* 中断服务函数 */
void USART2_IRQHandler(void)
{
	if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET)				// 串口1（PA9、PA10）
	{
		Serial_RxData = USART_ReceiveData(USART2);
		Serial_RxFlag = 1;
	
		USART_ClearITPendingBit(USART2, USART_IT_RXNE);					// 清除标志位
	}
}
