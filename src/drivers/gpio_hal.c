#include "drivers/gpio_hal.h"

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

static uint32_t port_to_mask(GPIO_Type *port);
static uint32_t data_mask_addr(gpio_pin_t pin);

/* PUBLIC FUNCTIONS */
bool gpio_hal_port_is_valid(GPIO_Type *port)
{
    for (int i = 0; i < NUM_PORTS; i++) {
        if (port == port_mask_map[i].port) {
            return true;
        }
    }

    return false;
}

bool gpio_hal_idx_is_valid(uint8_t idx)
{
    return idx < NUM_PIN_IDXS;
}

bool gpio_hal_alt_func_is_valid(gpio_alt_func_t alt_func)
{
    if (alt_func > ALT_FUNC_MAX)
        return false;

    return true;
}

void gpio_hal_clock_enable(GPIO_Type *port)
{
    uint32_t port_mask = port_to_mask(port);

    SYSCTL->RCGCGPIO |= port_mask;
}

bool gpio_hal_clock_is_ready(GPIO_Type *port)
{
    uint32_t port_mask = port_to_mask(port);

    return SYSCTL->PRGPIO & port_mask ? true : false;
}

void gpio_hal_set_dir(gpio_pin_t pin, gpio_dir_t dir)
{
    switch (dir) {
        case GPIO_DIR_INPUT:
            pin.port->DIR &= ~(1U << pin.idx);
            break;
        case GPIO_DIR_OUTPUT:
            pin.port->DIR |= (1U << pin.idx);
            break;
        default:
            break;
    }
}

void gpio_hal_config_alt_func(gpio_pin_t pin, bool use_alt_func,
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

void gpio_hal_set_drive(gpio_pin_t pin, gpio_drive_t drive,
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
        default:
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

void gpio_hal_config_digital(gpio_pin_t pin, gpio_pull_t pull, bool use_open_drain)
{
    uint32_t pin_mask = 1U << pin.idx;

    // Disable analog mode, enable digital mode
    pin.port->AMSEL &= ~pin_mask;
    pin.port->DEN |= pin_mask;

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
        default:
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

void gpio_hal_config_analog(gpio_pin_t pin)
{
    uint32_t pin_mask = 1U << pin.idx;

    // Disable digital mode, enable analog mode
    pin.port->DEN &= ~pin_mask;
    pin.port->AMSEL |= pin_mask;
}

void gpio_hal_config_interrupt(gpio_pin_t pin, bool use_interrupt,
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
                pin.port->IBE &= ~pin_mask;
                break;
            case GPIO_INTERRUPT_DETECT_HIGH:
                pin.port->IS |= pin_mask;
                pin.port->IEV |= pin_mask;
                pin.port->IBE &= ~pin_mask;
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
            default:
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

gpio_value_t gpio_hal_read(gpio_pin_t pin)
{
    uint32_t read_addr = data_mask_addr(pin);

    return (HWREG(read_addr) == 0) ? GPIO_LOW : GPIO_HIGH;
}

void gpio_hal_write(gpio_pin_t pin, gpio_value_t value)
{
    uint32_t write_addr = data_mask_addr(pin);

    HWREG(write_addr) = (value << pin.idx);
}

void gpio_hal_toggle(gpio_pin_t pin)
{
    uint32_t toggle_addr = data_mask_addr(pin);

    HWREG(toggle_addr) ^= (1U << pin.idx);
}

/* PRIVATE FUNCTIONS */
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

static uint32_t data_mask_addr(gpio_pin_t pin)
{
    /*
     * Sum the following to get the bit mask address:
     *      - The port's base address
     *      - The offset of the GPIODATA register
     *      - BIT2 shifted left by the pin number (bits [9:2] of the address bus is
     *      used as a mask)
     */
    return (uint32_t)pin.port + GPIO_DATA_OFFSET + (BIT2 << pin.idx);
}
