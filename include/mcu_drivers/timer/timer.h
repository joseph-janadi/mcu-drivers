/** @file timer.h
 *  @brief A timer driver for ARM Cortex-M MCUs.
 */

#ifndef __TIMER_H__
#define __TIMER_H__

#include "mcu_drivers/timer/timer_types.h"

/**
 * @brief Initializes a timer
 *
 * Enables the clock to the timer module and fully configures the timer
 * according to @p config. If the timer was already configured, it is completely
 * reconfigured.
 *
 * @param[in] timer_id The timer to initialize.
 * @param[in] config The timer configuration.
 *
 * @return See @ref timer_status_t
 */
timer_status_t timer_init(timer_id_t timer_id, timer_config_t config);

/**
 * @brief Sets a timer's callback
 *
 * Its callback is called when its interrupt is enabled in timer_init() and its
 * interrupt occurs.
 *
 * @param[in] timer_id  The target timer.
 * @param[in] cb_type   The type of callback to set (TIMER_CB_TYPE_DEFAULT or
 *                      TIMER_CB_TYPE_MATCH).
 * @param[in] cb        The callback function.
 * @param[in] ctx       The context argument to be passed into the callback.
 */
void timer_set_callback(timer_id_t timer_id, timer_cb_type_t cb_type,
        timer_cb_t cb, void *ctx);

/**
 * @brief Starts a timer
 *
 * @pre timer_init() has been called for @p timer_id
 *
 * @param[in] timer_id The target timer
 */
void timer_start(timer_id_t timer_id);

/**
 * @brief Gets a timer's counter value converted to µs.
 *
 * @pre timer_init() has been called for @p timer_id.
 *
 * @param[in] timer_id The target timer.
 *
 * @return The value of the timer in µs.
 */
uint32_t timer_get_time_val_us(timer_id_t timer_id);

#endif // __TIMER_H__
