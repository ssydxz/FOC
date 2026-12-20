#ifndef _FORMULA_H_
#define _FORMULA_H_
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

void clarke(Phase3_current_type *v1,Clarke2_type *v2);
void iclarke(Clarke2_type *v1,Phase3_current_type *v2);
void park(Clarke2_type *v1,Park2_type *v2,const float theta); 
void ipark(Park2_type *v1,Clarke2_type *v2,const float theta);
float Deg_to_Rad(float Deg);
float Rad_to_Deg(float Rad);

#endif
