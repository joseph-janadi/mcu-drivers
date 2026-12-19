#include "unity.h"
#include "mcu_drivers/timer/timer.h"
#include "mcu_drivers/timer/mock_timer_hal.h"

TEST_SOURCE_FILE("src/timer/timer.c")

void setUp(void)
{
}

void tearDown(void)
{
}

void test_timer_init_invalid_module_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 100, .timer = TIMER_A };
    timer_config_t config = {
        .mode = TIMER_MODE_ONE_SHOT,
        .size = TIMER_SIZE_16,
        .count_dir = TIMER_COUNT_DIR_UP,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, false);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_MODULE, status);
}

void test_timer_init_invalid_timer_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = 100 };
    timer_config_t config = {
        .mode = TIMER_MODE_ONE_SHOT,
        .size = TIMER_SIZE_16,
        .count_dir = TIMER_COUNT_DIR_UP,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, false);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_TIMER, status);
}

void test_timer_init_invalid_mode_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_A };
    timer_config_t config = {
        .mode = 100,
        .size = TIMER_SIZE_16,
        .count_dir = TIMER_COUNT_DIR_UP,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_MODE, status);
}

void test_timer_init_invalid_size_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_A };
    timer_config_t config = {
        .mode = TIMER_MODE_PERIODIC,
        .size = 100,
        .count_dir = TIMER_COUNT_DIR_UP,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_SIZE, status);
}

void test_timer_init_32_bit_timer_b_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_B };
    timer_config_t config = {
        .mode = TIMER_MODE_PERIODIC,
        .size = TIMER_SIZE_32,
        .count_dir = TIMER_COUNT_DIR_UP,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_CONFLICT, status);
}

void test_timer_init_invalid_count_dir_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_A };
    timer_config_t config = {
        .mode = TIMER_MODE_ONE_SHOT,
        .size = TIMER_SIZE_16,
        .count_dir = 100,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_COUNT_DIR, status);
}

void test_timer_init_16_bit_rtc_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_A };
    timer_config_t config = {
        .mode = TIMER_MODE_RTC,
        .size = TIMER_SIZE_16,
        .count_dir = TIMER_COUNT_DIR_UP,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_CONFLICT, status);
}

void test_timer_init_32_bit_edge_count_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_A };
    timer_config_t config = {
        .mode = TIMER_MODE_EDGE_COUNT,
        .size = TIMER_SIZE_32,
        .count_dir = TIMER_COUNT_DIR_DOWN,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_CONFLICT, status);
}

void test_timer_init_32_bit_edge_time_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_A };
    timer_config_t config = {
        .mode = TIMER_MODE_EDGE_TIME,
        .size = TIMER_SIZE_32,
        .count_dir = TIMER_COUNT_DIR_DOWN,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_CONFLICT, status);
}

void test_timer_init_32_bit_pwm_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_A };
    timer_config_t config = {
        .mode = TIMER_MODE_PWM,
        .size = TIMER_SIZE_32,
        .count_dir = TIMER_COUNT_DIR_DOWN,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_CONFLICT, status);
}

void test_timer_init_rtc_count_down_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_A };
    timer_config_t config = {
        .mode = TIMER_MODE_RTC,
        .size = TIMER_SIZE_32,
        .count_dir = TIMER_COUNT_DIR_DOWN,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_CONFLICT, status);
}

void test_timer_init_pwm_count_up_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_A };
    timer_config_t config = {
        .mode = TIMER_MODE_PWM,
        .size = TIMER_SIZE_16,
        .count_dir = TIMER_COUNT_DIR_UP,
        .count_period = UINT32_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_CONFLICT, status);
}

void test_timer_init_16_bit_invalid_count_period_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_A };
    timer_config_t config = {
        .mode = TIMER_MODE_ONE_SHOT,
        .size = TIMER_SIZE_16,
        .count_dir = TIMER_COUNT_DIR_UP,
        .count_period = UINT32_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);
    timer_hal_count_period_fits_ExpectAndReturn(timer_id.timer,
            config.count_period, false);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_CONFLICT, status);
}

void test_timer_init_module_never_ready_returns_err(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_A };
    timer_config_t config = {
        .mode = TIMER_MODE_ONE_SHOT,
        .size = TIMER_SIZE_16,
        .count_dir = TIMER_COUNT_DIR_UP,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);
    timer_hal_count_period_fits_ExpectAndReturn(timer_id.timer,
            config.count_period, true);
    timer_hal_module_enable_Expect(timer_id.module);
    timer_hal_module_is_ready_IgnoreAndReturn(false);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_ERR_TIMEOUT, status);
}

void test_timer_init_16_bit_one_shot_count_up_returns_ok(void)
{
    timer_status_t status;

    timer_id_t timer_id = { .module = 0, .timer = TIMER_A };
    timer_config_t config = {
        .mode = TIMER_MODE_ONE_SHOT,
        .size = TIMER_SIZE_16,
        .count_dir = TIMER_COUNT_DIR_UP,
        .count_period = UINT16_MAX,
        .match_period = 0,
        .use_interrupt = false,
        .interrupt_config = {0}
    };

    timer_hal_module_is_valid_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_is_valid_ExpectAndReturn(timer_id.timer, true);
    timer_hal_count_period_fits_ExpectAndReturn(timer_id.timer,
            config.count_period, true);
    timer_hal_module_enable_Expect(timer_id.module);
    for (int i = 0; i < 10; i++) {
        timer_hal_module_is_ready_ExpectAndReturn(timer_id.module, false);
    }
    timer_hal_module_is_ready_ExpectAndReturn(timer_id.module, true);
    timer_hal_timer_disable_Expect(timer_id);
    timer_hal_config_mode_Expect(timer_id, config);
    timer_hal_config_interrupt_Expect(timer_id, config);

    status = timer_init(timer_id, config);

    TEST_ASSERT_EQUAL(TIMER_OK, status);
}
