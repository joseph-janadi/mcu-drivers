#ifndef __GPIO_HAL_H__
#define __GPIO_HAL_H__

#include "mcu_drivers/gpio/gpio_types.h"

#include <stdint.h>
#include <stdbool.h>

bool gpio_hal_port_is_valid(gpio_port_t port);

bool gpio_hal_idx_is_valid(uint8_t idx);

bool gpio_hal_alt_func_is_valid(gpio_alt_func_t alt_func);

void gpio_hal_clock_enable(gpio_port_t port);

bool gpio_hal_clock_is_ready(gpio_port_t port);

void gpio_hal_set_dir(gpio_pin_t pin, gpio_dir_t dir);

void gpio_hal_config_alt_func(gpio_pin_t pin, bool use_alt_func,
        gpio_alt_func_t alt_func);

void gpio_hal_set_drive(gpio_pin_t pin, gpio_drive_t drive);

void gpio_hal_set_pull(gpio_pin_t pin, gpio_pull_t pull);

void gpio_hal_set_open_drain(gpio_pin_t pin, bool use_open_drain);

void gpio_hal_set_slew_rate(gpio_pin_t pin, bool use_slew_rate_control,
        gpio_drive_t drive);

void gpio_hal_config_digital(gpio_pin_t pin);

void gpio_hal_config_analog(gpio_pin_t pin);

void gpio_hal_config_interrupt(gpio_pin_t pin, bool use_interrupt,
        gpio_interrupt_config_t interrupt_config);

gpio_value_t gpio_hal_read(gpio_pin_t pin);

void gpio_hal_write(gpio_pin_t pin, gpio_value_t value);

void gpio_hal_toggle(gpio_pin_t pin);

#endif //__GPIO_HAL_H__
