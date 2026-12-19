/** @file timer.c
 */

/*** INCLUDES ***/
#include "mcu_drivers/timer/timer.h"

#include "mcu_drivers/timer/timer_hal.h"

#include <stdint.h>

/*** DEFINES ***/
#define TIMER_CLK_TIMEOUT_COUNT 1000000

/*** PRIVATE PROTOTYPES ***/
static timer_status_t validate_timer_id(timer_id_t timer_id);
static timer_status_t validate(timer_id_t timer_id, timer_config_t config);
static timer_status_t module_enable(timer_module_t module);

/*** PUBLIC FUNCTIONS ***/
timer_status_t timer_init(timer_id_t timer_id, timer_config_t config)
{
    timer_status_t status;

    // Validate timer configuration
    status = validate(timer_id, config);
    if (status != TIMER_OK) {
        return status;
    }

    // Enable the clock to the timer module
    status = module_enable(timer_id.module);
    if (status != TIMER_OK) {
        return status;
    }

    // Disable the timer
    timer_hal_timer_disable(timer_id);

    // Configure the timer based on its mode
    timer_hal_config_mode(timer_id, config);

    // Configure interrupts
    timer_hal_config_interrupt(timer_id, config);

    return TIMER_OK;
}

void timer_set_callback(timer_id_t timer_id, timer_cb_type_t cb_type,
        timer_cb_t cb, void *ctx)
{
    timer_hal_set_callback(timer_id,cb_type, cb, ctx);
}

void timer_start(timer_id_t timer_id)
{
    timer_hal_timer_enable(timer_id);
}

uint32_t timer_get_time_val_us(timer_id_t timer_id)
{
    return timer_hal_get_time_val_us(timer_id);
}

/*** PRIVATE FUNCTIONS ***/
static timer_status_t validate_timer_id(timer_id_t timer_id)
{
    if (!timer_hal_module_is_valid(timer_id.module)) {
        return TIMER_ERR_MODULE;
    }
    if (!timer_hal_timer_is_valid(timer_id.timer)) {
        return TIMER_ERR_TIMER;
    }

    return TIMER_OK;
}

/* Checks that timer and config options are valid and compatible */
static timer_status_t validate(timer_id_t timer_id, timer_config_t config)
{
    timer_status_t status = validate_timer_id(timer_id);
    if (status != TIMER_OK) {
        return status;
    }
    // Mode
    if (config.mode != TIMER_MODE_ONE_SHOT && config.mode != TIMER_MODE_PERIODIC &&
            config.mode != TIMER_MODE_RTC && config.mode != TIMER_MODE_EDGE_COUNT &&
            config.mode != TIMER_MODE_EDGE_TIME && config.mode != TIMER_MODE_PWM) {
        return TIMER_ERR_MODE;
    }
    // Size
    if (config.size != TIMER_SIZE_16 && config.size != TIMER_SIZE_32) {
        return TIMER_ERR_SIZE;
    }
    // 32-bit size must use timer A
    if (config.size == TIMER_SIZE_32 && timer_id.timer != TIMER_A) {
        return TIMER_ERR_CONFLICT;
    }
    // Count direction
    if (config.count_dir != TIMER_COUNT_DIR_UP && config.count_dir !=
            TIMER_COUNT_DIR_DOWN) {
        return TIMER_ERR_COUNT_DIR;
    }
    // RTC must use concatenated timers
    if (config.mode == TIMER_MODE_RTC && config.size != TIMER_SIZE_32) {
        return TIMER_ERR_CONFLICT;
    }
    // Edge count, edge time, and PWM must use individual timers
    if ((config.mode == TIMER_MODE_EDGE_COUNT || config.mode == TIMER_MODE_EDGE_TIME
            || config.mode == TIMER_MODE_PWM) && config.size != TIMER_SIZE_16) {
        return TIMER_ERR_CONFLICT;
    }
    // RTC must use count dir up
    if (config.mode == TIMER_MODE_RTC && config.count_dir != TIMER_COUNT_DIR_UP) {
        return TIMER_ERR_CONFLICT;
    }
    // PWM must use count dir down
    if (config.mode == TIMER_MODE_PWM && config.count_dir != TIMER_COUNT_DIR_DOWN) {
        return TIMER_ERR_CONFLICT;
    }
    // Count period and timer must be compatible
    if (!timer_hal_count_period_fits(config.size, config.count_period)) {
        return TIMER_ERR_CONFLICT;
    }
    // Edge mode event type
    if (config.mode == TIMER_MODE_EDGE_COUNT || config.mode == TIMER_MODE_EDGE_TIME) {
        if (config.event_type != TIMER_EVENT_TYPE_NEGATIVE_EDGE &&
                config.event_type != TIMER_EVENT_TYPE_POSITIVE_EDGE &&
                config.event_type != TIMER_EVENT_TYPE_BOTH_EDGES) {
            return TIMER_ERR_EVENT_TYPE;
        }
    }
    // PWM mode event type
    if (config.mode == TIMER_MODE_PWM && config.use_interrupt) {
        if (config.event_type != TIMER_EVENT_TYPE_NEGATIVE_EDGE &&
                config.event_type != TIMER_EVENT_TYPE_POSITIVE_EDGE &&
                config.event_type != TIMER_EVENT_TYPE_BOTH_EDGES) {
            return TIMER_ERR_EVENT_TYPE;
        }
    }

    return TIMER_OK;
}

static timer_status_t module_enable(timer_module_t module)
{
    timer_hal_module_enable(module);

    // Wait until timer module is ready or timeout
    volatile uint32_t count = TIMER_CLK_TIMEOUT_COUNT;
    while (!timer_hal_module_is_ready(module)) {
        count--;
        if (count == 0) {
            return TIMER_ERR_TIMEOUT;
        }
    }

    return TIMER_OK;
}
