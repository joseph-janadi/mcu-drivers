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

    return TIMER_OK;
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
    // Use
    if (config.use != TIMER_USE_INDIVIDUAL && config.use != TIMER_USE_CONCATENATED) {
        return TIMER_ERR_USE;
    }
    // Count direction
    if (config.count_dir != TIMER_COUNT_DIR_UP && config.count_dir !=
            TIMER_COUNT_DIR_DOWN) {
        return TIMER_ERR_COUNT_DIR;
    }
    // Concatenated must use both timers
    if (config.use == TIMER_USE_CONCATENATED && timer_id.timer != TIMER_BOTH) {
        return TIMER_ERR_CONFLICT;
    }
    // Prescaler cannot be used with both timers
    if (config.use_prescaler && timer_id.timer == TIMER_BOTH) {
        return TIMER_ERR_CONFLICT;
    }
    // RTC must use concatenated
    if (config.mode == TIMER_MODE_RTC && config.use != TIMER_USE_CONCATENATED) {
        return TIMER_ERR_CONFLICT;
    }
    // RTC must use count dir up
    if (config.mode == TIMER_MODE_RTC && config.count_dir != TIMER_COUNT_DIR_UP) {
        return TIMER_ERR_CONFLICT;
    }
    // Edge count, edge time, and PWM must use individual
    if ((config.mode == TIMER_MODE_EDGE_COUNT || config.mode == TIMER_MODE_EDGE_TIME
            || config.mode == TIMER_MODE_PWM) && config.use != TIMER_USE_INDIVIDUAL) {
        return TIMER_ERR_CONFLICT;
    }
    // PWM must use count dir down
    if (config.mode == TIMER_MODE_PWM && config.count_dir != TIMER_COUNT_DIR_DOWN) {
        return TIMER_ERR_CONFLICT;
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
