// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_fixed.c
 * @brief Implementation of si32_fixed.h -- Q16/Q15 fixed-point math (si32_fix_
 * @version 1.0.0
 * @date 2026-05-20
 * API).
 * Conventions:
 * Q16  : 1.0 = 65536  (16 fractional bits, stored in si32_t)
 * Q15  : 1.0 = 32768  (DSP saturating
 * mode)
 * Q24  : 1.0 = 16777216
 * Q8   : 1.0 = 256
 * Full-circle = 65536 in Q16 angular units (angle_q16)
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_fixed.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN ((si32_i64_t) - 2147483648LL)

/** @endcond */


SI32_ATTR_CONST static si32_t si32_fix_nonzero_guard_i32(const si32_t value)
{
    const si32_u32_t u_value = (si32_u32_t)value;
    const si32_u32_t nz = (u_value | ((si32_u32_t)0U - u_value)) >> 31U;
    const si32_u32_t guarded = u_value | (nz ^ 1U);

    return (si32_t)guarded;
}

SI32_ATTR_CONST static si32_i64_t si32_fix_pow2_i64(const si32_t shift)
{
    si32_i64_t factor = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    factor = (si32_i64_t)1;
    for(i = (si32_t)0; i < shift; i++)
    {
        factor *= (si32_i64_t)2;
    }

    return factor;
}

SI32_ATTR_CONST static si32_i64_t si32_fix_floor_div_pow2_i64(const si32_i64_t value, const si32_t shift)
{
    si32_i64_t divisor = (si32_i64_t)0;
    si32_i64_t quotient = (si32_i64_t)0;
    si32_i64_t remainder = (si32_i64_t)0;

    if(shift == (si32_t)0)
    {
        return value;
    }

    divisor = si32_fix_pow2_i64(shift);
    quotient = value / divisor;
    remainder = value % divisor;

    if((remainder != (si32_i64_t)0) && (value < (si32_i64_t)0))
    {
        quotient -= (si32_i64_t)1;
    }

    return quotient;
}

SI32_ATTR_CONST static si32_i64_t si32_fix_mul_pow2_i64(const si32_i64_t value, const si32_t shift)
{
    return value * si32_fix_pow2_i64(shift);
}

SI32_ATTR_CONST static si32_u64_t si32_fix_frac_q16_u64(const si32_t value)
{
    si32_i64_t remainder = (si32_i64_t)0;

    remainder = (si32_i64_t)value % (si32_i64_t)65536;
    if(remainder < (si32_i64_t)0)
    {
        remainder += (si32_i64_t)65536;
    }

    return (si32_u64_t)remainder;
}

SI32_ATTR_CONST static si32_t si32_fix_wrap_u16_i32(const si32_t value)
{
    return (si32_t)si32_fix_frac_q16_u64(value);
}

/** @cond INTERNAL */
/* Q16 constant: 1.0 */
#define Q16_ONE ((si32_i64_t)65536)
/* Q15 constant: 1.0 */
/** @endcond */
/* Q16 Pi (quarter circle = 16384) */

/* ------------------------------------------------------------------------- * Internal helpers *
 * ---------------------------------------------------------------------- */

/* Integer square root on 64-bit */
SI32_ATTR_CONST static si32_i64_t internal_isqrt64(const si32_i64_t n)
{
    si32_i64_t x0 = (si32_i64_t)0;
    si32_i64_t x1 = (si32_i64_t)0;

    if(n <= (si32_i64_t)0)
    {
        return (si32_i64_t)0;
    }

    x0 = n;
    x1 = (x0 + (si32_i64_t)1) / (si32_i64_t)2;

    while(x1 < x0)
    {
        x0 = x1;
        x1 = (x0 + (n / x0)) / (si32_i64_t)2;
    }

    return x0;
}

/** @brief Compute unsigned 64-bit absolute value of a signed 64-bit integer. */
SI32_ATTR_CONST static si32_u64_t internal_abs_u64_i64(const si32_i64_t value)
{
    return (value < (si32_i64_t)0) ? (si32_u64_t)(-value) : (si32_u64_t)value;
}

/** @brief Negate a 32-bit signed value via unsigned arithmetic. */
static si32_error_t internal_negate_i32(const si32_t value, si32_t* const result)
{
    si32_i64_t negated = (si32_i64_t)0;

    negated = -((si32_i64_t)value);
    if(negated > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)negated;
    return SI32_SUCCESS;
}

/* ========================================================================= * Q-format conversions *
 * ====================================================================== */

si32_error_t si32_fix_q16_to_q8_f(const si32_t a, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = si32_fix_floor_div_pow2_i64(((si32_i64_t)a + (si32_i64_t)128), (si32_t)8);

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_fix_q8_to_q16_f(const si32_t a)
{
    si32_u32_t shifted_u = (si32_u32_t)0U;

    shifted_u = ((si32_u32_t)a) << 8U;
    return (si32_t)shifted_u;
}

si32_error_t si32_fix_q16_to_q24_f(const si32_t a, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)a * (si32_i64_t)256;

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_fix_q24_to_q16_f(const si32_t a)
{
    /* Round: add 0.5 in Q24 before shifting */
    si32_i64_t r = si32_fix_floor_div_pow2_i64(((si32_i64_t)a + (si32_i64_t)128), (si32_t)8);
    return (si32_t)r;
}

si32_error_t si32_fix_qconv_f(const si32_t a, const si32_t q_in, const si32_t q_out, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    si32_i64_t shift_i64 = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((q_in < (si32_t)0) || (q_in > (si32_t)30) || (q_out < (si32_t)0) || (q_out > (si32_t)30))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    shift_i64 = (si32_i64_t)q_out - (si32_i64_t)q_in;

    if(shift_i64 == (si32_i64_t)0)
    {
        *result = a;
        return SI32_SUCCESS;
    }

    if(shift_i64 > (si32_i64_t)0)
    {
        si32_t shift = (si32_t)shift_i64;

        r = si32_fix_mul_pow2_i64((si32_i64_t)a, shift);

        if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }
    }

    else
    {
        si32_t abs_shift = (si32_t)(-shift_i64);
        si32_i64_t half = si32_fix_pow2_i64(abs_shift - (si32_t)1);
        /* Rounding: add half */
        r = si32_fix_floor_div_pow2_i64(((si32_i64_t)a + half), abs_shift);
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* ========================================================================= * Trigonometry -- CORDIC * * The unit
 * circle is divided into 65536 units (full circle). * The CORDIC algorithm operates on a quarter circle (0..16383). *
 * ====================================================================== */

/* CORDIC angle table: atan(2^-i) in Q16 units (full circle = 65536) */
static const si32_t cordic_atan_table[16] = {8192, 4836, 2555, 1297, 651, 326, 163, 81, 41, 20, 10, 5, 3, 1, 1, 0};

/** @cond INTERNAL */
/* CORDIC gain correction K (product of cos(atan(2^-i))) ~= 0.6073 * 65536 = 39797 */
#define CORDIC_GAIN_Q16 ((si32_t)39797)

/** @endcond */
/* Compute sin and cos via CORDIC for angle in [0, 16383] (one quadrant). */
static void cordic_sincos(si32_t angle_q16, si32_t* const s, si32_t* const c)
{
    si32_i64_t cx = (si32_i64_t)0;
    si32_i64_t cy = (si32_i64_t)0;
    si32_i64_t tx = (si32_i64_t)0;
    si32_i64_t ty = (si32_i64_t)0;
    si32_i64_t z = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    /* Start with (1, 0) pre-scaled by 1/K */
    cx = CORDIC_GAIN_Q16;
    cy = (si32_t)0;
    z = angle_q16;

    for(i = (si32_t)0; i < (si32_t)16; i++)
    {
        si32_i64_t cx_shift = si32_fix_floor_div_pow2_i64(cx, i);
        si32_i64_t cy_shift = si32_fix_floor_div_pow2_i64(cy, i);

        if(z >= (si32_i64_t)0)
        {
            tx = cx - cy_shift;
            ty = cy + cx_shift;
            z -= (si32_i64_t)cordic_atan_table[i];
        }

        else
        {
            tx = cx + cy_shift;
            ty = cy - cx_shift;
            z += (si32_i64_t)cordic_atan_table[i];
        }

        cx = tx;
        cy = ty;
    }

    *c = (si32_t)cx;
    *s = (si32_t)cy;
}

si32_error_t si32_fix_sincos_q16_f(const si32_t angle_q16, si32_t* const sin_q16, si32_t* const cos_q16)
{
    si32_t q = (si32_t)0;
    si32_t quadrant = (si32_t)0;
    si32_t reduced = (si32_t)0;
    si32_t s = (si32_t)0;
    si32_t c = (si32_t)0;

    if((sin_q16 == SI32_NULL_PTR) || (cos_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Normalise to [0, 65535] */
    q = si32_fix_wrap_u16_i32(angle_q16);
    /* Quadrant: 0=0..16383, 1=16384..32767, 2=32768..49151, 3=49152..65535 */
    quadrant = q / (si32_t)16384;
    reduced = q & (si32_t)0x3FFF;

    if(quadrant == (si32_t)0)
    {
        cordic_sincos(reduced, &s, &c);
    }

    else if(quadrant == (si32_t)1)
    {
        if(reduced == (si32_t)0)
        {
            s = (si32_t)65536;
            c = (si32_t)0;
        }
        else
        {
            cordic_sincos((si32_t)16384 - reduced, &s, &c);
            c = -c;
        }
    }

    else if(quadrant == (si32_t)2)
    {
        cordic_sincos(reduced, &s, &c);
        s = -s;
        c = -c;
    }

    else
    {
        if(reduced == (si32_t)0)
        {
            s = -(si32_t)65536;
            c = (si32_t)0;
        }
        else
        {
            cordic_sincos((si32_t)16384 - reduced, &s, &c);
            s = -s;
        }
    }

    *sin_q16 = s;
    *cos_q16 = c;
    return SI32_SUCCESS;
}

si32_error_t si32_fix_tan_q16_f(const si32_t angle_q16, si32_t* const result)
{
    si32_t s = (si32_t)0;
    si32_t c = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    (void)si32_fix_sincos_q16_f(angle_q16, &s, &c);

    if(c == (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (si32_t)((si32_i64_t)s * Q16_ONE / (si32_i64_t)c);
    return SI32_SUCCESS;
}

si32_error_t si32_fix_atan2_full_q16_f(const si32_t y, const si32_t x, si32_t* const result)
{
    /* CORDIC atan2 -- returns angle in [0, 65535] full circle units */
    si32_i64_t cx = (si32_i64_t)0;
    si32_i64_t cy = (si32_i64_t)0;
    si32_i64_t tx = (si32_i64_t)0;
    si32_i64_t ty = (si32_i64_t)0;
    si32_i64_t z = (si32_i64_t)0;
    si32_t i = (si32_t)0;
    si32_i64_t angle = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((x == (si32_t)0) && (y == (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    cx = x;
    cy = y;
    z = (si32_t)0;

    /* Rotate into the right half-plane */
    if(cx < (si32_t)0)
    {
        if(cy >= (si32_t)0)
        {
            cx = -cx;
            cy = -cy;
            z = (si32_t)32768; /* 180 degrees */
        }

        else
        {
            cx = -cx;
            cy = -cy;
            z = (si32_t)(-32768); /* -180 degrees */
        }
    }

    for(i = (si32_t)0; i < (si32_t)16; i++)
    {
        si32_i64_t cx_shift = si32_fix_floor_div_pow2_i64(cx, i);
        si32_i64_t cy_shift = si32_fix_floor_div_pow2_i64(cy, i);

        if(cy < (si32_i64_t)0)
        {
            tx = cx - cy_shift;
            ty = cy + cx_shift;
            z -= (si32_i64_t)cordic_atan_table[i];
        }

        else
        {
            tx = cx + cy_shift;
            ty = cy - cx_shift;
            z += (si32_i64_t)cordic_atan_table[i];
        }

        cx = tx;
        cy = ty;
    }

    /* Wrap to [0, 65535] */
    angle = z;
    *result = si32_fix_wrap_u16_i32((si32_t)angle);
    return SI32_SUCCESS;
}

/* asin via atan2(x, sqrt(1-x^2)), x_q16 in [-65536, 65536] */
si32_error_t si32_fix_asin_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_i64_t xn = (si32_i64_t)0;
    si32_i64_t cossq = (si32_i64_t)0;
    si32_i64_t cosn = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    xn = (si32_i64_t)x_q16;

    if((xn > Q16_ONE) || (xn < -Q16_ONE))
    {
        return SI32_ERROR_DOMAIN;
    }

    cossq = (Q16_ONE * Q16_ONE) - (xn * xn);
    cosn = internal_isqrt64(cossq);

    return si32_fix_atan2_full_q16_f((si32_t)xn, (si32_t)cosn, result);
}

si32_error_t si32_fix_acos_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_i64_t xn = (si32_i64_t)0;
    si32_i64_t sinsq = (si32_i64_t)0;
    si32_i64_t sinn = (si32_i64_t)0;
    si32_t raw = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    xn = (si32_i64_t)x_q16;

    if((xn > Q16_ONE) || (xn < -Q16_ONE))
    {
        return SI32_ERROR_DOMAIN;
    }

    sinsq = (Q16_ONE * Q16_ONE) - (xn * xn);
    sinn = internal_isqrt64(sinsq);

    raw = (si32_t)0;
    (void)si32_fix_atan2_full_q16_f((si32_t)sinn, (si32_t)xn, &raw);

    *result = raw;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_fix_deg_to_q16rad_f(const si32_t degrees)
{
    /* degrees * 65536 / 360 */
    return (si32_t)((si32_i64_t)degrees * (si32_i64_t)65536 / (si32_i64_t)360);
}

SI32_ATTR_CONST si32_t si32_fix_q16rad_to_deg_f(const si32_t rad_q16)
{
    return (si32_t)((((si32_i64_t)rad_q16 * (si32_i64_t)360) + (si32_i64_t)32768) / (si32_i64_t)65536);
}

/* ========================================================================= * Exponentials and logarithms *
 * ====================================================================== */

/** @cond INTERNAL */
/* ln(2) in Q16 = 45426 */
#define Q16_LN2 ((si32_t)45426)

/** @endcond */
/* * exp2_q16: computes 2^(x_q16 / 65536) returning result in Q16. * * Split x = integer_part.fractional_part. *
 * 2^int_part = left-shift; 2^frac use polynomial. * Polynomial for 2^f (f in [0,1)): *   2^f ~= 1 + 0.6931*f +
 * 0.2402*f^2 + 0.0554*f^3 *   In Q16: coefficients (a0=65536, a1=45426, a2=15734, a3=3629) */
si32_error_t si32_fix_exp2_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_i64_t xi = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_u64_t xf_q16 = (si32_u64_t)0U;
    si32_u64_t xf2_q16 = (si32_u64_t)0U;
    si32_u64_t xf3_q16 = (si32_u64_t)0U;
    si32_u64_t term1_u = (si32_u64_t)0U;
    si32_u64_t term2_u = (si32_u64_t)0U;
    si32_u64_t term3_u = (si32_u64_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Integer part */
    xi = si32_fix_floor_div_pow2_i64((si32_i64_t)x_q16, (si32_t)16);

    /* Fractional part in Q16 */
    xf_q16 = si32_fix_frac_q16_u64(x_q16);

    /* Overflow check: if xi >= 15, result > 32767*65536 -- too large */
    if(xi >= (si32_i64_t)15)
    {
        return SI32_ERROR_OVERFLOW;
    }

    /* Underflow: very negative exponents give 0 in Q16 */
    if(xi < (si32_i64_t)(-16))
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    /* Polynomial 2^f in Q16 */
    xf2_q16 = (xf_q16 * xf_q16) >> 16U;
    xf3_q16 = (xf2_q16 * xf_q16) >> 16U;
    term1_u = (45426ULL * xf_q16) >> 16U;
    term2_u = (15734ULL * xf2_q16) >> 16U;
    term3_u = (3629ULL * xf3_q16) >> 16U;
    r = (si32_i64_t)65536 + (si32_i64_t)term1_u + (si32_i64_t)term2_u + (si32_i64_t)term3_u;

    /* Apply integer part */
    if(xi >= (si32_i64_t)0)
    {
        r <<= (si32_u32_t)xi;
    }

    else
    {
        r >>= (si32_u32_t)(-xi);
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* * ln_q16: natural log of (x_q16 / 65536). * Result is in Q16. * Algorithm: range-reduce x to [1, 2), compute ln via
 * polynomial, * then add k * ln(2). */
si32_error_t si32_fix_ln_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_i64_t k = (si32_i64_t)0;
    si32_i64_t m = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_u64_t u_q16 = (si32_u64_t)0U;
    si32_u64_t u2_q16 = (si32_u64_t)0U;
    si32_u64_t u2_half_q16 = (si32_u64_t)0U;
    si32_u64_t u3_q16 = (si32_u64_t)0U;
    si32_u64_t u3_third_q16 = (si32_u64_t)0U;
    si32_u64_t u4_q16 = (si32_u64_t)0U;
    si32_u64_t u4_quarter_q16 = (si32_u64_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(x_q16 <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* Count integer bits to find k such that x_q16 = m * 2^k, m in [65536, 131071] */
    k = (si32_i64_t)0;
    m = (si32_i64_t)x_q16;

    while(m < (si32_i64_t)65536)
    {
        m <<= (si32_i64_t)1;
        k--;
    }

    while(m >= (si32_i64_t)131072)
    {
        m >>= (si32_i64_t)1;
        k++;
    }

    /* m is in [65536, 131071], represents value in [1, 2) */
    /* u = (m - 65536) / 65536 in Q16, range [0, 1) */
    u_q16 = internal_abs_u64_i64(m - (si32_i64_t)65536);

    /* ln(1+u) ~= u - u^2/2 + u^3/3 - u^4/4  for u in [0, 1) */
    /* All in Q16 arithmetic */
    u2_q16 = (u_q16 * u_q16) >> 16U;
    u3_q16 = (u2_q16 * u_q16) >> 16U;
    u4_q16 = (u3_q16 * u_q16) >> 16U;
    u2_half_q16 = u2_q16 / 2U;
    u3_third_q16 = u3_q16 / 3U;
    u4_quarter_q16 = u4_q16 / 4U;
    r = (si32_i64_t)u_q16;
    r -= (si32_i64_t)u2_half_q16;
    r += (si32_i64_t)u3_third_q16;
    r -= (si32_i64_t)u4_quarter_q16;

    /* Add k * ln(2). Result remains within si32_t bounds for valid x_q16 input range. */
    r += k * (si32_i64_t)Q16_LN2;

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_fix_log2_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_t ln_val = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(x_q16 <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    (void)si32_fix_ln_q16_f(x_q16, &ln_val);

    /* log2(x) = ln(x) / ln(2); ln(2) in Q16 = 45426 */
    *result = (si32_t)((si32_i64_t)ln_val * Q16_ONE / (si32_i64_t)Q16_LN2);
    return SI32_SUCCESS;
}

si32_error_t si32_fix_log10_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_t ln_val = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(x_q16 <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    (void)si32_fix_ln_q16_f(x_q16, &ln_val);

    /* log10(x) = ln(x) / ln(10); ln(10) in Q16 = 150902 */
    *result = (si32_t)((si32_i64_t)ln_val * Q16_ONE / (si32_i64_t)150902);
    return SI32_SUCCESS;
}

si32_error_t si32_fix_exp_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_i64_t x_log2_q16 = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* e^x = 2^(x / ln(2));  x/ln(2) in Q16 = x_q16 * 65536 / 45426 */
    x_log2_q16 = (si32_i64_t)x_q16 * Q16_ONE / (si32_i64_t)Q16_LN2;

    if((x_log2_q16 > SI32_I64_BOUND_MAX) || (x_log2_q16 < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    return si32_fix_exp2_q16_f((si32_t)x_log2_q16, result);
}

si32_error_t si32_fix_sqrt_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(x_q16 < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* sqrt(x_q16 / 65536) in Q16 = sqrt(x_q16 * 65536) */
    r = internal_isqrt64((si32_i64_t)x_q16 * Q16_ONE);

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_fix_recip_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(x_q16 == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    /* 1/x in Q16 = 65536^2 / x_q16 */
    r = Q16_ONE * Q16_ONE / (si32_i64_t)x_q16;

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_fix_rsqrt_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_t sqrt_val = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(x_q16 <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    (void)si32_fix_sqrt_q16_f(x_q16, &sqrt_val);

    return si32_fix_recip_q16_f(sqrt_val, result);
}

si32_error_t si32_fix_pow_q16_f(const si32_t base_q16, const si32_t exp_q16, si32_t* const result)
{
    si32_t ln_base = (si32_t)0;
    si32_i64_t ln_times_exp = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(base_q16 <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* pow(b, e) = exp(e * ln(b)) = exp2(e * log2(b)) */
    (void)si32_fix_ln_q16_f(base_q16, &ln_base);

    ln_times_exp = (si32_i64_t)exp_q16 * (si32_i64_t)ln_base / Q16_ONE;

    /* convert to log2 units: ln_times_exp / ln2 */
    ln_times_exp = ln_times_exp * Q16_ONE / (si32_i64_t)Q16_LN2;

    if((ln_times_exp > SI32_I64_BOUND_MAX) || (ln_times_exp < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    return si32_fix_exp2_q16_f((si32_t)ln_times_exp, result);
}

/* ========================================================================= * Q15 DSP operations *
 * ====================================================================== */

SI32_ATTR_CONST si32_t si32_fix_mul_q15_f(const si32_t a, const si32_t b)
{
    si32_i64_t r = (si32_i64_t)0;

    /* Special case: -1.0 * -1.0 must saturate to +1.0 in Q15 */
    if((a == (si32_t)(-32768)) && (b == (si32_t)(-32768)))
    {
        return (si32_t)32767;
    }

    r = si32_fix_floor_div_pow2_i64((((si32_i64_t)a * (si32_i64_t)b) + (si32_i64_t)16384), (si32_t)15);

    return (si32_t)r;
}

SI32_ATTR_CONST si32_t si32_fix_mac_q15_f(const si32_t acc, const si32_t a, const si32_t b)
{
    si32_i64_t prod = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;

    if((a == (si32_t)(-32768)) && (b == (si32_t)(-32768)))
    {
        prod = (si32_i64_t)32767;
    }

    else
    {
        prod = si32_fix_floor_div_pow2_i64((((si32_i64_t)a * (si32_i64_t)b) + (si32_i64_t)16384), (si32_t)15);
    }

    r = (si32_i64_t)acc + prod;

    if(r > (si32_i64_t)32767)
    {
        return (si32_t)32767;
    }

    if(r < (si32_i64_t)(-32768))
    {
        return (si32_t)(-32768);
    }

    return (si32_t)r;
}

si32_error_t si32_fix_normalize_q15_f(const si32_t value, si32_t* const normalized, si32_t* const exponent)
{
    si32_t v = (si32_t)0;
    si32_t exp_val = (si32_t)0;

    if((normalized == SI32_NULL_PTR) || (exponent == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value == (si32_t)0)
    {
        *normalized = (si32_t)0;
        *exponent = (si32_t)0;
        return SI32_SUCCESS;
    }

    v = value;
    exp_val = (si32_t)0;

    /* Scale down large positive values into [-32768, 32767] */
    while(v > (si32_t)32767)
    {
        v = v / (si32_t)2;
        exp_val++;
    }

    /* Scale down large negative values into [-32768, 32767] */
    while(v < (si32_t)(-32768))
    {
        const si32_i64_t mag = -((si32_i64_t)v);

        v = (si32_t)(-((mag + (si32_i64_t)1) / (si32_i64_t)2));
        exp_val++;
    }

    /* Scale up small values into Q15 normalized range [16384, 32767] or [-32768, -16385] */
    while(v < (si32_t)16384)
    {
        if(v <= (si32_t)(-16385))
        {
            break;
        }

        v = (si32_t)((si32_i64_t)v * (si32_i64_t)2);
        exp_val--;
    }

    *normalized = v;
    *exponent = exp_val;
    return SI32_SUCCESS;
}

/* ========================================================================= * Composite controllers *
 * ====================================================================== */

si32_error_t si32_fix_pid_step_q16_f(const si32_t setpoint, const si32_t measured, const si32_t kp_q16,
                                     const si32_t ki_q16, const si32_t kd_q16, si32_t* const integral,
                                     si32_t* const prev_error, si32_t* const output)
{
    si32_i64_t error = (si32_i64_t)0;
    si32_i64_t p_term = (si32_i64_t)0;
    si32_i64_t i_term = (si32_i64_t)0;
    si32_i64_t d_term = (si32_i64_t)0;
    si32_i64_t new_integral = (si32_i64_t)0;
    si32_i64_t out = (si32_i64_t)0;

    if((integral == SI32_NULL_PTR) || (prev_error == SI32_NULL_PTR) || (output == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    error = (si32_i64_t)setpoint - (si32_i64_t)measured;

    p_term = (si32_i64_t)kp_q16 * error / Q16_ONE;

    new_integral = (si32_i64_t)*integral + error;

    if(new_integral > SI32_I64_BOUND_MAX)
    {
        new_integral = SI32_I64_BOUND_MAX;
    }

    else if(new_integral < SI32_I64_BOUND_MIN)
    {
        new_integral = SI32_I64_BOUND_MIN;
    }
    else
    { /* no action required */
    }

    i_term = (si32_i64_t)ki_q16 * new_integral / Q16_ONE;
    d_term = (si32_i64_t)kd_q16 * (error - (si32_i64_t)*prev_error) / Q16_ONE;

    out = p_term + i_term + d_term;

    if((out > SI32_I64_BOUND_MAX) || (out < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *integral = (si32_t)new_integral;
    *prev_error = (si32_t)error;
    *output = (si32_t)out;
    return SI32_SUCCESS;
}

si32_error_t si32_fix_slope_q16_f(const si32_t dy, const si32_t dx, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(dx == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    r = (si32_i64_t)dy * Q16_ONE / (si32_i64_t)dx;

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_fix_hysteresis_q16_f(const si32_t state, const si32_t value, const si32_t lo_q16,
                                                 const si32_t hi_q16)
{
    if(state == (si32_t)0)
    {
        return (value >= hi_q16) ? (si32_t)1 : (si32_t)0;
    }


    return (value > lo_q16) ? (si32_t)1 : (si32_t)0;
}

/* ========================================================================= * Interpolation and clamping *
 * ====================================================================== */

si32_error_t si32_fix_lerp_q16_f(const si32_t a_q16, const si32_t b_q16, const si32_t t_q16, si32_t* const result)
{
    si32_i64_t t = (si32_i64_t)0;
    si32_i64_t one_t = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    t = (si32_i64_t)t_q16;
    if(t < (si32_i64_t)0)
    {
        t = (si32_i64_t)0;
    }

    if(t > Q16_ONE)
    {
        t = Q16_ONE;
    }

    one_t = Q16_ONE - t;
    r = ((one_t * (si32_i64_t)a_q16) + (t * (si32_i64_t)b_q16)) / Q16_ONE;

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_fix_smooth_step_q16_f(const si32_t t_q16, si32_t* const result)
{
    si32_i64_t t = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_u64_t t_q16_u = (si32_u64_t)0U;
    si32_u64_t t2_q16 = (si32_u64_t)0U;
    si32_u64_t t3_q16 = (si32_u64_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    t = (si32_i64_t)t_q16;
    if(t < (si32_i64_t)0)
    {
        t = (si32_i64_t)0;
    }

    if(t > Q16_ONE)
    {
        t = Q16_ONE;
    }

    /* 3t^2 - 2t^3, normalized to Q16 */
    t_q16_u = (si32_u64_t)t;
    t2_q16 = (t_q16_u * t_q16_u) >> 16U;
    t3_q16 = (t2_q16 * t_q16_u) >> 16U;
    r = (si32_i64_t)t2_q16 * (si32_i64_t)3;
    r -= (si32_i64_t)t3_q16 * (si32_i64_t)2;

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_fix_clamp_q16_f(const si32_t value, const si32_t lo, const si32_t hi, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(lo > hi)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(value < lo)
    {
        *result = lo;
    }

    else if(value > hi)
    {
        *result = hi;
    }

    else
    {
        *result = value;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_fix_clamp_mag_q16_f(const si32_t x_q16, const si32_t mag_q16, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(mag_q16 < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(x_q16 > mag_q16)
    {
        *result = mag_q16;
    }

    else if(x_q16 < -mag_q16)
    {
        *result = -mag_q16;
    }

    else
    {
        *result = x_q16;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_fix_bilinear_q16_f(const si32_t v00, const si32_t v10, const si32_t v01, const si32_t v11,
                                     const si32_t tx_q16, const si32_t ty_q16, si32_t* const result)
{
    si32_i64_t tx = (si32_i64_t)0;
    si32_i64_t ty = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_u64_t tx_u = (si32_u64_t)0U;
    si32_u64_t ty_u = (si32_u64_t)0U;
    si32_u64_t ox_q16 = (si32_u64_t)0U;
    si32_u64_t oy_q16 = (si32_u64_t)0U;
    si32_u64_t w00_q16 = (si32_u64_t)0U;
    si32_u64_t w10_q16 = (si32_u64_t)0U;
    si32_u64_t w01_q16 = (si32_u64_t)0U;
    si32_u64_t w11_q16 = (si32_u64_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    tx = (si32_i64_t)tx_q16;
    ty = (si32_i64_t)ty_q16;

    if(tx < (si32_i64_t)0)
    {
        tx = (si32_i64_t)0;
    }

    if(tx > Q16_ONE)
    {
        tx = Q16_ONE;
    }

    if(ty < (si32_i64_t)0)
    {
        ty = (si32_i64_t)0;
    }

    if(ty > Q16_ONE)
    {
        ty = Q16_ONE;
    }

    tx_u = (si32_u64_t)tx;
    ty_u = (si32_u64_t)ty;
    ox_q16 = (si32_u64_t)Q16_ONE - tx_u;
    oy_q16 = (si32_u64_t)Q16_ONE - ty_u;
    w00_q16 = (ox_q16 * oy_q16) >> 16U;
    w10_q16 = (tx_u * oy_q16) >> 16U;
    w01_q16 = (ox_q16 * ty_u) >> 16U;
    w11_q16 = (tx_u * ty_u) >> 16U;
    r = ((si32_i64_t)w00_q16 * (si32_i64_t)v00) + ((si32_i64_t)w10_q16 * (si32_i64_t)v10)
        + ((si32_i64_t)w01_q16 * (si32_i64_t)v01) + ((si32_i64_t)w11_q16 * (si32_i64_t)v11);
    r >>= 16U;

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_fix_wrap_unit_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_i64_t v = (si32_i64_t)0;
    si32_i64_t span = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Wrap to [-65536, +65536) */
    span = (si32_i64_t)131072; /* 2 * 65536 */
    v = (si32_i64_t)x_q16 % span;

    if(v >= Q16_ONE)
    {
        v -= span;
    }

    if(v < -Q16_ONE)
    {
        v += span;
    }

    *result = (si32_t)v;
    return SI32_SUCCESS;
}

/* ========================================================================= * Hyperbolic functions * sinh(x) = (e^x -
 * e^-x) / 2 * cosh(x) = (e^x + e^-x) / 2 * tanh(x) = sinh(x) / cosh(x) *
 * ====================================================================== */

si32_error_t si32_fix_sinh_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_t ep = (si32_t)0;
    si32_t em = (si32_t)0;
    si32_t neg_x_q16 = (si32_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_error_t e = SI32_SUCCESS;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    e = internal_negate_i32(x_q16, &neg_x_q16);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    e = si32_fix_exp_q16_f(x_q16, &ep);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    e = si32_fix_exp_q16_f(neg_x_q16, &em);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    r = ((si32_i64_t)ep - (si32_i64_t)em) / (si32_i64_t)2;

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_fix_cosh_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_t ep = (si32_t)0;
    si32_t em = (si32_t)0;
    si32_t neg_x_q16 = (si32_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_error_t e = SI32_SUCCESS;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    e = internal_negate_i32(x_q16, &neg_x_q16);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    e = si32_fix_exp_q16_f(x_q16, &ep);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    e = si32_fix_exp_q16_f(neg_x_q16, &em);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    r = ((si32_i64_t)ep + (si32_i64_t)em) / (si32_i64_t)2;

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_fix_tanh_q16_f(const si32_t x_q16, si32_t* const result)
{
    si32_t s = (si32_t)0;
    si32_t c = (si32_t)1;
    si32_i64_t denom = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_error_t e = SI32_SUCCESS;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    e = si32_fix_sinh_q16_f(x_q16, &s);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    (void)si32_fix_cosh_q16_f(x_q16, &c);

    denom = (si32_i64_t)si32_fix_nonzero_guard_i32(c);
    r = (si32_i64_t)s * Q16_ONE / denom;

    *result = (si32_t)r;
    return SI32_SUCCESS;
}
