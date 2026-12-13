/*** INCLUDES ***/
#include "mcu_drivers/gpio/gpio_hal.h"

#include "ti/devices/msp432e4/inc/msp432e401y.h"

/*** DEFINES ***/
#ifndef HWREG
#define HWREG(x) (*((volatile uint32_t *)(x)))
#endif

#define NUM_PORTS           14
#define NUM_PIN_IDXS        8
#define GPIO_DATA_OFFSET    0X0
#define ALT_FUNC_MAX        0xFU
#define PCTL_FIELD_WIDTH    4

/*** PRIVATE DATA ***/
/* Maps gpio_port_t to GPIO_Type and system control mask */
static const struct {
    GPIO_Type *port;
    uint32_t mask;
    IRQn_Type irq;
} port_map[] = {
    [GPIO_PORTA] = {GPIOA, SYSCTL_RCGCGPIO_R0, GPIOA_IRQn},
    [GPIO_PORTB] = {GPIOB, SYSCTL_RCGCGPIO_R1, GPIOB_IRQn},
    [GPIO_PORTC] = {GPIOC, SYSCTL_RCGCGPIO_R2, GPIOC_IRQn},
    [GPIO_PORTD] = {GPIOD, SYSCTL_RCGCGPIO_R3, GPIOD_IRQn},
    [GPIO_PORTE] = {GPIOE, SYSCTL_RCGCGPIO_R4, GPIOE_IRQn},
    [GPIO_PORTF] = {GPIOF, SYSCTL_RCGCGPIO_R5, GPIOF_IRQn},
    [GPIO_PORTG] = {GPIOG, SYSCTL_RCGCGPIO_R6, GPIOG_IRQn},
    [GPIO_PORTH] = {GPIOH, SYSCTL_RCGCGPIO_R7, GPIOH_IRQn},
    [GPIO_PORTJ] = {GPIOJ, SYSCTL_RCGCGPIO_R8, GPIOJ_IRQn},
    [GPIO_PORTK] = {GPIOK, SYSCTL_RCGCGPIO_R9, GPIOK_IRQn},
    [GPIO_PORTL] = {GPIOL, SYSCTL_RCGCGPIO_R10, GPIOL_IRQn},
    [GPIO_PORTM] = {GPIOM, SYSCTL_RCGCGPIO_R11, GPIOM_IRQn},
    [GPIO_PORTN] = {GPION, SYSCTL_RCGCGPIO_R12, GPION_IRQn},
    [GPIO_PORTP] = {GPIOP, SYSCTL_RCGCGPIO_R13, GPIOP0_IRQn},
    [GPIO_PORTQ] = {GPIOQ, SYSCTL_RCGCGPIO_R14, GPIOQ0_IRQn},
};

static gpio_cb_t gpioj0_cb;
static void *gpioj0_ctx;

/*** PRIVATE PROTOTYPES ***/
static uint32_t data_mask_addr(gpio_pin_t pin);

/*** PUBLIC FUNCTIONS ***/
bool gpio_hal_port_is_valid(gpio_port_t port)
{
    if (port_map[port].port) {
        return true;
    }

    return false;
}

bool gpio_hal_idx_is_valid(uint8_t idx)
{
    return idx < NUM_PIN_IDXS;
}

bool gpio_hal_alt_func_is_valid(gpio_alt_func_t alt_func)
{
    if (alt_func > ALT_FUNC_MAX) {
        return false;
    }

    return true;
}

void gpio_hal_port_enable(gpio_port_t port)
{
    SYSCTL->RCGCGPIO |= port_map[port].mask;
}

bool gpio_hal_port_is_ready(gpio_port_t port)
{
    if (SYSCTL->PRGPIO & port_map[port].mask) {
        return true;
    }

    return false;
}

void gpio_hal_set_dir(gpio_pin_t pin, gpio_dir_t dir)
{
    GPIO_Type *pin_port = port_map[pin.port].port;
    uint32_t pin_mask = 1U << pin.idx;

    switch (dir) {
        case GPIO_DIR_INPUT:
            pin_port->DIR &= ~pin_mask;
            break;
        case GPIO_DIR_OUTPUT:
            pin_port->DIR |= pin_mask;
            break;
    }
}

void gpio_hal_config_alt_func(gpio_pin_t pin, bool use_alt_func,
        gpio_alt_func_t alt_func)
{
    GPIO_Type *pin_port = port_map[pin.port].port;
    uint32_t pin_mask = 1U << pin.idx;

    if (use_alt_func) {
        pin_port->AFSEL |= pin_mask;
        pin_port->PCTL |= (alt_func << (PCTL_FIELD_WIDTH * pin.idx));
    }
    else {
        pin_port->AFSEL &= ~pin_mask;
    }
}

void gpio_hal_set_drive(gpio_pin_t pin, gpio_drive_t drive)
{
    GPIO_Type *pin_port = port_map[pin.port].port;
    uint32_t pin_mask = 1U << pin.idx;

    switch (drive) {
        case GPIO_DRIVE_2MA:
            pin_port->PC &= ~1U;
            pin_port->DR2R |= pin_mask;
            break;
        case GPIO_DRIVE_4MA:
            pin_port->PC &= ~1U;
            pin_port->DR4R |= pin_mask;
            break;
        case GPIO_DRIVE_6MA:
            pin_port->PP |= 1U;
            pin_port->PC |= 1U;
            pin_port->DR8R |= pin_mask;
            break;
        case GPIO_DRIVE_8MA:
            pin_port->PC &= ~1U;
            pin_port->DR8R |= pin_mask;
            break;
        case GPIO_DRIVE_10MA:
            pin_port->PP |= 1U;
            pin_port->PC |= 3U;
            pin_port->DR8R |= pin_mask;
            pin_port->DR12R |= pin_mask;
            break;
        case GPIO_DRIVE_12MA:
            pin_port->PP |= 1U;
            pin_port->PC |= 3U;
            pin_port->DR4R |= pin_mask;
            pin_port->DR8R |= pin_mask;
            pin_port->DR12R |= pin_mask;
            break;
    }
}

void gpio_hal_set_pull(gpio_pin_t pin, gpio_pull_t pull)
{
    GPIO_Type *pin_port = port_map[pin.port].port;
    uint32_t pin_mask = 1U << pin.idx;

    switch (pull) {
        case GPIO_PULL_NONE:
            pin_port->PUR &= ~pin_mask;
            pin_port->PDR &= ~pin_mask;
            break;
        case GPIO_PULL_UP:
            pin_port->PUR |= pin_mask; // Automatically clears PDR
            break;
        case GPIO_PULL_DOWN:
            pin_port->PDR |= pin_mask; // Automatically clears PUR
            break;
    }
}

void gpio_hal_set_open_drain(gpio_pin_t pin, bool use_open_drain)
{
    GPIO_Type *pin_port = port_map[pin.port].port;
    uint32_t pin_mask = 1U << pin.idx;

    if (use_open_drain) {
        pin_port->ODR |= pin_mask;
    }
    else {
        pin_port->ODR &= ~pin_mask;
    }
}

void gpio_hal_set_slew_rate(gpio_pin_t pin, bool use_slew_rate_control,
        gpio_drive_t drive)
{
    GPIO_Type *pin_port = port_map[pin.port].port;
    uint32_t pin_mask = 1U << pin.idx;

    // Only available with 8-ma, 10-ma, or 12-ma drive strength
    if (use_slew_rate_control && drive >= GPIO_DRIVE_8MA) {
        pin_port->SLR |= pin_mask;
    }
    else {
        pin_port->SLR &= ~pin_mask;
    }
}

void gpio_hal_config_digital(gpio_pin_t pin)
{
    GPIO_Type *pin_port = port_map[pin.port].port;
    uint32_t pin_mask = 1U << pin.idx;

    // Disable analog mode, enable digital mode
    pin_port->AMSEL &= ~pin_mask;
    pin_port->DEN |= pin_mask;
}

void gpio_hal_config_analog(gpio_pin_t pin)
{
    GPIO_Type *pin_port = port_map[pin.port].port;
    uint32_t pin_mask = 1U << pin.idx;

    // Disable digital-mode settings, enable analog mode
    pin_port->DEN &= ~pin_mask;
    pin_port->PUR &= ~pin_mask;
    pin_port->PDR &= ~pin_mask;
    pin_port->ODR &= ~pin_mask;
    pin_port->SLR &= ~pin_mask;
    pin_port->AMSEL |= pin_mask;
}

void gpio_hal_config_interrupt(gpio_pin_t pin, bool use_interrupt,
        gpio_interrupt_config_t interrupt_config)
{
    GPIO_Type *pin_port = port_map[pin.port].port;
    uint32_t pin_mask = 1U << pin.idx;

    if (use_interrupt) {
        // Disable pin interrupt before configuring
        pin_port->IM &= ~pin_mask;

        switch (interrupt_config) {
            case GPIO_INTERRUPT_LOW:
                pin_port->IS |= pin_mask;
                pin_port->IEV &= ~pin_mask;
                pin_port->IBE &= ~pin_mask;
                break;
            case GPIO_INTERRUPT_HIGH:
                pin_port->IS |= pin_mask;
                pin_port->IEV |= pin_mask;
                pin_port->IBE &= ~pin_mask;
                break;
            case GPIO_INTERRUPT_FALLING:
                pin_port->IS &= ~pin_mask;
                pin_port->IEV &= ~pin_mask;
                pin_port->IBE &= ~pin_mask;
                break;
            case GPIO_INTERRUPT_RISING:
                pin_port->IS &= ~pin_mask;
                pin_port->IEV |= pin_mask;
                pin_port->IBE &= ~pin_mask;
                break;
            case GPIO_INTERRUPT_BOTH:
                pin_port->IS &= ~pin_mask;
                pin_port->IBE |= pin_mask;
                break;
            default:
                break;
        }
        
        // Clear any pending interrupts before enabling
        pin_port->ICR = pin_mask;
        pin_port->IM |= pin_mask;

        NVIC_EnableIRQ(port_map[pin.port].irq);
    }
    else {
        pin_port->IM &= ~pin_mask;
    }
}

void gpio_hal_set_callback(gpio_cb_t gpio_cb, void *ctx)
{
    gpioj0_cb = gpio_cb;
    gpioj0_ctx = ctx;
}

gpio_value_t gpio_hal_read(gpio_pin_t pin)
{
    uint32_t read_addr = data_mask_addr(pin);

    return HWREG(read_addr) ? GPIO_HIGH : GPIO_LOW;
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

/*** PRIVATE FUNCTIONS ***/
/*
 * Sum the following to get the bit mask address:
 *      - The port's base address
 *      - The offset of the GPIODATA register
 *      - BIT2 shifted left by the pin number (bits [9:2] of the address bus is
 *      used as a mask)
 */
static uint32_t data_mask_addr(gpio_pin_t pin)
{
    GPIO_Type *pin_port = port_map[pin.port].port;

    return (uint32_t)pin_port + GPIO_DATA_OFFSET + (BIT2 << pin.idx);
}

/*** INTERRUPT HANDLERS ***/
void GPIOJ_IRQHandler(void)
{
    if (GPIOJ->RIS & BIT0) {
        GPIOJ->ICR = BIT0;
        if (gpioj0_cb) {
            gpioj0_cb(gpioj0_ctx);
        }
    }
}
