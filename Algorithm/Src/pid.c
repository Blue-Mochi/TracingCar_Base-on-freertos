
#include "pid.h"

void PID_Clear(PID_t* p)
{
    p->Out = 0;
    p->error0 = 0;
    p->error1 = 0;
    p->Int = 0;
}


//pid的初始化，设置各种参数与限幅
void PID_Init(PID_t* p, float kp, float ki, float kd, float maxInt, float maxOut)
{
    p->kp = kp;
    p->ki = ki;
    p->kd = kd;
    p->Max_Int = maxInt;
    p->Max_Out = maxOut;
}


//进行一次PID计算

//位置式—pid的计算函数
void PID_CalcLoc(PID_t* p, float target, float feedback)
{
    p->error1 = p->error0;              //上次误差
    p->error0 = target - feedback;      //本次误差

    //计算比例
    float p_out = p->kp * p->error0;

    //计算微分
    float d_out = p->kd * (p->error0 - p->error1);

    //计算积分
    p->Int += p->error0;
    //积分限幅
    if (p->Int > p->Max_Int) p->Int = p->Max_Int;
    if (p->Int < -p->Max_Int) p->Int = -p->Max_Int;

    //计算输出
    p->Out = p_out + d_out + p->ki * p->Int;

    //输出限幅
    if (p->Out > p->Max_Out) p->Out = p->Max_Out;
    else if (p->Out < -p->Max_Out) p->Out = -p->Max_Out;

}


