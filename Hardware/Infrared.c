/*
红外传感器：低电平有效
	反射式：平时1		靠近0
	对射式：平时1		遮挡0
		
*/

#include "stm32f10x.h"                  // Device header													

uint8_t Infrared_Enabled = 0;	

void Infrared_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;		
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;		
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;		
	GPIO_Init(GPIOB, &GPIO_InitStructure);				
}

void Infrared_Check(void)
{
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)			// 检查前方有无障碍，与电机分离
	{
		Infrared_Enabled = 1;
	}
	else	
	{
		Infrared_Enabled = 0;
	}
}
