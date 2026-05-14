#include "encoder.h"

#include <math.h>

#include "stm32f1xx_hal.h"
#include "tim.h"


#define ENCODER_PPR              13.0f             // 编码器线数（每转脉冲数，PPR）
#define ENCODER_RESOLUTION_MULT  4.0f              // 编码器倍频（1/2/4倍频）
#define MOTOR_GEAR_RATIO         20.409f           // 电机减速比
#define ENCODER_SAMPLE_DT        0.01f             // 采样周期（单位：秒）


// 每输出轴一圈对应的总脉冲数
#define ENCODER_TOTAL_COUNTS_PER_REV \
(ENCODER_PPR * ENCODER_RESOLUTION_MULT * MOTOR_GEAR_RATIO)

/*----------------------私有资源---------------------------------*/
typedef struct
{
    uint16_t lastCount;
    int32_t totalCount;
    int16_t deltaCount;
}Encoder_t;

static Encoder_t g_Encoder_Left = {0};
static Encoder_t g_Encoder_Right = {0};

/*----------------------私有函数声明---------------------------------*/

static void s_Encoder_CalCount(uint16_t curCount, Encoder_t* encoder);

/*----------------------对外接口---------------------------------*/

void Encoder_Init(void)
{
    HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);
    HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
}

void Encoder_Update(void)
{
    uint16_t Left_curCount = __HAL_TIM_GET_COUNTER(&htim3);
    s_Encoder_CalCount(Left_curCount, &g_Encoder_Left);

    uint16_t Right_curCount = __HAL_TIM_GET_COUNTER(&htim4);
    s_Encoder_CalCount(Right_curCount, &g_Encoder_Right);
}

int16_t Encoder_GetDeltaCount(uint8_t n)
{
    int16_t data = 0;
    if (n == 1)   //左编码器
    {
        data = g_Encoder_Left.deltaCount;
        g_Encoder_Left.deltaCount = 0;
    }
    else if (n == 2)
    {
        data = g_Encoder_Right.deltaCount;
        g_Encoder_Right.deltaCount = 0;
    }

    return -data;
}

int32_t Encoder_GetTotalCount(uint8_t n)
{
    int32_t data = 0;
    if (n == 1)   // 左编码器
    {
        data = g_Encoder_Left.totalCount;
    }
    else if (n == 2)
    {
        data = g_Encoder_Right.totalCount;
    }
    return -data;
}

float Encoder_GetSpeed(uint8_t n)
{
    float speed = 0;
    if (n == 1)   // 左电机速度
    {
        speed = (float)-g_Encoder_Left.deltaCount /
        (ENCODER_TOTAL_COUNTS_PER_REV * ENCODER_SAMPLE_DT);
    }
    else if (n == 2)
    {
        speed = (float)-g_Encoder_Right.deltaCount /
        (ENCODER_TOTAL_COUNTS_PER_REV * ENCODER_SAMPLE_DT);
    }

    return speed;
}

/*----------------------私有函数定义---------------------------------*/

static void s_Encoder_CalCount(uint16_t curCount, Encoder_t* encoder)
{
    int16_t dif = (int16_t)(curCount - encoder->lastCount);
    encoder->deltaCount = dif;
    encoder->totalCount += dif;
    encoder->lastCount = curCount;
}
