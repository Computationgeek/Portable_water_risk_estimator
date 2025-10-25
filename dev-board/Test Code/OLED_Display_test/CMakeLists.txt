cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)

project(Oled_test_lib C CXX ASM)
pico_sdk_init()

# Add the OLED library
add_subdirectory(libs/pico-ssd1306)
add_executable(Oled_test_lib Oled_test_lib.cpp)

# Add include directories for the library
target_include_directories(Oled_test_lib PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/libs/pico-ssd1306
)

target_link_libraries(Oled_test_lib
    pico_stdlib
    hardware_i2c
    pico_ssd1306
)

pico_enable_stdio_usb(Oled_test_lib 1)
pico_add_extra_outputs(Oled_test_lib)
