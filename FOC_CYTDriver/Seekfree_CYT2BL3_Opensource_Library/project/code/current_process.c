#include "current_process.h"
#include "zf_common_headfile.h"
#include "formula.h"
#include "mag_encoder.h"
uint16 offset_a=0;
uint16 offset_c=0;

Phase3_current_type Phase3_Current={0};
Clarke2_type Clarke2_Current={0};
Park2_type Park2_Current={0};

void Current_Init(void)
{
    adc_init(ADC_PHASE_A,ADC_12BIT);
    adc_init(ADC_PHASE_C,ADC_12BIT);
    offset_a=adc_mean_filter_convert(ADC_PHASE_A,100);
    offset_c=adc_mean_filter_convert(ADC_PHASE_C,100);
}

void Current_Get(void)
{
    uint16 Voltage_A_Uint=adc_convert(ADC_PHASE_A);
    uint16 Voltage_C_Uint=adc_convert(ADC_PHASE_C);
    float Voltage_A=(Voltage_A_Uint-offset_a)/4096.0f*VOLTAGE_MAX;
    float Voltage_C=(Voltage_C_Uint-offset_c)/4096.0f*VOLTAGE_MAX;
    Phase3_Current.a=Voltage_A*RATIO_VtoA;
    Phase3_Current.c=Voltage_C*RATIO_VtoA;
    Phase3_Current.b=-(Phase3_Current.a+Phase3_Current.c);
}
void Current_Process(void)
{
    
    Current_Get();
    clarke(&Phase3_Current,&Clarke2_Current);
    park(&Clarke2_Current,&Park2_Current,theta_e_rad);
    
    
}