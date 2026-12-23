#ifndef _UART_DATA_H_
#define _UART_DATA_H_
#include "zf_common_headfile.h"
typedef struct
{
    float theta_deg;
    float theta_rad;
    float omega_deg;
    float omega_rad;
}Mag_Encoder_Info_type;
typedef struct//三相电流
{
    float a;
    float b;
    float c;
}Phase3_current_type;
typedef struct
{
    float alpha;
    float beta;
}Clarke2_type;
typedef struct
{
    float d;
    float q;
}Park2_type;



extern Mag_Encoder_Info_type Mag_Encoder_Info;
extern Phase3_current_type Phase3_Current;
extern Clarke2_type Clarke2_Current;
extern Park2_type Park2_Current;
extern uint16 offset_a;
extern uint16 offset_c;
extern uint8 Motor_Mode;
extern uint8 is_MotorStart;
extern float target_angle;
extern float target_speed;
extern uint8 Motor_Mode_received;
extern uint8 is_MotorStart_received;
extern float target_angle_received;
extern float target_speed_received;
extern uint8 fail_reason;
#endif
