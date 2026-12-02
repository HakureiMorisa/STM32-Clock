#ifndef __INF_KEY_H
#define __INF_KEY_H

#include "gpio.h"
#include "com_debug.h"
#include "FreeRTOS.h"
#include "task.h"

typedef enum
{
    KEY_NONE = 0,

    KEY_TIME_SET,      // Short press  1
    KEY_TIME_SET_LONG, // Long press   2

    KEY_UP,   // 上            3
    KEY_DOWN, // 下            4 

    KEY_ALARM_SET,      // 时钟设置短按  5
    KEY_ALARM_SET_LONG, // 时钟设置长按  6

    KEY_ALARM_EN, // 闹钟使能     7
    KEY_ALARM_5,  // 闹钟5        8
} Key_Type_Value;

typedef enum
{
    LED_OFF = 0,
    LED_ON,
} LED_ON_Type_Value;

typedef enum
{
    LIGHT_OFF = 0,
    LIGHT_ON,
} Light_Type_Value;

void Inf_key_Init(void);

/**
 * @brief  获取按键值
 */
Key_Type_Value Inf_key_get_value(void);

/**
 * @brief  获取拨动开关LED状态
 */
LED_ON_Type_Value Inf_get_led_on_value(void);

/**
 * @brief  获取当前是否为常亮
 */
Light_Type_Value Inf_get_light_value(void);

#endif // __INF_KEY_H
