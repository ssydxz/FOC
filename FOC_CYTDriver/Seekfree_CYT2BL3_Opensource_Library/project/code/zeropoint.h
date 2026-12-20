#ifndef _ZEROPOINT_H_
#define _ZEROPOINT_H_
#include "zf_common_headfile.h"
typedef enum
{
    None,
    LowCurrent_Waiting,
    Align,
    GoForward_Test,
    ScanSettle,
    GoBack_Test,
    GoBackSettle
} ZeroPoint_ProcessEnum;

/*
 * fail_reason 失败原因序号对照表
 * 0  无故障 / 校准成功 / 未启动
 * 1  过流：Clarke2_Current 幅值超过 0.60 A
 * 2  方向错误：scan_delta < -0.35 rad
 * 3  扫描位移异常：scan_delta 不在 [0.35, 1.05] rad
 * 4  扫描稳定超时：ScanSettle 2 s 内未稳定
 * 5  回零超差：|back_error| > 0.10 rad
 * 6  回零稳定超时：GoBackSettle 2 s 内未稳定
 * 7  对齐超时：Align 总时间超过 5 s 未稳定
 * 8  低电流等待超时：等待阶段超过 3 s
 */
void ZeroPoint_Init(void);
extern uint8 fail_reason;

extern ZeroPoint_ProcessEnum ZeroPoint_Process;
extern float Angle_Offset;
extern uint8 inited_succeed_flag;
#endif
