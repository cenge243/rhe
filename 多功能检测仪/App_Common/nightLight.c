#include "nightLight.h"
#include  "userConfig.h"
#include "userADC.h"

typedef enum
{
	NIGHT_LIGHT_MONITOR=1,
	NIGHT_LIGHT_ON,
	NIGHT_LIGHT_COUNT_DOWN,
	NIGHT_LIGHT_OFF
}NIGHT_LIGHT_STATE_ENUM;

uint32_t Light_pwm = 0;
uint8_t Night_light_state = 0;

#define NIGHT_LIGHT_ON_LUX 50
#define NIGHT_LIGHT_ON_DELAY 10000

uint32_t light_turn_on_time = 0;
uint32_t last_state_print_time=0;

void night_light_init(void)
{
	enable_timer_it(&HTIM_STATE);
	printf("已经开启状态机定时器中断。\n");
	
	enable_pwm_timer();
	enable_adc_dma_period(1000);
	enable_pir_period(100);
	
	Night_light_state=NIGHT_LIGHT_MONITOR;
	light_turn_on_time=HAL_GetTick();
	last_state_print_time = HAL_GetTick ();
}

void night_light_task(void)
{
	if(Dma_report_flag)
	{
		printf("采集数据完成.\n");
		printf("当前光照强度：%d,热释电状态:%d,电位器数值%d.\n",Last_adc_lux,Last_pir,Last_adc_adjres);
		Dma_report_flag=0;
	}
}

void get_night_light_state_period(void)
{
	static uint32_t last_state_check_time = 0;
	uint32_t current_time = HAL_GetTick();
	
	  // 控制状态机检查频率（每100ms检查一次）
    if(current_time - last_state_check_time < 100 && last_state_check_time != 0)
    {
        return;
    }
    last_state_check_time = current_time;
	
	if(current_time < light_turn_on_time)
	{
		light_turn_on_time = current_time ;
	}
	if(current_time < last_state_print_time)
	{
		last_state_print_time  = current_time;
	}
	
	switch(Night_light_state)
	{
		case NIGHT_LIGHT_MONITOR:
			if(Last_pir && Last_adc_lux < NIGHT_LIGHT_ON_LUX)
			{
				Night_light_state =  NIGHT_LIGHT_ON;
				light_turn_on_time =current_time;				
			}
			break;
		case NIGHT_LIGHT_ON:
			set_pwm_by_ad(Last_adc_adjres);
			light_turn_on_time =current_time;
			Night_light_state = NIGHT_LIGHT_COUNT_DOWN;
			printf("夜灯已开启，亮度:%d\n",Last_adc_adjres);
			break;
		case NIGHT_LIGHT_COUNT_DOWN:
			if(Last_pir)
			{
				Night_light_state =  NIGHT_LIGHT_ON;
				break;
			}
			
			if(current_time - last_state_print_time >=1000)
			{
				 uint32_t remaining_time_sec = (NIGHT_LIGHT_ON_DELAY - 
                                              (current_time - light_turn_on_time)) / 1000;
				printf("当前倒计时剩余:%d秒\n",remaining_time_sec);
				last_state_print_time = current_time;
			}
			
			if(current_time - light_turn_on_time >= NIGHT_LIGHT_ON_DELAY)
			{
				Night_light_state = NIGHT_LIGHT_OFF;			
			}
			break;
		case NIGHT_LIGHT_OFF:
			set_pwm_led(0);
			printf("夜灯已关闭\n");
			Night_light_state=NIGHT_LIGHT_MONITOR;
			break;
	}
}

void night_light_task_period(void)
{
	get_adc_dma_period();
	get_pir_period();
//	get_night_light_state_period();
}
