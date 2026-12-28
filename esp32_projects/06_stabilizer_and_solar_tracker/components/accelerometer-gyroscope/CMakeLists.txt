cmake_minimum_required(VERSION 3.22)

idf_component_register(
    SRCS "src/gyroscope.c"
    INCLUDE_DIRS "include" "${CMAKE_CURRENT_LIST_DIR}/../../include"
    PRIV_REQUIRES esp_driver_i2c
)