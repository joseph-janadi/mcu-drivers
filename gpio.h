#ifndef __GPIO_H__
#define __GPIO_H__

#include "error_codes.h"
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
    2MA = 0,
    4MA,
    6MA,
    8MA,
    10MA,
    12MA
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

ret_t gpio_init(gpio_pin_t pin, gpio_config_t cfg);

#endif // __GPIO_H__
