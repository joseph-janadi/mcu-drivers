/** @file timer_types.h
 */

#ifndef __TIMER_TYPES_H__
#define __TIMER_TYPES_H__

#include <stdbool.h>
#include <stdint.h>

typedef uint8_t timer_module_t;

typedef enum {
    TIMER_A,
    TIMER_B
} timer_select_t;

typedef struct {
    timer_module_t module;
    timer_select_t timer;
} timer_id_t;

typedef enum {
    TIMER_SIZE_16,
    TIMER_SIZE_32,
} timer_size_t;

typedef enum {
    TIMER_MODE_ONE_SHOT,
    TIMER_MODE_PERIODIC,
    TIMER_MODE_RTC,
    TIMER_MODE_EDGE_COUNT,
    TIMER_MODE_EDGE_TIME,
    TIMER_MODE_PWM
} timer_mode_t;

typedef enum {
    TIMER_COUNT_DIR_UP,
    TIMER_COUNT_DIR_DOWN
} timer_count_dir_t;

/**
 * Value is in microseconds when in one-shot/periodic mode,
 * seconds when in RTC mode.
 */
typedef uint32_t timer_count_period_t;

/**
 * Value is in microseconds when in one-shot/periodic mode,
 * seconds when in RTC mode.
 */
typedef uint32_t timer_match_val_t;

typedef enum {
    TIMER_EVENT_TYPE_NEGATIVE_EDGE,
    TIMER_EVENT_TYPE_POSITIVE_EDGE,
    TIMER_EVENT_TYPE_BOTH_EDGES
} timer_event_type_t;

typedef uint32_t timer_duty_cycle_t;

typedef struct {
    bool use_timeout_interrupt;
    bool use_match_interrupt;
} timer_interrupt_config_t;

typedef enum {
    TIMER_CB_TYPE_DEFAULT,
    TIMER_CB_TYPE_MATCH
} timer_cb_type_t;

typedef struct {
    timer_mode_t mode;
    timer_size_t size;
    timer_count_dir_t count_dir;
    timer_count_period_t count_period;
    timer_count_period_t match_period;
    timer_event_type_t event_type;
    timer_duty_cycle_t duty_cycle;
    bool invert_pwm;
    bool use_interrupt;
    timer_interrupt_config_t interrupt_config;
} timer_config_t;

typedef void (*timer_cb_t)(void *ctx);

typedef enum {
    TIMER_OK,

    /* Configuration */
    TIMER_ERR_MODULE,
    TIMER_ERR_TIMER,
    TIMER_ERR_MODE,
    TIMER_ERR_SIZE,
    TIMER_ERR_COUNT_DIR,
    TIMER_ERR_EVENT_TYPE,
    TIMER_ERR_CONFLICT,

    /* Runtime */
    TIMER_ERR_TIMEOUT
} timer_status_t;

#endif //__TIMER_TYPES_H__
