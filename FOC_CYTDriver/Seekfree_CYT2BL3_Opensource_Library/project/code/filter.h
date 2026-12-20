#ifndef _FILTER_H_
#define _FILTER_H_
#include"zf_common_headfile.h"
typedef struct
{
    uint8 index;
    float value[10];//最高窗口10
    //uint8 window_size;
}slide_filter_t;
/*
调用时在调用处static uint8 is_inited
*/
float Filter_FirstOrder_LowPass(float Value_Last,float Value_New,float alpha,uint8 *is_inited);
float Filter_Slide(uint8 window_size,float value_input,slide_filter_t *slide_filter);
#endif
