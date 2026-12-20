#include "filter.h"
#include"zf_common_headfile.h"

float Filter_FirstOrder_LowPass(float Value_Last,float Value_New,float alpha,uint8 *is_inited)
{

    
    if(!(*is_inited))
    {
        Value_Last=Value_New;
        *is_inited=1;
    }
    
    if(alpha>=1||alpha<0)
    {
        return Value_New;//直接不滤波

    }
    else
    {
        return Value_Last*(1-alpha)+Value_New*alpha;
        
    }
}

float Filter_Slide(uint8 window_size,float value_input,slide_filter_t *slide_filter)
{
    for(uint8 i=0;i<slide_filter->index;i++)
    {
        slide_filter->value[i]=slide_filter->value[i+1];
    }
    slide_filter->value[slide_filter->index]=value_input;
    float sum=0;
    for(uint8 i=0;i<=slide_filter->index;i++)
    {
        sum+=slide_filter->value[i];
    }
    if(slide_filter->index<window_size-1)
    {
        slide_filter->index++;
    }
    return (sum/(slide_filter->index+1));
    
}
