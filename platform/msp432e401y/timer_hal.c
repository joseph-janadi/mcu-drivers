/** @file timer_hal.c
 */

/*** INCLUDES ***/
#include "mcu_drivers/timer/timer_hal.h"

#include "ti/devices/msp432e4/inc/msp432e401y.h"

/*** DEFINES ***/
#define NUM_MODULES     8
#define MAX_22_BIT_VAL  0x3FFFFFUL
#define MAX_16_BIT_VAL  0xFFFFUL
#define US_PER_SEC      1000000UL

/*** EXTERN ***/
extern uint32_t SystemCoreClock;

/*** PRIVATE DATA ***/
static TIMER0_Type * const module_map[NUM_MODULES] = {
    TIMER0,
    TIMER1,
    TIMER2,
    TIMER3,
    TIMER4,
    TIMER5,
    TIMER6,
    TIMER7
};

static timer_cb_t timer0a_cb;
static void *timer0a_ctx;

/*** PRIVATE PROTOTYPES ***/
void config_mode_one_shot_per(timer_id_t timer_id, timer_config_t config);
uint32_t time_us_to_count_val(timer_count_period_us_t time_us);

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
    if (timer != TIMER_A && timer != TIMER_B && timer != TIMER_CONCATENATED) {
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

void timer_hal_timer_disable(timer_id_t timer_id)
{
    TIMER0_Type *module = module_map[timer_id.module];

    switch (timer_id.timer) {
        case TIMER_A:
            module->CTL &= ~(TIMER_CTL_TAEN);
            break;
        case TIMER_B:
            module->CTL &= ~(TIMER_CTL_TBEN);
            break;
        case TIMER_CONCATENATED:
            module->CTL &= ~(TIMER_CTL_TAEN);
            module->CTL &= ~(TIMER_CTL_TBEN);
            break;
        default:
            break;
    }
}

void timer_hal_timer_enable(timer_id_t timer_id)
{
    TIMER0_Type *module = module_map[timer_id.module];

    switch (timer_id.timer) {
        case TIMER_A:
            module->CTL |= TIMER_CTL_TAEN;
            break;
        case TIMER_B:
            module->CTL |= TIMER_CTL_TBEN;
            break;
        case TIMER_CONCATENATED:
            module->CTL |= TIMER_CTL_TAEN;
            break;
        default:
            break;
    }
}

void timer_hal_config_mode(timer_id_t timer_id, timer_config_t config)
{
    switch (config.mode) {
        case TIMER_MODE_ONE_SHOT:
        case TIMER_MODE_PERIODIC:
            config_mode_one_shot_per(timer_id, config);
            break;
        case TIMER_MODE_RTC:
            break;
        case TIMER_MODE_EDGE_COUNT:
            break;
        case TIMER_MODE_EDGE_TIME:
            break;
        case TIMER_MODE_PWM:
            break;
        default:
            break;
    }
}

bool timer_hal_count_period_us_fits(timer_t timer,
        timer_count_period_us_t count_period_us)
{
    uint32_t count_val = time_us_to_count_val(count_period_us);

    if (count_val > MAX_22_BIT_VAL && timer != TIMER_CONCATENATED) {
        return false;
    }

    return true;
}

void timer_hal_set_callback(timer_cb_t timer_cb, void *ctx)
{
    timer0a_cb = timer_cb;
    timer0a_ctx = ctx;
}

/*** PRIVATE FUNCTIONS ***/
uint32_t time_us_to_count_val(timer_count_period_us_t time_us)
{
    return (uint64_t)time_us * SystemCoreClock / US_PER_SEC;
}

void config_timer_a(timer_id_t timer_id, timer_config_t config)
{
    TIMER0_Type *module = module_map[timer_id.module];

    // Set mode and count direction
    uint32_t reg = module->TAMR;
    module->TAMR &= ~(TIMER_TAMR_TAMR_M | TIMER_TAMR_TACDIR);
    switch (config.mode) {
        case TIMER_MODE_ONE_SHOT:
            reg |= TIMER_TAMR_TAMR_1_SHOT;
            break;
        case TIMER_MODE_PERIODIC:
            reg |= TIMER_TAMR_TAMR_PERIOD;
            break;
        default:
            break;
    }
    switch (config.count_dir) {
        case TIMER_COUNT_DIR_UP:
            reg |= TIMER_TAMR_TACDIR;
            break;
        case TIMER_COUNT_DIR_DOWN:
            break;
        default:
            break;
    }
    module->TAMR = reg;

    // Load count value
    module->TAILR = time_us_to_count_val(config.count_period_us);

    // Enable interrupts
    if (config.use_interrupt) {
        module->IMR |= TIMER_IMR_TATOIM;
    }
}

void config_timer_b(timer_id_t timer_id, timer_config_t config)
{
    TIMER0_Type *module = module_map[timer_id.module];

    // Set mode and count direction
    uint32_t reg = module->TBMR;
    module->TBMR &= ~(TIMER_TBMR_TBMR_M | TIMER_TBMR_TBCDIR);
    switch (config.mode) {
        case TIMER_MODE_ONE_SHOT:
            reg |= TIMER_TBMR_TBMR_1_SHOT;
            break;
        case TIMER_MODE_PERIODIC:
            reg |= TIMER_TBMR_TBMR_PERIOD;
            break;
        default:
            break;
    }
    switch (config.count_dir) {
        case TIMER_COUNT_DIR_UP:
            reg |= TIMER_TBMR_TBCDIR;
            break;
        case TIMER_COUNT_DIR_DOWN:
            break;
        default:
            break;
    }
    module->TBMR = reg;

    // Load count value
    module->TBILR = time_us_to_count_val(config.count_period_us);

    // Enable interrupts
    if (config.use_interrupt) {
        module->IMR |= TIMER_IMR_TBTOIM;
    }
}

void config_mode_one_shot_per(timer_id_t timer_id, timer_config_t config)
{
    TIMER0_Type *module = module_map[timer_id.module];

    switch (timer_id.timer) {
        case TIMER_A:
            module->CFG = TIMER_CFG_16_BIT;
            config_timer_a(timer_id, config);
            break;
        case TIMER_B:
            module->CFG = TIMER_CFG_16_BIT;
            config_timer_b(timer_id, config);
            break;
        case TIMER_CONCATENATED:
            module->CFG = TIMER_CFG_32_BIT_TIMER;
            config_timer_a(timer_id, config);   // Timer A controls both
            break;
        default:
            break;
    }
}

/*** INTERRUPT HANDLERS ***/
void TIMER0A_IRQHandler(void)
{
    TIMER0->ICR &= ~TIMER_ICR_TATOCINT;

    if (timer0a_cb) {
        timer0a_cb(timer0a_ctx);
    }
}
