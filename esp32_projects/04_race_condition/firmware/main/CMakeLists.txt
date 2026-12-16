idf_component_register(
    SRCS "main.c" "tasks.c" "servo.c" "outputs.c" "buttons.c" "treatment.c" "display.c"
    INCLUDE_DIRS "."
    REQUIRES esp_driver_gpio esp_driver_ledc esp_timer freertos log
)
