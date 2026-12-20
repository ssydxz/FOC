#include "mag_encoder.h"
#include"zf_common_headfile.h"
#include"formula.h"
#include"uart_withmain.h"
#include "filter.h"
#include "current_process.h"
#include "zeropoint.h"
float theta_e_rad=0;
Mag_Encoder_Info_type Mag_Encoder_Info={0};
void Mag_Encoder_InfoGet(void)
{
    static float theta_deg_last=0;
    static float omega_deg_last=0;
    static uint8 is_inited_theta=0;
    static uint8 is_inited_omega=0;
    static slide_filter_t slide_filter_omega={0};
    
    theta_deg_last=Mag_Encoder_Info.theta_deg;//记录上次的数值
    omega_deg_last=Mag_Encoder_Info.omega_deg;


    menc15a_get_absolute_data(menc15a_2_module); //获取本次的数值
    //menc15a_get_speed_data(1);
    Mag_Encoder_Info.theta_deg=menc15a_absolute_data[menc15a_2_module]*360.0f/32768.0f;
    if(!is_inited_theta)
    {
        theta_deg_last=Mag_Encoder_Info.theta_deg;
        is_inited_theta=1;
    }
    if(theta_deg_last-Mag_Encoder_Info.theta_deg>180.0f||theta_deg_last-Mag_Encoder_Info.theta_deg<-180.0f)
    {
        if(Mag_Encoder_Info.theta_deg<theta_deg_last)
        {
            Mag_Encoder_Info.omega_deg=(Mag_Encoder_Info.theta_deg-theta_deg_last+360.0f)/Encoder_Get_T;
        }
        else
        {
            Mag_Encoder_Info.omega_deg=(Mag_Encoder_Info.theta_deg-360.0f-theta_deg_last)/Encoder_Get_T;
        }
    }
    else
    {
        Mag_Encoder_Info.omega_deg=(Mag_Encoder_Info.theta_deg-theta_deg_last)/Encoder_Get_T;
    }
    //以下为滤波
    
    Mag_Encoder_Info.omega_deg=Filter_FirstOrder_LowPass(omega_deg_last,Mag_Encoder_Info.omega_deg,0.2,&is_inited_omega);
    //以下deg 转rad
    Mag_Encoder_Info.theta_rad=Deg_to_Rad(Mag_Encoder_Info.theta_deg);
    Mag_Encoder_Info.omega_rad=Deg_to_Rad(Mag_Encoder_Info.omega_deg);
    float theta_mid=Mag_Encoder_Info.theta_rad-Angle_Offset;
    if(theta_mid<0.0f)
    {
        theta_mid+=Pi*2.0;
    }
    if(theta_mid>2.0f*Pi)
    {
        theta_mid-=Pi*2.0;
    }
    theta_e_rad=Motor_PolePairs*theta_mid;//电角度
    
    
}

void Mag_Encoder_Init(void)
{
    menc15a_init();
}