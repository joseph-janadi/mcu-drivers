/** @file gpio_hal.h
 *  @brief A GPIO HAL for ARM Cortex-M MCUs.
 */

#ifndef __GPIO_HAL_H__
#define __GPIO_HAL_H__

#include "mcu_drivers/gpio/gpio_types.h"

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Determines whether a GPIO port is valid.
 *
 * @param[in] port Target GPIO port.
 *
 * @return true if @p port is valid, false if @p port is invalid.
 */
bool gpio_hal_port_is_valid(gpio_port_t port);

/**
 * @brief Determines whether a GPIO pin index is valid.
 *
 * @param[in] idx Target GPIO pin index.
 *
 * @return true if @p idx is valid, false if @p idx is invalid.
 */
bool gpio_hal_idx_is_valid(uint8_t idx);

/**
 * @brief Determines whether a GPIO alternate function value is valid.
 *
 * @param[in] alt_func The alternate function value to be validated.
 *
 * @return true if @p alt_func is valid, false if @p alt_func is invalid.
 */
bool gpio_hal_alt_func_is_valid(gpio_alt_func_t alt_func);

/**
 * @brief Enables a GPIO port in run mode.
 *
 * Provides a clock to @p port.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p port.
 *
 * @param[in] port Target GPIO port.
 */
void gpio_hal_port_enable(gpio_port_t port);

/**
 * @brief Determines whether a GPIO port is ready to be accessed by software.
 *
 * Used following a change in status of power, run mode clocking, or reset.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p port.
 *
 * @param[in] port Target GPIO port.
 *
 * @return true if @p port is ready, false if @p port is not ready.
 */
bool gpio_hal_port_is_ready(gpio_port_t port);

/**
 * @brief Sets the direction of a GPIO pin.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p pin.port and returned
 *      true.
 * @pre gpio_hal_pin_is_valid() has been called for @p pin.idx and returned
 *      true.
 *
 * @param[in] pin Target GPIO pin.
 * @param[in] dir Desired pin direction (@c GPIO_DIR_INPUT or @c
 *                GPIO_DIR_OUTPUT). An invalid value leaves the direction
 *                unchanged.
 */
void gpio_hal_set_dir(gpio_pin_t pin, gpio_dir_t dir);

/**
 * @brief Configures the function of a GPIO pin.
 *
 * Configures @p pin to be controlled by the GPIO registers or by an associated
 * peripheral.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p pin.port and returned
 *      true.
 * @pre gpio_hal_pin_is_valid() has been called for @p pin.idx and returned
 *      true.
 *
 * @param[in] pin           Target GPIO pin.
 * @param[in] use_alt_func  Indicates whether @p pin should be configured as GPIO
 *                          or a peripheral function.
 * @param[in] alt_func      Value of the peripheral function for @p pin. An
 *                          invalid value results in undefined behavior.
 */
void gpio_hal_config_alt_func(gpio_pin_t pin, bool use_alt_func,
        gpio_alt_func_t alt_func);

/**
 * @brief Sets the drive of a GPIO pin.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p pin.port and returned
 *      true.
 * @pre gpio_hal_pin_is_valid() has been called for @p pin.idx and returned
 *      true.
 *
 * @param[in] pin   Target GPIO pin.
 * @param[in] drive Desired drive value. An invalid value leaves the drive
 *                  unchanged.
 */
void gpio_hal_set_drive(gpio_pin_t pin, gpio_drive_t drive);

/**
 * @brief Sets the pull resistor of a GPIO pin.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p pin.port and returned
 *      true.
 * @pre gpio_hal_pin_is_valid() has been called for @p pin.idx and returned
 *      true.
 *
 * @param[in] pin   Target GPIO pin.
 * @param[in] pull  Desired pull (@c GPIO_PULL_NONE, @c GPIO_PULL_UP, or @c
 *                  GPIO_PULL_DOWN). An invalid value leaves the pull
 *                  unchanged.
 */
void gpio_hal_set_pull(gpio_pin_t pin, gpio_pull_t pull);

/**
 * @brief Sets the open drain configuration of a GPIO pin.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p pin.port and returned
 *      true.
 * @pre gpio_hal_pin_is_valid() has been called for @p pin.idx and returned
 *      true.
 *
 * @param[in] pin               Target GPIO pin.
 * @param[in] use_open_drain    Indicates whether @p pin should have an
 *                              open-drain configuration or not.
 */
void gpio_hal_set_open_drain(gpio_pin_t pin, bool use_open_drain);

/**
 * @brief Sets slew rate control for a GPIO pin.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p pin.port and returned
 *      true.
 * @pre gpio_hal_pin_is_valid() has been called for @p pin.idx and returned
 *      true.
 *
 * @param[in] pin                   Target GPIO pin.
 * @param[in] use_slew_rate_control Indicates whether slew rate control is
 *                                  enabled or not.
 * @param[in] drive                 The drive value of @p pin. If it is not
 *                                  compatible with slew rate control, slew
 *                                  rate control is turned off.
 */
void gpio_hal_set_slew_rate(gpio_pin_t pin, bool use_slew_rate_control,
        gpio_drive_t drive);

/**
 * @brief Enables the digital functions of a GPIO pin.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p pin.port and returned
 *      true.
 * @pre gpio_hal_pin_is_valid() has been called for @p pin.idx and returned
 *      true.
 *
 * @param[in] pin   Target GPIO pin.
 */
void gpio_hal_config_digital(gpio_pin_t pin);

/**
 * @brief Enables the analog function of a GPIO pin.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p pin.port and returned
 *      true.
 * @pre gpio_hal_pin_is_valid() has been called for @p pin.idx and returned
 *      true.
 *
 * @param[in] pin   Target GPIO pin.
 */
void gpio_hal_config_analog(gpio_pin_t pin);

/**
 * @brief Configures the interrupt of a GPIO pin.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p pin.port and returned
 *      true.
 * @pre gpio_hal_pin_is_valid() has been called for @p pin.idx and returned
 *      true.
 * 
 * @param[in] pin               Target GPIO pin.
 * @param[in] use_interrupt     Indicates whether to configure the interrupt of
 *                              @p pin.
 * @param[in] interrupt_config  The interrupt mode for @p pin. An invalid value
 *                              leaves the inerrupt registers unchanged.
 */
void gpio_hal_config_interrupt(gpio_pin_t pin, bool use_interrupt,
        gpio_interrupt_config_t interrupt_config);

/**
 * @brief Sets the interrupt callback for a pin.
 *
 * @param[in] pin Target GPIO pin.
 * @param[in] cb The callback function.
 * @param[in] ctx Pointer to the callback's argument.
 */
void gpio_hal_set_callback(gpio_pin_t pin, gpio_cb_t cb, void *ctx);

/**
 * @brief Reads the logic level of a GPIO pin.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p pin.port and returned
 *      true.
 * @pre gpio_hal_pin_is_valid() has been called for @p pin.idx and returned
 *      true.
 *
 * @param[in] pin   Target GPIO pin.
 *
 * @retval GPIO_LOW     @p pin is at a low logic level.
 * @retval GPIO_HIGH    @p pin is at a high logic level.
 */
gpio_value_t gpio_hal_read(gpio_pin_t pin);

/**
 * @brief Writes the logic level of a GPIO pin.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p pin.port and returned
 *      true.
 * @pre gpio_hal_pin_is_valid() has been called for @p pin.idx and returned
 *      true.
 *
 * @param[in] pin   Target GPIO pin.
 * @param[in] value Desired logic level. An invalid value results in undefined
 *                  behavior.
 */
void gpio_hal_write(gpio_pin_t pin, gpio_value_t value);

/**
 * @brief Toggles the logic level of a GPIO pin.
 *
 * @pre gpio_hal_port_is_valid() has been called for @p pin.port and returned
 *      true.
 * @pre gpio_hal_pin_is_valid() has been called for @p pin.idx and returned
 *      true.
 *
 * @param[in] pin   Target GPIO pin.
 */
void gpio_hal_toggle(gpio_pin_t pin);

#endif //__GPIO_HAL_H__
