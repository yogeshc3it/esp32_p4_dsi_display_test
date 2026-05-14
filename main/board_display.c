#include "board_display.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/gpio.h"
#include "driver/ledc.h"

#include "esp_log.h"

#define LCD_BL_GPIO 26
#define LCD_RST_GPIO 27

void board_display_init(void)
{
    gpio_config_t io = {
        .pin_bit_mask = 1ULL << LCD_RST_GPIO,
        .mode = GPIO_MODE_OUTPUT,
    };

    gpio_config(&io);

    gpio_set_level(LCD_RST_GPIO, 0);
    vTaskDelay(pdMS_TO_TICKS(20));

    gpio_set_level(LCD_RST_GPIO, 1);
    vTaskDelay(pdMS_TO_TICKS(120));

    ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = LEDC_TIMER_0,
        .duty_resolution = LEDC_TIMER_8_BIT,
        .freq_hz = 20000,
        .clk_cfg = LEDC_AUTO_CLK,
    };

    ledc_timer_config(&timer);

    ledc_channel_config_t ch = {
        .gpio_num = LCD_BL_GPIO,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0,
        .duty = 255,
        .hpoint = 0,
    };

    ledc_channel_config(&ch);

    lv_init();

    lv_obj_t *scr = lv_screen_active();

    lv_obj_set_style_bg_color(
        scr,
        lv_color_hex(0x003366),
        0
    );

    lv_obj_t *label = lv_label_create(scr);

    lv_label_set_text(label, "ESP32-P4 DSI LCD TEST");

    lv_obj_center(label);

    ESP_LOGI("DISPLAY", "Display init complete");
}
