#include "App.h"
#include "userConfig.h"
#include "oled.h"
#include "stopWatch.h"
#include "beep.h"
#include "nightLight.h"
#include "temp.h"
#include "aht21.h"
#include "sensor.h"
#include "userADC.h"

static uint8_t PageIndex=0;

#define MAIN_PAGE_INDEX  0
#define TRAFFIC_INDEX    1
#define MUSIC_INDEX      2
#define Watch_INDEX 	 3
#define NIGHTLIGHT_INDEX 4
#define HUANJING         5
#define PRIMARY_PAGE_NUM_MAX         6

typedef struct {
	uint8_t is_running;
}DuoGNCheck;

DuoGNCheck traffic_state = {0};
DuoGNCheck watch_state = {0};
DuoGNCheck music_state = {0};
DuoGNCheck nightlight_state = {0};
DuoGNCheck huanjing_state = {0};

static void ProckKeyEvent(void)
{
	if(Key_flag&KEY_FLAG_2)
	{
		PageIndex++;
		PageIndex%=PRIMARY_PAGE_NUM_MAX;
		Key_flag^=KEY_FLAG_2;
	}
	if(Key_flag&KEY_FLAG_3)
	{
		PageIndex = (PageIndex - 1 < 0) ? 5 : (PageIndex - 1);
		Key_flag^=KEY_FLAG_3;
	}
}

void Prock_Task(void)
{
	static uint8_t initialized = 0;  // 静态变量，用于跟踪Watch状态是否初始化
	static uint8_t traffic_initialized = 0;  // 静态变量，用于跟踪Watch状态是否初始化
	static uint8_t music_initialized = 0;  // 静态变量，用于跟踪Watch状态是否初始化
	static uint8_t night_light_initialized = 0;  // 静态变量，用于跟踪Watch状态是否初始化
	static uint8_t huanjin_initialized = 0;  // 静态变量，用于跟踪Watch状态是否初始化

	ProckKeyEvent();
	switch(PageIndex)
	{
		case MAIN_PAGE_INDEX:
			oled_show_image(0,0,128,8,WELCOM_LOGO_ENUM);
			initialized = 0;
			traffic_initialized = 0;
		    music_initialized = 0;  
		    night_light_initialized=0;
		    huanjin_initialized = 0;
			break;
		case TRAFFIC_INDEX:	
			oled_show_image(0,0,128,8,traffic_LOGL_ENUM);
			if(Key_flag&KEY_FLAG_2_DOUBLE)
			{
				while(!traffic_state.is_running)
				{
					if(traffic_initialized==0)
					{
						traffic_temp();
						traffic_initialized=1;
					}
					//traffic_temp();
					traffic_task();
					Key_flag^= KEY_FLAG_2_DOUBLE;
					if(Key_flag & KEY_FLAG_2_LONG)
					{
						traffic_state.is_running=1;
						set_led_red_toggle();
						Key_flag^=KEY_FLAG_2_LONG;
						//break;
					}
				}
				traffic_state.is_running=0;
			}
			initialized = 0;
			music_initialized = 0;  
		    night_light_initialized=0;
		    huanjin_initialized = 0;
			break;		  	
		case Watch_INDEX:
			if(initialized==0)
			{
				oled_clear();
				//watch_temp();
				initialized=1;
			}
			sw_first_screen();
			if(Key_flag&KEY_FLAG_2_DOUBLE)
			{
				while(!watch_state.is_running)
				{	
					if(initialized==1)
					{
						watch_temp();
						initialized=0;
					}
					sw_task();
					Key_flag^= KEY_FLAG_2_DOUBLE;
					if(Key_flag & KEY_FLAG_2_LONG)
					{
						watch_state.is_running=1;
						set_led_red_toggle();
						Key_flag^=KEY_FLAG_2_LONG;
						break;
					}
				}
				watch_state.is_running=0;
				
			}
			music_initialized = 0;  
			traffic_initialized=0;
		    night_light_initialized=0;
		    huanjin_initialized = 0;
			break;
		case NIGHTLIGHT_INDEX:
			oled_show_image(0,0,128,8,nightLight_LOGL_ENUM);
			if(Key_flag&KEY_FLAG_2_DOUBLE)
			{
				while(!nightlight_state.is_running)
				{
					//night_light_temp();
					if(night_light_initialized==0)
					{
						night_light_temp();
						night_light_initialized=1;
					}
					night_light_task_period();
					night_light_task();
					get_night_light_state_period();
					Key_flag^= KEY_FLAG_2_DOUBLE;
					if(Key_flag & KEY_FLAG_2_LONG)
					{
						nightlight_state.is_running=1;
						set_led_red_toggle();
						Key_flag^=KEY_FLAG_2_LONG;
						set_pwm_led(0);
						break;
					}
				}
				nightlight_state.is_running=0;
			}
			music_initialized = 0;  
			traffic_initialized=0;
		    huanjin_initialized = 0;
			initialized = 0;
			break;
		case MUSIC_INDEX:
			oled_show_image(0,0,128,8,music_LOGL_ENUM);
			if(Key_flag&KEY_FLAG_2_DOUBLE)
			{
				while(!music_state.is_running)
				{
					if(music_initialized==0)
					{
						music_temp();
						music_initialized=1;
					}
					beep_play_music_test();
					Key_flag^= KEY_FLAG_2_DOUBLE;
					if(Key_flag & KEY_FLAG_2_LONG)
					{
						music_state.is_running=1;
						set_led_red_toggle();
						Key_flag^=KEY_FLAG_2_LONG;
						break;
					}
				}
				music_state.is_running=0;
			}
			night_light_initialized = 0;  
			traffic_initialized=0;
		    huanjin_initialized = 0;
			initialized = 0;
			break;
		case HUANJING:
			oled_show_image(0,0,128,8,huanjing_LOGL_ENUM);
			if(Key_flag&KEY_FLAG_2_DOUBLE)
			{
				while(!huanjing_state.is_running)
				{
					if(huanjin_initialized==0)
					{
						huanjing_temp();
						huanjin_initialized=1;
					}
					//beep_play_music_test();
					  if(Sensor_layer_report_flag)
						{
						   printf("temperature:%.3f , humidity:%.3f,",Last_temperature_float,Last_humidity_float);
						   printf("lux:%d , mq-2:%d , adjres:%d,",Last_adc_lux,Last_adc_mq2,Last_adc_adjres);
						   printf("pir:%d . \n",Last_pir);
						}
					 
					Key_flag^= KEY_FLAG_2_DOUBLE;
					if(Key_flag & KEY_FLAG_2_LONG)
					{
						huanjing_state.is_running=1;
						set_led_red_toggle();
						Key_flag^=KEY_FLAG_2_LONG;
						break;
					}
				}
				huanjing_state.is_running=0;
			}
			night_light_initialized = 0;  
			traffic_initialized=0;
			music_initialized = 0;
			initialized = 0;
			break;
	}
}
