/*
 * @file gpio.c
 *
 * GPIO initialization and configuration
 *
 */

#include "gpio.h"

#define NUM_PORTS (14)
#define NUM_PINS (7)
#define GPIO_DATA_OFFSET (0X0)

/* Maps GPIO ports to their system control masks */
static const struct {
    GPIO_Type *port;
    uint32_t rcgc_mask;
} gpio_port_map[NUM_PORTS] = {
    {GPIOA, SYSCTL_RCGCGPIO_R0},
    {GPIOB, SYSCTL_RCGCGPIO_R1},
    {GPIOC, SYSCTL_RCGCGPIO_R2},
    {GPIOD, SYSCTL_RCGCGPIO_R3},
    {GPIOE, SYSCTL_RCGCGPIO_R4},
    {GPIOF, SYSCTL_RCGCGPIO_R5},
    {GPIOG, SYSCTL_RCGCGPIO_R6},
    {GPIOH, SYSCTL_RCGCGPIO_R7},
    {GPIOJ, SYSCTL_RCGCGPIO_R8},
    {GPIOK, SYSCTL_RCGCGPIO_R9},
    {GPIOL, SYSCTL_RCGCGPIO_R10},
    {GPIOM, SYSCTL_RCGCGPIO_R11},
    {GPION, SYSCTL_RCGCGPIO_R12},
    {GPIOP, SYSCTL_RCGCGPIO_R13},
};

static ret_t clock_enable(GPIO_Type *port);
static ret_t set_dir(gpio_pin_t pin, gpio_dir_t dir);
static ret_t config_alt_func(gpio_pin_t pin, uint8_t alt_func);
static ret_t config_digital(gpio_pin_t pin, gpio_pull_t pull, bool is_open_drain);
static ret_t config_analog(gpio_pin_t pin);
static ret_t config_drive(gpio_pin_t pin, gpio_drive_t drive);

ret_t gpio_init(gpio_pin_t pin, gpio_config_t cfg)
{
    // Enable clock to port
    CHECK_RET(clock_enable(pin.port));

    // Set pin direction
    CHECK_RET(set_dir(pin, cfg.dir));

    if (cfg.is_digital) {
        // Configure as digital
        CHECK_RET(config_digital(pin, cfg.pull, cfg.is_open_drain));
    }
    else if (cfg.is_analog) {
        // Configure as analog
        CHECK_RET(config_analog(pin));
    }
    else if (cfg.alt_func != 0) {
        // Configure with alternate function
        CHECK_RET(config_alt_func(pin, cfg.alt_func));
    }
    else {
        return RET_INVALID;
    }

    // Set drive
    if (cfg.drive != DRIVE_2MA) {
        CHECK_RET(config_drive(pin, cfg.drive));
    }

    return RET_OK;
}

ret_t gpio_read(gpio_pin_t pin, gpio_value_t *value)
{
    uint32_t read_addr = (uint32_t)pin.port + GPIO_DATA_OFFSET + (BIT2 << pin.pin);
    uint32_t read_value = *(volatile uint32_t *)read_addr;
    *value = read_value >> pin.pin;

    return RET_OK;
}

ret_t gpio_write(gpio_pin_t pin, gpio_value_t value)
{
    uint32_t write_addr = (uint32_t)pin.port + GPIO_DATA_OFFSET + (BIT2 << pin.pin);
    *(volatile uint32_t *)write_addr = (value << pin.pin);

    return RET_OK;
}

ret_t gpio_toggle(gpio_pin_t pin)
{
    uint32_t toggle_addr = (uint32_t)pin.port + GPIO_DATA_OFFSET + (BIT2 << pin.pin);
    *(volatile uint32_t *)toggle_addr ^= (1U << pin.pin);

    return RET_OK;
}

static ret_t clock_enable(GPIO_Type *port)
{
    uint32_t rcgc_mask = 0;

    // Find corresponding RCGC mask
    for (int i = 0; i < NUM_PORTS; i++) {
        if (port == gpio_port_map[i].port) {
            rcgc_mask = gpio_port_map[i].rcgc_mask;
            SYSCTL->RCGCGPIO |= rcgc_mask;
            break;
        }
    }
    if (rcgc_mask == 0) {
        // Invalid port
        return RET_INVALID;
    }

    // Wait until port ready
    // TODO: Replace with timer
    uint32_t count = 1000000;
    while (1) {
        if (SYSCTL->PRGPIO & rcgc_mask) {
            break;
        }
        count--;
        if (count == 0) {
            return RET_TIMEDOUT;
        }
    }
    return RET_OK;
}

static ret_t set_dir(gpio_pin_t pin, gpio_dir_t dir)
{
    if (dir == INPUT) {
        pin.port->DIR &= ~(1U << pin.pin);
    }
    else if (dir == OUTPUT) {
        pin.port->DIR |= (1U << pin.pin);
    }
    else {
        return RET_INVALID;
    }

    return RET_OK;
}

static ret_t config_digital(gpio_pin_t pin, gpio_pull_t pull, bool is_open_drain)
{
    uint32_t bit_mask = (1U << pin.pin);

    pin.port->DEN |= bit_mask;
    pin.port->AFSEL &= ~bit_mask;

    // Configure pull
    if (pull == PULL_UP) {
        pin.port->PUR |= bit_mask;
    }
    else if (pull == PULL_DOWN) {
        pin.port->PDR |= bit_mask;
    }
    else if (pull == PULL_NONE) {
        pin.port->PUR &= ~bit_mask;
        pin.port->PDR &= ~bit_mask;
    }
    else {
        return RET_INVALID;
    }

    // Configure open drain
    if (is_open_drain) {
        pin.port->ODR |= bit_mask;
    }

    return RET_OK;
}

static ret_t config_analog(gpio_pin_t pin)
{
    pin.port->AMSEL |= (1U << pin.pin);

    return RET_OK;
}

static ret_t config_alt_func(gpio_pin_t pin, uint8_t alt_func)
{
    pin.port->AFSEL |= (1U << pin.pin);

    pin.port->PCTL |= (alt_func << (4 * pin.pin));

    return RET_OK;
}

static ret_t config_drive(gpio_pin_t pin, gpio_drive_t drive)
{
    uint32_t bit_mask = (1U << pin.pin);

    if (drive == DRIVE_4MA) {
        pin.port->DR4R |= bit_mask;
    }
    else if (drive == DRIVE_6MA) {
        pin.port->PP |= 1;
        pin.port->PC |= 1;
        pin.port->DR8R |= bit_mask;
    }
    else if (drive == DRIVE_8MA) {
        pin.port->DR8R |= bit_mask;
    }
    else if (drive == DRIVE_10MA) {
        pin.port->PP |= 1;
        pin.port->PC |= 3;
        pin.port->DR8R |= bit_mask;
        pin.port->DR12R |= bit_mask;
    }
    else if (drive == DRIVE_12MA) {
        pin.port->PP |= 1;
        pin.port->PC |= 3;
        pin.port->DR4R |= bit_mask;
        pin.port->DR8R |= bit_mask;
        pin.port->DR12R |= bit_mask;
    }
    else {
        return RET_INVALID;
    }

    return RET_OK;
}
