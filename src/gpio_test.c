/*
 * @file gpio_test.c
 *
 * @brief Tests GPIO functions
 */

#include "drivers/gpio.h"

void digital_test(void);
void digital_out_test(void);
void digital_in_test(void);
void analog_test(void);
void alt_func_test(void);

// LED pin
gpio_pin_t led_pin = {GPION, 1};
gpio_config_t led_cfg = {
    .dir = OUTPUT,
    .is_digital = true
};

// Button pin
gpio_pin_t btn_pin = {GPIOJ, 0};
gpio_config_t btn_cfg = {
    .dir = INPUT,
    .is_digital = true,
    .pull = PULL_UP
};

int main(void)
{
    digital_test();
}

void digital_test(void)
{
    // Initialize button and LED
    gpio_init(btn_pin, btn_cfg);
    gpio_init(led_pin, led_cfg);

    digital_out_test();
    digital_in_test();
}

void digital_out_test(void)
{
    gpio_value_t led_val;

    // Read LED state, then change state
    led_val = gpio_read(led_pin);
    if (led_val == LOW) {
        gpio_write(led_pin, HIGH);
    }
    else if (led_val == HIGH) {
        gpio_write(led_pin, LOW);
    }
    for (int i = 0; i < 1000000; i++) {}

    // Read LED state, then change state
    led_val = gpio_read(led_pin);
    if (led_val == LOW) {
        gpio_write(led_pin, HIGH);
    }
    else if (led_val == HIGH) {
        gpio_write(led_pin, LOW);
    }
    for (int i = 0; i < 1000000; i++) {}

    // Toggle LED twice
    gpio_toggle(led_pin);
    for (int i = 0; i < 1000000; i++) {}
    gpio_toggle(led_pin);
}

void digital_in_test(void)
{
    gpio_value_t btn_val;

    // Turn LED on when button pressed (LOW) and off when not pressed (HIGH)
    for (int i = 0; i < 10000000; i++) {
        btn_val = gpio_read(btn_pin);
        if (btn_val == HIGH) {
            gpio_write(led_pin, LOW);
        }
        else if (btn_val == LOW) {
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
