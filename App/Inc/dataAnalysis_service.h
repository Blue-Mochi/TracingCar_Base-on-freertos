//
// Created by Lenovo on 2026/5/10.
//

#ifndef RCT6_TRACINGCAR_BASE_ON_RTOS_DATAANALYSIS_SERVICE_H
#define RCT6_TRACINGCAR_BASE_ON_RTOS_DATAANALYSIS_SERVICE_H

#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"

typedef struct
{
    int flag;       // 是否识别到线
    int error;      // 位置误差
    int road_type;  // 直道/小弯/大弯
} VisionData_t;

void DataAnalysis_service_Init(void);
QueueHandle_t DataAnalysis_GetQueueHandle(void);
SemaphoreHandle_t DataAnalysis_GetSemaphoreHandle(void);

#endif //RCT6_TRACINGCAR_BASE_ON_RTOS_DATAANALYSIS_SERVICE_H
