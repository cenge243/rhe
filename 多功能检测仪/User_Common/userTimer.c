#include "userTimer.h"
#include "userConfig.h"

void enable_timer_it(TIM_HandleTypeDef *htim)
{
	__HAL_TIM_CLEAR_FLAG(htim,TIM_FLAG_UPDATE);
	HAL_TIM_Base_Start_IT(htim);
}

void enable_pwm_timer(void)
{
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_2);
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
//	if(htim->Instance==htim3.Instance)

//	{
//		set_led_green_toggle();
//		printf("¶¨Ê±Æ÷3Òç³ö.\n");
//	}
	if(htim->Instance == HTIM_STATE.Instance)
	{
		user_period_task();
	}
}

void set_pwm_led(uint16_t pwm)
{

	__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2,pwm);
}

void test_pwm_led(void)
{
	static uint16_t pwm=0;
	uint8_t temp =get_key();
	if(temp)
	{
		if(temp==KEY1_PRES)
		pwm=0;
		else if(temp==KEY2_PRES)
		pwm+=100;
		else if(temp==KEY3_PRES)
		pwm-=100;
		if(pwm>999)
		pwm=0;
		set_pwm_led(pwm);
	}
}

uint16_t get_pwm_led(void)
{
  return __HAL_TIM_GET_COMPARE(&HTIM_PWM_LED,CHANNEL_PWM_LED);
}
