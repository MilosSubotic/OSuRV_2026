idf_component_register(
    SRCS "main.c" "tasks.c" "resource.c" "stats.c" "display.c" "busy.c" "button.c"
    INCLUDE_DIRS "."
    REQUIRES esp_driver_gpio esp_timer freertos log
)
