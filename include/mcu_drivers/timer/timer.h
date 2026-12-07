#ifndef __TIMER_H__
#define __TIMER_H__

#include <stdint.h>
#include "ti/devices/msp432e4/inc/msp432e401y.h"

typedef enum timer_config_mode {
    MODE_32_BIT = 0,
    MODE_32_BIT_RTC,
    MODE_16_BIT,
} timer_config_mode_t;

typedef enum timer_mode {
    ONE_SHOT = 0,
    PERIODIC,
} timer_mode_t;

#endif // __TIMER_H__
