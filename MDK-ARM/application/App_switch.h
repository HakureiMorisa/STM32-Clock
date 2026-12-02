#ifndef __APP_SWITCH_H
#define __APP_SWITCH_H

#include "Inf_key.h"
#include "Inf_led.h"
#include "Inf_mic.h"
#include "App_show.h"

/**
 * @brief  处理开关的按键事件
 */
void App_switch_key_process(void);

/**
 * @brief  处理开关的拨动事件
 */
void App_switch_rotary_process(void);

/**
 * @brief  处理时间设置模式下的按键事件
 */
void App_switch_time_set_process(void);

/**
 * @brief  处理闹钟设置模式下的按键事件
 */
void App_switch_alarm_set_process(void);

#endif
