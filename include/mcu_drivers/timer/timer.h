#ifndef __TIMER_H__
#define __TIMER_H__

#include "mcu_drivers/timer/timer_types.h"

timer_status_t timer_init(timer_id_t timer_id, timer_config_t config);

#endif // __TIMER_H__
