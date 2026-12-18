#include "mcu_drivers/gpio/gpio.h"
#include "mcu_drivers/timer/timer.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

int main(void)
{
    gpio_status_t gpio_status;
    timer_status_t timer_status;

    // Configure pin A4 as PWM
    gpio_pin_t pin = {GPIO_PORTA, 4};
    gpio_config_t pin_config = {
        .dir = GPIO_DIR_OUTPUT,
        .use_alt_func = true,
        .alt_func = 3,
        .pull = GPIO_PULL_NONE,
        .drive = GPIO_DRIVE_2MA,
        .use_slew_rate_control = false,
        .mode = GPIO_MODE_DIGITAL,
        .use_open_drain = false,
        .use_interrupt = false
    };
    // Configure timer 2A for PWM, 50% duty cycle
    timer_id_t timer = { .module = 2, .timer = TIMER_A };
    timer_config_t timer_config = {
        .mode = TIMER_MODE_PWM,
        .count_dir = TIMER_COUNT_DIR_DOWN,
        .count_period = 1000,
        .duty_cycle = 50,
        .invert_pwm = false,
        .use_interrupt = false
    };

    // Initialize components
    gpio_status = gpio_init(pin, pin_config);
    if (gpio_status != GPIO_OK) {
        while (1) {}
    }
    timer_status = timer_init(timer, timer_config);
    if (timer_status != TIMER_OK) {
        while (1) {}
    }
    timer_start(timer);

    while (1) {}
}
