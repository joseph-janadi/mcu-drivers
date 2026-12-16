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
/* Maps gpio_port_t to GPIO_Type, system control mask, and IRQ */
static const struct {
    GPIO_Type *port;
    uint32_t mask;
    IRQn_Type irqn;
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

/* Maps a GPIO port and pin to its callback function and context */
static struct {
    gpio_cb_t cb;
    void *ctx;
} callback_map[][NUM_PIN_IDXS] = {
    [GPIO_PORTA] = { {0} },
    [GPIO_PORTB] = { {0} },
    [GPIO_PORTC] = { {0} },
    [GPIO_PORTD] = { {0} },
    [GPIO_PORTE] = { {0} },
    [GPIO_PORTF] = { {0} },
    [GPIO_PORTG] = { {0} },
    [GPIO_PORTH] = { {0} },
    [GPIO_PORTJ] = { {0} },
    [GPIO_PORTK] = { {0} },
    [GPIO_PORTL] = { {0} },
    [GPIO_PORTM] = { {0} },
    [GPIO_PORTN] = { {0} },
    [GPIO_PORTP] = { {0} },
    [GPIO_PORTQ] = { {0} },
};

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

        uint32_t irqn = port_map[pin.port].irqn;
        if (pin.port == GPIO_PORTP || pin.port == GPIO_PORTQ) {
            irqn += pin.idx; // Port P and Q IRQ numbers are consecutive
        }
        NVIC_EnableIRQ(irqn);
    }
    else {
        pin_port->IM &= ~pin_mask;
    }
}

void gpio_hal_set_callback(gpio_pin_t pin, gpio_cb_t cb, void *ctx)
{
    callback_map[pin.port][pin.idx].cb = cb;
    callback_map[pin.port][pin.idx].ctx = ctx;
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
static void irq_helper(GPIO_Type *port, gpio_port_t port_idx)
{
    for (int pin = 0; pin < NUM_PIN_IDXS; pin++) {
        uint32_t pin_mask = 1U << pin;
        if (port->MIS & pin_mask) {
            port->ICR = pin_mask;

            gpio_cb_t cb = callback_map[port_idx][pin].cb;
            void *ctx = callback_map[port_idx][pin].ctx;

            if (cb) {
                cb(ctx);
            }
        }
    }
}

static void irq_helper_pq(GPIO_Type *port, gpio_port_t port_idx, uint8_t pin)
{
    uint32_t pin_mask = 1U << pin;
    if (port->MIS & pin_mask) {
        port->ICR = pin_mask;

        gpio_cb_t cb = callback_map[port_idx][pin].cb;
        void *ctx = callback_map[port_idx][pin].ctx;

        if (cb) {
            cb(ctx);
        }
    }
}

void GPIOA_IRQHandler(void)
{
    irq_helper(GPIOA, GPIO_PORTA);
}

void GPIOB_IRQHandler(void)
{
    irq_helper(GPIOB, GPIO_PORTB);
}

void GPIOC_IRQHandler(void)
{
    irq_helper(GPIOC, GPIO_PORTC);
}

void GPIOD_IRQHandler(void)
{
    irq_helper(GPIOD, GPIO_PORTD);
}

void GPIOE_IRQHandler(void)
{
    irq_helper(GPIOE, GPIO_PORTE);
}

void GPIOF_IRQHandler(void)
{
    irq_helper(GPIOF, GPIO_PORTF);
}

void GPIOG_IRQHandler(void)
{
    irq_helper(GPIOG, GPIO_PORTG);
}

void GPIOH_IRQHandler(void)
{
    irq_helper(GPIOH, GPIO_PORTH);
}

void GPIOJ_IRQHandler(void)
{
    irq_helper(GPIOJ, GPIO_PORTJ);
}

void GPIOK_IRQHandler(void)
{
    irq_helper(GPIOK, GPIO_PORTK);
}

void GPIOL_IRQHandler(void)
{
    irq_helper(GPIOL, GPIO_PORTL);
}

void GPIOM_IRQHandler(void)
{
    irq_helper(GPIOM, GPIO_PORTM);
}

void GPION_IRQHandler(void)
{
    irq_helper(GPION, GPIO_PORTN);
}

void GPIOP0_IRQHandler(void)
{
    irq_helper_pq(GPIOP, GPIO_PORTP, 0);
}

void GPIOP1_IRQHandler(void)
{
    irq_helper_pq(GPIOP, GPIO_PORTP, 1);
}

void GPIOP2_IRQHandler(void)
{
    irq_helper_pq(GPIOP, GPIO_PORTP, 2);
}

void GPIOP3_IRQHandler(void)
{
    irq_helper_pq(GPIOP, GPIO_PORTP, 3);
}

void GPIOP4_IRQHandler(void)
{
    irq_helper_pq(GPIOP, GPIO_PORTP, 4);
}

void GPIOP5_IRQHandler(void)
{
    irq_helper_pq(GPIOP, GPIO_PORTP, 5);
}

void GPIOP6_IRQHandler(void)
{
    irq_helper_pq(GPIOP, GPIO_PORTP, 6);
}

void GPIOP7_IRQHandler(void)
{
    irq_helper_pq(GPIOP, GPIO_PORTP, 7);
}

void GPIOQ0_IRQHandler(void)
{
    irq_helper_pq(GPIOQ, GPIO_PORTQ, 0);
}

void GPIOQ1_IRQHandler(void)
{
    irq_helper_pq(GPIOQ, GPIO_PORTQ, 1);
}

void GPIOQ2_IRQHandler(void)
{
    irq_helper_pq(GPIOQ, GPIO_PORTQ, 2);
}

void GPIOQ3_IRQHandler(void)
{
    irq_helper_pq(GPIOQ, GPIO_PORTQ, 3);
}

void GPIOQ4_IRQHandler(void)
{
    irq_helper_pq(GPIOQ, GPIO_PORTQ, 4);
}

void GPIOQ5_IRQHandler(void)
{
    irq_helper_pq(GPIOQ, GPIO_PORTQ, 5);
}

void GPIOQ6_IRQHandler(void)
{
    irq_helper_pq(GPIOQ, GPIO_PORTQ, 6);
}

void GPIOQ7_IRQHandler(void)
{
    irq_helper_pq(GPIOQ, GPIO_PORTQ, 7);
}
