#include "sensor.h"
#include  "userConfig.h"
#include "aht21.h"
#include "oled.h"
#include "beep.h"
#include <string.h>
#include "userUART.h"
#include "userADC.h"

uint16_t Sensor_layer_report_time = 0xffff;  //环境数据的汇报时间，单位ms。同时也是采集的时间间隔
uint8_t Sensor_layer_report_flag = 0;        //环境数据的汇报标志


void sensor_layer_init(void)
{
    Sensor_layer_report_time = 3000;
    enable_timer_it(&HTIM_STATE);
    printf("已经开启状态机定时器中断.\n");

    enable_pwm_timer();
    enable_beep_music();
    oled_init();
    enable_adc_dma_period(Sensor_layer_report_time);
    enable_aht21_period(Sensor_layer_report_time);

    enable_uart_receive_it(&huart1);
}

static void sensor_layer_key_handle(void)
{
    if(Key_flag!=0)
    {
       // printf("key1:%d , key2:%d , key3:%d . \n",Last_key1,Last_key2,Last_key3);
        if(Key_flag&KEY_FLAG_1)
        {
            printf("按下了按键1.\n");

            set_led_green_toggle();
            Key_flag^=KEY_FLAG_1;
        }

        if(Key_flag&KEY_FLAG_2_LONG)
        {
            printf("按下了按键2.\n");

            set_led_red_toggle();
            Key_flag^=KEY_FLAG_2_LONG;
        }       
        
        if(Key_flag&KEY_FLAG_3)
        {
            printf("按下了按键3.\n");

            set_led_yellow_toggle();
            Key_flag^=KEY_FLAG_3;
        }   
         printf("relay:%d , led_red:%d , led_green:%d , led_yellow:%d , pwm:%d \n",get_relay(),get_led_red(),get_led_green(),get_led_yellow(),get_pwm_led());   
    }
}

static void sensor_layer_uart_handle()
{
	if(Uart[1].receive_flag)
    {
        char * strx_relay = strstr((char *)Uart[1].receive_buf,(char*)"relay:");
        char * strx_red = strstr((char *)Uart[1].receive_buf,(char*)"led_red:");
        char * strx_green = strstr((char *)Uart[1].receive_buf,(char*)"led_green:");
        char * strx_yellow = strstr((char *)Uart[1].receive_buf,
        (char*)"led_yellow:");
        char * strx_pwm = strstr((char *)Uart[1].receive_buf,(char*)"pwm:");
        if(strx_relay!= NULL)//如果有控制继电器的命令
        {
            strx_relay = strstr(strx_relay,(char*)":");//取冒号及以后的内容
            printf("strx_relay:%s\n",strx_relay);
            if(strx_relay[1] == '0')
                set_relay_off();
            else if(strx_relay[1] == '1')
                set_relay_on();
            else if(strx_relay[1] == '2')
                set_relay_toggle();
        }
        if(strx_red!= NULL)//如果有控制红灯的命令
        {
            strx_red = strstr(strx_red,(char*)":");//取冒号及以后的内容
            printf("strx_red:%s\n",strx_red);
            if(strx_red[1] == '0')
                set_led_red_off();
            else if(strx_red[1] == '1')
                set_led_red_on();
            else if(strx_red[1] == '2')
                set_led_red_toggle();
        }
        if(strx_green!= NULL)//如果有控制绿灯的命令
        {
            strx_green = strstr(strx_green,(char*)":");//取冒号及以后的内容
            printf("strx_green:%s\n",strx_green);
            if(strx_green[1] == '0')
                set_led_green_off();
            else if(strx_green[1] == '1')
                set_led_green_on();
            else if(strx_green[1] == '2')
                set_led_green_toggle();
        }
        if(strx_yellow!= NULL)//如果有控制黄灯的命令
        {
            strx_yellow = strstr(strx_yellow,(char*)":");//取冒号及以后的内容
            printf("strx_yellow:%s\n",strx_yellow);
            if(strx_yellow[1] == '0')
                set_led_yellow_off();
            else if(strx_yellow[1] == '1')
                set_led_yellow_on();
            else if(strx_yellow[1] == '2')
                set_led_yellow_toggle();
        }
        if(strx_pwm!= NULL)//如果有控制PWM-LED的命令
        {
            strx_pwm = strstr(strx_pwm,(char*)":");//取冒号及以后的内容
            printf("strx_pwm:%s\n",strx_pwm);
        if(strlen(strx_pwm)>3)
        {
            uint16_t pwm = (strx_pwm[1]-'0')*100 + (strx_pwm[2]-'0')*10 +
            (strx_pwm[3]-'0');
            printf("pwm is %d.\n",pwm);
            set_pwm_led(pwm);
        }
        }
        printf("relay:%d , led_red:%d , led_green:%d , led_yellow:%d , pwm:%d \n",get_relay(),get_led_red(),get_led_green(),get_led_yellow(),get_pwm_led());
        clear_uart_data(&huart1);
        //调试过程中可透传回去，查看数据是否正确
        //test_uart_postman(&huart1,&huart1);
        Uart[1].receive_flag = 0;
    }
}

void sensor_layer_task(void)
{
    //sensor_layer_key_handle();
    sensor_layer_uart_handle();
    
    if(Sensor_layer_report_flag)
    {
       printf("temperature:%.3f , humidity:%.3f,",Last_temperature_float,Last_humidity_float);
       printf("lux:%d , mq-2:%d , adjres:%d,",Last_adc_lux,Last_adc_mq2,Last_adc_adjres);
       printf("pir:%d . \n",Last_pir);

       if(Last_adc_mq2>2000)
            beep_play_bgm(8,POLICE_MUSIC,1);
       else
            beep_bgm_stop();
       Sensor_layer_report_flag=0;
    }
}

static void get_sensor_layer_period(uint16_t cnt)
{
    static uint16_t temp;
    temp = Sensor_layer_report_time/10;

    cnt+=temp-10;
    if(cnt%(Sensor_layer_report_time/10)==0)
    {
        Sensor_layer_report_flag=1;
    }
}

void sensor_layer_task_perior(void)
{
    static uint16_t cnt = 1;
    cnt>6000?cnt=1:cnt++;

    get_sensor_layer_period(cnt);
    get_adc_dma_period();
    get_aht21_data_period(cnt);
    get_uart_state_period();
    get_key_state_period();
    beep_play_bgm_period();
}
