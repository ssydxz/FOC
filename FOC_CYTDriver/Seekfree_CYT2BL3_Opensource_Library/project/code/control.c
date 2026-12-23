#include "control.h"
#include"mag_encoder.h"
#include"current_process.h"
#include"pid.h"
#include"zf_common_headfile.h"
#include "pwm_output.h"

Motor_Mode_Type Motor_Mode=Angle_Mode;
uint8 is_MotorStart=1;
PID_t ParkD_Pid={0};
/*
以下4行为角度模式的变量 分别为角度环结构体 角速度环 电流环结构体和目标角度
*/
PID_t Angle_Mode_AnglePid={0};
PID_t Angle_Mode_OmegaPid={0};
PID_t Angle_Mode_CurrentPid={0};
float target_angle=0;
/*
以下为速度模式的变量
*/
PID_t Speed_Mode_OmegaPid={0};
PID_t Speed_Mode_CurrentPid={0};
float target_speed=0;

void Control_Init(void)
{
    PID_Posi_Init(&Angle_Mode_AnglePid,60,0,0,1000,Control_T*100);
    PID_Posi_Init(&Angle_Mode_OmegaPid,-0.0005,0,0,0,Control_T*10);
    PID_Posi_Init(&Angle_Mode_CurrentPid,3.2,0.6,0,1,Control_T);
    PID_Posi_Init(&Speed_Mode_OmegaPid,-0.001,-0.0001,0,10000,Control_T);
    PID_Posi_Init(&Speed_Mode_CurrentPid,3.2,0.6,0,1,Control_T);
    PID_Posi_Init(&ParkD_Pid,2,0.1,0,100,Control_T);//0.00001
    Motor_Mode=Closed;
    is_MotorStart=false;
    
}
void Control_Angle(float target_angle)
{
    static float target_omega=0;
    static float target_current=0;
    static uint8 T=0;
    T++;
    if(T==100)
    {
        if(target_angle-Mag_Encoder_Info.theta_deg>180.0f)
        {
            target_angle-=360.0f;
        }
        else if(Mag_Encoder_Info.theta_deg-target_angle>180)
        {
            target_angle+=360.0f;
        }
        target_omega=PID_Posi_Update(&Angle_Mode_AnglePid,Mag_Encoder_Info.theta_deg,target_angle);
        if(target_omega>Protect_Speed)
        {
            target_omega=Protect_Speed;
        }
        else if(target_omega<(-Protect_Speed))
        {
            target_omega=(-Protect_Speed);
        }
        T=0;
    }
    if(T%10==0)
    {
        target_current=PID_Posi_Update(&Angle_Mode_OmegaPid, Mag_Encoder_Info.omega_deg, target_omega);
        if(target_current>Protect_Current)
        {
            target_current=Protect_Current;
        }
        else if(target_current<-Protect_Current)
        {
             target_current=-Protect_Current;
        }
    }
    //target_current=0.5f;//测试点
    PID_Posi_Update(&Angle_Mode_CurrentPid,Park2_Current.q,target_current);//vq
    PID_Posi_Update(&ParkD_Pid,Park2_Current.d,0);
    
}
void Control_Speed(float target_speed)
{
    if(target_speed>Protect_Speed)
    {
        target_speed=Protect_Speed;
    }
    else if(target_speed<(-Protect_Speed))
    {
        target_speed=(-Protect_Speed);
    }
    float target_current=PID_Posi_Update(&Speed_Mode_OmegaPid,Mag_Encoder_Info.omega_deg,target_speed);
    if(target_current>Protect_Current)
    {
        target_current=Protect_Current;
    }
    else if(target_current<-Protect_Current)
    {
         target_current=-Protect_Current;
    }
    PID_Posi_Update(&Speed_Mode_CurrentPid,Park2_Current.q,target_current);
    PID_Posi_Update(&ParkD_Pid,Park2_Current.d,0);
}


void Control_ForceProtect(void)
{
    if(Park2_Current.q>Protect_Current_Force||Park2_Current.q<-Protect_Current_Force||Mag_Encoder_Info.omega_deg>Protect_Speed_Force||Mag_Encoder_Info.omega_deg<-Protect_Speed_Force)
    {
        Motor_Mode=Closed;
        is_MotorStart=false;
    }
}
void Control_Process(void)
{
    Park2_type Park_WillInverse={0};
    Clarke2_type Park_Inversed={0};
    Phase3_current_type Clarke_Inversed={0};
    float voltage_offset=0;
    float duty_a = 0;
    float duty_b = 0;
    float duty_c = 0;
    float voltage_max = 0;
    float voltage_min = 0;
    if(Motor_Mode!=Closed&&is_MotorStart==true)
    {
        if(Motor_Mode==Angle_Mode)
        {
            Control_Angle(target_angle);
            Park_WillInverse.d=ParkD_Pid.Output;
            Park_WillInverse.q=Angle_Mode_CurrentPid.Output;
        }
        if(Motor_Mode==Speed_Mode&&is_MotorStart==true)
        {
            Control_Speed(target_speed);
            Park_WillInverse.d=ParkD_Pid.Output;
            Park_WillInverse.q=Speed_Mode_CurrentPid.Output;
        }
        ipark(&Park_WillInverse,&Park_Inversed,theta_e_rad);
        iclarke(&Park_Inversed, &Clarke_Inversed);

        voltage_max = voltage_min = Clarke_Inversed.a;
        if(Clarke_Inversed.b > voltage_max) voltage_max = Clarke_Inversed.b;
        if(Clarke_Inversed.c > voltage_max) voltage_max = Clarke_Inversed.c;
        if(Clarke_Inversed.b < voltage_min) voltage_min = Clarke_Inversed.b;
        if(Clarke_Inversed.c < voltage_min) voltage_min = Clarke_Inversed.c;

        /* 零序注入后的相电压摆幅 = (max-min)，超过 Vbus 即过调制。
           在电压域按 Vbus/span 等比缩小三相电压，注入后各相必落在 [-Vbus/2, +Vbus/2]。
           分母始终是 span > Vbus > 0，不会除零，也不会出现负占空比。 */
        float voltage_span = voltage_max - voltage_min;
        if(voltage_span > Vbus)
        {
            float scale = Vbus / voltage_span;
            Clarke_Inversed.a *= scale;
            Clarke_Inversed.b *= scale;
            Clarke_Inversed.c *= scale;
            voltage_max *= scale;
            voltage_min *= scale;
        }

        voltage_offset = -0.5f * (voltage_max + voltage_min);
        duty_a = (0.5f + (Clarke_Inversed.a + voltage_offset) / Vbus)*PWM_PRIOD_LOAD;
        duty_b = (0.5f + (Clarke_Inversed.b + voltage_offset) / Vbus)*PWM_PRIOD_LOAD;
        duty_c = (0.5f + (Clarke_Inversed.c + voltage_offset) / Vbus)*PWM_PRIOD_LOAD;

        /* 浮点误差兜底：夹取到 [0, LOAD] 后再写寄存器，防止强转 uint16 溢出 */
        if(duty_a < 0) duty_a = 0;
        else if(duty_a > PWM_PRIOD_LOAD) duty_a = PWM_PRIOD_LOAD;
        if(duty_b < 0) duty_b = 0;
        else if(duty_b > PWM_PRIOD_LOAD) duty_b = PWM_PRIOD_LOAD;
        if(duty_c < 0) duty_c = 0;
        else if(duty_c > PWM_PRIOD_LOAD) duty_c = PWM_PRIOD_LOAD;

        motor_left_duty_set((uint16)duty_a,(uint16)duty_b,(uint16)duty_c);

    }
    else
    {
        motor_left_duty_set(0, 0, 0);
        PID_Posi_Clear(&Angle_Mode_AnglePid);
        PID_Posi_Clear(&Angle_Mode_OmegaPid);
        PID_Posi_Clear(&Angle_Mode_CurrentPid);
        PID_Posi_Clear(&Speed_Mode_OmegaPid);
        PID_Posi_Clear(&Speed_Mode_CurrentPid);
        PID_Posi_Clear(&ParkD_Pid);
//         Motor_Mode=Closed;
//         is_MotorStart=false;
    }
    

}