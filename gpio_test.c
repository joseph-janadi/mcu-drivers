/*
 * @file gpio_test.c
 *
 * @brief Tests GPIO functions
 */

#include "gpio.h"

void digital_test(void);
void digital_out_test(void);
void digital_in_test(void);
void analog_test(void);
void alt_func_test(void);

int main(void)
{
    digital_test();
}

void digital_test(void)
{
    digital_out_test();
    digital_in_test();
}

void digital_out_test(void)
{
    // Initialize built-in LED pin
    gpio_pin_t test_pin = {GPION, 1};
    gpio_config_t test_cfg = {
        .dir = OUTPUT,
        .is_digital = true
    };
    gpio_init(test_pin, test_cfg);

    // Test read and write
    gpio_value_t val;
    gpio_read(test_pin, &val);
    if (val == LOW) {
        gpio_write(test_pin, HIGH);
    }
    for (int i = 0; i < 1000000; i++) {}
    gpio_read(test_pin, &val);
    if (val == HIGH) {
        gpio_write(test_pin, LOW);
    }
    for (int i = 0; i < 1000000; i++) {}

    // Test toggle
    gpio_toggle(test_pin);
    for (int i = 0; i < 1000000; i++) {}
    gpio_toggle(test_pin);
}

void digital_in_test(void)
{
    // Initialize built-in button and LED
    gpio_pin_t btn_pin = {GPIOJ, 0};
    gpio_pin_t led_pin = {GPION, 1};
    gpio_config_t btn_cfg = {
        .dir = INPUT,
        .is_digital = true,
        .pull = PULL_UP
    };
    gpio_config_t led_cfg = {
        .dir = OUTPUT,
        .is_digital = true
    };
    gpio_init(btn_pin, btn_cfg);
    gpio_init(led_pin, led_cfg);

    gpio_value_t val;
    for (int i = 0; i < 10000000; i++) {
        gpio_read(btn_pin, &val);
        if (val == HIGH) {
            gpio_write(led_pin, LOW);
        }
        if (val == LOW) {
            gpio_write(led_pin, HIGH);
        }
    }
}

void analog_test(void)
{
}

void alt_func_test(void)
{
}
