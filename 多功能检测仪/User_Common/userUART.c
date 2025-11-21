#include "userUART.h"
#include "userConfig.h"
#include  <stdio.h>
#include <string.h>
#include <ctype.h> 

uint8_t Uart1_receive_buf[MAX_REC_LENGTH]={0};
uint16_t Uart_receive_cnt=0;
uint8_t Uart_receive_temp[1]={0};

uint8_t get_uart_number(UART_HandleTypeDef *huart)
{
	uint8_t uart_number=0;
	if(huart->Instance==huart1.Instance) uart_number=1;
	if(huart->Instance==huart2.Instance) uart_number=2;
	if(huart->Instance==huart3.Instance) uart_number=3;
	if(huart->Instance==huart4.Instance) uart_number=4;
	if(huart->Instance==huart5.Instance) uart_number=5;
	return uart_number;
}

my_uart_struct Uart[UART_NUMBER+1];

void enable_uart_receive_it(UART_HandleTypeDef *huart)
{
	uint8_t i=get_uart_number(huart);
	
	if(i>UART_NUMBER)
		printf("串口初始化异常,当前串口号:%d",i);
	else
	{
		Uart[i].enable_it_flag=1;
		Uart[i].state=UART_WAIT;
		Uart[i].receive_cnt=0;
		HAL_UART_Receive_IT(huart,Uart[i].receive_temp,1);
		printf("开启串口%d的接收中断\n",i);
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	uint8_t i=get_uart_number(huart);
	if(Uart[i].enable_it_flag==1)
	{
		uint16_t temp=Uart[i].receive_cnt;
		Uart[i].receive_buf[temp]=Uart[i].receive_temp[0];
		Uart[i].receive_cnt++;
		Uart[i].state=UART_RECEIVIENG;
		HAL_UART_Receive_IT(huart,Uart[i].receive_temp,1);
		//HAL_UART_Transmit(&huart1,Uart[i].receive_temp,8,0xffff);
		//printf("%s",Uart[i].receive_temp);
	}
	//Uart1_task();
	
}

//void Uart1_task(void)
//{
//	char * strx_pwm = strstr(Uart[1].receive_buf,(char*)"PWM");

//	if(Uart[1].receive_flag)
//	{
//		printf("%s\n",Uart[1].receive_buf);
//		if((Uart[1].receive_buf[0]=='P')&&(Uart[1].receive_buf[1]=='W'))
//			{
//				if(Uart[1].receive_buf[2]=='M')
//				{
//				  if(strlen(strx_pwm)>1)
//				  {
//					uint16_t pwm = (strx_pwm[1]-'0')*100 + (strx_pwm[2]-'0')*10 + (strx_pwm[3]-'0');
//					printf("pwm is %d.\n",pwm);
//					set_pwm_led(pwm);
//				  }
//				}
//			}
//		
//		clear_uart_data(&huart1);
//        Uart[1].receive_flag = 0;
//	}
//		
//}

void Uart1_task(void)
{
    if (!Uart[1].receive_flag) 
	{
        return;
    }
	Uart[1].receive_buf[Uart[1].receive_cnt] = '\0';
    printf("%s\r\n", Uart[1].receive_buf);
	uint16_t pwm=0;
    // 检查是否以"PWM"开头
    if (strncmp(Uart[1].receive_buf, "PWM", 3) == 0) 
		{
			char *strx_pwm = (char *)Uart[1].receive_buf + 3; // 跳过"PWM"前缀
					
			if(isdigit(strx_pwm[0]))
			{
				pwm=(strx_pwm[0] - '0');
			}	
			
			if(isdigit(strx_pwm[0])&&isdigit(strx_pwm[1]))
			{
				pwm = (strx_pwm[0] - '0') * 10 + 
			   (strx_pwm[1] - '0');								 
			}
			
			if(isdigit(strx_pwm[0])&&isdigit(strx_pwm[1])&&isdigit(strx_pwm[2]))
			{
				pwm = (strx_pwm[0] - '0') * 100 + 
			   (strx_pwm[1] - '0') * 10 + (strx_pwm[2] - '0'); 	
			}	
			printf("串口设置亮度:%d\n",pwm);	
			set_pwm_led(pwm);
									
        }
	//memset(Uart[1].receive_buf, 0, sizeof(Uart[1].receive_buf));
    clear_uart_data(&huart1);
    Uart[1].receive_flag = 0;
}


//void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
//{  
//	uint8_t i=get_uart_number(huart);
//	if(huart->Instance == huart1.Instance)
//	{
//		for(int16_t i=0;i<Uart_receive_cnt;i++)
//			Uart1_receive_buf[i]=0;
//		Uart_receive_cnt=0;
//		
//		HAL_UART_Receive_IT(&huart1,Uart_receive_temp,1);
//	}

//}

void get_uart_state_period(void)
{
	for(uint8_t i=1;i<UART_NUMBER;i++)
	{
		if(Uart[i].state)
		{
			switch(Uart[i].state)
			{
				case UART_WAIT:
					break;
				case UART_RECEIVIENG:
					Uart[i].state=UART_RECEIVIED;
					break;
				case UART_RECEIVIED:
					if(Uart[i].receive_cnt>2)
					{
						Uart[i].state=UART_PROCESSING;
						Uart[i].receive_flag=1;
					}
					break;
				case UART_PROCESSING:
					if(!Uart[i].receive_flag)
						Uart[i].state=UART_WAIT;
						break;
				default:break;
			}
		}
	}
}

void clear_uart_data(UART_HandleTypeDef *huart)
{
	uint8_t i=get_uart_number(huart);
	for(uint16_t i=0;i<Uart[i].receive_cnt;i++)
		Uart[i].receive_buf[i]=0;
	Uart[i].receive_cnt=0;
}

void test_uart_postman(UART_HandleTypeDef *huart_source,UART_HandleTypeDef *huart_dest)
{
	uint8_t source=get_uart_number(huart_source);
	uint8_t dest=get_uart_number(huart_dest);
	HAL_UART_Transmit(huart_dest,Uart[source].receive_buf,Uart[source].receive_cnt,HAL_MAX_DELAY);
	clear_uart_data(huart_source);
}



void test_uart1_send(void)
{
	uint8_t temp = 0;
	if(temp)
	{
		if(temp==KEY1_PRES)
		{
			HAL_GPIO_TogglePin(LED_GRE_GPIO_Port,LED_GRE_Pin);
		}
		else if(temp==KEY2_PRES)
		{
			HAL_GPIO_TogglePin(LED_RED_GPIO_Port,LED_RED_Pin);
		}
		else if(temp==KEY3_PRES)
		{
			HAL_GPIO_TogglePin(LED_YEL_GPIO_Port,LED_YEL_Pin);
		}
		printf("你按下了按键：%d",temp);
	}
	
}

int fputc(int ch, FILE *f)
{
	HAL_UART_Transmit(&huart1,(uint8_t*)&ch,1,0xffff);
	return ch;
}



