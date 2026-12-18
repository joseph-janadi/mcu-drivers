#include "mcu_drivers/gpio/gpio.h"
#include "mcu_drivers/timer/timer.h"

#include <stdbool.h>
#include <stddef.h>

#define US_PER_SEC 1000000

volatile bool led_flag = false;

void timer0_cb(void *ctx);

int main(void)
{
    // Configure pin N1 (built-in LED) as digital out
    gpio_pin_t led_pin = {
        .port = GPIO_PORTN,
        .idx = 1};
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
    gpio_status_t gpio_status = gpio_init(led_pin, led_config);
    if (gpio_status != GPIO_OK) {
        while (1) {}
    }

    // Configure timer 0 to interrupt every second
    timer_id_t led_timer = {
        .module = 0,
        .timer = TIMER_A};
    timer_config_t led_timer_config = {
        .mode = TIMER_MODE_PERIODIC,
        .size = TIMER_SIZE_32,
        .count_dir = TIMER_COUNT_DIR_DOWN,
        .count_period = US_PER_SEC,
        .use_interrupt = true,
        .interrupt_config = {
            .use_timeout_interrupt = true,
            .use_match_interrupt = false
        }
    };
    timer_status_t timer_status = timer_init(led_timer, led_timer_config);
    if (timer_status != TIMER_OK) {
        while (1) {}
    }
    timer_set_callback(led_timer, TIMER_CB_TYPE_DEFAULT, timer0_cb, NULL);
    timer_start(led_timer);

    while (1) {
        if (led_flag) {
            led_flag = false;
            gpio_toggle(led_pin);
        }
    }

    return 0;
}

void timer0_cb(void *ctx)
{
    (void)ctx;
    led_flag = true;
}
