#ifndef __GPIO_H__
#define __GPIO_H__

#ifndef HWREG
#define HWREG(x) (*((volatile uint32_t *)(x)))
#endif

#include <stdint.h>
#include <stdbool.h>
#include "ti/devices/msp432e4/inc/msp432e401y.h"

/* Pin identifier */
typedef struct {
    GPIO_Type *port;
    uint8_t idx;
} gpio_pin_t;

/* Pin direction */
typedef enum {
    GPIO_DIR_INPUT = 0,
    GPIO_DIR_OUTPUT = 1
} gpio_dir_t;

/* Alternate function field encoding */
typedef uint8_t gpio_alt_func_t;

/* Pin pull */
typedef enum {
    GPIO_PULL_NONE,
    GPIO_PULL_UP,
    GPIO_PULL_DOWN
} gpio_pull_t;

/* Pin drive strength in milliamps */
typedef enum {
    GPIO_DRIVE_2MA = 0,
    GPIO_DRIVE_4MA,
    GPIO_DRIVE_6MA,
    GPIO_DRIVE_8MA,
    GPIO_DRIVE_10MA,
    GPIO_DRIVE_12MA
} gpio_drive_t;

/* Pin mode */
typedef enum {
    GPIO_MODE_DIGITAL,
    GPIO_MODE_ANALOG
} gpio_mode_t;

typedef enum {
    GPIO_INTERRUPT_DETECT_LEVEL,
    GPIO_INTERRUPT_DETECT_EDGE
} gpio_interrupt_sense_t;

typedef enum {
    GPIO_INTERRUPT_DETECT_LOW_FALLING,
    GPIO_INTERRUPT_DETECT_HIGH_RISING,
    GPIO_INTERRUPT_DETECT_BOTH_EDGES
} gpio_interrupt_event_t;

/* Pin interrupt configuration */
typedef enum {
    GPIO_INTERRUPT_DETECT_LOW,
    GPIO_INTERRUPT_DETECT_HIGH,
    GPIO_INTERRUPT_DETECT_FALLING,
    GPIO_INTERRUPT_DETECT_RISING,
    GPIO_INTERRUPT_DETECT_BOTH
} gpio_interrupt_config_t;

/* Pin configuration */
typedef struct {
    gpio_dir_t dir;
    bool use_alt_func;
    gpio_alt_func_t alt_func;
    gpio_pull_t pull;
    gpio_drive_t drive;
    bool use_slew_rate_control;
    gpio_mode_t mode;
    bool use_open_drain;
    bool use_interrupt;
    gpio_interrupt_config_t interrupt_config;
} gpio_config_t;

/* GPIO error return status values */
typedef enum {
    GPIO_OK = 0,
    GPIO_ERR_PORT,
    GPIO_ERR_PIN,
    GPIO_ERR_DIR,
    GPIO_ERR_MODE,
    GPIO_ERR_ALT_FUNC,
    GPIO_ERR_PULL,
    GPIO_ERR_DRIVE,
    GPIO_ERR_TIMEOUT
} gpio_status_t;

/* Pin value */
typedef enum {
    GPIO_LOW = 0,
    GPIO_HIGH = 1
} gpio_value_t;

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
gpio_value_t gpio_read(gpio_pin_t pin);

/*
 * @brief Writes pin value
 *
 * @param[in] pin Pin to write value to
 * @param[in] value Value to write (HIGH or LOW)
 */
void gpio_write(gpio_pin_t pin, gpio_value_t value);

/*
 * @brief Toggles a pin's value
 *
 * @param[in] pin Pin to toggle
 */
void gpio_toggle(gpio_pin_t pin);

#endif // __GPIO_H__
