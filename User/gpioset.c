#include "stm32f10x.h"                  // Device header

void GPIOSET(uint32_t RCC_APB2Periph,GPIOMode_TypeDef Mode,uint16_t Pin,GPIOSpeed_TypeDef Speed,GPIO_TypeDef* GPIOx){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode =Mode; 
	GPIO_InitStructure.GPIO_Pin = Pin;
	GPIO_InitStructure.GPIO_Speed = Speed;
	GPIO_Init(GPIOx, &GPIO_InitStructure);
}
