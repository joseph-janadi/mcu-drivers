/** @file timer_hal.h
 *  @brief A timer HAL for ARM Cortex-M MCUs.
 */

#ifndef __TIMER_HAL_H__
#define __TIMER_HAL_H__

#include "mcu_drivers/timer/timer_types.h"

bool timer_hal_module_is_valid(timer_module_t module);

bool timer_hal_timer_is_valid(timer_t timer);

void timer_hal_module_enable(timer_module_t module);

bool timer_hal_module_is_ready(timer_module_t module);

#endif //__TIMER_HAL_H__
