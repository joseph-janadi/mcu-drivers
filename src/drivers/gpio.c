/*
 * @file gpio.c
 *
 * GPIO initialization and configuration
 *
 */

#include "drivers/gpio.h"

#define NUM_PORTS           14
#define NUM_PIN_IDXS        8
#define GPIO_DATA_OFFSET    0X0
#define ALT_FUNC_MAX        0xFU
#define PCTL_FIELD_WIDTH    4

/* Maps GPIO ports to their system control masks */
static const struct {
    GPIO_Type *port;
    uint32_t mask;
} port_mask_map[NUM_PORTS] = {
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

/* PRIVATE FUNCTION PROTOTYPES */
static gpio_status_t validate(gpio_pin_t pin, gpio_config_t config);
static gpio_status_t clock_enable(GPIO_Type *port);
static void set_dir(gpio_pin_t pin, gpio_dir_t dir);
static void config_digital(gpio_pin_t pin, gpio_pull_t pull, bool use_open_drain);
static void config_analog(gpio_pin_t pin);
static void config_alt_func(gpio_pin_t pin, bool use_alt_func,
        gpio_alt_func_t alt_func);
static void set_drive(gpio_pin_t pin, gpio_drive_t drive,
        bool use_slew_rate_control);
static void config_interrupt(gpio_pin_t pin, bool use_interrupt,
        gpio_interrupt_config_t interrupt_config);

/* PUBLIC FUNCTIONS */
gpio_status_t gpio_init(gpio_pin_t pin, gpio_config_t config)
{
    gpio_status_t status;

    // Validate parameters
    status = validate(pin, config);
    if (status != GPIO_OK) {
        return status;
    }

    // Enable clock to port
    status = clock_enable(pin.port);
    if (status != GPIO_OK) {
        return status;
    }

    // Set pin direction
    set_dir(pin, config.dir);

    // Configure pin alternate function
    config_alt_func(pin, config.use_alt_func, config.alt_func);

    // Set drive strength
    set_drive(pin, config.drive, config.use_slew_rate_control);

    // Configure pin function as digital or analog
    switch (config.mode) {
        case GPIO_MODE_DIGITAL:
            config_digital(pin, config.pull, config.use_open_drain);
            break;
        case GPIO_MODE_ANALOG:
            config_analog(pin);
            break;
    }

    // Configure pin interrupt
    config_interrupt(pin, config.use_interrupt, config.interrupt_config);

    return GPIO_OK;
}

gpio_value_t gpio_read(gpio_pin_t pin)
{
    /*
     * Sum the following to get the bit mask address:
     *      - The port's base address
     *      - The offset of the GPIODATA register
     *      - BIT2 shifted left by the pin number (bits [9:2] of the address bus is
     *      used as a mask)
     */
    uint32_t read_addr = (uint32_t)pin.port + GPIO_DATA_OFFSET + (BIT2 << pin.idx);

    return (HWREG(read_addr) == 0) ? GPIO_LOW : GPIO_HIGH;
}

void gpio_write(gpio_pin_t pin, gpio_value_t value)
{
    /*
     * Sum the following to get the bit mask address:
     *      - The port's base address
     *      - The offset of the GPIODATA register
     *      - BIT2 shifted left by the pin number (bits [9:2] of the address bus is
     *      used as a mask)
     */
    uint32_t write_addr = (uint32_t)pin.port + GPIO_DATA_OFFSET + (BIT2 << pin.idx);

    HWREG(write_addr) = (value << pin.idx);
}

void gpio_toggle(gpio_pin_t pin)
{
    /*
     * Sum the following to get the bit mask address:
     *      - The port's base address
     *      - The offset of the GPIODATA register
     *      - BIT2 shifted left by the pin number (bits [9:2] of the address bus is
     *      used as a mask)
     */
    uint32_t toggle_addr = (uint32_t)pin.port + GPIO_DATA_OFFSET + (BIT2 << pin.idx);

    HWREG(toggle_addr) ^= (1U << pin.idx);
}

/* PRIVATE FUNCTION DEFINITIONS */
static uint32_t port_to_mask(GPIO_Type *port)
{
    uint32_t port_mask = 0;

    for (int i = 0; i < NUM_PORTS; i++) {
        if (port == port_mask_map[i].port) {
            port_mask = port_mask_map[i].mask;
            break;
        }
    }

    return port_mask;
}

static gpio_status_t validate(gpio_pin_t pin, gpio_config_t config)
{
    if (port_to_mask(pin.port) == 0)
        return GPIO_ERR_PORT;
    if (pin.idx >= NUM_PIN_IDXS)
        return GPIO_ERR_PIN;
    if (config.dir != GPIO_DIR_INPUT && config.dir != GPIO_DIR_OUTPUT)
        return GPIO_ERR_DIR;
    if (config.mode != GPIO_MODE_DIGITAL && config.mode != GPIO_MODE_ANALOG)
        return GPIO_ERR_MODE;
    if (config.use_alt_func && config.alt_func > ALT_FUNC_MAX)
        return GPIO_ERR_ALT_FUNC;
    if (config.pull != GPIO_PULL_NONE && config.pull != GPIO_PULL_UP &&
            config.pull != GPIO_PULL_DOWN)
        return GPIO_ERR_PULL;
    if (config.drive > GPIO_DRIVE_12MA)
        return GPIO_ERR_DRIVE;

    return GPIO_OK;
}

static gpio_status_t clock_enable(GPIO_Type *port)
{
    uint32_t port_mask;

    // Get the bit mask of the port
    port_mask = port_to_mask(port);

    // Enable clock to port
    SYSCTL->RCGCGPIO |= port_mask;

    // Wait until port is ready
    // TODO: Replace counter with timer
    uint32_t count = 1000000;
    while (!(SYSCTL->PRGPIO & port_mask)) {
        count--;
        if (count == 0) {
            return GPIO_ERR_TIMEOUT;
        }
    }

    return GPIO_OK;
}

static void set_dir(gpio_pin_t pin, gpio_dir_t dir)
{
    switch (dir) {
        case GPIO_DIR_INPUT:
            pin.port->DIR &= ~(1U << pin.idx);
            break;
        case GPIO_DIR_OUTPUT:
            pin.port->DIR |= (1U << pin.idx);
            break;
    }
}

static void config_alt_func(gpio_pin_t pin, bool use_alt_func,
        gpio_alt_func_t alt_func)
{
    uint32_t pin_mask = 1U << pin.idx;

    if (use_alt_func) {
        pin.port->AFSEL |= pin_mask;
        pin.port->PCTL |= (alt_func << (PCTL_FIELD_WIDTH * pin.idx));
    }
    else {
        pin.port->AFSEL &= ~pin_mask;
    }
}

static void set_drive(gpio_pin_t pin, gpio_drive_t drive,
        bool use_slew_rate_control)
{
    uint32_t pin_mask = 1U << pin.idx;

    switch (drive) {
        case GPIO_DRIVE_2MA:
            pin.port->PC &= ~1U;
            pin.port->DR2R |= pin_mask;
            break;
        case GPIO_DRIVE_4MA:
            pin.port->PC &= ~1U;
            pin.port->DR4R |= pin_mask;
            break;
        case GPIO_DRIVE_6MA:
            pin.port->PP |= 1U;
            pin.port->PC |= 1U;
            pin.port->DR8R |= pin_mask;
            break;
        case GPIO_DRIVE_8MA:
            pin.port->PC &= ~1U;
            pin.port->DR8R |= pin_mask;
            break;
        case GPIO_DRIVE_10MA:
            pin.port->PP |= 1U;
            pin.port->PC |= 3U;
            pin.port->DR8R |= pin_mask;
            pin.port->DR12R |= pin_mask;
            break;
        case GPIO_DRIVE_12MA:
            pin.port->PP |= 1U;
            pin.port->PC |= 3U;
            pin.port->DR4R |= pin_mask;
            pin.port->DR8R |= pin_mask;
            pin.port->DR12R |= pin_mask;
            break;
    }

    // Configure slew rate control
    // Only available with 8-ma, 10-ma, or 12-ma drive strength
    if (use_slew_rate_control && drive >= GPIO_DRIVE_8MA) {
        pin.port->SLR |= pin_mask;
    }
    else {
        pin.port->SLR &= ~pin_mask;
    }
}

static void config_digital(gpio_pin_t pin, gpio_pull_t pull, bool use_open_drain)
{
    uint32_t pin_mask = 1U << pin.idx;

    // Enable digital mode, disable analog mode
    pin.port->DEN |= pin_mask;
    pin.port->AMSEL &= ~pin_mask;

    // Configure pull
    switch (pull) {
        case GPIO_PULL_NONE:
            pin.port->PUR &= ~pin_mask;
            pin.port->PDR &= ~pin_mask;
            break;
        case GPIO_PULL_UP:
            pin.port->PUR |= pin_mask; // Automatically clears PDR
            break;
        case GPIO_PULL_DOWN:
            pin.port->PDR |= pin_mask; // Automatically clears PUR
            break;
    }

    // Configure open drain
    if (use_open_drain) {
        pin.port->ODR |= pin_mask;
    }
    else {
        pin.port->ODR &= ~pin_mask;
    }
}

static void config_analog(gpio_pin_t pin)
{
    pin.port->AMSEL |= (1U << pin.idx);
}

static void config_interrupt(gpio_pin_t pin, bool use_interrupt,
        gpio_interrupt_config_t interrupt_config)
{
    uint32_t pin_mask = 1U << pin.idx;

    if (use_interrupt) {
        // Disable pin interrupt before configuring
        pin.port->IM &= ~pin_mask;

        switch (interrupt_config) {
            case GPIO_INTERRUPT_DETECT_LOW:
                pin.port->IS |= pin_mask;
                pin.port->IEV &= ~pin_mask;
                break;
            case GPIO_INTERRUPT_DETECT_HIGH:
                pin.port->IS |= pin_mask;
                pin.port->IEV |= pin_mask;
                break;
            case GPIO_INTERRUPT_DETECT_FALLING:
                pin.port->IS &= ~pin_mask;
                pin.port->IEV &= ~pin_mask;
                pin.port->IBE &= ~pin_mask;
                break;
            case GPIO_INTERRUPT_DETECT_RISING:
                pin.port->IS &= ~pin_mask;
                pin.port->IEV |= pin_mask;
                pin.port->IBE &= ~pin_mask;
                break;
            case GPIO_INTERRUPT_DETECT_BOTH:
                pin.port->IS &= ~pin_mask;
                pin.port->IBE |= pin_mask;
                break;
        }
        
        // Clear any pending interrupts before enabling
        pin.port->ICR = pin_mask;
        pin.port->IM |= pin_mask;
    }
    else {
        pin.port->IM &= ~pin_mask;
    }
}
