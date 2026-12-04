idf_component_register(
    SRCS "main.c" "tasks.c" "morse.c" "key.c" "outbox.c" "status.c" "signal.c" "display.c"
    INCLUDE_DIRS "."
    REQUIRES esp_driver_gpio esp_driver_ledc esp_timer freertos log
)
