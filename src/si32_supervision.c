// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_supervision.c
 * @brief Watchdog, freshness, and data supervision.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_supervision.h"
#include "si32_types.h"

/** @cond INTERNAL */


SI32_ATTR_CONST static si32_t si32_sup_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/* Compute |a - b| using 64-bit arithmetic to avoid signed-overflow UB. */
SI32_ATTR_CONST static si32_i64_t sup_abs_diff(const si32_t a, const si32_t b)
{
    const si32_i64_t d = (si32_i64_t)a - (si32_i64_t)b;
    return (d < (si32_i64_t)0) ? -d : d;
}

/** @endcond */


SI32_ATTR_CONST si32_bool_t si32_sup_watchdog_window_ok_f(const si32_t elapsed, const si32_t min_ticks,
                                                          const si32_t max_ticks)
{
    return ((elapsed >= min_ticks) && (elapsed <= max_ticks)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_sup_watchdog_trigger_due_f(const si32_t elapsed, const si32_t max_ticks)
{
    return (elapsed >= max_ticks) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_sup_heartbeat_missed_f(const si32_t now, const si32_t last_seen, const si32_t timeout)
{
    return ((now - last_seen) > timeout) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_sup_heartbeat_window_ok_f(const si32_t interval, const si32_t min_interval,
                                                           const si32_t max_interval)
{
    return ((interval >= min_interval) && (interval <= max_interval)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_sup_sequence_counter_next_f(const si32_t counter, const si32_t modulus, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(modulus <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = si32_sup_from_u32_f(((si32_u32_t)counter + 1U) % (si32_u32_t)modulus);
    return SI32_SUCCESS;
}

si32_error_t si32_sup_sequence_counter_delta_f(const si32_t previous, const si32_t current, const si32_t modulus,
                                               si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(modulus <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = (current >= previous)
                  ? (current - previous)
                  : si32_sup_from_u32_f((si32_u32_t)modulus - (si32_u32_t)previous + (si32_u32_t)current);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_sup_sequence_counter_valid_f(const si32_t previous, const si32_t current,
                                                              const si32_t modulus, const si32_t max_skip)
{
    si32_t delta = (si32_t)0;
    if(modulus <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    delta = (current >= previous) ? (current - previous) : (modulus - previous + current);
    return ((delta >= (si32_t)1) && (delta <= max_skip)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_sup_stale_data_f(const si32_t now, const si32_t sample_time, const si32_t max_age)
{
    return ((now - sample_time) > max_age) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_sup_stuck_signal_step_f(const si32_t previous, const si32_t current, const si32_t deadband,
                                          si32_t* const same_count, const si32_t threshold, si32_bool_t* const result)
{
    si32_i64_t abs_diff = (si32_i64_t)0;
    if((same_count == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((deadband < (si32_t)0) || (threshold < (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    abs_diff = sup_abs_diff(current, previous);
    if(abs_diff <= (si32_i64_t)deadband)
    {
        if(*same_count < (si32_t)2147483647)
        {
            (*same_count)++;
        }
    }

    else
    {
        *same_count = (si32_t)0;
    }

    *result = (*same_count >= threshold) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_sup_glitch_filter_step_f(const si32_t sample, si32_t* const accepted, const si32_t tolerance,
                                           si32_t* const stable_count, const si32_t required_count,
                                           si32_bool_t* const result)
{
    si32_i64_t abs_diff = (si32_i64_t)0;
    if((accepted == SI32_NULL_PTR) || (stable_count == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((tolerance < (si32_t)0) || (required_count <= (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    abs_diff = sup_abs_diff(sample, *accepted);
    if(abs_diff <= (si32_i64_t)tolerance)
    {
        (*stable_count)++;
    }

    else
    {
        *stable_count = (si32_t)0;
    }

    if(*stable_count >= required_count)
    {
        *accepted = sample;
        *result = SI32_TRUE;
    }

    else
    {
        *result = SI32_FALSE;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_sup_debounce_ticks_step_f(const si32_bool_t input_active, const si32_t on_ticks,
                                            const si32_t off_ticks, si32_t* const counter, si32_bool_t* const state)
{
    if((counter == SI32_NULL_PTR) || (state == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((on_ticks <= (si32_t)0) || (off_ticks <= (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(input_active == SI32_TRUE)
    {
        if(*state == SI32_FALSE)
        {
            (*counter)++;
            if(*counter >= on_ticks)
            {
                *state = SI32_TRUE;
                *counter = (si32_t)0;
            }
        }
    }

    else
    {
        if(*state == SI32_TRUE)
        {
            (*counter)++;
            if(*counter >= off_ticks)
            {
                *state = SI32_FALSE;
                *counter = (si32_t)0;
            }
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_sup_monoflop_step_f(const si32_bool_t trigger, const si32_t hold_ticks, si32_t* const counter,
                                      si32_bool_t* const output)
{
    si32_u32_t remaining = (si32_u32_t)0U;
    if((counter == SI32_NULL_PTR) || (output == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(hold_ticks < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    remaining = (*counter > (si32_t)0) ? (si32_u32_t)*counter : 0U;

    if(trigger == SI32_TRUE)
    {
        remaining = (si32_u32_t)hold_ticks;
    }

    else if(remaining > 0U)
    {
        remaining--;
    }
    else
    { /* no action required */
    }

    *counter = (si32_t)remaining;
    *output = (remaining != 0U) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_sup_trip_counter_step_f(si32_t* const counter, const si32_bool_t event, const si32_bool_t clear,
                                          const si32_t limit, si32_bool_t* const result)
{
    if((counter == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(limit < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(clear == SI32_TRUE)
    {
        *counter = (si32_t)0;
    }

    else if(event == SI32_TRUE)
    {
        if(*counter < (si32_t)2147483647)
        {
            (*counter)++;
        }
    }
    else
    { /* no action required */
    }

    *result = (*counter >= limit) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_sup_data_loss_ratio_q16_f(const si32_t received, const si32_t expected, si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(expected == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }
    {
        const si32_i64_t lost = (si32_i64_t)expected - (si32_i64_t)received;
        si32_i64_t ratio = (lost * (si32_i64_t)65536) / (si32_i64_t)expected;
        if(ratio > (si32_i64_t)2147483647)
        {
            ratio = (si32_i64_t)2147483647;
        }

        {
            const si32_i64_t k_int32_min = -2147483648LL;
            if(ratio < k_int32_min)
            {
                ratio = k_int32_min;
            }
        }

        *result_q16 = (si32_t)ratio;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_sup_hysteresis_step_f(const si32_t input, const si32_bool_t state, const si32_t lo, const si32_t hi,
                                        si32_bool_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(lo > hi)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(input > hi)
    {
        *result = SI32_TRUE;
    }

    else if(input < lo)
    {
        *result = SI32_FALSE;
    }

    else
    {
        *result = state;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_sup_window_comparator_f(const si32_t value, const si32_t lo, const si32_t hi)
{
    return ((value >= lo) && (value <= hi)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_sup_rate_plausibility_f(const si32_t prev, const si32_t curr, const si32_t max_change)
{
    const si32_i64_t d = (si32_i64_t)curr - (si32_i64_t)prev;
    const si32_i64_t abs_d = (d < (si32_i64_t)0) ? -d : d;
    return (abs_d <= (si32_i64_t)max_change) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_sup_nmr_vote_f(const si32_t* const values, const si32_t count, const si32_t tolerance,
                                 si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t j = (si32_t)0;
    si32_t agree = (si32_t)0;
    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)2)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    for(i = (si32_t)0; i < count; i++)
    {
        agree = (si32_t)0;
        for(j = (si32_t)0; j < count; j++)
        {
            if(sup_abs_diff(values[i], values[j]) <= (si32_i64_t)tolerance)
            {
                agree++;
            }
        }

        if(agree > (count / 2))
        {
            *result = values[i];
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_DOMAIN;
}
