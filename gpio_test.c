/*
 * @file gpio_test.c
 *
 * @brief Tests GPIO functions
 */

#include "gpio.h"

int main(int argc, char *argv[])
{
    digital_test();
    analog_test();
    alt_func_test();
}

void digital_test(void)
{
    // Out
    gpio_cfg_t std_out_cfg = {
        .pin = {GPIOE, 4};
        .dir = OUTPUT;
    }

    // In
    gpio_cfg_t pu_in_cfg = {
        .pin = {GPIOE, 5};
        .dir = INPUT;
        .pull = PULL_UP;
    }
    gpio_cfg_t pd_in_cfg = {
        .pin = {GPIOE, 6};
        .dir = INPUT;
        .pull = PULL_DOWN;
    }
}

void digital_out_test(void)
{
    // Standard
    // Open drain
    // Drive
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
