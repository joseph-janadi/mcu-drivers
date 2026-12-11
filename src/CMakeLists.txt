add_library(mcu_drivers
    gpio/gpio.c
    timer/timer.c)

target_include_directories(mcu_drivers
    PUBLIC ${PROJECT_SOURCE_DIR}/include)

if(PLATFORM STREQUAL "msp432e401y")
    target_link_libraries(mcu_drivers
        PRIVATE msp_hal
        PUBLIC  msp_opts
    )
else()
    message(FATAL_ERROR "Unsupported PLATFORM: ${PLATFORM}")
endif()
