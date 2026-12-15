/*
技巧
    static+函数→文件内局部函数
    static+局部变量→带记忆的变量

接线
	降压
		IN：输入
		OUT：输出
	电机驱动
		3V3：SBDY
		PA0（TIM2CH1）：PWMA
		PA1（TIM2CH2）：PWMB
		PB12：AIN1	
		PB13：AIN2
		PB14：BIN1
		PB15：BIN2
		VM：18650*2，串，8.4V
		AO1：M1+
		AO2：M1-
		BO1：M2+
		BO2：M2-
	蓝牙串口
		PA9：TX
		PA10：RX
		
	避障
		PB1
	循迹
		PB10
		PB11
	舵机
		PB0（TIM3CH3）
	按键
		PA4
		PA5

*/

#include "stm32f10x.h"                  // Device header

#include "Delay.h"
#include "Serial.h"
#include "Motor.h"
#include "Infrared.h"

#include "Serial_Control.h"
#include "Avoid_Obstacle.h"

int main(void)
{			
	Serial_Init();
	Motor_Init();	
	Infrared_Init();
	
	while(1)
	{
		Serial_Control();				// 蓝牙串口控制电机
		
		Avoid_Obstacle();				// 红外避障
	}
}
