#ifndef __GPIO_H__
#define __GPIO_H__

#include "mcu_drivers/gpio/gpio_types.h"

/*
 * @brief Initializes a GPIO pin
 * 
 * @param[in] pin Pin to initialize
 * @param[in] cfg Pin configuration settings
 *
 * @return GPIO return status value
 */
gpio_status_t gpio_init(gpio_pin_t pin, gpio_config_t config);

/*
 * @brief Reads pin value
 *
 * @param[in] pin Pin to read value of
 *
 * @return GPIO_LOW=0 or GPIO_HIGH=1
 */
gpio_status_t gpio_read(gpio_pin_t pin, gpio_value_t *value);

/*
 * @brief Writes pin value
 *
 * @param[in] pin Pin to write value to
 * @param[in] value Value to write (HIGH or LOW)
 */
gpio_status_t gpio_write(gpio_pin_t pin, gpio_value_t value);

/*
 * @brief Toggles a pin's value
 *
 * @param[in] pin Pin to toggle
 */
gpio_status_t gpio_toggle(gpio_pin_t pin);

#endif // __GPIO_H__
