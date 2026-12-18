/** @file timer.h
 *  @brief A timer driver for ARM Cortex-M MCUs.
 */

#ifndef __TIMER_H__
#define __TIMER_H__

#include "mcu_drivers/timer/timer_types.h"

timer_status_t timer_init(timer_id_t timer_id, timer_config_t config);

void timer_set_callback(timer_id_t timer_id, timer_cb_type_t cb_type,
        timer_cb_t cb, void *ctx);

void timer_start(timer_id_t timer_id);

uint32_t timer_get_time_val_us(timer_id_t timer_id);

#endif // __TIMER_H__
