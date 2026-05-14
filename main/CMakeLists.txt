idf_component_register(
    SRCS
        "main.c"
        "board_display.c"

    INCLUDE_DIRS
        "."

    REQUIRES
        lvgl
        esp_lcd
        esp_lcd_st7701
        driver
        nvs_flash
)
