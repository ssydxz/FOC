#ifndef _CONTROL_H_
#define _CONTROL_H_
#include"zf_common_headfile.h"
#define  Control_T                         0.00005f
/*
以下为限幅
*/
#define Protect_Current 1.0f
#define Protect_Speed   4000.0f
/*
以下为强制保护
*/
#define Protect_Current_Force 2.0f
#define Protect_Speed_Force   8000.0f
#define Vbus                  12.0f
typedef enum
{
    Closed,
    Angle_Mode,
    Speed_Mode
}Motor_Mode_Type;

void Control_Init(void);
void Control_Angle(float target_angle);
void Control_Speed(float target_speed);
void Control_ForceProtect(void);
void Control_Process(void);

extern Motor_Mode_Type Motor_Mode;
extern uint8 is_MotorStart;
extern float target_angle;
extern float target_speed;
#endif
