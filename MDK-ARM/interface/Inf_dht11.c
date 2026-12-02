#include "Inf_dht11.h"

uint8_t data[5] = {0};

/**
 * @brief DHT11模块上电后延迟1s
 */
void Inf_dht11_init(void)
{
    //健壮性冗余 确保DHT11高电平
    DHT11_DATA_H;

    //上电后延迟1s => 使用2s 更稳定
    vTaskDelay(2000);//使用freeRTOS的延时必须在启动freeRTOS后
}


/**
 * @brief 获取DHT11模块数据,仅保留整数部分即可,温度要确定正负
 * @param temperature 温度
 * @param humidity 湿度
 */
void Inf_dht11_get_data(int8_t *temperature,int8_t *humidity)
{

    int8_t temp = 0;
    int8_t hum = 0;

    // 1.发送起始信号 拉低引脚20ms
    DHT11_DATA_L;
    vTaskDelay(20);
    DHT11_DATA_H;

    // 以下温度读取代码 不能被打断 必须保证连续使用
    // 添加临界区 => 临界区中的代码一定是连续执行的 代码原子性
    taskENTER_CRITICAL();

    // 2.接收返回的响应信号
    uint32_t count_max = 0xffffff;

    while(DHT11_DATA_Read == GPIO_PIN_SET && count_max--)
    {/* 等待信号拉低 */}

    while(DHT11_DATA_Read == GPIO_PIN_RESET && count_max--)
    {/* 等待信号拉低 大约83us */}

    while(DHT11_DATA_Read == GPIO_PIN_SET && count_max--)
    {/* 等待信号拉高 大约87us */}

    if(count_max == 0)
    {/* 接收数据超时 */
        debug_printf("DHT11 响应超时");
        return;
    }

    // 4.接收数据 数据格式 5个字节 高位在前
    for(uint8_t i = 0; i < 5; i++)
    {
        data[i] = 0;
        for(uint8_t j = 0; j < 8; j++)
        { 
            //等待拉高读取数据
            while(DHT11_DATA_Read == GPIO_PIN_RESET)
            {
                //等待变高电平
            }
            Inf_Delay_us(40);
            if(DHT11_DATA_Read == GPIO_PIN_SET)
            {
                // 如果读到高电平 => 数据为1 
                data[i] |= (1 << (7 - j));
                // 等待拉低 进入下一轮读数
                while(DHT11_DATA_Read == GPIO_PIN_SET)
                { 
                    //等待变低电平
                }
            }
            else
            {
                // 不用写 => 因为data[i]已经是0了
                // 如果读到低电平 => 数据为0
            }

        }
    }

    // 5.校验数据   湿度整数  湿度小数   温度整数   温度小数  
    uint32_t sum = data[0] + data[1] + data[2] + data[3];
    if((uint8_t)sum == data[4])
    {
        // 通过校验可以赋值
        hum = data[0];

        // 赋值温度整数部分
        temp = data[2];

        // 判断正负
        if(data[3] & 0x80)
        {
            //温度为负
            temp = -temp; 
        }

        // 赋值返回
        *humidity = hum;
        *temperature = temp;

    }
    else
    {
        // 校验未通过
        debug_printf("DHT11 校验数据错误");
    }
    taskEXIT_CRITICAL();
}
