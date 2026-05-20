#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

extern int main(void);
extern void SystemInit(void);

void Reset_Handler(void);
void Default_Handler(void);

#define WEAK_ALIAS(name) void name(void) __attribute__((weak, alias("Default_Handler")))

WEAK_ALIAS(NMI_Handler);
WEAK_ALIAS(HardFault_Handler);
WEAK_ALIAS(MemManage_Handler);
WEAK_ALIAS(BusFault_Handler);
WEAK_ALIAS(UsageFault_Handler);
WEAK_ALIAS(SVC_Handler);
WEAK_ALIAS(DebugMon_Handler);
WEAK_ALIAS(PendSV_Handler);
WEAK_ALIAS(SysTick_Handler);
WEAK_ALIAS(WWDGT_IRQHandler);
WEAK_ALIAS(LVD_IRQHandler);
WEAK_ALIAS(TAMPER_IRQHandler);
WEAK_ALIAS(RTC_IRQHandler);
WEAK_ALIAS(FMC_IRQHandler);
WEAK_ALIAS(RCU_CTC_IRQHandler);
WEAK_ALIAS(EXTI0_IRQHandler);
WEAK_ALIAS(EXTI1_IRQHandler);
WEAK_ALIAS(EXTI2_IRQHandler);
WEAK_ALIAS(EXTI3_IRQHandler);
WEAK_ALIAS(EXTI4_IRQHandler);
WEAK_ALIAS(DMA0_Channel0_IRQHandler);
WEAK_ALIAS(DMA0_Channel1_IRQHandler);
WEAK_ALIAS(DMA0_Channel2_IRQHandler);
WEAK_ALIAS(DMA0_Channel3_IRQHandler);
WEAK_ALIAS(DMA0_Channel4_IRQHandler);
WEAK_ALIAS(DMA0_Channel5_IRQHandler);
WEAK_ALIAS(DMA0_Channel6_IRQHandler);
WEAK_ALIAS(ADC0_1_IRQHandler);
WEAK_ALIAS(USBD_HP_CAN0_TX_IRQHandler);
WEAK_ALIAS(USBD_LP_CAN0_RX0_IRQHandler);
WEAK_ALIAS(CAN0_RX1_IRQHandler);
WEAK_ALIAS(CAN0_EWMC_IRQHandler);
WEAK_ALIAS(EXTI5_9_IRQHandler);
WEAK_ALIAS(TIMER0_BRK_IRQHandler);
WEAK_ALIAS(TIMER0_UP_IRQHandler);
WEAK_ALIAS(TIMER0_TRG_CMT_IRQHandler);
WEAK_ALIAS(TIMER0_Channel_IRQHandler);
WEAK_ALIAS(TIMER1_IRQHandler);
WEAK_ALIAS(TIMER2_IRQHandler);
WEAK_ALIAS(TIMER3_IRQHandler);
WEAK_ALIAS(I2C0_EV_IRQHandler);
WEAK_ALIAS(I2C0_ER_IRQHandler);
WEAK_ALIAS(I2C1_EV_IRQHandler);
WEAK_ALIAS(I2C1_ER_IRQHandler);
WEAK_ALIAS(SPI0_IRQHandler);
WEAK_ALIAS(SPI1_IRQHandler);
WEAK_ALIAS(USART0_IRQHandler);
WEAK_ALIAS(USART1_IRQHandler);
WEAK_ALIAS(USART2_IRQHandler);
WEAK_ALIAS(EXTI10_15_IRQHandler);
WEAK_ALIAS(RTC_Alarm_IRQHandler);
WEAK_ALIAS(USBD_WKUP_IRQHandler);

__attribute__((section(".isr_vector"), used))
void (* const g_pfnVectors[])(void) = {
    (void (*)(void))(&_estack),
    Reset_Handler,
    NMI_Handler,
    HardFault_Handler,
    MemManage_Handler,
    BusFault_Handler,
    UsageFault_Handler,
    0,
    0,
    0,
    0,
    SVC_Handler,
    DebugMon_Handler,
    0,
    PendSV_Handler,
    SysTick_Handler,
    WWDGT_IRQHandler,
    LVD_IRQHandler,
    TAMPER_IRQHandler,
    RTC_IRQHandler,
    FMC_IRQHandler,
    RCU_CTC_IRQHandler,
    EXTI0_IRQHandler,
    EXTI1_IRQHandler,
    EXTI2_IRQHandler,
    EXTI3_IRQHandler,
    EXTI4_IRQHandler,
    DMA0_Channel0_IRQHandler,
    DMA0_Channel1_IRQHandler,
    DMA0_Channel2_IRQHandler,
    DMA0_Channel3_IRQHandler,
    DMA0_Channel4_IRQHandler,
    DMA0_Channel5_IRQHandler,
    DMA0_Channel6_IRQHandler,
    ADC0_1_IRQHandler,
    USBD_HP_CAN0_TX_IRQHandler,
    USBD_LP_CAN0_RX0_IRQHandler,
    CAN0_RX1_IRQHandler,
    CAN0_EWMC_IRQHandler,
    EXTI5_9_IRQHandler,
    TIMER0_BRK_IRQHandler,
    TIMER0_UP_IRQHandler,
    TIMER0_TRG_CMT_IRQHandler,
    TIMER0_Channel_IRQHandler,
    TIMER1_IRQHandler,
    TIMER2_IRQHandler,
    TIMER3_IRQHandler,
    I2C0_EV_IRQHandler,
    I2C0_ER_IRQHandler,
    I2C1_EV_IRQHandler,
    I2C1_ER_IRQHandler,
    SPI0_IRQHandler,
    SPI1_IRQHandler,
    USART0_IRQHandler,
    USART1_IRQHandler,
    USART2_IRQHandler,
    EXTI10_15_IRQHandler,
    RTC_Alarm_IRQHandler,
    USBD_WKUP_IRQHandler
};

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata) {
        *dst++ = *src++;
    }

    for (dst = &_sbss; dst < &_ebss;) {
        *dst++ = 0U;
    }

    SystemInit();
    (void)main();

    while (1) {
    }
}

void Default_Handler(void)
{
    while (1) {
    }
}
