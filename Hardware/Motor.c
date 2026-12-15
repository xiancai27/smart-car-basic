/*
电机驱动模块：
	内部高低压隔离，IN引脚可能全是低电平，PWM又不稳定，要想让TB6612有稳定电源还是得接VCC引脚
	VM给AO、DO供电，驱动电机	
	PWM控制AO、DO实际输出电压，控制转速
	IN为逻辑输入，由VCC供电，控制正反转
	
*/

#include "stm32f10x.h"                  // Device header

#include "PWM.h"

void Motor_Init(void)
{
	PWM_Motor_Init();
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);	
	GPIO_InitTypeDef GPIO_Initstructure;		
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Initstructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
	GPIO_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;	
	GPIO_Init(GPIOB, &GPIO_Initstructure);	
}


void Motor_SetSpeed_A(int8_t Speed)				
{
	if(Speed >= 0)								
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_12);
		GPIO_ResetBits(GPIOB, GPIO_Pin_13);
		PWM_SetCompare1_TIM2(Speed);
	}	
	else
	{
		GPIO_ResetBits(GPIOB, GPIO_Pin_12);
		GPIO_SetBits(GPIOB, GPIO_Pin_13);
		PWM_SetCompare1_TIM2(-Speed);
	}	
}

void Motor_SetSpeed_B(int8_t Speed)			
{
	if(Speed >= 0)								
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_14);
		GPIO_ResetBits(GPIOB, GPIO_Pin_15);
		PWM_SetCompare2_TIM2(Speed);
	}
	else
	{
		GPIO_ResetBits(GPIOB, GPIO_Pin_14);
		GPIO_SetBits(GPIOB, GPIO_Pin_15);
		PWM_SetCompare2_TIM2(-Speed);
	}	
}
