#ifndef __APP_DATETIME__
#define __APP_DATETIME__

#include "Inf_ds1302z.h"

// 保存所有时间信息的结构体
typedef struct
{
    uint16_t year;
    uint8_t month;
    uint8_t day;
    int8_t hour;
    int8_t min;
    uint8_t sec;
    uint8_t week;
    uint8_t is_pm;
    uint8_t is_12_hour;
}Clock_Data_time_type;

typedef struct
{
    int8_t hour;
    int8_t min;
    uint8_t is_on;
    uint8_t is_done;
}Alarm_Time_Type;

/**
 * @brief 获取时间
 */
void App_dataTime_get(Clock_Data_time_type *data_time);

void App_dataTime_set(Clock_Data_time_type *data_time);

#endif
