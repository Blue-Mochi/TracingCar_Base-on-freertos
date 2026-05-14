#include "motor.h"
#include <stdlib.h>
#include "main.h"
#include "stm32f1xx_hal.h"
#include "tim.h"

/*----------------------对外接口---------------------------------*/

/**
 * @brief  电机驱动初始化函数
 * @retval void
 * @note   启动定时器PWM输出，左电机使用TIM2_CH1，右电机使用TIM2_CH2
 */
void Motor_Init(void)
{
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
}


/**
 * @brief     电机PWM驱动设置函数
 * @param n   电机编号(1: 左电机，2: 右电机)
 * @param pwm PWM值，正负决定方向
 *            范围: [-ARR, ARR]，ARR = 999
 * @note      左右电机接线方向相反，前进时一正一负
 */
void Motor_SetPWM(uint8_t n, int pwm)
{
    if (n == 1)  // 左电机
    {
        if (pwm > 0)
        {
            HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, 0);   // 正转
            HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, 1);
        }
        else
        {
            HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, 1);  // 反转
            HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, 0);
        }
        pwm = abs(pwm);                                             // 确保写入的CCR是正值
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pwm);
    }
    else if (n == 2)
    {
        // ==== 右电机方向与左电机相反，保证前进一致 ===
        if (pwm > 0)
        {
            HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, 1);
            HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, 0);
        }
        else
        {
            HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, 0);
            HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, 1);
        }
        pwm = abs(pwm);
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, pwm);
    }
}

