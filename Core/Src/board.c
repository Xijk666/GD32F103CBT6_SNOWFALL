#include "board.h"

#include "gd32f10x_gpio.h"
#include "gd32f10x_i2c.h"
#include "gd32f10x_misc.h"
#include "gd32f10x_rcu.h"
#include "gd32f10x_timer.h"

extern uint32_t SystemCoreClock;

#define I2C_TIMEOUT_MS 100U
#define I2C_BUS I2C1
#define I2C_GPIO_PORT GPIOB
#define I2C_SCL_PIN GPIO_PIN_10
#define I2C_SDA_PIN GPIO_PIN_11
#define I2C_RECOVERY_DELAY_CYCLES 300U
#define OLED_I2C_SPEED_HZ 400000U

static volatile uint32_t tick_ms;

static void short_delay(void)
{
    for (volatile uint32_t i = 0U; i < I2C_RECOVERY_DELAY_CYCLES; ++i) {
        __NOP();
    }
}

static void i2c_clear_error_flags(void)
{
    if (i2c_flag_get(I2C_BUS, I2C_FLAG_AERR) == SET) {
        i2c_flag_clear(I2C_BUS, I2C_FLAG_AERR);
    }
    if (i2c_flag_get(I2C_BUS, I2C_FLAG_BERR) == SET) {
        i2c_flag_clear(I2C_BUS, I2C_FLAG_BERR);
    }
    if (i2c_flag_get(I2C_BUS, I2C_FLAG_LOSTARB) == SET) {
        i2c_flag_clear(I2C_BUS, I2C_FLAG_LOSTARB);
    }
    if (i2c_flag_get(I2C_BUS, I2C_FLAG_OUERR) == SET) {
        i2c_flag_clear(I2C_BUS, I2C_FLAG_OUERR);
    }
    if (i2c_flag_get(I2C_BUS, I2C_FLAG_PECERR) == SET) {
        i2c_flag_clear(I2C_BUS, I2C_FLAG_PECERR);
    }
    if (i2c_flag_get(I2C_BUS, I2C_FLAG_SMBTO) == SET) {
        i2c_flag_clear(I2C_BUS, I2C_FLAG_SMBTO);
    }
}

static uint8_t i2c_error_seen(void)
{
    return (i2c_flag_get(I2C_BUS, I2C_FLAG_AERR) == SET) ||
           (i2c_flag_get(I2C_BUS, I2C_FLAG_BERR) == SET) ||
           (i2c_flag_get(I2C_BUS, I2C_FLAG_LOSTARB) == SET) ||
           (i2c_flag_get(I2C_BUS, I2C_FLAG_OUERR) == SET) ||
           (i2c_flag_get(I2C_BUS, I2C_FLAG_PECERR) == SET) ||
           (i2c_flag_get(I2C_BUS, I2C_FLAG_SMBTO) == SET);
}

static int i2c_wait_flag(i2c_flag_enum flag, FlagStatus status, uint32_t timeout_ms)
{
    uint32_t start = board_millis();

    while (i2c_flag_get(I2C_BUS, flag) != status) {
        if (i2c_error_seen()) {
            return -1;
        }
        if ((board_millis() - start) >= timeout_ms) {
            return -1;
        }
    }

    return 0;
}

static void i2c_abort_transfer(void)
{
    i2c_stop_on_bus(I2C_BUS);
    i2c_clear_error_flags();
    i2c_ack_config(I2C_BUS, I2C_ACK_ENABLE);
}

static void i2c_bus_recover_gpio(void)
{
    i2c_disable(I2C_BUS);

    gpio_bit_set(I2C_GPIO_PORT, I2C_SCL_PIN | I2C_SDA_PIN);
    gpio_init(I2C_GPIO_PORT, GPIO_MODE_OUT_OD, GPIO_OSPEED_50MHZ,
              I2C_SCL_PIN | I2C_SDA_PIN);
    short_delay();

    for (uint8_t i = 0U; (i < 9U) && (gpio_input_bit_get(I2C_GPIO_PORT, I2C_SDA_PIN) == RESET); ++i) {
        gpio_bit_reset(I2C_GPIO_PORT, I2C_SCL_PIN);
        short_delay();
        gpio_bit_set(I2C_GPIO_PORT, I2C_SCL_PIN);
        short_delay();
    }

    gpio_bit_reset(I2C_GPIO_PORT, I2C_SDA_PIN);
    short_delay();
    gpio_bit_set(I2C_GPIO_PORT, I2C_SCL_PIN);
    short_delay();
    gpio_bit_set(I2C_GPIO_PORT, I2C_SDA_PIN);
    short_delay();

    gpio_init(I2C_GPIO_PORT, GPIO_MODE_AF_OD, GPIO_OSPEED_50MHZ,
              I2C_SCL_PIN | I2C_SDA_PIN);
}

static void clocks_init(void)
{
    SystemCoreClockUpdate();
    SysTick_Config(SystemCoreClock / 1000U);

    nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);

    rcu_periph_clock_enable(RCU_AF);
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_I2C1);
    rcu_periph_clock_enable(RCU_TIMER1);
    rcu_periph_clock_enable(RCU_TIMER2);
}

static void gpio_init_all(void)
{
    gpio_init(GPIOA, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_0 | GPIO_PIN_1);
    gpio_init(GPIOA, GPIO_MODE_IPU, GPIO_OSPEED_2MHZ, GPIO_PIN_2);
}

static void i2c1_init(void)
{
    i2c_bus_recover_gpio();
    i2c_deinit(I2C_BUS);
    gpio_init(I2C_GPIO_PORT, GPIO_MODE_AF_OD, GPIO_OSPEED_50MHZ,
              I2C_SCL_PIN | I2C_SDA_PIN);
    i2c_clock_config(I2C_BUS, OLED_I2C_SPEED_HZ, I2C_DTCY_2);
    i2c_mode_addr_config(I2C_BUS, I2C_I2CMODE_ENABLE, I2C_ADDFORMAT_7BITS, 0U);
    i2c_ack_config(I2C_BUS, I2C_ACK_ENABLE);
    i2c_enable(I2C_BUS);
    i2c_clear_error_flags();
}

static void encoder_timer_init(void)
{
    timer_parameter_struct timer_initpara;
    timer_ic_parameter_struct ic_initpara;

    timer_deinit(TIMER1);
    timer_struct_para_init(&timer_initpara);
    timer_initpara.prescaler = 0U;
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection = TIMER_COUNTER_UP;
    timer_initpara.period = 65535U;
    timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
    timer_init(TIMER1, &timer_initpara);

    timer_channel_input_struct_para_init(&ic_initpara);
    ic_initpara.icpolarity = TIMER_IC_POLARITY_RISING;
    ic_initpara.icselection = TIMER_IC_SELECTION_DIRECTTI;
    ic_initpara.icprescaler = TIMER_IC_PSC_DIV1;
    ic_initpara.icfilter = 10U;

    timer_input_capture_config(TIMER1, TIMER_CH_0, &ic_initpara);
    timer_input_capture_config(TIMER1, TIMER_CH_1, &ic_initpara);
    timer_quadrature_decoder_mode_config(TIMER1, TIMER_ENCODER_MODE2,
                                         TIMER_IC_POLARITY_RISING,
                                         TIMER_IC_POLARITY_RISING);
    timer_counter_value_config(TIMER1, 30U);
    timer_enable(TIMER1);
}

static void frame_timer_init(void)
{
    timer_parameter_struct timer_initpara;

    timer_deinit(TIMER2);
    timer_struct_para_init(&timer_initpara);
    timer_initpara.prescaler = 10799U;          /* 108 MHz / 10800 = 10 kHz */
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection = TIMER_COUNTER_UP;
    timer_initpara.period = 49U;                /* 10 kHz / 50 = 200 Hz */
    timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
    timer_init(TIMER2, &timer_initpara);

    timer_interrupt_flag_clear(TIMER2, TIMER_INT_UP);
    timer_interrupt_enable(TIMER2, TIMER_INT_UP);
    nvic_irq_enable(TIMER2_IRQn, 2U, 0U);
    timer_enable(TIMER2);
}

void board_init(void)
{
    clocks_init();
    gpio_init_all();
    i2c1_init();
    encoder_timer_init();
    frame_timer_init();
}

uint32_t board_millis(void)
{
    return tick_ms;
}

void board_delay_ms(uint32_t delay_ms)
{
    uint32_t start = board_millis();

    while ((board_millis() - start) < delay_ms) {
    }
}

int board_i2c_device_ready(uint8_t device_addr)
{
    if (i2c_wait_flag(I2C_FLAG_I2CBSY, RESET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }

    i2c_start_on_bus(I2C_BUS);
    if (i2c_wait_flag(I2C_FLAG_SBSEND, SET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }

    i2c_master_addressing(I2C_BUS, device_addr & 0xFEU, I2C_TRANSMITTER);
    if (i2c_wait_flag(I2C_FLAG_ADDSEND, SET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }
    i2c_flag_clear(I2C_BUS, I2C_FLAG_ADDSEND);
    i2c_stop_on_bus(I2C_BUS);

    return 0;
}

int board_i2c_mem_write(uint8_t device_addr, uint8_t mem_addr,
                        const uint8_t *data, size_t len)
{
    if ((data == NULL) && (len > 0U)) {
        return -1;
    }

    if (i2c_wait_flag(I2C_FLAG_I2CBSY, RESET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }

    i2c_start_on_bus(I2C_BUS);
    if (i2c_wait_flag(I2C_FLAG_SBSEND, SET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }

    i2c_master_addressing(I2C_BUS, device_addr & 0xFEU, I2C_TRANSMITTER);
    if (i2c_wait_flag(I2C_FLAG_ADDSEND, SET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }
    i2c_flag_clear(I2C_BUS, I2C_FLAG_ADDSEND);

    if (i2c_wait_flag(I2C_FLAG_TBE, SET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }
    i2c_data_transmit(I2C_BUS, mem_addr);

    for (size_t i = 0U; i < len; ++i) {
        if (i2c_wait_flag(I2C_FLAG_TBE, SET, I2C_TIMEOUT_MS) != 0) {
            i2c_abort_transfer();
            return -1;
        }
        i2c_data_transmit(I2C_BUS, data[i]);
    }

    if (i2c_wait_flag(I2C_FLAG_BTC, SET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }
    i2c_stop_on_bus(I2C_BUS);

    return 0;
}

int board_i2c_mem_read(uint8_t device_addr, uint8_t mem_addr,
                       uint8_t *data, size_t len)
{
    if ((data == NULL) && (len > 0U)) {
        return -1;
    }

    if (len == 0U) {
        return 0;
    }

    if (i2c_wait_flag(I2C_FLAG_I2CBSY, RESET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }

    i2c_ack_config(I2C_BUS, I2C_ACK_ENABLE);
    i2c_start_on_bus(I2C_BUS);
    if (i2c_wait_flag(I2C_FLAG_SBSEND, SET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }

    i2c_master_addressing(I2C_BUS, device_addr & 0xFEU, I2C_TRANSMITTER);
    if (i2c_wait_flag(I2C_FLAG_ADDSEND, SET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }
    i2c_flag_clear(I2C_BUS, I2C_FLAG_ADDSEND);

    if (i2c_wait_flag(I2C_FLAG_TBE, SET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }
    i2c_data_transmit(I2C_BUS, mem_addr);
    if (i2c_wait_flag(I2C_FLAG_BTC, SET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }

    i2c_start_on_bus(I2C_BUS);
    if (i2c_wait_flag(I2C_FLAG_SBSEND, SET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }

    if (len == 1U) {
        i2c_ack_config(I2C_BUS, I2C_ACK_DISABLE);
    }

    i2c_master_addressing(I2C_BUS, (device_addr & 0xFEU) | 0x01U, I2C_RECEIVER);
    if (i2c_wait_flag(I2C_FLAG_ADDSEND, SET, I2C_TIMEOUT_MS) != 0) {
        i2c_abort_transfer();
        return -1;
    }
    i2c_flag_clear(I2C_BUS, I2C_FLAG_ADDSEND);

    for (size_t i = 0U; i < len; ++i) {
        if ((len - i) == 1U) {
            i2c_ack_config(I2C_BUS, I2C_ACK_DISABLE);
            i2c_stop_on_bus(I2C_BUS);
        }

        if (i2c_wait_flag(I2C_FLAG_RBNE, SET, I2C_TIMEOUT_MS) != 0) {
            i2c_abort_transfer();
            return -1;
        }
        data[i] = i2c_data_receive(I2C_BUS);
    }

    i2c_ack_config(I2C_BUS, I2C_ACK_ENABLE);
    return 0;
}

int16_t board_encoder_get(void)
{
    return (int16_t)timer_counter_read(TIMER1);
}

void board_encoder_set(int16_t value)
{
    timer_counter_value_config(TIMER1, (uint32_t)(uint16_t)value);
}

uint8_t board_button_pressed(void)
{
    return gpio_input_bit_get(GPIOA, GPIO_PIN_2) == RESET;
}

void SysTick_Handler(void)
{
    ++tick_ms;
}
