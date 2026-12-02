#include "Inf_mic.h"

/** @brief 根据当前麦克风状态获取麦克风值
  * @return MIC_ON:麦克风开启，MIC_OFF:麦克风关闭
  * 有人说话为0，没人说话为1
  */
Mic_value Inf_mic_get_value(void)
{
    if (HAL_GPIO_ReadPin(MIC_IN_GPIO_Port, MIC_IN_Pin) == GPIO_PIN_RESET)
    {
        return MIC_ON;
    }
    else
    {
        return MIC_OFF;
    }

}


