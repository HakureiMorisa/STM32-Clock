#ifndef __INF_TOUCH_H
#define __INF_TOUCH_H

#include "gpio.h"

typedef enum
{
    TOUCH,
    NO_TOUCH,
}Touch_Value;



Touch_Value Inf_touch_get_value(void);

#endif /* __INF_TOUCH_H */

