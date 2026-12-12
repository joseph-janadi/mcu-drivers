add_library(msp_opts INTERFACE)
target_compile_definitions(msp_opts INTERFACE
    __MSP432E401Y__)
target_compile_options(msp_opts INTERFACE
    -Wall
    -Wextra
    -Werror
    -mcpu=cortex-m4
    -mthumb
)
target_link_options(msp_opts INTERFACE
    -T${CMAKE_CURRENT_SOURCE_DIR}/linker/msp432e401y.lds
    -mcpu=cortex-m4
    -mthumb
    -nostartfiles
    -Wl,-u,Reset_Handler
)

add_library(msp_hal
    gpio_hal.c
    timer_hal.c
    startup/startup_msp432e401y_gcc.c
    startup/system_msp432e401y.c
)
target_include_directories(msp_hal
    PUBLIC  ${PROJECT_SOURCE_DIR}/include
    PRIVATE ${PROJECT_SOURCE_DIR}/vendor
            ${PROJECT_SOURCE_DIR}/vendor/third_party/CMSIS/Include
)
target_link_libraries(msp_hal PUBLIC msp_opts)
