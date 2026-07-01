// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_primitives.c
 * @brief Implementation of si32_primitives.h -- low-level building blocks.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_primitives.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t) - 2147483647) - (si32_i64_t)1)

/** @endcond */


SI32_ATTR_CONST static si32_t si32_low_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/* ------------------------------------------------------------------------- * Multi-precision arithmetic helpers *
 * ---------------------------------------------------------------------- */

si32_error_t si32_low_carry_add_f(const si32_t a, const si32_t b, const si32_t carry_in, si32_t* const result,
                                  si32_t* const carry_out)
{
    si32_u64_t ua = (si32_u64_t)0U;
    si32_u64_t ub = (si32_u64_t)0U;
    si32_u64_t uc = (si32_u64_t)0U;
    si32_u64_t sum = (si32_u64_t)0U;

    if((result == SI32_NULL_PTR) || (carry_out == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    ua = (si32_u64_t)(si32_u32_t)a;
    ub = (si32_u64_t)(si32_u32_t)b;
    uc = (si32_u64_t)(si32_u32_t)((carry_in != 0) ? 1 : 0);
    sum = ua + ub + uc;

    *result = (si32_t)(si32_u32_t)(sum & (si32_u64_t)0xFFFFFFFFU);
    *carry_out = (si32_t)(si32_u32_t)((sum >> 32U) & (si32_u64_t)1U);

    return SI32_SUCCESS;
}

si32_error_t si32_low_borrow_sub_f(const si32_t a, const si32_t b, const si32_t borrow_in, si32_t* const result,
                                   si32_t* const borrow_out)
{
    si32_u64_t ua = (si32_u64_t)0U;
    si32_u64_t ub = (si32_u64_t)0U;
    si32_u64_t ubr = (si32_u64_t)0U;
    si32_u64_t diff = (si32_u64_t)0U;

    if((result == SI32_NULL_PTR) || (borrow_out == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    ua = (si32_u64_t)(si32_u32_t)a;
    ub = (si32_u64_t)(si32_u32_t)b;
    ubr = (si32_u64_t)(si32_u32_t)((borrow_in != 0) ? 1 : 0);
    diff = ua - ub - ubr;

    *result = (si32_t)(si32_u32_t)(diff & (si32_u64_t)0xFFFFFFFFU);
    *borrow_out = (si32_t)(si32_u32_t)((diff >> 63U) & (si32_u64_t)1U);

    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Hash / mixing primitives *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_low_mix_hash_f(const si32_t a)
{
    /* Murmur3-inspired finalizer (bijective). */
    si32_u32_t x = (si32_u32_t)a;
    x ^= (x >> 16U);
    x *= 0x85EBCA6BU;
    x ^= (x >> 13U);
    x *= 0xC2B2AE35U;
    x ^= (x >> 16U);
    return (si32_t)x;
}

SI32_ATTR_CONST si32_t si32_low_unmix_hash_f(const si32_t a)
{
    /* Bijective inverse of si32_low_mix_hash_f. */
    si32_u32_t x = (si32_u32_t)a;
    x ^= (x >> 16U);
    x *= 0x7ED1B41DU; /* modular inverse of 0xC2B2AE35 mod 2^32 */
    x ^= (x >> 13U) ^ (x >> 26U);
    x *= 0xA5CB9243U; /* modular inverse of 0x85EBCA6B mod 2^32 */
    x ^= (x >> 16U);
    return (si32_t)x;
}

SI32_ATTR_CONST si32_t si32_low_hash_combine_f(const si32_t h1, const si32_t h2)
{
    /* Boost hash_combine pattern. */
    si32_u32_t seed = (si32_u32_t)h1;
    seed ^= (si32_u32_t)h2 + 0x9E3779B9U + (seed << 6U) + (seed >> 2U);
    return (si32_t)seed;
}

SI32_ATTR_CONST si32_t si32_low_splat_byte_f(const si32_u8_t byte)
{
    si32_u32_t b = (si32_u32_t)byte;
    return si32_low_from_u32_f(b | (b << 8U) | (b << 16U) | (b << 24U));
}

SI32_ATTR_CONST si32_t si32_low_ternary_logic_f(const si32_t a, const si32_t b, const si32_t c,
                                                const si32_u8_t truth_table)
{
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t ub = (si32_u32_t)b;
    si32_u32_t uc = (si32_u32_t)c;
    si32_u32_t res = 0U;
    si32_u32_t i = (si32_u32_t)0U;

    /* Evaluate bit-by-bit using the 8-bit truth table. */
    for(i = 0U; i < 32U; i++)
    {
        si32_u32_t ba = (ua >> i) & 1U;
        si32_u32_t bb = (ub >> i) & 1U;
        si32_u32_t bc = (uc >> i) & 1U;
        si32_u32_t idx = (ba << 2U) | (bb << 1U) | bc;
        si32_u32_t bit = ((si32_u32_t)truth_table >> idx) & 1U;
        res |= (bit << i);
    }

    return (si32_t)res;
}

si32_error_t si32_low_bit_interleave3_f(const si32_t x, const si32_t y, const si32_t z, si32_t* const result)
{
    si32_u32_t ux = (si32_u32_t)0U;
    si32_u32_t uy = (si32_u32_t)0U;
    si32_u32_t uz = (si32_u32_t)0U;
    si32_u32_t morton = (si32_u32_t)0U;
    si32_u32_t i = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((x < (si32_t)0) || (x > (si32_t)1023) || (y < (si32_t)0) || (y > (si32_t)1023) || (z < (si32_t)0)
       || (z > (si32_t)1023))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    ux = (si32_u32_t)x;
    uy = (si32_u32_t)y;
    uz = (si32_u32_t)z;
    morton = 0U;

    for(i = 0U; i < 10U; i++)
    {
        morton |= ((ux >> i) & 1U) << ((3U * i) + 2U);
        morton |= ((uy >> i) & 1U) << ((3U * i) + 1U);
        morton |= ((uz >> i) & 1U) << (3U * i);
    }

    *result = (si32_t)morton;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_low_funnel_shl_f(const si32_t hi, const si32_t lo, const si32_t shift)
{
    si32_u64_t combined = (si32_u64_t)0U;
    si32_u32_t s = (si32_u32_t)shift & 31U;

    combined = ((si32_u64_t)(si32_u32_t)hi << 32U) | (si32_u64_t)(si32_u32_t)lo;
    combined <<= s;

    return (si32_t)(si32_u32_t)(combined >> 32U);
}

SI32_ATTR_CONST si32_t si32_low_funnel_shr_f(const si32_t hi, const si32_t lo, const si32_t shift)
{
    si32_u64_t combined = (si32_u64_t)0U;
    si32_u32_t s = (si32_u32_t)shift & 31U;

    combined = ((si32_u64_t)(si32_u32_t)hi << 32U) | (si32_u64_t)(si32_u32_t)lo;
    combined >>= s;

    return (si32_t)(si32_u32_t)(combined & (si32_u64_t)0xFFFFFFFFU);
}

SI32_ATTR_CONST si32_t si32_low_fnv1a_step_f(const si32_t hash, const si32_t byte)
{
    /* FNV-1a: hash = (hash XOR octet) * 16777619 */
    si32_u32_t h = (si32_u32_t)hash;
    si32_u32_t b = (si32_u32_t)byte & 0xFFU;
    h ^= b;
    h *= 16777619U;
    return (si32_t)h;
}

SI32_ATTR_CONST si32_t si32_low_murmur3_fmix_f(const si32_t a)
{
    si32_u32_t x = (si32_u32_t)a;
    x ^= (x >> 16U);
    x *= 0x85EBCA6BU;
    x ^= (x >> 13U);
    x *= 0xC2B2AE35U;
    x ^= (x >> 16U);
    return (si32_t)x;
}

SI32_ATTR_CONST si32_t si32_low_wang_hash_f(const si32_t a)
{
    si32_u32_t x = (si32_u32_t)a;
    x = (~x) + (x << 21U);
    x = x ^ (x >> 24U);
    x = (x + (x << 3U)) + (x << 8U);
    x = x ^ (x >> 14U);
    x = (x + (x << 2U)) + (x << 4U);
    x = x ^ (x >> 28U);
    x = x + (x << 31U);
    return (si32_t)x;
}

SI32_ATTR_CONST si32_t si32_low_xorshift32_f(const si32_t state)
{
    si32_u32_t x = (state != 0) ? (si32_u32_t)state : 1U;
    x ^= x << 13U;
    x ^= x >> 17U;
    x ^= x << 5U;
    return (si32_t)x;
}

si32_error_t si32_low_bit_permute_f(const si32_t value, const si32_t* const perm_table, const si32_t n,
                                    si32_t* const result)
{
    si32_u32_t out = 0U;
    si32_t i = (si32_t)0;

    if((perm_table == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((n < (si32_t)1) || (n > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    for(i = (si32_t)0; i < n; i++)
    {
        si32_u32_t src_bit = (si32_u32_t)0U;
        si32_t dst = perm_table[i];
        if((dst < (si32_t)0) || (dst > (si32_t)31))
        {
            return SI32_ERROR_OUT_OF_RANGE;
        }

        src_bit = ((si32_u32_t)value >> (si32_u32_t)i) & 1U;
        out |= src_bit << (si32_u32_t)dst;
    }

    *result = (si32_t)out;
    return SI32_SUCCESS;
}

SI32_ATTR_PURE si32_t si32_low_sbox_lookup_ct_f(const si32_t* const sbox, const si32_t sbox_len, const si32_t index)
{
    si32_t result = (si32_t)0;
    si32_t i = (si32_t)0;

    if((sbox == SI32_NULL_PTR) || (sbox_len <= (si32_t)0))
    {
        return (si32_t)0;
    }

    /* Constant-time scan: accumulate into result for matching index only. */
    for(i = (si32_t)0; i < sbox_len; i++)
    {
        /* mask = 0xFFFFFFFF when i == index, else 0 */
        si32_u32_t eq = (si32_u32_t)((i == index) ? 1 : 0);
        si32_u32_t mask = ~(eq - 1U);
        result = si32_low_from_u32_f(((si32_u32_t)result & ~mask) | ((si32_u32_t)sbox[i] & mask));
    }

    return result;
}

si32_error_t si32_low_feistel_round_f(const si32_t left, const si32_t right, const si32_t key, si32_t* const new_left,
                                      si32_t* const new_right)
{
    si32_t f = (si32_t)0;

    if((new_left == SI32_NULL_PTR) || (new_right == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* f(R, key): combine right and key via mix_hash */
    f = si32_low_mix_hash_f(right ^ key);
    *new_left = right;
    *new_right = si32_low_from_u32_f((si32_u32_t)left ^ (si32_u32_t)f);

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_low_galois_lfsr_step_f(const si32_t state, const si32_t polynomial)
{
    si32_u32_t s = (si32_u32_t)state;
    si32_u32_t poly = (si32_u32_t)polynomial;
    si32_u32_t lsb = s & 1U;
    /* mask = 0xFFFFFFFF if lsb==1, else 0 */
    si32_u32_t mask = (si32_u32_t)(-(si32_i32_t)lsb);
    s = (s >> 1U) ^ (poly & mask);
    return (si32_t)s;
}

si32_error_t si32_low_carrying_mul_f(const si32_t a, const si32_t b, const si32_t carry, si32_t* const lo,
                                     si32_t* const hi)
{
    si32_u64_t ua = (si32_u64_t)0U;
    si32_u64_t ub = (si32_u64_t)0U;
    si32_u64_t uc = (si32_u64_t)0U;
    si32_u64_t prod = (si32_u64_t)0U;

    if((lo == SI32_NULL_PTR) || (hi == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    ua = (si32_u64_t)(si32_u32_t)a;
    ub = (si32_u64_t)(si32_u32_t)b;
    uc = (si32_u64_t)(si32_u32_t)carry;
    prod = (ua * ub) + uc;

    *lo = (si32_t)(si32_u32_t)(prod & (si32_u64_t)0xFFFFFFFFU);
    *hi = (si32_t)(si32_u32_t)(prod >> 32U);

    return SI32_SUCCESS;
}

si32_error_t si32_low_shift_left_array_f(si32_t* const arr, const si32_t len, const si32_t shift)
{
    si32_t word_shift = (si32_t)0;
    si32_t bit_shift = (si32_t)0;
    si32_u32_t len_u = (si32_u32_t)0U;
    si32_u32_t word_shift_u = (si32_u32_t)0U;
    si32_u32_t idx = (si32_u32_t)0U;

    if(arr == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((len < (si32_t)0) || (shift < (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(len == (si32_t)0)
    {
        return SI32_SUCCESS;
    }

    word_shift = shift / (si32_t)32;
    bit_shift = shift % (si32_t)32;
    len_u = (si32_u32_t)len;
    word_shift_u = (si32_u32_t)word_shift;

    /* Shift words left */
    for(idx = len_u; idx > 0U; idx--)
    {
        si32_u32_t dst = idx - 1U;
        arr[dst] = (dst >= word_shift_u) ? arr[dst - word_shift_u] : (si32_t)0;
    }

    /* Shift bits within words */
    if(bit_shift > (si32_t)0)
    {
        for(idx = len_u; idx > 0U; idx--)
        {
            si32_u32_t dst = idx - 1U;
            si32_t carry_shift_s = (si32_t)32 - bit_shift;
            si32_u32_t carry_shift = (si32_u32_t)carry_shift_s;
            si32_u32_t hi_bits = (dst > 0U) ? ((si32_u32_t)arr[dst - 1U] >> carry_shift) : 0U;
            arr[dst] = si32_low_from_u32_f(((si32_u32_t)arr[dst] << (si32_u32_t)bit_shift) | hi_bits);
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_low_shift_right_array_f(si32_t* const arr, const si32_t len, const si32_t shift)
{
    si32_t word_shift = (si32_t)0;
    si32_t bit_shift = (si32_t)0;
    si32_t i = (si32_t)0;

    if(arr == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((len < (si32_t)0) || (shift < (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(len == (si32_t)0)
    {
        return SI32_SUCCESS;
    }

    word_shift = shift / (si32_t)32;
    bit_shift = shift % (si32_t)32;

    /* Shift words right */
    for(i = (si32_t)0; i < len; i++)
    {
        si32_t src = i + word_shift;
        arr[i] = (src < len) ? arr[src] : (si32_t)0;
    }

    /* Shift bits within words */
    if(bit_shift > (si32_t)0)
    {
        for(i = (si32_t)0; i < len; i++)
        {
            si32_t next = i + (si32_t)1;
            si32_t carry_shift_s = (si32_t)32 - bit_shift;
            si32_u32_t carry_shift = (si32_u32_t)carry_shift_s;
            si32_u32_t lo_bits = (next < len) ? ((si32_u32_t)arr[next] << carry_shift) : 0U;
            arr[i] = si32_low_from_u32_f(((si32_u32_t)arr[i] >> (si32_u32_t)bit_shift) | lo_bits);
        }
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_low_lcg_step_f(const si32_t state, const si32_t a, const si32_t c)
{
    /* Wrapping arithmetic: use unsigned types to avoid signed-overflow UB */
    si32_u32_t s = (si32_u32_t)state;
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t uc = (si32_u32_t)c;
    return si32_low_from_u32_f((s * ua) + uc);
}

SI32_ATTR_CONST si32_t si32_low_pcg_step_f(const si32_t state, const si32_t inc)
{
    /* PCG-XSH-RR 32-bit output from 32-bit state (simplified form). */
    si32_u32_t s = (si32_u32_t)state;
    si32_u32_t ui = (si32_u32_t)inc | 1U; /* ensure odd increment */
    /* LCG advance */
    si32_u32_t next = (s * 747796405U) + ui;
    /* XSH-RR output */
    si32_u32_t word = ((s >> ((s >> 28U) + 4U)) ^ s) * 277803737U;
    word = (word >> 22U) ^ word;
    (void)next; /* state would be 'next' on the next call */
    return (si32_t)word;
}

si32_error_t si32_low_add_array_f(const si32_t* const a, const si32_t* const b, si32_t* const result, const si32_t n)
{
    si32_t i = (si32_t)0;

    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = (si32_t)0; i < n; i++)
    {
        si32_i64_t sum = (si32_i64_t)a[i] + (si32_i64_t)b[i];
        if((sum > SI32_I64_BOUND_MAX) || (sum < SI32_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }

        result[i] = (si32_t)sum;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_low_sub_array_f(const si32_t* const a, const si32_t* const b, si32_t* const result, const si32_t n)
{
    si32_t i = (si32_t)0;

    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = (si32_t)0; i < n; i++)
    {
        si32_i64_t diff = (si32_i64_t)a[i] - (si32_i64_t)b[i];
        if((diff > SI32_I64_BOUND_MAX) || (diff < SI32_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }

        result[i] = (si32_t)diff;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_low_dot_product_f(const si32_t* const a, const si32_t* const b, const si32_t n, si32_t* const result)
{
    si32_i64_t acc = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = (si32_t)0; i < n; i++)
    {
        si32_i64_t prod = (si32_i64_t)a[i] * (si32_i64_t)b[i];
        acc += prod;
        /* Check for overflow in accumulator */
        if((acc > SI32_I64_BOUND_MAX) || (acc < SI32_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }
    }

    *result = (si32_t)acc;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_low_hash_finalize_f(const si32_t hash)
{
    return si32_low_murmur3_fmix_f(hash);
}

si32_error_t si32_low_carrying_add_chain_f(const si32_t* const a, const si32_t* const b, const si32_t n,
                                           si32_t* const result, si32_t* const carry_out)
{
    si32_t i = (si32_t)0;
    si32_u64_t carry = 0U;
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR) || (result == SI32_NULL_PTR) || (carry_out == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < n; i++)
    {
        si32_u64_t acc = (si32_u64_t)(si32_u32_t)a[(si32_u32_t)i] + (si32_u64_t)(si32_u32_t)b[(si32_u32_t)i] + carry;
        result[(si32_u32_t)i] = (si32_t)(si32_u32_t)(acc & 0xFFFFFFFFU);
        carry = acc >> 32U;
    }

    *carry_out = (si32_t)(si32_u32_t)carry;
    return SI32_SUCCESS;
}

si32_error_t si32_low_borrow_sub_chain_f(const si32_t* const a, const si32_t* const b, const si32_t n,
                                         si32_t* const result, si32_t* const borrow_out)
{
    si32_t i = (si32_t)0;
    si32_u64_t borrow = 0U;
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR) || (result == SI32_NULL_PTR) || (borrow_out == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < n; i++)
    {
        si32_u64_t av = (si32_u64_t)(si32_u32_t)a[(si32_u32_t)i];
        si32_u64_t bv = (si32_u64_t)(si32_u32_t)b[(si32_u32_t)i] + borrow;
        result[(si32_u32_t)i] = (si32_t)(si32_u32_t)((av - bv) & 0xFFFFFFFFU);
        borrow = (av < bv) ? 1U : 0U;
    }

    *borrow_out = (si32_t)(si32_u32_t)borrow;
    return SI32_SUCCESS;
}

si32_error_t si32_low_div_word_rem_f(const si32_t hi, const si32_t lo, const si32_t divisor, si32_t* const quotient,
                                     si32_t* const rem)
{
    si32_u64_t n = (si32_u64_t)0U;
    if((quotient == SI32_NULL_PTR) || (rem == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(divisor == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    n = ((si32_u64_t)(si32_u32_t)hi << 32U) | (si32_u64_t)(si32_u32_t)lo;
    *quotient = (si32_t)(si32_u32_t)(n / (si32_u64_t)(si32_u32_t)divisor);
    *rem = (si32_t)(si32_u32_t)(n % (si32_u64_t)(si32_u32_t)divisor);
    return SI32_SUCCESS;
}

si32_error_t si32_low_mul_word_add_word_f(const si32_t a, const si32_t b, const si32_t add, si32_t* const lo,
                                          si32_t* const hi)
{
    si32_u64_t prod = (si32_u64_t)0U;
    if((lo == SI32_NULL_PTR) || (hi == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    prod = ((si32_u64_t)(si32_u32_t)a * (si32_u64_t)(si32_u32_t)b) + (si32_u64_t)(si32_u32_t)add;
    *lo = (si32_t)(si32_u32_t)(prod & 0xFFFFFFFFU);
    *hi = (si32_t)(si32_u32_t)(prod >> 32U);
    return SI32_SUCCESS;
}

si32_error_t si32_low_load_u24_le_f(const si32_u8_t bytes[3], si32_t* const result)
{
    if((bytes == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_low_from_u32_f((si32_u32_t)bytes[0] | ((si32_u32_t)bytes[1] << 8U) | ((si32_u32_t)bytes[2] << 16U));
    return SI32_SUCCESS;
}

si32_error_t si32_low_store_u24_le_f(const si32_t value, si32_u8_t bytes[3])
{
    const si32_u32_t v = (si32_u32_t)value;
    if(bytes == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    bytes[0] = (si32_u8_t)(v & 0xFFU);
    bytes[1] = (si32_u8_t)((v >> 8U) & 0xFFU);
    bytes[2] = (si32_u8_t)((v >> 16U) & 0xFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_low_memxor_bytes_f(si32_u8_t* const dst, const si32_u8_t* const src, const si32_t len)
{
    si32_t i = (si32_t)0;
    if((dst == SI32_NULL_PTR) || (src == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < len; i++)
    {
        dst[(si32_u32_t)i] ^= src[(si32_u32_t)i];
    }

    return SI32_SUCCESS;
}

si32_error_t si32_low_fill_array_f(si32_t* const values, const si32_t count, const si32_t value)
{
    si32_t i = (si32_t)0;
    if(values == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < count; i++)
    {
        values[(si32_u32_t)i] = value;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_low_memxor_window_f(si32_u8_t* const dst, const si32_t dst_offset, const si32_u8_t* const src,
                                      const si32_t src_offset, const si32_t count)
{
    si32_t i = (si32_t)0;
    if((dst == SI32_NULL_PTR) || (src == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((dst_offset < (si32_t)0) || (src_offset < (si32_t)0) || (count < (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(count > (si32_t)0)
    {
        const si32_u64_t max_index = (si32_u64_t)2147483647U;
        const si32_u64_t index_span = (si32_u64_t)(si32_u32_t)count - (si32_u64_t)1U;
        const si32_u64_t dst_start = (si32_u64_t)(si32_u32_t)dst_offset;
        const si32_u64_t src_start = (si32_u64_t)(si32_u32_t)src_offset;

        if((dst_start > (max_index - index_span)) || (src_start > (max_index - index_span)))
        {
            return SI32_ERROR_OUT_OF_RANGE;
        }
    }

    for(i = 0; i < count; i++)
    {
        si32_i64_t dst_index = (si32_i64_t)dst_offset + (si32_i64_t)i;
        si32_i64_t src_index = (si32_i64_t)src_offset + (si32_i64_t)i;

        dst[(si32_u32_t)(si32_t)dst_index] ^= src[(si32_u32_t)(si32_t)src_index];
    }

    return SI32_SUCCESS;
}

si32_error_t si32_low_compare_array_f(const si32_t* const left, const si32_t* const right, const si32_t count,
                                      si32_comparison_t* const result)
{
    si32_t i = (si32_t)0;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < count; i++)
    {
        if(left[(si32_u32_t)i] < right[(si32_u32_t)i])
        {
            *result = SI32_LESS;
            return SI32_SUCCESS;
        }

        if(left[(si32_u32_t)i] > right[(si32_u32_t)i])
        {
            *result = SI32_GREATER;
            return SI32_SUCCESS;
        }
    }

    *result = SI32_EQUAL;
    return SI32_SUCCESS;
}

si32_error_t si32_low_reverse_array_f(si32_t* const values, const si32_t count)
{
    si32_u32_t lo = 0U;
    si32_u32_t hi = (si32_u32_t)0U;
    si32_t tmp = (si32_t)0;
    if(values == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    hi = (si32_u32_t)count;

    while(lo < hi)
    {
        hi--;
        if(lo >= hi)
        {
            break;
        }

        tmp = values[lo];
        values[lo] = values[hi];
        values[hi] = tmp;
        lo++;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_low_swap_array_words_f(si32_t* const values, const si32_t i, const si32_t j)
{
    si32_t tmp = (si32_t)0;
    if(values == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((i < 0) || (j < 0))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    tmp = values[(si32_u32_t)i];
    values[(si32_u32_t)i] = values[(si32_u32_t)j];
    values[(si32_u32_t)j] = tmp;
    return SI32_SUCCESS;
}
