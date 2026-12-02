#include "Inf_key.h"

void Inf_key_Init(void)
{
    MX_GPIO_Init();
}


/**
 * @brief  获取按键按 press 状态
 */
uint8_t Inf_key_get_press(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
     //1.确认按键是否按下
    if(HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_RESET)
    {
        // 1.1 按键按下 => 等待抬起 => 物理按键需要延时消抖
        vTaskDelay(10);
        if(HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_RESET)
        {
            // 1.2 消抖完成按键确实按下 => 等待抬起
            while(HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_RESET)
            {
                vTaskDelay(1);
            }
            // 1.3 按键抬起 => 返回按键值
            return 1;
         
        }
    }

    return 0;
}


/**
 * @brief  获取按键值
 */
Key_Type_Value Inf_key_get_value(void)
{
    //确认短按逻辑  按键值默认1 按下后为0
    //1.确认按键是否按下
   if(Inf_key_get_press(UP_GPIO_Port, UP_Pin) == 1)
   {
       return KEY_UP;
   }
   else if(Inf_key_get_press(DOWN_GPIO_Port, DOWN_Pin) == 1)
    {
         return KEY_DOWN;
    }
    else if(Inf_key_get_press(ALARM_EN_GPIO_Port, ALARM_EN_Pin) == 1)
    {
         return KEY_ALARM_EN;
    }
    else if(Inf_key_get_press(ALARM_5_GPIO_Port, ALARM_5_Pin) == 1)
    {
         return KEY_ALARM_5;
    }


    //确认长按逻辑 时间设置按键
    if(HAL_GPIO_ReadPin(TIME_SET_GPIO_Port, TIME_SET_Pin) == GPIO_PIN_RESET)
    {
        //1.1 按键按下 => 等待抬起 => 物理按键需要延时消抖
        vTaskDelay(10);
        if(HAL_GPIO_ReadPin(TIME_SET_GPIO_Port, TIME_SET_Pin) == GPIO_PIN_RESET)
        {
            //1.2 消抖完成按键确实按下 => 计时
            TickType_t start_tick = xTaskGetTickCount();//获取当前tick数

            //1.3 等待抬起
            while(HAL_GPIO_ReadPin(TIME_SET_GPIO_Port, TIME_SET_Pin) == GPIO_PIN_RESET)
            {
                vTaskDelay(1);
            }

            //1.4 按键抬起 => 计算按下时间
            TickType_t end_tick = xTaskGetTickCount();//获取当前tick数

            //1.5 计算按下时间
            if((end_tick - start_tick) >= 3000)
            {
                //长按
                return KEY_TIME_SET_LONG;
            }
            else
            {
                //短按
                return KEY_TIME_SET;
            }
        }
    }

    //确认长按逻辑 闹钟设置按键
    if(HAL_GPIO_ReadPin(ALARM_SET_GPIO_Port, ALARM_SET_Pin) == GPIO_PIN_RESET)
    {
        //1.1 按键按下 => 等待抬起 => 物理按键需要延时消抖
        vTaskDelay(10);
        if(HAL_GPIO_ReadPin(ALARM_SET_GPIO_Port, ALARM_SET_Pin) == GPIO_PIN_RESET)
        {
            //1.2 消抖完成按键确实按下 => 计时
            TickType_t start_tick = xTaskGetTickCount();//获取当前tick数

            //1.3 等待抬起
            while(HAL_GPIO_ReadPin(ALARM_SET_GPIO_Port, ALARM_SET_Pin) == GPIO_PIN_RESET)
            {
                vTaskDelay(1);
            }

            //1.4 按键抬起 => 计算按下时间
            TickType_t end_tick = xTaskGetTickCount();//获取当前tick数

            //1.5 计算按下时间
            if((end_tick - start_tick) >= 3000)
            {
                //长按
                return KEY_ALARM_SET_LONG;
            }
            else
            {
                //短按
                return KEY_ALARM_SET;
            }
        }
    }

    //最后返回的按键值为无效
    return KEY_NONE;
}


/**
 * @brief  获取拨动开关LED状态
 */
LED_ON_Type_Value Inf_get_led_on_value(void)
{
    if(HAL_GPIO_ReadPin(LED_ON_GPIO_Port, LED_ON_Pin) == GPIO_PIN_SET)
    {
        return LED_OFF;
    }
    return LED_ON;

}

/**
 * @brief  获取当前是否为常亮
 */
Light_Type_Value Inf_get_light_value(void)
{
    if(HAL_GPIO_ReadPin(LIGHT_GPIO_Port, LIGHT_Pin) == GPIO_PIN_SET)
    {
        return LIGHT_ON;
    }
    return LIGHT_OFF;
}


