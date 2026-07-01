// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_arithmetic_saturating.c
 * @brief Implementation of si32_arithmetic_saturating.h -- saturating arithmetic.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_arithmetic_saturating.h"
#include "si32_types.h"

/** @cond INTERNAL */

/* INT32_MIN/MAX without <limits.h> */
#define SI32_I32_MIN (((si32_t)0 - (si32_t)2147483647) - (si32_t)1)
#define SI32_I32_MAX ((si32_t)2147483647)
#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)

SI32_ATTR_CONST static si32_t sat_u32_to_i32(const si32_u32_t value)
{
    return (si32_t)value;
}

/* Clamp a 64-bit value to 32-bit signed range */
SI32_ATTR_CONST static si32_t clamp64(const si32_i64_t v)
{
    if(v > SI32_I64_BOUND_MAX)
    {
        return SI32_I32_MAX;
    }

    if(v < SI32_I64_BOUND_MIN)
    {
        return SI32_I32_MIN;
    }

    return (si32_t)v;
}

/** @endcond */

SI32_ATTR_CONST si32_t si32_sat_add_f(const si32_t a, const si32_t b)
{
    return clamp64((si32_i64_t)a + (si32_i64_t)b);
}

SI32_ATTR_CONST si32_t si32_sat_sub_f(const si32_t a, const si32_t b)
{
    return clamp64((si32_i64_t)a - (si32_i64_t)b);
}

SI32_ATTR_CONST si32_t si32_sat_mul_f(const si32_t a, const si32_t b)
{
    return clamp64((si32_i64_t)a * (si32_i64_t)b);
}

SI32_ATTR_CONST si32_t si32_sat_div_f(const si32_t a, const si32_t b)
{
    if(b == (si32_t)0)
    {
        return SI32_I32_MAX;
    }

    if((a == SI32_I32_MIN) && (b == (si32_t)-1))
    {
        return SI32_I32_MAX;
    }

    return a / b;
}

SI32_ATTR_CONST si32_t si32_sat_neg_f(const si32_t a)
{
    if(a == SI32_I32_MIN)
    {
        return SI32_I32_MAX;
    }

    return (si32_t)(-(si32_u32_t)a);
}

SI32_ATTR_CONST si32_t si32_sat_abs_f(const si32_t a)
{
    if(a == SI32_I32_MIN)
    {
        return SI32_I32_MAX;
    }

    return (a < (si32_t)0) ? (si32_t)(-(si32_u32_t)a) : a;
}

SI32_ATTR_CONST si32_t si32_sat_shl_f(const si32_t a, const si32_t shift)
{
    si32_i64_t factor = (si32_i64_t)0;
    si32_u64_t factor_u64 = (si32_u64_t)0U;
    si32_u32_t s = (si32_u32_t)0U;

    if(shift < (si32_t)0)
    {
        return a;
    }

    if(shift > (si32_t)31)
    {
        return (a >= (si32_t)0) ? SI32_I32_MAX : SI32_I32_MIN;
    }

    s = (si32_u32_t)shift;
    factor_u64 = (si32_u64_t)1U << s;
    factor = (si32_i64_t)factor_u64;
    return clamp64((si32_i64_t)a * factor);
}

SI32_ATTR_CONST si32_t si32_sat_mac_f(const si32_t acc, const si32_t a, const si32_t b)
{
    return clamp64((si32_i64_t)acc + ((si32_i64_t)a * (si32_i64_t)b));
}

SI32_ATTR_CONST si32_t si32_sat_incr_f(const si32_t a)
{
    if(a == SI32_I32_MAX)
    {
        return SI32_I32_MAX;
    }

    {
        si32_u32_t next = (si32_u32_t)a + 1U;
        return sat_u32_to_i32(next);
    }
}

SI32_ATTR_CONST si32_t si32_sat_decr_f(const si32_t a)
{
    if(a == SI32_I32_MIN)
    {
        return SI32_I32_MIN;
    }

    {
        si32_u32_t next = (si32_u32_t)a - 1U;
        return sat_u32_to_i32(next);
    }
}

SI32_ATTR_CONST si32_t si32_sat_pow_f(const si32_t base, const si32_t exp)
{
    si32_i64_t acc = (si32_i64_t)0;
    si32_i64_t b = (si32_i64_t)0;
    si32_t e = (si32_t)0;

    if(exp < (si32_t)0)
    {
        /* Negative exponent: only +/-1 produce +/-1, everything else -> 0 */
        if(base == (si32_t)1)
        {
            return (si32_t)1;
        }

        if(base == (si32_t)-1)
        {
            return ((exp & 1) != 0) ? (si32_t)-1 : (si32_t)1;
        }

        return (si32_t)0;
    }

    acc = (si32_i64_t)1;
    b = (si32_i64_t)base;
    e = exp;

    while(e > (si32_t)0)
    {
        if((e & 1) != 0)
        {
            acc *= b;
            if(acc > SI32_I64_BOUND_MAX)
            {
                acc = SI32_I64_BOUND_MAX;
            }
            else if(acc < SI32_I64_BOUND_MIN)
            {
                acc = SI32_I64_BOUND_MIN;
            }
            else
            { /* no action required */
            }
        }
        e >>= 1;
        if(e > 0)
        {
            b *= b;
            if(b > SI32_I64_BOUND_MAX)
            {
                b = SI32_I64_BOUND_MAX;
            }
        }
    }

    return clamp64(acc);
}

SI32_ATTR_CONST si32_t si32_sat_fma_f(const si32_t a, const si32_t b, const si32_t c)
{
    return clamp64(((si32_i64_t)a * (si32_i64_t)b) + (si32_i64_t)c);
}

SI32_ATTR_CONST si32_t si32_sat_shr_f(const si32_t a, const si32_t shift)
{
    si32_u32_t ua = (si32_u32_t)0U;
    si32_u32_t sign_fill = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;

    if(shift < (si32_t)0)
    {
        return a;
    }

    if(shift > (si32_t)31)
    {
        return (a < (si32_t)0) ? (si32_t)-1 : (si32_t)0;
    }

    ua = (si32_u32_t)a;
    s = (si32_u32_t)shift;

    if(s == 0U)
    {
        return a;
    }

    sign_fill = (ua & 0x80000000U) ? (~0U << (32U - s)) : 0U;
    {
        si32_u32_t shifted = (ua >> s) | sign_fill;
        return sat_u32_to_i32(shifted);
    }
}

si32_error_t si32_sat_mod_f(const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    /* Special case: INT32_MIN % -1 is defined as 0 (saturating). */
    if((a == SI32_I32_MIN) && (b == (si32_t)-1))
    {
        *result = (si32_t)0;
    }

    else
    {
        *result = a % b;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_sat_add3_f(const si32_t a, const si32_t b, const si32_t c)
{
    return clamp64((si32_i64_t)a + (si32_i64_t)b + (si32_i64_t)c);
}

SI32_ATTR_CONST si32_t si32_sat_sub3_f(const si32_t a, const si32_t b, const si32_t c)
{
    return clamp64((si32_i64_t)a - (si32_i64_t)b - (si32_i64_t)c);
}

SI32_ATTR_CONST si32_t si32_sat_square_f(const si32_t a)
{
    return clamp64((si32_i64_t)a * (si32_i64_t)a);
}

SI32_ATTR_CONST si32_t si32_sat_avg_f(const si32_t a, const si32_t b)
{
    /* Overflow-safe integer average: a/2 + b/2 + ((a%2 + b%2) / 2) */
    si32_i64_t s = (si32_i64_t)a + (si32_i64_t)b;
    /* s cannot overflow 64-bit from two 32-bit values */
    return (si32_t)(s / (si32_i64_t)2);
}

SI32_ATTR_CONST si32_t si32_sat_weighted_add_f(const si32_t a, const si32_t wa, const si32_t b, const si32_t wb)
{
    si32_i64_t result = ((si32_i64_t)a * (si32_i64_t)wa) + ((si32_i64_t)b * (si32_i64_t)wb);
    return clamp64(result);
}
