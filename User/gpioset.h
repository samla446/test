#ifndef __GPIOSET_H_
#define __GPIOSET_H_

void GPIOSET(uint32_t RCC_APB2Periph,GPIOMode_TypeDef Mode,uint16_t Pin,GPIOSpeed_TypeDef Speed,GPIO_TypeDef* GPIOx);
#endif