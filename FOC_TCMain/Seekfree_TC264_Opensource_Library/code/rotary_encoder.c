#include "zf_common_headfile.h"
#include "rotary_encoder.h"

#if ROTARY_KEY_DEBOUNCE_TICKS < 1 || ROTARY_KEY_LONG_TICKS < 1 || ROTARY_KEY_DOUBLE_TICKS < 1
#error Rotary key timing macros must be positive
#endif
#if ROTARY_ENCODER_POLARITY != 1 && ROTARY_ENCODER_POLARITY != -1
#error ROTARY_ENCODER_POLARITY must be 1 or -1
#endif

#define KEY_FIFO_SIZE (16U)
#define COUNT_MAX ((int32)2147483647)
#define COUNT_MIN (-COUNT_MAX - 1)

volatile int rotary_debug_p20_0;
volatile int rotary_debug_p20_3;

static volatile int32 pending_delta;
static uint8 previous_phase, phase_synced;
static int phase_steps;
static volatile rotary_key_event_t key_fifo[KEY_FIFO_SIZE];
static volatile uint8 fifo_read, fifo_write, fifo_overflow;
static uint8 stable_pressed, candidate_pressed;
static uint32 debounce_ticks, hold_ticks, gap_ticks;
static uint8 long_sent, waiting_second, second_press;

static void key_emit(rotary_key_event_t event)
{
    uint8 next = (uint8)((fifo_write + 1U) % KEY_FIFO_SIZE);
    if (next == fifo_read)
    {
        fifo_overflow = 1U;
        return;
    }
    key_fifo[fifo_write] = event;
    fifo_write = next;
}

static void key_scan(void)
{
    uint8 pressed = (uint8)(gpio_get_level(P21_5) == 0U);
    uint8 changed = 0U;

    if (pressed != candidate_pressed)
    {
        candidate_pressed = pressed;
        debounce_ticks = 0U;
    }
    if (candidate_pressed != stable_pressed)
    {
        if (debounce_ticks < ROTARY_KEY_DEBOUNCE_TICKS)
        {
            ++debounce_ticks;
        }
        if (debounce_ticks >= ROTARY_KEY_DEBOUNCE_TICKS)
        {
            stable_pressed = candidate_pressed;
            changed = 1U;
        }
    }
    else
    {
        debounce_ticks = 0U;
    }

    if (changed != 0U)
    {
        if (stable_pressed != 0U)
        {
            second_press = waiting_second;
            waiting_second = 0U;
            hold_ticks = 0U;
            long_sent = 0U;
        }
        else if (long_sent == 0U)
        {
            if (second_press != 0U)
            {
                key_emit(ROTARY_KEY_DOUBLE_CLICK);
                second_press = 0U;
            }
            else
            {
                waiting_second = 1U;
                gap_ticks = 0U;
            }
        }
        /* 松开的本次扫描不累计双击间隔，从下一次扫描开始计时。 */
        if (stable_pressed == 0U)
        {
            return;
        }
    }

    if (stable_pressed != 0U)
    {
        if (hold_ticks < ROTARY_KEY_LONG_TICKS)
        {
            ++hold_ticks;
        }
        if (hold_ticks >= ROTARY_KEY_LONG_TICKS && long_sent == 0U)
        {
            /* 第一次短按后接第二次长按，依次发送点按事件和长按事件。 */
            if (second_press != 0U)
            {
                key_emit(ROTARY_KEY_CLICK);
                second_press = 0U;
            }
            key_emit(ROTARY_KEY_LONG_PRESS);
            long_sent = 1U;
        }
    }
    else if (waiting_second != 0U)
    {
        ++gap_ticks;
        if (gap_ticks >= ROTARY_KEY_DOUBLE_TICKS)
        {
            key_emit(ROTARY_KEY_CLICK);
            waiting_second = 0U;
        }
    }
}

void Rotary_Encoder_Init(void)
{
    /* 两相改为上拉输入，按完整正交周期解码，不再占用 GPT12 T6。 */
    gpio_init(P20_0, GPI, GPIO_HIGH, GPI_PULL_UP);
    gpio_init(P20_3, GPI, GPIO_HIGH, GPI_PULL_UP);
    gpio_init(P21_5, GPI, GPIO_HIGH, GPI_PULL_UP);
    rotary_debug_p20_0 = gpio_get_level(P20_0);
    rotary_debug_p20_3 = gpio_get_level(P20_3);
    previous_phase = (uint8)((rotary_debug_p20_0 << 1) | rotary_debug_p20_3);
    phase_synced = (uint8)(previous_phase == 3U);
    phase_steps = 0;
    pending_delta = 0;
    fifo_read = fifo_write = fifo_overflow = 0U;
    stable_pressed = candidate_pressed = 0U;
    debounce_ticks = hold_ticks = gap_ticks = 0U;
    long_sent = waiting_second = second_press = 0U;
}

/* 每 250 微秒调用一次，仅采集旋转，不在这里扫描按键。 */
void Rotary_Encoder_PhaseScan(void)
{
    static const int transition[16] = {
         0,  1, -1,  0,
        -1,  0,  0,  1,
         1,  0,  0, -1,
         0, -1,  1,  0
    };
    uint8 phase;
    int32 delta = 0;
    rotary_debug_p20_0 = gpio_get_level(P20_0);
    rotary_debug_p20_3 = gpio_get_level(P20_3);
    phase = (uint8)((rotary_debug_p20_0 << 1) | rotary_debug_p20_3);
    if (phase == previous_phase)
    {
        return;
    }
    /* 两位同时变化说明漏采或干扰，丢弃本段，等待回到卡点重新同步。 */
    if ((phase ^ previous_phase) == 3U)
    {
        phase_steps = 0;
        phase_synced = 0U;
    }
    else if (phase_synced != 0U)
    {
        phase_steps += transition[(previous_phase << 2) | phase];
    }
    previous_phase = phase;
    if (phase == 3U)
    {
        /* 只有完整回到 11 才输出；中途触点往返会相互抵消。 */
        if (phase_synced != 0U)
        {
            if (phase_steps == 4) delta = ROTARY_ENCODER_POLARITY;
            if (phase_steps == -4) delta = -ROTARY_ENCODER_POLARITY;
        }
        phase_steps = 0;
        phase_synced = 1U;
    }
    if ((delta > 0 && pending_delta == COUNT_MAX) ||
        (delta < 0 && pending_delta == COUNT_MIN))
    {
        return;
    }
    pending_delta += delta;
}

/* 保留原接口，按键仍按每 20 毫秒一次计算 1、40、10 个周期。 */
void Rotary_Encoder_Scan(void)
{
    key_scan();
}

int32 Rotary_Encoder_TakeDelta(void)
{
    uint32 state = interrupt_global_disable();
    int32 result = pending_delta;
    pending_delta = 0;
    interrupt_global_enable(state);
    return result;
}

rotary_key_event_t Rotary_Key_GetEvent(void)
{
    uint32 state = interrupt_global_disable();
    rotary_key_event_t event = ROTARY_KEY_NONE;
    if (fifo_read != fifo_write)
    {
        event = key_fifo[fifo_read];
        fifo_read = (uint8)((fifo_read + 1U) % KEY_FIFO_SIZE);
    }
    interrupt_global_enable(state);
    return event;
}

uint8 Rotary_Key_TakeOverflow(void)
{
    uint32 state = interrupt_global_disable();
    uint8 overflow = fifo_overflow;
    fifo_overflow = 0U;
    interrupt_global_enable(state);
    return overflow;
}
