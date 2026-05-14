//
// Created by Lenovo on 2025/12/10.
//

#ifndef PID1210_PID_H
#define PID1210_PID_H



//位置型的PID实现
typedef struct
{
    float kp;     //比例系数
    float ki;     //积分系数
    float kd;     //微分系数

    float error0;     //本次的误差
    float error1;     //上一次的误差


    float Int;           //积分
    float Max_Int;       //积分限幅

    float Out;         //输出量
    float Max_Out;     //输出幅限幅

}PID_t;

void PID_Clear(PID_t* p);
void PID_Init(PID_t* p, float kp, float ki, float kd, float maxInt, float maxOut);

void PID_CalcLoc(PID_t* p, float target, float feedback);


#endif //PID1210_PID_H