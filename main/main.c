#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "nvs_flash.h"
#include "lvgl.h"

#include "board_display.h"

void app_main(void)
{
    nvs_flash_init();

    board_display_init();

    while (1) {
        lv_timer_handler();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}
