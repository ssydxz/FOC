#ifndef _MAG_ENCODER_H_
#define _MAG_ENCODER_H_

#define Encoder_Get_T    0.001f //周期 s 1ms
typedef struct
{
    float theta_deg;
    float theta_rad;
    float omega_deg;
    float omega_rad;
}Mag_Encoder_Info_type;

void Mag_Encoder_InfoGet(void);
void Mag_Encoder_Init(void);

extern Mag_Encoder_Info_type Mag_Encoder_Info;
extern float theta_e_rad;
#endif
