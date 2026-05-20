#include "main.h"

#include "gd32f10x_timer.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"

#include <math.h>
#include <stdlib.h>

#define MPU6050_ADDR          (0x68U << 1)
#define MPU6050_PWR_MGMT_1    0x6BU
#define MPU6050_ACCEL_XOUT_H  0x3BU
#define MPU6050_GYRO_XOUT_H   0x43U

#define MAX_SNOWFLAKES 100U
#define MIN_SNOWFLAKES 5U
#define SCREEN_WIDTH SSD1306_WIDTH
#define SCREEN_HEIGHT SSD1306_HEIGHT
#define SNOW_SPEED_BASE 2.00f
#define SNOW_SPEED_STEP 0.5f
#define SNOW_SPEED_VARIANTS 10U
#define SNOW_FRAME_STEP_SCALE 0.5f
#define MAIN_LOOP_IDLE_DELAY_MS 1U

typedef enum {
    SNOW_DOT = 0,
    SNOW_STAR = 1
} SnowType;

typedef struct {
    float x;
    float y;
    float speed;
    uint8_t active;
    uint8_t size;
} Snowflake;

static Snowflake snowflakes[MAX_SNOWFLAKES];
static uint8_t num_active_flakes = 30U;
static SnowType snow_type = SNOW_DOT;
static float wind_offset = 0.0f;
static uint8_t shake_detected = 0U;

static int16_t accel_x;
static int16_t accel_y;
static int16_t accel_z;
static int16_t gyro_x;
static int16_t gyro_y;
static int16_t gyro_z;
static int16_t accel_x_prev = 0;

volatile uint8_t update_flag = 0U;

static void MPU6050_Init(void);
static void MPU6050_Read(void);
static uint8_t MPU6050_DetectShake(void);
static void Snow_Init(void);
static void Snow_Update(void);
static void Snow_Render(void);
static void Snow_AddFlake(void);
static void Snow_DrawSnowflake(uint8_t x, uint8_t y, SnowType type, uint8_t size);
static void Show_LoadingScreen(void);

int main(void)
{
    board_init();

    board_delay_ms(100U);

    ssd1306_Init();
    ssd1306_Fill(Black);
    ssd1306_UpdateScreen();

    MPU6050_Init();

    srand(board_millis());
    Snow_Init();

    Show_LoadingScreen();

    int16_t last_encoder = 30;
    uint8_t last_button = 0U;

    while (1) {
        int16_t encoder_val = board_encoder_get();
        if (encoder_val != last_encoder) {
            if (encoder_val < (int16_t)MIN_SNOWFLAKES) {
                num_active_flakes = MIN_SNOWFLAKES;
                board_encoder_set(MIN_SNOWFLAKES);
            } else if (encoder_val > (int16_t)MAX_SNOWFLAKES) {
                num_active_flakes = MAX_SNOWFLAKES;
                board_encoder_set(MAX_SNOWFLAKES);
            } else {
                num_active_flakes = (uint8_t)encoder_val;
            }

            last_encoder = (int16_t)num_active_flakes;
        }

        uint8_t button_now = board_button_pressed();
        if (button_now && !last_button) {
            snow_type = (snow_type == SNOW_DOT) ? SNOW_STAR : SNOW_DOT;
            board_delay_ms(200U);
        }
        last_button = button_now;

        MPU6050_Read();

        if (MPU6050_DetectShake()) {
            shake_detected = 1U;
            num_active_flakes = MIN_SNOWFLAKES +
                (uint8_t)(rand() % (MAX_SNOWFLAKES - MIN_SNOWFLAKES));
            board_encoder_set(num_active_flakes);

            for (uint8_t i = 0U; i < MAX_SNOWFLAKES; ++i) {
                snowflakes[i].active = 0U;
            }
        }

        if (update_flag) {
            update_flag = 0U;
            Snow_Update();
            Snow_Render();
        }

        board_delay_ms(MAIN_LOOP_IDLE_DELAY_MS);
    }
}

static void MPU6050_Init(void)
{
    uint8_t data = 0x00U;
    (void)board_i2c_mem_write(MPU6050_ADDR, MPU6050_PWR_MGMT_1, &data, 1U);
    board_delay_ms(100U);
}

static void MPU6050_Read(void)
{
    uint8_t data[14] = {0};

    if (board_i2c_mem_read(MPU6050_ADDR, MPU6050_ACCEL_XOUT_H, data, sizeof(data)) != 0) {
        return;
    }

    accel_x = (int16_t)((data[0] << 8) | data[1]);
    accel_y = (int16_t)((data[2] << 8) | data[3]);
    accel_z = (int16_t)((data[4] << 8) | data[5]);

    gyro_x = (int16_t)((data[8] << 8) | data[9]);
    gyro_y = (int16_t)((data[10] << 8) | data[11]);
    gyro_z = (int16_t)((data[12] << 8) | data[13]);
}

static uint8_t MPU6050_DetectShake(void)
{
    static uint32_t last_shake = 0U;
    uint32_t now = board_millis();

    if ((now - last_shake) < 1000U) {
        return 0U;
    }

    int16_t accel_diff = (int16_t)abs(accel_x - accel_x_prev);
    accel_x_prev = accel_x;

    if ((accel_diff > 8000) || (abs(gyro_x) > 15000) ||
        (abs(gyro_y) > 15000) || (abs(gyro_z) > 15000)) {
        last_shake = now;
        return 1U;
    }

    return 0U;
}

static void Snow_Init(void)
{
    for (uint8_t i = 0U; i < MAX_SNOWFLAKES; ++i) {
        snowflakes[i].active = 0U;
        snowflakes[i].y = -10.0f;
    }
}

static void Snow_Update(void)
{
    uint8_t active_count = 0U;
    for (uint8_t i = 0U; i < MAX_SNOWFLAKES; ++i) {
        if (snowflakes[i].active) {
            ++active_count;
        }
    }

    while (active_count < num_active_flakes) {
        Snow_AddFlake();
        ++active_count;
    }

    wind_offset += 0.1f * SNOW_FRAME_STEP_SCALE;
    if (wind_offset > 6.28f) {
        wind_offset = 0.0f;
    }

    for (uint8_t i = 0U; i < MAX_SNOWFLAKES; ++i) {
        if (!snowflakes[i].active) {
            continue;
        }

        snowflakes[i].y += snowflakes[i].speed * SNOW_FRAME_STEP_SCALE;
        snowflakes[i].x += sinf(wind_offset + (float)i * 0.5f) * 0.3f * SNOW_FRAME_STEP_SCALE;

        if (snowflakes[i].y > (float)(SCREEN_HEIGHT + 5U)) {
            snowflakes[i].active = 0U;
        }
        if (snowflakes[i].x < 0.0f) {
            snowflakes[i].x = (float)(SCREEN_WIDTH - 1U);
        }
        if (snowflakes[i].x >= (float)SCREEN_WIDTH) {
            snowflakes[i].x = 0.0f;
        }
    }
}

static void Snow_AddFlake(void)
{
    for (uint8_t i = 0U; i < MAX_SNOWFLAKES; ++i) {
        if (!snowflakes[i].active) {
            snowflakes[i].active = 1U;
            snowflakes[i].x = (float)(rand() % SCREEN_WIDTH);
            snowflakes[i].y = -(float)(rand() % 10);
            snowflakes[i].speed = SNOW_SPEED_BASE +
                                   (float)(rand() % SNOW_SPEED_VARIANTS) * SNOW_SPEED_STEP;
            snowflakes[i].size = (uint8_t)(rand() % 3);
            break;
        }
    }
}

static void Snow_DrawSnowflake(uint8_t x, uint8_t y, SnowType type, uint8_t size)
{
    if ((x >= SCREEN_WIDTH) || (y >= SCREEN_HEIGHT)) {
        return;
    }

    if (type == SNOW_DOT) {
        ssd1306_DrawPixel(x, y, White);

        if (size >= 1U) {
            if ((x + 1U) < SCREEN_WIDTH) {
                ssd1306_DrawPixel((uint8_t)(x + 1U), y, White);
            }
            if ((y + 1U) < SCREEN_HEIGHT) {
                ssd1306_DrawPixel(x, (uint8_t)(y + 1U), White);
            }
            if (((x + 1U) < SCREEN_WIDTH) && ((y + 1U) < SCREEN_HEIGHT)) {
                ssd1306_DrawPixel((uint8_t)(x + 1U), (uint8_t)(y + 1U), White);
            }
        }

        if (size >= 2U) {
            if (x > 0U) {
                ssd1306_DrawPixel((uint8_t)(x - 1U), y, White);
            }
            if ((x + 2U) < SCREEN_WIDTH) {
                ssd1306_DrawPixel((uint8_t)(x + 2U), y, White);
            }
            if ((y > 0U) && ((x + 1U) < SCREEN_WIDTH)) {
                ssd1306_DrawPixel((uint8_t)(x + 1U), (uint8_t)(y - 1U), White);
            }
            if (((y + 2U) < SCREEN_HEIGHT) && ((x + 1U) < SCREEN_WIDTH)) {
                ssd1306_DrawPixel((uint8_t)(x + 1U), (uint8_t)(y + 2U), White);
            }
        }
    } else {
        ssd1306_DrawPixel(x, y, White);

        if (x > 0U) {
            ssd1306_DrawPixel((uint8_t)(x - 1U), y, White);
        }
        if ((x + 1U) < SCREEN_WIDTH) {
            ssd1306_DrawPixel((uint8_t)(x + 1U), y, White);
        }
        if (y > 0U) {
            ssd1306_DrawPixel(x, (uint8_t)(y - 1U), White);
        }
        if ((y + 1U) < SCREEN_HEIGHT) {
            ssd1306_DrawPixel(x, (uint8_t)(y + 1U), White);
        }

        if (size >= 1U) {
            if ((x > 0U) && (y > 0U)) {
                ssd1306_DrawPixel((uint8_t)(x - 1U), (uint8_t)(y - 1U), White);
            }
            if (((x + 1U) < SCREEN_WIDTH) && (y > 0U)) {
                ssd1306_DrawPixel((uint8_t)(x + 1U), (uint8_t)(y - 1U), White);
            }
            if ((x > 0U) && ((y + 1U) < SCREEN_HEIGHT)) {
                ssd1306_DrawPixel((uint8_t)(x - 1U), (uint8_t)(y + 1U), White);
            }
            if (((x + 1U) < SCREEN_WIDTH) && ((y + 1U) < SCREEN_HEIGHT)) {
                ssd1306_DrawPixel((uint8_t)(x + 1U), (uint8_t)(y + 1U), White);
            }
        }

        if (size >= 2U) {
            if (x > 1U) {
                ssd1306_DrawPixel((uint8_t)(x - 2U), y, White);
            }
            if ((x + 2U) < SCREEN_WIDTH) {
                ssd1306_DrawPixel((uint8_t)(x + 2U), y, White);
            }
            if (y > 1U) {
                ssd1306_DrawPixel(x, (uint8_t)(y - 2U), White);
            }
            if ((y + 2U) < SCREEN_HEIGHT) {
                ssd1306_DrawPixel(x, (uint8_t)(y + 2U), White);
            }
        }
    }
}

static void Show_LoadingScreen(void)
{
    for (uint8_t frame = 0U; frame <= 24U; ++frame) {
        uint8_t fill_width = (uint8_t)((frame * 42U) / 24U);

        ssd1306_Fill(Black);
        ssd1306_SetCursor(25, 8);
        ssd1306_WriteString("SNOWFALL", Font_7x10, White);
        ssd1306_DrawRectangle(42U, 37U, 85U, 42U, White);
        if (fill_width > 0U) {
            ssd1306_FillRectangle(43U, 38U, (uint8_t)(42U + fill_width), 41U, White);
        }
        ssd1306_UpdateScreen();
        board_delay_ms(80U);
    }
}

static void Snow_Render(void)
{
    ssd1306_Fill(Black);

    for (uint8_t i = 0U; i < MAX_SNOWFLAKES; ++i) {
        if (snowflakes[i].active) {
            Snow_DrawSnowflake((uint8_t)snowflakes[i].x,
                               (uint8_t)snowflakes[i].y,
                               snow_type,
                               snowflakes[i].size);
        }
    }

    if (shake_detected) {
        shake_detected = 0U;
    }

    ssd1306_UpdateScreen();
}

void TIMER2_IRQHandler(void)
{
    if (timer_interrupt_flag_get(TIMER2, TIMER_INT_UP) == SET) {
        timer_interrupt_flag_clear(TIMER2, TIMER_INT_UP);
        update_flag = 1U;
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1) {
    }
}
