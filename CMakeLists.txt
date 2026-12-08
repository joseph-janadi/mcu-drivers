cmake_minimum_required(VERSION 3.31)

project(mcu_drivers LANGUAGES C)

set(PLATFORM "msp432e401y" CACHE STRING "Target MCU platform")
set(PLATFORM_DIR ${CMAKE_CURRENT_SOURCE_DIR}/platform/${PLATFORM})

if(EXISTS ${PLATFORM_DIR}/CMakeLists.txt)
    add_subdirectory(${PLATFORM_DIR})
else()
    message(FATAL_ERROR "Unsupported PLATFORM: ${PLATFORM}")
endif()

add_subdirectory(src)
add_subdirectory(examples)
