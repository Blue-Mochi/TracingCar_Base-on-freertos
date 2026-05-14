//
// Created by Lenovo on 2026/5/10.
//
#include "dataAnalysis_service.h"
#include <stdio.h>

#include "FreeRTOS.h"
#include "my_uart.h"
#include "queue.h"
#include "semphr.h"
#include "trace_service.h"
#include "usart.h"

static uint8_t rx_buf[20] = {0};
static VisionData_t input_data = {0};
static SemaphoreHandle_t g_dataAnalysisSemaphoreBinaryHandle = NULL;
static QueueHandle_t g_traceQueueHandle = NULL;
static QueueHandle_t g_dataAnalysisQueueHandle = NULL;
static TaskHandle_t g_dataAnalysisTaskHandle = NULL;


static void DataAnalysis_Task(void* arguments);


void DataAnalysis_service_Init(void)
{
      HAL_UART_Receive_IT(&huart3, &rx_byte, 1);

      g_dataAnalysisSemaphoreBinaryHandle =  xSemaphoreCreateBinary();
      vQueueAddToRegistry(g_dataAnalysisSemaphoreBinaryHandle, "Analysis_OK Semaphore");

      g_dataAnalysisQueueHandle = xQueueCreate(1, sizeof(rx_buf));
      vQueueAddToRegistry(g_dataAnalysisQueueHandle, "Uart_Data Queue");

      xTaskCreate(DataAnalysis_Task, "DataAnalysis_task", 300, NULL, 2, &g_dataAnalysisTaskHandle);
}

QueueHandle_t DataAnalysis_GetQueueHandle(void)
{
      return g_dataAnalysisQueueHandle;
}

SemaphoreHandle_t DataAnalysis_GetSemaphoreHandle(void)
{
      return g_dataAnalysisSemaphoreBinaryHandle;
}

static void DataAnalysis_Task(void* arguments)
{
      g_traceQueueHandle = Trace_GetQueueHandle();
      while (1)
      {
            if (xSemaphoreTake(g_dataAnalysisSemaphoreBinaryHandle, portMAX_DELAY))
            {
                  if (xQueueReceive(g_dataAnalysisQueueHandle, &rx_buf, 0))
                  {
                        //确保两个个数据都合法
                        if(sscanf((char*)rx_buf, "%d,%d,%d", &input_data.flag, &input_data.error, &input_data.road_type) == 3)
                        {
                              UART_Printf("flag:%d error:%d road_type:%d\r\n",
                                    input_data.flag, input_data.error, input_data.road_type);

                              xQueueOverwrite(g_traceQueueHandle, &input_data);
                        }
                  }
            }
      }
}