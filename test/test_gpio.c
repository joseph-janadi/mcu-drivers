#include "unity.h"
#include "gpio.h"
#include "mock_gpio_hal.h"

void setUp(void)
{
}

void tearDown(void)
{
}

void test_gpio_init_should_return_ok_when_config_output(void)
{
    gpio_status_t status;
    gpio_pin_t pin = { .port = GPIOE, .idx = 4 };
    gpio_config_t config = {
        .dir = GPIO_DIR_OUTPUT,
        .use_alt_func = false,
        .pull = GPIO_PULL_NONE,
        .drive = GPIO_DRIVE_2MA,
        .mode = GPIO_MODE_DIGITAL,
        .use_open_drain = false,
        .use_interrupt = false
    };

    validate_ExpectAndReturn(pin, config, GPIO_OK);
    clock_enable_ExpectAndReturn(pin.port, GPIO_OK);
    set_dir_Expect(pin, config.dir);
    config_alt_func_Expect(pin, config.use_alt_func, config.alt_func);
    set_drive_Expect(pin, config.drive, config.use_slew_rate_control);
    config_digital_Expect(pin, config.pull, config.use_open_drain);
    config_interrupt_Expect(pin, config.use_interrupt, config.interrupt_config);

    status = gpio_init(pin, config);

    TEST_ASSERT_EQUAL(GPIO_OK, status);
}
