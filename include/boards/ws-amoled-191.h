/*
 * Waveshare ESP32-S3-AMOLED-1.91: 536x240 RM67162 AMOLED on QSPI, FT3168 touch
 * (probed at boot), BOOT button, no RGB LED. Included by jcl_board.h.
 * sdkconfig part (flash size, PSRAM): boards/ws-amoled-191.defaults.
 */
#pragma once

#define JCL_BOARD_RM67162 1

/* RM67162 QSPI panel */
#define JCL_BOARD_LCD_CS  6
#define JCL_BOARD_LCD_CLK 47
#define JCL_BOARD_LCD_D0  18
#define JCL_BOARD_LCD_D1  7
#define JCL_BOARD_LCD_D2  48
#define JCL_BOARD_LCD_D3  5
#define JCL_BOARD_LCD_RST 17

/* shared I2C (IMU, touch) */
#define JCL_BOARD_I2C_SDA 40
#define JCL_BOARD_I2C_SCL 39

/* FT3168 touch at 0x38, probed at boot; reports portrait, mapped as Waveshare's demo */
#define JCL_BOARD_TOUCH_FT      1
#define JCL_BOARD_TOUCH_W       536
#define JCL_BOARD_TOUCH_H       240
#define JCL_BOARD_TOUCH_SWAP_XY 1
#define JCL_BOARD_TOUCH_INV_X   0
#define JCL_BOARD_TOUCH_INV_Y   1

#ifndef JCL_BOARD_BUTTON_GPIO
#define JCL_BOARD_BUTTON_GPIO 0
#endif
