#ifndef _CURRENT_PROCESS_H_
#define _CURRENT_PROCESS_H_
#include"zf_common_headfile.h"
#include "formula.h"
#define ADC_PHASE_A        ADC2_CH00_P18_0  //A相的ADC通道
#define ADC_PHASE_C        ADC1_CH05_P12_1  //C相的ADC通道
#define VOLTAGE_MAX        3.3f    //最高电压3.3v
#define RATIO_VtoA         5.0f    //1v=5A   采样电阻2mΩ  放大器固定增益100
#define Direction          -1.0f
#define Motor_PolePairs     7.0f*Direction


void Current_Init(void);
void Current_Get(void);
void Current_Process(void);

extern uint16 offset_a;
extern uint16 offset_c;
extern Phase3_current_type Phase3_Current;
extern Clarke2_type Clarke2_Current;
extern Park2_type Park2_Current;
#endif
