/*
 * Espressif DevKitC: ESP32-S3-DevKitC-1 or ESP32-C6-DevKitC-1, WS2812 RGB LED,
 * BOOT button. Included by jcl_board.h; override any pin in jcl_config.h.
 *
 * Optional SSD1306 OLED: in jcl_config.h define JCL_BOARD_OLED 1, its I2C
 * pins JCL_BOARD_I2C_SDA / JCL_BOARD_I2C_SCL, and JCL_BOARD_OLED_H 64 for a
 * 128x64 module (default 128x32). Power it from 3V3, not a GPIO.
 */
#pragma once

#if CONFIG_IDF_TARGET_ESP32C6
#ifndef JCL_BOARD_LED_GPIO
#define JCL_BOARD_LED_GPIO 8
#endif
#ifndef JCL_BOARD_BUTTON_GPIO
#define JCL_BOARD_BUTTON_GPIO 9
#endif
#else
#ifndef JCL_BOARD_LED_GPIO
#define JCL_BOARD_LED_GPIO 48 /* DevKitC-1 v1.0; v1.1 uses 38 */
#endif
#ifndef JCL_BOARD_BUTTON_GPIO
#define JCL_BOARD_BUTTON_GPIO 0
#endif
#endif
