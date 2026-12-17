#include "mcu_drivers/gpio/gpio.h"
#include "mcu_drivers/timer/timer.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define DEBOUNCE_PER_US 20000

volatile bool led_flag = false;
uint32_t prev_time = 0;

void button_callback(void *ctx);

int main(void)
{
    gpio_status_t gpio_status;
    timer_status_t timer_status;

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
        .use_interrupt = true,
        .interrupt_config = GPIO_INTERRUPT_FALLING
    };
    // Confgire timer 0 for debounce
    timer_id_t debounce_timer = {
        .module = 0,
        .timer = TIMER_A};
    timer_config_t debounce_timer_config = {
        .mode = TIMER_MODE_PERIODIC,
        .size = TIMER_SIZE_32,
        .count_dir = TIMER_COUNT_DIR_UP,
        .count_period = UINT32_MAX,
        .use_interrupt = false
    };

    // Initialize components
    gpio_status = gpio_init(led_pin, led_config);
    if (gpio_status != GPIO_OK) {
        while (1) {}
    }
    gpio_status = gpio_init(button_pin, button_config);
    if (gpio_status != GPIO_OK) {
        while (1) {}
    }
    gpio_set_callback(button_pin, button_callback, NULL);
    timer_status = timer_init(debounce_timer, debounce_timer_config);
    if (timer_status != TIMER_OK) {
        while (1) {}
    }
    timer_start(debounce_timer);

    uint32_t cur_time;

    while (1) {
        if (led_flag) {
            led_flag = false;
            cur_time = timer_get_time_val_us(debounce_timer);
            if ((cur_time - prev_time) > DEBOUNCE_PER_US) {
                prev_time = cur_time;
                gpio_status = gpio_toggle(led_pin);
            }
        }
    }

    return 0;
}

void button_callback(void *ctx)
{
    (void) ctx;
    led_flag = true;
}
