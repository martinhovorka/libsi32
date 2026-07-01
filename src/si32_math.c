// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_math.c
 * @brief Implementation of si32_math.h -- integer math (si32_mth_* API).
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_math.h"
#include "si32_types.h"

/** @cond INTERNAL */

#define SI32_I32_MAX ((si32_t)2147483647)
#define SI32_I32_MIN (((si32_t)0 - (si32_t)2147483647) - (si32_t)1)
#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)
#define SI32_I64_ABS_I32_MIN ((si32_i64_t)2147483648)

/* ------------------------------------------------------------------------- * Internal helpers *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST static si32_t mth_abs_safe(const si32_t a)
{
    /* Returns |a|; INT32_MIN maps to INT32_MAX (saturates) */
    if(a == SI32_I32_MIN)
    {
        return SI32_I32_MAX;
    }

    return (si32_t)(((si32_i64_t)a < (si32_i64_t)0) ? -(si32_i64_t)a : (si32_i64_t)a);
}

/* 64-bit sqrt (floor) */
SI32_ATTR_CONST static si32_u64_t mth_usqrt64(const si32_u64_t n)
{
    si32_u64_t x = (si32_u64_t)0U;
    si32_u64_t y = (si32_u64_t)0U;

    if(n == (si32_u64_t)0U)
    {
        return 0U;
    }

    x = n;
    y = (x + 1U) >> 1U;

    while(y < x)
    {
        x = y;
        y = (x + (n / x)) >> 1U;
    }

    return x;
}

SI32_ATTR_CONST static si32_i64_t mth_pow_positive_until_limit(const si32_t base, const si32_t exp,
                                                               const si32_i64_t limit)
{
    si32_i64_t power = (si32_i64_t)1;
    si32_t i = (si32_t)0;

    for(i = (si32_t)0; i < exp; i++)
    {
        power *= (si32_i64_t)base;
        if(power > limit)
        {
            break;
        }
    }

    return power;
}

SI32_ATTR_CONST static si32_i64_t mth_pow_i64(const si32_t base, const si32_t exp)
{
    si32_i64_t power = (si32_i64_t)1;
    si32_t i = (si32_t)0;

    for(i = (si32_t)0; i < exp; i++)
    {
        power *= (si32_i64_t)base;
    }

    return power;
}

static si32_t mth_nth_root_positive_search(const si32_i64_t value, const si32_t n)
{
    si32_t r = (si32_t)1;

    while(r <= value)
    {
        if(mth_pow_positive_until_limit(r, n, value) > value)
        {
            break;
        }

        r++;
    }

    return r - (si32_t)1;
}

static si32_t mth_nth_root_negative_search(const si32_i64_t value, const si32_t n)
{
    si32_t r = (si32_t)-1;

    while(r >= value)
    {
        if(mth_pow_i64(r, n) < value)
        {
            break;
        }

        r--;
    }

    return r + (si32_t)1;
}

/** @endcond */

si32_error_t si32_mth_sqrt_f(const si32_t a, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (si32_t)mth_usqrt64((si32_u64_t)(si32_u32_t)a);
    return SI32_SUCCESS;
}

si32_error_t si32_mth_isqrt_rem_f(const si32_t a, si32_t* const root, si32_t* const rem)
{
    si32_t r = (si32_t)0;

    if((root == SI32_NULL_PTR) || (rem == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    r = (si32_t)mth_usqrt64((si32_u64_t)(si32_u32_t)a);
    *root = r;
    *rem = a - (r * r);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_mth_is_perfect_square_f(const si32_t a)
{
    si32_t r = (si32_t)0;

    if(a < (si32_t)0)
    {
        return SI32_FALSE;
    }

    r = (si32_t)mth_usqrt64((si32_u64_t)(si32_u32_t)a);
    return ((r * r) == a) ? SI32_TRUE : SI32_FALSE;
}

/* ------------------------------------------------------------------------- * Cube root *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_cbrt_f(const si32_t a, si32_t* const result)
{
    si32_t x = (si32_t)0;
    si32_t x1 = (si32_t)0;
    si32_i64_t x3 = (si32_i64_t)0;
    si32_i64_t av = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a == (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    av = (si32_i64_t)a;

    /* Start from a reasonable estimate */
    if(av > (si32_i64_t)0)
    {
        x = (si32_t)mth_usqrt64((si32_u64_t)av);
    }

    else
    {
        x = -(si32_t)mth_usqrt64((si32_u64_t)(-av));
    }

    /* Newton's method: x1 = (2*x + a/x^2) / 3 */
    {
        si32_bool_t done = SI32_FALSE;
        while(done == SI32_FALSE)
        {
            x3 = (si32_i64_t)x * (si32_i64_t)x * (si32_i64_t)x;
            if(x3 == av)
            {
                done = SI32_TRUE;
            }
            else
            {
                x1 = (si32_t)((((si32_i64_t)2 * (si32_i64_t)x) + (av / ((si32_i64_t)x * (si32_i64_t)x))) / 3);
                if(x1 == x)
                {
                    done = SI32_TRUE;
                }
                else
                {
                    x = x1;
                }
            }
        }
    }

    /* Fine-tune: find exact floor */
    while(((si32_i64_t)x * (si32_i64_t)x * (si32_i64_t)x) > av)
    {
        x--;
    }

    /* Integer Newton fixed points cannot undershoot the floor cube root here. * For positive inputs the settled x
     * already satisfies x^3 <= a < (x+1)^3. * For negative inputs the iteration may stop one step high, and the *
     * decrement loop above corrects that case completely. */

    *result = x;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_mth_is_perfect_cube_f(const si32_t a)
{
    si32_t r = (si32_t)0;

    (void)si32_mth_cbrt_f(a, &r);

    return ((si32_i64_t)r * (si32_i64_t)r * (si32_i64_t)r == (si32_i64_t)a) ? SI32_TRUE : SI32_FALSE;
}

/* ------------------------------------------------------------------------- * Logarithms *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_log2_f(const si32_t a, si32_t* const result)
{
    si32_u32_t v = (si32_u32_t)0U;
    si32_t log = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    v = (si32_u32_t)a;
    log = (si32_t)0;

    while(v > 1U)
    {
        v >>= 1U;
        log++;
    }

    *result = log;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_log10_f(const si32_t a, si32_t* const result)
{
    si32_t v = (si32_t)0;
    si32_t log = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    v = a;
    log = (si32_t)0;

    while(v >= (si32_t)10)
    {
        v /= (si32_t)10;
        log++;
    }

    *result = log;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_digits10_f(const si32_t value, si32_t* const result)
{
    si32_t v = (si32_t)0;
    si32_t count = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    v = mth_abs_safe(value);
    count = (si32_t)1;

    while(v >= (si32_t)10)
    {
        v /= (si32_t)10;
        count++;
    }

    *result = count;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_log_f(const si32_t a, const si32_t base, si32_t* const result)
{
    si32_t v = (si32_t)0;
    si32_t log = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((a <= (si32_t)0) || (base <= (si32_t)1))
    {
        return SI32_ERROR_DOMAIN;
    }

    v = a;
    log = (si32_t)0;

    while(v >= base)
    {
        v /= base;
        log++;
    }

    *result = log;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_ilog2_ceil_f(const si32_t a, si32_t* const result)
{
    si32_u32_t v = (si32_u32_t)0U;
    si32_t floor_log = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    v = (si32_u32_t)a;
    floor_log = (si32_t)0;

    {
        si32_u32_t tmp = v;
        while(tmp > 1U)
        {
            tmp >>= 1U;
            floor_log++;
        }
    }

    /* Ceiling: add 1 if a is not a power of 2 */
    if((v & (v - 1U)) != 0U)
    {
        floor_log++;
    }

    *result = floor_log;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_ilog10_ceil_f(const si32_t a, si32_t* const result)
{
    si32_t floor_log = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    (void)si32_mth_log10_f(a, &floor_log);

    /* Ceiling: add 1 if a is not an exact power of 10 */
    {
        si32_t p = (si32_t)1;
        si32_t i = (si32_t)0;
        for(i = (si32_t)0; i < floor_log; i++)
        {
            p *= (si32_t)10;
        }

        if(a != p)
        {
            floor_log++;
        }
    }

    *result = floor_log;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Basic arithmetic helpers *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_abs_diff_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t diff = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    diff = (si32_i64_t)a - (si32_i64_t)b;
    if(diff < (si32_i64_t)0)
    {
        diff = -diff;
    }

    if(diff > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)diff;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_midpoint_f(const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Safe midpoint without overflow using 64-bit intermediate */
    *result = (si32_t)(((si32_i64_t)a + (si32_i64_t)b) / (si32_i64_t)2);
    return SI32_SUCCESS;
}

si32_error_t si32_mth_avg_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t sum = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    sum = (si32_i64_t)a + (si32_i64_t)b;
    *result = (si32_t)(sum / (si32_i64_t)2);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_mth_median3_f(const si32_t a, const si32_t b, const si32_t c)
{
    if(a > b)
    {
        if(b > c)
        {
            return b;
        }
        if(a > c)
        {
            return c;
        }
        return a;
    }

    if(a > c)
    {
        return a;
    }
    if(b > c)
    {
        return c;
    }
    return b;
}

SI32_ATTR_CONST si32_t si32_mth_max3_f(const si32_t a, const si32_t b, const si32_t c)
{
    si32_t m = a;
    if(b > m)
    {
        m = b;
    }

    if(c > m)
    {
        m = c;
    }

    return m;
}

SI32_ATTR_CONST si32_t si32_mth_min3_f(const si32_t a, const si32_t b, const si32_t c)
{
    si32_t m = a;
    if(b < m)
    {
        m = b;
    }

    if(c < m)
    {
        m = c;
    }

    return m;
}

/* ------------------------------------------------------------------------- * Digit sums *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_digsum_f(const si32_t n, si32_t* const result)
{
    si32_t v = (si32_t)0;
    si32_t sum = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    v = mth_abs_safe(n);
    sum = (si32_t)0;

    if(v == (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    while(v > (si32_t)0)
    {
        sum += v % (si32_t)10;
        v /= (si32_t)10;
    }

    *result = sum;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_digital_root_f(const si32_t n, si32_t* const result)
{
    si32_t v = (si32_t)0;
    si32_t s = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    v = mth_abs_safe(n);

    if(v == (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    do
    {
        (void)si32_mth_digsum_f(v, &s);

        v = s;
    } while(v >= (si32_t)10);

    *result = v;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Sums and products *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_sum_of_squares_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t a2 = (si32_i64_t)0;
    si32_i64_t b2 = (si32_i64_t)0;
    si32_i64_t sum = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    a2 = (si32_i64_t)a * (si32_i64_t)a;
    b2 = (si32_i64_t)b * (si32_i64_t)b;
    sum = a2 + b2;

    if(sum > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)sum;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_hypot_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t a2_i64 = (si32_i64_t)0;
    si32_i64_t b2_i64 = (si32_i64_t)0;
    si32_u64_t a2 = (si32_u64_t)0U;
    si32_u64_t b2 = (si32_u64_t)0U;
    si32_u64_t sum = (si32_u64_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    a2_i64 = (si32_i64_t)a * (si32_i64_t)a;
    b2_i64 = (si32_i64_t)b * (si32_i64_t)b;
    a2 = (si32_u64_t)a2_i64;
    b2 = (si32_u64_t)b2_i64;

    sum = a2 + b2;
    *result = (si32_t)mth_usqrt64(sum);
    return SI32_SUCCESS;
}

si32_error_t si32_mth_hypot3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result)
{
    si32_i64_t a2_i64 = (si32_i64_t)0;
    si32_i64_t b2_i64 = (si32_i64_t)0;
    si32_i64_t c2_i64 = (si32_i64_t)0;
    si32_u64_t a2 = (si32_u64_t)0U;
    si32_u64_t b2 = (si32_u64_t)0U;
    si32_u64_t c2 = (si32_u64_t)0U;
    si32_u64_t sum = (si32_u64_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    a2_i64 = (si32_i64_t)a * (si32_i64_t)a;
    b2_i64 = (si32_i64_t)b * (si32_i64_t)b;
    c2_i64 = (si32_i64_t)c * (si32_i64_t)c;
    a2 = (si32_u64_t)a2_i64;
    b2 = (si32_u64_t)b2_i64;
    c2 = (si32_u64_t)c2_i64;

    sum = a2 + b2 + c2;
    *result = (si32_t)mth_usqrt64(sum);
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Sign *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_mth_copysign_f(const si32_t magnitude, const si32_t sign_source)
{
    si32_t abs_mag = mth_abs_safe(magnitude);
    if(sign_source < (si32_t)0)
    {
        return -abs_mag;
    }

    return abs_mag;
}

SI32_ATTR_CONST si32_sign_t si32_mth_sign_of_product_f(const si32_t a, const si32_t b)
{
    if((a == (si32_t)0) || (b == (si32_t)0))
    {
        return SI32_SIGN_ZERO;
    }

    if(((a > (si32_t)0) && (b > (si32_t)0)) || ((a < (si32_t)0) && (b < (si32_t)0)))
    {
        return SI32_SIGN_POSITIVE;
    }

    return SI32_SIGN_NEGATIVE;
}

SI32_ATTR_CONST si32_bool_t si32_mth_same_sign_f(const si32_t a, const si32_t b)
{
    if((a == (si32_t)0) || (b == (si32_t)0))
    {
        return SI32_TRUE;
    }

    return (((a > (si32_t)0) && (b > (si32_t)0)) || ((a < (si32_t)0) && (b < (si32_t)0))) ? SI32_TRUE : SI32_FALSE;
}

/* ------------------------------------------------------------------------- * Clamp *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_clamp_symmetric_f(const si32_t value, const si32_t limit, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(limit < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(value > limit)
    {
        *result = limit;
        return SI32_SUCCESS;
    }

    if(value < -limit)
    {
        *result = -limit;
        return SI32_SUCCESS;
    }

    *result = value;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * N-th root *
 * ---------------------------------------------------------------------- */

/* NOLINTNEXTLINE(readability-function-cognitive-complexity) */
si32_error_t si32_mth_nth_root_f(const si32_t a, const si32_t n, si32_t* const result)
{
    si32_t r = (si32_t)0;
    si32_i64_t av = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* Even root of negative value is undefined */
    if((a < (si32_t)0) && ((n % (si32_t)2) == (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    if(a == (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    if(n == (si32_t)1)
    {
        *result = a;
        return SI32_SUCCESS;
    }

    if(n == (si32_t)2)
    {
        return si32_mth_sqrt_f(a, result);
    }

    if(n == (si32_t)3)
    {
        return si32_mth_cbrt_f(a, result);
    }

    av = (si32_i64_t)a;

    /* For large n, root approaches 1 */
    if(av > (si32_i64_t)0)
    {
        r = mth_nth_root_positive_search(av, n);
    }

    else
    {
        r = mth_nth_root_negative_search(av, n);
    }

    *result = r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Triangular / series *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_triangular_f(const si32_t n, si32_t* const result)
{
    si32_i64_t t = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    t = (si32_i64_t)n * ((si32_i64_t)n + (si32_i64_t)1) / (si32_i64_t)2;

    if(t > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)t;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_sum_range_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t delta = (si32_i64_t)0;
    si32_i64_t n = (si32_i64_t)0;
    si32_i64_t s = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a > b)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    delta = (si32_i64_t)b - (si32_i64_t)a;
    n = delta + (si32_i64_t)1;
    s = n * ((si32_i64_t)a + (si32_i64_t)b) / 2;

    if((s > SI32_I64_BOUND_MAX) || (s < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)s;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Linear interpolation *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_lerp_f(const si32_t a, const si32_t b, const si32_t t, const si32_t t_max, si32_t* const result)
{
    si32_i64_t range = (si32_i64_t)0;
    si32_i64_t term = (si32_i64_t)0;
    si32_i64_t res = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(t_max == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    range = (si32_i64_t)b - (si32_i64_t)a;
    term = range * (si32_i64_t)t / (si32_i64_t)t_max;
    res = (si32_i64_t)a + term;

    if((res > SI32_I64_BOUND_MAX) || (res < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)res;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Fixed-point multiplication *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_mth_fixed_mul_q16_f(const si32_t a, const si32_t b)
{
    si32_i64_t p = (si32_i64_t)a * (si32_i64_t)b;
    return (si32_t)(p / (si32_i64_t)65536);
}

SI32_ATTR_CONST si32_t si32_mth_fixed_mul_q31_f(const si32_t a, const si32_t b)
{
    si32_i64_t p = (si32_i64_t)a * (si32_i64_t)b;
    return (si32_t)(p / (si32_i64_t)2147483648);
}

/* ------------------------------------------------------------------------- * Perfect power check *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_is_perfect_power_f(const si32_t a, si32_bool_t* const result)
{
    si32_t b = (si32_t)0;
    si32_i64_t pw = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a <= (si32_t)1)
    {
        *result = ((a == (si32_t)0) || (a == (si32_t)1)) ? SI32_TRUE : SI32_FALSE;
        return SI32_SUCCESS;
    }

    for(b = (si32_t)2; (b * b) <= a; b++)
    {
        pw = (si32_i64_t)b;
        while(pw <= (si32_i64_t)a)
        {
            pw *= (si32_i64_t)b;
            if(pw == (si32_i64_t)a)
            {
                *result = SI32_TRUE;
                return SI32_SUCCESS;
            }
        }
    }

    *result = SI32_FALSE;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Next Fibonacci, Catalan, Permutation *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_next_fibonacci_f(const si32_t n, si32_t* const result)
{
    si32_t f0 = (si32_t)0;
    si32_t f1 = (si32_t)0;
    si32_t f2 = (si32_t)0;
    si32_i64_t sum = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    f0 = (si32_t)0;
    f1 = (si32_t)1;

    while(f0 < n)
    {
        sum = (si32_i64_t)f0 + (si32_i64_t)f1;
        if(sum > SI32_I64_BOUND_MAX)
        {
            return SI32_ERROR_OVERFLOW;
        }

        f2 = (si32_t)sum;
        f0 = f1;
        f1 = f2;
    }

    *result = f0;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_catalan_f(const si32_t n, si32_t* const result)
{
    /* C_n = C(2n, n) / (n + 1) */
    si32_i64_t cat = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(n == (si32_t)0)
    {
        *result = (si32_t)1;
        return SI32_SUCCESS;
    }

    cat = (si32_i64_t)1;

    for(i = (si32_t)0; i < n; i++)
    {
        si32_i64_t numer_factor = ((si32_i64_t)2 * (si32_i64_t)n) - (si32_i64_t)i;
        si32_i64_t denom_factor = (si32_i64_t)i + (si32_i64_t)1;
        cat = cat * numer_factor / denom_factor;
        if(cat > SI32_I64_BOUND_MAX)
        {
            return SI32_ERROR_OVERFLOW;
        }
    }

    {
        si32_i64_t denom = (si32_i64_t)n + (si32_i64_t)1;
        cat /= denom;
    }

    *result = (si32_t)cat;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_permutation_f(const si32_t n, const si32_t k, si32_t* const result)
{
    si32_i64_t p = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((n < (si32_t)0) || (k < (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    if(k > n)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    p = (si32_i64_t)1;

    for(i = (si32_t)0; i < k; i++)
    {
        si32_i64_t factor = (si32_i64_t)n - (si32_i64_t)i;
        p *= factor;
        if(p > SI32_I64_BOUND_MAX)
        {
            return SI32_ERROR_OVERFLOW;
        }
    }

    *result = (si32_t)p;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Percentage / permille *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_percent_f(const si32_t value, const si32_t percent, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)value * (si32_i64_t)percent / (si32_i64_t)100;

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_permille_f(const si32_t value, const si32_t permille, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)value * (si32_i64_t)permille / (si32_i64_t)1000;

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Proportion check *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_bool_t si32_mth_proportion_f(const si32_t a, const si32_t b, const si32_t c, const si32_t d)
{
    if((b == (si32_t)0) || (d == (si32_t)0))
    {
        return SI32_FALSE;
    }

    return ((si32_i64_t)a * (si32_i64_t)d == (si32_i64_t)c * (si32_i64_t)b) ? SI32_TRUE : SI32_FALSE;
}

/* ------------------------------------------------------------------------- * Averages *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_weighted_avg_f(const si32_t a, const si32_t wa, const si32_t b, const si32_t wb,
                                     si32_t* const result)
{
    si32_i64_t total_weight = (si32_i64_t)0;
    si32_i64_t numerator = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((wa < (si32_t)0) || (wb < (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    total_weight = (si32_i64_t)wa + (si32_i64_t)wb;
    if(total_weight == (si32_i64_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    numerator = ((si32_i64_t)a * (si32_i64_t)wa) + ((si32_i64_t)b * (si32_i64_t)wb);

    {
        si32_i64_t r = numerator / total_weight;
        *result = (si32_t)r;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_mth_arithmetic_mean3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result)
{
    si32_i64_t s = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    s = (si32_i64_t)a + (si32_i64_t)b + (si32_i64_t)c;
    *result = (si32_t)(s / (si32_i64_t)3);
    return SI32_SUCCESS;
}

si32_error_t si32_mth_geometric_mean_sq_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t p = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    p = (si32_i64_t)a * (si32_i64_t)b;

    if((p > SI32_I64_BOUND_MAX) || (p < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)p;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_harmonic_mean_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t num = (si32_i64_t)0;
    si32_i64_t den = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((a <= (si32_t)0) || (b <= (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    num = (si32_i64_t)2 * (si32_i64_t)a * (si32_i64_t)b;
    den = (si32_i64_t)a + (si32_i64_t)b;
    r = num / den;

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Distance metrics *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_manhattan2d_f(const si32_t dx, const si32_t dy, si32_t* const result)
{
    si32_i64_t adx = (si32_i64_t)0;
    si32_i64_t ady = (si32_i64_t)0;
    si32_i64_t sum = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    adx = (dx == SI32_I32_MIN) ? SI32_I64_ABS_I32_MIN : (si32_i64_t)mth_abs_safe(dx);
    ady = (dy == SI32_I32_MIN) ? SI32_I64_ABS_I32_MIN : (si32_i64_t)mth_abs_safe(dy);

    sum = adx + ady;

    if(sum > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)sum;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_chebyshev2d_f(const si32_t dx, const si32_t dy, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((dx == SI32_I32_MIN) || (dy == SI32_I32_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    {
        si32_t adx = mth_abs_safe(dx);
        si32_t ady = mth_abs_safe(dy);
        *result = (adx >= ady) ? adx : ady;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_mth_manhattan3d_f(const si32_t dx, const si32_t dy, const si32_t dz, si32_t* const result)
{
    si32_i64_t adx = (si32_i64_t)0;
    si32_i64_t ady = (si32_i64_t)0;
    si32_i64_t adz = (si32_i64_t)0;
    si32_i64_t sum = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    adx = (dx == SI32_I32_MIN) ? SI32_I64_ABS_I32_MIN : (si32_i64_t)mth_abs_safe(dx);
    ady = (dy == SI32_I32_MIN) ? SI32_I64_ABS_I32_MIN : (si32_i64_t)mth_abs_safe(dy);
    adz = (dz == SI32_I32_MIN) ? SI32_I64_ABS_I32_MIN : (si32_i64_t)mth_abs_safe(dz);

    sum = adx + ady + adz;

    if(sum > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)sum;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_chebyshev3d_f(const si32_t dx, const si32_t dy, const si32_t dz, si32_t* const result)
{
    si32_t adx = (si32_t)0;
    si32_t ady = (si32_t)0;
    si32_t adz = (si32_t)0;
    si32_t m = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((dx == SI32_I32_MIN) || (dy == SI32_I32_MIN) || (dz == SI32_I32_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    adx = mth_abs_safe(dx);
    ady = mth_abs_safe(dy);
    adz = mth_abs_safe(dz);

    m = adx;
    if(ady > m)
    {
        m = ady;
    }

    if(adz > m)
    {
        m = adz;
    }

    *result = m;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * 2D / 3D vector operations *
 * ---------------------------------------------------------------------- */

si32_error_t si32_mth_cross2d_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by,
                                si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_i64_t)ax * (si32_i64_t)by) - ((si32_i64_t)ay * (si32_i64_t)bx);

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_dot2d_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_i64_t)ax * (si32_i64_t)bx) + ((si32_i64_t)ay * (si32_i64_t)by);

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_orientation2d_f(const si32_t px, const si32_t py, const si32_t qx, const si32_t qy,
                                      const si32_t rx, const si32_t ry, si32_t* const result)
{
    si32_i64_t cross = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* cross = (Q-P) x (R-P) */
    {
        si32_i64_t dx1 = (si32_i64_t)qx - (si32_i64_t)px;
        si32_i64_t dy1 = (si32_i64_t)qy - (si32_i64_t)py;
        si32_i64_t dx2 = (si32_i64_t)rx - (si32_i64_t)px;
        si32_i64_t dy2 = (si32_i64_t)ry - (si32_i64_t)py;

        cross = (dx1 * dy2) - (dy1 * dx2);
    }

    if(cross == (si32_i64_t)0)
    {
        *result = (si32_t)0;
    }

    else if(cross > (si32_i64_t)0)
    {
        *result = (si32_t)1;
    }

    else
    {
        *result = (si32_t)-1;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_mth_dot3d_f(const si32_t ax, const si32_t ay, const si32_t az, const si32_t bx, const si32_t by,
                              const si32_t bz, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (((si32_i64_t)ax * (si32_i64_t)bx) + ((si32_i64_t)ay * (si32_i64_t)by)) + ((si32_i64_t)az * (si32_i64_t)bz);

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_cross3d_x_f(const si32_t ay, const si32_t az, const si32_t by, const si32_t bz,
                                  si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_i64_t)ay * (si32_i64_t)bz) - ((si32_i64_t)az * (si32_i64_t)by);

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_cross3d_y_f(const si32_t az, const si32_t ax, const si32_t bz, const si32_t bx,
                                  si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_i64_t)az * (si32_i64_t)bx) - ((si32_i64_t)ax * (si32_i64_t)bz);

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_mth_cross3d_z_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by,
                                  si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_i64_t)ax * (si32_i64_t)by) - ((si32_i64_t)ay * (si32_i64_t)bx);

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}
