/*
 * @file gpio.c
 *
 * GPIO initialization and configuration
 *
 */

#include "drivers/gpio.h"

#define NUM_PORTS (14)
#define NUM_PINS (7)
#define GPIO_DATA_OFFSET (0X0)

/* Maps GPIO ports to their system control masks */
static const struct {
    GPIO_Type *port;
    uint32_t rcgc_val;
} port_rcgc_map[NUM_PORTS] = {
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

static void clock_enable(GPIO_Type *port);
static void set_dir(gpio_pin_t pin, gpio_dir_t dir);
static void config_digital(gpio_pin_t pin, gpio_pull_t pull, bool open_drain);
static void config_analog(gpio_pin_t pin);
static void config_alt_func(gpio_pin_t pin, uint8_t alt_func);
static void set_drive(gpio_pin_t pin, gpio_drive_t drive);

void gpio_init(gpio_pin_t pin, gpio_config_t config)
{
    // Enable clock to port
    clock_enable(pin.port);

    // Set pin direction
    set_dir(pin, config.dir);

    // Configure function as digital, analog, or alternate
    if (config.is_digital) {
        config_digital(pin, config.pull, config.open_drain);
    }
    else if (config.is_analog) {
        config_analog(pin);
    }
    else if (config.alt_func) {
        config_alt_func(pin, config.alt_func);
    }
    else {
        fatal_error(ERR_GPIO_FUNC);
    }

    // Set drive
    if (config.drive != DRIVE_2MA) {
        set_drive(pin, config.drive);
    }
}

/*
 * Sum the following to get the bit mask address:
 *      - The port's base address
 *      - The offset of the GPIODATA register
 *      - BIT2 shifted left by the pin number (bits [9:2] of the address bus is
 *      used as a mask)
 *
 * Get the pin's data value by reading from the pin index of this address
 */
gpio_value_t gpio_read(gpio_pin_t pin)
{
    uint32_t read_addr = (uint32_t)pin.port + GPIO_DATA_OFFSET + (BIT2 << pin.pin);

    return (HWREG(read_addr) == 0) ? LOW : HIGH;
}

/*
 * Sum the following to get the bit mask address:
 *      - The port's base address
 *      - The offset of the GPIODATA register
 *      - BIT2 shifted left by the pin number (bits [9:2] of the address bus is
 *      used as a mask)
 *
 * Set the pin's data value by writing to the pin index of this address
 */
void gpio_write(gpio_pin_t pin, gpio_value_t value)
{
    uint32_t write_addr = (uint32_t)pin.port + GPIO_DATA_OFFSET + (BIT2 << pin.pin);
    HWREG(write_addr) = (value << pin.pin);
}

/*
 * Sum the following to get the bit mask address:
 *      - The port's base address
 *      - The offset of the GPIODATA register
 *      - BIT2 shifted left by the pin number (bits [9:2] of the address bus is
 *      used as a mask)
 *
 * Toggle the pin's data value by reading from/writing to the pin index of this
 * address
 */
void gpio_toggle(gpio_pin_t pin)
{
    // Base address of GPIO port + offset of GPIODATA register + pin offset
    uint32_t toggle_addr = (uint32_t)pin.port + GPIO_DATA_OFFSET + (BIT2 << pin.pin);
    HWREG(toggle_addr) ^= (1U << pin.pin);
}

static void clock_enable(GPIO_Type *port)
{
    uint32_t rcgc_val = 0;

    // Get the RCGC value corresponding to the port
    for (int i = 0; i < NUM_PORTS; i++) {
        if (port == port_rcgc_map[i].port) {
            rcgc_val = port_rcgc_map[i].rcgc_val;
            SYSCTL->RCGCGPIO |= rcgc_val;
            break;
        }
    }
    // If rcgc_val not set, port is invalid
    if (rcgc_val == 0) {
        fatal_error(ERR_GPIO_CLK_ENABLE);
    }

    // Wait until port is ready
    uint32_t count = 1000000;
    while (1) {
        if (SYSCTL->PRGPIO & rcgc_val) {
            break;
        }

        count--;
        if (count == 0) {
            fatal_error(ERR_GPIO_CLK_READY);
        }
    }
}

static void set_dir(gpio_pin_t pin, gpio_dir_t dir)
{
    switch (dir) {
        case INPUT:
            pin.port->DIR &= ~(1U << pin.pin);
            break;

        case OUTPUT:
            pin.port->DIR |= (1U << pin.pin);
            break;

        default:
            fatal_error(ERR_GPIO_PIN_DIR);
            break;
    }
}

static void config_digital(gpio_pin_t pin, gpio_pull_t pull, bool open_drain)
{
    uint32_t bit_val = (1U << pin.pin);

    pin.port->DEN |= bit_val;
    pin.port->AFSEL &= ~bit_val;

    // Configure pull
    switch (pull) {
        case PULL_UP:
            pin.port->PUR |= bit_val;
            break;

        case PULL_DOWN:
            pin.port->PDR |= bit_val;
            break;

        case PULL_NONE:
            pin.port->PUR &= ~bit_val;
            pin.port->PDR &= ~bit_val;
            break;

        default:
            fatal_error(ERR_GPIO_PULL);
            break;
    }

    // Configure open drain
    if (open_drain) {
        pin.port->ODR |= bit_val;
    }
}

static void config_analog(gpio_pin_t pin)
{
    pin.port->AMSEL |= (1U << pin.pin);
}

static void config_alt_func(gpio_pin_t pin, uint8_t alt_func)
{
    pin.port->AFSEL |= (1U << pin.pin);

    pin.port->PCTL |= (alt_func << (4 * pin.pin));
}

static void set_drive(gpio_pin_t pin, gpio_drive_t drive)
{
    uint32_t bit_val = (1U << pin.pin);

    switch (drive) {
        case DRIVE_4MA:
            pin.port->DR4R |= bit_val;
            break;

        case DRIVE_6MA:
            pin.port->PP |= 1;
            pin.port->PC |= 1;
            pin.port->DR8R |= bit_val;
            break;

        case DRIVE_8MA:
            pin.port->DR8R |= bit_val;
            break;

        case DRIVE_10MA:
            pin.port->PP |= 1;
            pin.port->PC |= 3;
            pin.port->DR8R |= bit_val;
            pin.port->DR12R |= bit_val;
            break;

        case DRIVE_12MA:
            pin.port->PP |= 1;
            pin.port->PC |= 3;
            pin.port->DR4R |= bit_val;
            pin.port->DR8R |= bit_val;
            pin.port->DR12R |= bit_val;
            break;

        default:
            fatal_error(ERR_GPIO_DRIVE);
            break;
    }
}
