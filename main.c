#include "gpio.h"
#include <stdint.h>
#include <ti/devices/msp432e4/inc/msp432e401y.h>

int main(void)
{
    // Set up GPIOs
    GPIO_Type *led_port = GPION;
    uint8_t led_pin = 1;  // PN1, built-in LED

    gpio_enable(SYSCTL_RCGCGPIO_R12);  // Enable port N
    gpio_pin_init(led_port, led_pin, OUTPUT);

    // Blink
    while (1) {
        led_port->DATA ^= (1U << led_pin);
        for (int i = 0; i < 1000000; i++) {}
    }
}
