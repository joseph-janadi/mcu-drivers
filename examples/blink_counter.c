#include "mcu_drivers/gpio/gpio.h"
#include <stdbool.h>

int main(void)
{
    // Configure pin N1 (built-in LED) as digital out
    gpio_pin_t led_pin = {GPIO_PORTN, 1};
    gpio_config_t led_config = {
        .dir = GPIO_DIR_OUTPUT,
        .use_alt_func = false,
        .pull = GPIO_PULL_NONE,
        .drive = GPIO_DRIVE_2MA,
        .use_slew_rate_control = false,
        .mode = GPIO_MODE_DIGITAL,
        .use_open_drain = false,
        .use_interrupt = false
    };
    gpio_init(led_pin, led_config);

    volatile uint32_t count;
    while (1) {
        gpio_write(led_pin, GPIO_HIGH);
        for (count = 1000000; count > 0; count--) {}
        gpio_write(led_pin, GPIO_LOW);
        for (count = 1000000; count > 0; count--) {}
    }

    return 0;
}
