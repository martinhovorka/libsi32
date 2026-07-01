// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_division.c
 * @brief Implementation of si32_division.h -- division variants.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_division.h"
#include "si32_types.h"

/** @cond INTERNAL */

#define SI32_I32_MIN (((si32_t)0 - (si32_t)2147483647) - (si32_t)1)
#define SI32_I32_NEG_ONE ((si32_t)0 - (si32_t)1)
#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)

/** @brief Floor division by power-of-two using 64-bit intermediate. */
SI32_ATTR_CONST static si32_i64_t div_floor_div_pow2_i64(const si32_i64_t value, const si32_u32_t shift)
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

si32_error_t si32_div_floor_div_f(const si32_t a, const si32_t b, si32_t* const result)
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

    if((a == SI32_I32_MIN) && (b == SI32_I32_NEG_ONE))
    {
        return SI32_ERROR_OVERFLOW;
    }

    q = a / b;
    r = a % b;

    /* Adjust down if remainder has opposite sign to divisor */
    if((r != (si32_t)0) && ((r ^ b) < (si32_t)0))
    {
        q -= (si32_t)1;
    }

    *result = q;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Ceiling division: round toward +infinity
 * * ---------------------------------------------------------------------- */

si32_error_t si32_div_ceil_div_f(const si32_t a, const si32_t b, si32_t* const result)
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

    if((a == SI32_I32_MIN) && (b == SI32_I32_NEG_ONE))
    {
        return SI32_ERROR_OVERFLOW;
    }

    q = a / b;
    r = a % b;

    /* Adjust up if remainder has same sign as divisor */
    if((r != (si32_t)0) && ((r ^ b) >= (si32_t)0))
    {
        q += (si32_t)1;
    }

    *result = q;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Rounding division: round to nearest, ties
 * away from zero * ---------------------------------------------------------------------- */

si32_error_t si32_div_round_div_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t ea = (si32_i64_t)0;
    si32_i64_t eb = (si32_i64_t)0;
    si32_i64_t half = (si32_i64_t)0;
    si32_i64_t q = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if((a == SI32_I32_MIN) && (b == SI32_I32_NEG_ONE))
    {
        return SI32_ERROR_OVERFLOW;
    }

    ea = (si32_i64_t)a;
    eb = (si32_i64_t)b;

    {
        const si32_i64_t abs_a = (ea >= (si32_i64_t)0) ? ea : -ea;
        const si32_i64_t abs_b = (eb > (si32_i64_t)0) ? eb : -eb;
        half = abs_b / (si32_i64_t)2;
        q = (abs_a + half) / abs_b;

        /* Negate if quotient should be negative */
        if((ea >= (si32_i64_t)0) != (eb > (si32_i64_t)0))
        {
            q = -q;
        }
    }

    *result = (si32_t)q;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Euclidean division: remainder always in
 * [0, |b|) * ---------------------------------------------------------------------- */

si32_error_t si32_div_div_euclid_f(const si32_t a, const si32_t b, si32_t* const result)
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

    if((a == SI32_I32_MIN) && (b == SI32_I32_NEG_ONE))
    {
        return SI32_ERROR_OVERFLOW;
    }

    q = a / b;
    r = a % b;

    if(r < (si32_t)0)
    {
        q = (b > (si32_t)0) ? (q - (si32_t)1) : (q + (si32_t)1);
    }

    *result = q;
    return SI32_SUCCESS;
}

si32_error_t si32_div_rem_euclid_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_t r = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    /* INT32_MIN % -1 is 0 by Euclidean definition */
    if((a == SI32_I32_MIN) && (b == SI32_I32_NEG_ONE))
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    r = a % b;

    if(r < (si32_t)0)
    {
        if(b < (si32_t)0)
        {
            r = r - b;
        }

        else
        {
            r = r + b;
        }
    }

    *result = r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Combined division + modulus *
 * ---------------------------------------------------------------------- */

si32_error_t si32_div_divmod_f(const si32_t a, const si32_t b, si32_t* const quot, si32_t* const rem)
{
    if((quot == SI32_NULL_PTR) || (rem == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if((a == SI32_I32_MIN) && (b == SI32_I32_NEG_ONE))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *quot = a / b;
    *rem = a % b;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Fused multiply-divide: (a * b) / c via
 * 64-bit intermediate * ---------------------------------------------------------------------- */

si32_error_t si32_div_muldiv_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result)
{
    si32_i64_t prod = (si32_i64_t)0;
    si32_i64_t q = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(c == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    prod = (si32_i64_t)a * (si32_i64_t)b;
    q = prod / (si32_i64_t)c;

    if((q > SI32_I64_BOUND_MAX) || (q < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)q;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Floor modulus: sign matches divisor *
 * ---------------------------------------------------------------------- */

si32_error_t si32_div_mod_floor_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_t r = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if((a == SI32_I32_MIN) && (b == SI32_I32_NEG_ONE))
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    r = a % b;
    if((r != (si32_t)0) && ((r ^ b) < (si32_t)0))
    {
        r += b;
    }

    *result = r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Combined Euclidean division + remainder *
 * ---------------------------------------------------------------------- */

si32_error_t si32_div_divmod_euclid_f(const si32_t a, const si32_t b, si32_t* const quot, si32_t* const rem)
{
    si32_error_t e1 = SI32_SUCCESS;
    si32_t q = (si32_t)0;
    si32_t r = (si32_t)0;

    if((quot == SI32_NULL_PTR) || (rem == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    e1 = si32_div_div_euclid_f(a, b, &q);
    if(e1 != SI32_SUCCESS)
    {
        return e1;
    }

    (void)si32_div_rem_euclid_f(a, b, &r);

    *quot = q;
    *rem = r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Exact division: error if remainder != 0 *
 * ---------------------------------------------------------------------- */

si32_error_t si32_div_div_exact_f(const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if((a == SI32_I32_MIN) && (b == SI32_I32_NEG_ONE))
    {
        return SI32_ERROR_OVERFLOW;
    }

    if((a % b) != (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = a / b;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Round-divide by power of two: a /
 * 2^shift, rounded to nearest * ---------------------------------------------------------------------- */

si32_error_t si32_div_round_div_pow2_f(const si32_t a, const si32_t shift, si32_t* const result)
{
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t ua = (si32_u32_t)0U;
    si32_u32_t half = (si32_u32_t)0U;
    si32_i64_t rounded = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((shift < (si32_t)0) || (shift > (si32_t)31))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(shift == (si32_t)0)
    {
        *result = a;
        return SI32_SUCCESS;
    }

    s = (si32_u32_t)shift;
    ua = (si32_u32_t)a;
    /* half = 2^(shift-1) for rounding */
    half = (si32_u32_t)1U << (s - 1U);

    /* Add half for rounding, then arithmetic shift */
    rounded = div_floor_div_pow2_i64(((si32_i64_t)a + (si32_i64_t)half), s);

    *result = (si32_t)rounded;
    (void)ua;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Truncating division rounding away from
 * zero * ---------------------------------------------------------------------- */

si32_error_t si32_div_div_trunc_away_f(const si32_t a, const si32_t b, si32_t* const result)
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

    if((a == SI32_I32_MIN) && (b == SI32_I32_NEG_ONE))
    {
        return SI32_ERROR_OVERFLOW;
    }

    q = a / b;
    r = a % b;

    /* If remainder non-zero, round away from zero */
    if(r != (si32_t)0)
    {
        /* increment magnitude of q */
        if((a >= (si32_t)0) == (b >= (si32_t)0))
        {
            /* Same sign: q was positive */
            q += (si32_t)1;
        }

        else
        {
            /* Opposite sign: q was negative */
            q -= (si32_t)1;
        }
    }

    *result = q;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * High 32 bits of 64-bit product *
 * ---------------------------------------------------------------------- */

si32_error_t si32_div_mul_high_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t prod = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    prod = (si32_i64_t)a * (si32_i64_t)b;
    *result = (si32_t)(si32_u32_t)((si32_u64_t)prod >> 32U);
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Ceiling-divide by power of two: ceil(a /
 * 2^shift) * ---------------------------------------------------------------------- */

si32_error_t si32_div_ceil_div_pow2_f(const si32_t a, const si32_t shift, si32_t* const result)
{
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t mask = (si32_u32_t)0U;
    si32_i64_t q = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((a < (si32_t)0) || (shift < (si32_t)0) || (shift > (si32_t)30))
    {
        return SI32_ERROR_DOMAIN;
    }

    if(shift == (si32_t)0)
    {
        *result = a;
        return SI32_SUCCESS;
    }

    s = (si32_u32_t)shift;
    mask = ((si32_u32_t)1U << s) - 1U;
    q = div_floor_div_pow2_i64((si32_i64_t)a, s);

    /* If any low bits were set, round up */
    if(((si32_u32_t)a & mask) != 0U)
    {
        q++;
    }

    *result = (si32_t)q;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Truncate down to nearest multiple of d *
 * ---------------------------------------------------------------------- */

si32_error_t si32_div_truncate_to_multiple_f(const si32_t a, const si32_t d, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(d == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if((a == SI32_I32_MIN) && (d == SI32_I32_NEG_ONE))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (a / d) * d;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Round up to nearest multiple of d (a >=
 * 0, d > 0) * ---------------------------------------------------------------------- */

si32_error_t si32_div_round_up_to_multiple_f(const si32_t a, const si32_t d, si32_t* const result)
{
    si32_i64_t sum = (si32_i64_t)0;
    si32_i64_t rounded = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(d <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    sum = (si32_i64_t)a + (si32_i64_t)d - 1;
    rounded = (sum / (si32_i64_t)d) * (si32_i64_t)d;

    if(rounded > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)rounded;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Modular multiplicative inverse via
 * iterative extended Euclidean algorithm * ---------------------------------------------------------------------- */

si32_error_t si32_div_mod_inverse_f(const si32_t a, const si32_t m, si32_t* const result)
{
    si32_i64_t old_r = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_i64_t old_s = (si32_i64_t)0;
    si32_i64_t s = (si32_i64_t)0;
    si32_i64_t quotient = (si32_i64_t)0;
    si32_i64_t tmp = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((m <= (si32_t)1) || (a < (si32_t)1) || (a >= m))
    {
        return SI32_ERROR_DOMAIN;
    }

    old_r = (si32_i64_t)a;
    r = (si32_i64_t)m;
    old_s = (si32_i64_t)1;
    s = (si32_i64_t)0;

    while(r != (si32_i64_t)0)
    {
        quotient = old_r / r;

        tmp = r;
        r = old_r - (quotient * r);
        old_r = tmp;

        tmp = s;
        s = old_s - (quotient * s);
        old_s = tmp;
    }

    if(old_r != (si32_i64_t)1)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* Normalise to [1, m-1] */
    if(old_s < (si32_i64_t)0)
    {
        old_s += (si32_i64_t)m;
    }

    *result = (si32_t)old_s;
    return SI32_SUCCESS;
}
