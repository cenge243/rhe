#ifndef __userUART_H__
#define __userUART_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "stm32f1xx_hal.h"

#define MAX_REC_LENGTH 8
#define UART_NUMBER 5

typedef enum
{
	UART_WAIT,
	UART_RECEIVIENG,
	UART_RECEIVIED,
	UART_PROCESSING
}UART_STRAT;

typedef struct
{
	uint8_t enable_it_flag;
	UART_STRAT state;
	uint8_t receive_flag;
	uint8_t receive_buf[MAX_REC_LENGTH];
	uint16_t receive_cnt;
	uint8_t receive_temp[1];
}my_uart_struct;



extern my_uart_struct Uart[UART_NUMBER+1];

void test_uart1_send(void);
void enable_uart_receive_it(UART_HandleTypeDef *huart);
void get_uart_state_period(void);
void test_uart_postman(UART_HandleTypeDef *huart_source,UART_HandleTypeDef *huart_dest);
void get_uart_state_period(void);
void clear_uart_data(UART_HandleTypeDef *huart);

void Uart1_task(void);

#ifdef __cplusplus
}
#endif
#endif 
