idf_component_register(
    SRCS "main.c" "tasks.c" "i2c_bus.c" "mpu6050.c" "attitude.c" "oled.c" "display.c"
         "radar.c" "stats.c" "outputs.c"
    INCLUDE_DIRS "."
    REQUIRES esp_driver_gpio esp_driver_i2c esp_driver_gptimer esp_driver_ledc esp_timer
             esp_hw_support freertos log
)
