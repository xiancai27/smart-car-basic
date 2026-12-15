#include "stm32f10x.h"                  // Device header

#include "Delay.h"
#include "Serial.h"
#include "Motor.h"

#define RUNNING_SPEED 		50											// 慢速：大扭矩和抓地力
#define TURNING_SPEED 		35
#define MY_DELAY 			900											// 掉头延时									

/* 串口控制小车移动 */
void Serial_Control(void)	
{
	if (Serial_RxFlag == 1)
	{
		uint8_t	CMD = Serial_RxData;									// 接收信号
		Serial_RxFlag = 0;												// 清标志，准备接收下一个数据
		
		if (CMD == 'S')													// 停止
		{
			Motor_SetSpeed_A(0);							
			Motor_SetSpeed_B(0);
		}
		
		else if (CMD == 'F')											// 前
		{
			Motor_SetSpeed_A(RUNNING_SPEED);			
			Motor_SetSpeed_B(RUNNING_SPEED);
		}
		
		else if (CMD == 'B')											// 后
		{	
			Motor_SetSpeed_A(-RUNNING_SPEED);
			Motor_SetSpeed_B(-RUNNING_SPEED);
		}
		
		else if (CMD == 'L')											// 左：左正转小，右正转大
		{
			Motor_SetSpeed_A(TURNING_SPEED);
			Motor_SetSpeed_B(RUNNING_SPEED);		
		}
		
		else if (CMD == 'R')											// 右：右正转小，左正转大
		{
			Motor_SetSpeed_A(RUNNING_SPEED);
			Motor_SetSpeed_B(TURNING_SPEED);
		}
		
		else if (CMD == 'T')											// 掉头
		{
			Motor_SetSpeed_A(RUNNING_SPEED);			
			Motor_SetSpeed_B(-RUNNING_SPEED);
			
			Delay_ms(MY_DELAY);
			
			Motor_SetSpeed_A(0);		
			Motor_SetSpeed_B(0);
		}
	}
}
