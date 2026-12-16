add_executable(blink_counter blink_counter.c)
target_link_libraries(blink_counter PRIVATE mcu_drivers)

add_executable(blink_interrupt blink_interrupt.c)
target_link_libraries(blink_interrupt PRIVATE mcu_drivers)

add_executable(button_poll button_poll.c)
target_link_libraries(button_poll PRIVATE mcu_drivers)

add_executable(button_interrupt button_interrupt.c)
target_link_libraries(button_interrupt PRIVATE mcu_drivers)

add_executable(pwm pwm.c)
target_link_libraries(pwm PRIVATE mcu_drivers)
