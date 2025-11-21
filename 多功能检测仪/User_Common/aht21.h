#ifndef __aht21_H__
#define __aht21_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"


void enable_aht21_period(uint16_t ms);
void get_aht21_data(void);
void get_aht21_data_period(uint16_t cnt);

extern uint8_t Last_temperature,Last_humidity; //全局的最新温度、湿度，无符号整型，注意：无法表示零下温度
extern float Last_temperature_float,Last_humidity_float; //全局的最新温度、湿度，浮点型

extern uint8_t Aht21_data_buf[7];      //aht21读取到的结果数组


#ifdef __cplusplus
}
#endif
#endif 
