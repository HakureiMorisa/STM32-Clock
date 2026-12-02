#include "APP_dataTime.h"

/**
 * @brief 获取时间
 */
void App_dataTime_get(Clock_Data_time_type *data_time)
{
    // 1.获取年份
    uint8_t year_data = Inf_DS1302Z_Read_Btye(DS1302Z_YEAR_REG);
    // 只包含年份后两位
    data_time->year = (year_data >> 4) * 10 + (year_data & 0x0F) + 2000;

    // 2.获取月份
    uint8_t month_data = Inf_DS1302Z_Read_Btye(DS1302Z_MONTH_REG);
    data_time->month = (month_data >> 4) * 10 + (month_data & 0x0F);

    // 3.获取日
    uint8_t day_data = Inf_DS1302Z_Read_Btye(DS1302Z_DAY_REG);
    data_time->day = (day_data >> 4) * 10 + (day_data & 0x0F);

    // 4.获取星期
    uint8_t week_data = Inf_DS1302Z_Read_Btye(DS1302Z_WEEK_REG);
    data_time->week = week_data & 0x0f;

    // 5.获取小时
    uint8_t hour_data = Inf_DS1302Z_Read_Btye(DS1302Z_HOUR_REG);
    if (hour_data & 0x80)
    {
        // 12小时制
        data_time->is_12_hour = 1;
        if (hour_data & 0x20)
        {
            data_time->is_pm = 1;
        }
        else
        {
            data_time->is_pm = 0;
        }

        if (hour_data & 0x10)
        {
            data_time->hour = 10 + (hour_data & 0x0F);
        }
        else
        {
            data_time->hour = hour_data & 0x0F;
        }
    }
    else
    {
        // 24小时制
        data_time->is_12_hour = 0;
        if (hour_data & 0x20)
        {
            // 20小时位
            data_time->hour = 20 + (hour_data & 0x0F);
        }
        else if (hour_data & 0x10)
        {
            // 10小时位
            data_time->hour = 10 + (hour_data & 0x0F);
        }
        else
        {
            // 小时个位
            data_time->hour = hour_data & 0x0F;
        }
    }

    // 统一使用24h制保存日期
    if(data_time->is_12_hour == 1)
    {
        if(data_time->is_pm == 1)
        {
            data_time->hour += 12;
        }
        data_time->is_12_hour = 0;
    }


    // 6.获取分钟
    uint8_t min_data = Inf_DS1302Z_Read_Btye(DS1302Z_MINUTE_REG);
    data_time->min = (min_data >> 4) * 10 + (min_data & 0x0F);
}

/**
 * @brief 设置所有时间
 */
void App_dataTime_set(Clock_Data_time_type *data_time)
{
    // 0.将写保护寄存器置为0
    Inf_DS1032Z_Write_Byte(DS1302Z_CONTROL_REG, 0x00);
    // 1.设置年份
    uint8_t year_shi = (data_time->year % 100) / 10;
    uint8_t year_ge = data_time->year % 10;
    Inf_DS1032Z_Write_Byte(DS1302Z_YEAR_REG, (year_shi << 4) | year_ge);

    // 2.设置月份
    uint8_t month_shi = data_time->month / 10;
    uint8_t month_ge = data_time->month % 10;
    Inf_DS1032Z_Write_Byte(DS1302Z_MONTH_REG, ((month_shi & 0x01) << 4) | month_ge);

    // 3.设置日
    uint8_t day_shi = data_time->day / 10;
    uint8_t day_ge = data_time->day % 10;
    Inf_DS1032Z_Write_Byte(DS1302Z_DAY_REG, ((day_shi & 0x03) << 4) | day_ge);

    // 4.设置时 => 时间设置都是24小时制
    if (data_time->hour > 12)
    {
        // 下午时间
        uint8_t hour_shi = (data_time->hour - 12) / 10;
        uint8_t hour_ge = (data_time->hour - 12) % 10;
        Inf_DS1032Z_Write_Byte(DS1302Z_HOUR_REG, (0x80 | 0x20) | hour_shi << 4 | (hour_ge % 10));
    }
    else
    {
        // 上午时间
        uint8_t hour_shi = data_time->hour / 10;
        uint8_t hour_ge = data_time->hour % 10;
        Inf_DS1032Z_Write_Byte(DS1302Z_HOUR_REG, hour_shi << 4 | (hour_ge % 10));
    }

    // 5.设置分
    uint8_t min_shi = data_time->min / 10;
    uint8_t min_ge = data_time->min % 10;
    Inf_DS1032Z_Write_Byte(DS1302Z_MINUTE_REG, (min_shi & 0x07) << 4 | (min_ge % 10));

    // 6.设置秒 => 秒数清零
    Inf_DS1032Z_Write_Byte(DS1302Z_SECONDE_REG, 0x00);

    // 7.设置星期 => 蔡勒公式
    uint16_t y = data_time->year;
    uint8_t c = y / 100;
    uint8_t m = data_time->month;
    if(m == 1 || m == 2)
    {
        y--;
        m += 12;
    }
    int16_t w = y + y / 4 - c / 4 - 2 * c + 26 * (m + 1) / 10 + data_time->day - 1;
    while(w < 0)
    {
        w += 7;
    }
    w %= 7;
    if(w == 0)
    {
        w = 7;
    }
    Inf_DS1032Z_Write_Byte(DS1302Z_WEEK_REG, w);
}
