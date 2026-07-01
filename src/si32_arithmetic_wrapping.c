// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_arithmetic_wrapping.c
 * @brief Implementation of si32_arithmetic_wrapping.h -- wrapping arithmetic.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_arithmetic_wrapping.h"
#include "si32_types.h"

/** @cond INTERNAL */

SI32_ATTR_CONST static si32_t si32_wrp_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/** @brief Return the smaller of two values. */
SI32_ATTR_CONST static si32_t si32_wrp_i32_min_f(void)
{
    return si32_wrp_from_u32_f((si32_u32_t)1U << 31U);
}

/** @endcond */

SI32_ATTR_CONST si32_t si32_wrp_add_f(const si32_t a, const si32_t b)
{
    return si32_wrp_from_u32_f((si32_u32_t)a + (si32_u32_t)b);
}

SI32_ATTR_CONST si32_t si32_wrp_sub_f(const si32_t a, const si32_t b)
{
    return si32_wrp_from_u32_f((si32_u32_t)a - (si32_u32_t)b);
}

SI32_ATTR_CONST si32_t si32_wrp_mul_f(const si32_t a, const si32_t b)
{
    return si32_wrp_from_u32_f((si32_u32_t)a * (si32_u32_t)b);
}

SI32_ATTR_CONST si32_t si32_wrp_neg_f(const si32_t a)
{
    return (si32_t)(-(si32_u32_t)a);
}

SI32_ATTR_CONST si32_t si32_wrp_shl_f(const si32_t a, const si32_t shift)
{
    si32_u32_t s = (si32_u32_t)shift & 31U;
    return si32_wrp_from_u32_f((si32_u32_t)a << s);
}

SI32_ATTR_CONST si32_t si32_wrp_incr_f(const si32_t a)
{
    return si32_wrp_from_u32_f((si32_u32_t)a + 1U);
}

SI32_ATTR_CONST si32_t si32_wrp_decr_f(const si32_t a)
{
    return si32_wrp_from_u32_f((si32_u32_t)a - 1U);
}

SI32_ATTR_CONST si32_t si32_wrp_abs_f(const si32_t a)
{
    /* INT32_MIN wraps back to INT32_MIN in two's complement */
    if(a < (si32_t)0)
    {
        return (si32_t)(-(si32_u32_t)a);
    }

    return a;
}

SI32_ATTR_CONST si32_t si32_wrp_mac_f(const si32_t acc, const si32_t a, const si32_t b)
{
    return si32_wrp_from_u32_f((si32_u32_t)acc + ((si32_u32_t)a * (si32_u32_t)b));
}

SI32_ATTR_CONST si32_t si32_wrp_fma_f(const si32_t a, const si32_t b, const si32_t c)
{
    return si32_wrp_from_u32_f(((si32_u32_t)a * (si32_u32_t)b) + (si32_u32_t)c);
}

si32_error_t si32_wrp_div_f(const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    /* INT32_MIN / -1: wraps to INT32_MIN in two's complement */
    if((a == si32_wrp_i32_min_f()) && (b == (si32_t)-1))
    {
        *result = si32_wrp_i32_min_f();
    }

    else
    {
        *result = a / b;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_wrp_mod_f(const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    /* INT32_MIN % -1: result is 0 */
    if((a == si32_wrp_i32_min_f()) && (b == (si32_t)-1))
    {
        *result = (si32_t)0;
    }

    else
    {
        *result = a % b;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_wrp_pow_f(const si32_t base, const si32_t exp)
{
    si32_u32_t acc = (si32_u32_t)0U;
    si32_u32_t b = (si32_u32_t)0U;
    si32_t e = (si32_t)0;

    if(exp < (si32_t)0)
    {
        return (si32_t)0;
    }

    acc = 1U;
    b = (si32_u32_t)base;
    e = exp;

    while(e > (si32_t)0)
    {
        if((e & 1) != 0)
        {
            acc *= b;
        }

        b *= b;
        e >>= 1;
    }

    return (si32_t)acc;
}

si32_error_t si32_wrp_div_euclid_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_t q = (si32_t)0;
    si32_t r = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    /* Wrapping division handles INT32_MIN / -1 */
    if((a == si32_wrp_i32_min_f()) && (b == (si32_t)-1))
    {
        *result = si32_wrp_i32_min_f();
        return SI32_SUCCESS;
    }

    q = a / b;
    r = a % b;

    /* Euclidean: ensure remainder >= 0 */
    if(r < (si32_t)0)
    {
        q = (b > (si32_t)0) ? (q - (si32_t)1) : (q + (si32_t)1);
    }

    *result = q;
    return SI32_SUCCESS;
}

si32_error_t si32_wrp_rem_euclid_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_t r = (si32_t)0;
    si32_t ab = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if((a == si32_wrp_i32_min_f()) && (b == (si32_t)-1))
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    r = a % b;
    ab = (b < (si32_t)0) ? (si32_t)(-(si32_u32_t)b) : b;

    if(r < (si32_t)0)
    {
        r = si32_wrp_from_u32_f((si32_u32_t)r + (si32_u32_t)ab);
    }

    *result = r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_wrp_add3_f(const si32_t a, const si32_t b, const si32_t c)
{
    return si32_wrp_from_u32_f((si32_u32_t)a + (si32_u32_t)b + (si32_u32_t)c);
}

SI32_ATTR_CONST si32_t si32_wrp_sub3_f(const si32_t a, const si32_t b, const si32_t c)
{
    return si32_wrp_from_u32_f((si32_u32_t)a - (si32_u32_t)b - (si32_u32_t)c);
}

SI32_ATTR_CONST si32_t si32_wrp_square_f(const si32_t a)
{
    return si32_wrp_from_u32_f((si32_u32_t)a * (si32_u32_t)a);
}
