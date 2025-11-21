#ifndef __userADC_H__
#define __userADC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"

void enable_adc_it(ADC_HandleTypeDef *hadc);
void enable_adc_dma_period(uint16_t ms);
void get_adc_dma_period(void);
void test_adc_dma(void);
void set_pwm_by_ad(uint16_t ad_value);

extern uint16_t Last_adc_mq2,Last_adc_adjres,Last_adc_photores;
extern uint16_t Last_adc_lux;

extern uint8_t Dma_report_flag;

#ifdef __cplusplus
}
#endif
#endif 
