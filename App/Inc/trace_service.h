//
// Created by Lenovo on 2026/5/10.
//

#ifndef RCT6_TRACINGCAR_BASE_ON_RTOS_TRACE_SERVICE_H
#define RCT6_TRACINGCAR_BASE_ON_RTOS_TRACE_SERVICE_H
#include "FreeRTOS.h"
#include "queue.h"

void Trace_service_Init(void);
QueueHandle_t Trace_GetQueueHandle(void);
#endif //RCT6_TRACINGCAR_BASE_ON_RTOS_TRACE_SERVICE_H
