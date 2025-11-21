#include "userTask.h"
#include "userUART.h"
#include "userCOnfig.h"
#include "userTimer.h"
#include "oled.h"
#include "stopWatch.h"
#include "beep.h"
#include "userADC.h"
#include "nightLight.h"
#include "aht21.h"
#include "sensor.h"
#include "App.h"
#include "temp.h"

void user_init(void)
{
	//enable_uart_receive_it();
//	enable_timer_it(&htim3);
//	printf("已经开启定时器中断.\n");
	enable_pwm_timer();
//	printf("已经开启PWM定时器.\n");
	enable_timer_it(&HTIM_STATE);
	printf("已经开启状态机定时器中断.\n");
//	
	enable_uart_receive_it(&huart1);
//	enable_uart_receive_it(&huart3);
	oled_init();
//	sw_first_screen();
//  enable_beep_music();
//	sensor_layer_init();
//	enable_timer_it(&HTIM_STATE);
//	printf("已经开启状态机定时器中断.\n");
	
//	enable_uart_receive_it(&huart1);
//	enable_uart_receive_it(&huart3);
	
//	enable_timer_it(&HTIM_STATE);
//	printf("已经开启状态机定时器中断");
//	oled_init();
//	traffic_init();

//	
//	enable_uart_receive_it(&huart1);
//	enable_uart_receive_it(&huart3);
	enable_aht21_period(3000);
    enable_adc_dma_period(1000);
	enable_beep_music();
	enable_pir_period(100);
	night_light_init();
//	kaishi_temp();
}


void user_task(void)
{	
	//test_uart1_send();
	//task_key();
	//set_uart_light();
	//test_pwm_led();
	
//	test_key_state();
//	if(Uart[1].receive_flag)
//	{
//		test_uart_postman(&huart1,&huart1);
//		Uart[1].receive_flag=0;
//	}
//	if(Uart[3].receive_flag)
//	{
//		test_uart_postman(&huart3,&huart1);
//		Uart[1].receive_flag=0;
//	}
	//oled_test();
	//sw_task();
	//beep_play_music_test();
	//beep_piano();
//	enable_adc_it(&HADC_ENVIRONMENT);
//	HAL_Delay(500);
	// if(Dma_report_flag)
	// {
	// 	test_adc_dma();
	// 	Dma_report_flag=0;
	// }
//	night_light_task();
//	printf("温度:%.3f C,湿度%.3f %%.\n",Last_temperature_float,Last_humidity_float);
//	printf("温度：%d ℃ , 湿度%d %% 。\n",Last_temperature,Last_humidity);
//	HAL_Delay(3000);
	sensor_layer_task();
	Prock_Task();
//	traffic_task();
//	if(Uart[1].receive_flag)
//	{
//		test_uart_postman(&huart1,&huart1);
//		Uart[1].receive_flag=0;
//	}
//	if(Uart[3].receive_flag)
//	{
//		test_uart_postman(&huart3,&huart1);
//		Uart[1].receive_flag=0;
//	}
//	test_uart1_send();
//	Uart1_task();
//	test_key_state();
//	set_uart_light();
//	oled_test();
//	traffic_task();
}

void user_period_task(void)
{
//	get_key_state_period();
//  get_uart_state_period();
	sw_period_task();
//	beep_play_bgm_period();
//  get_adc_dma_period();
//	get_pir_period ();
//	night_light_task_period();
	sensor_layer_task_perior();
//	get_key_state_period();
//	get_uart_state_period();
//	night_light_task_period();
//  get_night_light_state_period();
}
