// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_watchdog.c
 * @brief Watchdog window arithmetic, token generation, and monitoring.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_watchdog.h"
#include "si32_types.h"

/** @cond INTERNAL */


SI32_ATTR_CONST static si32_t wdg_abs(const si32_t v)
{
    return (v < (si32_t)0) ? -v : v;
}

/** @endcond */


si32_error_t si32_wdg_window_open_f(const si32_t last_service, const si32_t period, const si32_t open_fraction_q16,
                                    si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(open_fraction_q16 < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(open_fraction_q16 >= (si32_t)65536)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    /* window opens at: last_service + period * (1 - fraction) */
    {
        const si32_i64_t closed_part_i64 =
            ((si32_i64_t)period * ((si32_i64_t)65536 - (si32_i64_t)open_fraction_q16)) / (si32_i64_t)65536;
        const si32_t closed_part = (si32_t)closed_part_i64;
        *result = last_service + closed_part;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_wdg_window_close_f(const si32_t last_service, const si32_t period, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = last_service + period;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_wdg_in_window_f(const si32_t now, const si32_t window_open, const si32_t window_close)
{
    return ((now >= window_open) && (now < window_close)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_wdg_double_service_f(const si32_t now, const si32_t last_service,
                                                      const si32_t min_interval)
{
    return ((now - last_service) < min_interval) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_wdg_missed_service_f(const si32_t now, const si32_t window_close)
{
    return (now >= window_close) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_wdg_prescaler_f(const si32_t timeout_ticks, const si32_t clock_hz, const si32_t max_reload,
                                  si32_t* const prescaler, si32_t* const reload)
{
    si32_t psc = (si32_t)0;
    si32_t rld = (si32_t)0;

    if((prescaler == SI32_NULL_PTR) || (reload == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((timeout_ticks <= (si32_t)0) || (clock_hz <= (si32_t)0) || (max_reload <= (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    psc = (si32_t)1;
    rld = timeout_ticks;

    while(rld > max_reload)
    {
        if(psc >= (si32_t)65536)
        {
            break;
        }

        psc = psc * (si32_t)2;
        rld = timeout_ticks / psc;
    }

    if(rld > max_reload)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *prescaler = psc;
    *reload = rld;
    (void)clock_hz; /* clock_hz provided for documentation; not used in pure tick calculation */
    return SI32_SUCCESS;
}

si32_error_t si32_wdg_token_f(const si32_t seed, const si32_t counter, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Simple counter-based token: XOR seed with rotated counter */
    {
        const si32_u32_t s = (si32_u32_t)seed;
        const si32_u32_t c = (si32_u32_t)counter;
        const si32_u32_t rot = (c << 7U) | (c >> 25U);
        const si32_u32_t token = s ^ rot ^ 0xA5A5A5A5U;

        *result = (si32_t)token;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_wdg_token_ok_f(const si32_t seed, const si32_t counter, const si32_t received)
{
    si32_t expected = (si32_t)0;

    (void)si32_wdg_token_f(seed, counter, &expected);

    return (expected == received) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_wdg_miss_step_f(const si32_bool_t serviced, si32_t* const miss_count, const si32_t max_misses,
                                  si32_bool_t* const tripped)
{
    if((miss_count == SI32_NULL_PTR) || (tripped == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(serviced == SI32_TRUE)
    {
        *miss_count = (si32_t)0;
    }

    else
    {
        *miss_count = *miss_count + (si32_t)1;
    }

    *tripped = (*miss_count >= max_misses) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_wdg_expiry_margin_f(const si32_t now, const si32_t deadline, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = deadline - now;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_wdg_jitter_ok_f(const si32_t actual_period, const si32_t nominal_period,
                                                 const si32_t tolerance)
{
    return (wdg_abs(actual_period - nominal_period) <= tolerance) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_wdg_reset_cause_valid_f(const si32_t cause_mask, const si32_t expected_causes)
{
    return ((cause_mask & ~expected_causes) == (si32_t)0) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_wdg_service_count_step_f(si32_t* const count, const si32_bool_t serviced, const si32_t threshold,
                                           si32_bool_t* const tripped)
{
    if((count == SI32_NULL_PTR) || (tripped == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(serviced == SI32_TRUE)
    {
        *count = *count + (si32_t)1;
    }
    else
    {
        *count = (si32_t)0;
    }

    *tripped = (*count >= threshold) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_wdg_recovery_timeout_f(const si32_t reset_count, const si32_t base_timeout, const si32_t max_timeout,
                                         si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t timeout = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(base_timeout <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(max_timeout < base_timeout)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(reset_count < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    /* Exponential back-off: base * 2^reset_count, clamped to max */
    if(reset_count == (si32_t)0)
    {
        timeout = base_timeout;
    }

    else if(reset_count >= (si32_t)30)
    {
        timeout = max_timeout;
    }

    else
    {
        timeout = base_timeout;
        for(i = (si32_t)0; i < reset_count; i++)
        {
            if(timeout > (max_timeout / (si32_t)2))
            {
                timeout = max_timeout;
                break;
            }

            timeout = timeout * (si32_t)2;
        }
    }

    *result = timeout;
    return SI32_SUCCESS;
}
