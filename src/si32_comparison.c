// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_comparison.c
 * @brief Implementation of si32_comparison.h -- comparison and predicates.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_comparison.h"
#include "si32_types.h"

/** @cond INTERNAL */


/* INT32_MIN without <limits.h> */
#define SI32_I32_MIN (((si32_t)0 - (si32_t)2147483647) - (si32_t)1)
#define SI32_I32_NEG_ONE ((si32_t)0 - (si32_t)1)

/* ------------------------------------------------------------------------- * Three-way and relational comparisons *
 * ---------------------------------------------------------------------- */

/** @endcond */


SI32_ATTR_CONST si32_comparison_t si32_cmp_cmp_f(const si32_t a, const si32_t b)
{
    if(a < b)
    {
        return SI32_LESS;
    }

    if(a > b)
    {
        return SI32_GREATER;
    }

    return SI32_EQUAL;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_eq_f(const si32_t a, const si32_t b)
{
    return (a == b) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_ne_f(const si32_t a, const si32_t b)
{
    return (a != b) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_lt_f(const si32_t a, const si32_t b)
{
    return (a < b) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_le_f(const si32_t a, const si32_t b)
{
    return (a <= b) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_gt_f(const si32_t a, const si32_t b)
{
    return (a > b) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_ge_f(const si32_t a, const si32_t b)
{
    return (a >= b) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_cmp_minmax_f(const si32_t a, const si32_t b, si32_t* const min, si32_t* const max)
{
    if((min == SI32_NULL_PTR) || (max == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a <= b)
    {
        *min = a;
        *max = b;
    }

    else
    {
        *min = b;
        *max = a;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cmp_minmax3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const min, si32_t* const max)
{
    si32_t mn = (si32_t)0;
    si32_t mx = (si32_t)0;

    if((min == SI32_NULL_PTR) || (max == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Two-stage: find min and max of {a,b} then compare with c */
    if(a <= b)
    {
        mn = a;
        mx = b;
    }

    else
    {
        mn = b;
        mx = a;
    }

    if(c < mn)
    {
        mn = c;
    }

    if(c > mx)
    {
        mx = c;
    }

    *min = mn;
    *max = mx;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_cmp_clamp_to_range_f(const si32_t value, const si32_t lo, const si32_t hi)
{
    if(value < lo)
    {
        return lo;
    }

    if(value > hi)
    {
        return hi;
    }

    return value;
}

SI32_ATTR_CONST si32_sign_t si32_cmp_sign_f(const si32_t a)
{
    if(a < (si32_t)0)
    {
        return SI32_SIGN_NEGATIVE;
    }

    if(a > (si32_t)0)
    {
        return SI32_SIGN_POSITIVE;
    }

    return SI32_SIGN_ZERO;
}

/* ------------------------------------------------------------------------- * Predicates *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_bool_t si32_cmp_is_zero_f(const si32_t a)
{
    return (a == (si32_t)0) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_is_positive_f(const si32_t a)
{
    return (a > (si32_t)0) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_is_negative_f(const si32_t a)
{
    return (a < (si32_t)0) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_is_non_positive_f(const si32_t a)
{
    return (a <= (si32_t)0) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_is_non_negative_f(const si32_t a)
{
    return (a >= (si32_t)0) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_is_even_f(const si32_t a)
{
    return ((a & (si32_t)1) == (si32_t)0) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_is_odd_f(const si32_t a)
{
    return ((a & (si32_t)1) != (si32_t)0) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_is_divisible_f(const si32_t a, const si32_t b)
{
    if(b == (si32_t)0)
    {
        return SI32_FALSE;
    }

    if((a == SI32_I32_MIN) && (b == SI32_I32_NEG_ONE))
    {
        return SI32_TRUE;
    }

    return ((a % b) == (si32_t)0) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_in_range_f(const si32_t value, const si32_t min, const si32_t max)
{
    return ((value >= min) && (value <= max)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_is_between_exclusive_f(const si32_t value, const si32_t lo, const si32_t hi)
{
    return ((value > lo) && (value < hi)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_comparison_t si32_cmp_cmp_abs_f(const si32_t a, const si32_t b)
{
    /* Safe absolute value using 64-bit to handle INT32_MIN */
    si32_i64_t aa = (a < (si32_t)0) ? -(si32_i64_t)a : (si32_i64_t)a;
    si32_i64_t ab = (b < (si32_t)0) ? -(si32_i64_t)b : (si32_i64_t)b;

    if(aa < ab)
    {
        return SI32_LESS;
    }

    if(aa > ab)
    {
        return SI32_GREATER;
    }

    return SI32_EQUAL;
}

SI32_ATTR_CONST si32_bool_t si32_cmp_is_multiple_of_f(const si32_t a, const si32_t b)
{
    if(b == (si32_t)0)
    {
        return SI32_FALSE;
    }

    /* Special case: INT32_MIN % -1 is undefined in C, but mathematically 0 */
    if((a == SI32_I32_MIN) && (b == SI32_I32_NEG_ONE))
    {
        return SI32_TRUE;
    }

    return ((a % b) == (si32_t)0) ? SI32_TRUE : SI32_FALSE;
}
