// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_decimal.c
 * @brief Base-10 scaled integer decimal arithmetic.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_decimal.h"
#include "si32_types.h"

/** @cond INTERNAL */


/* Internal helper: compute 10^n for n in [0..9] */
SI32_ATTR_CONST static si32_t dec_pow10(const si32_t n)
{
    static const si32_t pow10[10] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000};
    if(n > 9)
    {
        return (si32_t)0;
    }

    return pow10[(si32_u32_t)n];
}

/* Internal: align two decimals to a common scale, returning scale and both unscaled values */
static si32_error_t dec_align(const si32_decimal_t left, const si32_decimal_t right, si32_t* const l, si32_t* const r,
                              si32_t* const s)
{
    si32_t diff = (si32_t)0;
    if(left.scale == right.scale)
    {
        *l = left.unscaled;
        *r = right.unscaled;
        *s = left.scale;
        return SI32_SUCCESS;
    }

    diff = left.scale - right.scale;
    if(diff > 0)
    {
        /* left has more decimal places -- multiply right */
        if(diff > 9)
        {
            return SI32_ERROR_OVERFLOW;
        }
        {
            si32_i64_t rv = (si32_i64_t)right.unscaled * dec_pow10(diff);
            if((rv > (si32_i64_t)2147483647) || (rv < -(si32_i64_t)2147483647 - 1))
            {
                return SI32_ERROR_OVERFLOW;
            }

            *r = (si32_t)rv;
        }

        *l = left.unscaled;
        *s = left.scale;
    }

    else
    {
        if(-diff > 9)
        {
            return SI32_ERROR_OVERFLOW;
        }
        {
            si32_i64_t lv = (si32_i64_t)left.unscaled * dec_pow10(-diff);
            if((lv > (si32_i64_t)2147483647) || (lv < -(si32_i64_t)2147483647 - 1))
            {
                return SI32_ERROR_OVERFLOW;
            }

            *l = (si32_t)lv;
        }

        *r = right.unscaled;
        *s = right.scale;
    }

    return SI32_SUCCESS;
}

/** @endcond */


si32_error_t si32_dec_make_f(const si32_t unscaled, const si32_t scale, si32_decimal_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(scale < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    result->unscaled = unscaled;
    result->scale = scale;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_normalize_f(const si32_decimal_t value, si32_decimal_t* const result)
{
    si32_t m = (si32_t)0;
    si32_t s = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    m = value.unscaled;
    s = value.scale;
    while(s > 0)
    {
        if((m % 10) != 0)
        {
            break;
        }

        m /= 10;
        s--;
    }

    result->unscaled = m;
    result->scale = s;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_rescale_f(const si32_decimal_t value, const si32_t target_scale, si32_decimal_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(target_scale < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(value.scale == target_scale)
    {
        *result = value;
        return SI32_SUCCESS;
    }

    if(target_scale > value.scale)
    {
        si32_t diff = target_scale - value.scale;
        si32_i64_t m = (si32_i64_t)0;
        if(diff > 9)
        {
            return SI32_ERROR_OVERFLOW;
        }

        m = (si32_i64_t)value.unscaled * dec_pow10(diff);
        if((m > (si32_i64_t)2147483647) || (m < -(si32_i64_t)2147483647 - 1))
        {
            return SI32_ERROR_OVERFLOW;
        }

        result->unscaled = (si32_t)m;
        result->scale = target_scale;
    }

    else
    {
        si32_t diff = value.scale - target_scale;
        si32_t p = (si32_t)0;
        p = dec_pow10(diff);
        if(p == (si32_t)0)
        {
            return SI32_ERROR_DOMAIN;
        }
        result->unscaled = value.unscaled / p;
        result->scale = target_scale;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_dec_add_f(const si32_decimal_t left, const si32_decimal_t right, si32_decimal_t* const result)
{
    si32_t l = (si32_t)0;
    si32_t r = (si32_t)0;
    si32_t s = (si32_t)0;
    si32_i64_t sum = (si32_i64_t)0;
    si32_error_t err = SI32_SUCCESS;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    err = dec_align(left, right, &l, &r, &s);
    if(err != SI32_SUCCESS)
    {
        return err;
    }

    sum = (si32_i64_t)l + r;
    if((sum > (si32_i64_t)2147483647) || (sum < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->unscaled = (si32_t)sum;
    result->scale = s;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_sub_f(const si32_decimal_t left, const si32_decimal_t right, si32_decimal_t* const result)
{
    si32_t l = (si32_t)0;
    si32_t r = (si32_t)0;
    si32_t s = (si32_t)0;
    si32_i64_t diff = (si32_i64_t)0;
    si32_error_t err = SI32_SUCCESS;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    err = dec_align(left, right, &l, &r, &s);
    if(err != SI32_SUCCESS)
    {
        return err;
    }

    diff = (si32_i64_t)l - r;
    if((diff > (si32_i64_t)2147483647) || (diff < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->unscaled = (si32_t)diff;
    result->scale = s;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_mul_f(const si32_decimal_t left, const si32_decimal_t right, si32_decimal_t* const result)
{
    si32_i64_t prod = (si32_i64_t)0;
    si32_t new_scale = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    prod = (si32_i64_t)left.unscaled * right.unscaled;
    if((prod > (si32_i64_t)2147483647) || (prod < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    new_scale = left.scale + right.scale;
    if(new_scale < (si32_t)0)
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->unscaled = (si32_t)prod;
    result->scale = new_scale;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_div_f(const si32_decimal_t left, const si32_decimal_t right, const si32_t target_scale,
                            si32_decimal_t* const result)
{
    si32_i64_t num = (si32_i64_t)0;
    si32_t scale_diff = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(right.unscaled == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if(target_scale < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* result_scale = left.scale - right.scale + target_scale adjustments */
    scale_diff = target_scale - (left.scale - right.scale);
    if(scale_diff > 0)
    {
        si32_i64_t lv = (si32_i64_t)0;
        if(scale_diff > 9)
        {
            return SI32_ERROR_OVERFLOW;
        }

        lv = (si32_i64_t)left.unscaled * dec_pow10(scale_diff);
        if((lv > (si32_i64_t)2147483647 * 10) || (lv < -(si32_i64_t)2147483647 * 10))
        {
            return SI32_ERROR_OVERFLOW;
        }

        num = lv;
    }

    else
    {
        num = (si32_i64_t)left.unscaled;
    }

    num /= (si32_i64_t)right.unscaled;
    if((num > (si32_i64_t)2147483647) || (num < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->unscaled = (si32_t)num;
    result->scale = target_scale;
    return SI32_SUCCESS;
}

/* Internal: truncate to target_scale, returning remainder for rounding */
static si32_error_t dec_trunc(const si32_decimal_t value, const si32_t target_scale, si32_t* const trunc_unscaled,
                              si32_t* const remainder, si32_t* const divisor)
{
    si32_t diff = (si32_t)0;
    if(target_scale < 0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(value.scale <= target_scale)
    {
        *trunc_unscaled = value.unscaled;
        *remainder = 0;
        *divisor = 1;
        return SI32_SUCCESS;
    }

    diff = value.scale - target_scale;
    *divisor = dec_pow10(diff);
    if(*divisor == (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }
    *trunc_unscaled = value.unscaled / *divisor;
    *remainder = value.unscaled - (*trunc_unscaled * *divisor);
    return SI32_SUCCESS;
}

static si32_t dec_collect_reversed_digits(si32_u32_t magnitude, const si32_t scale, char* const tmp)
{
    si32_u32_t mag_v = magnitude;
    si32_t len = 0;

    if(mag_v == 0U)
    {
        tmp[len] = '0';
        len++;
    }

    while(mag_v > 0U)
    {
        tmp[len] = (char)('0' + (mag_v % 10U));
        len++;
        mag_v /= 10U;
    }

    while(len <= scale)
    {
        tmp[len] = '0';
        len++;
    }

    return len;
}

static si32_error_t dec_write_scaled_text(const char* const tmp, const si32_t len, const si32_t scale,
                                          const si32_bool_t negative, char* const buffer, const si32_t buffer_size,
                                          si32_t* const written)
{
    si32_t dst = 0;
    si32_t i = (si32_t)0;
    si32_t total = len + ((scale > 0) ? 1 : 0) + ((negative == SI32_TRUE) ? 1 : 0);

    if(total >= buffer_size)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(negative == SI32_TRUE)
    {
        buffer[dst] = '-';
        dst++;
    }

    for(i = len; i > (si32_t)0; i--)
    {
        si32_t src = i - (si32_t)1;

        if((scale > 0) && ((len - i) == (len - scale)))
        {
            buffer[dst] = '.';
            dst++;
        }

        buffer[dst] = tmp[(si32_u32_t)src];
        dst++;
    }

    buffer[(si32_u32_t)dst] = '\0';
    *written = dst;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_round_floor_f(const si32_decimal_t value, const si32_t target_scale, si32_decimal_t* const result)
{
    si32_t q = 0;
    si32_t rem = 0;
    si32_t div = 1;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_error_t trunc_err = dec_trunc(value, target_scale, &q, &rem, &div);
        if(trunc_err != SI32_SUCCESS)
        {
            return trunc_err;
        }
    }
    /* floor: if negative and there is a remainder, decrement */
    if((value.unscaled < 0) && (rem != 0))
    {
        q--;
    }

    result->unscaled = q;
    result->scale = target_scale;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_round_ceil_f(const si32_decimal_t value, const si32_t target_scale, si32_decimal_t* const result)
{
    si32_t q = 0;
    si32_t rem = 0;
    si32_t div = 1;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_error_t trunc_err = dec_trunc(value, target_scale, &q, &rem, &div);
        if(trunc_err != SI32_SUCCESS)
        {
            return trunc_err;
        }
    }
    if((value.unscaled > 0) && (rem != 0))
    {
        q++;
    }

    result->unscaled = q;
    result->scale = target_scale;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_round_half_up_f(const si32_decimal_t value, const si32_t target_scale,
                                      si32_decimal_t* const result)
{
    si32_t q = 0;
    si32_t rem = 0;
    si32_t div = 1;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_error_t trunc_err = dec_trunc(value, target_scale, &q, &rem, &div);
        if(trunc_err != SI32_SUCCESS)
        {
            return trunc_err;
        }
    }
    if(rem < 0)
    {
        rem = -rem;
    }

    if((rem * 2) > div)
    {
        q += (value.unscaled >= 0) ? 1 : -1;
    }
    else if((rem * 2) == div)
    {
        if(value.unscaled >= (si32_t)0)
        {
            q += (si32_t)1; /* half-up: toward +infinity; positive values round up */
        }
        /* negative values: truncation already yields the value closer to +infinity */
    }
    else
    { /* no action required */
    }

    result->unscaled = q;
    result->scale = target_scale;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_round_half_away_f(const si32_decimal_t value, const si32_t target_scale,
                                        si32_decimal_t* const result)
{
    si32_t q = 0;
    si32_t rem = 0;
    si32_t div = 1;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_error_t trunc_err = dec_trunc(value, target_scale, &q, &rem, &div);
        if(trunc_err != SI32_SUCCESS)
        {
            return trunc_err;
        }
    }
    if(rem < 0)
    {
        rem = -rem;
    }

    if((rem * 2) >= div)
    {
        q += (value.unscaled >= 0) ? 1 : -1;
    }

    result->unscaled = q;
    result->scale = target_scale;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_round_bankers_f(const si32_decimal_t value, const si32_t target_scale,
                                      si32_decimal_t* const result)
{
    si32_t q = 0;
    si32_t rem = 0;
    si32_t div = 1;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_error_t trunc_err = dec_trunc(value, target_scale, &q, &rem, &div);
        if(trunc_err != SI32_SUCCESS)
        {
            return trunc_err;
        }
    }
    {
        si32_t ar = (rem < 0) ? -rem : rem;
        if((ar * 2) > div)
        {
            q += (value.unscaled >= 0) ? 1 : -1;
        }

        else if((ar * 2) == div)
        {
            /* Half: round to even */
            if((q & 1) != 0)
            {
                q += (value.unscaled >= 0) ? 1 : -1;
            }
        }
        else
        { /* no action required */
        }
    }

    result->unscaled = q;
    result->scale = target_scale;
    return SI32_SUCCESS;
}

static si32_error_t internal_dec_scan_integral_f(const char* const p_start, si32_t* const out_val,
                                                 const char** const out_end)
{
    const char* p = p_start;
    si32_t v = 0;
    while(*p >= '0')
    {
        si32_i64_t next = (si32_i64_t)0;
        if(*p > '9')
        {
            break;
        }
        next = ((si32_i64_t)v * 10) + (*p - '0');
        if(next > (si32_i64_t)2147483647)
        {
            return SI32_ERROR_OVERFLOW;
        }
        v = (si32_t)next;
        p++;
    }
    *out_val = v;
    *out_end = p;
    return SI32_SUCCESS;
}

static si32_error_t internal_dec_scan_frac_f(const char* const p_start, si32_t* const out_frac, si32_t* const out_scale,
                                             const char** const out_end)
{
    const char* p = p_start;
    si32_t frac = 0;
    si32_t scale = 0;
    while(*p >= '0')
    {
        si32_i64_t next = (si32_i64_t)0;
        if(*p > '9')
        {
            break;
        }
        if(scale >= 9)
        {
            return SI32_ERROR_OVERFLOW;
        }
        next = ((si32_i64_t)frac * 10) + (*p - '0');
        frac = (si32_t)next;
        scale++;
        p++;
    }
    *out_frac = frac;
    *out_scale = scale;
    *out_end = p;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_from_str_f(const char* const text, si32_decimal_t* const result)
{
    const char* p = text;
    si32_t sign = 1;
    si32_t integral = 0;
    si32_t frac = 0;
    si32_t scale = 0;
    si32_error_t err = SI32_SUCCESS;
    if((text == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(*p == '-')
    {
        sign = -1;
        p++;
    }
    else if(*p == '+')
    {
        p++;
    }
    else
    { /* no action required */
    }

    err = internal_dec_scan_integral_f(p, &integral, &p);
    if(err != SI32_SUCCESS)
    {
        return err;
    }

    if(*p == '.')
    {
        p++;
        err = internal_dec_scan_frac_f(p, &frac, &scale, &p);
        if(err != SI32_SUCCESS)
        {
            return err;
        }
    }

    if(*p != '\0')
    {
        return SI32_ERROR_INVALID_FORMAT;
    }

    {
        si32_i64_t usc = ((si32_i64_t)integral * dec_pow10(scale)) + frac;
        if(usc > (si32_i64_t)2147483647)
        {
            return SI32_ERROR_OVERFLOW;
        }

        result->unscaled = (sign * (si32_t)usc);
        result->scale = scale;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_dec_to_str_f(const si32_decimal_t value, char* const buffer, const si32_t buffer_size,
                               si32_t* const written)
{
    si32_u32_t magnitude = (si32_u32_t)0U;
    si32_t s = (si32_t)0;
    si32_t len = (si32_t)0;
    si32_bool_t negative = SI32_FALSE;
    char tmp[24];
    if((buffer == SI32_NULL_PTR) || (written == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(buffer_size <= (si32_t)1)
    {
        return SI32_ERROR_OVERFLOW;
    }

    s = value.scale;
    negative = (value.unscaled < 0) ? SI32_TRUE : SI32_FALSE;
    magnitude = (negative == SI32_TRUE) ? ((si32_u32_t)0U - (si32_u32_t)value.unscaled) : (si32_u32_t)value.unscaled;

    len = dec_collect_reversed_digits(magnitude, s, tmp);
    return dec_write_scaled_text(tmp, len, s, negative, buffer, buffer_size, written);
}

si32_error_t si32_dec_mul_pow10_f(const si32_decimal_t value, const si32_t exponent, si32_decimal_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(exponent >= 0)
    {
        si32_t new_scale = value.scale - exponent;
        if(new_scale < 0)
        {
            si32_i64_t m = (si32_i64_t)0;
            if(-new_scale > 9)
            {
                return SI32_ERROR_OVERFLOW;
            }

            m = (si32_i64_t)value.unscaled * dec_pow10(-new_scale);
            if((m > (si32_i64_t)2147483647) || (m < -(si32_i64_t)2147483647 - 1))
            {
                return SI32_ERROR_OVERFLOW;
            }

            result->unscaled = (si32_t)m;
            result->scale = 0;
        }

        else
        {
            result->unscaled = value.unscaled;
            result->scale = new_scale;
        }
    }

    else
    {
        si32_t new_scale = value.scale + (-exponent);
        result->unscaled = value.unscaled;
        result->scale = new_scale;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_dec_tax_bps_f(const si32_decimal_t net, const si32_t bps, si32_decimal_t* const result)
{
    si32_i64_t tax = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* tax = net * bps / 10000 */
    tax = ((si32_i64_t)net.unscaled * bps) / (si32_i64_t)10000;
    if((tax > (si32_i64_t)2147483647) || (tax < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->unscaled = (si32_t)tax;
    result->scale = net.scale;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_interest_simple_f(const si32_decimal_t principal, const si32_t rate_bps, const si32_t periods,
                                        si32_decimal_t* const result)
{
    si32_i64_t interest = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* interest = principal * rate_bps * periods / 10000 */
    interest = ((si32_i64_t)principal.unscaled * rate_bps * periods) / (si32_i64_t)10000;
    if((interest > (si32_i64_t)2147483647) || (interest < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->unscaled = (si32_t)interest;
    result->scale = principal.scale;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_compare_f(const si32_decimal_t left, const si32_decimal_t right, si32_comparison_t* const result)
{
    si32_t l = (si32_t)0;
    si32_t r = (si32_t)0;
    si32_t s = (si32_t)0;
    si32_error_t err = SI32_SUCCESS;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    err = dec_align(left, right, &l, &r, &s);
    if(err != SI32_SUCCESS)
    {
        return err;
    }

    if(l < r)
    {
        *result = SI32_LESS;
    }

    else if(l > r)
    {
        *result = SI32_GREATER;
    }

    else
    {
        *result = SI32_EQUAL;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_dec_abs_f(const si32_decimal_t value, si32_decimal_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value.unscaled == (-2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->unscaled = (value.unscaled < 0) ? (si32_t)(-((si32_i64_t)value.unscaled)) : value.unscaled;
    result->scale = value.scale;
    return SI32_SUCCESS;
}

si32_error_t si32_dec_neg_f(const si32_decimal_t value, si32_decimal_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value.unscaled == (-2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->unscaled = (si32_t)(-((si32_i64_t)value.unscaled));
    result->scale = value.scale;
    return SI32_SUCCESS;
}
