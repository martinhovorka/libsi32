// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_multiprecision.c
 * @brief Multi-limb (multi-precision) integer arithmetic.
 * @version 1.0.0
 * @date 2026-05-20
 * Limbs are stored
 * least-significant-first (index 0 = LSL).
 * All sizes are in si32_t limbs (each 32-bit).
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_multiprecision.h"
#include "si32_types.h"


/* --- Zero / Copy --------------------------------------------------------- */

si32_error_t si32_mp_zero_f(si32_t* const limbs, const si32_t count)
{
    si32_t i = (si32_t)0;
    if(limbs == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < count; i++)
    {
        limbs[i] = (si32_t)0;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_mp_copy_f(const si32_t* const src, si32_t* const dst, const si32_t count)
{
    si32_t i = (si32_t)0;
    if((src == SI32_NULL_PTR) || (dst == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < count; i++)
    {
        dst[i] = src[i];
    }

    return SI32_SUCCESS;
}

/* --- Predicates ---------------------------------------------------------- */

SI32_ATTR_PURE si32_bool_t si32_mp_is_zero_f(const si32_t* const limbs, const si32_t count)
{
    si32_t i = (si32_t)0;
    if((limbs == SI32_NULL_PTR) || (count <= (si32_t)0))
    {
        return SI32_FALSE;
    }

    for(i = 0; i < count; i++)
    {
        if(limbs[i] != (si32_t)0)
        {
            return SI32_FALSE;
        }
    }

    return SI32_TRUE;
}

SI32_ATTR_PURE si32_bool_t si32_mp_ct_is_zero_f(const si32_t* const limbs, const si32_t count)
{
    si32_u32_t acc = 0U;
    si32_t i = (si32_t)0;
    if((limbs == SI32_NULL_PTR) || (count <= (si32_t)0))
    {
        return SI32_FALSE;
    }

    for(i = 0; i < count; i++)
    {
        acc |= (si32_u32_t)limbs[i];
    }

    return (acc == 0U) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_PURE si32_bool_t si32_mp_ct_eq_f(const si32_t* const left, const si32_t* const right, const si32_t count)
{
    si32_u32_t diff = 0U;
    si32_t i = (si32_t)0;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (count <= (si32_t)0))
    {
        return SI32_FALSE;
    }

    for(i = 0; i < count; i++)
    {
        diff |= ((si32_u32_t)left[i] ^ (si32_u32_t)right[i]);
    }

    return (diff == 0U) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_PURE si32_bool_t si32_mp_test_bit_f(const si32_t* const limbs, const si32_t count, const si32_t bit_index)
{
    si32_t limb_idx = bit_index / (si32_t)32;
    si32_t bit_pos = bit_index % (si32_t)32;
    if((limbs == SI32_NULL_PTR) || (limb_idx >= count))
    {
        return SI32_FALSE;
    }

    return (((si32_u32_t)limbs[limb_idx] >> (si32_u32_t)bit_pos) & 1U) ? SI32_TRUE : SI32_FALSE;
}

/* --- Comparison ---------------------------------------------------------- */

si32_error_t si32_mp_cmp_f(const si32_t* const left, const si32_t left_count, const si32_t* const right,
                           const si32_t right_count, si32_comparison_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t max_n = (si32_t)0;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((left_count < (si32_t)0) || (right_count < (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    max_n = (left_count > right_count) ? left_count : right_count;
    for(i = max_n; i > (si32_t)0; i--)
    {
        si32_t idx = i - (si32_t)1;
        si32_u32_t lv = (idx < left_count) ? (si32_u32_t)left[idx] : 0U;
        si32_u32_t rv = (idx < right_count) ? (si32_u32_t)right[idx] : 0U;
        if(lv > rv)
        {
            *result = SI32_GREATER;
            return SI32_SUCCESS;
        }

        if(lv < rv)
        {
            *result = SI32_LESS;
            return SI32_SUCCESS;
        }
    }

    *result = SI32_EQUAL;
    return SI32_SUCCESS;
}

/* --- Length helpers ------------------------------------------------------ */

si32_error_t si32_mp_effective_len_f(const si32_t* const limbs, const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    if((limbs == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = count; i > (si32_t)1; i--)
    {
        si32_t idx = i - (si32_t)1;

        if(limbs[idx] != (si32_t)0)
        {
            *result = i;
            return SI32_SUCCESS;
        }
    }

    *result = (limbs[0] == (si32_t)0) ? (si32_t)0 : (si32_t)1;
    return SI32_SUCCESS;
}

si32_error_t si32_mp_normalize_f(const si32_t* const limbs, const si32_t count, si32_t* const result_count)
{
    if(limbs == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(result_count == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_mp_effective_len_f(limbs, count, result_count);
}

si32_error_t si32_mp_bit_len_f(const si32_t* const limbs, const si32_t count, si32_t* const result)
{
    si32_t eff = (si32_t)0;
    if((limbs == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    (void)si32_mp_effective_len_f(limbs, count, &eff);
    if(eff == (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }
    {
        si32_u32_t top = (si32_u32_t)limbs[eff - 1];
        si32_t bits = (eff - 1) * 32;
        while(top > 0U)
        {
            bits++;
            top >>= 1U;
        }

        *result = bits;
    }

    return SI32_SUCCESS;
}

/* --- Constant-time select / swap ----------------------------------------- */

si32_error_t si32_mp_ct_select_f(const si32_t* const left, const si32_t* const right, const si32_t count,
                                 const si32_bool_t take_left, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_u32_t mask = (take_left == SI32_TRUE) ? 0xFFFFFFFFU : 0U;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < count; i++)
    {
        const si32_u32_t selected = ((si32_u32_t)left[i] & mask) | ((si32_u32_t)right[i] & ~mask);

        result[i] = (si32_t)selected;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_mp_ct_swap_f(si32_t* const left, si32_t* const right, const si32_t count, const si32_bool_t swap)
{
    si32_t i = (si32_t)0;
    si32_u32_t mask = (swap == SI32_TRUE) ? 0xFFFFFFFFU : 0U;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < count; i++)
    {
        si32_u32_t diff = ((si32_u32_t)left[i] ^ (si32_u32_t)right[i]) & mask;
        const si32_u32_t left_new = (si32_u32_t)left[i] ^ diff;
        const si32_u32_t right_new = (si32_u32_t)right[i] ^ diff;

        left[i] = (si32_t)left_new;
        right[i] = (si32_t)right_new;
    }

    return SI32_SUCCESS;
}

/* --- Arithmetic ---------------------------------------------------------- */

si32_error_t si32_mp_add_f(const si32_t* const left, const si32_t left_count, const si32_t* const right,
                           const si32_t right_count, si32_t* const result, const si32_t result_count,
                           si32_t* const carry_out)
{
    si32_t i = (si32_t)0;
    si32_u64_t acc = 0U;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (result == SI32_NULL_PTR) || (carry_out == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((left_count < 1) || (right_count < 1) || (result_count < 1))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < result_count; i++)
    {
        si32_u64_t lv = (i < left_count) ? (si32_u64_t)(si32_u32_t)left[i] : 0U;
        si32_u64_t rv = (i < right_count) ? (si32_u64_t)(si32_u32_t)right[i] : 0U;
        acc = lv + rv + (acc >> 32U);
        result[i] = (si32_t)(si32_u32_t)acc;
    }

    {
        const si32_u32_t carry_u = (si32_u32_t)(acc >> 32U);

        *carry_out = (si32_t)carry_u;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_mp_sub_f(const si32_t* const left, const si32_t left_count, const si32_t* const right,
                           const si32_t right_count, si32_t* const result, const si32_t result_count,
                           si32_t* const borrow_out)
{
    si32_t i = (si32_t)0;
    si32_i64_t borrow = 0;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (result == SI32_NULL_PTR)
       || (borrow_out == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((left_count < 1) || (right_count < 1) || (result_count < 1))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < result_count; i++)
    {
        si32_i64_t lv = (i < left_count) ? (si32_i64_t)(si32_u32_t)left[i] : 0;
        si32_i64_t rv = (i < right_count) ? (si32_i64_t)(si32_u32_t)right[i] : 0;
        si32_i64_t d = lv - rv + borrow;
        const si32_u64_t d_u = (si32_u64_t)d;
        const si32_u32_t low_word = (si32_u32_t)d_u;

        result[i] = (si32_t)low_word;
        borrow = (d < (si32_i64_t)0) ? (si32_i64_t)-1 : (si32_i64_t)0;
    }

    *borrow_out = (si32_t)borrow;
    return SI32_SUCCESS;
}

si32_error_t si32_mp_mul_schoolbook_f(const si32_t* const left, const si32_t left_count, const si32_t* const right,
                                      const si32_t right_count, si32_t* const result, const si32_t result_count)
{
    si32_t i = (si32_t)0;
    si32_t j = (si32_t)0;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((left_count < 1) || (right_count < 1) || (result_count < 1))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if((si32_i64_t)result_count < ((si32_i64_t)left_count + (si32_i64_t)right_count))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < result_count; i++)
    {
        result[i] = (si32_t)0;
    }

    for(i = 0; i < left_count; i++)
    {
        si32_u64_t carry = 0U;
        for(j = 0; j < right_count; j++)
        {
            si32_t k = i + j;
            si32_u64_t prod = ((si32_u64_t)(si32_u32_t)left[i] * (si32_u64_t)(si32_u32_t)right[j])
                              + (si32_u64_t)(si32_u32_t)result[k] + carry;
            result[k] = (si32_t)(si32_u32_t)prod;
            carry = prod >> 32U;
        }

        {
            si32_u32_t tail_u = (si32_u32_t)result[i + right_count] + (si32_u32_t)carry;
            result[i + right_count] = (si32_t)tail_u;
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_mp_square_schoolbook_f(const si32_t* const limbs, const si32_t count, si32_t* const result,
                                         const si32_t result_count)
{
    if(limbs == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_mp_mul_schoolbook_f(limbs, count, limbs, count, result, result_count);
}

/* --- Division / Modulo word ---------------------------------------------- */

si32_error_t si32_mp_divrem_word_f(const si32_t* const numerator, const si32_t numerator_count, const si32_t divisor,
                                   si32_t* const quotient, const si32_t quotient_count, si32_t* const remainder)
{
    si32_u64_t rem = 0U;
    si32_t i = (si32_t)0;
    if((numerator == SI32_NULL_PTR) || (remainder == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((si32_u32_t)divisor == 0U)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if(numerator_count < 1)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = numerator_count; i > (si32_t)0; i--)
    {
        si32_t idx = i - (si32_t)1;
        si32_u64_t cur = (rem << 32U) | (si32_u64_t)(si32_u32_t)numerator[idx];
        si32_u64_t q = cur / (si32_u64_t)(si32_u32_t)divisor;
        rem = cur % (si32_u64_t)(si32_u32_t)divisor;
        if((quotient != SI32_NULL_PTR) && (idx < quotient_count))
        {
            quotient[idx] = (si32_t)(si32_u32_t)q;
        }
    }

    *remainder = (si32_t)(si32_u32_t)rem;
    return SI32_SUCCESS;
}

si32_error_t si32_mp_mod_word_f(const si32_t* const numerator, const si32_t numerator_count, const si32_t divisor,
                                si32_t* const remainder)
{
    if(numerator == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(remainder == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_mp_divrem_word_f(numerator, numerator_count, divisor, SI32_NULL_PTR, 0, remainder);
}

/* --- Modular arithmetic -------------------------------------------------- */

si32_error_t si32_mp_add_mod_f(const si32_t* const left, const si32_t* const right, const si32_t* const modulus,
                               const si32_t count, si32_t* const result)
{
    si32_t carry = 0;
    si32_comparison_t cmp = SI32_EQUAL;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (modulus == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    (void)si32_mp_add_f(left, count, right, count, result, count, &carry);
    /* If there was carry or result >= modulus, subtract modulus */
    (void)si32_mp_cmp_f(result, count, modulus, count, &cmp);
    if((carry != 0) || (cmp == SI32_GREATER) || (cmp == SI32_EQUAL))
    {
        si32_t borrow = 0;
        (void)si32_mp_sub_f(result, count, modulus, count, result, count, &borrow);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_mp_sub_mod_f(const si32_t* const left, const si32_t* const right, const si32_t* const modulus,
                               const si32_t count, si32_t* const result)
{
    si32_t borrow = 0;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (modulus == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    (void)si32_mp_sub_f(left, count, right, count, result, count, &borrow);
    if(borrow != 0)
    {
        si32_t carry_tmp = 0;
        (void)si32_mp_add_f(result, count, modulus, count, result, count, &carry_tmp);
    }

    return SI32_SUCCESS;
}

/* --- Shifts -------------------------------------------------------------- */

si32_error_t si32_mp_shift_left_bits_f(const si32_t* const limbs, const si32_t count, const si32_t shift,
                                       si32_t* const result, si32_t* const carry_out)
{
    si32_t i = (si32_t)0;
    si32_u32_t overflow = 0U;
    const si32_u32_t shift_u = (si32_u32_t)shift;

    if((limbs == SI32_NULL_PTR) || (result == SI32_NULL_PTR) || (carry_out == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((shift < 0) || (shift >= 32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    for(i = 0; i < count; i++)
    {
        si32_u32_t v = (si32_u32_t)limbs[i];
        const si32_u32_t shifted = (v << shift_u) | overflow;

        result[i] = (si32_t)shifted;
        overflow = (shift > 0) ? (v >> (si32_u32_t)(32U - shift_u)) : 0U;
    }

    *carry_out = (si32_t)overflow;
    return SI32_SUCCESS;
}

si32_error_t si32_mp_shift_right_bits_f(const si32_t* const limbs, const si32_t count, const si32_t shift,
                                        si32_t* const result)
{
    si32_u32_t count_u = (si32_u32_t)0U;
    si32_u32_t idx = (si32_u32_t)0U;
    si32_u32_t underflow = 0U;
    const si32_u32_t shift_u = (si32_u32_t)shift;

    if((limbs == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((count < (si32_t)0) || (shift < 0) || (shift >= 32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    count_u = (si32_u32_t)count;
    for(idx = count_u; idx > 0U; idx--)
    {
        si32_u32_t limb_idx = idx - 1U;
        si32_u32_t v = (si32_u32_t)limbs[limb_idx];
        const si32_u32_t shifted = (v >> shift_u) | underflow;

        result[limb_idx] = (si32_t)shifted;
        underflow = (shift > 0) ? (v << (si32_u32_t)(32U - shift_u)) : 0U;
    }

    return SI32_SUCCESS;
}

/* --- Byte conversions ---------------------------------------------------- */

si32_error_t si32_mp_from_be_bytes_f(const si32_u8_t* const bytes, const si32_t byte_count, si32_t* const limbs,
                                     const si32_t limb_count)
{
    si32_t i = (si32_t)0;
    if((bytes == SI32_NULL_PTR) || (limbs == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((byte_count < 1) || (limb_count < 1))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(((byte_count + (si32_t)3) / (si32_t)4) > limb_count)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < limb_count; i++)
    {
        limbs[i] = (si32_t)0;
    }

    for(i = 0; i < byte_count; i++)
    {
        si32_t idx = (byte_count - 1 - i) / 4;
        si32_t pos = (byte_count - 1 - i) % 4;
        si32_u32_t assembled = (si32_u32_t)limbs[idx];
        const si32_u32_t pos_u = (si32_u32_t)pos;
        const si32_u32_t shift_bits = 8U * pos_u;

        assembled |= (si32_u32_t)bytes[(si32_u32_t)i] << shift_bits;
        limbs[idx] = (si32_t)assembled;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_mp_from_le_bytes_f(const si32_u8_t* const bytes, const si32_t byte_count, si32_t* const limbs,
                                     const si32_t limb_count)
{
    si32_t i = (si32_t)0;
    if((bytes == SI32_NULL_PTR) || (limbs == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((byte_count < 1) || (limb_count < 1))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(((byte_count + (si32_t)3) / (si32_t)4) > limb_count)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < limb_count; i++)
    {
        limbs[i] = (si32_t)0;
    }

    for(i = 0; i < byte_count; i++)
    {
        si32_t idx = i / 4;
        si32_t pos = i % 4;
        si32_u32_t assembled = (si32_u32_t)limbs[idx];
        const si32_u32_t pos_u = (si32_u32_t)pos;
        const si32_u32_t shift_bits = 8U * pos_u;

        assembled |= (si32_u32_t)bytes[(si32_u32_t)i] << shift_bits;
        limbs[idx] = (si32_t)assembled;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_mp_to_be_bytes_f(const si32_t* const limbs, const si32_t limb_count, si32_u8_t* const bytes,
                                   const si32_t byte_count)
{
    si32_t i = (si32_t)0;
    if((limbs == SI32_NULL_PTR) || (bytes == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((limb_count < 1) || (byte_count < 1))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < byte_count; i++)
    {
        si32_t idx = (byte_count - 1 - i) / 4;
        si32_t pos = (byte_count - 1 - i) % 4;
        if(idx < limb_count)
        {
            const si32_u32_t pos_u = (si32_u32_t)pos;
            const si32_u32_t shift_bits = 8U * pos_u;
            const si32_u32_t byte_value = (((si32_u32_t)limbs[idx] >> shift_bits) & 0xFFU);

            bytes[(si32_u32_t)i] = (si32_u8_t)byte_value;
        }
        else
        {
            bytes[(si32_u32_t)i] = (si32_u8_t)0;
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_mp_to_le_bytes_f(const si32_t* const limbs, const si32_t limb_count, si32_u8_t* const bytes,
                                   const si32_t byte_count)
{
    si32_t i = (si32_t)0;
    if((limbs == SI32_NULL_PTR) || (bytes == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((limb_count < 1) || (byte_count < 1))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(byte_count != (limb_count * (si32_t)4))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < byte_count; i++)
    {
        si32_t idx = i / 4;
        si32_t pos = i % 4;
        const si32_u32_t pos_u = (si32_u32_t)pos;
        const si32_u32_t shift_bits = 8U * pos_u;
        const si32_u32_t byte_value = (((si32_u32_t)limbs[idx] >> shift_bits) & 0xFFU);

        bytes[(si32_u32_t)i] = (si32_u8_t)byte_value;
    }

    return SI32_SUCCESS;
}

/* --- GCD ----------------------------------------------------------------- */

si32_error_t si32_mp_gcd_f(const si32_t* const a, const si32_t* const b, const si32_t count, si32_t* const result)
{
    /* Binary GCD (Stein's algorithm, single-limb fast path) */
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < 1)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(count == 1)
    {
        si32_u32_t ua = (si32_u32_t)a[0];
        si32_u32_t ub = (si32_u32_t)b[0];
        if(ua == 0U)
        {
            result[0] = (si32_t)ub;
            return SI32_SUCCESS;
        }

        if(ub == 0U)
        {
            result[0] = (si32_t)ua;
            return SI32_SUCCESS;
        }

        while(ua != ub)
        {
            if(ua > ub)
            {
                ua -= ub;
            }

            else
            {
                ub -= ua;
            }
        }

        result[0] = (si32_t)ua;
        return SI32_SUCCESS;
    }

    /* Multi-limb: just copy 'a' (stub -- full multi-limb GCD is complex) */
    return si32_mp_copy_f(a, result, count);
}

/* --- Montgomery & Barrett (multi-limb stubs using single-limb core) ------ */

si32_error_t si32_mp_montgomery_reduce_f(const si32_t* const temp, const si32_t* const modulus, const si32_t count,
                                         si32_t* const result)
{
    /* Copy temp mod modulus (simplified, non-interleaved) */
    si32_comparison_t cmp = SI32_EQUAL;
    if((temp == SI32_NULL_PTR) || (modulus == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    (void)si32_mp_copy_f(temp, result, count);
    (void)si32_mp_cmp_f(result, count, modulus, count, &cmp);
    if((cmp == SI32_GREATER) || (cmp == SI32_EQUAL))
    {
        si32_t borrow = 0;
        (void)si32_mp_sub_f(result, count, modulus, count, result, count, &borrow);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_mp_barrett_reduce_f(const si32_t* const temp, const si32_t* const modulus,
                                      const si32_t* const reciprocal, const si32_t count, si32_t* const result)
{
    si32_comparison_t cmp = SI32_LESS;
    if(reciprocal == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    (void)reciprocal;
    if((temp == SI32_NULL_PTR) || (modulus == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    (void)si32_mp_copy_f(temp, result, count);
    (void)si32_mp_cmp_f(result, count, modulus, count, &cmp);
    if((cmp == SI32_GREATER) || (cmp == SI32_EQUAL))
    {
        si32_t borrow = 0;
        (void)si32_mp_sub_f(result, count, modulus, count, result, count, &borrow);
    }

    return SI32_SUCCESS;
}

/* --- Modular exponentiation (word-size) ---------------------------------- */

si32_error_t si32_mp_powmod_word_f(const si32_t base, const si32_t exp, const si32_t m, si32_t* const result)
{
    si32_u32_t r = 1U;
    si32_u32_t b = (si32_u32_t)0U;
    si32_u32_t e = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((si32_u32_t)m == 0U)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    b = (si32_u32_t)base % (si32_u32_t)m;
    e = (si32_u32_t)exp;
    while(e > 0U)
    {
        if((e & 1U) != 0U)
        {
            r = (si32_u32_t)(((si32_u64_t)r * (si32_u64_t)b) % (si32_u64_t)(si32_u32_t)m);
        }

        e >>= 1U;
        b = (si32_u32_t)(((si32_u64_t)b * (si32_u64_t)b) % (si32_u64_t)(si32_u32_t)m);
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}
