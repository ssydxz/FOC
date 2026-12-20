#include "zeropoint.h"
#include "formula.h"
#include "zf_common_headfile.h"
#include "current_process.h"
#include "mag_encoder.h"
#include "control.h"
#include "pwm_output.h"

uint8 Init_Mode=1;
ZeroPoint_ProcessEnum ZeroPoint_Process=None;
float Angle_Offset=0;
uint8 fail_reason=0;
uint8 inited_succeed_flag=0;

void ZeroPoint_Init(void)
{
    static ZeroPoint_ProcessEnum last_process = None;

    static uint8  mech_inited = 0;
    static float  mech_pos    = 0.0f;
    static float  prev_mech   = 0.0f;

    static uint16 LowCurrent_WaitingTime = 0;
    static uint16 lowcurrent_total_ms    = 0;

    static uint16 align_ms        = 0;
    static uint16 align_total_ms  = 0;
    static uint16 align_win_ms    = 0;
    static uint8  align_win_first = 0;
    static float  align_win_max   = 0.0f;
    static float  align_win_min   = 0.0f;
    static float  align_win_sin   = 0.0f;
    static float  align_win_cos   = 0.0f;
    static uint16 align_win_cnt   = 0;
    static float  align_sin_sum   = 0.0f;
    static float  align_cos_sum   = 0.0f;
    static uint8  align_ok_cnt    = 0;

    static uint16 scan_ms      = 0;
    static uint16 settle_ms    = 0;
    static uint16 settle_win_ms    = 0;
    static uint8  settle_win_first = 0;
    static float  settle_win_max   = 0.0f;
    static float  settle_win_min   = 0.0f;
    static uint8  settle_ok_cnt    = 0;
    static float  scan_delta   = 0.0f;

    static uint16 goback_ms  = 0;
    static float  back_error = 0.0f;

    const float cal_mod      = 0.025f;            /* 改：0.1 → 0.025 */
    const float scan_rad     = 1.40f;             // 0.70 → 2.10（3 倍）
    const float quiet_i2     = 0.12f * 0.12f;
    const float limit_i2     = 2.0f * 2.00f;
    const float mech_span    = 0.0006f;
    const float elec_span    = 0.010f;            /* 改：0.004 → 0.010 */
    const uint16 window_ms   = 100u;
    const uint8  stable_num  = 2u;                /* 改：3 → 2 */
    const uint16 lowcurrent_timeout = 3000u;
    const uint16 align_timeout      = 5000u;

    Clarke2_type Clarke2_Voltage       = {0};
    Phase3_current_type Phase3_Voltage = {0};

    float mech_sample;
    float i2;
    float delta_mech;
    float mech;
    float theta_now;
    float phi;
    float mod;
    float duty_a;
    float duty_b;
    float duty_c;

    if (ZeroPoint_Process == None)
    {
        last_process = None;
        return;
    }

    if (last_process == None)
    {
        mech_inited = 0;
        LowCurrent_WaitingTime = 0;
        lowcurrent_total_ms = 0;
        align_ms = 0; align_total_ms = 0; align_win_ms = 0;
        align_win_first = 0; align_win_max = 0.0f; align_win_min = 0.0f;
        align_win_sin = 0.0f; align_win_cos = 0.0f; align_win_cnt = 0;
        align_sin_sum = 0.0f; align_cos_sum = 0.0f; align_ok_cnt = 0;
        scan_ms = 0; settle_ms = 0;
        settle_win_ms = 0; settle_win_first = 0;
        settle_win_max = 0.0f; settle_win_min = 0.0f; settle_ok_cnt = 0;
        scan_delta = 0.0f;
        goback_ms = 0; back_error = 0.0f;
        fail_reason = 0;
        inited_succeed_flag = 0;
    }
    last_process = ZeroPoint_Process;

    mech_sample = Mag_Encoder_Info.theta_rad;

    if (!mech_inited)
    {
        mech_pos = mech_sample;
        prev_mech = mech_sample;
        mech_inited = 1;
    }
    else
    {
        delta_mech = mech_sample - prev_mech;
        while (delta_mech >  Pi) delta_mech -= 2.0f * Pi;
        while (delta_mech < -Pi) delta_mech += 2.0f * Pi;
        mech_pos += delta_mech;
        prev_mech = mech_sample;
    }

    i2 = Clarke2_Current.alpha * Clarke2_Current.alpha +
         Clarke2_Current.beta  * Clarke2_Current.beta;

    if (i2 > limit_i2)
    {
        fail_reason = 1;
        motor_left_duty_set(0, 0, 0);
        ZeroPoint_Process = None;
        last_process = None;
        system_delay_ms(1);
        return;
    }

    switch (ZeroPoint_Process)
    {
        case LowCurrent_Waiting:
        {
            motor_left_duty_set(0, 0, 0);
            lowcurrent_total_ms++;

            if (lowcurrent_total_ms > lowcurrent_timeout)
            {
                fail_reason = 8;
                motor_left_duty_set(0, 0, 0);
                ZeroPoint_Process = None;
                last_process = None;
                break;
            }

            if (i2 < quiet_i2)
            {
                LowCurrent_WaitingTime++;
            }
            else
            {
                LowCurrent_WaitingTime = 0;
            }

            if (LowCurrent_WaitingTime >= 1000u)
            {
                LowCurrent_WaitingTime = 0;
                ZeroPoint_Process = Align;
            }
            break;
        }

        case Align:
        {
            if (align_ms < 1000u)
            {
                mod = cal_mod * (float)align_ms / 1000.0f;
                align_ms++;
            }
            else
            {
                mod = cal_mod;
            }

            Clarke2_Voltage.alpha = mod * Vbus;
            Clarke2_Voltage.beta  = 0.0f;
            iclarke(&Clarke2_Voltage, &Phase3_Voltage);

            duty_a = (0.5f + Phase3_Voltage.a / Vbus) * PWM_PRIOD_LOAD;
            duty_b = (0.5f + Phase3_Voltage.b / Vbus) * PWM_PRIOD_LOAD;
            duty_c = (0.5f + Phase3_Voltage.c / Vbus) * PWM_PRIOD_LOAD;
            motor_left_duty_set((uint16)duty_a, (uint16)duty_b, (uint16)duty_c);

            align_total_ms++;
            if (align_total_ms > align_timeout)
            {
                fail_reason = 7;
                motor_left_duty_set(0, 0, 0);
                ZeroPoint_Process = None;
                last_process = None;
                break;
            }

            if (align_ms < 1000u)
            {
                break;
            }

            if (!align_win_first)
            {
                align_win_max = mech_pos;
                align_win_min = mech_pos;
                align_win_first = 1;
            }
            else
            {
                if (mech_pos > align_win_max) align_win_max = mech_pos;
                if (mech_pos < align_win_min) align_win_min = mech_pos;
            }

            align_win_sin += sinf(mech_pos);
            align_win_cos += cosf(mech_pos);
            align_win_cnt++;
            align_win_ms++;

            if (align_win_ms >= window_ms)
            {
                if ((align_win_max - align_win_min) <= mech_span)
                {
                    align_ok_cnt++;
                    if (align_win_cnt > 0u)
                    {
                        align_sin_sum += align_win_sin / (float)align_win_cnt;
                        align_cos_sum += align_win_cos / (float)align_win_cnt;
                    }
                }
                else
                {
                    align_ok_cnt = 0;
                    align_sin_sum = 0.0f;
                    align_cos_sum = 0.0f;
                }

                align_win_ms = 0;
                align_win_max = mech_pos;
                align_win_min = mech_pos;
                align_win_sin = 0.0f;
                align_win_cos = 0.0f;
                align_win_cnt = 0;
            }

            if (align_ok_cnt >= stable_num)
            {
                Angle_Offset = atan2f(align_sin_sum, align_cos_sum);
                if (Angle_Offset < 0.0f)
                {
                    Angle_Offset += 2.0f * Pi;
                }

                scan_ms = 0; settle_ms = 0;
                settle_win_ms = 0; settle_win_first = 0;
                settle_win_max = 0.0f; settle_win_min = 0.0f;
                settle_ok_cnt = 0;
                goback_ms = 0; back_error = 0.0f;

                ZeroPoint_Process = GoForward_Test;
            }
            break;
        }

        case GoForward_Test:
        {
            phi = scan_rad * (float)scan_ms / 500.0f;    // 改：1000 → 500

            Clarke2_Voltage.alpha = cal_mod * Vbus * cosf(phi);
            Clarke2_Voltage.beta  = cal_mod * Vbus * sinf(phi);
            iclarke(&Clarke2_Voltage, &Phase3_Voltage);

            duty_a = (0.5f + Phase3_Voltage.a / Vbus) * PWM_PRIOD_LOAD;
            duty_b = (0.5f + Phase3_Voltage.b / Vbus) * PWM_PRIOD_LOAD;
            duty_c = (0.5f + Phase3_Voltage.c / Vbus) * PWM_PRIOD_LOAD;
            motor_left_duty_set((uint16)duty_a, (uint16)duty_b, (uint16)duty_c);

            scan_ms++;
            if (scan_ms >= 500u)                         // 改：1000 → 500
            {
                scan_ms = 0; settle_ms = 0;
                settle_win_ms = 0; settle_win_first = 0;
                settle_win_max = 0.0f; settle_win_min = 0.0f;
                settle_ok_cnt = 0;
                ZeroPoint_Process = ScanSettle;
            }
            break;
        }

        case ScanSettle:
        {
            Clarke2_Voltage.alpha = cal_mod * Vbus * cosf(scan_rad);
            Clarke2_Voltage.beta  = cal_mod * Vbus * sinf(scan_rad);
            iclarke(&Clarke2_Voltage, &Phase3_Voltage);

            duty_a = (0.5f + Phase3_Voltage.a / Vbus) * PWM_PRIOD_LOAD;
            duty_b = (0.5f + Phase3_Voltage.b / Vbus) * PWM_PRIOD_LOAD;
            duty_c = (0.5f + Phase3_Voltage.c / Vbus) * PWM_PRIOD_LOAD;
            motor_left_duty_set((uint16)duty_a, (uint16)duty_b, (uint16)duty_c);

            mech = mech_pos - Angle_Offset;
            while (mech >  Pi) mech -= 2.0f * Pi;
            while (mech < -Pi) mech += 2.0f * Pi;
            theta_now = Motor_PolePairs * mech;

            if (!settle_win_first)
            {
                settle_win_max = theta_now;
                settle_win_min = theta_now;
                settle_win_first = 1;
            }
            else
            {
                if (theta_now > settle_win_max) settle_win_max = theta_now;
                if (theta_now < settle_win_min) settle_win_min = theta_now;
            }
            settle_win_ms++;
            settle_ms++;

            if (settle_win_ms >= window_ms)
            {
                if ((settle_win_max - settle_win_min) <= elec_span)
                {
                    settle_ok_cnt++;
                }
                else
                {
                    settle_ok_cnt = 0;
                }
                settle_win_ms = 0;
                settle_win_max = theta_now;
                settle_win_min = theta_now;
            }

            if (settle_ok_cnt >= stable_num)
            {
                scan_delta = theta_now;

                if (scan_delta >= 1.05f && scan_delta <= 3.15f)
                {
                    goback_ms = 0; back_error = 0.0f;
                    settle_win_ms = 0; settle_win_first = 0;
                    settle_win_max = 0.0f; settle_win_min = 0.0f;
                    settle_ok_cnt = 0;
                    ZeroPoint_Process = GoBack_Test;
                }
                else
                {
                    fail_reason = (scan_delta < -0.35f) ? 2 : 3;
                    motor_left_duty_set(0, 0, 0);
                    ZeroPoint_Process = None;
                    last_process = None;
                }
            }
            else if (settle_ms >= 2500u)                 // 改：2000 → 2500
            {
                fail_reason = 4;
                motor_left_duty_set(0, 0, 0);
                ZeroPoint_Process = None;
                last_process = None;
            }
            break;
        }

        case GoBack_Test:
        {
            phi = scan_rad * (1.0f - (float)goback_ms / 500.0f);   // 改：1000 → 500

            Clarke2_Voltage.alpha = cal_mod * Vbus * cosf(phi);
            Clarke2_Voltage.beta  = cal_mod * Vbus * sinf(phi);
            iclarke(&Clarke2_Voltage, &Phase3_Voltage);

            duty_a = (0.5f + Phase3_Voltage.a / Vbus) * PWM_PRIOD_LOAD;
            duty_b = (0.5f + Phase3_Voltage.b / Vbus) * PWM_PRIOD_LOAD;
            duty_c = (0.5f + Phase3_Voltage.c / Vbus) * PWM_PRIOD_LOAD;
            motor_left_duty_set((uint16)duty_a, (uint16)duty_b, (uint16)duty_c);

            goback_ms++;
            if (goback_ms >= 500u)                                 // 改：1000 → 500
            {
                settle_ms = 0;
                settle_win_ms = 0; settle_win_first = 0;
                settle_win_max = 0.0f; settle_win_min = 0.0f;
                settle_ok_cnt = 0;
                ZeroPoint_Process = GoBackSettle;
            }
            break;
        }

        case GoBackSettle:
        {
            Clarke2_Voltage.alpha = cal_mod * Vbus;
            Clarke2_Voltage.beta  = 0.0f;
            iclarke(&Clarke2_Voltage, &Phase3_Voltage);

            duty_a = (0.5f + Phase3_Voltage.a / Vbus) * PWM_PRIOD_LOAD;
            duty_b = (0.5f + Phase3_Voltage.b / Vbus) * PWM_PRIOD_LOAD;
            duty_c = (0.5f + Phase3_Voltage.c / Vbus) * PWM_PRIOD_LOAD;
            motor_left_duty_set((uint16)duty_a, (uint16)duty_b, (uint16)duty_c);

            mech = mech_pos - Angle_Offset;
            while (mech >  Pi) mech -= 2.0f * Pi;
            while (mech < -Pi) mech += 2.0f * Pi;
            theta_now = Motor_PolePairs * mech;

            if (!settle_win_first)
            {
                settle_win_max = theta_now;
                settle_win_min = theta_now;
                settle_win_first = 1;
            }
            else
            {
                if (theta_now > settle_win_max) settle_win_max = theta_now;
                if (theta_now < settle_win_min) settle_win_min = theta_now;
            }
            settle_win_ms++;
            settle_ms++;

            if (settle_win_ms >= window_ms)
            {
                if ((settle_win_max - settle_win_min) <= elec_span)
                {
                    settle_ok_cnt++;
                }
                else
                {
                    settle_ok_cnt = 0;
                }
                settle_win_ms = 0;
                settle_win_max = theta_now;
                settle_win_min = theta_now;
            }

            if (settle_ok_cnt >= stable_num)
            {
                back_error = theta_now;
                motor_left_duty_set(0, 0, 0);

                if (fabsf(back_error) <= 0.10f)
                {
                    fail_reason = 0;
                    inited_succeed_flag = 1;
                }
                else
                {
                    fail_reason = 5;
                    inited_succeed_flag = 0;
                }

                ZeroPoint_Process = None;
                last_process = None;
            }
            else if (settle_ms >= 2500u)                 // 改：2000 → 2500
            {
                fail_reason = 6;
                motor_left_duty_set(0, 0, 0);
                ZeroPoint_Process = None;
                last_process = None;
            }
            break;
        }

        default:
            break;
    }

    system_delay_ms(1);
}






