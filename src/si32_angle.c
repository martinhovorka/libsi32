// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_angle.c
 * @brief Integer angle arithmetic with configurable period.
 * @version 1.0.0
 * @date 2026-05-14
 * All angles are integers in [0,
 * period).  The period can be any positive
 * integer (e.g. 360 for degrees, 32768 for Q15 radians, 65536 for Q16).
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_angle.h"
#include "si32_types.h"

/** @cond INTERNAL */


/* Internal absolute value -- avoids SI32_I32_MIN overflow edge case */
SI32_ATTR_CONST static si32_t ang_abs(const si32_t v)
{
    if(v < (si32_t)0)
    {
        /* Safe: caller guarantees v != SI32_I32_MIN for angle differences */
        return -v;
    }

    return v;
}

/* Modulo always positive, period > 0 */
SI32_ATTR_CONST static si32_t ang_mod(const si32_t v, const si32_t period)
{
    si32_t r = v % period;
    if(r < (si32_t)0)
    {
        r += period;
    }

    return r;
}

/* 64-bit input modulo -- avoids overflow before reduction */
SI32_ATTR_CONST static si32_t ang_mod64(const si32_i64_t v, const si32_t period)
{
    si32_i64_t r = v % (si32_i64_t)period;
    if(r < (si32_i64_t)0)
    {
        r += (si32_i64_t)period;
    }

    return (si32_t)r;
}

/** @endcond */


si32_error_t si32_ang_normalize_f(const si32_t angle, const si32_t half_period, si32_t* const result)
{
    si32_t period = (si32_t)0;
    si32_t r = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(half_period <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(half_period > (si32_t)1073741823)
    {
        return SI32_ERROR_OVERFLOW;
    }

    period = (si32_t)2 * half_period;
    r = ang_mod(angle, period);
    /* Map to [-half_period, half_period) */
    if(r >= half_period)
    {
        r -= period;
    }

    *result = r;
    return SI32_SUCCESS;
}

si32_error_t si32_ang_normalize_positive_f(const si32_t angle, const si32_t period, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = ang_mod(angle, period);
    return SI32_SUCCESS;
}

si32_error_t si32_ang_shortest_distance_f(const si32_t from, const si32_t to, const si32_t period, si32_t* const result)
{
    si32_t diff = (si32_t)0;
    si32_t half = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    half = period / (si32_t)2;
    diff = ang_mod64((si32_i64_t)to - (si32_i64_t)from, period);
    if(diff > half)
    {
        diff -= period;
    }

    *result = diff;
    return SI32_SUCCESS;
}

si32_error_t si32_ang_diff_magnitude_f(const si32_t a, const si32_t b, const si32_t period, si32_t* const result)
{
    si32_error_t err = SI32_SUCCESS;
    si32_t dist = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    err = si32_ang_shortest_distance_f(a, b, period, &dist);
    if(err != SI32_SUCCESS)
    {
        return err;
    }

    *result = ang_abs(dist);
    return SI32_SUCCESS;
}

si32_error_t si32_ang_add_f(const si32_t a, const si32_t b, const si32_t period, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = ang_mod64((si32_i64_t)a + (si32_i64_t)b, period);
    return SI32_SUCCESS;
}

si32_error_t si32_ang_lerp_f(const si32_t from, const si32_t to, const si32_t t, const si32_t t_max,
                             const si32_t period, si32_t* const result)
{
    si32_t dist = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(t_max <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    (void)si32_ang_shortest_distance_f(from, to, period, &dist);

    /* Interpolate: result = from + dist * t / t_max */
    *result = ang_mod64((si32_i64_t)from + ((si32_i64_t)dist * (si32_i64_t)t / (si32_i64_t)t_max), period);
    return SI32_SUCCESS;
}

si32_error_t si32_ang_sector_f(const si32_t angle, const si32_t sector_count, const si32_t period, si32_t* const result)
{
    si32_t norm = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(sector_count <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    norm = ang_mod(angle, period);
    *result = (si32_t)((si32_i64_t)norm * (si32_i64_t)sector_count / (si32_i64_t)period);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_ang_within_arc_f(const si32_t angle, const si32_t center, const si32_t half_width,
                                                  const si32_t period)
{
    si32_t dist = (si32_t)0;

    if(period <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    dist = ang_abs(ang_mod64((si32_i64_t)angle - (si32_i64_t)center, period));
    if(dist > (period / (si32_t)2))
    {
        dist = period - dist;
    }

    return (dist <= half_width) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_ang_velocity_step_f(const si32_t angle, const si32_t omega, const si32_t dt, const si32_t period,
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

    *result = ang_mod64((si32_i64_t)angle + ((si32_i64_t)omega * (si32_i64_t)dt), period);
    return SI32_SUCCESS;
}

si32_error_t si32_ang_mean_f(const si32_t a, const si32_t b, const si32_t period, si32_t* const result)
{
    si32_t dist = (si32_t)0;
    si32_i64_t half_dist = (si32_i64_t)0;
    si32_error_t err = SI32_SUCCESS;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    err = si32_ang_shortest_distance_f(a, b, period, &dist);
    if(err != SI32_SUCCESS)
    {
        return err;
    }

    half_dist = (si32_i64_t)dist / (si32_i64_t)2;
    *result = ang_mod64((si32_i64_t)a + half_dist, period);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_ang_within_tolerance_f(const si32_t a, const si32_t b, const si32_t tolerance,
                                                        const si32_t period)
{
    si32_t diff = (si32_t)0;

    if(period <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    diff = ang_abs(ang_mod64((si32_i64_t)a - (si32_i64_t)b, period));
    if(diff > (period / (si32_t)2))
    {
        diff = period - diff;
    }

    return (diff <= tolerance) ? SI32_TRUE : SI32_FALSE;
}
