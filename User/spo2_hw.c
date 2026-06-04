#include "spo2_hw.h"

#define SPO2_RED_PORT      GPIOB
#define SPO2_RED_PIN       GPIO_Pin_7
#define SPO2_IR_PORT       GPIOB
#define SPO2_IR_PIN        GPIO_Pin_6

static void Spo2Hw_GpioInit(void);
static void Spo2Hw_Usart1Init(void);
static void Spo2Hw_SetRed(uint8_t on);
static void Spo2Hw_SetIr(uint8_t on);

void Spo2Hw_Init(void)
{
    SystemInit();
    Spo2Hw_GpioInit();
    Spo2Hw_Usart1Init();
    Spo2Hw_LedsOff();
}

void Spo2Hw_RedOn(void)
{
    Spo2Hw_SetIr(0);
    Spo2Hw_SetRed(1);
}

void Spo2Hw_IrOn(void)
{
    Spo2Hw_SetRed(0);
    Spo2Hw_SetIr(1);
}

void Spo2Hw_LedsOff(void)
{
    Spo2Hw_SetRed(0);
    Spo2Hw_SetIr(0);
}

void Spo2Hw_UartSendChar(char ch)
{
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET) {
    }
    USART_SendData(USART1, (uint16_t)ch);
}

void Spo2Hw_UartSendString(const char *str)
{
    while (*str != '\0') {
        if (*str == '\n') {
            Spo2Hw_UartSendChar('\r');
        }
        Spo2Hw_UartSendChar(*str++);
    }
}

void Spo2Hw_DelayMs(uint32_t ms)
{
    while (ms-- > 0) {
        SysTick->LOAD = (SystemCoreClock / 1000U) - 1U;
        SysTick->VAL = 0U;
        SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;
        while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0U) {
        }
        SysTick->CTRL = 0U;
    }
}

static void Spo2Hw_GpioInit(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |
                           RCC_APB2Periph_GPIOB |
                           RCC_APB2Periph_AFIO,
                           ENABLE);

    /* PB6/PB7 控制红外和红光片选 */
    gpio.GPIO_Pin = SPO2_IR_PIN | SPO2_RED_PIN;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    gpio.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOB, &gpio);

    /* USART1: PA9=TX, PA10=RX */
    gpio.GPIO_Pin = GPIO_Pin_9;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    gpio.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &gpio);

    gpio.GPIO_Pin = GPIO_Pin_10;
    gpio.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &gpio);
}

static void Spo2Hw_Usart1Init(void)
{
    USART_InitTypeDef usart;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

    usart.USART_BaudRate = 115200;
    usart.USART_WordLength = USART_WordLength_8b;
    usart.USART_StopBits = USART_StopBits_1;
    usart.USART_Parity = USART_Parity_No;
    usart.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    usart.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART1, &usart);
    USART_Cmd(USART1, ENABLE);
}

static void Spo2Hw_SetRed(uint8_t on)
{
#if SPO2_LED_ACTIVE_LOW
    GPIO_WriteBit(SPO2_RED_PORT, SPO2_RED_PIN, on ? Bit_RESET : Bit_SET);
#else
    GPIO_WriteBit(SPO2_RED_PORT, SPO2_RED_PIN, on ? Bit_SET : Bit_RESET);
#endif
}

static void Spo2Hw_SetIr(uint8_t on)
{
#if SPO2_LED_ACTIVE_LOW
    GPIO_WriteBit(SPO2_IR_PORT, SPO2_IR_PIN, on ? Bit_RESET : Bit_SET);
#else
    GPIO_WriteBit(SPO2_IR_PORT, SPO2_IR_PIN, on ? Bit_SET : Bit_RESET);
#endif
}
