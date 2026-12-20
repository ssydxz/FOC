#ifndef _PID_H_
#define _PID_H_
typedef struct
{
    float Kp;
    float Ki;
    float Kd;
    float Integrator_Limit;
    float Output;
    float Integrator;//积分项
    float Derivative;//微分项
    float T;//调用的周期
    float Error;
    float Value_last;
}PID_t;

void PID_Posi_Init(PID_t *pid,float kp,float ki,float kd,float integrator_limit,float T);
float PID_Posi_Update(PID_t *pid,float input,float target);
void PID_Posi_Clear(PID_t *pid);
#endif
