#ifndef __INF_MIC_H
#define __INF_MIC_H

#include "gpio.h"

typedef enum
{
    MIC_ON,
    MIC_OFF
}Mic_value;


/** @brief 根据当前麦克风状态获取麦克风值
  * @return MIC_ON:麦克风开启，MIC_OFF:麦克风关闭
  */
Mic_value Inf_mic_get_value(void);


#endif /* __INF_MIC_H */
