#ifndef __PWM_H
#define __PWM_H

#include "stm32f10x.h" 

void PWM_Init(uint16_t ARR,uint16_t PSC);
void LED_breath(uint16_t Compare1);
	
#endif
