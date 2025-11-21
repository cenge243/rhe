#ifndef __userIO_H__
#define __userIO_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

//LED引脚操作宏定义函数
//点亮
#define set_led_red_on()    HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_RESET)
#define set_led_yellow_on() HAL_GPIO_WritePin(LED_YEL_GPIO_Port,LED_YEL_Pin,GPIO_PIN_RESET)
#define set_led_green_on()  HAL_GPIO_WritePin(LED_GRE_GPIO_Port,LED_GRE_Pin,GPIO_PIN_SET)
//熄灭
#define set_led_red_off()    HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_SET)
#define set_led_yellow_off() HAL_GPIO_WritePin(LED_YEL_GPIO_Port,LED_YEL_Pin,GPIO_PIN_SET)
#define set_led_green_off()  HAL_GPIO_WritePin(LED_GRE_GPIO_Port,LED_GRE_Pin,GPIO_PIN_RESET)
//翻转
#define set_led_red_toggle()    HAL_GPIO_TogglePin(LED_RED_GPIO_Port,LED_RED_Pin)
#define set_led_yellow_toggle() HAL_GPIO_TogglePin(LED_YEL_GPIO_Port,LED_YEL_Pin)
#define set_led_green_toggle()  HAL_GPIO_TogglePin(LED_GRE_GPIO_Port,LED_GRE_Pin)

//继电器
#define set_relay_toggle()    HAL_GPIO_TogglePin(RELAY_GPIO_Port,RELAY_Pin)
#define set_relay_off()       HAL_GPIO_WritePin(RELAY_GPIO_Port,RELAY_Pin,GPIO_PIN_RESET)
#define set_relay_on()        HAL_GPIO_WritePin(RELAY_GPIO_Port,RELAY_Pin,GPIO_PIN_SET)

//读取led的状态
#define get_led_green()  HAL_GPIO_ReadPin(LED_GRE_GPIO_Port,LED_GRE_Pin)   //绿灯高电平点亮
#define get_led_red()    !HAL_GPIO_ReadPin(LED_RED_GPIO_Port,LED_RED_Pin)  //红灯低电平点亮
#define get_led_yellow() !HAL_GPIO_ReadPin(LED_YEL_GPIO_Port,LED_YEL_Pin)  //绿灯低电平点亮
#define get_relay()      HAL_GPIO_ReadPin(RELAY_GPIO_Port,RELAY_Pin)   //继电器高电平工作

// 定义长按和双击的标志位（基于您原有的定义）
#define KEY_FLAG_1 ((uint8_t)0x01)       // 按键1单击
#define KEY_FLAG_2 ((uint8_t)0x02)       // 按键2单击
#define KEY_FLAG_3 ((uint8_t)0x04)       // 按键3单击
#define KEY_FLAG_2_LONG ((uint8_t)0x08)  // 按键2长按
#define KEY_FLAG_2_DOUBLE ((uint8_t)0x10) // 按键2双击


#define Last_pir HAL_GPIO_ReadPin(PIR_IN_GPIO_Port,PIR_IN_Pin)

//继电器
#define set_relay_toggle() HAL_GPIO_TogglePin(RELAY_GPIO_Port,RELAY_Pin)
#define set_relay_off() HAL_GPIO_WritePin(RELAY_GPIO_Port,RELAY_Pin,GPIO_PIN_RESET)
#define set_relay_on()  HAL_GPIO_WritePin(RELAY_GPIO_Port,RELAY_Pin,GPIO_PIN_SET)

// 按键状态定义
typedef enum {
    KEY_CHECK,
    KEY_PRESS_DETECTED,
    KEY_CONFIRM,
    KEY_WAIT_SECOND_CLICK,
    KEY_WAIT_RELEASE,
    KEY_LONG_PRESS
} KeyState;

extern uint8_t Key_flag;

void get_key_state_period(void);
void test_key_state(void);
void enable_pir_period(uint16_t ms);
void get_pir_period(void);

#ifdef __cplusplus
}
#endif
#endif 
