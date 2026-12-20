#include "uart_data.h"
#include "zf_common_headfile.h"
Mag_Encoder_Info_type Mag_Encoder_Info={0};
Phase3_current_type Phase3_Current={0};
Clarke2_type Clarke2_Current={0};
Park2_type Park2_Current={0};
uint16 offset_a=0;
uint16 offset_c=0;
/*
指令发送
*/
uint8 Motor_Mode=0;
uint8 is_MotorStart=0;
float target_angle=0;
float target_speed=0;
/*
指令发送后对方回馈,否则无法获悉对方是否收到且对方是否更改数量
*/
uint8 Motor_Mode_received=0;
uint8 is_MotorStart_received=0;
float target_angle_received=0;
float target_speed_received=0;

uint8 fail_reason=0;

