#include "App_freeRTOS.h"

// -------- 采集任务 ms级延迟 => 不会影响整个程序运行 => 通常为低优先级
void task_collect(void *pvParameters);

#define COLLECT_TASK_STACK_SIZE 128
#define COLLECT_TASK_PRIORITY 1
TaskHandle_t collect_task_handle;

// 全局变量保存温湿度的值
int8_t temperature = 0;
int8_t humidity = 0;

// 全局变量保存时钟信息
Clock_Data_time_type clock_data_time = {0};

// -------- 展示任务
void task_show(void *pvParameters);
#define SHOW_TASK_STACK_SIZE 128
#define SHOW_TASK_PRIORITY 2
TaskHandle_t show_task_handle;

// 默认就是一般状态
Show_Mode_type show_mode = SHOW_MODE_NORMAL;

// 时间设置模式的不同状态
Show_Time_Set show_time_set = TIME_SET_YEAR;
// 闹钟设置模式下的不同状态
Show_Alarm_Set show_alarm_set = ALARM_SET_HOUR;

// 表示12/24h 表示am/pm 表示摄氏度/华氏度 闹钟12标识 充电标识 5天闹钟标识
Show_type_Struct show_type = {.is_12_hour = 1, .is_pm = 0, .is_celsius = 0, .is_alarm_1 = 1, .is_alarm_2 = 0, .alarm_five_day = 1, .charging = 1};

// -------- 开关触发任务
void task_switch(void *pvParameters);
#define SWITCH_TASK_STACK_SIZE 128
#define SWITCH_TASK_PRIORITY 3
TaskHandle_t switch_task_handle;

// LED总开关
uint8_t led_en = 1;

// 闹钟结构体
Alarm_Time_Type alarm_time1 = {0};
Alarm_Time_Type alarm_time2 = {0};

// 触摸开关的计数值
uint8_t touch_count = 1;

// -------- 闹钟任务 => 只要是需要使用音频的任务 由于底层驱动的调用 => 必须是最高优先级
void task_alarm(void *pvParameters);
#define ALARM_TASK_STACK_SIZE 128
#define ALARM_TASK_PRIORITY 4
TaskHandle_t alarm_task_handle;

int8_t nv020d_volume = 4;
// -------- 音量调节任务
void task_volume(void *pvParameters);
#define VOLUME_TASK_STACK_SIZE 128
#define VOLUME_TASK_PRIORITY 4 
TaskHandle_t volume_task_handle;


/**
 * @brief 启动freeRTOS,在main方法中调用,后面代码不再执行
 *
 */
void App_freeRTOS_start(void)
{
    // 1.创建任务
    xTaskCreate(task_collect, "task_collect", COLLECT_TASK_STACK_SIZE, NULL, COLLECT_TASK_PRIORITY, &collect_task_handle);
    xTaskCreate(task_show, "task_show", SHOW_TASK_STACK_SIZE, NULL, SHOW_TASK_PRIORITY, &show_task_handle);
    xTaskCreate(task_switch, "task_switch", SWITCH_TASK_STACK_SIZE, NULL, SWITCH_TASK_PRIORITY, &switch_task_handle);
    xTaskCreate(task_alarm, "task_alarm", ALARM_TASK_STACK_SIZE, NULL, ALARM_TASK_PRIORITY, &alarm_task_handle);
    xTaskCreate(task_volume, "task_volume", VOLUME_TASK_STACK_SIZE, NULL, VOLUME_TASK_PRIORITY, &volume_task_handle);
    // 2.启动freeRTOS调度器
    vTaskStartScheduler(); // 系统启动一个idle空闲任务,会在没有其他任务运行时执行
}

void task_collect(void *pvParameters)
{
    // 初始化DHT11 => 温湿度传感器模块
    Inf_dht11_init();
    uint8_t task_collect_count = 0;
    while (1)
    {

        if (++task_collect_count >= 10)
        {
            task_collect_count = 0;
            // 周期性读取温湿度的值 => 10s一次
            Inf_dht11_get_data(&temperature, &humidity);
        }

        if (show_mode != SHOW_MODE_TIME_SET)
        {
            // 采集实时时钟模块的时间
            App_dataTime_get(&clock_data_time);
        }

        vTaskDelay(1000);
    }
}

void task_show(void *pvParameters)
{
    // 初始化方法
    App_show_start();
    while (1)
    {
        // 判断LED总开关状态 => 关闭时不显示任何内容
        if (led_en == 1)
        {
            // 判断当前状态
            if (show_mode == SHOW_MODE_NORMAL || show_mode == SHOW_MODE_VOLUME)
            {
                App_show_normal(&clock_data_time, temperature, humidity, &show_type);
            }
            else if (show_mode == SHOW_MODE_TIME_SET)
            {
                App_show_time_set(&clock_data_time, temperature, humidity, &show_type);
            }
            else if (show_mode == SHOW_MODE_ALARM_SET)
            {
                App_show_alarm_set(&clock_data_time, temperature, humidity, &show_type);
            }
        }
        else
        {
            // 关闭所有LED灯
            Inf_led_stop();
        }
    }
}

void task_switch(void *pvParameters)
{
    while (1)
    {
        // 根据不同的模式 有不同的按键开关逻辑
        if (show_mode == SHOW_MODE_NORMAL)
        {
            // 处理按键事件
            App_switch_key_process();
        }
        else if (show_mode == SHOW_MODE_TIME_SET)
        {
            // 处理按键事件
            App_switch_time_set_process();
        }
        else if (show_mode == SHOW_MODE_ALARM_SET)
        {
            // 闹钟事件的按键开关
            App_switch_alarm_set_process();
        }

        // 拨动开关
        App_switch_rotary_process();

        // 触摸开关
        Touch_Value touch_value = Inf_touch_get_value();
        if (touch_value == TOUCH)
        {
            // 被触摸了
            touch_count++;
            if (touch_count >= 5)
            {
                touch_count = 0;
            }
        }

        vTaskDelay(50);
    }
}

void task_alarm(void *pvParameters)
{
    Inf_NV020D_Init();
    uint8_t count_alarm = 0;
    uint8_t alarm_touch_count = 0;
    while (1)
    {
        // 只有正常显示模块（不是在设置闹钟设置时间才需要响闹钟）
        //  如果是5天闹钟 => 判断当天是否是周末
        if (show_type.alarm_five_day == 1 && clock_data_time.week >= 6)
        {
            // 设置的是五天闹钟,且为周末
        }
        else
        {
            // 此处才响闹钟
            if (show_mode == SHOW_MODE_NORMAL)
            {
                // 判断是否有闹钟
                if (show_type.is_alarm_1 == 1)
                {
                    // 闹钟1
                    if (alarm_time1.hour == clock_data_time.hour && alarm_time1.min == clock_data_time.min)
                    {
                        // 触发闹钟
                        if (alarm_time1.is_on == 0)
                        {
                            // 打开闹钟
                            alarm_time1.is_on = 1;
                            Inf_NV020D_send_cmd(0x00);
                            // 触发闹钟时 记录触摸开关状态
                            alarm_touch_count = touch_count;
                        }
                        else if (alarm_time1.is_on == 1 && alarm_time1.is_done == 0)
                        {
                            // 已经在响了 => 等待两个条件: (2)触摸开关
                            // (1)响1min
                            count_alarm++;
                            if (count_alarm >= 5)
                            {
                                // 响1min
                                Inf_NV020D_send_cmd(0x00);
                                count_alarm = 0;
                            }

                            // 周期性接受触摸开关的值
                            if (touch_count != alarm_touch_count)
                            {
                                // 触摸开关被触摸了
                                Inf_NV020D_send_cmd(0xFE);
                                // 额外记录一种状态 => 闹钟已经响过了
                                alarm_time1.is_done = 1;
                            }
                        }
                        else
                        {
                            // 已经响过了
                        }
                    }
                    else
                    {
                        // 关闭闹钟 已经出1min
                        if (alarm_time1.is_on == 1)
                        {
                            alarm_time1.is_on = 0;
                            alarm_time1.is_done = 0;
                            Inf_NV020D_send_cmd(0xFE);
                        }
                    }
                }
                else if (show_type.is_alarm_2 == 1)
                {
                    // 闹钟2
                    if (alarm_time2.hour == clock_data_time.hour && alarm_time2.min == clock_data_time.min)
                    {
                        // 触发闹钟
                        if (alarm_time2.is_on == 0)
                        {
                            // 打开闹钟
                            alarm_time2.is_on = 1;
                            Inf_NV020D_send_cmd(0x00);
                            // 触发闹钟时 记录触摸开关状态
                            alarm_touch_count = touch_count;
                        }
                        else if (alarm_time2.is_on == 1 && alarm_time2.is_done == 0)
                        {
                            // 已经在响了 => 等待两个条件: (2)触摸开关
                            // (1)响1min
                            count_alarm++;
                            if (count_alarm >= 5)
                            {
                                // 响1min
                                Inf_NV020D_send_cmd(0x00);
                                count_alarm = 0;
                            }

                            // 周期性接受触摸开关的值
                            if (touch_count != alarm_touch_count)
                            {
                                // 触摸开关被触摸了
                                Inf_NV020D_send_cmd(0xFE);
                                // 额外记录一种状态 => 闹钟已经响过了
                                alarm_time2.is_done = 1;
                            }
                        }
                        else
                        {
                            // 已经响过了
                        }
                    }
                    else
                    {
                        // 关闭闹钟 已经出1min
                        if (alarm_time2.is_on == 1)
                        {
                            alarm_time2.is_on = 0;
                            alarm_time2.is_done = 0;
                            Inf_NV020D_send_cmd(0xFE);
                        }
                    }
                }
            }
        }

        // 1s判断一次 足够及时
        vTaskDelay(1000);
    }
}

void task_volume(void *pvParameters)
{
    Inf_NV020D_Init();
    // 初始化音量
    Inf_NV020D_send_cmd(0xE0 + nv020d_volume);
    uint8_t count_volume = 99;
    while (1)
    {
        if(show_mode == SHOW_MODE_VOLUME)
        {
            // 接受按键值 => 调节音量
            count_volume++;
            if(count_volume >= 100)
            {
                // 循环播放音乐
                Inf_NV020D_send_cmd(0x00);
                count_volume = 0;
            }

            // 接收按键值
            uint8_t key_value = Inf_key_get_value();
            switch (key_value)
            {
            case KEY_UP:
                // 音量+1
                nv020d_volume++;
                if(nv020d_volume > 7)
                {
                    nv020d_volume = 7;
                }
                Inf_NV020D_send_cmd(0xE0 + nv020d_volume);
                break;
            case KEY_DOWN:
                // 音量-1
                nv020d_volume--;
                if(nv020d_volume < 0)
                {
                    nv020d_volume = 0;
                }
                Inf_NV020D_send_cmd(0xE0 + nv020d_volume);
                break;
            case KEY_ALARM_SET:
                // 退出
                Inf_NV020D_send_cmd(0xFE);
                show_mode = SHOW_MODE_NORMAL;
                count_volume = 99;
                break;
            default:
                break;
            }
        }
        vTaskDelay(50);
    }
}
