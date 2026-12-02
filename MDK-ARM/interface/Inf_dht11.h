#ifndef INF_DHT11_H
#define INF_DHT11_H

#include "gpio.h"
#include "freeRTOS.h"
#include "task.h"
#include "Inf_DS1302Z.h"
#include "com_debug.h"

#define DHT11_DATA_H HAL_GPIO_WritePin(DHT11_DATA_GPIO_Port, DHT11_DATA_Pin, GPIO_PIN_SET)
#define DHT11_DATA_L HAL_GPIO_WritePin(DHT11_DATA_GPIO_Port, DHT11_DATA_Pin, GPIO_PIN_RESET)

#define DHT11_DATA_Read HAL_GPIO_ReadPin(DHT11_DATA_GPIO_Port, DHT11_DATA_Pin)

/**
 * @brief DHT11模块上电后延迟1s
 */
void Inf_dht11_init(void);


/**
 * @brief 获取DHT11模块数据,仅保留整数部分即可,温度要确定正负
 * @param temperature 温度
 * @param humidity 湿度
 */
void Inf_dht11_get_data(int8_t *temperature,int8_t *humidity);

#endif
