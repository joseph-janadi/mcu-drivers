/** @file timer_hal.c
 */

/*** INCLUDES ***/
#include "mcu_drivers/timer/timer_hal.h"

#include "ti/devices/msp432e4/inc/msp432e401y.h"

/*** DEFINES ***/
#define NUM_MODULES 8

/*** PUBLIC FUNCTIONS ***/
bool timer_hal_module_is_valid(timer_module_t module)
{
    if (module >= NUM_MODULES) {
        return false;
    }

    return true;
}

bool timer_hal_timer_is_valid(timer_t timer)
{
    if (timer != TIMER_A && timer != TIMER_B && timer != TIMER_BOTH) {
        return false;
    }

    return true;
}

void timer_hal_module_enable(timer_module_t module)
{
    SYSCTL->RCGCTIMER |= (1U << module);
}

bool timer_hal_module_is_ready(timer_module_t module)
{
    return (SYSCTL->PRTIMER & (1U << module)) != 0U;
}
