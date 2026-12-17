/** @file timer_hal.c
 */

/*** INCLUDES ***/
#include "mcu_drivers/timer/timer_hal.h"

#include "ti/devices/msp432e4/inc/msp432e401y.h"

/*** DEFINES ***/
#define NUM_MODULES     8
#define NUM_TIMERS      3
#define MAX_24_BIT_VAL  0xFFFFFFUL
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

static IRQn_Type const irq_map[NUM_MODULES][NUM_TIMERS] = {
    {TIMER0A_IRQn, TIMER0B_IRQn, TIMER0A_IRQn},
    {TIMER1A_IRQn, TIMER1B_IRQn, TIMER1A_IRQn},
    {TIMER2A_IRQn, TIMER2B_IRQn, TIMER2A_IRQn},
    {TIMER3A_IRQn, TIMER3B_IRQn, TIMER3A_IRQn},
    {TIMER4A_IRQn, TIMER4B_IRQn, TIMER4A_IRQn},
    {TIMER5A_IRQn, TIMER5B_IRQn, TIMER5A_IRQn},
    {TIMER6A_IRQn, TIMER6B_IRQn, TIMER6A_IRQn},
    {TIMER7A_IRQn, TIMER7B_IRQn, TIMER7A_IRQn}
};

static timer_cb_t timer0a_cb;
static void *timer0a_ctx;

/*** PRIVATE PROTOTYPES ***/
static void config_one_shot_per(timer_id_t timer_id, timer_config_t config);
static void config_rtc(timer_id_t timer_id, timer_config_t config);
static void config_edge_count(timer_id_t timer_id, timer_config_t config);
static void config_edge_time(timer_id_t timer_id, timer_config_t config);
static void config_pwm(timer_id_t timer_id, timer_config_t timer_config);
static void config_interrupt_one_shot_per(timer_id_t timer_id,
        timer_interrupt_config_t interrupt_config);
static void config_interrupt_edge_count(timer_id_t timer_id);
static void config_interrupt_edge_time(timer_id_t timer_id);
static void config_interrupt_pwm(timer_id_t timer_id);
static uint32_t count_period_to_count_val(timer_count_period_t time_us);
static uint32_t count_val_to_time_us(uint32_t count_val);

/*** PUBLIC FUNCTIONS ***/
bool timer_hal_module_is_valid(timer_module_t module)
{
    return (module < NUM_MODULES);
}

bool timer_hal_timer_is_valid(timer_select_t timer)
{
    return (timer == TIMER_A || timer == TIMER_B || timer == TIMER_CONCATENATED);
}

bool timer_hal_count_period_fits(timer_select_t timer,
        timer_count_period_t count_period)
{
    uint32_t count_val = count_period_to_count_val(count_period);

    if (count_val > MAX_24_BIT_VAL && timer != TIMER_CONCATENATED) {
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

void timer_hal_timer_enable(timer_id_t timer_id)
{
    TIMER0_Type *module = module_map[timer_id.module];

    switch (timer_id.timer) {
        case TIMER_CONCATENATED:
        case TIMER_A:
            module->CTL |= TIMER_CTL_TAEN;
            break;
        case TIMER_B:
            module->CTL |= TIMER_CTL_TBEN;
            break;
        default:
            break;
    }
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

void timer_hal_config_mode(timer_id_t timer_id, timer_config_t config)
{
    switch (config.mode) {
        case TIMER_MODE_ONE_SHOT:
        case TIMER_MODE_PERIODIC:
            config_one_shot_per(timer_id, config);
            break;
        case TIMER_MODE_RTC:
            config_rtc(timer_id, config);
            break;
        case TIMER_MODE_EDGE_COUNT:
            config_edge_count(timer_id, config);
            break;
        case TIMER_MODE_EDGE_TIME:
            config_edge_time(timer_id, config);
            break;
        case TIMER_MODE_PWM:
            config_pwm(timer_id, config);
            break;
        default:
            break;
    }
}

void timer_hal_config_interrupt(timer_id_t timer_id, timer_config_t config)
{
    TIMER0_Type *module = module_map[timer_id.module];
    
    if (config.use_interrupt) {
        switch (config.mode) {
            case TIMER_MODE_ONE_SHOT:
            case TIMER_MODE_PERIODIC:
                config_interrupt_one_shot_per(timer_id, config.interrupt_config);
                break;
            case TIMER_MODE_RTC:
                module->IMR |= TIMER_IMR_RTCIM;
                break;
            case TIMER_MODE_EDGE_COUNT:
                config_interrupt_edge_count(timer_id);
                break;
            case TIMER_MODE_EDGE_TIME:
                config_interrupt_edge_time(timer_id);
                break;
            case TIMER_MODE_PWM:
                config_interrupt_pwm(timer_id);
                break;
            default:
                break;
        }
    }

    NVIC_EnableIRQ(irq_map[timer_id.module][timer_id.timer]);
}

void timer_hal_set_callback(timer_cb_t timer_cb, void *ctx)
{
    timer0a_cb = timer_cb;
    timer0a_ctx = ctx;
}

uint32_t timer_hal_get_time_val_us(timer_id_t timer_id)
{
    TIMER0_Type *module = module_map[timer_id.module];
    uint32_t count_val;

    switch (timer_id.timer) {
        case TIMER_CONCATENATED:
        case TIMER_A:
            count_val = module->TAV;
            break;
        case TIMER_B:
            count_val = module->TBV;
            break;
        default:
            break;
    }

    return count_val_to_time_us(count_val);
}

/*** PRIVATE FUNCTIONS ***/
static uint32_t count_period_to_count_val(timer_count_period_t time_us)
{
    return (uint64_t)time_us * SystemCoreClock / US_PER_SEC - 1;
}

static void config_timer_a(timer_id_t timer_id, timer_config_t config)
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
    uint32_t count_val = count_period_to_count_val(config.count_period);
    if (timer_id.timer == TIMER_CONCATENATED) {
        module->TAILR = count_val;
    }
    else {
        if (config.count_dir == TIMER_COUNT_DIR_DOWN) {
            // True prescaler
            uint32_t prescale = count_val >> 16;
            module->TAPR = prescale & TIMER_TAPR_TAPSR_M;
            module->TAILR = (count_val / (prescale + 1)) - 1;
        }
        else {
            // Linear extension
            module->TAPR = count_val >> 16;
            module->TAILR = count_val & 0xFFFF;
        }
    }
}

static void config_timer_b(timer_id_t timer_id, timer_config_t config)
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
    uint32_t count_val = count_period_to_count_val(config.count_period);
    if (timer_id.timer == TIMER_CONCATENATED) {
        module->TBILR = count_val;
    }
    else {
        if (config.count_dir == TIMER_COUNT_DIR_DOWN) {
            // True prescaler
            uint32_t prescale = count_val >> 16;
            module->TBPR = prescale & TIMER_TBPR_TBPSR_M;
            module->TBILR = (count_val / (prescale + 1)) - 1;
        }
        else {
            // Linear extension
            module->TBPR = count_val >> 16;
            module->TBILR = count_val & 0xFFFF;
        }
    }
}

static void config_one_shot_per(timer_id_t timer_id, timer_config_t config)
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

static void config_rtc(timer_id_t timer_id, timer_config_t config)
{
    TIMER0_Type *module = module_map[timer_id.module];

    // Clear residual configuration
    module->TAMR &= ~(0xF);

    // Configure timer for RTC mode
    module->CFG = TIMER_CFG_32_BIT_RTC;

    // Load match value
    module->TAMATCHR = config.match_period;
}

static void config_edge_count(timer_id_t timer_id, timer_config_t config)
{
    TIMER0_Type *module = module_map[timer_id.module];

    // 16-bit timer
    module->CFG = TIMER_CFG_16_BIT;
    
    // Capture mode, edge count mode
    module->TAMR |= TIMER_TAMR_TAMR_CAP;
    module->TAMR &= ~TIMER_TAMR_TACMR;

    // Event mode
    switch (config.event_type) {
        case TIMER_EVENT_TYPE_NEGATIVE_EDGE:
            module->CTL |= TIMER_CTL_TAEVENT_NEG;
            break;
        case TIMER_EVENT_TYPE_POSITIVE_EDGE:
            module->CTL |= TIMER_CTL_TAEVENT_POS;
            break;
        case TIMER_EVENT_TYPE_BOTH_EDGES:
            module->CTL |= TIMER_CTL_TAEVENT_BOTH;
            break;
        default:
            break;
    }

    // Load count and match registers
    uint32_t match_val = count_period_to_count_val(config.match_period);
    if (config.count_dir == TIMER_COUNT_DIR_UP) {
        module->TAPMR = match_val >> 16;
        module->TAMATCHR = match_val & 0xFFFF;
        // Must be greater than the above register values
        module->TAPR = UINT8_MAX;
        module->TAILR = UINT16_MAX;
    }
    else {
        uint32_t count_val = count_period_to_count_val(config.count_period);
        module->TAPR = count_val >> 16;
        module->TAILR = count_val & 0xFFFF;
        module->TAPMR = match_val >> 16;
        module->TAMATCHR = match_val & 0xFFFF;
    }
}

static void config_edge_time(timer_id_t timer_id, timer_config_t config)
{
    TIMER0_Type *module = module_map[timer_id.module];

    // 16-bit timer
    module->CFG = TIMER_CFG_16_BIT;
    
    // Capture mode, edge time mode
    module->TAMR |= TIMER_TAMR_TAMR_CAP;
    module->TAMR |= TIMER_TAMR_TACMR;

    // Event mode
    switch (config.event_type) {
        case TIMER_EVENT_TYPE_NEGATIVE_EDGE:
            module->CTL |= TIMER_CTL_TAEVENT_NEG;
            break;
        case TIMER_EVENT_TYPE_POSITIVE_EDGE:
            module->CTL |= TIMER_CTL_TAEVENT_POS;
            break;
        case TIMER_EVENT_TYPE_BOTH_EDGES:
            module->CTL |= TIMER_CTL_TAEVENT_BOTH;
            break;
        default:
            break;
    }

    // Load count and prescale register
    uint32_t count_val = count_period_to_count_val(config.count_period);
    module->TAPR = count_val >> 16;
    module->TAILR = count_val & 0xFFFF;
}

static void config_pwm(timer_id_t timer_id, timer_config_t config)
{
    TIMER0_Type *module = module_map[timer_id.module];

    // 16-bit timer
    module->CFG = TIMER_CFG_16_BIT;
    
    // Capture mode, edge time mode
    uint32_t reg = module->TAMR;
    reg &= ~(TIMER_TAMR_TAMR_M | TIMER_TAMR_TACMR | TIMER_TAMR_TAAMS);
    reg |= TIMER_TAMR_TAMR_PERIOD;
    reg |= TIMER_TAMR_TAAMS;
    module->TAMR = reg;

    // Capture event
    switch (config.event_type) {
        case TIMER_EVENT_TYPE_NEGATIVE_EDGE:
            module->CTL |= TIMER_CTL_TAEVENT_NEG;
            break;
        case TIMER_EVENT_TYPE_POSITIVE_EDGE:
            module->CTL |= TIMER_CTL_TAEVENT_POS;
            break;
        case TIMER_EVENT_TYPE_BOTH_EDGES:
            module->CTL |= TIMER_CTL_TAEVENT_BOTH;
            break;
        default:
            break;
    }

    if (config.invert_pwm) {
        module->CTL |= TIMER_CTL_TAPWML;
    }
    else {
        module->CTL &= ~TIMER_CTL_TAPWML;
    }

    // Load count and match registers
    uint32_t count_val = count_period_to_count_val(config.count_period);
    module->TAPR = count_val >> 16;
    module->TAILR = count_val & 0xFFFF;
    uint32_t match_val = count_val * (100 - config.duty_cycle) / 100;
    module->TAPMR = match_val >> 16;
    module->TAMATCHR = match_val & 0xFFFF;
}

static void config_interrupt_one_shot_per(timer_id_t timer_id,
        timer_interrupt_config_t interrupt_config)
{
    TIMER0_Type *module = module_map[timer_id.module];

    if (interrupt_config.use_timeout_interrupt) {
        switch (timer_id.timer) {
            case TIMER_CONCATENATED:
            case TIMER_A:
                module->IMR |= TIMER_IMR_TATOIM;
                break;
            case TIMER_B:
                module->IMR |= TIMER_IMR_TBTOIM;
                break;
            default:
                break;
        }
    }
    if (interrupt_config.use_match_interrupt) {
        switch (timer_id.timer) {
            case TIMER_CONCATENATED:
            case TIMER_A:
                module->IMR |= TIMER_IMR_TAMIM;
                break;
            case TIMER_B:
                module->IMR |= TIMER_IMR_TBMIM;
                break;
            default:
                break;
        }
    }
}

static void config_interrupt_edge_count(timer_id_t timer_id)
{
    TIMER0_Type *module = module_map[timer_id.module];

    switch (timer_id.timer) {
        case TIMER_A:
            module->IMR |= TIMER_IMR_CAMIM;
            break;
        case TIMER_B:
            module->IMR |= TIMER_IMR_CBMIM;
            break;
        default:
            break;
    }
}

static void config_interrupt_edge_time(timer_id_t timer_id)
{
    TIMER0_Type *module = module_map[timer_id.module];

    switch (timer_id.timer) {
        case TIMER_A:
            module->IMR |= TIMER_IMR_CAEIM;
            break;
        case TIMER_B:
            module->IMR |= TIMER_IMR_CBEIM;
            break;
        default:
            break;
    }
}

static void config_interrupt_pwm(timer_id_t timer_id)
{
    TIMER0_Type *module = module_map[timer_id.module];

    switch (timer_id.timer) {
        case TIMER_A:
            module->TAMR |= TIMER_TAMR_TAPWMIE;
            break;
        case TIMER_B:
            module->TBMR |= TIMER_TBMR_TBPWMIE;
            break;
        default:
            break;
    }
}

static uint32_t count_val_to_time_us(uint32_t count_val)
{
    return (uint64_t)count_val * US_PER_SEC / SystemCoreClock;
}

/*** INTERRUPT HANDLERS ***/
void TIMER0A_IRQHandler(void)
{
    if (TIMER0->RIS & TIMER_RIS_TATORIS) {
        TIMER0->ICR = TIMER_ICR_TATOCINT;

        if (timer0a_cb) {
            timer0a_cb(timer0a_ctx);
        }
    }
}
