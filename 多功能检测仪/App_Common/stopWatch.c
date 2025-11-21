#include "stopWatch.h"
#include "oled.h"
#include "userConfig.h"
#include "main.h"  // 确保包含HAL头文件

typedef struct
{
    uint8_t minute;
    uint8_t second;
    uint8_t ms100;
}stopwatch_struct;

stopwatch_struct SW_clock = {0};
uint8_t Stopwatch_flag = 0;
uint8_t Stopwatch_run = 0;
uint8_t biaozhi=0;

typedef struct
{
	uint8_t rank;//名次
	stopwatch_struct time;//对应的时间
}finish_record;

// 添加时间记录变量
static uint32_t last_tick = 0;
static uint32_t elapsed_time = 0;  // 总经过时间（毫秒）
static uint8_t record_count = 0;	//
static uint8_t srank=0;

// 名次记录相关变量
static finish_record records[30] = {0};    // 存储30个学生的记录
          

static void sw_show_double_dight(uint8_t x, uint8_t y, int number, FONT_SIZE f_size)
{
	
    if(number > 9)
        oled_show_number(x, y, number, DEC, 2, f_size);
    else 
    {
        oled_show_string(x, y, "0", f_size);
        oled_show_number(x + f_size, y, number, DEC, 1, f_size);
    }
}

static void sw_show_time(uint8_t x, uint8_t y, stopwatch_struct * sw, FONT_SIZE f_size)
{
    sw_show_double_dight(x, y, sw->minute, f_size);
    sw_show_double_dight(3 * f_size + x, y, sw->second, f_size);
    oled_show_number(6 * f_size + x, y, sw->ms100, DEC, 1, f_size);
}

static void show_record(void)
{
	uint8_t y_pos=2;
	for(uint8_t i=0;i<6;i++)
	{
		sw_show_time(76,y_pos, &records[i].time, FONT_8_EN);
		y_pos++;
	}
}

static void show_chengji(void)
{
    sw_show_time(60, 0, &records[srank].time, FONT_16_EN);
	oled_show_number(58,2,srank+1,DEC,2,FONT_16_EN);
	if(srank==0)
	{
		return ;
	}
	srank--;	
}

void sw_task(void)
{
	 static uint8_t first_press = 1;  // 添加静态变量标记第一次按下
	
    if(Stopwatch_flag)
    {
        sw_show_time(60, 0, &SW_clock, FONT_16_EN);
        Stopwatch_flag = 0;
    }
	  
    if(Key_flag & KEY_FLAG_1)
    {
//        printf("按下了按键1.\n");
        Stopwatch_run=1;
        // 重置时间记录
        if(Stopwatch_run)
		{
            last_tick = HAL_GetTick();
			if(!first_press)
			{
				records[record_count].time.ms100= SW_clock.ms100;
				records[record_count].time.minute= SW_clock.minute;
				records[record_count].time.second= SW_clock.second;
				srank = record_count;
				record_count++;
				oled_show_number(58,2,record_count,DEC,1,FONT_16_EN);
			}
			else 
			{
				first_press=0;
			}
        }
        show_record();
        Key_flag ^= KEY_FLAG_1;
    }
	
	if(Key_flag & KEY_FLAG_2)
	{
//		printf("按下了按键2.\n");
			SW_clock.minute=0;
			SW_clock.ms100=0;
			SW_clock.second=0;
			elapsed_time=0;
			Stopwatch_flag=1;
			Stopwatch_run=0;
			first_press=1;
		for(uint8_t i=0;i<record_count+1;i++)
		{
			records[i].time.ms100=0;
			records[i].time.minute=0;
			records[i].time.second=0;
		}
		show_record();
		record_count=0;
		oled_show_number(58,2,record_count,DEC,2,FONT_16_EN);
		Key_flag^=KEY_FLAG_2;
	}
	
	if(Key_flag & KEY_FLAG_3)
	{
//		printf("按下了按键3.\n");
		Stopwatch_run = 0;
		show_chengji();
		Key_flag^=KEY_FLAG_3;
	}	
}

void sw_first_screen(void)
{
    oled_show_image(0, 0, 58, 8, STOP_WATCH_ENUM);
    oled_show_string(60, 0, "00:00:0", FONT_16_EN);
    oled_show_string(76, 2, "00:00:0", FONT_8_EN);
    oled_show_string(76, 3, "00:00:0", FONT_8_EN);
    oled_show_string(76, 4, "00:00:0", FONT_8_EN);
    oled_show_string(76, 5, "00:00:0", FONT_8_EN);
    oled_show_string(76, 6, "00:00:0", FONT_8_EN);
    oled_show_string(76, 7, "00:00:0", FONT_8_EN);
}

void sw_period_task(void)
{
    if(Stopwatch_run)
    {
        uint32_t current_tick = HAL_GetTick();
        uint32_t delta_time = current_tick - last_tick;
        
        if(delta_time >= 100)  // 每100ms更新一次
        {
            elapsed_time += delta_time;
            last_tick = current_tick;
            
            // 计算时间分量
            uint32_t total_ms = elapsed_time;
            uint32_t total_seconds = total_ms / 1000;
            
            SW_clock.minute = total_seconds / 60;
            SW_clock.second = total_seconds % 60;
            SW_clock.ms100 = (total_ms % 1000) / 100;  // 获取100ms位
            
            Stopwatch_flag = 1;
        }
    }
}


