/*
 * @file gpio.c
 *
 * GPIO initialization and configuration
 *
 */

/*** INCLUDES ***/
#include "mcu_drivers/gpio/gpio.h"

#include "mcu_drivers/gpio/gpio_hal.h"

#include <stddef.h>
#include <stdint.h>

/*** DEFINES ***/
#define GPIO_CLK_TIMEOUT_COUNT 1000000U

/***  PRIVATE PROTOTYPES ***/
static gpio_status_t validate_pin(gpio_pin_t pin);
static gpio_status_t validate(gpio_pin_t pin, gpio_config_t config);
static gpio_status_t port_enable(gpio_port_t port);

/*** PUBLIC FUNCTIONS ***/
gpio_status_t gpio_init(gpio_pin_t pin, gpio_config_t config)
{
    gpio_status_t status;

    // Validate parameters
    status = validate(pin, config);
    if (status != GPIO_OK) {
        return status;
    }

    // Enable clock to port
    status = port_enable(pin.port);
    if (status != GPIO_OK) {
        return status;
    }

    // Set pin direction
    gpio_hal_set_dir(pin, config.dir);

    // Configure pin alternate function
    gpio_hal_config_alt_func(pin, config.use_alt_func, config.alt_func);

    // Set drive strength
    gpio_hal_set_drive(pin, config.drive);

    // Configure pin function as digital or analog
    switch (config.mode) {
        case GPIO_MODE_DIGITAL:
            gpio_hal_set_pull(pin, config.pull);
            gpio_hal_set_open_drain(pin, config.use_open_drain);
            gpio_hal_set_slew_rate(pin, config.use_slew_rate_control,
                    config.drive);
            gpio_hal_config_digital(pin);
            break;
        case GPIO_MODE_ANALOG:
            gpio_hal_config_analog(pin);
            break;
    }

    // Configure interrupt
    gpio_hal_config_interrupt(pin, config.use_interrupt, config.interrupt_config);

    return GPIO_OK;
}

void gpio_set_callback(gpio_pin_t pin, gpio_cb_t cb, void *ctx)
{
    gpio_hal_set_callback(pin, cb, ctx);
}

gpio_status_t gpio_read(gpio_pin_t pin, gpio_value_t *value)
{
    gpio_status_t status = validate_pin(pin);
    if (status != GPIO_OK) {
        return status;
    }

    if (value == NULL) {
        return GPIO_ERR_NULL_PTR;
    }

    *value = gpio_hal_read(pin);

    return GPIO_OK;
}

gpio_status_t gpio_write(gpio_pin_t pin, gpio_value_t value)
{
    gpio_status_t status = validate_pin(pin);
    if (status != GPIO_OK) {
        return status;
    }

    if (value != GPIO_LOW && value != GPIO_HIGH) {
        return GPIO_ERR_VALUE;
    }

    gpio_hal_write(pin, value);

    return GPIO_OK;
}

gpio_status_t gpio_toggle(gpio_pin_t pin)
{
    gpio_status_t status = validate_pin(pin);
    if (status != GPIO_OK) {
        return status;
    }

    gpio_hal_toggle(pin);

    return GPIO_OK;
}

/*** PRIVATE FUNCTIONS ***/
static gpio_status_t validate_pin(gpio_pin_t pin)
{
    if (!gpio_hal_port_is_valid(pin.port)) {
        return GPIO_ERR_PORT;
    }
    if (!gpio_hal_idx_is_valid(pin.idx)) {
        return GPIO_ERR_PIN;
    }

    return GPIO_OK;
}

static gpio_status_t validate(gpio_pin_t pin, gpio_config_t config)
{
    gpio_status_t status = validate_pin(pin);
    if (status != GPIO_OK) {
        return status;
    }
    if (config.dir != GPIO_DIR_INPUT && config.dir != GPIO_DIR_OUTPUT) {
        return GPIO_ERR_DIR;
    }
    if (config.use_alt_func && !gpio_hal_alt_func_is_valid(config.alt_func)) {
        return GPIO_ERR_ALT_FUNC;
    }
    if (config.drive > GPIO_DRIVE_12MA) {
        return GPIO_ERR_DRIVE;
    }
    if (config.pull != GPIO_PULL_NONE && config.pull != GPIO_PULL_UP &&
            config.pull != GPIO_PULL_DOWN) {
        return GPIO_ERR_PULL;
    }
    if (config.use_open_drain && config.mode != GPIO_MODE_DIGITAL) {
        return GPIO_ERR_CONFLICT;
    }
    if (config.mode == GPIO_MODE_ANALOG && config.pull != GPIO_PULL_NONE) {
        return GPIO_ERR_CONFLICT;
    }
    if (config.mode != GPIO_MODE_DIGITAL && config.mode != GPIO_MODE_ANALOG) {
        return GPIO_ERR_MODE;
    }
    if (config.use_interrupt && config.dir == GPIO_DIR_OUTPUT) {
        return GPIO_ERR_CONFLICT;
    }

    return GPIO_OK;
}

static gpio_status_t port_enable(gpio_port_t port)
{
    gpio_hal_port_enable(port);

    // Wait until port is ready
    // TODO: Replace counter with timer
    uint32_t count = GPIO_CLK_TIMEOUT_COUNT;
    while (!gpio_hal_port_is_ready(port)) {
        count--;
        if (count == 0) {
            return GPIO_ERR_TIMEOUT;
        }
    }

    return GPIO_OK;
}
