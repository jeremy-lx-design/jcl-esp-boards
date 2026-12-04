/*
 * Freenove ESP32-S3 Display 2.8" (FNK0104A/B): 240x320 ILI9341 IPS LCD on SPI,
 * shown landscape (320x240); FT6336U capacitive touch (FNK0104B), WS2812 LED,
 * BOOT button. Pins from Freenove's TFT_eSPI setup and sketches. Included by
 * jcl_board.h. sdkconfig part (flash size, PSRAM): boards/freenove-s3-28.defaults.
 */
#pragma once

#define JCL_BOARD_ILI9341 1

/* ILI9341 SPI panel; reset is tied to the chip reset */
#define JCL_BOARD_LCD_CLK  12
#define JCL_BOARD_LCD_MOSI 11
#define JCL_BOARD_LCD_CS   10
#define JCL_BOARD_LCD_DC   46
#define JCL_BOARD_LCD_RST  -1
#define JCL_BOARD_LCD_BL   45 /* active high */

/* touch I2C (FT6336U at 0x38), probed at boot: absent on the FNK0104A */
#define JCL_BOARD_I2C_SDA   16
#define JCL_BOARD_I2C_SCL   15
#define JCL_BOARD_TOUCH_FT  1
#define JCL_BOARD_TOUCH_RST 18
/*
 * FT6336U reports portrait (240x320), matching the panel with MADCTL MX
 * (Freenove's rotation 0). The driver shows landscape with MV only, so panel
 * x is the touch y and panel y is the touch x, mirrored.
 */
#define JCL_BOARD_TOUCH_W       320
#define JCL_BOARD_TOUCH_H       240
#define JCL_BOARD_TOUCH_SWAP_XY 1
#define JCL_BOARD_TOUCH_INV_X   0
#define JCL_BOARD_TOUCH_INV_Y   1

#ifndef JCL_BOARD_LED_GPIO
#define JCL_BOARD_LED_GPIO 42
#endif
#ifndef JCL_BOARD_BUTTON_GPIO
#define JCL_BOARD_BUTTON_GPIO 0
#endif
