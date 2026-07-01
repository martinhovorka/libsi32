// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_tmr.c
 * @brief Triple Modular Redundancy (TMR) encoding/decoding and voting.
 * @version 1.0.0
 * @date 2026-05-14
 * Bit-level TMR: each
 * logical bit is stored as 3 copies in a 3-bit group.
 * Nibble-level TMR: each 4-bit value is stored in a 12-bit field
 * (3 copies).
 * Byte-level TMR: each 8-bit byte uses two 32-bit words (3 copies per nibble).
 * Majority vote
 * scrubbing corrects single upsets.
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_tmr.h"
#include "si32_types.h"

/** @cond INTERNAL */


/* Majority vote of 3 bits: returns 0 or 1 */
SI32_ATTR_CONST static si32_u32_t tmr_vote3(const si32_u32_t a, const si32_u32_t b, const si32_u32_t c)
{
    return (a & b) | (b & c) | (a & c);
}

/** @endcond */


SI32_ATTR_CONST static si32_t si32_tmr_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/* Encode a single bit (0 or 1) into a 3-bit word (bits 2:0) */
SI32_ATTR_CONST si32_t si32_tmr_encode_bit_f(const si32_bit_t bit)
{
    const si32_u32_t b = (bit == SI32_BIT_HIGH) ? 1U : 0U;
    return si32_tmr_from_u32_f((b << 2U) | (b << 1U) | b);
}

/* Encode a 4-bit nibble into a 12-bit word (3 copies) */
si32_error_t si32_tmr_encode_nibble_f(const si32_t nibble, si32_t* const result)
{
    si32_u32_t n = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((nibble < (si32_t)0) || (nibble > (si32_t)0xF))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    n = (si32_u32_t)nibble & 0xFU;
    *result = si32_tmr_from_u32_f((n << 8U) | (n << 4U) | n);
    return SI32_SUCCESS;
}

/* Majority-vote decode of a 12-bit TMR nibble (3 copies of 4 bits) */
si32_error_t si32_tmr_decode_nibble_f(const si32_t word, si32_t* const result)
{
    si32_u32_t w = (si32_u32_t)0U;
    si32_u32_t c0 = (si32_u32_t)0U;
    si32_u32_t c1 = (si32_u32_t)0U;
    si32_u32_t c2 = (si32_u32_t)0U;
    si32_u32_t voted = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    w = (si32_u32_t)word & (si32_u32_t)SI32_TMR_NIBBLE_MASK;
    c0 = w & 0xFU;
    c1 = (w >> 4U) & 0xFU;
    c2 = (w >> 8U) & 0xFU;

    /* Bit-by-bit majority vote for each of 4 bits */
    voted = 0U;
    {
        si32_u32_t bit_i = (si32_u32_t)0U;
        for(bit_i = 0U; bit_i < 4U; bit_i++)
        {
            const si32_u32_t a = (c0 >> bit_i) & 1U;
            const si32_u32_t b = (c1 >> bit_i) & 1U;
            const si32_u32_t c = (c2 >> bit_i) & 1U;
            voted |= (tmr_vote3(a, b, c) << bit_i);
        }
    }

    *result = (si32_t)voted;
    return SI32_SUCCESS;
}

/* Majority-vote scrub for a 3-bit TMR word (single bit) */
si32_error_t si32_tmr_scrub_bit_f(const si32_t word, si32_t* const result)
{
    si32_u32_t w = (si32_u32_t)0U;
    si32_u32_t a = (si32_u32_t)0U;
    si32_u32_t b = (si32_u32_t)0U;
    si32_u32_t c = (si32_u32_t)0U;
    si32_u32_t voted = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    w = (si32_u32_t)word & (si32_u32_t)SI32_TMR_BIT_MASK;
    a = w & 1U;
    b = (w >> 1U) & 1U;
    c = (w >> 2U) & 1U;

    voted = tmr_vote3(a, b, c);
    *result = si32_tmr_from_u32_f((voted << 2U) | (voted << 1U) | voted);
    return SI32_SUCCESS;
}

/* Scrub a 12-bit TMR nibble (3 copies of 4 bits) */
si32_error_t si32_tmr_scrub_nibble_f(const si32_t word, si32_t* const result)
{
    si32_t decoded = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    (void)si32_tmr_decode_nibble_f(word, &decoded);

    return si32_tmr_encode_nibble_f(decoded, result);
}

SI32_ATTR_CONST si32_bool_t si32_tmr_has_disagreement_f(const si32_t word)
{
    /* Check if any 3-bit group (bit + 2 copies) has a disagreement */
    const si32_u32_t w = (si32_u32_t)word;
    /* Groups of 3 bits each */
    si32_u32_t bit_i = (si32_u32_t)0U;
    for(bit_i = 0U; bit_i < 30U; bit_i += 3U)
    {
        const si32_u32_t a = (w >> bit_i) & 1U;
        const si32_u32_t b = (w >> (bit_i + 1U)) & 1U;
        const si32_u32_t c = (w >> (bit_i + 2U)) & 1U;
        if(((a ^ b) | (b ^ c)) != 0U)
        {
            return SI32_TRUE;
        }
    }

    return SI32_FALSE;
}

SI32_ATTR_CONST si32_t si32_tmr_upset_count_f(const si32_t word)
{
    /* Count number of 3-bit groups with any disagreement */
    const si32_u32_t w = (si32_u32_t)word;
    si32_t count = (si32_t)0;
    si32_u32_t bit_i = (si32_u32_t)0U;

    for(bit_i = 0U; bit_i < 30U; bit_i += 3U)
    {
        const si32_u32_t a = (w >> bit_i) & 1U;
        const si32_u32_t b = (w >> (bit_i + 1U)) & 1U;
        const si32_u32_t c = (w >> (bit_i + 2U)) & 1U;
        if(((a ^ b) | (b ^ c)) != 0U)
        {
            count++;
        }
    }

    return count;
}

SI32_ATTR_CONST si32_bool_t si32_tmr_nibble_disagreement_f(const si32_t word)
{
    const si32_u32_t w = (si32_u32_t)word;
    const si32_u32_t c0 = w & 0xFU;
    const si32_u32_t c1 = (w >> 4U) & 0xFU;
    const si32_u32_t c2 = (w >> 8U) & 0xFU;
    return ((c0 != c1) || (c1 != c2)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_tmr_compare_bits_f(const si32_t word_a, const si32_t word_b)
{
    return (si32_tmr_decode_bit_f(word_a) == si32_tmr_decode_bit_f(word_b)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_tmr_encode_byte_f(const si32_t byte, si32_t* const lo_result, si32_t* const hi_result)
{
    si32_t lo_nibble = (si32_t)0;
    si32_t hi_nibble = (si32_t)0;
    si32_u32_t byte_u = (si32_u32_t)0U;

    if((lo_result == SI32_NULL_PTR) || (hi_result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((byte < (si32_t)0) || (byte > (si32_t)0xFF))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    byte_u = (si32_u32_t)byte;

    (void)si32_tmr_encode_nibble_f(si32_tmr_from_u32_f(byte_u & 0xFU), &lo_nibble);

    (void)si32_tmr_encode_nibble_f(si32_tmr_from_u32_f((byte_u >> 4U) & 0xFU), &hi_nibble);

    *lo_result = lo_nibble;
    *hi_result = hi_nibble;
    return SI32_SUCCESS;
}

si32_error_t si32_tmr_decode_byte_f(const si32_t lo_word, const si32_t hi_word, si32_t* const result)
{
    si32_t lo_nibble = (si32_t)0;
    si32_t hi_nibble = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    (void)si32_tmr_decode_nibble_f(lo_word, &lo_nibble);

    (void)si32_tmr_decode_nibble_f(hi_word, &hi_nibble);

    *result = si32_tmr_from_u32_f(((si32_u32_t)hi_nibble << 4U) | (si32_u32_t)lo_nibble);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bit_t si32_tmr_decode_bit_f(const si32_t word)
{
    /* Three copies at bit positions 0, 1, 2 (matching si32_tmr_encode_bit_f) */
    const si32_u32_t w = (si32_u32_t)word & (si32_u32_t)SI32_TMR_BIT_MASK;
    const si32_u32_t b0 = w & 1U;
    const si32_u32_t b1 = (w >> 1U) & 1U;
    const si32_u32_t b2 = (w >> 2U) & 1U;
    /* Majority vote */
    return ((b0 + b1 + b2) >= 2U) ? SI32_BIT_HIGH : SI32_BIT_LOW;
}
