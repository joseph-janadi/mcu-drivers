/** @file gpio.h
 *  @brief A GPIO driver for ARM Cortex-M MCUs.
 */

#ifndef __GPIO_H__
#define __GPIO_H__

#include "mcu_drivers/gpio/gpio_types.h"

/**
 * @brief Initializes a GPIO pin.
 *
 * Enables the clock to the pin's port and fully configures the pin according
 * to config. If pin was already configured, it is completely reconfigured.
 * 
 * @param[in] pin Pin to initialize.
 * @param[in] config Pin configuration values.
 *
 * @return See @ref gpio_status_t
 */
gpio_status_t gpio_init(gpio_pin_t pin, gpio_config_t config);

/**
 * @brief Sets the interrupt callback for a pin.
 *
 * @pre gpio_init() has been called for @p pin.
 *
 * @param[in] pin Target GPIO pin.
 * @param[in] cb The callback function.
 * @param[in] ctx Pointer to the callback's argument.
 */
void gpio_set_callback(gpio_pin_t pin, gpio_cb_t cb, void *ctx);

/**
 * @brief Reads the current logic level of a pin.
 *
 * @pre gpio_init() has been called for @p pin.
 *
 * @param[in] pin Pin to read.
 * @param[out] value Receives the pin's current logic level.
 *                   Must not be NULL. Unchanged on error.
 *
 * @retval GPIO_OK              @p value has been set to the pin's current logic
 *                              level.
 * @retval GPIO_ERR_PORT        pin.port is invalid.
 * @retval GPIO_ERR_PIN         pin.idx is invalid.
 * @retval GPIO_ERR_NULL_PTR    @p value is NULL.
 */
gpio_status_t gpio_read(gpio_pin_t pin, gpio_value_t *value);

/**
 * @brief Writes a pin's logic level.
 *
 * @pre gpio_init() has been called for @p pin.
 *
 * @param[in] pin Pin to write.
 * @param[in] value Value to write (GPIO_HIGH or GPIO_LOW).
 *
 * @retval GPIO_OK              The logic level of @p pin has been set to
 *                              @p value.
 * @retval GPIO_ERR_PORT        pin.port is invalid.
 * @retval GPIO_ERR_PIN         pin.idx is invalid.
 * @retval GPIO_ERR_VALUE       @p value is not GPIO_HIGH or GPIO_LOW.
 */
gpio_status_t gpio_write(gpio_pin_t pin, gpio_value_t value);

/**
 * @brief Toggles a pin's logic level.
 *
 * @pre gpio_init() has been called for @p pin.
 *
 * @param[in] pin Pin to toggle.
 *
 * @retval GPIO_OK              The logic level of @p pin has been toggled.
 * @retval GPIO_ERR_PORT        pin.port is invalid.
 * @retval GPIO_ERR_PIN         pin.idx is invalid.
 */
gpio_status_t gpio_toggle(gpio_pin_t pin);

#endif // __GPIO_H__
