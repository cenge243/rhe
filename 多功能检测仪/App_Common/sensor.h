#ifndef __sensor_H__
#define __sensor_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"


void sensor_layer_init(void);
void sensor_layer_task(void);
void sensor_layer_task_perior(void);

extern uint8_t Sensor_layer_report_flag;        //环境数据的汇报标志


#ifdef __cplusplus
}
#endif
#endif 
