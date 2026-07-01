// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_constant_time.c
 * @brief Implementation of si32_constant_time.h -- constant-time operations.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_constant_time.h"
#include "si32_types.h"

/** @cond INTERNAL */


/* INT32_MIN/MAX without <limits.h> */
#define SI32_I32_MAX ((si32_t)2147483647)
#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)

/** @endcond */


SI32_ATTR_CONST static si32_t ct_u32_to_i32(const si32_u32_t value)
{
    return (si32_t)value;
}

SI32_ATTR_CONST static si32_bool_t ct_u32_to_bool(const si32_u32_t value)
{
    const si32_u32_t bit = value & 1U;
    return (si32_bool_t)bit;
}

/* ------------------------------------------------------------------------- * Internal constant-time building block: *
 * ct_mask(cond): returns 0xFFFFFFFF if cond != 0, else 0x00000000. *   No branches; relies only on arithmetic/bitwise
 * ops. * ---------------------------------------------------------------------- */
SI32_ATTR_CONST static si32_u32_t ct_mask(const si32_u32_t cond)
{
    /* Negate: only 0 maps to 0; any non-zero sets high bit after negation. */
    si32_u32_t c = cond;
    si32_u32_t nz = (si32_u32_t)0U;
    c = (c | (~c + 1U)); /* c | (-c): high bit set if c != 0 */
    nz = (c >> 31U) & 1U;
    return (si32_u32_t)0U - nz;
}

/* ------------------------------------------------------------------------- * Comparisons *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_comparison_t si32_ct_cmp_f(const si32_t a, const si32_t b)
{
    /* lt mask: all-ones if a < b */
    si32_u32_t lt = ct_mask((si32_u32_t)((((si32_i64_t)a - (si32_i64_t)b) < 0) ? 1U : 0U));
    /* gt mask: all-ones if a > b */
    si32_u32_t gt = ct_mask((si32_u32_t)((((si32_i64_t)a - (si32_i64_t)b) > 0) ? 1U : 0U));
    /* result: -1 if lt, +1 if gt, 0 if equal */
    si32_u32_t result = ((si32_u32_t)SI32_LESS & lt) | ((si32_u32_t)SI32_GREATER & gt);
    return (si32_comparison_t)(si32_t)result;
}

SI32_ATTR_CONST si32_bool_t si32_ct_eq_f(const si32_t a, const si32_t b)
{
    si32_u32_t diff = (si32_u32_t)a ^ (si32_u32_t)b;
    /* diff == 0 iff a == b; negate: (diff | -diff) >> 31 gives 1 if nonzero */
    si32_u32_t nonzero = ct_mask(diff | (~diff + 1U));
    si32_u32_t eq = (~nonzero) & 1U;
    return ct_u32_to_bool(eq);
}

SI32_ATTR_CONST si32_bool_t si32_ct_ne_f(const si32_t a, const si32_t b)
{
    si32_u32_t diff = (si32_u32_t)a ^ (si32_u32_t)b;
    si32_u32_t nonzero = ct_mask(diff | (~diff + 1U));
    si32_u32_t ne = nonzero & 1U;
    return ct_u32_to_bool(ne);
}

SI32_ATTR_CONST si32_bool_t si32_ct_lt_f(const si32_t a, const si32_t b)
{
    /* Use 64-bit subtraction to determine sign without branching */
    si32_i64_t delta = (si32_i64_t)a - (si32_i64_t)b;
    si32_u64_t diff = (si32_u64_t)delta;
    si32_u64_t lt_u64 = (diff >> 63U) & (si32_u64_t)1U;
    si32_u32_t lt = (si32_u32_t)lt_u64;
    return ct_u32_to_bool(lt);
}

SI32_ATTR_CONST si32_bool_t si32_ct_le_f(const si32_t a, const si32_t b)
{
    /* a <= b iff !(a > b) */
    si32_i64_t delta = (si32_i64_t)b - (si32_i64_t)a;
    si32_u64_t diff = (si32_u64_t)delta;
    si32_u64_t gt_u64 = (diff >> 63U) & (si32_u64_t)1U;
    si32_u32_t gt = (si32_u32_t)gt_u64; /* 1 if b < a */
    si32_u32_t le = (~gt) & 1U;
    return ct_u32_to_bool(le);
}

SI32_ATTR_CONST si32_bool_t si32_ct_gt_f(const si32_t a, const si32_t b)
{
    return si32_ct_lt_f(b, a);
}

SI32_ATTR_CONST si32_bool_t si32_ct_ge_f(const si32_t a, const si32_t b)
{
    return si32_ct_le_f(b, a);
}

/* ------------------------------------------------------------------------- * Masking and selection *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_ct_mask_from_bool_f(const si32_bool_t cond)
{
    /* cond is 0 or 1; expand to all-zeros or all-ones */
    return (si32_t)(-((si32_u32_t)cond));
}

SI32_ATTR_CONST si32_t si32_ct_select_f(const si32_bool_t cond, const si32_t a, const si32_t b)
{
    si32_u32_t mask = (si32_u32_t)si32_ct_mask_from_bool_f(cond);
    si32_u32_t selected = ((si32_u32_t)a & mask) | ((si32_u32_t)b & ~mask);
    return ct_u32_to_i32(selected);
}

SI32_ATTR_CONST si32_t si32_ct_min_f(const si32_t a, const si32_t b)
{
    return si32_ct_select_f(si32_ct_le_f(a, b), a, b);
}

SI32_ATTR_CONST si32_t si32_ct_max_f(const si32_t a, const si32_t b)
{
    return si32_ct_select_f(si32_ct_ge_f(a, b), a, b);
}

SI32_ATTR_CONST si32_bool_t si32_ct_in_range_f(const si32_t value, const si32_t min, const si32_t max)
{
    si32_bool_t ge = si32_ct_ge_f(value, min);
    si32_bool_t le = si32_ct_le_f(value, max);
    si32_u32_t in_range = ((si32_u32_t)ge & (si32_u32_t)le) & 1U;
    return ct_u32_to_bool(in_range);
}

si32_error_t si32_ct_cond_swap_f(si32_t* const a, si32_t* const b, const si32_bool_t swap)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t diff = (si32_u32_t)0U;
    si32_u32_t a_u32 = (si32_u32_t)0U;
    si32_u32_t b_u32 = (si32_u32_t)0U;

    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    mask = (si32_u32_t)si32_ct_mask_from_bool_f(swap);
    diff = ((si32_u32_t)*a ^ (si32_u32_t)*b) & mask;
    a_u32 = (si32_u32_t)*a ^ diff;
    b_u32 = (si32_u32_t)*b ^ diff;
    *a = ct_u32_to_i32(a_u32);
    *b = ct_u32_to_i32(b_u32);
    return SI32_SUCCESS;
}

si32_error_t si32_ct_cond_move_f(si32_t* const dst, const si32_t src, const si32_bool_t take)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t selected = (si32_u32_t)0U;
    si32_u32_t src_u32 = (si32_u32_t)0U;
    si32_u32_t dst_u32 = (si32_u32_t)0U;

    if(dst == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    mask = (si32_u32_t)si32_ct_mask_from_bool_f(take);
    src_u32 = (si32_u32_t)src;
    dst_u32 = (si32_u32_t)*dst;
    selected = (src_u32 & mask) | (dst_u32 & ~mask);
    *dst = ct_u32_to_i32(selected);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_ct_abs_f(const si32_t a)
{
    /* Branchless absolute value, saturating INT32_MIN to INT32_MAX */
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t sign = ((si32_u32_t)a >> 31U) & 1U;
    si32_u32_t mask = (si32_u32_t)0U - sign;
    si32_u32_t raw = (ua ^ mask) - mask;
    /* If raw == 0x80000000 (only for INT32_MIN), clamp to 0x7FFFFFFF */
    si32_u32_t overflow = raw >> 31U;
    si32_u32_t saturated = (raw & ~(0U - overflow)) | ((si32_u32_t)0x7FFFFFFFU & (0U - overflow));
    return ct_u32_to_i32(saturated);
}

SI32_ATTR_CONST si32_t si32_ct_neg_f(const si32_t a)
{
    si32_u32_t neg = -(si32_u32_t)a;
    /* If a == INT32_MIN, neg wraps to 0x80000000; clamp to INT32_MAX */
    si32_u32_t overflow = (neg >> 31U) & ((si32_u32_t)a >> 31U);
    si32_u32_t saturated = (neg & ~(0U - overflow)) | ((si32_u32_t)0x7FFFFFFFU & (0U - overflow));
    return ct_u32_to_i32(saturated);
}

SI32_ATTR_CONST si32_t si32_ct_clamp_f(const si32_t value, const si32_t min, const si32_t max)
{
    si32_t v = si32_ct_max_f(value, min);
    return si32_ct_min_f(v, max);
}

SI32_ATTR_CONST si32_bool_t si32_ct_is_zero_f(const si32_t a)
{
    return si32_ct_eq_f(a, (si32_t)0);
}

SI32_ATTR_CONST si32_sign_t si32_ct_sign_f(const si32_t a)
{
    /* positive mask */
    si32_u32_t pos = (si32_u32_t)si32_ct_mask_from_bool_f(si32_ct_gt_f(a, (si32_t)0));
    /* negative mask */
    si32_u32_t neg = (si32_u32_t)si32_ct_mask_from_bool_f(si32_ct_lt_f(a, (si32_t)0));

    si32_u32_t result = ((si32_u32_t)SI32_SIGN_POSITIVE & pos) | ((si32_u32_t)(si32_t)SI32_SIGN_NEGATIVE & neg);
    return (si32_sign_t)(si32_t)result;
}

SI32_ATTR_CONST si32_t si32_ct_cond_neg_f(const si32_t a, const si32_bool_t negate)
{
    si32_u32_t mask = (si32_u32_t)si32_ct_mask_from_bool_f(negate);
    /* (a XOR mask) + (mask & 1) = conditionally negate */
    si32_u32_t raw = ((si32_u32_t)a ^ mask) + (mask & 1U);
    /* Saturate only when raw == 0x80000000 AND we negated (a == INT32_MIN case) */
    si32_u32_t diff = raw ^ 0x80000000U;
    si32_u32_t is_overflow = (~(diff | (0U - diff)) >> 31U) & (mask & 1U);
    si32_u32_t saturated = (raw & ~(0U - is_overflow)) | ((si32_u32_t)0x7FFFFFFFU & (0U - is_overflow));
    return ct_u32_to_i32(saturated);
}

SI32_ATTR_CONST si32_t si32_ct_cond_add_f(const si32_t a, const si32_t b, const si32_bool_t cond)
{
    si32_u32_t mask = (si32_u32_t)si32_ct_mask_from_bool_f(cond);
    si32_u32_t sum = (si32_u32_t)a + ((si32_u32_t)b & mask);
    return ct_u32_to_i32(sum);
}

SI32_ATTR_CONST si32_t si32_ct_cond_sub_f(const si32_t a, const si32_t b, const si32_bool_t cond)
{
    si32_u32_t mask = (si32_u32_t)si32_ct_mask_from_bool_f(cond);
    si32_u32_t diff = (si32_u32_t)a - ((si32_u32_t)b & mask);
    return ct_u32_to_i32(diff);
}

SI32_ATTR_CONST si32_t si32_ct_abs_diff_f(const si32_t a, const si32_t b)
{
    si32_i64_t diff = (si32_i64_t)a - (si32_i64_t)b;
    if(diff < 0)
    {
        diff = -diff;
    }

    if(diff > SI32_I64_BOUND_MAX)
    {
        return SI32_I32_MAX;
    }

    return (si32_t)diff;
}

SI32_ATTR_CONST si32_u8_t si32_ct_byte_get_f(const si32_t value, const si32_t index)
{
    /* Mask index to [0, 3] without branching */
    si32_u32_t idx = (si32_u32_t)index & 3U;
    si32_u32_t shift = idx << 3U;
    return (si32_u8_t)(((si32_u32_t)value >> shift) & 0xFFU);
}

si32_error_t si32_ct_select_array_f(const si32_t* const arr, const si32_t len, const si32_t index, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_u32_t acc = 0U;

    if((arr == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((index < (si32_t)0) || (index >= len))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    for(i = (si32_t)0; i < len; i++)
    {
        /* mask = 0xFFFFFFFF if i == index, else 0 */
        si32_u32_t eq = (si32_u32_t)((i == index) ? 1U : 0U);
        si32_u32_t mask = (si32_u32_t)(-(si32_i32_t)eq);
        acc = (acc & ~mask) | ((si32_u32_t)arr[i] & mask);
    }

    *result = (si32_t)acc;
    return SI32_SUCCESS;
}

void si32_ct_zeroize_f(volatile si32_t* const ptr)
{
    if(ptr != SI32_NULL_PTR)
    {
        *ptr = (si32_t)0;
    }
}

SI32_ATTR_CONST si32_bool_t si32_ct_verify_eq_f(const si32_t a, const si32_t b)
{
    return si32_ct_eq_f(a, b);
}

SI32_ATTR_CONST si32_bool_t si32_ct_is_nonzero_f(const si32_t a)
{
    return si32_ct_ne_f(a, (si32_t)0);
}

SI32_ATTR_CONST si32_t si32_ct_cond_xor_f(const si32_t a, const si32_t b, const si32_bool_t cond)
{
    si32_u32_t mask = (si32_u32_t)si32_ct_mask_from_bool_f(cond);
    si32_u32_t mixed = (si32_u32_t)a ^ ((si32_u32_t)b & mask);
    return ct_u32_to_i32(mixed);
}

SI32_ATTR_CONST si32_t si32_ct_select_bit_f(const si32_t a, const si32_t b, const si32_t mask)
{
    si32_u32_t um = (si32_u32_t)mask;
    si32_u32_t selected = ((si32_u32_t)a & um) | ((si32_u32_t)b & ~um);
    return ct_u32_to_i32(selected);
}

si32_error_t si32_ct_array_write_f(si32_t* const arr, const si32_t len, const si32_t index, const si32_t value)
{
    si32_t i = (si32_t)0;

    if(arr == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((index < (si32_t)0) || (index >= len))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    for(i = (si32_t)0; i < len; i++)
    {
        si32_u32_t eq = (si32_u32_t)((i == index) ? 1U : 0U);
        si32_u32_t mask = (si32_u32_t)(-(si32_i32_t)eq);
        si32_u32_t selected = ((si32_u32_t)value & mask) | ((si32_u32_t)arr[i] & ~mask);
        arr[i] = ct_u32_to_i32(selected);
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_ct_popcount_f(const si32_t a)
{
    /* Branching-free popcount (Hamming weight) via parallel prefix sums */
    si32_u32_t v = (si32_u32_t)a;
    v = v - ((v >> 1U) & 0x55555555U);
    v = (v & 0x33333333U) + ((v >> 2U) & 0x33333333U);
    v = (v + (v >> 4U)) & 0x0F0F0F0FU;
    v = v * 0x01010101U;
    {
        si32_u32_t count_u32 = v >> 24U;
        return ct_u32_to_i32(count_u32);
    }
}

void si32_ct_zeroize_array_f(volatile si32_t* const arr, const si32_t len)
{
    si32_t i = (si32_t)0;
    if(arr == SI32_NULL_PTR)
    {
        return;
    }

    for(i = 0; i < len; i++)
    {
        arr[(si32_u32_t)i] = (si32_t)0;
    }
}

SI32_ATTR_CONST si32_t si32_ct_reduce_or_f(const si32_t a)
{
    si32_u32_t v = (si32_u32_t)a;
    v |= (v >> 16U);
    v |= (v >> 8U);
    v |= (v >> 4U);
    v |= (v >> 2U);
    v |= (v >> 1U);
    {
        si32_u32_t reduced = v & 1U;
        return ct_u32_to_i32(reduced);
    }
}

si32_t si32_ct_barrier_f(const volatile si32_t* const ptr)
{
    if(ptr == SI32_NULL_PTR)
    {
        return (si32_t)0;
    }

    return *ptr;
}

SI32_ATTR_CONST si32_bool_t si32_ct_byte_eq_f(const si32_t a, const si32_t b)
{
    si32_u32_t axb = (si32_u32_t)a ^ (si32_u32_t)b;
    si32_u32_t diff = axb & 0xFFU;
    diff |= diff >> 4U;
    diff |= diff >> 2U;
    diff |= diff >> 1U;
    return ((diff & 1U) == 0U) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_ct_is_negative_f(const si32_t a)
{
    return ((si32_u32_t)a >> 31U) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_ct_conditional_copy_array_f(si32_t* const dst, const si32_t* const src, const si32_t len,
                                              const si32_bool_t cond)
{
    si32_t i = (si32_t)0;
    si32_u32_t mask = 0U;
    if((dst == SI32_NULL_PTR) || (src == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    mask = (si32_u32_t)si32_ct_mask_from_bool_f(cond);

    for(i = 0; i < len; i++)
    {
        si32_u32_t src_u32 = (si32_u32_t)src[(si32_u32_t)i];
        si32_u32_t dst_u32 = (si32_u32_t)dst[(si32_u32_t)i];
        si32_u32_t merged = (src_u32 & mask) | (dst_u32 & ~mask);
        dst[(si32_u32_t)i] = ct_u32_to_i32(merged);
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_ct_mul_f(const si32_t a, const si32_t b)
{
    si32_u32_t prod = (si32_u32_t)a * (si32_u32_t)b;
    return ct_u32_to_i32(prod);
}

SI32_ATTR_CONST si32_t si32_ct_div_pow2_f(const si32_t a, const si32_t shift)
{
    si32_i64_t value = (si32_i64_t)0;
    si32_i64_t div = (si32_i64_t)0;
    si32_i64_t rem = (si32_i64_t)0;
    si32_u64_t scale_u = (si32_u64_t)0U;
    si32_i64_t scale = (si32_i64_t)0;
    si32_u64_t sign_u = (si32_u64_t)0U;
    si32_u64_t rem_u = (si32_u64_t)0U;
    si32_u64_t rem_nonzero = (si32_u64_t)0U;
    si32_u64_t adjust_u = (si32_u64_t)0U;
    si32_i64_t q = (si32_i64_t)0;

    if((shift <= 0) || (shift >= 32))
    {
        return a;
    }

    value = (si32_i64_t)a;
    scale_u = ((si32_u64_t)1U << (si32_u32_t)shift);
    scale = (si32_i64_t)scale_u;
    div = value / scale;
    rem = value % scale;
    sign_u = ((si32_u64_t)value >> 63U) & 1U;
    rem_u = (si32_u64_t)rem;
    rem_nonzero = ((rem_u | ((si32_u64_t)0U - rem_u)) >> 63U) & 1U;
    adjust_u = sign_u & rem_nonzero;
    q = div - (si32_i64_t)adjust_u;

    return (si32_t)q;
}

SI32_ATTR_CONST si32_t si32_ct_mod_pow2_f(const si32_t a, const si32_t shift)
{
    if((shift <= 0) || (shift >= 32))
    {
        return (si32_t)0;
    }

    {
        si32_u32_t mask = ((si32_u32_t)1U << (si32_u32_t)shift) - 1U;
        si32_u32_t mod = (si32_u32_t)a & mask;
        return ct_u32_to_i32(mod);
    }
}

SI32_ATTR_CONST si32_bool_t si32_ct_is_power_of_two_f(const si32_t a)
{
    si32_u32_t v = (si32_u32_t)a;
    return ((v != 0U) && ((v & (v - 1U)) == 0U) && ((v >> 31U) == 0U)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_t si32_ct_select_3way_f(const si32_t neg_val, const si32_t zero_val, const si32_t pos_val,
                                             const si32_t selector)
{
    si32_bool_t is_neg = SI32_FALSE;
    si32_bool_t is_pos = SI32_FALSE;
    si32_u32_t neg_bit = (si32_u32_t)0U;
    si32_u32_t pos_bit = (si32_u32_t)0U;
    si32_u32_t neg_mask = (si32_u32_t)0U;
    si32_u32_t pos_mask = (si32_u32_t)0U;
    si32_u32_t zero_mask = (si32_u32_t)0U;
    si32_u32_t selected = (si32_u32_t)0U;

    /* neg_mask is all-ones if selector < 0 */
    is_neg = si32_ct_lt_f(selector, (si32_t)0);
    is_pos = si32_ct_gt_f(selector, (si32_t)0);
    neg_bit = ((si32_u32_t)is_neg) & 1U;
    pos_bit = ((si32_u32_t)is_pos) & 1U;
    neg_mask = (si32_u32_t)0U - (neg_bit & 1U);
    /* pos_mask is all-ones if selector > 0 */
    pos_mask = (si32_u32_t)0U - (pos_bit & 1U);
    pos_mask = pos_mask & ~neg_mask;
    zero_mask = ~(neg_mask | pos_mask);
    selected = ((si32_u32_t)neg_val & neg_mask) | ((si32_u32_t)zero_val & zero_mask) | ((si32_u32_t)pos_val & pos_mask);
    return ct_u32_to_i32(selected);
}

SI32_ATTR_PURE si32_t si32_ct_lookup_table_f(const si32_t* const table, const si32_t len, const si32_t index)
{
    si32_t i = (si32_t)0;
    si32_t result = (si32_t)0;
    if((table == SI32_NULL_PTR) || (len <= 0))
    {
        return (si32_t)0;
    }

    for(i = 0; i < len; i++)
    {
        /* Constant-time select: mask is all-ones when i == index */
        si32_u32_t diff = (si32_u32_t)0U;
        si32_u32_t eq = (si32_u32_t)0U;
        si32_u32_t mask = (si32_u32_t)0U;
        {
            si32_u32_t i_u32 = (si32_u32_t)i;
            si32_u32_t index_u32 = (si32_u32_t)index;
            diff = i_u32 ^ index_u32;
        }
        diff |= diff >> 16U;
        diff |= diff >> 8U;
        diff |= diff >> 4U;
        diff |= diff >> 2U;
        diff |= diff >> 1U;
        eq = (diff & 1U) ^ 1U;
        mask = (si32_u32_t)(-(si32_i32_t)eq); /* 0xFFFF... if eq, else 0 */
        {
            si32_u32_t merged = ((si32_u32_t)result & ~mask) | ((si32_u32_t)table[(si32_u32_t)i] & mask);
            result = ct_u32_to_i32(merged);
        }
    }

    return result;
}

SI32_ATTR_CONST si32_t si32_ct_cond_or_f(const si32_t a, const si32_t b, const si32_bool_t cond)
{
    /* Derive all-ones/all-zeros mask from boolean condition */
    si32_u32_t mask = (cond == SI32_TRUE) ? (si32_u32_t)0xFFFFFFFFU : (si32_u32_t)0U;
    si32_u32_t mixed = (si32_u32_t)a | ((si32_u32_t)b & mask);
    return ct_u32_to_i32(mixed);
}

SI32_ATTR_CONST si32_t si32_ct_min3_f(const si32_t a, const si32_t b, const si32_t c)
{
    return si32_ct_min_f(si32_ct_min_f(a, b), c);
}

SI32_ATTR_CONST si32_t si32_ct_max3_f(const si32_t a, const si32_t b, const si32_t c)
{
    return si32_ct_max_f(si32_ct_max_f(a, b), c);
}

SI32_ATTR_CONST si32_t si32_ct_median3_f(const si32_t a, const si32_t b, const si32_t c)
{
    si32_t lo = si32_ct_min_f(a, b);
    si32_t hi = si32_ct_max_f(a, b);
    return si32_ct_min_f(si32_ct_max_f(lo, c), hi);
}

SI32_ATTR_CONST si32_t si32_ct_clamp_symmetric_f(const si32_t value, const si32_t limit)
{
    si32_t lo = si32_ct_neg_f(si32_ct_abs_f(limit));
    si32_t hi = si32_ct_abs_f(limit);
    return si32_ct_clamp_f(value, lo, hi);
}

SI32_ATTR_PURE si32_bool_t si32_ct_eq_array_f(const si32_t* const a, const si32_t* const b, const si32_t len)
{
    si32_u32_t acc = 0U;
    si32_t i = (si32_t)0;
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR))
    {
        return SI32_FALSE;
    }

    for(i = 0; i < len; i++)
    {
        si32_u32_t word_a = (si32_u32_t)a[(si32_u32_t)i];
        si32_u32_t word_b = (si32_u32_t)b[(si32_u32_t)i];
        acc |= (word_a ^ word_b);
    }

    return (acc == 0U) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_PURE si32_comparison_t si32_ct_lex_cmp_array_f(const si32_t* const a, const si32_t* const b, const si32_t len)
{
    si32_t i = (si32_t)0;
    si32_u32_t lt_acc = 0U;
    si32_u32_t gt_acc = 0U;
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR))
    {
        return SI32_EQUAL;
    }

    /* Constant-time: accumulate first-difference using masks. * Once a difference is found (lt_acc|gt_acc != 0), later
     * elements * are masked out by 'decided'. */
    for(i = 0; i < len; i++)
    {
        si32_u32_t decided = lt_acc | gt_acc;
        si32_u32_t not_decided = ~decided;
        si32_i64_t ai = (si32_i64_t)a[(si32_u32_t)i];
        si32_i64_t bi = (si32_i64_t)b[(si32_u32_t)i];
        /* Signed diff fits in 33 bits; use 64-bit sign to detect */
        si32_i64_t diff = ai - bi;
        si32_u32_t is_neg = (si32_u32_t)((si32_u64_t)diff >> 63U);
        si32_u32_t is_pos = (si32_u32_t)((si32_u64_t)(-diff) >> 63U);
        lt_acc |= (is_neg & not_decided);
        gt_acc |= (is_pos & not_decided);
    }

    if(lt_acc != 0U)
    {
        return SI32_LESS;
    }

    if(gt_acc != 0U)
    {
        return SI32_GREATER;
    }

    return SI32_EQUAL;
}

SI32_ATTR_CONST si32_t si32_ct_mux_f(const si32_bool_t cond, const si32_t a, const si32_t b)
{
    si32_u32_t mask = (cond == SI32_TRUE) ? 0xFFFFFFFFU : 0U;
    si32_u32_t selected = ((si32_u32_t)a & mask) | ((si32_u32_t)b & ~mask);
    return ct_u32_to_i32(selected);
}

SI32_ATTR_PURE si32_bool_t si32_ct_eq_bytes_f(const si32_u8_t* const a, const si32_u8_t* const b, const si32_t len)
{
    si32_u32_t acc = 0U;
    si32_t i = (si32_t)0;
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR))
    {
        return SI32_FALSE;
    }

    for(i = 0; i < len; i++)
    {
        acc |= (si32_u32_t)(a[(si32_u32_t)i] ^ b[(si32_u32_t)i]);
    }

    return (acc == 0U) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_PURE si32_comparison_t si32_ct_cmp_limb_array_f(const si32_t* const a, const si32_t* const b,
                                                          const si32_t count)
{
    si32_t i = (si32_t)0;
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR))
    {
        return SI32_EQUAL;
    }

    for(i = count; i > 0; i--)
    {
        si32_t idx = i - (si32_t)1;

        if((si32_u32_t)a[(si32_u32_t)idx] < (si32_u32_t)b[(si32_u32_t)idx])
        {
            return SI32_LESS;
        }

        if((si32_u32_t)a[(si32_u32_t)idx] > (si32_u32_t)b[(si32_u32_t)idx])
        {
            return SI32_GREATER;
        }
    }

    return SI32_EQUAL;
}

si32_error_t si32_ct_cond_swap_limb_array_f(si32_t* const a, si32_t* const b, const si32_t count,
                                            const si32_bool_t swap)
{
    si32_t i = (si32_t)0;
    si32_u32_t mask = (swap == SI32_TRUE) ? 0xFFFFFFFFU : 0U;
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < count; i++)
    {
        si32_u32_t t = ((si32_u32_t)a[(si32_u32_t)i] ^ (si32_u32_t)b[(si32_u32_t)i]) & mask;
        si32_u32_t a_swapped = (si32_u32_t)a[(si32_u32_t)i] ^ t;
        si32_u32_t b_swapped = (si32_u32_t)b[(si32_u32_t)i] ^ t;
        a[(si32_u32_t)i] = ct_u32_to_i32(a_swapped);
        b[(si32_u32_t)i] = ct_u32_to_i32(b_swapped);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_ct_select_limb_array_f(const si32_t* const a, const si32_t* const b, const si32_t count,
                                         const si32_bool_t take_a, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_u32_t mask = (take_a == SI32_TRUE) ? 0xFFFFFFFFU : 0U;
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < count; i++)
    {
        si32_u32_t merged = ((si32_u32_t)a[(si32_u32_t)i] & mask) | ((si32_u32_t)b[(si32_u32_t)i] & ~mask);
        result[(si32_u32_t)i] = ct_u32_to_i32(merged);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_ct_find_first_nonzero_f(const si32_t* const values, const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = (si32_t)0; i < count; i++)
    {
        if(values[(si32_u32_t)i] != 0)
        {
            *result = i;
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_NOT_FOUND;
}

si32_error_t si32_ct_bitmap_popcount_f(const si32_t* const words, const si32_t word_count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t total = 0;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < word_count; i++)
    {
        si32_u32_t v = (si32_u32_t)words[(si32_u32_t)i];
        v = v - ((v >> 1U) & 0x55555555U);
        v = (v & 0x33333333U) + ((v >> 2U) & 0x33333333U);
        v = (v + (v >> 4U)) & 0x0F0F0F0FU;
        {
            si32_u32_t count_u32 = (v * 0x01010101U) >> 24U;
            total += ct_u32_to_i32(count_u32);
        }
    }

    *result = total;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_ct_mask_eq_zero_f(const si32_t a)
{
    si32_u32_t v = (si32_u32_t)a;
    v |= v >> 16U;
    v |= v >> 8U;
    v |= v >> 4U;
    v |= v >> 2U;
    v |= v >> 1U;
    {
        si32_u32_t mask = ((v & 1U) ^ 1U) * 0xFFFFFFFFU;
        return ct_u32_to_i32(mask);
    }
}

SI32_ATTR_CONST si32_t si32_ct_mask_lt_f(const si32_t a, const si32_t b)
{
    /* All-ones (0xFFFFFFFF) if a < b (signed), else all-zeros (0x00000000) */
    si32_i64_t delta = (si32_i64_t)a - (si32_i64_t)b;
    si32_u64_t delta_u64 = (si32_u64_t)delta;
    si32_u64_t lt_u64 = (delta_u64 >> 63U) & (si32_u64_t)1U;
    si32_u32_t lt = (si32_u32_t)lt_u64;
    /* Expand 0/1 to all-zero / all-ones mask: 0U - 1U = 0xFFFFFFFF */
    si32_u32_t mask_u = (si32_u32_t)0U - lt;
    return (si32_t)mask_u;
}

si32_error_t si32_ct_reduce_xor_array_f(const si32_t* const values, const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t acc = 0;
    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < count; i++)
    {
        acc ^= values[(si32_u32_t)i];
    }

    *result = acc;
    return SI32_SUCCESS;
}

si32_error_t si32_ct_count_nonzero_f(const si32_t* const values, const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t n = 0;
    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < count; i++)
    {
        si32_u32_t v = (si32_u32_t)values[(si32_u32_t)i];
        v |= v >> 16U;
        v |= v >> 8U;
        v |= v >> 4U;
        v |= v >> 2U;
        v |= v >> 1U;
        {
            si32_u32_t bit = v & 1U;
            n += ct_u32_to_i32(bit);
        }
    }

    *result = n;
    return SI32_SUCCESS;
}

si32_error_t si32_ct_find_mismatch_index_f(const si32_t* const left, const si32_t* const right, const si32_t count,
                                           si32_t* const result)
{
    si32_t i = (si32_t)0;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < count; i++)
    {
        if(left[(si32_u32_t)i] != right[(si32_u32_t)i])
        {
            *result = i;
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_NOT_FOUND;
}

si32_error_t si32_ct_bitmap_find_first_set_f(const si32_t* const words, const si32_t word_count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t bit = (si32_t)0;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < word_count; i++)
    {
        si32_u32_t w = (si32_u32_t)words[(si32_u32_t)i];
        if(w != 0U)
        {
            si32_u32_t found = 0U;
            si32_t first_bit = 0;
            for(bit = 0; bit < 32; bit++)
            {
                const si32_u32_t is_set = (si32_u32_t)((w >> (si32_u32_t)bit) & 1U);
                const si32_u32_t take = is_set & (found ^ 1U);
                const si32_u32_t mask = (si32_u32_t)(-(si32_i32_t)take);
                si32_u32_t merged = ((si32_u32_t)first_bit & ~mask) | ((si32_u32_t)bit & mask);
                first_bit = ct_u32_to_i32(merged);
                found |= is_set;
            }

            *result = ((i * 32) + first_bit);
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_NOT_FOUND;
}

si32_error_t si32_ct_bitmap_find_first_clear_f(const si32_t* const words, const si32_t word_count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t bit = (si32_t)0;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < word_count; i++)
    {
        if((si32_u32_t)words[(si32_u32_t)i] != 0xFFFFFFFFU)
        {
            si32_u32_t w = ~(si32_u32_t)words[(si32_u32_t)i];
            si32_u32_t found = 0U;
            si32_t first_bit = 0;
            for(bit = 0; bit < 32; bit++)
            {
                const si32_u32_t is_clear = (si32_u32_t)((w >> (si32_u32_t)bit) & 1U);
                const si32_u32_t take = is_clear & (found ^ 1U);
                const si32_u32_t mask = (si32_u32_t)(-(si32_i32_t)take);
                si32_u32_t merged = ((si32_u32_t)first_bit & ~mask) | ((si32_u32_t)bit & mask);
                first_bit = ct_u32_to_i32(merged);
                found |= is_clear;
            }

            *result = ((i * 32) + first_bit);
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_NOT_FOUND;
}
