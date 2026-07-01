// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_arithmetic_checked.c
 * @brief Implementation of si32_arithmetic_checked.h -- checked arithmetic.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_arithmetic_checked.h"
#include "si32_types.h"

/** @cond INTERNAL */

/* INT32_MIN/MAX without <limits.h> */
#define SI32_I32_MIN (((si32_t)0 - (si32_t)2147483647) - (si32_t)1)
#define SI32_I32_MAX ((si32_t)2147483647)
#define SI32_I32_NEG_ONE ((si32_t)0 - (si32_t)1)
#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)

/* Internal overflow predicates */

SI32_ATTR_CONST static si32_bool_t add_overflows(const si32_t a, const si32_t b)
{
    si32_i64_t s = (si32_i64_t)a + (si32_i64_t)b;
    return ((s > SI32_I64_BOUND_MAX) || (s < SI32_I64_BOUND_MIN)) ? SI32_TRUE : SI32_FALSE;
}

/** @brief Check if subtraction would overflow si32_t range. */
SI32_ATTR_CONST static si32_bool_t sub_overflows(const si32_t a, const si32_t b)
{
    si32_i64_t d = (si32_i64_t)a - (si32_i64_t)b;
    return ((d > SI32_I64_BOUND_MAX) || (d < SI32_I64_BOUND_MIN)) ? SI32_TRUE : SI32_FALSE;
}

/** @brief Check if multiplication would overflow si32_t range. */
SI32_ATTR_CONST static si32_bool_t mul_overflows(const si32_t a, const si32_t b)
{
    si32_i64_t p = (si32_i64_t)a * (si32_i64_t)b;
    return ((p > SI32_I64_BOUND_MAX) || (p < SI32_I64_BOUND_MIN)) ? SI32_TRUE : SI32_FALSE;
}

/** @brief Check if division would overflow si32_t range. */
SI32_ATTR_CONST static si32_bool_t div_overflows(const si32_t a, const si32_t b)
{
    /* Only overflow: INT32_MIN / -1 */
    return ((a == SI32_I32_MIN) && (b == SI32_I32_NEG_ONE)) ? SI32_TRUE : SI32_FALSE;
}

/** @endcond */

si32_error_t si32_chk_add_f(const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(add_overflows(a, b) == SI32_TRUE)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = a + b;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_sub_f(const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(sub_overflows(a, b) == SI32_TRUE)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = a - b;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_mul_f(const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(mul_overflows(a, b) == SI32_TRUE)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)((si32_i64_t)a * (si32_i64_t)b);
    return SI32_SUCCESS;
}

si32_error_t si32_chk_div_f(const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if(div_overflows(a, b) == SI32_TRUE)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = a / b;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_mod_f(const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if(div_overflows(a, b) == SI32_TRUE)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = a % b;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_neg_f(const si32_t a, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a == SI32_I32_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = -a;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_abs_f(const si32_t a, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a == SI32_I32_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (a < (si32_t)0) ? -a : a;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_pow_f(const si32_t base, const si32_t exp, si32_t* const result)
{
    si32_t acc = (si32_t)0;
    si32_t b = (si32_t)0;
    si32_t e = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(exp < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    acc = (si32_t)1;
    b = base;
    e = exp;

    while(e > (si32_t)0)
    {
        if((e & (si32_t)1) != (si32_t)0)
        {
            if(mul_overflows(acc, b) == SI32_TRUE)
            {
                return SI32_ERROR_OVERFLOW;
            }

            acc = (si32_t)((si32_i64_t)acc * (si32_i64_t)b);
        }

        e >>= 1;
        if(e > (si32_t)0)
        {
            if(mul_overflows(b, b) == SI32_TRUE)
            {
                return SI32_ERROR_OVERFLOW;
            }

            b = (si32_t)((si32_i64_t)b * (si32_i64_t)b);
        }
    }

    *result = acc;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_fma_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result)
{
    si32_i64_t prod = (si32_i64_t)0;
    si32_i64_t sum = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    prod = (si32_i64_t)a * (si32_i64_t)b;
    sum = prod + (si32_i64_t)c;
    if((sum > SI32_I64_BOUND_MAX) || (sum < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)sum;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_mac_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_chk_fma_f(a, b, acc, result);
}

si32_error_t si32_chk_incr_f(const si32_t a, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a == SI32_I32_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = a + (si32_t)1;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_decr_f(const si32_t a, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a == SI32_I32_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = a - (si32_t)1;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_add3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result)
{
    si32_i64_t s = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    s = (si32_i64_t)a + (si32_i64_t)b + (si32_i64_t)c;
    if((s > SI32_I64_BOUND_MAX) || (s < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)s;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_widening_mul_f(const si32_t a, const si32_t b, si32_t* const hi, si32_t* const lo)
{
    si32_i64_t prod = (si32_i64_t)0;

    if((hi == SI32_NULL_PTR) || (lo == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    prod = (si32_i64_t)a * (si32_i64_t)b;
    *lo = (si32_t)(si32_u32_t)((si32_u64_t)prod & (si32_u64_t)0xFFFFFFFFU);
    *hi = (si32_t)(si32_u32_t)((si32_u64_t)prod >> 32U);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_chk_mulhi_f(const si32_t a, const si32_t b)
{
    si32_i64_t prod = (si32_i64_t)a * (si32_i64_t)b;
    return (si32_t)(si32_u32_t)((si32_u64_t)prod >> 32U);
}

si32_error_t si32_chk_sumsq3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result)
{
    si32_i64_t sa = (si32_i64_t)0;
    si32_i64_t sb = (si32_i64_t)0;
    si32_i64_t sc = (si32_i64_t)0;
    si32_i64_t partial = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    sa = (si32_i64_t)a * (si32_i64_t)a;
    if(sa > (si32_i64_t)SI32_I32_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    sb = (si32_i64_t)b * (si32_i64_t)b;
    if(sb > ((si32_i64_t)SI32_I32_MAX - sa))
    {
        return SI32_ERROR_OVERFLOW;
    }

    partial = sa + sb;
    sc = (si32_i64_t)c * (si32_i64_t)c;
    if(sc > ((si32_i64_t)SI32_I32_MAX - partial))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)(partial + sc);
    return SI32_SUCCESS;
}

si32_error_t si32_chk_square_f(const si32_t a, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(mul_overflows(a, a) == SI32_TRUE)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)((si32_i64_t)a * (si32_i64_t)a);
    return SI32_SUCCESS;
}

si32_error_t si32_chk_cube_f(const si32_t a, si32_t* const result)
{
    si32_i64_t sq = (si32_i64_t)0;
    si32_i64_t cu = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    sq = (si32_i64_t)a * (si32_i64_t)a;
    if(sq > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    cu = sq * (si32_i64_t)a;
    if((cu > SI32_I64_BOUND_MAX) || (cu < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)cu;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_diff_of_squares_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t a2 = (si32_i64_t)0;
    si32_i64_t b2 = (si32_i64_t)0;
    si32_i64_t diff = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    a2 = (si32_i64_t)a * (si32_i64_t)a;
    b2 = (si32_i64_t)b * (si32_i64_t)b;
    diff = a2 - b2;

    if((diff > SI32_I64_BOUND_MAX) || (diff < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)diff;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Overflow predicates (pure bool, no output
 * pointer) * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_bool_t si32_chk_add_overflows_f(const si32_t a, const si32_t b)
{
    return add_overflows(a, b);
}

SI32_ATTR_CONST si32_bool_t si32_chk_sub_overflows_f(const si32_t a, const si32_t b)
{
    return sub_overflows(a, b);
}

SI32_ATTR_CONST si32_bool_t si32_chk_mul_overflows_f(const si32_t a, const si32_t b)
{
    return mul_overflows(a, b);
}

SI32_ATTR_CONST si32_bool_t si32_chk_div_overflows_f(const si32_t a, const si32_t b)
{
    return div_overflows(a, b);
}

SI32_ATTR_CONST si32_bool_t si32_chk_neg_overflows_f(const si32_t a)
{
    return (a == (-2147483647 - 1)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_chk_abs_overflows_f(const si32_t a)
{
    return (a == (-2147483647 - 1)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_chk_pow_overflows_f(const si32_t base, const si32_t exp)
{
    si32_i64_t acc = 1;
    si32_i64_t b = (si32_i64_t)base;
    si32_t i = (si32_t)0;
    if(exp < 0)
    {
        return SI32_FALSE;
    }

    for(i = 0; i < exp; i++)
    {
        acc *= b;
        if((acc > (si32_i64_t)2147483647) || (acc < -(si32_i64_t)2147483647 - 1))
        {
            return SI32_TRUE;
        }
    }

    return SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_chk_fma_overflows_f(const si32_t a, const si32_t b, const si32_t c)
{
    si32_i64_t prod = (si32_i64_t)a * (si32_i64_t)b;
    si32_i64_t res = prod + (si32_i64_t)c;
    if((res > (si32_i64_t)2147483647) || (res < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_TRUE;
    }

    return SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_chk_shl_overflows_f(const si32_t a, const si32_t shift)
{
    si32_u32_t ua = (si32_u32_t)0U;
    si32_u32_t bits = (si32_u32_t)0U;
    if((shift < 0) || (shift >= 31))
    {
        return SI32_TRUE;
    }

    if(a == 0)
    {
        return SI32_FALSE;
    }

    ua = (a < 0) ? (si32_u32_t)(-(si32_i64_t)a) : (si32_u32_t)a;
    bits = (si32_u32_t)shift;
    /* overflow if any set bit would be shifted out of 31-bit range */
    return ((ua >> (31U - bits)) != 0U) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_chk_sub3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)a - b - c;
    if((r > (si32_i64_t)2147483647) || (r < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_chk_add4_f(const si32_t a, const si32_t b, const si32_t c, const si32_t d, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)a + b + c + d;
    if((r > (si32_i64_t)2147483647) || (r < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_chk_incr_overflows_f(const si32_t a)
{
    return (a == 2147483647) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_chk_decr_overflows_f(const si32_t a)
{
    return (a == (-2147483647 - 1)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_chk_add3_overflows_f(const si32_t a, const si32_t b, const si32_t c)
{
    si32_i64_t r = (si32_i64_t)a + b + c;
    return ((r > (si32_i64_t)2147483647) || (r < -(si32_i64_t)2147483647 - 1)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_chk_mul_overflows_64_f(const si32_t a, const si32_t b)
{
    /* Checks whether a*b overflows si32_i64_t -- in practice always false for 32-bit inputs */
    (void)a;
    (void)b;
    return SI32_FALSE;
}
