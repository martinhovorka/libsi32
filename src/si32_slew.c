// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_slew.c
 * @brief Slew-rate limiting and ramp utilities.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_slew.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_SLEW_I64_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)

/** @brief Compute absolute value via unsigned arithmetic. */
SI32_ATTR_CONST static si32_t slw_abs(const si32_t v)
{
    return (v < (si32_t)0) ? -v : v;
}

/** @brief Return the minimum of two si32_t values. */
SI32_ATTR_CONST static si32_t slw_min(const si32_t a, const si32_t b)
{
    return (a < b) ? a : b;
}

/** @brief Return the maximum of two si32_t values. */
SI32_ATTR_CONST static si32_t slw_max(const si32_t a, const si32_t b)
{
    return (a > b) ? a : b;
}

/** @brief Floor division by power-of-two using 64-bit intermediate. */
SI32_ATTR_CONST static si32_i64_t slw_floor_div_pow2_i64(const si32_i64_t value, const si32_u32_t shift)
{
    si32_u64_t magnitude = (si32_u64_t)0U;
    si32_u64_t quotient = (si32_u64_t)0U;
    si32_u64_t remainder_mask = (si32_u64_t)0U;

    magnitude = (value < (si32_i64_t)0) ? ((si32_u64_t)0U - (si32_u64_t)value) : (si32_u64_t)value;
    quotient = magnitude >> shift;
    remainder_mask = ((si32_u64_t)1U << shift) - (si32_u64_t)1U;

    if((value < (si32_i64_t)0) && ((magnitude & remainder_mask) != (si32_u64_t)0U))
    {
        quotient++;
    }

    if(value < (si32_i64_t)0)
    {
        const si32_u64_t negative_quotient = (si32_u64_t)0U - quotient;

        return (si32_i64_t)negative_quotient;
    }

    return (si32_i64_t)quotient;
}

/** @endcond */


si32_error_t si32_slw_limit_step_f(const si32_t current, const si32_t target, const si32_t max_rise,
                                   const si32_t max_fall, si32_t* const result)
{
    si32_t out = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((max_rise < (si32_t)0) || (max_fall < (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(target > current)
    {
        out = slw_min(current + max_rise, target);
    }

    else
    {
        out = slw_max(current - max_fall, target);
    }

    *result = out;
    return SI32_SUCCESS;
}

si32_error_t si32_slw_symmetric_step_f(const si32_t current, const si32_t target, const si32_t max_rate,
                                       si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_slw_limit_step_f(current, target, max_rate, max_rate, result);
}

SI32_ATTR_CONST si32_bool_t si32_slw_rate_exceeded_f(const si32_t previous, const si32_t current, const si32_t max_rate)
{
    si32_i64_t delta = (si32_i64_t)current - (si32_i64_t)previous;
    si32_i64_t abs_d = (delta < (si32_i64_t)0) ? -delta : delta;
    if(max_rate < (si32_t)0)
    {
        return SI32_FALSE;
    }
    return (abs_d > (si32_i64_t)max_rate) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_slw_rate_monitor_step_f(const si32_t previous, const si32_t current, const si32_t limit,
                                          si32_t* const count, const si32_t threshold, si32_bool_t* const tripped)
{
    if((count == SI32_NULL_PTR) || (tripped == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(si32_slw_rate_exceeded_f(previous, current, limit) == SI32_TRUE)
    {
        *count = *count + (si32_t)1;
    }

    else
    {
        if(*count > (si32_t)0)
        {
            *count = *count - (si32_t)1;
        }
    }

    *tripped = (*count >= threshold) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_slw_ramp_finished_f(const si32_t current, const si32_t target, const si32_t tolerance)
{
    return (slw_abs(current - target) <= tolerance) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_slw_limit_step_q16_f(const si32_t current, const si32_t target, const si32_t max_rise_q16,
                                       const si32_t max_fall_q16, si32_t* const residual, si32_t* const result)
{
    si32_i64_t delta = (si32_i64_t)0;
    si32_i64_t clamped = (si32_i64_t)0;

    if((residual == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    delta = (si32_i64_t)target - (si32_i64_t)current;

    /* Clamp delta to [-max_fall_q16, +max_rise_q16] in Q16 */
    if(delta > (si32_i64_t)max_rise_q16)
    {
        clamped = (si32_i64_t)max_rise_q16;
    }
    else if(delta < -(si32_i64_t)max_fall_q16)
    {
        clamped = -(si32_i64_t)max_fall_q16;
    }
    else
    {
        clamped = delta;
    }

    /* Apply Q16 step: result = current + clamped >> 16 */
    *result = (si32_t)((si32_i64_t)current + slw_floor_div_pow2_i64(clamped, 16U));
    /* Residual holds fractional Q16 remainder not yet applied */
    *residual = (si32_t)(clamped & (si32_i64_t)0xFFFF);
    return SI32_SUCCESS;
}

si32_error_t si32_slw_clamp_rate_f(const si32_t previous, const si32_t current, const si32_t max_rate,
                                   si32_t* const result)
{
    si32_t delta = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(max_rate < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    delta = current - previous;
    if(delta > max_rate)
    {
        *result = previous + max_rate;
    }

    else if(delta < -max_rate)
    {
        *result = previous - max_rate;
    }

    else
    {
        *result = current;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_slw_delta_f(const si32_t previous, const si32_t current, si32_t* const result)
{
    si32_i64_t d = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d = (si32_i64_t)current - (si32_i64_t)previous;
    if((d > (si32_i64_t)2147483647) || (d < SI32_SLEW_I64_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }
    *result = (si32_t)d;
    return SI32_SUCCESS;
}

si32_error_t si32_slw_steps_to_target_f(const si32_t current, const si32_t target, const si32_t max_rate,
                                        si32_t* const result)
{
    si32_t dist = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(max_rate <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    dist = slw_abs(target - current);
    *result = (dist + max_rate - (si32_t)1) / max_rate;
    return SI32_SUCCESS;
}

si32_error_t si32_slw_ramp_position_f(const si32_t start, const si32_t end, const si32_t steps_total,
                                      const si32_t step_now, si32_t* const result)
{
    si32_i64_t delta = (si32_i64_t)0;
    si32_i64_t interpolated = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(steps_total <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if((step_now < (si32_t)0) || (step_now > steps_total))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    delta = (si32_i64_t)end - (si32_i64_t)start;
    interpolated = (si32_i64_t)start + ((delta * (si32_i64_t)step_now) / (si32_i64_t)steps_total);
    *result = (si32_t)interpolated;
    return SI32_SUCCESS;
}
