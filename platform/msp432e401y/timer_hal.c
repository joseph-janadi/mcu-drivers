/** @file timer_hal.c
 */

/*** INCLUDES ***/
#include "mcu_drivers/timer/timer_hal.h"

#include "ti/devices/msp432e4/inc/msp432e401y.h"

/*** DEFINES ***/
#define NUM_MODULES     8
#define NUM_TIMERS      3
#define REG(id, reg)    (*(regs[(id).module][(id).timer].reg))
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

static const struct {
    volatile uint32_t *mr;
    volatile uint32_t *ilr;
    volatile uint32_t *matchr;
    volatile uint32_t *pr;
    volatile uint32_t *pmr;
    volatile uint32_t *r;
    volatile uint32_t *v;
} regs[NUM_MODULES][NUM_TIMERS] = {
    [0] = {
        [TIMER_A] = {
            &TIMER0->TAMR,
            &TIMER0->TAILR,
            &TIMER0->TAMATCHR,
            &TIMER0->TAPR,
            &TIMER0->TAPMR,
            &TIMER0->TAR,
            &TIMER0->TAV
        },
        [TIMER_B] = {
            &TIMER0->TBMR,
            &TIMER0->TBILR,
            &TIMER0->TBMATCHR,
            &TIMER0->TBPR,
            &TIMER0->TBPMR,
            &TIMER0->TBR,
            &TIMER0->TBV
        }
    },
    [1] = {
        [TIMER_A] = {
            &TIMER1->TAMR,
            &TIMER1->TAILR,
            &TIMER1->TAMATCHR,
            &TIMER1->TAPR,
            &TIMER1->TAPMR,
            &TIMER1->TAR,
            &TIMER1->TAV
        },
        [TIMER_B] = {
            &TIMER1->TBMR,
            &TIMER1->TBILR,
            &TIMER1->TBMATCHR,
            &TIMER1->TBPR,
            &TIMER1->TBPMR,
            &TIMER1->TBR,
            &TIMER1->TBV
        }
    },
    [2] = {
        [TIMER_A] = {
            &TIMER2->TAMR,
            &TIMER2->TAILR,
            &TIMER2->TAMATCHR,
            &TIMER2->TAPR,
            &TIMER2->TAPMR,
            &TIMER2->TAR,
            &TIMER2->TAV
        },
        [TIMER_B] = {
            &TIMER2->TBMR,
            &TIMER2->TBILR,
            &TIMER2->TBMATCHR,
            &TIMER2->TBPR,
            &TIMER2->TBPMR,
            &TIMER2->TBR,
            &TIMER2->TBV
        }
    },
    [3] = {
        [TIMER_A] = {
            &TIMER3->TAMR,
            &TIMER3->TAILR,
            &TIMER3->TAMATCHR,
            &TIMER3->TAPR,
            &TIMER3->TAPMR,
            &TIMER3->TAR,
            &TIMER3->TAV
        },
        [TIMER_B] = {
            &TIMER3->TBMR,
            &TIMER3->TBILR,
            &TIMER3->TBMATCHR,
            &TIMER3->TBPR,
            &TIMER3->TBPMR,
            &TIMER3->TBR,
            &TIMER3->TBV
        }
    },
    [4] = {
        [TIMER_A] = {
            &TIMER4->TAMR,
            &TIMER4->TAILR,
            &TIMER4->TAMATCHR,
            &TIMER4->TAPR,
            &TIMER4->TAPMR,
            &TIMER4->TAR,
            &TIMER4->TAV
        },
        [TIMER_B] = {
            &TIMER4->TBMR,
            &TIMER4->TBILR,
            &TIMER4->TBMATCHR,
            &TIMER4->TBPR,
            &TIMER4->TBPMR,
            &TIMER4->TBR,
            &TIMER4->TBV
        }
    },
    [5] = {
        [TIMER_A] = {
            &TIMER5->TAMR,
            &TIMER5->TAILR,
            &TIMER5->TAMATCHR,
            &TIMER5->TAPR,
            &TIMER5->TAPMR,
            &TIMER5->TAR,
            &TIMER5->TAV
        },
        [TIMER_B] = {
            &TIMER5->TBMR,
            &TIMER5->TBILR,
            &TIMER5->TBMATCHR,
            &TIMER5->TBPR,
            &TIMER5->TBPMR,
            &TIMER5->TBR,
            &TIMER5->TBV
        }
    },
    [6] = {
        [TIMER_A] = {
            &TIMER6->TAMR,
            &TIMER6->TAILR,
            &TIMER6->TAMATCHR,
            &TIMER6->TAPR,
            &TIMER6->TAPMR,
            &TIMER6->TAR,
            &TIMER6->TAV
        },
        [TIMER_B] = {
            &TIMER6->TBMR,
            &TIMER6->TBILR,
            &TIMER6->TBMATCHR,
            &TIMER6->TBPR,
            &TIMER6->TBPMR,
            &TIMER6->TBR,
            &TIMER6->TBV
        }
    },
    [7] = {
        [TIMER_A] = {
            &TIMER7->TAMR,
            &TIMER7->TAILR,
            &TIMER7->TAMATCHR,
            &TIMER7->TAPR,
            &TIMER7->TAPMR,
            &TIMER7->TAR,
            &TIMER7->TAV
        },
        [TIMER_B] = {
            &TIMER7->TBMR,
            &TIMER7->TBILR,
            &TIMER7->TBMATCHR,
            &TIMER7->TBPR,
            &TIMER7->TBPMR,
            &TIMER7->TBR,
            &TIMER7->TBV
        }
    },
};

typedef struct {
    uint32_t en;
    uint32_t mr_m;
    uint32_t cdir;
    uint32_t one_shot;
    uint32_t period;
    uint32_t psr_m;
    uint32_t cap;
    uint32_t cmr;
    uint32_t event_m;
    uint32_t event_neg;
    uint32_t event_pos;
    uint32_t event_both;
    uint32_t ams;
    uint32_t pwml;
} reg_opts_t;

static const reg_opts_t reg_opts[NUM_TIMERS] = {
    [TIMER_A] = {
        TIMER_CTL_TAEN,
        TIMER_TAMR_TAMR_M,
        TIMER_TAMR_TACDIR,
        TIMER_TAMR_TAMR_1_SHOT,
        TIMER_TAMR_TAMR_PERIOD,
        TIMER_TAPR_TAPSR_M,
        TIMER_TAMR_TAMR_CAP,
        TIMER_TAMR_TACMR,
        TIMER_CTL_TAEVENT_M,
        TIMER_CTL_TAEVENT_NEG,
        TIMER_CTL_TAEVENT_POS,
        TIMER_CTL_TAEVENT_BOTH,
        TIMER_TAMR_TAAMS,
        TIMER_CTL_TAPWML
    },
    [TIMER_B] = {}
};

static timer_cb_t timer0a_cb;
static void *timer0a_ctx;

/*** PRIVATE PROTOTYPES ***/
static void config_mode_one_shot_per(timer_id_t timer_id, timer_config_t config);
static void config_mode_rtc(timer_id_t timer_id, timer_config_t config);
static void config_mode_edge(timer_id_t timer_id, timer_config_t config);
static void config_mode_pwm(timer_id_t timer_id, timer_config_t timer_config);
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
    return (timer == TIMER_A || timer == TIMER_B);
}

bool timer_hal_count_period_fits(timer_size_t size,
        timer_count_period_t count_period)
{
    uint32_t count_val = count_period_to_count_val(count_period);

    if (count_val > MAX_24_BIT_VAL && size != TIMER_SIZE_32) {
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

    module->CTL |= reg_opts[timer_id.timer].en;
}

void timer_hal_timer_disable(timer_id_t timer_id)
{
    TIMER0_Type *module = module_map[timer_id.module];

    module->CTL &= ~reg_opts[timer_id.timer].en;
}

void timer_hal_config_mode(timer_id_t timer_id, timer_config_t config)
{
    switch (config.mode) {
        case TIMER_MODE_ONE_SHOT:
        case TIMER_MODE_PERIODIC:
            config_mode_one_shot_per(timer_id, config);
            break;
        case TIMER_MODE_RTC:
            config_mode_rtc(timer_id, config);
            break;
        case TIMER_MODE_EDGE_COUNT:
        case TIMER_MODE_EDGE_TIME:
            config_mode_edge(timer_id, config);
            break;
        case TIMER_MODE_PWM:
            config_mode_pwm(timer_id, config);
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
    return (uint64_t)time_us * SystemCoreClock / US_PER_SEC;
}

static void load_count_val(timer_id_t timer_id, timer_config_t config,
        uint32_t count_val)
{
    if (config.size == TIMER_SIZE_32 || count_val <= MAX_16_BIT_VAL) {
        // No prescale needed
        REG(timer_id, ilr) = count_val - 1;
    }
    else {
        if ((config.mode == TIMER_MODE_ONE_SHOT || config.mode == TIMER_MODE_PERIODIC) &&
                config.count_dir == TIMER_COUNT_DIR_DOWN) {
            // True prescaler
            uint32_t prescale = count_val >> 16;
            REG(timer_id, pr) = prescale;
            REG(timer_id, ilr) = (count_val / (prescale + 1)) - 1;
        }
        else {
            // Linear extension
            count_val -= 1;
            REG(timer_id, pr) = count_val >> 16;
            REG(timer_id, ilr) = count_val & 0xFFFF;
        }
    }
}

static void load_match_val(timer_id_t timer_id, timer_config_t config,
        uint32_t match_val)
{
    if (match_val <= MAX_16_BIT_VAL) {
        // No prescale needed
        REG(timer_id, matchr) = match_val - 1;
    }
    else {
        if ((config.mode == TIMER_MODE_ONE_SHOT || config.mode == TIMER_MODE_PERIODIC) &&
                config.count_dir == TIMER_COUNT_DIR_DOWN) {
            // True prescaler
            uint32_t prescale = match_val >> 16;
            REG(timer_id, pmr) = prescale;
            REG(timer_id, matchr) = (match_val / (prescale + 1)) - 1;
        }
        else {
            // Linear extension
            match_val -= 1;
            REG(timer_id, pmr) = match_val >> 16;
            REG(timer_id, matchr) = match_val & 0xFFFF;
        }
    }
}

static void config_mode_one_shot_per(timer_id_t timer_id, timer_config_t config)
{
    TIMER0_Type *module = module_map[timer_id.module];
    uint32_t mr = REG(timer_id, mr);
    reg_opts_t opts = reg_opts[timer_id.timer];

    // Size
    if (config.size == TIMER_SIZE_16) {
        module->CFG = TIMER_CFG_16_BIT;
    }
    else {
        module->CFG = TIMER_CFG_32_BIT_TIMER;
    }

    mr &= ~(opts.mr_m | opts.cdir);

    // Mode
    switch (config.mode) {
        case TIMER_MODE_ONE_SHOT:
            mr |= opts.one_shot;
            break;
        case TIMER_MODE_PERIODIC:
            mr |= opts.period;
            break;
        default:
            break;
    }

    // Count direction
    switch (config.count_dir) {
        case TIMER_COUNT_DIR_UP:
            mr |= opts.cdir;
            break;
        case TIMER_COUNT_DIR_DOWN:
            break;
        default:
            break;
    }
    REG(timer_id, mr) = mr;

    // Load count val
    uint32_t count_val = count_period_to_count_val(config.count_period);
    load_count_val(timer_id, config, count_val);
}

static void config_mode_rtc(timer_id_t timer_id, timer_config_t config)
{
    TIMER0_Type *module = module_map[timer_id.module];

    // Clear residual configuration
    REG(timer_id, mr) &= ~(0xFF);

    // Configure timer for RTC mode
    module->CFG = TIMER_CFG_32_BIT_RTC;

    // Load match value
    uint32_t match_val = count_period_to_count_val(config.match_period);
    load_match_val(timer_id, config, match_val);
}

static void config_mode_edge(timer_id_t timer_id, timer_config_t config)
{
    TIMER0_Type *module = module_map[timer_id.module];
    reg_opts_t opts = reg_opts[timer_id.timer];

    // 16-bit timer
    module->CFG = TIMER_CFG_16_BIT;
    
    uint32_t mr = REG(timer_id, mr);
    mr &= ~(opts.mr_m | opts.cmr | opts.cdir);

    // Capture mode
    mr |= opts.cap;

    // Count or time
    if (config.mode == TIMER_MODE_EDGE_COUNT) {
        mr &= ~opts.cmr;
    }
    // Time: already cleared

    // Count direction
    switch (config.count_dir) {
        case TIMER_COUNT_DIR_UP:
            mr |= opts.cdir;
            break;
        case TIMER_COUNT_DIR_DOWN:
            break;
        default:
            break;
    }
    REG(timer_id, mr) = mr;

    // Event type
    uint32_t ctl = module->CTL;
    ctl &= ~opts.event_m;
    switch (config.event_type) {
        case TIMER_EVENT_TYPE_NEGATIVE_EDGE:
            ctl |= opts.event_neg;
            break;
        case TIMER_EVENT_TYPE_POSITIVE_EDGE:
            ctl |= opts.event_pos;
            break;
        case TIMER_EVENT_TYPE_BOTH_EDGES:
            ctl |= opts.event_both;
            break;
        default:
            break;
    }
    module->CTL = ctl;

    // Load count and match registers
    uint32_t count_val = count_period_to_count_val(config.count_period);

    if (config.mode == TIMER_MODE_EDGE_COUNT) {
        uint32_t match_val = count_period_to_count_val(config.match_period);
        load_match_val(timer_id, config, match_val);

        if (config.count_dir == TIMER_COUNT_DIR_UP) {
            count_val = MAX_24_BIT_VAL;
        }
    }

    load_count_val(timer_id, config, count_val);
}

static void config_mode_pwm(timer_id_t timer_id, timer_config_t config)
{
    TIMER0_Type *module = module_map[timer_id.module];
    reg_opts_t opts = reg_opts[timer_id.timer];

    // 16-bit timer
    module->CFG = TIMER_CFG_16_BIT;
    
    // Periodic, PWM mode
    uint32_t mr = REG(timer_id, mr);
    mr &= ~(opts.mr_m | opts.cmr | opts.ams);
    mr |= opts.period;
    mr |= opts.ams;
    REG(timer_id, mr) = mr;

    if (config.invert_pwm) {
        module->CTL |= opts.pwml;
    }
    else {
        module->CTL &= ~opts.pwml;
    }

    // Capture event
    if (config.use_interrupt) {
        switch (config.event_type) {
            case TIMER_EVENT_TYPE_NEGATIVE_EDGE:
                module->CTL |= opts.event_neg;
                break;
            case TIMER_EVENT_TYPE_POSITIVE_EDGE:
                module->CTL |= opts.event_pos;
                break;
            case TIMER_EVENT_TYPE_BOTH_EDGES:
                module->CTL |= opts.event_both;
                break;
            default:
                break;
        }
    }

    // Load count and match registers
    uint32_t count_val = count_period_to_count_val(config.count_period);
    load_count_val(timer_id, config, count_val);
    uint32_t match_val = count_val * (100 - config.duty_cycle) / 100;
    load_match_val(timer_id, config, match_val);
}

static void config_interrupt_one_shot_per(timer_id_t timer_id,
        timer_interrupt_config_t interrupt_config)
{
    TIMER0_Type *module = module_map[timer_id.module];

    if (interrupt_config.use_timeout_interrupt) {
        switch (timer_id.timer) {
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
