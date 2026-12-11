/** @file timer_types.h
 */

#ifndef __TIMER_TYPES_H__
#define __TIMER_TYPES_H__

#include <stdbool.h>
#include <stdint.h>

typedef uint8_t timer_module_t;

typedef enum {
    TIMER_A,
    TIMER_B,
    TIMER_BOTH
} timer_t;

typedef struct {
    timer_module_t module;
    timer_t timer;
} timer_id_t;

typedef enum {
    TIMER_MODE_ONE_SHOT,
    TIMER_MODE_PERIODIC,
    TIMER_MODE_RTC,
    TIMER_MODE_EDGE_COUNT,
    TIMER_MODE_EDGE_TIME,
    TIMER_MODE_PWM
} timer_mode_t;

typedef enum {
    TIMER_USE_INDIVIDUAL,
    TIMER_USE_CONCATENATED
} timer_use_t;

typedef enum {
    TIMER_COUNT_DIR_UP,
    TIMER_COUNT_DIR_DOWN
} timer_count_dir_t;

typedef struct {
    timer_id_t timer;
    timer_mode_t mode;
    timer_use_t use;
    timer_count_dir_t count_dir;
    bool use_prescaler;
} timer_config_t;

typedef enum {
    TIMER_OK,

    /* Configuration */
    TIMER_ERR_MODULE,
    TIMER_ERR_TIMER,
    TIMER_ERR_MODE,
    TIMER_ERR_USE,
    TIMER_ERR_COUNT_DIR,
    TIMER_ERR_CONFLICT,

    /* Runtime */
    TIMER_ERR_TIMEOUT
} timer_status_t;

#endif //__TIMER_TYPES_H__
