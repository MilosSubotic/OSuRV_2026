cmake_minimum_required(VERSION 3.22)

idf_component_register(
    SRCS "src/bt_spp_acceptor.c"
    INCLUDE_DIRS "include"
    PRIV_REQUIRES bt nvs_flash
)
