#include "traffic.h"
#include "userConfig.h"


/**
  * @brief 切换交通灯状态函数，亮且只亮1个灯
  * @param 交通灯状态：1绿灯，2红灯，3黄灯，其他参数不亮灯
  * @note  None
  * @retval None
  */ 
static void set_traffic(uint8_t light)
{
  //先让LED全部熄灭
  HAL_GPIO_WritePin(LED_GRE_GPIO_Port,LED_GRE_Pin,GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(LED_YEL_GPIO_Port,LED_YEL_Pin,GPIO_PIN_SET);
  switch(light)
  {
    case 1:HAL_GPIO_WritePin(LED_GRE_GPIO_Port,LED_GRE_Pin,GPIO_PIN_SET);break;
    case 2:HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_RESET);break;
    case 3:HAL_GPIO_WritePin(LED_YEL_GPIO_Port,LED_YEL_Pin,GPIO_PIN_RESET);break;
    default:break;
  }
}
  
/**
  * @brief 交通信号灯的初始化函数，熄灭所有灯
  * @param None
  * @note  None
  * @retval None
  */ 
void traffic_init(void)
{
  //默认LED全部熄灭
  HAL_GPIO_WritePin(LED_GRE_GPIO_Port,LED_GRE_Pin,GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(LED_YEL_GPIO_Port,LED_YEL_Pin,GPIO_PIN_SET);
}

/**
  * @brief 交通信号灯的任务处理函数
  * @param None
  * @note  None
          **自动周期性循环亮灯：**
          1. 红灯亮10秒，熄灭；
          2. 黄灯亮0.5秒，暗0.5秒，循环3次；
          3. 绿灯亮7秒。
          **在循环亮灯的基础上，可以手动控制灯的状态**
          1. 重置红灯或绿灯的时间，例如当前是红灯，不论红灯已经亮了几秒，都清零，再亮10秒；
          2. 红灯与绿灯之间立即切换。
  * @retval None
  */ 
void traffic_task(void)
{
  static uint8_t count = 0;
  static uint32_t i = 0;
     //获取按键状态
  if(Key_flag&KEY_FLAG_2)//按键2，重置红灯或绿灯的时间
  {
	printf("按键2按下\n");
    count = (count <= 20 ? 1 : 27);
	Key_flag ^= KEY_FLAG_2;
  }
  else if(Key_flag & KEY_FLAG_3)//按键3，红灯切换到绿灯，或绿灯切换到红灯
  {
	printf("按键3按下\n");
    count = (count <= 20 ? 27 : 1);
	Key_flag ^= KEY_FLAG_3;
  }
  i++;
  if(i % 100 == 0) //每隔500ms执行一次
  {
    count++;
    if(count <= 20) //前20×500毫秒只亮红灯
    {
      set_traffic(1);
	  printf("绿灯亮\n");
    }
    else if(count <= 26) //然后黄灯闪烁
    {
      if(count % 2 == 1) //奇数亮黄灯
	  {
		set_traffic(3);
		printf("黄灯亮\n");
	  }
      else
        set_traffic(0); //偶数不亮灯
    }
    else if(count < 40) //其他时间亮绿灯
    {
      set_traffic(2);
	  printf("红灯亮\n");
    }
    else
      count = 0;     //count:40 = 0构成循环
  }
  HAL_Delay(5);
}


void set_uart_light(void)
{
	static uint8_t buf[8];
	static uint32_t last_time=0;
	static uint8_t cont=0;
	uint8_t one_byte;
	if(HAL_UART_Receive(&huart1,&one_byte,1,0)==HAL_OK)
	{
		buf[cont++]=one_byte;
		last_time=HAL_GetTick();
		if(cont==8)
		{
			HAL_UART_Transmit(&huart1,buf,8,0xffff);
			if((buf[0]=='c')&&(buf[1]=='q'))
			{
				if(buf[2]=='l')
				{
				  // 绿灯
				  if('0' == buf[3])      
					{
						set_led_green_off();
						printf("关闭绿灯\n");
					}
				  else if('1' == buf[3]) 
				  {
					  set_led_green_on();
					  printf("打开绿灯\n");
				  }
				  else if('2' == buf[3])
				  {
					  set_led_green_toggle();
					  printf("绿灯状态反转\n");
				  }
				  
				  // 红灯
				  if('0' == buf[4])   
				  {
					set_led_red_off();
					printf("关闭红灯\n");
				  }
				  else if('1' == buf[4])  
				  {
					  printf("打开红灯\n");
					  set_led_red_on();
				  }
				  else if('2' == buf[4])
				  {				
					  printf("红灯状态反转\n");
					  set_led_red_toggle();
				  }		
				  
				  // 黄灯
				  if('0' == buf[5])      
				  {
					  printf("关闭黄灯\n");
					  set_led_yellow_off();
				  }
				  else if('1' == buf[5]) 
				  {
					  printf("打开黄灯\n");
					  set_led_yellow_on();
				  }
				  else if('2' == buf[5])  
				  {
					  printf("黄灯状态翻转\n");
					  set_led_yellow_toggle();
				  }
				  
				   // 继电器
				  if('0' == buf[6])      
				  {
					  printf("关闭继电器\n");
					  set_relay_off();
				  }
				  else if('1' == buf[6]) 
				  {
					  printf("打开继电器\n");
					  set_relay_on();
				  }
				  else if('2' == buf[6])  
				  {
					  printf("继电器状态翻转\n");
					  set_relay_toggle();
				  }
				}
			}
			cont=0;
		}
	}
	else if(cont>0&&(HAL_GetTick()-last_time>50))
	{
		cont=0;
	}
}
