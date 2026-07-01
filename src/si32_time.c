// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_time.c
 * @brief Tick arithmetic, deadlines, periodic scheduling, and time formatting.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_time.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_TIM_SIGN_BIT 0x80000000U
#define SI32_TIM_I64_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)


/** @endcond */


SI32_ATTR_CONST si32_bool_t si32_tim_tick_after_f(const si32_t left, const si32_t right)
{
    const si32_u32_t diff = (si32_u32_t)left - (si32_u32_t)right;
    return ((diff != 0U) && ((diff & SI32_TIM_SIGN_BIT) == 0U)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_tim_tick_before_f(const si32_t left, const si32_t right)
{
    const si32_u32_t diff = (si32_u32_t)left - (si32_u32_t)right;
    return ((diff & SI32_TIM_SIGN_BIT) != 0U) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_tim_tick_elapsed_f(const si32_t start, const si32_t end, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = end - start;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_tim_deadline_reached_f(const si32_t now, const si32_t deadline)
{
    const si32_u32_t diff = (si32_u32_t)now - (si32_u32_t)deadline;
    return ((diff & SI32_TIM_SIGN_BIT) == 0U) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_tim_periodic_next_f(const si32_t now, const si32_t period, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = now + period;
    return SI32_SUCCESS;
}

si32_error_t si32_tim_align_period_floor_f(const si32_t tick, const si32_t period, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    {
        si32_i64_t t64 = (si32_i64_t)tick;
        si32_i64_t p64 = (si32_i64_t)period;
        si32_i64_t rem64 = t64 % p64;
        si32_i64_t r64 = t64 - rem64;
        if((rem64 != (si32_i64_t)0) && (tick < (si32_t)0))
        {
            r64 -= p64;
        }

        {
            const si32_i64_t k_int32_min = -2147483648LL;
            if(r64 < k_int32_min)
            {
                return SI32_ERROR_OVERFLOW;
            }
        }

        *result = (si32_t)r64;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_tim_align_period_ceil_f(const si32_t tick, const si32_t period, si32_t* const result)
{
    si32_t rem = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    rem = tick % period;
    if(rem == (si32_t)0)
    {
        *result = tick;
    }
    else if(tick < (si32_t)0)
    {
        *result = tick - rem; /* truncation toward zero = ceiling for negative ticks */
    }
    else
    {
        si32_i64_t r64 = (si32_i64_t)tick - (si32_i64_t)rem + (si32_i64_t)period;
        if(r64 > (si32_i64_t)2147483647)
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result = (si32_t)r64;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_tim_phase_accumulate_f(const si32_t phase, const si32_t increment, const si32_t modulus,
                                         si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(modulus <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    {
        si32_i64_t p64 = (si32_i64_t)phase;
        si32_i64_t inc64 = (si32_i64_t)increment;
        si32_i64_t m64 = (si32_i64_t)modulus;
        si32_i64_t r64 = (((p64 + inc64) % m64) + m64) % m64;
        *result = (si32_t)r64;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_tim_timer_remaining_f(const si32_t now, const si32_t deadline, si32_t* const result)
{
    si32_t r = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = deadline - now;
    *result = (r < (si32_t)0) ? (si32_t)0 : r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_tim_monotonic_interval_valid_f(const si32_t start, const si32_t end,
                                                                const si32_t max_span)
{
    si32_t span = end - start;
    return ((span >= (si32_t)0) && (span <= max_span)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_tim_tick_distance_signed_f(const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = b - a;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_tim_tick_within_window_f(const si32_t value, const si32_t start, const si32_t width)
{
    si32_t d = value - start;
    return ((d >= (si32_t)0) && (d < width)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_tim_deadline_window_ok_f(const si32_t now, const si32_t earliest, const si32_t latest)
{
    return ((now >= earliest) && (now <= latest)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_tim_period_phase_f(const si32_t now, const si32_t period, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = ((now % period) + period) % period;
    return SI32_SUCCESS;
}

si32_error_t si32_tim_timeout_extend_f(const si32_t deadline, const si32_t extension, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_i64_t r = (si32_i64_t)deadline + (si32_i64_t)extension;
        if((r > (si32_i64_t)2147483647) || (r < SI32_TIM_I64_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result = (si32_t)r;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_tim_timeout_shrink_f(const si32_t deadline, const si32_t reduction, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = deadline - reduction;
    return SI32_SUCCESS;
}

si32_error_t si32_tim_rate_hz_q16_f(const si32_t tick_freq_hz, const si32_t period_ticks, si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period_ticks == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if(period_ticks < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(tick_freq_hz <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result_q16 = (si32_t)((si32_i64_t)tick_freq_hz * (si32_i64_t)65536 / (si32_i64_t)period_ticks);
    return SI32_SUCCESS;
}

si32_error_t si32_tim_format_ms_f(const si32_t total_ms, si32_t* const days, si32_t* const hours, si32_t* const minutes,
                                  si32_t* const seconds, si32_t* const millis)
{
    si32_t rem = (si32_t)0;
    if((days == SI32_NULL_PTR) || (hours == SI32_NULL_PTR) || (minutes == SI32_NULL_PTR) || (seconds == SI32_NULL_PTR)
       || (millis == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    rem = total_ms;
    *millis = rem % (si32_t)1000;
    rem = rem / (si32_t)1000;
    *seconds = rem % (si32_t)60;
    rem = rem / (si32_t)60;
    *minutes = rem % (si32_t)60;
    rem = rem / (si32_t)60;
    *hours = rem % (si32_t)24;
    rem = rem / (si32_t)24;
    *days = rem;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_tim_jitter_window_ok_f(const si32_t actual_tick, const si32_t expected,
                                                        const si32_t early_jitter, const si32_t late_jitter)
{
    si32_t d = actual_tick - expected;
    return ((d >= early_jitter) && (d <= late_jitter)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_tim_elapsed_since_f(const si32_t now, const si32_t reference, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_i64_t elapsed = (si32_i64_t)now - (si32_i64_t)reference;
        if(elapsed > (si32_i64_t)2147483647)
        {
            elapsed = (si32_i64_t)2147483647;
        }
        {
            /* Separate block avoids else-if chain (MISRA 15.7). Named constant
             * avoids cast of composite expression (MISRA 10.8). */
            const si32_i64_t k_int32_min = -2147483648LL;
            if(elapsed < k_int32_min)
            {
                /* Wrap correction: for si32_t inputs the corrected value is
                 * always in [1, INT32_MAX] so no further clamping is needed. */
                elapsed += (si32_i64_t)4294967296LL;
            }
        }

        *result = (si32_t)elapsed;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_tim_next_aligned_f(const si32_t now, const si32_t period, const si32_t phase, si32_t* const result)
{
    si32_t cur_phase = (si32_t)0;
    si32_t delta = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    cur_phase = ((now % period) + period) % period;
    delta = ((((phase - cur_phase) % period) + period) % period);
    if(delta == (si32_t)0)
    {
        delta = period;
    }

    *result = now + delta;
    return SI32_SUCCESS;
}
