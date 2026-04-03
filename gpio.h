#ifndef __GPIO_H__
#define __GPIO_H__

#ifndef HWREG
#define HWREG(x) (*((volatile uint32_t *)(x)))
#endif

#include "return_codes.h"
#include <stdint.h>
#include <stdbool.h>
#include <ti/devices/msp432e4/inc/msp432e401y.h>

/* Pin direction */
typedef enum gpio_dir {
    INPUT = 0,
    OUTPUT = 1
} gpio_dir_t;

/* Pin pull configuration */
typedef enum gpio_pull {
    PULL_NONE = 0,
    PULL_UP,
    PULL_DOWN
} gpio_pull_t;

/* Pin drive strength in milliamps */
typedef enum gpio_drive {
    DRIVE_2MA = 0,
    DRIVE_4MA,
    DRIVE_6MA,
    DRIVE_8MA,
    DRIVE_10MA,
    DRIVE_12MA
} gpio_drive_t;

/* Pin identifier */
typedef struct gpio_pin {
    GPIO_Type *port;
    uint8_t pin;
} gpio_pin_t;

/* Pin configuration */
typedef struct gpio_config {
    gpio_dir_t dir;
    bool is_digital;
    bool is_open_drain;
    gpio_pull_t pull;
    gpio_drive_t drive;
    bool is_analog;
    uint8_t alt_func;
} gpio_config_t;

/* Pin value */
typedef enum gpio_value {
    LOW = 0,
    HIGH
} gpio_value_t;

/*
 * @brief Initializes a GPIO pin
 * 
 * @param[in] pin Pin to initialize
 * @param[in] cfg Pin configuration settings
 *
 * @return Error return code
 */
ret_t gpio_init(gpio_pin_t pin, gpio_config_t cfg);

/*
 * @brief Reads pin value
 *
 * @param[in] pin Pin to read value of
 * @param[out] value Pin value
 *
 * @return Error return code
 */
ret_t gpio_read(gpio_pin_t pin, gpio_value_t *value);

/*
 * @brief Writes pin value
 *
 * @param[in] Pin to write value to
 * @param[in] value Value to write (HIGH or LOW)
 *
 * @return Error return code
 */
ret_t gpio_write(gpio_pin_t pin, gpio_value_t value);

/*
 * @brief Toggles a pin's value
 *
 * @param pin Pin to toggle the value of
 *
 * @return Error return code
 */
ret_t gpio_toggle(gpio_pin_t pin);

#endif // __GPIO_H__
