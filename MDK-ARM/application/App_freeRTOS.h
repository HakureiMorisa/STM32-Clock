#ifndef __APP_FREERTOS_H
#define __APP_FREERTOS_H

#include "FreeRTOS.h"
#include "task.h"
#include "com_debug.h"
#include "Inf_key.h"
#include "Inf_touch.h"
#include "Inf_mic.h"
#include "Inf_dht11.h"
#include "Inf_NV020D.h"

#include "APP_dataTime.h"
#include "APP_show.h"
#include "APP_switch.h"

void App_freeRTOS_start(void);

#endif /* __APP_FREERTOS_H */
