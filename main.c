#include "stm32f10x.h"                  // Device header
#include "hc_sr04.h"
#include "OLED.h"
#include "PWM.h"

uint32_t total_time;
uint8_t distance=0;
uint8_t measure_done=0;

int time=0;

int main(void)
{
	OLED_Init();
	hc_sr04_Init();
	PWM_Init(4000,18);
	
	OLED_ShowString(1,1,"Distance:");
	OLED_ShowString(3,1,"cm");
	
	while(1)
	{
		hc_sr04_trig();
		OLED_ShowNum(2,5,time,4); 
		if(measure_done)
		{
			distance = total_time*0.017;
			OLED_ShowNum(2,1,distance,2);
			measure_done = 0;
		}
		if(time >= 3999)
			time=0;
		LED_breath(time);
	}
}

void TIM3_IRQHandler(void)
{
		if(distance <= 10)
			time += 90;
		else
			time += 100-distance; //当距离小于10cm，自增固定数值；当距离大于10cm，根据距离自增。
		
	if(TIM_GetITStatus(TIM3,TIM_IT_CC2) != RESET)
	{
		static uint8_t state;
		static uint32_t start;
			if(state == 0)
			{
				state=1;
				start = TIM_GetCapture2(TIM3);
				TIM3->CCER |= TIM_CCER_CC2P;
			}
			else if(state == 1)
			{
				state=0;
				uint32_t over=TIM_GetCapture2(TIM3);
				total_time = over - start;
				TIM3->CCER &= ~TIM_CCER_CC2P;
				measure_done = 1;
			}
			TIM_ClearITPendingBit(TIM3,TIM_IT_CC2);
	}
}