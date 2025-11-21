#ifndef __nightLight_H__
#define __nightLight_H__ 

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"

void night_light_init(void);
void night_light_task(void);
void get_night_light_state_period(void);
void night_light_task_period(void);

#ifdef __cplusplus
}
#endif
#endif 
