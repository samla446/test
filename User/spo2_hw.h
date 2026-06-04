#ifndef __SPO2_HW_H
#define __SPO2_HW_H

#include "stm32f10x.h"

/* 红光/红外片选低电平有效，若实测相反改为 0 */
#define SPO2_LED_ACTIVE_LOW  1

void Spo2Hw_Init(void);
void Spo2Hw_RedOn(void);
void Spo2Hw_IrOn(void);
void Spo2Hw_LedsOff(void);
void Spo2Hw_UartSendChar(char ch);
void Spo2Hw_UartSendString(const char *str);
void Spo2Hw_DelayMs(uint32_t ms);

#endif
