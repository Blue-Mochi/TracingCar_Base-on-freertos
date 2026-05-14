//
// Created by Lenovo on 2026/5/10.
//
#include "trace_service.h"
#include "dataAnalysis_service.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "pid.h"
#include "motor.h"


#define TARGET_DIF_VALUE 0                        //目标偏移量
#define STRAIGHT_BASE_PWM 530                     //直线基础pwm
#define SMALL_CURVE_BASE_PWM 400                  //小弯道基础pwm
#define BIG_CURVE_BASE_PWM 270                    //大弯道基础pwm
#define LOSE_BASE_PWM_1 150                       //丢线1基础pwm
#define LOSE_BASE_PWM_2 100                       //丢线2基础pwm


static PID_t track_pid = {0};   //循迹环Pid
static int base_pwm = 0;        //当前的左右电机基础pwm
static int last_dir = 0;        //最后一次检测到线的方向,在右侧为1，在左侧为-1
static QueueHandle_t g_traceQueueHandle = NULL;
static TaskHandle_t g_traceTaskHandle = NULL;


static void Trace_Task(void* arguments);
static void LimitPwm(int* pwm, int min, int max);


void Trace_service_Init(void)
{
    g_traceQueueHandle = xQueueCreate(1, sizeof(VisionData_t));

    xTaskCreate(Trace_Task, "Trace_Task", 500, NULL, 3, &g_traceTaskHandle);
}

QueueHandle_t Trace_GetQueueHandle(void)
{
    return g_traceQueueHandle;
}


static void Trace_Task(void* arguments)
{
    Motor_Init();
    PID_Init(&track_pid, 0.6f, 0, 1.4f, 0, 250);

    VisionData_t cur_data = {0};
    uint32_t lose_count = 0;
    TickType_t lastWakeTime = xTaskGetTickCount();
    while (1)
    {
        if (xQueueReceive(g_traceQueueHandle, &cur_data, 0))
        {
            if (cur_data.flag == 1)
            {
                lose_count = 0;
                if (cur_data.road_type == 1)
                {
                    track_pid.kp = 0.7f;
                    track_pid.kd = 4.5f;
                    PID_CalcLoc(&track_pid, TARGET_DIF_VALUE, (float)cur_data.error);
                    base_pwm = STRAIGHT_BASE_PWM;
                }
                else if (cur_data.road_type == 2)
                {
                    track_pid.kp = 2.0f;
                    track_pid.kd = 5.0f;
                    PID_CalcLoc(&track_pid, TARGET_DIF_VALUE, (float)cur_data.error);
                    base_pwm = SMALL_CURVE_BASE_PWM;
                }
                else if (cur_data.road_type == 3)
                {
                    track_pid.kp = 3.0f;
                    track_pid.kd = 6.0f;
                    PID_CalcLoc(&track_pid, TARGET_DIF_VALUE, (float)cur_data.error);
                    base_pwm = BIG_CURVE_BASE_PWM;
                }
                last_dir = (track_pid.Out >= 0) ? 1 : -1;
            }
            //==丢线处理==
            else
            {
                lose_count++;
                if (lose_count <= 10)                           //处理100ms内的丢线情况 10*10 = 100ms
                {
                    base_pwm = LOSE_BASE_PWM_1;                           //降速限幅
                    if (track_pid.Out >= 120) track_pid.Out = 120;
                    if (track_pid.Out <= -120) track_pid.Out = -120;

                }
                else if (lose_count <= 30 && lose_count > 10)    //300ms丢线
                {
                    track_pid.Out = (float)last_dir * 30;          //开始向最后一次的固定方向搜索
                    base_pwm = LOSE_BASE_PWM_2;
                }
                else
                {
                    base_pwm = 0;
                    track_pid.Out = 0;
                }
            }

            //==pid极性==
            int left_pwm = base_pwm - (int)track_pid.Out;
            int right_pwm = base_pwm + (int)track_pid.Out;

            //==pwm限幅==
            LimitPwm(&left_pwm, -1000, 1000);
            LimitPwm(&right_pwm, -1000, 1000);

            //==pwm设置==
            Motor_SetPWM(1, left_pwm);
            Motor_SetPWM(2, right_pwm);
        }

        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(10));      //每10ms运行一次
    }

}

static void LimitPwm(int* pwm, int min, int max)
{
    if (*pwm < min) {*pwm = min;}
    else if (*pwm > max) {*pwm = max;}
}