#include "unity.h"
#include "mcu_drivers/gpio/gpio.h"
#include "mcu_drivers/gpio/mock_gpio_hal.h"

TEST_SOURCE_FILE("src/gpio/gpio.c")

void setUp(void)
{
}

void tearDown(void)
{
}

void test_gpio_init_digital_out_returns_ok(void)
{
    gpio_status_t status;
    gpio_pin_t pin = { .port = GPIO_PORTE, .idx = 4 };
    gpio_config_t config = {
        .dir = GPIO_DIR_OUTPUT,
        .use_alt_func = false,
        .pull = GPIO_PULL_NONE,
        .drive = GPIO_DRIVE_2MA,
        .mode = GPIO_MODE_DIGITAL,
        .use_open_drain = false,
        .use_interrupt = false
    };

    gpio_hal_port_is_valid_ExpectAndReturn(pin.port, true);
    gpio_hal_idx_is_valid_ExpectAndReturn(pin.idx, true);
    gpio_hal_clock_enable_Expect(pin.port);
    for (int i = 0; i < 10; i++) {
        gpio_hal_clock_is_ready_ExpectAndReturn(pin.port, false);
    }
    gpio_hal_clock_is_ready_ExpectAndReturn(pin.port, true);
    gpio_hal_set_dir_Expect(pin, config.dir);
    gpio_hal_config_alt_func_Expect(pin, config.use_alt_func, config.alt_func);
    gpio_hal_set_drive_Expect(pin, config.drive);
    gpio_hal_set_pull_Expect(pin, config.pull);
    gpio_hal_set_open_drain_Expect(pin, config.use_open_drain);
    gpio_hal_set_slew_rate_Expect(pin, config.use_slew_rate_control, config.drive);
    gpio_hal_config_digital_Expect(pin);
    gpio_hal_config_interrupt_Expect(pin, config.use_interrupt, config.interrupt_config);

    status = gpio_init(pin, config);

    TEST_ASSERT_EQUAL(GPIO_OK, status);
}

void test_gpio_init_analog_in_returns_ok(void)
{
    gpio_status_t status;
    gpio_pin_t pin = { .port = GPIO_PORTE, .idx = 4 };
    gpio_config_t config = {
        .dir = GPIO_DIR_INPUT,
        .use_alt_func = false,
        .pull = GPIO_PULL_NONE,
        .drive = GPIO_DRIVE_2MA,
        .mode = GPIO_MODE_ANALOG,
        .use_open_drain = false,
        .use_interrupt = false
    };

    gpio_hal_port_is_valid_ExpectAndReturn(pin.port, true);
    gpio_hal_idx_is_valid_ExpectAndReturn(pin.idx, true);
    gpio_hal_clock_enable_Expect(pin.port);
    for (int i = 0; i < 10; i++) {
        gpio_hal_clock_is_ready_ExpectAndReturn(pin.port, false);
    }
    gpio_hal_clock_is_ready_ExpectAndReturn(pin.port, true);
    gpio_hal_set_dir_Expect(pin, config.dir);
    gpio_hal_config_alt_func_Expect(pin, config.use_alt_func, config.alt_func);
    gpio_hal_set_drive_Expect(pin, config.drive);
    gpio_hal_config_analog_Expect(pin);
    gpio_hal_config_interrupt_Expect(pin, config.use_interrupt, config.interrupt_config);

    status = gpio_init(pin, config);

    TEST_ASSERT_EQUAL(GPIO_OK, status);
}

void test_gpio_init_invalid_port_returns_err(void)
{
    gpio_status_t status;
    gpio_pin_t pin = { .port = GPIO_PORTO, .idx = 4 };
    gpio_config_t config = {};

    gpio_hal_port_is_valid_ExpectAndReturn(pin.port, false);

    status = gpio_init(pin, config);

    TEST_ASSERT_EQUAL(GPIO_ERR_PORT, status);
}

void test_gpio_init_invalid_pin_idx_returns_err(void)
{
    gpio_status_t status;
    gpio_pin_t pin = { .port = GPIO_PORTA, .idx = 8 };
    gpio_config_t config = {};

    gpio_hal_port_is_valid_ExpectAndReturn(pin.port, true);
    gpio_hal_idx_is_valid_ExpectAndReturn(pin.idx, false);

    status = gpio_init(pin, config);

    TEST_ASSERT_EQUAL(GPIO_ERR_PIN, status);
}

void test_gpio_init_invalid_alt_func_returns_err(void)
{
    gpio_status_t status;
    gpio_pin_t pin = { .port = GPIO_PORTE, .idx = 4 };
    gpio_config_t config = {
        .dir = GPIO_DIR_OUTPUT,
        .use_alt_func = true,
        .alt_func = 20
    };

    gpio_hal_port_is_valid_ExpectAndReturn(pin.port, true);
    gpio_hal_idx_is_valid_ExpectAndReturn(pin.idx, true);
    gpio_hal_alt_func_is_valid_ExpectAndReturn(config.alt_func, false);

    status = gpio_init(pin, config);

    TEST_ASSERT_EQUAL(GPIO_ERR_ALT_FUNC, status);
}

void test_gpio_init_invalid_drive_returns_err(void)
{
    gpio_status_t status;
    gpio_pin_t pin = { .port = GPIO_PORTE, .idx = 4 };
    gpio_config_t config = {
        .dir = GPIO_DIR_OUTPUT,
        .use_alt_func = false,
        .drive = 20
    };

    gpio_hal_port_is_valid_ExpectAndReturn(pin.port, true);
    gpio_hal_idx_is_valid_ExpectAndReturn(pin.idx, true);

    status = gpio_init(pin, config);

    TEST_ASSERT_EQUAL(GPIO_ERR_DRIVE, status);
}

void test_gpio_init_analog_open_drain_returns_err(void)
{
    gpio_status_t status;
    gpio_pin_t pin = { .port = GPIO_PORTE, .idx = 4 };
    gpio_config_t config = {
        .dir = GPIO_DIR_INPUT,
        .use_alt_func = false,
        .drive = GPIO_DRIVE_2MA,
        .pull = GPIO_PULL_NONE,
        .use_open_drain = true,
        .mode = GPIO_MODE_ANALOG
    };

    gpio_hal_port_is_valid_ExpectAndReturn(pin.port, true);
    gpio_hal_idx_is_valid_ExpectAndReturn(pin.idx, true);

    status = gpio_init(pin, config);

    TEST_ASSERT_EQUAL(GPIO_ERR_CONFLICT, status);
}

void test_gpio_init_analog_pull_up_returns_err(void)
{
    gpio_status_t status;
    gpio_pin_t pin = { .port = GPIO_PORTE, .idx = 4 };
    gpio_config_t config = {
        .dir = GPIO_DIR_INPUT,
        .use_alt_func = false,
        .drive = GPIO_DRIVE_2MA,
        .pull = GPIO_PULL_UP,
        .use_open_drain = false,
        .mode = GPIO_MODE_ANALOG
    };

    gpio_hal_port_is_valid_ExpectAndReturn(pin.port, true);
    gpio_hal_idx_is_valid_ExpectAndReturn(pin.idx, true);

    status = gpio_init(pin, config);

    TEST_ASSERT_EQUAL(GPIO_ERR_CONFLICT, status);
}

void test_gpio_init_output_use_interrupt_returns_err(void)
{
    gpio_status_t status;
    gpio_pin_t pin = { .port = GPIO_PORTE, .idx = 4 };
    gpio_config_t config = {
        .dir = GPIO_DIR_OUTPUT,
        .use_alt_func = false,
        .pull = GPIO_PULL_NONE,
        .drive = GPIO_DRIVE_2MA,
        .mode = GPIO_MODE_DIGITAL,
        .use_open_drain = false,
        .use_interrupt = true
    };

    gpio_hal_port_is_valid_ExpectAndReturn(pin.port, true);
    gpio_hal_idx_is_valid_ExpectAndReturn(pin.idx, true);

    status = gpio_init(pin, config);

    TEST_ASSERT_EQUAL(GPIO_ERR_CONFLICT, status);
}
