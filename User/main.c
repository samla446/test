#include "stm32f10x.h"
#include "spo2_hw.h"

int main(void)
{
    Spo2Hw_Init();
    Spo2Hw_UartSendString("SPO2 LED TEST\r\n");
    Spo2Hw_UartSendString("PB7=RED_CS, PB6=IR_CS, active low\r\n");

    while (1) {
        Spo2Hw_RedOn();
        Spo2Hw_UartSendString("RED ON\r\n");
        Spo2Hw_DelayMs(1000);

        Spo2Hw_IrOn();
        Spo2Hw_UartSendString("IR ON\r\n");
        Spo2Hw_DelayMs(1000);

        Spo2Hw_LedsOff();
        Spo2Hw_UartSendString("LED OFF\r\n");
        Spo2Hw_DelayMs(500);
    }
}
