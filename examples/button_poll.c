#include "mcu_drivers/gpio/gpio.h"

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

    // Configure pin J0 (built-in button) as digital in, pull-up
    gpio_pin_t button_pin = {GPIO_PORTJ, 0};
    gpio_config_t button_config = {
        .dir = GPIO_DIR_INPUT,
        .use_alt_func = false,
        .pull = GPIO_PULL_UP,
        .drive = GPIO_DRIVE_2MA,
        .use_slew_rate_control = false,
        .mode = GPIO_MODE_DIGITAL,
        .use_open_drain = false,
        .use_interrupt = false,
    };

    // Initialize pins
    gpio_init(led_pin, led_config);
    gpio_init(button_pin, button_config);

    gpio_status_t status;
    gpio_value_t button_value;
    gpio_value_t led_target_value;

    while (1) {
        // Read button value
        status = gpio_read(button_pin, &button_value);
        if (status != GPIO_OK) {
            while (1) {}
        }

        // Turn LED on if button pressed, off if not pressed
        led_target_value = (button_value == GPIO_HIGH) ? GPIO_LOW : GPIO_HIGH;
        status = gpio_write(led_pin, led_target_value);
        if (status != GPIO_OK) {
            while (1) {}
        }
    }

    return 0;
}
