#ifndef __GPIO_TYPES_H__
#define __GPIO_TYPES_H__

#include <stdint.h>
#include <stdbool.h>

/* GPIO port names */
typedef enum {
    GPIO_PORTA,
    GPIO_PORTB,
    GPIO_PORTC,
    GPIO_PORTD,
    GPIO_PORTE,
    GPIO_PORTF,
    GPIO_PORTG,
    GPIO_PORTH,
    GPIO_PORTI,
    GPIO_PORTJ,
    GPIO_PORTK,
    GPIO_PORTL,
    GPIO_PORTM,
    GPIO_PORTN,
    GPIO_PORTO,
    GPIO_PORTP,
    GPIO_PORTQ
} gpio_port_t;

/* Pin identifier */
typedef struct {
    gpio_port_t port;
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

/* Pin interrupt configuration */
typedef enum {
    GPIO_INTERRUPT_LOW,
    GPIO_INTERRUPT_HIGH,
    GPIO_INTERRUPT_FALLING,
    GPIO_INTERRUPT_RISING,
    GPIO_INTERRUPT_BOTH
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

    /* Invalid argument */
    GPIO_ERR_PORT,
    GPIO_ERR_PIN,
    GPIO_ERR_DIR,
    GPIO_ERR_ALT_FUNC,
    GPIO_ERR_DRIVE,
    GPIO_ERR_PULL,
    GPIO_ERR_MODE,

    /* Invalid combination of config arguments */
    GPIO_ERR_CONFLICT,

    /* Runtime */
    GPIO_ERR_VALUE,
    GPIO_ERR_NULL_PTR,
    GPIO_ERR_TIMEOUT
} gpio_status_t;

/* Pin value */
typedef enum {
    GPIO_LOW = 0,
    GPIO_HIGH = 1
} gpio_value_t;

typedef void (*gpio_cb_t)(void *ctx);

#endif //__GPIO_TYPES_H__
