#ifndef ROTARY_ENCODER_H
#define ROTARY_ENCODER_H

#include "zf_common_typedef.h"

/* 按键时间参数，单位为扫描函数的调用周期数。 */
#define ROTARY_KEY_DEBOUNCE_TICKS     (1U)
#define ROTARY_KEY_LONG_TICKS         (40U)
#define ROTARY_KEY_DOUBLE_TICKS       (10U)

/* 完整正交周期计一格。当前菜单负增量向下，故顺时针输出 -1；改符号可翻转。 */
#define ROTARY_ENCODER_POLARITY       (-1)

typedef enum
{
    ROTARY_KEY_NONE = 0,
    ROTARY_KEY_CLICK,
    ROTARY_KEY_LONG_PRESS,
    ROTARY_KEY_DOUBLE_CLICK
} rotary_key_event_t;

/* 仅限 CPU0 使用，在启动周期中断前初始化一次。
 * 使用 P20.3、P20.0，以及低电平按下的按键 P21.5，不占用 GPT12 T6。
 * PhaseScan 每250微秒调用，Scan 每20毫秒调用；均在CPU0中断内执行。
 */
/* 调试用两相信号电平：在旋钮卡点停稳后通过 ADS 观察，取值为 0 或 1。 */
extern volatile int rotary_debug_p20_0;
extern volatile int rotary_debug_p20_3;

void Rotary_Encoder_Init(void);
void Rotary_Encoder_Scan(void);
void Rotary_Encoder_PhaseScan(void);

/* 以下接口供主循环读取，读取和清除操作通过关中断保护。
 * 旋转增量持续累加，读取后清零；达到 int32 上下限时进行饱和保护。
 * 按键队列最多保存 15 个事件，队列满时丢弃新事件并置位溢出标志。
 */
int32 Rotary_Encoder_TakeDelta(void);
rotary_key_event_t Rotary_Key_GetEvent(void);
uint8 Rotary_Key_TakeOverflow(void);

// extern uint8 rotary_debug_p20_0;
// extern uint8 rotary_debug_p20_3;

#endif
