/*
 * @file timer.c
 *
 * Timer initialization and configuration
 */

#include "mcu_drivers/timer/timer.h"

#define NUM_TIMERS (8)

/* Maps timer modules to their system control masks */
static const struct {
    TIMER0_Type *timer;
    uint32_t rcgc_mask;
} timer_module_map[NUM_TIMERS] = {
    {TIMER0, SYSCTL_RCGCTIMER_R0},
    {TIMER1, SYSCTL_RCGCTIMER_R1},
    {TIMER2, SYSCTL_RCGCTIMER_R2},
    {TIMER3, SYSCTL_RCGCTIMER_R3},
    {TIMER4, SYSCTL_RCGCTIMER_R4},
    {TIMER5, SYSCTL_RCGCTIMER_R5},
    {TIMER6, SYSCTL_RCGCTIMER_R6},
    {TIMER7, SYSCTL_RCGCTIMER_R7},
};

static void clock_enable(TIMER0_Type *timer);
static void config_32_bit_mode(TIMER0_Type *timer);

void timer_init(TIMER0_Type *timer, timer_config_mode_t cfg, timer_mode_t mode)
{
    // Enable clock to timer
    clock_enable(timer);

    // Disable timer

    if (cfg == MODE_32_BIT) {
        config_32_bit_mode(timer);
    }
    else if (cfg == MODE_32_BIT_RTC) {
    }
    else if (cfg == MODE_16_BIT) {
    }
    else {
        //fatal_error(ERR_TIMER_MODE);
        ;
    }

    // Configure duration mode
    timer->TAMR &= ~(TIMER_TAMR_TAMR_M);
    if (mode == ONE_SHOT) {
        timer->TAMR |= TIMER_TAMR_TAMR_1_SHOT;
    }
    else if (mode == PERIODIC) {
        timer->TAMR |= TIMER_TAMR_TAMR_PERIOD;
    }
}

static void clock_enable(TIMER0_Type *timer)
{
    uint32_t rcgc_mask = 0;

    // Find corresponding RCGC mask
    for (int i = 0; i < NUM_TIMERS; i++) {
        if (timer == timer_module_map[i].timer) {
            rcgc_mask = timer_module_map[i].rcgc_mask;
            SYSCTL->RCGCTIMER |= rcgc_mask;
            break;
        }
    }
    // Invalid port
    if (rcgc_mask == 0) {
        //fatal_error(ERR_TIMER_CLK_ENABLE);
        ;
    }

    // Wait until port ready
    // TODO: Replace with timer
    uint32_t count = 1000000;
    while (1) {
        if (SYSCTL->PRTIMER & rcgc_mask) {
            break;
        }
        count--;
        if (count == 0) {
            //fatal_error(ERR_TIMER_CLK_READY);
            ;
        }
    }
}

static void config_32_bit_mode(TIMER0_Type *timer)
{
    // Configure 32-bit mode
    timer->CFG &= ~(TIMER_CFG_M);
    timer->CFG |= TIMER_CFG_32_BIT_TIMER;
}
