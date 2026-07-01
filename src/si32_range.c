// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_range.c
 * @brief Implementation of si32_range.h -- range / mapping helpers (si32_rng_* API).
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_range.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)

/* ------------------------------------------------------------------------- * Clamp, min/max *
 * ---------------------------------------------------------------------- */

/** @endcond */


si32_error_t si32_rng_clamp_f(const si32_t value, const si32_t min, const si32_t max, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(min > max)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(value < min)
    {
        *result = min;
    }

    else if(value > max)
    {
        *result = max;
    }

    else
    {
        *result = value;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_rng_max_f(const si32_t a, const si32_t b)
{
    return (a >= b) ? a : b;
}

SI32_ATTR_CONST si32_t si32_rng_min_f(const si32_t a, const si32_t b)
{
    return (a <= b) ? a : b;
}

/* ------------------------------------------------------------------------- * Rounding to multiples *
 * ---------------------------------------------------------------------- */

si32_error_t si32_rng_round_down_to_multiple_f(const si32_t value, const si32_t multiple, si32_t* const result)
{
    si32_t rem = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(multiple <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    rem = value % multiple;
    if(rem < (si32_t)0)
    {
        rem += multiple;
    }

    *result = value - rem;
    return SI32_SUCCESS;
}

si32_error_t si32_rng_round_up_to_multiple_f(const si32_t value, const si32_t multiple, si32_t* const result)
{
    si32_t down = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(multiple <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    (void)si32_rng_round_down_to_multiple_f(value, multiple, &down);

    if(down == value)
    {
        *result = value;
        return SI32_SUCCESS;
    }

    if((si32_i64_t)down + (si32_i64_t)multiple > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = down + multiple;
    return SI32_SUCCESS;
}

si32_error_t si32_rng_next_multiple_f(const si32_t value, const si32_t multiple, si32_t* const result)
{
    si32_t down = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(multiple <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    (void)si32_rng_round_down_to_multiple_f(value, multiple, &down);

    if(down == value)
    {
        *result = value;
        return SI32_SUCCESS;
    }

    if((si32_i64_t)down + (si32_i64_t)multiple > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = down + multiple;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Power-of-2 alignment *
 * ---------------------------------------------------------------------- */

si32_error_t si32_rng_align_down_pow2_f(const si32_t value, const si32_t align, si32_t* const result)
{
    si32_u32_t ua = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(align <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* align must be a power of 2 */
    ua = (si32_u32_t)align;
    if((ua & (ua - 1U)) != 0U)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    {
        const si32_u32_t aligned_value = (si32_u32_t)value & ~(ua - 1U);

        *result = (si32_t)aligned_value;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_rng_align_up_pow2_f(const si32_t value, const si32_t align, si32_t* const result)
{
    si32_u32_t ua = (si32_u32_t)0U;
    si32_u32_t r = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(align <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    ua = (si32_u32_t)align;
    if((ua & (ua - 1U)) != 0U)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    r = ((si32_u32_t)value + ua - 1U) & ~(ua - 1U);

    if(r < (si32_u32_t)value)
    {
        return SI32_ERROR_OVERFLOW;
    } /* wrapped */

    if(r > (si32_u32_t)0x7FFFFFFFU)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_rng_is_aligned_pow2_f(const si32_t value, const si32_t align)
{
    si32_u32_t ua = (si32_u32_t)0U;

    if(align <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    ua = (si32_u32_t)align;
    if((ua & (ua - 1U)) != 0U)
    {
        return SI32_FALSE;
    }

    return (((si32_u32_t)value & (ua - 1U)) == 0U) ? SI32_TRUE : SI32_FALSE;
}

/* ------------------------------------------------------------------------- * Range mapping *
 * ---------------------------------------------------------------------- */

si32_error_t si32_rng_map_range_f(const si32_t value, const si32_t in_min, const si32_t in_max, const si32_t out_min,
                                  const si32_t out_max, si32_t* const result)
{
    si32_i64_t in_range = (si32_i64_t)0;
    si32_i64_t out_range = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    in_range = (si32_i64_t)in_max - (si32_i64_t)in_min;
    if(in_range == (si32_i64_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    out_range = (si32_i64_t)out_max - (si32_i64_t)out_min;
    r = (si32_i64_t)out_min + ((((si32_i64_t)value - (si32_i64_t)in_min) * out_range) / in_range);

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_rng_map_range_clamp_f(const si32_t value, const si32_t in_min, const si32_t in_max,
                                        const si32_t out_min, const si32_t out_max, si32_t* const result)
{
    si32_t v = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Clamp input to [in_min, in_max] first */
    if(value < in_min)
    {
        v = in_min;
    }

    else if(value > in_max)
    {
        v = in_max;
    }

    else
    {
        v = value;
    }

    e = si32_rng_map_range_f(v, in_min, in_max, out_min, out_max, result);
    return e;
}

si32_error_t si32_rng_inverse_lerp_f(const si32_t a, const si32_t b, const si32_t value, si32_t* const result)
{
    si32_i64_t range = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    range = (si32_i64_t)b - (si32_i64_t)a;
    if(range == (si32_i64_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    r = (((si32_i64_t)value - (si32_i64_t)a) * (si32_i64_t)65536 / range);

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Wrapping *
 * ---------------------------------------------------------------------- */

si32_error_t si32_rng_wrap_range_f(const si32_t value, const si32_t lo, const si32_t hi, si32_t* const result)
{
    si32_i64_t span = (si32_i64_t)0;
    si32_i64_t v = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    span = (si32_i64_t)hi - (si32_i64_t)lo;
    if(span <= (si32_i64_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    v = (si32_i64_t)value;
    v = v - (si32_i64_t)lo;

    /* Python-style modulo: always non-negative */
    v = v % span;
    if(v < (si32_i64_t)0)
    {
        v += span;
    }

    *result = (si32_t)(v + (si32_i64_t)lo);
    return SI32_SUCCESS;
}

si32_error_t si32_rng_wrap_range_inc_f(const si32_t value, const si32_t lo, const si32_t hi, si32_t* const result)
{
    /* Inclusive [lo, hi] wrapping: hi is a valid value */
    si32_i64_t span = (si32_i64_t)0;
    si32_i64_t v = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(hi < lo)
    {
        return SI32_ERROR_DOMAIN;
    }

    span = (si32_i64_t)hi - (si32_i64_t)lo + 1;
    v = (si32_i64_t)value - (si32_i64_t)lo;

    v = v % span;
    if(v < (si32_i64_t)0)
    {
        v += span;
    }

    *result = (si32_t)(v + (si32_i64_t)lo);
    return SI32_SUCCESS;
}

si32_error_t si32_rng_distance_wrapped_f(const si32_t a, const si32_t b, const si32_t period, si32_t* const result)
{
    si32_i64_t diff = (si32_i64_t)0;
    si32_i64_t p = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    p = (si32_i64_t)period;
    diff = ((si32_i64_t)b - (si32_i64_t)a) % p;
    if(diff < (si32_i64_t)0)
    {
        diff += p;
    }

    /* Minimum wrapped distance */
    if(diff > (p / 2))
    {
        diff = p - diff;
    }

    *result = (si32_t)diff;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Step and smoothstep *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_rng_step_f(const si32_t edge, const si32_t x)
{
    return (x >= edge) ? (si32_t)1 : (si32_t)0;
}

si32_error_t si32_rng_smoothstep_i_f(const si32_t edge0, const si32_t edge1, const si32_t x, const si32_t scale,
                                     si32_t* const result)
{
    si32_i64_t t = (si32_i64_t)0;
    si32_i64_t range = (si32_i64_t)0;
    si32_i64_t numer = (si32_i64_t)0;
    si32_i64_t term = (si32_i64_t)0;
    si32_i64_t denom = (si32_i64_t)0;
    const si32_i64_t i64_max = SI32_I64_BOUND_MAX;
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(scale <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    range = (si32_i64_t)edge1 - (si32_i64_t)edge0;
    if(range == (si32_i64_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* Clamp and map t to [0, scale] */
    if(x <= edge0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    if(x >= edge1)
    {
        *result = scale;
        return SI32_SUCCESS;
    }

    /* t in [0, scale] */
    t = (((si32_i64_t)x - (si32_i64_t)edge0) * (si32_i64_t)scale / range);

    /* smoothstep: t^2 * (3 - 2t) / scale^2 */
    numer = t * t;
    term = ((si32_i64_t)3 * (si32_i64_t)scale) - ((si32_i64_t)2 * t);
    if(numer > (i64_max / term))
    {
        return SI32_ERROR_OVERFLOW;
    }

    numer = numer * term;
    denom = (si32_i64_t)scale * (si32_i64_t)scale;
    r = numer / denom;

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_rng_ramp_f(const si32_t value, const si32_t slope, const si32_t offset)
{
    si32_i64_t r = ((si32_i64_t)value * (si32_i64_t)slope) + (si32_i64_t)offset;
    if(r < (si32_i64_t)0)
    {
        return (si32_t)0;
    }

    if(r > (si32_i64_t)2147483647)
    {
        return (si32_t)2147483647;
    }

    return (si32_t)r;
}

/* ------------------------------------------------------------------------- * Interpolation *
 * ---------------------------------------------------------------------- */

si32_error_t si32_rng_bezier2_f(const si32_t p0, const si32_t p1, const si32_t p2, const si32_t t_q16,
                                si32_t* const result)
{
    si32_i64_t t = (si32_i64_t)0;
    si32_i64_t one_minus_t = (si32_i64_t)0;
    si32_i64_t a = (si32_i64_t)0;
    si32_i64_t b = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    t = (si32_i64_t)t_q16;
    one_minus_t = (si32_i64_t)65536 - t;

    /* De Casteljau form in Q16: lerp(lerp(p0,p1,t), lerp(p1,p2,t), t) */
    a = ((one_minus_t * (si32_i64_t)p0) + (t * (si32_i64_t)p1)) / (si32_i64_t)65536;
    b = ((one_minus_t * (si32_i64_t)p1) + (t * (si32_i64_t)p2)) / (si32_i64_t)65536;
    r = ((one_minus_t * a) + (t * b)) / (si32_i64_t)65536;

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_rng_lerp3_f(const si32_t a, const si32_t b, const si32_t c, const si32_t wa, const si32_t wb,
                              const si32_t wc, const si32_t w_total, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(w_total == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    r = (((si32_i64_t)a * (si32_i64_t)wa) + ((si32_i64_t)b * (si32_i64_t)wb) + ((si32_i64_t)c * (si32_i64_t)wc))
        / (si32_i64_t)w_total;

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_rng_cubic_interp_f(const si32_t y0, const si32_t y1, const si32_t y2, const si32_t y3,
                                     const si32_t t_q16, si32_t* const result)
{
    si32_i64_t t = (si32_i64_t)0;
    si32_i64_t t2 = (si32_i64_t)0;
    si32_i64_t t3 = (si32_i64_t)0;
    si32_i64_t a0 = (si32_i64_t)0;
    si32_i64_t a1 = (si32_i64_t)0;
    si32_i64_t a2 = (si32_i64_t)0;
    si32_i64_t a3 = (si32_i64_t)0;
    si32_i64_t q = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    t = (si32_i64_t)t_q16;
    t2 = t * t / (si32_i64_t)65536;
    t3 = t2 * t / (si32_i64_t)65536;

    /* Catmull-Rom spline coefficients */
    a0 = (-(si32_i64_t)y0) + ((si32_i64_t)3 * (si32_i64_t)y1) - ((si32_i64_t)3 * (si32_i64_t)y2) + (si32_i64_t)y3;
    a1 = ((si32_i64_t)2 * (si32_i64_t)y0) - ((si32_i64_t)5 * (si32_i64_t)y1) + ((si32_i64_t)4 * (si32_i64_t)y2)
         - (si32_i64_t)y3;
    a2 = (-(si32_i64_t)y0) + (si32_i64_t)y2;
    a3 = (si32_i64_t)2 * (si32_i64_t)y1;

    q = (((a0 * t3) + (a1 * t2) + (a2 * t) + (a3 * (si32_i64_t)65536)) / ((si32_i64_t)65536 * (si32_i64_t)2));

    r = q;

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Tolerance check *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_bool_t si32_rng_within_tolerance_f(const si32_t a, const si32_t b, const si32_t tolerance)
{
    si32_i64_t diff = (si32_i64_t)0;

    diff = (si32_i64_t)a - (si32_i64_t)b;
    if(diff < (si32_i64_t)0)
    {
        diff = -diff;
    }

    return (diff <= (si32_i64_t)tolerance) ? SI32_TRUE : SI32_FALSE;
}
