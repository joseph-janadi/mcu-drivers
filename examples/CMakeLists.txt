add_executable(blink blink.c)
target_link_libraries(blink PRIVATE mcu_drivers)

add_executable(button_poll button_poll.c)
target_link_libraries(button_poll PRIVATE mcu_drivers)
