typedef enum {
    ERR_GPIO_FUNC,
    ERR_GPIO_CLK_ENABLE,
    ERR_GPIO_CLK_READY,
    ERR_GPIO_PIN_DIR,
    ERR_GPIO_PULL,
    ERR_GPIO_DRIVE,
    ERR_TIMER_MODE,
    ERR_TIMER_CLK_ENABLE,
    ERR_TIMER_CLK_READY
} error_code;

void fatal_error(error_code err_code);
