#include "stm32f10x.h"                  // Device header

#include "Delay.h"
#include "Infrared.h"
#include "Motor.h"

void Avoid_Obstacle(void)	
{
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)			// 检查前方有无障碍
	{
		Delay_ms(15);											// 红外消抖
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)		// 再确认一次
		{			
			Motor_SetSpeed_A(0);
			Motor_SetSpeed_B(0);								
		}
	}
}
