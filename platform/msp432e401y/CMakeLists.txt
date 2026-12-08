add_library(msp_hal STATIC
    gpio_hal.c)

target_include_directories(msp_hal
    PUBLIC  ${PROJECT_SOURCE_DIR}/include
    PRIVATE ${PROJECT_SOURCE_DIR}/vendor
            ${PROJECT_SOURCE_DIR}/vendor/third_party/CMSIS/Include
)

target_compile_options(msp_hal PRIVATE
    -Wall
    -Wextra
    -mcpu=cortex-m4
    -mthumb
    -D__MSP432E401Y__
)

add_library(msp_link_opts INTERFACE)
target_link_options(msp_link_opts INTERFACE
    -T${CMAKE_CURRENT_SOURCE_DIR}/linker/msp432e401y.lds
    -mcpu=cortex-m4
    -mthumb
    -nostartfiles
)
