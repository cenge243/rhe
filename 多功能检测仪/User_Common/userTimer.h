#ifndef __userTimer_H__
#define __userTimer_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"

void enable_timer_it(TIM_HandleTypeDef *htim);
void enable_pwm_timer(void);
void test_pwm_led(void);
void set_pwm_led(uint16_t pwm);
uint16_t get_pwm_led(void);

#ifdef __cplusplus
}
#endif
#endif 
