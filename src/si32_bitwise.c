// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_bitwise.c
 * @brief Implementation of si32_bitwise.h -- bitwise operations (si32_bw_* API).
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_bitwise.h"
#include "si32_types.h"

/* INT32_MAX without <limits.h> */

SI32_ATTR_CONST static si32_t bw_u32_to_i32(const si32_u32_t value)
{
    return (si32_t)value;
}

/* ------------------------------------------------------------------------- * Logical bitwise (all return si32_t
 * directly -- infallible) * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bw_and_f(const si32_t a, const si32_t b)
{
    si32_u32_t mixed = (si32_u32_t)a & (si32_u32_t)b;
    return bw_u32_to_i32(mixed);
}

SI32_ATTR_CONST si32_t si32_bw_or_f(const si32_t a, const si32_t b)
{
    si32_u32_t mixed = (si32_u32_t)a | (si32_u32_t)b;
    return bw_u32_to_i32(mixed);
}

SI32_ATTR_CONST si32_t si32_bw_xor_f(const si32_t a, const si32_t b)
{
    si32_u32_t mixed = (si32_u32_t)a ^ (si32_u32_t)b;
    return bw_u32_to_i32(mixed);
}

SI32_ATTR_CONST si32_t si32_bw_nand_f(const si32_t a, const si32_t b)
{
    si32_u32_t mixed = ~((si32_u32_t)a & (si32_u32_t)b);
    return bw_u32_to_i32(mixed);
}

SI32_ATTR_CONST si32_t si32_bw_nor_f(const si32_t a, const si32_t b)
{
    si32_u32_t mixed = ~((si32_u32_t)a | (si32_u32_t)b);
    return bw_u32_to_i32(mixed);
}

SI32_ATTR_CONST si32_t si32_bw_xnor_f(const si32_t a, const si32_t b)
{
    si32_u32_t mixed = ~((si32_u32_t)a ^ (si32_u32_t)b);
    return bw_u32_to_i32(mixed);
}

SI32_ATTR_CONST si32_t si32_bw_not_f(const si32_t a)
{
    si32_u32_t mixed = ~(si32_u32_t)a;
    return bw_u32_to_i32(mixed);
}

/* ------------------------------------------------------------------------- * Validated shift operations *
 * ---------------------------------------------------------------------- */

si32_error_t si32_bw_shl_f(const si32_t a, const si32_t shift, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((shift < (si32_t)0) || (shift > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    {
        si32_u32_t shifted = (si32_u32_t)a << (si32_u32_t)shift;
        *result = bw_u32_to_i32(shifted);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_bw_shr_f(const si32_t a, const si32_t shift, si32_t* const result)
{
    si32_u32_t ua = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t sign_fill = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((shift < (si32_t)0) || (shift > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    ua = (si32_u32_t)a;
    s = (si32_u32_t)shift;

    if(s == 0U)
    {
        *result = a;
        return SI32_SUCCESS;
    }

    sign_fill = (ua & 0x80000000U) ? (~0U << (32U - s)) : 0U;
    {
        si32_u32_t shifted = (ua >> s) | sign_fill;
        *result = bw_u32_to_i32(shifted);
    }
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Rotation (shift masked to 0..31,
 * infallible) * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bw_rotl_f(const si32_t a, const si32_t shift)
{
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t s = (si32_u32_t)shift & 31U;

    if(s == 0U)
    {
        return a;
    }

    {
        si32_u32_t rotated = (ua << s) | (ua >> (32U - s));
        return bw_u32_to_i32(rotated);
    }
}

SI32_ATTR_CONST si32_t si32_bw_rotr_f(const si32_t a, const si32_t shift)
{
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t s = (si32_u32_t)shift & 31U;

    if(s == 0U)
    {
        return a;
    }

    {
        si32_u32_t rotated = (ua >> s) | (ua << (32U - s));
        return bw_u32_to_i32(rotated);
    }
}

/* ------------------------------------------------------------------------- * Unbounded shifts (safe; return 0 or
 * sign-extension for shift >= 32) * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bw_unbounded_shl_f(const si32_t a, const si32_t shift)
{
    if((shift < (si32_t)0) || (shift >= (si32_t)32))
    {
        return (si32_t)0;
    }

    {
        si32_u32_t shifted = (si32_u32_t)a << (si32_u32_t)shift;
        return bw_u32_to_i32(shifted);
    }
}

SI32_ATTR_CONST si32_t si32_bw_unbounded_shr_f(const si32_t a, const si32_t shift)
{
    si32_u32_t ua = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t sign_fill = (si32_u32_t)0U;

    if(shift < (si32_t)0)
    {
        return a;
    }

    ua = (si32_u32_t)a;
    sign_fill = (ua & 0x80000000U) ? ~0U : 0U;

    if(shift >= (si32_t)32)
    {
        return (si32_t)sign_fill;
    }

    s = (si32_u32_t)shift;

    if(s == 0U)
    {
        return a;
    }

    {
        si32_u32_t shifted = (ua >> s) | (sign_fill << (32U - s));
        return bw_u32_to_i32(shifted);
    }
}

/* ------------------------------------------------------------------------- * Bit-width range helpers *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_bool_t si32_bw_fits_in_bits_f(const si32_t value, const si32_t width)
{
    si32_u64_t limit = (si32_u64_t)0U;
    si32_i64_t lo = (si32_i64_t)0;
    si32_i64_t value64 = (si32_i64_t)0;
    si32_u32_t width_u32 = (si32_u32_t)0U;
    si32_u32_t shift_amount = (si32_u32_t)0U;
    si32_u64_t span = (si32_u64_t)0U;
    si32_u64_t offset = (si32_u64_t)0U;

    if((width < (si32_t)1) || (width > (si32_t)32))
    {
        return SI32_FALSE;
    }

    if(width == (si32_t)32)
    {
        return SI32_TRUE;
    }

    value64 = (si32_i64_t)value;
    width_u32 = (si32_u32_t)width;
    shift_amount = width_u32 - 1U;
    limit = (si32_u64_t)1U << shift_amount;
    lo = -(si32_i64_t)limit;
    span = (limit << 1U) - 1U;
    offset = (si32_u64_t)value64 - (si32_u64_t)lo;
    return (offset <= span) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_bw_saturate_to_bits_f(const si32_t value, const si32_t width, si32_t* const result)
{
    si32_u64_t limit = (si32_u64_t)0U;
    si32_i64_t lo = (si32_i64_t)0;
    si32_i64_t hi = (si32_i64_t)0;
    si32_u32_t width_u32 = (si32_u32_t)0U;
    si32_u32_t shift_amount = (si32_u32_t)0U;
    si32_i64_t v = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((width < (si32_t)1) || (width > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    width_u32 = (si32_u32_t)width;
    shift_amount = width_u32 - 1U;
    limit = (si32_u64_t)1U << shift_amount;
    lo = -(si32_i64_t)limit;
    hi = (si32_i64_t)limit;
    hi -= (si32_i64_t)1;
    v = (si32_i64_t)value;

    if(v > hi)
    {
        v = hi;
    }

    if(v < lo)
    {
        v = lo;
    }

    *result = (si32_t)v;
    return SI32_SUCCESS;
}

si32_error_t si32_bw_wrap_to_bits_f(const si32_t value, const si32_t width, si32_t* const result)
{
    si32_u32_t w = (si32_u32_t)0U;
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t uv = (si32_u32_t)0U;
    si32_u32_t sign_bit = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((width < (si32_t)1) || (width > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    w = (si32_u32_t)width;
    mask = ((si32_u32_t)1U << w) - 1U;
    uv = (si32_u32_t)value & mask;
    sign_bit = (si32_u32_t)1U << (w - 1U);

    /* Sign-extend the wrapped value */
    if((uv & sign_bit) != 0U)
    {
        uv |= ~mask;
    }

    *result = (si32_t)uv;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Single-bit operations (infallible;
 * out-of-range pos is a no-op / returns 0) * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bw_get_bit_f(const si32_t word, const si32_t pos)
{
    if((pos < (si32_t)0) || (pos > (si32_t)31))
    {
        return (si32_t)0;
    }

    {
        si32_u32_t bit = ((si32_u32_t)word >> (si32_u32_t)pos) & 1U;
        return bw_u32_to_i32(bit);
    }
}

SI32_ATTR_CONST si32_t si32_bw_set_bit_f(const si32_t word, const si32_t pos)
{
    if((pos < (si32_t)0) || (pos > (si32_t)31))
    {
        return word;
    }

    {
        si32_u32_t updated = (si32_u32_t)word | ((si32_u32_t)1U << (si32_u32_t)pos);
        return bw_u32_to_i32(updated);
    }
}

SI32_ATTR_CONST si32_t si32_bw_clear_bit_f(const si32_t word, const si32_t pos)
{
    if((pos < (si32_t)0) || (pos > (si32_t)31))
    {
        return word;
    }

    {
        si32_u32_t updated = (si32_u32_t)word & ~((si32_u32_t)1U << (si32_u32_t)pos);
        return bw_u32_to_i32(updated);
    }
}

SI32_ATTR_CONST si32_t si32_bw_toggle_bit_f(const si32_t word, const si32_t pos)
{
    if((pos < (si32_t)0) || (pos > (si32_t)31))
    {
        return word;
    }

    {
        si32_u32_t updated = (si32_u32_t)word ^ ((si32_u32_t)1U << (si32_u32_t)pos);
        return bw_u32_to_i32(updated);
    }
}

/* ------------------------------------------------------------------------- * Bit-field extract / insert *
 * ---------------------------------------------------------------------- */

si32_error_t si32_bw_extract_field_f(const si32_t word, const si32_t start_pos, const si32_t width,
                                     si32_t* const result)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((start_pos < (si32_t)0) || (start_pos > (si32_t)31) || (width < (si32_t)1) || (width > (si32_t)32)
       || ((start_pos + width) > (si32_t)32))
    {
        return SI32_ERROR_DOMAIN;
    }

    s = (si32_u32_t)start_pos;
    w = (si32_u32_t)width;
    mask = (w == 32U) ? ~0U : (((si32_u32_t)1U << w) - 1U);

    {
        si32_u32_t field = ((si32_u32_t)word >> s) & mask;
        *result = bw_u32_to_i32(field);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_bw_insert_field_f(const si32_t word, const si32_t field, const si32_t start_pos, const si32_t width,
                                    si32_t* const result)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t w = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((start_pos < (si32_t)0) || (start_pos > (si32_t)31) || (width < (si32_t)1) || (width > (si32_t)32)
       || ((start_pos + width) > (si32_t)32))
    {
        return SI32_ERROR_DOMAIN;
    }

    s = (si32_u32_t)start_pos;
    w = (si32_u32_t)width;
    mask = (w == 32U) ? ~0U : (((si32_u32_t)1U << w) - 1U);

    {
        si32_u32_t updated = ((si32_u32_t)word & ~(mask << s)) | (((si32_u32_t)field & mask) << s);
        *result = bw_u32_to_i32(updated);
    }
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Bit reversal *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_bw_reverse_bits_f(const si32_t word)
{
    si32_u32_t v = (si32_u32_t)word;
    v = ((v >> 1U) & 0x55555555U) | ((v & 0x55555555U) << 1U);
    v = ((v >> 2U) & 0x33333333U) | ((v & 0x33333333U) << 2U);
    v = ((v >> 4U) & 0x0F0F0F0FU) | ((v & 0x0F0F0F0FU) << 4U);
    v = ((v >> 8U) & 0x00FF00FFU) | ((v & 0x00FF00FFU) << 8U);
    v = (v >> 16U) | (v << 16U);
    return bw_u32_to_i32(v);
}
