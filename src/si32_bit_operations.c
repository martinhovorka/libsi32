// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_bit_operations.c
 * @brief Implementation of si32_bit_operations.h -- bit counting, field ops,
 * @version 1.0.0
 * @date 2026-05-15
 * scatter/gather, and miscellaneous bit tricks.
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_bit_operations.h"
#include "si32_types.h"

/** @cond INTERNAL */


/* ------------------------------------------------------------------------- * Internal helper: portable popcount
 * without <string.h> or built-ins * ---------------------------------------------------------------------- */
SI32_ATTR_CONST static si32_t internal_popcount(const si32_u32_t v)
{
    si32_u32_t x = v;
    si32_u32_t count_u32 = (si32_u32_t)0U;
    x = x - ((x >> 1U) & 0x55555555U);
    x = (x & 0x33333333U) + ((x >> 2U) & 0x33333333U);
    x = (x + (x >> 4U)) & 0x0F0F0F0FU;
    x = x * 0x01010101U;
    count_u32 = x >> 24U;
    return (si32_t)count_u32;
}

/** @endcond */


SI32_ATTR_CONST static si32_t bit_u32_to_i32(const si32_u32_t value)
{
    return (si32_t)value;
}

SI32_ATTR_CONST static si32_bit_t bit_u32_to_bit(const si32_u32_t value)
{
    si32_u32_t bit = value & 1U;
    return (si32_bit_t)bit;
}

/* ------------------------------------------------------------------------- * Bit-counting *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bit_popcount_f(const si32_t a)
{
    return internal_popcount((si32_u32_t)a);
}

SI32_ATTR_CONST si32_t si32_bit_count_zeros_f(const si32_t a)
{
    return (si32_t)32 - internal_popcount((si32_u32_t)a);
}

SI32_ATTR_CONST si32_t si32_bit_leading_zeros_f(const si32_t a)
{
    si32_u32_t v = (si32_u32_t)a;
    si32_t n = (si32_t)0;

    if(v == 0U)
    {
        return (si32_t)32;
    }

    n = (si32_t)0;
    if((v & 0xFFFF0000U) == 0U)
    {
        n += (si32_t)16;
        v <<= 16U;
    }

    if((v & 0xFF000000U) == 0U)
    {
        n += (si32_t)8;
        v <<= 8U;
    }

    if((v & 0xF0000000U) == 0U)
    {
        n += (si32_t)4;
        v <<= 4U;
    }

    if((v & 0xC0000000U) == 0U)
    {
        n += (si32_t)2;
        v <<= 2U;
    }

    if((v & 0x80000000U) == 0U)
    {
        n += (si32_t)1;
    }

    return n;
}

SI32_ATTR_CONST si32_t si32_bit_leading_ones_f(const si32_t a)
{
    return si32_bit_leading_zeros_f(~a);
}

SI32_ATTR_CONST si32_t si32_bit_clrsb_f(const si32_t a)
{
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t transitioned = (si32_u32_t)0U;
    /* CLRSB = leading_zeros of (a ^ (a << 1)) - 1, clamped */
    si32_t lz = (si32_t)0;

    transitioned = ua ^ (ua << 1U);
    lz = si32_bit_leading_zeros_f((si32_t)transitioned);
    return (lz > (si32_t)0) ? (lz - (si32_t)1) : (si32_t)0;
}

SI32_ATTR_CONST si32_t si32_bit_ctz_f(const si32_t a)
{
    si32_u32_t v = (si32_u32_t)a;

    if(v == 0U)
    {
        return (si32_t)32;
    }

    /* Isolate lowest set bit then count its position */
    return internal_popcount((v & (~v + 1U)) - 1U);
}

SI32_ATTR_CONST si32_t si32_bit_trailing_ones_f(const si32_t a)
{
    return si32_bit_ctz_f(~a);
}

SI32_ATTR_CONST si32_t si32_bit_first_leading_zero_f(const si32_t a)
{
    si32_t lz = si32_bit_leading_zeros_f(~a);
    /* If no leading zeros in ~a, there are no zero bits in a (a == -1) */
    return (a == (si32_t)-1) ? (si32_t)0 : (lz + (si32_t)1);
}

SI32_ATTR_CONST si32_t si32_bit_first_leading_one_f(const si32_t a)
{
    si32_t lz = si32_bit_leading_zeros_f(a);
    return (a == (si32_t)0) ? (si32_t)0 : (lz + (si32_t)1);
}

SI32_ATTR_CONST si32_t si32_bit_first_trailing_zero_f(const si32_t a)
{
    si32_t tz = si32_bit_ctz_f(~a);
    return (a == (si32_t)-1) ? (si32_t)0 : (tz + (si32_t)1);
}

SI32_ATTR_CONST si32_t si32_bit_first_trailing_one_f(const si32_t a)
{
    si32_t tz = si32_bit_ctz_f(a);
    return (a == (si32_t)0) ? (si32_t)0 : (tz + (si32_t)1);
}

SI32_ATTR_CONST si32_t si32_bit_hamming_distance_f(const si32_t a, const si32_t b)
{
    si32_u32_t diff = (si32_u32_t)a ^ (si32_u32_t)b;
    return si32_bit_popcount_f((si32_t)diff);
}

SI32_ATTR_CONST si32_t si32_bit_bit_transitions_f(const si32_t a)
{
    si32_u32_t ua = (si32_u32_t)a;
    return internal_popcount(ua ^ (ua >> 1U));
}

/* ------------------------------------------------------------------------- * Bit get / set / clear / toggle *
 * ---------------------------------------------------------------------- */

si32_error_t si32_bit_bit_get_f(const si32_t a, const si32_t pos, si32_bit_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    {
        si32_u32_t bit = ((si32_u32_t)a >> (si32_u32_t)pos) & 1U;
        *result = bit_u32_to_bit(bit);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_bit_bit_set_f(const si32_t a, const si32_t pos, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    {
        si32_u32_t updated = (si32_u32_t)a | ((si32_u32_t)1U << (si32_u32_t)pos);
        *result = bit_u32_to_i32(updated);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_bit_bit_clear_f(const si32_t a, const si32_t pos, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    {
        si32_u32_t updated = (si32_u32_t)a & ~((si32_u32_t)1U << (si32_u32_t)pos);
        *result = bit_u32_to_i32(updated);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_bit_bit_toggle_f(const si32_t a, const si32_t pos, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    {
        si32_u32_t updated = (si32_u32_t)a ^ ((si32_u32_t)1U << (si32_u32_t)pos);
        *result = bit_u32_to_i32(updated);
    }
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Bit-field extraction / insertion *
 * ---------------------------------------------------------------------- */

si32_error_t si32_bit_bit_field_get_f(const si32_t a, const si32_t pos, const si32_t width, si32_t* const result)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31) || (width < (si32_t)1) || (width > (si32_t)32)
       || ((pos + width) > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    s = (si32_u32_t)pos;
    w = (si32_u32_t)width;
    mask = (w == 32U) ? ~0U : (((si32_u32_t)1U << w) - 1U);
    {
        si32_u32_t field = ((si32_u32_t)a >> s) & mask;
        *result = bit_u32_to_i32(field);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_bit_bit_field_get_signed_f(const si32_t a, const si32_t pos, const si32_t width, si32_t* const result)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;
    si32_u32_t raw = (si32_u32_t)0U;
    si32_u32_t sign_bit = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31) || (width < (si32_t)1) || (width > (si32_t)32)
       || ((pos + width) > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    s = (si32_u32_t)pos;
    w = (si32_u32_t)width;
    mask = (w == 32U) ? ~0U : (((si32_u32_t)1U << w) - 1U);
    raw = ((si32_u32_t)a >> s) & mask;
    sign_bit = (si32_u32_t)1U << (w - 1U);

    /* Sign-extend: if top bit of field is set, fill upper bits with 1 */
    if((raw & sign_bit) != 0U)
    {
        raw |= ~mask;
    }

    *result = (si32_t)raw;
    return SI32_SUCCESS;
}

si32_error_t si32_bit_bit_field_set_f(const si32_t a, const si32_t pos, const si32_t width, const si32_t value,
                                      si32_t* const result)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31) || (width < (si32_t)1) || (width > (si32_t)32)
       || ((pos + width) > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    s = (si32_u32_t)pos;
    w = (si32_u32_t)width;
    mask = (w == 32U) ? ~0U : (((si32_u32_t)1U << w) - 1U);

    {
        si32_u32_t updated = ((si32_u32_t)a & ~(mask << s)) | (((si32_u32_t)value & mask) << s);
        *result = bit_u32_to_i32(updated);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_bit_bit_field_set_signed_f(const si32_t a, const si32_t pos, const si32_t width, const si32_t value,
                                             si32_t* const result)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;
    si32_u64_t limit = (si32_u64_t)0U;
    si32_i64_t min_val = (si32_i64_t)0;
    si32_i64_t max_val = (si32_i64_t)0;
    si32_i64_t value64 = (si32_i64_t)0;
    si32_u64_t span = (si32_u64_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31) || (width < (si32_t)1) || (width > (si32_t)32)
       || ((pos + width) > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    /* Validate that the signed value fits in width bits */
    if(width < (si32_t)32)
    {
        si32_t width_minus_one = (si32_t)0;
        si32_u64_t limit_minus_one = (si32_u64_t)0U;
        si32_i64_t span_i64 = (si32_i64_t)0;
        si32_i64_t offset_i64 = (si32_i64_t)0;

        value64 = (si32_i64_t)value;
        width_minus_one = width - (si32_t)1;
        limit = (si32_u64_t)1U << (si32_u32_t)width_minus_one;
        min_val = -(si32_i64_t)limit;
        limit_minus_one = limit - 1U;
        max_val = (si32_i64_t)limit_minus_one;
        span_i64 = max_val - min_val;
        span = (si32_u64_t)span_i64;
        offset_i64 = value64 - min_val;
        if((si32_u64_t)offset_i64 > span)
        {
            return SI32_ERROR_INVALID_ARGUMENT;
        }
    }

    s = (si32_u32_t)pos;
    w = (si32_u32_t)width;
    mask = (w == 32U) ? ~0U : (((si32_u32_t)1U << w) - 1U);

    {
        si32_u32_t updated = ((si32_u32_t)a & ~(mask << s)) | (((si32_u32_t)value & mask) << s);
        *result = bit_u32_to_i32(updated);
    }
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Sign extension *
 * ---------------------------------------------------------------------- */

si32_error_t si32_bit_sign_extend_f(const si32_t value, const si32_t width, si32_t* const result)
{
    si32_u32_t sign_bit = (si32_u32_t)0U;
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t uv = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((width < (si32_t)1) || (width > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    w = (si32_u32_t)width;
    uv = (si32_u32_t)value;
    sign_bit = (si32_u32_t)1U << (w - 1U);
    mask = (w == 32U) ? ~0U : (sign_bit - 1U);

    uv &= mask | sign_bit; /* keep only low w bits */
    if((uv & sign_bit) != 0U)
    {
        uv |= ~(mask | sign_bit); /* fill upper bits */
    }

    *result = (si32_t)uv;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Scatter / gather (software PDEP / PEXT) *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bit_bit_deposit_f(const si32_t value, const si32_t mask)
{
    si32_u32_t src = (si32_u32_t)value;
    si32_u32_t msk = (si32_u32_t)mask;
    si32_u32_t dest = 0U;
    si32_u32_t bit_count = 0U;
    si32_u32_t i = (si32_u32_t)0U;

    for(i = 0U; i < 32U; i++)
    {
        if(((msk >> i) & 1U) != 0U)
        {
            dest |= ((src >> bit_count) & 1U) << i;
            bit_count++;
        }
    }

    return (si32_t)dest;
}

SI32_ATTR_CONST si32_t si32_bit_bit_extract_f(const si32_t value, const si32_t mask)
{
    si32_u32_t src = (si32_u32_t)value;
    si32_u32_t msk = (si32_u32_t)mask;
    si32_u32_t dest = 0U;
    si32_u32_t bit_count = 0U;
    si32_u32_t i = (si32_u32_t)0U;

    for(i = 0U; i < 32U; i++)
    {
        if(((msk >> i) & 1U) != 0U)
        {
            dest |= ((src >> i) & 1U) << bit_count;
            bit_count++;
        }
    }

    return (si32_t)dest;
}

/* ------------------------------------------------------------------------- * Bitmask generation / blending *
 * ---------------------------------------------------------------------- */

si32_error_t si32_bit_bit_mask_f(const si32_t pos, const si32_t width, si32_t* const result)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31) || (width < (si32_t)1) || (width > (si32_t)32)
       || ((pos + width) > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    s = (si32_u32_t)pos;
    w = (si32_u32_t)width;
    mask = (w == 32U) ? ~0U : (((si32_u32_t)1U << w) - 1U);

    {
        si32_u32_t shifted = mask << s;
        *result = bit_u32_to_i32(shifted);
    }
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_bit_bit_blend_f(const si32_t a, const si32_t b, const si32_t mask)
{
    si32_u32_t um = (si32_u32_t)mask;
    si32_u32_t blended = ((si32_u32_t)a & ~um) | ((si32_u32_t)b & um);
    return bit_u32_to_i32(blended);
}

/* ------------------------------------------------------------------------- * Lowest-bit tricks *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bit_bit_isolate_lowest_f(const si32_t a)
{
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t isolated = ua & (~ua + 1U);
    return bit_u32_to_i32(isolated);
}

SI32_ATTR_CONST si32_t si32_bit_bit_clear_lowest_f(const si32_t a)
{
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t cleared = ua & (ua - 1U);
    return bit_u32_to_i32(cleared);
}

SI32_ATTR_CONST si32_t si32_bit_bit_set_lowest_clear_f(const si32_t a)
{
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t set = ua | (ua + 1U);
    return bit_u32_to_i32(set);
}

SI32_ATTR_CONST si32_t si32_bit_bit_propagate_lowest_f(const si32_t a)
{
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t propagated = ua | (ua - 1U);
    return bit_u32_to_i32(propagated);
}

/* ------------------------------------------------------------------------- * Logarithm *
 * ---------------------------------------------------------------------- */

si32_error_t si32_bit_bit_ceil_log2_f(const si32_t a, si32_t* const result)
{
    si32_t lz = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(a == (si32_t)1)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    lz = si32_bit_leading_zeros_f(a - (si32_t)1);
    *result = (si32_t)32 - lz;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Pattern / byte tricks *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bit_nibble_reverse_f(const si32_t a)
{
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t reversed = (si32_u32_t)0U;
    /* Swap adjacent nibbles, then byte-reverse */
    ua = ((ua & 0x0F0F0F0FU) << 4U) | ((ua & 0xF0F0F0F0U) >> 4U);
    reversed = ((ua & 0x000000FFU) << 24U) | ((ua & 0x0000FF00U) << 8U) | ((ua & 0x00FF0000U) >> 8U)
               | ((ua & 0xFF000000U) >> 24U);
    return bit_u32_to_i32(reversed);
}

SI32_ATTR_CONST si32_t si32_bit_bit_replicate_f(const si32_t pattern, const si32_t width)
{
    si32_u32_t p = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;
    si32_u32_t result = (si32_u32_t)0U;
    si32_u32_t filled = (si32_u32_t)0U;

    if((width < (si32_t)1) || (width > (si32_t)32))
    {
        return (si32_t)0;
    }

    w = (si32_u32_t)width;
    p = (si32_u32_t)pattern & ((w == 32U) ? ~0U : (((si32_u32_t)1U << w) - 1U));
    result = p;
    filled = w;

    while(filled < 32U)
    {
        si32_u32_t shift = (((filled + w) <= 32U) ? w : (32U - filled));
        result |= (p << filled);
        filled += shift;
    }

    return (si32_t)result;
}

SI32_ATTR_CONST si32_bool_t si32_bit_has_zero_byte_f(const si32_t a)
{
    /* SWAR zero-byte detection: (v - 0x01010101) & ~v & 0x80808080 */
    si32_u32_t v = (si32_u32_t)a;
    si32_u32_t t = (v - 0x01010101U) & ~v & 0x80808080U;
    return (t != 0U) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_bit_has_byte_value_f(const si32_t a, const si32_u8_t byte)
{
    /* XOR each byte with target, then test for zero byte */
    si32_u32_t b = (si32_u32_t)byte;
    si32_u32_t xored = (si32_u32_t)a ^ (b | (b << 8U) | (b << 16U) | (b << 24U));
    si32_u32_t t = (xored - 0x01010101U) & ~xored & 0x80808080U;
    return (t != 0U) ? SI32_TRUE : SI32_FALSE;
}

/* ------------------------------------------------------------------------- * Three-way majority *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bit_majority3_f(const si32_t a, const si32_t b, const si32_t c)
{
    si32_u32_t majority =
        ((si32_u32_t)a & (si32_u32_t)b) | ((si32_u32_t)b & (si32_u32_t)c) | ((si32_u32_t)a & (si32_u32_t)c);
    return bit_u32_to_i32(majority);
}

/* ------------------------------------------------------------------------- * Count bits in position range *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bit_bit_count_in_range_f(const si32_t a, const si32_t lo, const si32_t hi)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;

    if((lo < (si32_t)0) || (hi < (si32_t)0) || (lo > (si32_t)31) || (hi > (si32_t)31) || (lo > hi))
    {
        return (si32_t)-1;
    }

    s = (si32_u32_t)lo;
    {
        si32_t width = hi - lo + 1;
        w = (si32_u32_t)width;
    }
    mask = (w == 32U) ? ~0U : (((si32_u32_t)1U << w) - 1U);

    return internal_popcount(((si32_u32_t)a >> s) & mask);
}

/* ------------------------------------------------------------------------- * Next / previous set bit *
 * ---------------------------------------------------------------------- */

si32_error_t si32_bit_next_set_bit_f(const si32_t a, const si32_t pos, si32_t* const result)
{
    si32_u32_t masked = (si32_u32_t)0U;
    si32_u32_t i = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    masked = (si32_u32_t)a >> (si32_u32_t)pos;
    for(i = (si32_u32_t)pos; i < 32U; i++)
    {
        if((((si32_u32_t)a >> i) & 1U) != 0U)
        {
            *result = (si32_t)i;
            return SI32_SUCCESS;
        }
    }

    (void)masked;
    return SI32_ERROR_NOT_FOUND;
}

si32_error_t si32_bit_prev_set_bit_f(const si32_t a, const si32_t pos, si32_t* const result)
{
    si32_i32_t i = (si32_i32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    for(i = (si32_i32_t)pos; i >= 0; i--)
    {
        if((((si32_u32_t)a >> (si32_u32_t)i) & 1U) != 0U)
        {
            *result = (si32_t)i;
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_NOT_FOUND;
}

/* ------------------------------------------------------------------------- * Bit swap at two positions *
 * ---------------------------------------------------------------------- */

si32_error_t si32_bit_bit_swap_f(const si32_t a, const si32_t pos1, const si32_t pos2, si32_t* const result)
{
    si32_u32_t b1 = (si32_u32_t)0U;
    si32_u32_t b2 = (si32_u32_t)0U;
    si32_u32_t mask = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos1 < (si32_t)0) || (pos1 > (si32_t)31) || (pos2 < (si32_t)0) || (pos2 > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    b1 = ((si32_u32_t)a >> (si32_u32_t)pos1) & 1U;
    b2 = ((si32_u32_t)a >> (si32_u32_t)pos2) & 1U;

    /* XOR trick: if bits differ, flip both */
    mask = (b1 ^ b2);
    mask = ((mask << (si32_u32_t)pos1) | (mask << (si32_u32_t)pos2));

    {
        si32_u32_t swapped = (si32_u32_t)a ^ mask;
        *result = bit_u32_to_i32(swapped);
    }
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Bit-field toggle / clear *
 * ---------------------------------------------------------------------- */

si32_error_t si32_bit_bit_field_toggle_f(const si32_t a, const si32_t pos, const si32_t width, si32_t* const result)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31) || (width < (si32_t)1) || (width > (si32_t)32)
       || ((pos + width) > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    s = (si32_u32_t)pos;
    w = (si32_u32_t)width;
    mask = (w == 32U) ? ~0U : (((si32_u32_t)1U << w) - 1U);

    {
        si32_u32_t toggled = (si32_u32_t)a ^ (mask << s);
        *result = bit_u32_to_i32(toggled);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_bit_bit_field_clear_f(const si32_t a, const si32_t pos, const si32_t width, si32_t* const result)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31) || (width < (si32_t)1) || (width > (si32_t)32)
       || ((pos + width) > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    s = (si32_u32_t)pos;
    w = (si32_u32_t)width;
    mask = (w == 32U) ? ~0U : (((si32_u32_t)1U << w) - 1U);

    {
        si32_u32_t cleared = (si32_u32_t)a & ~(mask << s);
        *result = bit_u32_to_i32(cleared);
    }
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Deposit bits at explicit positions
 * (software pdep with position array) * ---------------------------------------------------------------------- */

si32_error_t si32_bit_pdep_mask_f(const si32_t value, const si32_t* const positions, const si32_t n,
                                  si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_u32_t out = (si32_u32_t)0U;

    if((positions == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((n < (si32_t)0) || (n > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    out = 0U;
    for(i = (si32_t)0; i < n; i++)
    {
        si32_t pos = positions[i];
        if((pos < (si32_t)0) || (pos > (si32_t)31))
        {
            return SI32_ERROR_OUT_OF_RANGE;
        }

        out |= (((si32_u32_t)value >> (si32_u32_t)i) & 1U) << (si32_u32_t)pos;
    }

    *result = (si32_t)out;
    return SI32_SUCCESS;
}

/* Alias: si32_bit_bit_scatter_f is the same operation */
si32_error_t si32_bit_bit_scatter_f(const si32_t value, const si32_t* const positions, const si32_t n,
                                    si32_t* const result)
{
    if(positions == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_bit_pdep_mask_f(value, positions, n, result);
}

/* ------------------------------------------------------------------------- * Full bit-reversal (infallible) *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bit_bitreverse_f(const si32_t a)
{
    si32_u32_t v = (si32_u32_t)a;
    v = ((v >> 1U) & 0x55555555U) | ((v & 0x55555555U) << 1U);
    v = ((v >> 2U) & 0x33333333U) | ((v & 0x33333333U) << 2U);
    v = ((v >> 4U) & 0x0F0F0F0FU) | ((v & 0x0F0F0F0FU) << 4U);
    v = ((v >> 8U) & 0x00FF00FFU) | ((v & 0x00FF00FFU) << 8U);
    v = (v >> 16U) | (v << 16U);
    return (si32_t)v;
}

/* Reverse lowest n bits */
si32_error_t si32_bit_bit_reverse_n_f(const si32_t a, const si32_t n, si32_t* const result)
{
    si32_u32_t v = (si32_u32_t)0U;
    si32_u32_t rev = (si32_u32_t)0U;
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((n < (si32_t)1) || (n > (si32_t)32))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    w = (si32_u32_t)n;
    mask = (w == 32U) ? ~0U : (((si32_u32_t)1U << w) - 1U);
    v = (si32_u32_t)a & mask;
    rev = (si32_u32_t)si32_bit_bitreverse_f((si32_t)v);
    rev >>= (32U - w);

    *result = (si32_t)rev;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Parity *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bit_parity_f(const si32_t a)
{
    si32_u32_t v = (si32_u32_t)a;
    v ^= v >> 16U;
    v ^= v >> 8U;
    v ^= v >> 4U;
    v ^= v >> 2U;
    v ^= v >> 1U;
    {
        si32_u32_t parity = v & 1U;
        return bit_u32_to_i32(parity);
    }
}

/* ------------------------------------------------------------------------- * Byte swap (endian swap) *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bit_bswap_f(const si32_t a)
{
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t swapped = ((ua & 0x000000FFU) << 24U) | ((ua & 0x0000FF00U) << 8U) | ((ua & 0x00FF0000U) >> 8U)
                         | ((ua & 0xFF000000U) >> 24U);
    return bit_u32_to_i32(swapped);
}

/* ------------------------------------------------------------------------- * Power-of-two helpers *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_bool_t si32_bit_is_power_of_two_f(const si32_t a)
{
    si32_u32_t ua = (si32_u32_t)a;
    return ((a > (si32_t)0) && ((ua & (ua - 1U)) == 0U)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_bit_next_power_of_two_f(const si32_t a, si32_t* const result)
{
    si32_u32_t v = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(a == (si32_t)1)
    {
        *result = (si32_t)1;
        return SI32_SUCCESS;
    }

    {
        si32_t a_minus_one = a - (si32_t)1;
        v = (si32_u32_t)a_minus_one;
    }
    v |= (v >> 1U);
    v |= (v >> 2U);
    v |= (v >> 4U);
    v |= (v >> 8U);
    v |= (v >> 16U);
    v++;

    if((v & 0x80000000U) != 0U)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)v;
    return SI32_SUCCESS;
}

si32_error_t si32_bit_bit_floor_f(const si32_t a, si32_t* const result)
{
    si32_t lz = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    lz = si32_bit_leading_zeros_f(a);
    {
        si32_t shift = (si32_t)31 - lz;
        si32_u32_t floor = (si32_u32_t)1U << (si32_u32_t)shift;
        *result = bit_u32_to_i32(floor);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_bit_bit_width_f(const si32_t a, si32_t* const result)
{
    si32_u32_t ua = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a == (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* For negative values, compute width of magnitude plus sign bit */
    if(a < (si32_t)0)
    {
        /* INT32_MIN needs 32 bits */
        if(a == (si32_t)(-2147483647 - 1))
        {
            *result = (si32_t)32;
            return SI32_SUCCESS;
        }
        ua = (si32_u32_t)(-a);
        {
            si32_t lz = si32_bit_leading_zeros_f((si32_t)ua);
            si32_t value_bits = (si32_t)32 - lz;
            *result = value_bits + (si32_t)1;
        }
    }
    else
    {
        ua = (si32_u32_t)a;
        {
            si32_t lz = si32_bit_leading_zeros_f((si32_t)ua);
            *result = (si32_t)32 - lz;
        }
    }

    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Gray code *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bit_gray_encode_f(const si32_t a)
{
    si32_u32_t b = (si32_u32_t)a;
    si32_u32_t encoded = b ^ (b >> 1U);
    return bit_u32_to_i32(encoded);
}

SI32_ATTR_CONST si32_t si32_bit_gray_decode_f(const si32_t a)
{
    si32_u32_t g = (si32_u32_t)a;
    si32_u32_t mask = g >> 1U;

    while(mask != 0U)
    {
        g ^= mask;
        mask >>= 1U;
    }

    return (si32_t)g;
}

/* ------------------------------------------------------------------------- * Morton / Z-order (interleave two 16-bit
 * values) * ---------------------------------------------------------------------- */

si32_error_t si32_bit_interleave_bits_f(const si32_t x, const si32_t y, si32_t* const result)
{
    si32_u32_t ux = (si32_u32_t)0U;
    si32_u32_t uy = (si32_u32_t)0U;
    si32_u32_t z = (si32_u32_t)0U;
    si32_u32_t i = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((x < (si32_t)0) || (x > (si32_t)65535) || (y < (si32_t)0) || (y > (si32_t)65535))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    ux = (si32_u32_t)x;
    uy = (si32_u32_t)y;
    z = 0U;

    for(i = 0U; i < 16U; i++)
    {
        z |= ((ux >> i) & 1U) << ((2U * i) + 1U);
        z |= ((uy >> i) & 1U) << (2U * i);
    }

    *result = (si32_t)z;
    return SI32_SUCCESS;
}

si32_error_t si32_bit_deinterleave_bits_f(const si32_t z, si32_t* const x, si32_t* const y)
{
    si32_u32_t uz = (si32_u32_t)0U;
    si32_u32_t ox = (si32_u32_t)0U;
    si32_u32_t oy = (si32_u32_t)0U;
    si32_u32_t i = (si32_u32_t)0U;

    if((x == SI32_NULL_PTR) || (y == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    uz = (si32_u32_t)z;
    ox = 0U;
    oy = 0U;

    for(i = 0U; i < 16U; i++)
    {
        ox |= ((uz >> ((2U * i) + 1U)) & 1U) << i;
        oy |= ((uz >> (2U * i)) & 1U) << i;
    }

    *x = (si32_t)ox;
    *y = (si32_t)oy;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Carry-less multiply (GF(2) polynomial
 * multiply) of two 16-bit values * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bit_clmul16_f(const si32_t a, const si32_t b)
{
    si32_u32_t ua = (si32_u32_t)a & 0xFFFFU;
    si32_u32_t ub = (si32_u32_t)b & 0xFFFFU;
    si32_u32_t result = 0U;
    si32_u32_t i = (si32_u32_t)0U;

    for(i = 0U; i < 16U; i++)
    {
        if(((ub >> i) & 1U) != 0U)
        {
            result ^= ua << i;
        }
    }

    return (si32_t)result;
}

/* ------------------------------------------------------------------------- * Lowest / highest set bit position
 * (0-based) * ---------------------------------------------------------------------- */

si32_error_t si32_bit_lowest_set_bit_pos_f(const si32_t a, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a == (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = si32_bit_ctz_f(a);
    return SI32_SUCCESS;
}

si32_error_t si32_bit_highest_set_bit_pos_f(const si32_t a, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a == (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (si32_t)31 - si32_bit_leading_zeros_f(a);
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Run-length at bit position *
 * ---------------------------------------------------------------------- */

si32_error_t si32_bit_bit_run_length_f(const si32_t a, const si32_t pos, si32_t* const result)
{
    si32_u32_t ua = (si32_u32_t)0U;
    si32_u32_t bit_val = (si32_u32_t)0U;
    si32_u32_t count = (si32_u32_t)0U;
    si32_u32_t i = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    ua = (si32_u32_t)a;
    bit_val = (ua >> (si32_u32_t)pos) & 1U;
    count = 0U;

    for(i = (si32_u32_t)pos; i < 32U; i++)
    {
        if(((ua >> i) & 1U) != bit_val)
        {
            break;
        }

        count++;
    }

    *result = (si32_t)count;
    return SI32_SUCCESS;
}
