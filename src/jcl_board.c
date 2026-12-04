#include "jcl_board.h"

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "jcl_no_heap.h"

static const char             *TAG = "board";

static uint32_t                s_caps;
static i2c_master_bus_handle_t s_bus;
static i2c_master_dev_handle_t s_touch;

#define FT_TOUCH_ADDR 0x38 /* FocalTech: FT3168, FT6336U... */

void jcl_board_init(void) {
    if (JCL_BOARD_LED_GPIO >= 0) s_caps |= JCL_BOARD_CAP_LED;
    if (JCL_BOARD_BUTTON_GPIO >= 0) {
        gpio_config_t io = {
            .pin_bit_mask = 1ULL << JCL_BOARD_BUTTON_GPIO,
            .mode         = GPIO_MODE_INPUT,
            .pull_up_en   = GPIO_PULLUP_ENABLE,
        };
        gpio_config(&io);
        s_caps |= JCL_BOARD_CAP_BUTTON;
    }
#ifdef JCL_BOARD_I2C_SDA
    i2c_master_bus_config_t bc = {
        .i2c_port                     = I2C_NUM_0,
        .sda_io_num                   = JCL_BOARD_I2C_SDA,
        .scl_io_num                   = JCL_BOARD_I2C_SCL,
        .clk_source                   = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt            = 7,
        .flags.enable_internal_pullup = true,
    };
    if (i2c_new_master_bus(&bc, &s_bus) != ESP_OK) {
        ESP_LOGW(TAG, "no I2C bus");
        s_bus = NULL;
    }
#endif
#if JCL_BOARD_TOUCH_FT
#if JCL_BOARD_TOUCH_RST >= 0
    {
        gpio_config_t rst = {.pin_bit_mask = 1ULL << JCL_BOARD_TOUCH_RST, .mode = GPIO_MODE_OUTPUT};
        gpio_config(&rst);
        gpio_set_level(JCL_BOARD_TOUCH_RST, 0);
        vTaskDelay(pdMS_TO_TICKS(10));
        gpio_set_level(JCL_BOARD_TOUCH_RST, 1);
        vTaskDelay(pdMS_TO_TICKS(300)); /* FT6336U: ready 300 ms after reset */
    }
#endif
    if (s_bus && i2c_master_probe(s_bus, FT_TOUCH_ADDR, 50) == ESP_OK) {
        i2c_device_config_t dc = {
            .dev_addr_length = I2C_ADDR_BIT_LEN_7, .device_address = FT_TOUCH_ADDR, .scl_speed_hz = 300000};
        if (i2c_master_bus_add_device(s_bus, &dc, &s_touch) == ESP_OK) {
            uint8_t normal[2] = {0x00, 0x00}; /* device mode: normal */
            i2c_master_transmit(s_touch, normal, 2, 50);
            s_caps |= JCL_BOARD_CAP_TOUCH;
        }
    }
#endif
    ESP_LOGI(TAG, "board %s, caps 0x%02lx", jcl_board_id(), (unsigned long)s_caps);
}

uint32_t    jcl_board_caps(void) { return s_caps; }

void        jcl_board_add_caps(uint32_t caps) { s_caps |= caps; }

const char *jcl_board_id(void) { return JCL_BOARD_ID; }

void       *jcl_board_i2c_bus(void) { return s_bus; }

bool        jcl_board_touch_read(int *x, int *y) {
    if (!s_touch) return false;
    uint8_t reg = 0x02, b[5];
    if (i2c_master_transmit_receive(s_touch, &reg, 1, b, 5, 20) != ESP_OK || (b[0] & 0x0f) == 0) {
        return false;
    }
#if JCL_BOARD_TOUCH_FT
    int rx = ((b[1] & 0x0f) << 8) | b[2];
    int ry = ((b[3] & 0x0f) << 8) | b[4];
    int tx = JCL_BOARD_TOUCH_SWAP_XY ? ry : rx;
    int ty = JCL_BOARD_TOUCH_SWAP_XY ? rx : ry;
    if (tx > JCL_BOARD_TOUCH_W - 1) tx = JCL_BOARD_TOUCH_W - 1;
    if (ty > JCL_BOARD_TOUCH_H - 1) ty = JCL_BOARD_TOUCH_H - 1;
    *x = JCL_BOARD_TOUCH_INV_X ? JCL_BOARD_TOUCH_W - 1 - tx : tx;
    *y = JCL_BOARD_TOUCH_INV_Y ? JCL_BOARD_TOUCH_H - 1 - ty : ty;
    ESP_LOGD(TAG, "touch raw %d,%d -> %d,%d", rx, ry, *x, *y);
    return true;
#else
    return false;
#endif
}
