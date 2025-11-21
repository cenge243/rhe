#include "userKey.h" 
#include "userConfig.h"


//typedef enum
//{
//    KEY_IDLE = 0,      // 空闲状态
//    KEY_PRESS_DETECTED, // 按下检测
//    KEY_DEBOUNCE,      // 消抖确认
//    KEY_RELEASE_DETECT  // 释放检测
//} KEY_STATE;

//typedef struct
//{
//    KEY_STATE keyState;
//    uint32_t pressTime;
//    uint8_t lastKeyValue;
//} Key_Info_t;

//static Key_Info_t key = {KEY_IDLE, 0, 0};

uint8_t get_key(void)
{
//    static uint32_t lastCheckTime = 0;
//    uint32_t currentTime = HAL_GetTick();
//    
//    // 限制检测频率，避免过于频繁的检测
//    if(currentTime - lastCheckTime < 5)
//	{
//        return 0;
//    }
//    lastCheckTime = currentTime;

//    uint8_t currentKey = 0;
//    if(KEY1 == KEY_PRES) currentKey = KEY1_PRES;
//    else if(KEY2 == KEY_PRES) currentKey = KEY2_PRES;
//    else if(KEY3 == KEY_PRES) currentKey = KEY3_PRES;

//    switch(key.keyState)
//    {
//        case KEY_IDLE:
//            if(currentKey != 0) {
//                key.keyState = KEY_PRESS_DETECTED;
//                key.pressTime = currentTime;
//                key.lastKeyValue = currentKey;
//            }
//            break;
//            
//        case KEY_PRESS_DETECTED:
//            if(currentKey == key.lastKeyValue) 
//				{
//                if(currentTime - key.pressTime > 20) 
//				{ // 消抖时间20ms
//                    key.keyState = KEY_DEBOUNCE;
//                    return key.lastKeyValue; // 返回确认的按键值
//                }
//            } 
//			else 
//			{
//                key.keyState = KEY_IDLE; // 按键状态变化，重新检测
//            }
//            break;
//            
//        case KEY_DEBOUNCE:
//            if(currentKey == 0) 
//			{ // 按键释放
//                key.keyState = KEY_RELEASE_DETECT;
//                key.pressTime = currentTime;
//            }
//            break;
//            
//        case KEY_RELEASE_DETECT:
//            if(currentKey == 0) 
//			{
//                if(currentTime - key.pressTime > 10) 
//				{ // 释放消抖
//                    key.keyState = KEY_IDLE;
//                }
//            }
//			else 
//			{
//                key.keyState = KEY_DEBOUNCE; // 仍然按下
//            }
//            break;
//    }
//    
//    return 0;
}

//void task_key(void)
//{
//	switch(get_key())
//	{
//		case KEY1_PRES:HAL_GPIO_TogglePin(LED_GRE_GPIO_Port,LED_GRE_Pin);break;
//		case KEY2_PRES:HAL_GPIO_TogglePin(LED_RED_GPIO_Port,LED_RED_Pin);break;
//		case KEY3_PRES:HAL_GPIO_TogglePin(LED_YEL_GPIO_Port,LED_YEL_Pin);break;
//		default:break;
//	}
//}


