/** @file timer_hal.h
 *  @brief A timer HAL for ARM Cortex-M MCUs.
 */

#ifndef __TIMER_HAL_H__
#define __TIMER_HAL_H__

#include "mcu_drivers/timer/timer_types.h"

bool timer_hal_module_is_valid(timer_module_t module);

bool timer_hal_timer_is_valid(timer_select_t timer);

bool timer_hal_count_period_fits(timer_size_t size,
        timer_count_period_t count_period);

void timer_hal_module_enable(timer_module_t module);

bool timer_hal_module_is_ready(timer_module_t module);

void timer_hal_timer_enable(timer_id_t timer_id);

void timer_hal_timer_disable(timer_id_t timer_id);

void timer_hal_config_mode(timer_id_t timer_id, timer_config_t config);

void timer_hal_set_callback(timer_id_t timer_id, timer_cb_type_t cb_type,
        timer_cb_t cb, void *ctx);

void timer_hal_config_interrupt(timer_id_t timer_id, timer_config_t config);


uint32_t timer_hal_get_time_val_us(timer_id_t timer_id);

#endif //__TIMER_HAL_H__
