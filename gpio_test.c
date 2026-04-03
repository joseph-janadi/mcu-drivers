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
}

void digital_out_test(void)
{
    // Initialize built-in LED pin
    gpio_pin_t pinN1 = {GPION, 1};
    gpio_config_t std_out_cfg = {
        .dir = OUTPUT,
        .is_digital = true
    };
    gpio_init(pinN1, std_out_cfg);

    // Test read and write
    gpio_value_t val;
    gpio_read(pinN1, &val);
    if (val == LOW) {
        gpio_write(pinN1, HIGH);
    }
    for (int i = 0; i < 1000000; i++) {}
    gpio_read(pinN1, &val);
    if (val == HIGH) {
        gpio_write(pinN1, LOW);
    }
    for (int i = 0; i < 1000000; i++) {}

    // Test toggle
    gpio_toggle(pinN1);
    for (int i = 0; i < 1000000; i++) {}
    gpio_toggle(pinN1);
}

void digital_in_test(void)
{
}

void analog_test(void)
{
}

void alt_func_test(void)
{
}
