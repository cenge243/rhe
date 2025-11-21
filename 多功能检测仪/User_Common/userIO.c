#include "userio.h"
#include "userConfig.h"

uint8_t Key_flag=0;

//void get_key_state_period(void)
//{
//	static uint8_t key_state_1=KEY_CHECK_1;
//	static uint8_t key_state_2=KEY_CHECK_2;
//	static uint8_t key_state_3=KEY_CHECK_3;
//	switch(key_state_1)
//	{
//		case KEY_CHECK_1:
//			if(KEY1==KEY_PRES)
//				key_state_1=KEY_COMFIRM_1;
//			break;
//		case KEY_COMFIRM_1:
//			if(KEY1==KEY_PRES)
//			{
//				key_state_1=KEY_RELEASE_1;
//				Key_flag|=KEY_FLAG_1;
//			}
//			else 
//				key_state_1=KEY_CHECK_1;
//			break;
//		case KEY_RELEASE_1:
//			if(KEY1==KEY_FRES)
//				key_state_1=KEY_CHECK_1;
//			break;
//		default:break;
//	}
//	
//	switch(key_state_2)
//	{
//		case KEY_CHECK_2:
//			if(KEY2==KEY_PRES)
//				key_state_2=KEY_COMFIRM_2;
//			break;
//		case KEY_COMFIRM_2:
//			if(KEY2==KEY_PRES)
//			{
//				key_state_2=KEY_RELEASE_2;
//				Key_flag|=KEY_FLAG_2;
//			}
//			else 
//				key_state_2=KEY_CHECK_2;
//			break;
//		case KEY_RELEASE_2:
//			if(KEY2==KEY_FRES)
//				key_state_2=KEY_CHECK_2;
//			break;
//		default:break;
//	}
//	
//	switch(key_state_3)
//	{
//		case KEY_CHECK_3:
//			if(KEY3==KEY_PRES)
//				key_state_3=KEY_COMFIRM_3;
//			break;
//		case KEY_COMFIRM_3:
//			if(KEY3==KEY_PRES)
//			{
//				key_state_3=KEY_RELEASE_3;
//				Key_flag|=KEY_FLAG_3;
//			}
//			else 
//				key_state_3=KEY_CHECK_3;
//			break;
//		case KEY_RELEASE_3:
//			if(KEY3==KEY_FRES)
//				key_state_3=KEY_CHECK_3;
//			break;
//		default:break;
//	}
//}

// 首先需要定义一些额外的宏
#define KEY_LONG_PRESS_TIME 800 // 长按时间阈值，单位为周期调用时间
#define KEY_DOUBLE_CLICK_TIME 500 // 双击时间间隔阈值，单位为周期调用时间




// 为每个按键添加计时器和状态变量
typedef struct {
    KeyState state;
    uint32_t press_time;
    uint32_t release_time;
} KeyData;

void get_key_state_period(void)
{
    static KeyData key1 = {KEY_CHECK, 0, 0};
    static KeyData key2 = {KEY_CHECK, 0, 0};
    static KeyData key3 = {KEY_CHECK, 0, 0};
    static uint32_t timer = 0; // 通用计时器，每次函数调用时递增
    
    timer++; // 增加计时器
    
    // 处理按键1 - 只检测单击
    switch(key1.state)
    {
        case KEY_CHECK:
            if(KEY1 == KEY_PRES) 
			{
                key1.state = KEY_PRESS_DETECTED;
                key1.press_time = timer;
            }
            break;
            
        case KEY_PRESS_DETECTED:
            if(KEY1 == KEY_PRES) 
			{
                key1.state = KEY_CONFIRM;
            } 
			else 
			{
                key1.state = KEY_CHECK;
            }
            break;
            
        case KEY_CONFIRM:
            if(KEY1 == KEY_PRES) 
			{
                // 按键1只检测单击，不处理长按
            } 
			else 
			{
                key1.state = KEY_CHECK;
                Key_flag |= KEY_FLAG_1; // 设置按键1单击标志
            }
            break;
            
        default:
            key1.state = KEY_CHECK;
            break;
    }
    
// 处理按键2 - 检测单击、双击、长按
	switch(key2.state)
	{
		case KEY_CHECK:
			if(KEY2 == KEY_PRES) 
			{
				key2.state = KEY_PRESS_DETECTED;
				key2.press_time = HAL_GetTick();
			}
			break;
			
		case KEY_PRESS_DETECTED:
			if(KEY2 == KEY_PRES) 
			{
				key2.state = KEY_CONFIRM;
			} 
			else 
			{
				key2.state = KEY_CHECK;
			}
			break;
			
		case KEY_CONFIRM:
			if(KEY2 == KEY_PRES) 
			{
				if(HAL_GetTick() - key2.press_time >= KEY_LONG_PRESS_TIME) 
				{
					key2.state = KEY_LONG_PRESS;
					Key_flag |= KEY_FLAG_2_LONG;
				}
			} 
			else 
			{
				key2.state = KEY_WAIT_SECOND_CLICK;
				key2.release_time = HAL_GetTick();
				// 不立即设置单击标志，等待可能的双击
			}
			break;
			
		case KEY_WAIT_SECOND_CLICK:
			if(HAL_GetTick() - key2.release_time >= KEY_DOUBLE_CLICK_TIME) 
			{
				// 超时，确认单击
				key2.state = KEY_CHECK;
				Key_flag |= KEY_FLAG_2; // 在这里设置单击标志
			} 
			else if(KEY2 == KEY_PRES) 
			{
				key2.state = KEY_WAIT_RELEASE;
				Key_flag |= KEY_FLAG_2_DOUBLE; // 设置双击标志
			}
			break;
			
		case KEY_WAIT_RELEASE:
			if(KEY2 == KEY_FRES) 
			{
				key2.state = KEY_CHECK;
			}
			break;
			
		case KEY_LONG_PRESS:
			if(KEY2 == KEY_FRES) 
			{
				key2.state = KEY_CHECK;
			}
			break;
			
		default:
			key2.state = KEY_CHECK;
			break;
	}
    
    // 处理按键3 - 只检测单击
    switch(key3.state)
    {
        case KEY_CHECK:
            if(KEY3 == KEY_PRES) 
			{
                key3.state = KEY_PRESS_DETECTED;
                key3.press_time = timer;
            }
            break;
            
        case KEY_PRESS_DETECTED:
            if(KEY3 == KEY_PRES) 
			{
                key3.state = KEY_CONFIRM;
            } 
			else 
			{
                key3.state = KEY_CHECK;
            }
            break;
            
        case KEY_CONFIRM:
            if(KEY3 == KEY_PRES) 
			{
                // 按键3只检测单击，不处理长按
            } 
			else 
			{
                key3.state = KEY_CHECK;
                Key_flag |= KEY_FLAG_3; // 设置按键3单击标志
            }
            break;
            
        default:
            key3.state = KEY_CHECK;
            break;
    }
}

void test_key_state(void)
{
	if(Key_flag&KEY_FLAG_1)
	{
		printf("按下了按键1。\n");
		set_led_green_toggle();
		Key_flag^=KEY_FLAG_1;
	}
	if(Key_flag&KEY_FLAG_2)
	{
		printf("按下了按键2。\n");
		set_led_red_toggle();
		Key_flag^=KEY_FLAG_2;
	}
	if(Key_flag&KEY_FLAG_3)
	{
		printf("按下了按键3.\n");
		set_led_yellow_toggle();
		Key_flag^=KEY_FLAG_3;
	}
}

uint16_t pir_report_time=0xffff;
uint32_t last_pir_time=0;

void enable_pir_period(uint16_t ms)
{
	printf("设置热释电红外传感器的周期性汇报时间为：%d ms\n",ms);
	pir_report_time=ms;
	last_pir_time = HAL_GetTick();
}


void get_pir_period(void)
{
	uint32_t current_time = HAL_GetTick();
	
	if (current_time < last_pir_time) 
	{
        last_pir_time = current_time;
        return;
    }
	
	if(current_time - last_pir_time >= pir_report_time)
	{
		if(Last_pir)
		{
//			printf("有人\n");
			set_led_green_on();
		}
		else
		{
			set_led_green_off();
		}
		last_pir_time=current_time ;
	}
}
