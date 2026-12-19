/** @file timer_hal.h
 *  @brief A timer HAL for ARM Cortex-M MCUs.
 */

#ifndef __TIMER_HAL_H__
#define __TIMER_HAL_H__

#include "mcu_drivers/timer/timer_types.h"

/**
 * @brief Validates the timer module value.
 *
 * @param[in] module The module value.
 *
 * @return The validity of the module value (true or false).
 */
bool timer_hal_module_is_valid(timer_module_t module);

/**
 * @brief Validates the timer value.
 *
 * @param[in] module The target timer value.
 *
 * @return The validity of the timer value (true or false).
 */
bool timer_hal_timer_is_valid(timer_select_t timer);

/**
 * @brief Checks that the target period fits the timer size.
 *
 * @param[in] size          The size of the timer (16- or 32-bit).
 * @param[in] count_period  The target count period (µs in one-shot/periodic
 *                          mode, s in RTC mode).
 *
 * @return Whether the period fits the timer size or not.
 */
bool timer_hal_count_period_fits(timer_size_t size,
        timer_count_period_t count_period);

/**
 * @brief Provides a clock to a timer module.
 *
 * @param[in] module The target module.
 */
void timer_hal_module_enable(timer_module_t module);

/**
 * @brief Checks if the module is ready.
 *
 * @param[in] module The target module.
 *
 * @return The module has a clock (true) or not (false).
 */
bool timer_hal_module_is_ready(timer_module_t module);

/**
 * @brief Enables the timer to begin counting or capturing.
 *
 * @param[in] timer_id The target timer.
 */
void timer_hal_timer_enable(timer_id_t timer_id);

/**
 * @brief Disables the timer.
 *
 * @param[in] timer_id The target timer.
 */
void timer_hal_timer_disable(timer_id_t timer_id);

/**
 * @brief Configures the timer based on its mode.
 *
 * @param[in] timer_id  The target timer.
 * @param[in] config    The desired timer configuration.
 */
void timer_hal_config_mode(timer_id_t timer_id, timer_config_t config);

/**
 * @brief Sets a timer's callback.
 *
 * @param[in] timer_id  The target timer.
 * @param[in] cb_type   The type of callback to set (TIMER_CB_TYPE_DEFAULT or
 *                      TIMER_CB_TYPE_MATCH).
 * @param[in] cb        The callback function.
 * @param[in] ctx       The context argument to be passed into the callback.
 */
void timer_hal_set_callback(timer_id_t timer_id, timer_cb_type_t cb_type,
        timer_cb_t cb, void *ctx);

/**
 * @brief Configures a timer's interrupt.
 *
 * @param[in] timer_id  The target timer.
 * @param[in] config    The desired timer configuration.
 */
void timer_hal_config_interrupt(timer_id_t timer_id, timer_config_t config);

/**
 * @brief Gets a timer's counter value converted to µs.
 *
 * @param[in] timer_id The target timer.
 *
 * @return The value of the timer in µs.
 */
uint32_t timer_hal_get_time_val_us(timer_id_t timer_id);

#endif //__TIMER_HAL_H__
