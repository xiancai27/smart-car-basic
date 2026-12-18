/*
红外传感器：低电平有效
	反射式：平时1		靠近0
	对射式：平时1		遮挡0
		
*/

#include "stm32f10x.h"                  // Device header														

void Infrared_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;		
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;		
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;		
	GPIO_Init(GPIOB, &GPIO_InitStructure);				
}		
		