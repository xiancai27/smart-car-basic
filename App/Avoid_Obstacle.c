#include "stm32f10x.h"                  // Device header

#include "Infrared.h"
#include "Motor.h"

void Avoid_Obstacle(void)	
{
	if (Infrared_Enabled == 1)			// 眼睛	
	{
		Motor_SetSpeed_A(0);
		Motor_SetSpeed_B(0);			// 腿
	}	
}
