#include "formula.h"
#include "math.h"
#include "zf_common_headfile.h"

//3S to 2S Clarke变换
void clarke(Phase3_current_type *v1,Clarke2_type *v2)
{
	v2->alpha = v1->a;
	v2->beta = (v1->a + 2.0f * v1->b)*(0.57735026918963f);       // 1/sqrt(3) = 0.57735026918963
}
//2S to 3S  Clarke逆变换
void iclarke(Clarke2_type *v1,Phase3_current_type *v2)
{
	v2->a = v1->alpha;
	v2->b = 0.5f*(1.7320508075*v1->beta - v1->alpha);
	v2->c = -v2->a - v2->b;
}

//2S to 2R
void park(Clarke2_type *v1,Park2_type *v2,float theta)//基于余弦的Park正变换 theta是弧度制
{
    
	v2->d=v1->alpha*cosf(theta) + v1->beta*sinf(theta);      //得到两相旋转坐标系下d轴电压
	v2->q=v1->beta*cosf(theta) - v1->alpha*sinf(theta);      //得到两相旋转坐标系下q轴电压
}
//2R to 2S
void ipark(Park2_type *v1,Clarke2_type *v2,float theta)//基于余弦的Park反变换
{ 
	v2->alpha=v1->d*cosf(theta)-v1->q*sinf(theta);      //得到静止平面坐标系下d轴电压
	v2->beta=v1->q*cosf(theta)+v1->d*sinf(theta);      //得到静止平面坐标系下q轴电压
}

float Deg_to_Rad(float Deg)
{
	float Rad=Deg/360*2*Pi;
	return Rad;
}
float Rad_to_Deg(float Rad)
{
	float Deg=Rad/2/Pi*360;
	return Deg; 
}



