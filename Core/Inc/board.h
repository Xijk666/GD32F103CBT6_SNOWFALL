#ifndef BOARD_H
#define BOARD_H

#include <stddef.h>
#include <stdint.h>

void board_init(void);
uint32_t board_millis(void);
void board_delay_ms(uint32_t delay_ms);

int board_i2c_mem_write(uint8_t device_addr, uint8_t mem_addr,
                        const uint8_t *data, size_t len);
int board_i2c_mem_read(uint8_t device_addr, uint8_t mem_addr,
                       uint8_t *data, size_t len);
int board_i2c_device_ready(uint8_t device_addr);

int16_t board_encoder_get(void);
void board_encoder_set(int16_t value);
uint8_t board_button_pressed(void);

void Error_Handler(void);

#endif
