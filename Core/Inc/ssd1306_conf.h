/**
 * Private configuration file for the SSD1306 library.
 * This project is configured for GD32F103CBT6, I2C and the selected fonts.
 */

#ifndef __SSD1306_CONF_H__
#define __SSD1306_CONF_H__

// GD32F10x is selected by compiler define GD32F10X_MD.

// Choose a bus
#define SSD1306_USE_I2C
//#define SSD1306_USE_SPI

// I2C1 configuration. Pins are in board.c: PB10=SCL, PB11=SDA.
#define SSD1306_I2C_ADDR        (0x3C << 1)
#define SSD1306_I2C_ADDR_ALT    (0x3D << 1)

// SPI Configuration
//#define SSD1306_SPI_PORT        hspi1
//#define SSD1306_CS_Port         OLED_CS_GPIO_Port
//#define SSD1306_CS_Pin          OLED_CS_Pin
//#define SSD1306_DC_Port         OLED_DC_GPIO_Port
//#define SSD1306_DC_Pin          OLED_DC_Pin
//#define SSD1306_Reset_Port      OLED_Res_GPIO_Port
//#define SSD1306_Reset_Pin       OLED_Res_Pin

// Mirror the screen if needed
// #define SSD1306_MIRROR_VERT
// #define SSD1306_MIRROR_HORIZ

// Set inverse color if needed
// # define SSD1306_INVERSE_COLOR

// Include only needed fonts
#define SSD1306_INCLUDE_FONT_6x8
#define SSD1306_INCLUDE_FONT_7x10
#define SSD1306_INCLUDE_FONT_11x18
#define SSD1306_INCLUDE_FONT_16x26

#define SSD1306_INCLUDE_FONT_16x24

#define SSD1306_INCLUDE_FONT_16x15

// The width of the screen can be set using this
// define. The default value is 128.
 #define SSD1306_WIDTH           128

// If your screen horizontal axis does not start
// in column 0 you can use this define to
// adjust the horizontal offset
// #define SSD1306_X_OFFSET

// The height can be changed as well if necessary.
// EP0096WTAN004A is used as a 0.96 inch 128x64 OLED module.
#define SSD1306_HEIGHT          64

#endif /* __SSD1306_CONF_H__ */
