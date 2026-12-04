/*
 * jcl-esp-boards: what this board has, found at boot (board header + probing
 * for optional parts like touch or an OLED), and its pins.
 *
 * The board is picked at build time (jcl_board.cmake, -D JCL_BOARD=<id>) and
 * described by include/boards/<id>.h. The project's optional jcl_config.h is
 * read first, so it can override any JCL_BOARD_* value below.
 * Board sdkconfig fragments: boards/<id>.defaults.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "sdkconfig.h" /* CONFIG_IDF_TARGET_* */

#if defined(__has_include)
#if __has_include("jcl_config.h")
#include "jcl_config.h"
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if defined(JCL_BOARD_WS_AMOLED_191)
#include "boards/ws-amoled-191.h"
#elif defined(JCL_BOARD_FREENOVE_S3_28)
#include "boards/freenove-s3-28.h"
#elif defined(JCL_BOARD_DEVKIT) || !defined(JCL_BOARD_ID)
#include "boards/devkit.h"
#else
#error "jcl-esp-boards: unknown board, add its header to jcl_board.h"
#endif

#ifndef JCL_BOARD_ID
#define JCL_BOARD_ID "devkit" /* project doesn't use jcl_board.cmake */
#endif

/* Anything the board header leaves out: not on this board. */
#ifndef JCL_BOARD_LED_GPIO
#define JCL_BOARD_LED_GPIO -1 /* WS2812 status LED */
#endif
#ifndef JCL_BOARD_BUTTON_GPIO
#define JCL_BOARD_BUTTON_GPIO -1 /* active low */
#endif
#ifndef JCL_BOARD_RM67162
#define JCL_BOARD_RM67162 0 /* 536x240 AMOLED, JCL_BOARD_LCD_* pins */
#endif
#ifndef JCL_BOARD_ILI9341
#define JCL_BOARD_ILI9341 0 /* 320x240 SPI LCD, JCL_BOARD_LCD_* pins */
#endif
/*
 * FocalTech touch controller (FT3168, FT6336U...) at 0x38 on the board's I2C
 * bus, probed at boot. Raw points are mapped to panel space (TOUCH_W x TOUCH_H,
 * unrotated): swap x/y first, then invert either axis.
 */
#ifndef JCL_BOARD_TOUCH_FT
#define JCL_BOARD_TOUCH_FT 0
#endif
#ifndef JCL_BOARD_TOUCH_RST
#define JCL_BOARD_TOUCH_RST -1
#endif
#if JCL_BOARD_TOUCH_FT && !(defined(JCL_BOARD_I2C_SDA) && defined(JCL_BOARD_TOUCH_W) && defined(JCL_BOARD_TOUCH_H))
#error "JCL_BOARD_TOUCH_FT needs JCL_BOARD_I2C_SDA / _SCL and JCL_BOARD_TOUCH_W / _H"
#endif
#ifndef JCL_BOARD_TOUCH_SWAP_XY
#define JCL_BOARD_TOUCH_SWAP_XY 0
#endif
#ifndef JCL_BOARD_TOUCH_INV_X
#define JCL_BOARD_TOUCH_INV_X 0
#endif
#ifndef JCL_BOARD_TOUCH_INV_Y
#define JCL_BOARD_TOUCH_INV_Y 0
#endif
#ifndef JCL_BOARD_OLED
#define JCL_BOARD_OLED 0 /* SSD1306 on the board's I2C bus */
#endif
#ifndef JCL_BOARD_OLED_H
#define JCL_BOARD_OLED_H 32 /* 32 or 64 (128x64 modules, e.g. most 0.96") */
#endif
#ifndef JCL_BOARD_OLED_ADDR
#define JCL_BOARD_OLED_ADDR 0x3C
#endif
#if JCL_BOARD_OLED && !defined(JCL_BOARD_I2C_SDA)
#error "JCL_BOARD_OLED needs JCL_BOARD_I2C_SDA and JCL_BOARD_I2C_SCL"
#endif
/*
 * Default max Wi-Fi TX power (dBm, 2..20). Some boards (poor antenna matching
 * or power regulation) can't connect at full power: the AP never hears them and
 * connects fail with reason 2 (AUTH_EXPIRE). Lower it for those.
 */
#ifndef JCL_BOARD_WIFI_TX_DBM
#define JCL_BOARD_WIFI_TX_DBM 20
#endif

#define JCL_BOARD_CAP_LED    0x01 /* RGB status LED */
#define JCL_BOARD_CAP_BUTTON 0x02
#define JCL_BOARD_CAP_SCREEN 0x04 /* any display (graphic or text) */
#define JCL_BOARD_CAP_AMOLED 0x08 /* graphic display (536x240 AMOLED, 320x240 LCD) */
#define JCL_BOARD_CAP_OLED   0x10 /* text display (2 or 4 lines) */
#define JCL_BOARD_CAP_TOUCH  0x20

/* Probe optional parts. Call once at boot. */
void        jcl_board_init(void);

uint32_t    jcl_board_caps(void);
void        jcl_board_add_caps(uint32_t caps);

/* "devkit", "ws-amoled-191", "freenove-s3-28", ... (JCL_BOARD_ID) */
const char *jcl_board_id(void);

/* Touch: true while touched, with coordinates in panel space (JCL_BOARD_TOUCH_W x _H, unrotated). */
bool        jcl_board_touch_read(int *x, int *y);

/* Shared I2C bus handle (i2c_master_bus_handle_t), NULL if the board has none. */
void       *jcl_board_i2c_bus(void);

#ifdef __cplusplus
}
#endif
