#include "pid.h"
#include "zf_common_headfile.h"

void PID_Posi_Init(PID_t *pid,float kp,float ki,float kd,float integrator_limit,float T)//T单位为s
{
    *pid=(PID_t){0};
    pid->Kp=kp;
    pid->Ki=ki;
    pid->Kd=kd;
    pid->Integrator_Limit = integrator_limit;
    pid->T=T;
}

float PID_Posi_Update(PID_t *pid,float input,float target)
{
    pid->Error=target-input;
    pid->Integrator+=pid->Error*pid->T;
    if(pid->Integrator>pid->Integrator_Limit)
    {
        pid->Integrator=pid->Integrator_Limit;
    }
    if(pid->Integrator<-(pid->Integrator_Limit))
    {
        pid->Integrator=-pid->Integrator_Limit;
    }
    pid->Derivative=(pid->Error-pid->Value_last)/pid->T;
    pid->Output=pid->Kp*pid->Error+pid->Ki*pid->Integrator+pid->Kd*pid->Derivative;
    pid->Value_last=pid->Error;
    return pid->Output;
}
void PID_Posi_Clear(PID_t *pid)
{
    pid->Derivative=0;
    pid->Error=0;
    pid->Integrator=0;
    pid->Output=0;
    pid->Value_last=0;
}
