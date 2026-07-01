// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_rational.c
 * @brief Implementation of si32_rational.h -- rational arithmetic (si32_rat_* API).
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_rational.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_I32_MAX ((si32_t)2147483647)
#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)

/* ------------------------------------------------------------------------- * Internal helpers *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST static si32_t internal_abs_t(const si32_t v)
{
    si32_u64_t magnitude = (si32_u64_t)0U;

    if(v >= (si32_t)0)
    {
        return v;
    }

    magnitude = (si32_u64_t)0U - (si32_u64_t)(si32_i64_t)v;
    if(magnitude > (si32_u64_t)SI32_I32_MAX)
    {
        return SI32_I32_MAX;
    }

    return (si32_t)magnitude;
}

/* GCD of two non-negative values (a, b >= 0). Returns 0 if both 0. */

/** @endcond */

SI32_ATTR_CONST static si32_t internal_gcd(si32_t a, si32_t b)
{
    si32_t tmp = (si32_t)0;
    si32_t na = internal_abs_t(a);
    si32_t nb = internal_abs_t(b);

    while(nb != (si32_t)0)
    {
        tmp = nb;
        nb = na % nb;
        na = tmp;
    }

    return na;
}

/* ------------------------------------------------------------------------- * Construction *
 * ---------------------------------------------------------------------- */

si32_error_t si32_rat_make_f(const si32_t numerator, const si32_t denominator, si32_ratio_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(denominator == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    result->numerator = numerator;
    result->denominator = denominator;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Reduction *
 * ---------------------------------------------------------------------- */

si32_error_t si32_rat_reduce_f(const si32_ratio_t ratio, si32_ratio_t* const result)
{
    si32_t g = (si32_t)0;
    si32_t num = (si32_t)0;
    si32_t den = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    num = ratio.numerator;
    den = ratio.denominator;

    if(den == (si32_t)0)
    {
        /* Defensive: should not occur with well-formed ratios */
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    g = internal_gcd(internal_abs_t(num), internal_abs_t(den));

    num = num / g;
    den = den / g;

    /* Canonical form: denominator positive */
    if(den < (si32_t)0)
    {
        num = -num;
        den = -den;
    }

    result->numerator = num;
    result->denominator = den;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Comparison *
 * ---------------------------------------------------------------------- */

si32_error_t si32_rat_cmp_f(const si32_ratio_t left, const si32_ratio_t right, si32_comparison_t* const result)
{
    si32_i64_t cross_l = (si32_i64_t)0;
    si32_i64_t cross_r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* cross-multiply; denominators may be negative, so normalise signs */
    cross_l = (si32_i64_t)left.numerator * (si32_i64_t)right.denominator;
    cross_r = (si32_i64_t)right.numerator * (si32_i64_t)left.denominator;

    /* Flip when a denominator is negative */
    if((left.denominator < (si32_t)0) != (right.denominator < (si32_t)0))
    {
        si32_i64_t tmp = cross_l;
        cross_l = cross_r;
        cross_r = tmp;
    }

    if(cross_l < cross_r)
    {
        *result = SI32_LESS;
    }

    else if(cross_l > cross_r)
    {
        *result = SI32_GREATER;
    }

    else
    {
        *result = SI32_EQUAL;
    }

    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Arithmetic *
 * ---------------------------------------------------------------------- */

si32_error_t si32_rat_add_f(const si32_ratio_t left, const si32_ratio_t right, si32_ratio_t* const result)
{
    si32_i64_t num = (si32_i64_t)0;
    si32_i64_t den = (si32_i64_t)0;
    si32_t g = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    den = (si32_i64_t)left.denominator * (si32_i64_t)right.denominator;
    num = ((si32_i64_t)left.numerator * (si32_i64_t)right.denominator)
          + ((si32_i64_t)right.numerator * (si32_i64_t)left.denominator);

    if(num > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(num < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(den > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(den < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->numerator = (si32_t)num;
    result->denominator = (si32_t)den;

    g = internal_gcd(internal_abs_t(result->numerator), internal_abs_t(result->denominator));
    if(g > (si32_t)1)
    {
        result->numerator /= g;
        result->denominator /= g;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_rat_sub_f(const si32_ratio_t left, const si32_ratio_t right, si32_ratio_t* const result)
{
    si32_ratio_t neg_right = {0};

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(right.numerator == (si32_t)(-2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    neg_right.numerator = -right.numerator;
    neg_right.denominator = right.denominator;

    return si32_rat_add_f(left, neg_right, result);
}

si32_error_t si32_rat_mul_f(const si32_ratio_t left, const si32_ratio_t right, si32_ratio_t* const result)
{
    si32_i64_t num = (si32_i64_t)0;
    si32_i64_t den = (si32_i64_t)0;
    si32_t g = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    num = (si32_i64_t)left.numerator * (si32_i64_t)right.numerator;
    den = (si32_i64_t)left.denominator * (si32_i64_t)right.denominator;

    if((num > SI32_I64_BOUND_MAX) || (num < SI32_I64_BOUND_MIN) || (den > SI32_I64_BOUND_MAX)
       || (den < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->numerator = (si32_t)num;
    result->denominator = (si32_t)den;

    g = internal_gcd(internal_abs_t(result->numerator), internal_abs_t(result->denominator));
    if(g > (si32_t)1)
    {
        result->numerator /= g;
        result->denominator /= g;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_rat_div_f(const si32_ratio_t left, const si32_ratio_t right, si32_ratio_t* const result)
{
    si32_ratio_t inv_right = {0};

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(right.numerator == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    inv_right.numerator = right.denominator;
    inv_right.denominator = right.numerator;

    return si32_rat_mul_f(left, inv_right, result);
}

/* ------------------------------------------------------------------------- * Rescaling *
 * ---------------------------------------------------------------------- */

si32_error_t si32_rat_rescale_floor_f(const si32_t value, const si32_t numerator, const si32_t denominator,
                                      si32_t* const result)
{
    si32_i64_t p = (si32_i64_t)0;
    si32_i64_t q = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(denominator == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    p = (si32_i64_t)value * (si32_i64_t)numerator;
    q = (si32_i64_t)denominator;
    r = p / q;

    /* Floor division: round towards -infinity */
    if(((p % q) != (si32_i64_t)0) && ((p < (si32_i64_t)0) != (q < (si32_i64_t)0)))
    {
        r--;
    }

    if(r > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_rat_rescale_ceil_f(const si32_t value, const si32_t numerator, const si32_t denominator,
                                     si32_t* const result)
{
    si32_i64_t p = (si32_i64_t)0;
    si32_i64_t q = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(denominator == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    p = (si32_i64_t)value * (si32_i64_t)numerator;
    q = (si32_i64_t)denominator;
    r = p / q;

    /* Ceiling division: round towards +infinity */
    if(((p % q) != (si32_i64_t)0) && ((p < (si32_i64_t)0) == (q < (si32_i64_t)0)))
    {
        r++;
    }

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_rat_rescale_nearest_f(const si32_t value, const si32_t numerator, const si32_t denominator,
                                        si32_t* const result)
{
    si32_i64_t p = (si32_i64_t)0;
    si32_i64_t q = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_i64_t rem = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(denominator == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    p = (si32_i64_t)value * (si32_i64_t)numerator;
    q = (si32_i64_t)denominator;
    r = p / q;
    rem = p % q;

    /* Round half away from zero */
    if(rem < (si32_i64_t)0)
    {
        rem = -rem;
    }

    {
        si32_i64_t abs_q = (q < (si32_i64_t)0) ? -q : q;

        if(((si32_i64_t)2 * rem) >= abs_q)
        {
            r += (p >= (si32_i64_t)0) ? (si32_i64_t)1 : (si32_i64_t)(-1);
        }
    }

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_rat_rescale_bankers_f(const si32_t value, const si32_t numerator, const si32_t denominator,
                                        si32_t* const result)
{
    si32_i64_t p = (si32_i64_t)0;
    si32_i64_t q = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_i64_t rem = (si32_i64_t)0;
    si32_i64_t abs_q = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(denominator == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    p = (si32_i64_t)value * (si32_i64_t)numerator;
    q = (si32_i64_t)denominator;
    r = p / q;
    rem = p % q;
    abs_q = (q < (si32_i64_t)0) ? -q : q;

    {
        si32_i64_t abs_rem = (rem < (si32_i64_t)0) ? -rem : rem;

        if(((si32_i64_t)2 * abs_rem) > abs_q)
        {
            /* Round away from zero */
            r += (p >= (si32_i64_t)0) ? (si32_i64_t)1 : (si32_i64_t)(-1);
        }

        else if(((si32_i64_t)2 * abs_rem) == abs_q)
        {
            /* Tie: round to even */
            if((r & (si32_i64_t)1) != (si32_i64_t)0)
            {
                r += (p >= (si32_i64_t)0) ? (si32_i64_t)1 : (si32_i64_t)(-1);
            }
        }

        else
        {
            /* Truncation is correct, r unchanged */
        }
    }

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Stern-Brocot mediant *
 * ---------------------------------------------------------------------- */

si32_error_t si32_rat_mediant_f(const si32_ratio_t left, const si32_ratio_t right, si32_ratio_t* const result)
{
    si32_i64_t num = (si32_i64_t)0;
    si32_i64_t den = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    num = (si32_i64_t)left.numerator + (si32_i64_t)right.numerator;
    den = (si32_i64_t)left.denominator + (si32_i64_t)right.denominator;

    if(num > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(num < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(den > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(den < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(den == (si32_i64_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    result->numerator = (si32_t)num;
    result->denominator = (si32_t)den;
    return SI32_SUCCESS;
}

static si32_bool_t rat_best_rational_iterate(const si32_t n_num, const si32_t n_den, const si32_t max_denominator,
                                             si32_t* const p0, si32_t* const q0, si32_t* const p1, si32_t* const q1,
                                             si32_ratio_t* const result)
{
    si32_t iter = (si32_t)0;

    for(iter = (si32_t)0; iter < (si32_t)64; iter++)
    {
        si32_t p2 = *p0 + *p1;
        si32_t q2 = *q0 + *q1;
        si32_i64_t delta = (si32_i64_t)0;

        if(q2 > max_denominator)
        {
            break;
        }

        delta = ((si32_i64_t)p2 * (si32_i64_t)n_den) - ((si32_i64_t)n_num * (si32_i64_t)q2);
        if(delta < (si32_i64_t)0)
        {
            *p0 = p2;
            *q0 = q2;
        }
        else if(delta > (si32_i64_t)0)
        {
            *p1 = p2;
            *q1 = q2;
        }
        else
        {
            result->numerator = p2;
            result->denominator = q2;
            return SI32_TRUE;
        }
    }

    return SI32_FALSE;
}

static void rat_best_rational_select(const si32_t n_num, const si32_t n_den, const si32_t p0, const si32_t q0,
                                     const si32_t p1, const si32_t q1, si32_ratio_t* const result)
{
    si32_i64_t err0 = (si32_i64_t)0;
    si32_i64_t err1 = (si32_i64_t)0;

    err0 = ((si32_i64_t)p0 * (si32_i64_t)n_den) - ((si32_i64_t)n_num * (si32_i64_t)q0);
    if(err0 < (si32_i64_t)0)
    {
        err0 = -err0;
    }

    err1 = ((si32_i64_t)p1 * (si32_i64_t)n_den) - ((si32_i64_t)n_num * (si32_i64_t)q1);
    if((err0 * (si32_i64_t)q1) <= (err1 * (si32_i64_t)q0))
    {
        result->numerator = p0;
        result->denominator = q0;
    }
    else
    {
        result->numerator = p1;
        result->denominator = q1;
    }
}

/* ------------------------------------------------------------------------- * Best rational approximation via
 * Stern-Brocot search * ---------------------------------------------------------------------- */

si32_error_t si32_rat_best_rational_approx_q16_f(const si32_t value_q16, const si32_t max_denominator,
                                                 si32_ratio_t* const result)
{
    si32_t p0 = (si32_t)0;
    si32_t q0 = (si32_t)0;
    si32_t p1 = (si32_t)0;
    si32_t q1 = (si32_t)0;
    si32_t n_num = (si32_t)0;
    si32_t n_den = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(max_denominator <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* value_q16 = value * 65536; target p/q ~= value_q16 / 65536 */
    n_num = value_q16;
    n_den = (si32_t)65536;

    /* Stern-Brocot / Farey sequence approximation */
    p0 = (si32_t)0;
    q0 = (si32_t)1;
    p1 = (si32_t)1;
    q1 = (si32_t)0;

    if(rat_best_rational_iterate(n_num, n_den, max_denominator, &p0, &q0, &p1, &q1, result) == SI32_TRUE)
    {
        return SI32_SUCCESS;
    }

    rat_best_rational_select(n_num, n_den, p0, q0, p1, q1, result);

    return SI32_SUCCESS;
}
