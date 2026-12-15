#ifndef __SERIAL_H		
#define __SERIAL_H

extern uint8_t Serial_RxData;		
extern volatile uint8_t Serial_RxFlag;	

void Serial_Init(void);

void Serial_ControlDirection(void);	

#endif
