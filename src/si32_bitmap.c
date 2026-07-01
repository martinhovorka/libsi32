// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_bitmap.c
 * @brief Flat bitmap (packed bit array) operations on si32_t words.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_bitmap.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define BMP_WORD_BITS 32

/** @endcond */


SI32_ATTR_CONST static si32_t si32_bmp_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/** @brief Compute word index for a given bit position. */
SI32_ATTR_CONST static si32_t bmp_word_idx(const si32_t bit)
{
    return bit / (si32_t)BMP_WORD_BITS;
}

/** @brief Compute bit mask for a given bit position within a word. */
SI32_ATTR_CONST static si32_u32_t bmp_bit_mask(const si32_t bit)
{
    return (si32_u32_t)1U << ((si32_u32_t)bit & 31U);
}

si32_error_t si32_bmp_test_f(const si32_t* const words, const si32_t word_count, const si32_t bit_index,
                             si32_bit_t* const result)
{
    si32_t wi = (si32_t)0;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(bit_index < (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    wi = bmp_word_idx(bit_index);
    if(wi >= word_count)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = (((si32_u32_t)words[wi] & bmp_bit_mask(bit_index)) != 0U) ? SI32_BIT_HIGH : SI32_BIT_LOW;
    return SI32_SUCCESS;
}

si32_error_t si32_bmp_set_f(si32_t* const words, const si32_t word_count, const si32_t bit_index)
{
    si32_t wi = (si32_t)0;
    if(words == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(bit_index < (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    wi = bmp_word_idx(bit_index);
    if(wi >= word_count)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    words[wi] = si32_bmp_from_u32_f((si32_u32_t)words[wi] | bmp_bit_mask(bit_index));
    return SI32_SUCCESS;
}

si32_error_t si32_bmp_clear_f(si32_t* const words, const si32_t word_count, const si32_t bit_index)
{
    si32_t wi = (si32_t)0;
    if(words == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(bit_index < (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    wi = bmp_word_idx(bit_index);
    if(wi >= word_count)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    words[wi] = si32_bmp_from_u32_f((si32_u32_t)words[wi] & ~bmp_bit_mask(bit_index));
    return SI32_SUCCESS;
}

si32_error_t si32_bmp_flip_f(si32_t* const words, const si32_t word_count, const si32_t bit_index)
{
    si32_t wi = (si32_t)0;
    if(words == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(bit_index < (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    wi = bmp_word_idx(bit_index);
    if(wi >= word_count)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    words[wi] = si32_bmp_from_u32_f((si32_u32_t)words[wi] ^ bmp_bit_mask(bit_index));
    return SI32_SUCCESS;
}

si32_error_t si32_bmp_union_f(const si32_t* const left, const si32_t* const right, const si32_t word_count,
                              si32_t* const result)
{
    si32_t i = (si32_t)0;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = (si32_t)0; i < word_count; i++)
    {
        result[i] = si32_bmp_from_u32_f((si32_u32_t)left[i] | (si32_u32_t)right[i]);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_bmp_intersection_f(const si32_t* const left, const si32_t* const right, const si32_t word_count,
                                     si32_t* const result)
{
    si32_t i = (si32_t)0;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = (si32_t)0; i < word_count; i++)
    {
        result[i] = si32_bmp_from_u32_f((si32_u32_t)left[i] & (si32_u32_t)right[i]);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_bmp_xor_f(const si32_t* const left, const si32_t* const right, const si32_t word_count,
                            si32_t* const result)
{
    si32_t i = (si32_t)0;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = (si32_t)0; i < word_count; i++)
    {
        result[i] = si32_bmp_from_u32_f((si32_u32_t)left[i] ^ (si32_u32_t)right[i]);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_bmp_popcount_f(const si32_t* const words, const si32_t word_count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t count = (si32_t)0;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    count = (si32_t)0;
    for(i = (si32_t)0; i < word_count; i++)
    {
        si32_u32_t v = (si32_u32_t)words[i];
        v = v - ((v >> 1U) & 0x55555555U);
        v = (v & 0x33333333U) + ((v >> 2U) & 0x33333333U);
        v = (v + (v >> 4U)) & 0x0F0F0F0FU;
        count += si32_bmp_from_u32_f((v * 0x01010101U) >> 24U);
    }

    *result = count;
    return SI32_SUCCESS;
}

si32_error_t si32_bmp_find_first_set_f(const si32_t* const words, const si32_t word_count, si32_t* const result)
{
    si32_t w = (si32_t)0;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(w = (si32_t)0; w < word_count; w++)
    {
        const si32_u32_t v = (si32_u32_t)words[w];
        if(v != 0U)
        {
            si32_u32_t b = (si32_u32_t)0U;
            si32_u32_t first = 32U;
            for(b = 0U; b < 32U; b++)
            {
                if((v & ((si32_u32_t)1U << b)) != 0U)
                {
                    if(first == 32U)
                    {
                        first = b;
                    }
                }
            }

            *result = (w * (si32_t)32) + (si32_t)first;
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_NOT_FOUND;
}

si32_error_t si32_bmp_find_first_clear_f(const si32_t* const words, const si32_t word_count, si32_t* const result)
{
    si32_t w = (si32_t)0;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(w = (si32_t)0; w < word_count; w++)
    {
        if((si32_u32_t)words[w] != 0xFFFFFFFFU)
        {
            const si32_u32_t v = ~(si32_u32_t)words[w];
            si32_u32_t b = (si32_u32_t)0U;
            si32_u32_t first = 32U;
            for(b = 0U; b < 32U; b++)
            {
                if((v & ((si32_u32_t)1U << b)) != 0U)
                {
                    if(first == 32U)
                    {
                        first = b;
                    }
                }
            }

            *result = (w * (si32_t)32) + (si32_t)first;
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_NOT_FOUND;
}

si32_error_t si32_bmp_rank1_f(const si32_t* const words, const si32_t word_count, const si32_t bit_index,
                              si32_t* const result)
{
    si32_t w = (si32_t)0;
    si32_t count = (si32_t)0;
    si32_t full_words = (si32_t)0;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(bit_index < (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    full_words = bit_index / (si32_t)32;
    if(full_words > word_count)
    {
        full_words = word_count;
    }

    count = (si32_t)0;
    for(w = (si32_t)0; w < full_words; w++)
    {
        si32_u32_t v = (si32_u32_t)words[w];
        v = v - ((v >> 1U) & 0x55555555U);
        v = (v & 0x33333333U) + ((v >> 2U) & 0x33333333U);
        v = (v + (v >> 4U)) & 0x0F0F0F0FU;
        count += si32_bmp_from_u32_f((v * 0x01010101U) >> 24U);
    }

    if(full_words < word_count)
    {
        const si32_t rem_bits = bit_index % (si32_t)32;
        const si32_u32_t rem = (si32_u32_t)rem_bits;
        si32_u32_t mask = (rem == 0U) ? 0U : (((si32_u32_t)1U << rem) - 1U);
        si32_u32_t v = (si32_u32_t)words[full_words] & mask;
        v = v - ((v >> 1U) & 0x55555555U);
        v = (v & 0x33333333U) + ((v >> 2U) & 0x33333333U);
        v = (v + (v >> 4U)) & 0x0F0F0F0FU;
        count += si32_bmp_from_u32_f((v * 0x01010101U) >> 24U);
    }

    *result = count;
    return SI32_SUCCESS;
}

si32_error_t si32_bmp_set_range_f(si32_t* const words, const si32_t word_count, const si32_t first_bit,
                                  const si32_t bit_count)
{
    si32_t i = (si32_t)0;
    si32_t last_bit_wi;
    if(words == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((first_bit < (si32_t)0) || (bit_count < (si32_t)0))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if(bit_count == (si32_t)0)
    {
        return SI32_SUCCESS;
    }

    last_bit_wi = bmp_word_idx(first_bit + bit_count - (si32_t)1);
    if(last_bit_wi >= word_count)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    for(i = (si32_t)0; i < bit_count; i++)
    {
        const si32_t bit = first_bit + i;
        const si32_t wi = bmp_word_idx(bit);

        words[wi] = si32_bmp_from_u32_f((si32_u32_t)words[wi] | bmp_bit_mask(bit));
    }

    return SI32_SUCCESS;
}

si32_error_t si32_bmp_clear_range_f(si32_t* const words, const si32_t word_count, const si32_t first_bit,
                                    const si32_t bit_count)
{
    si32_t i = (si32_t)0;
    si32_t last_bit_wi;
    if(words == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((first_bit < (si32_t)0) || (bit_count < (si32_t)0))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if(bit_count == (si32_t)0)
    {
        return SI32_SUCCESS;
    }

    last_bit_wi = bmp_word_idx(first_bit + bit_count - (si32_t)1);
    if(last_bit_wi >= word_count)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    for(i = (si32_t)0; i < bit_count; i++)
    {
        const si32_t bit = first_bit + i;
        const si32_t wi = bmp_word_idx(bit);

        words[wi] = si32_bmp_from_u32_f((si32_u32_t)words[wi] & ~bmp_bit_mask(bit));
    }

    return SI32_SUCCESS;
}

SI32_ATTR_PURE si32_bool_t si32_bmp_any_f(const si32_t* const words, const si32_t word_count)
{
    si32_t i = (si32_t)0;
    if(words == SI32_NULL_PTR)
    {
        return SI32_FALSE;
    }

    for(i = (si32_t)0; i < word_count; i++)
    {
        if((si32_u32_t)words[i] != 0U)
        {
            return SI32_TRUE;
        }
    }

    return SI32_FALSE;
}

SI32_ATTR_PURE si32_bool_t si32_bmp_none_f(const si32_t* const words, const si32_t word_count)
{
    return (si32_bmp_any_f(words, word_count) == SI32_FALSE) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_PURE si32_bool_t si32_bmp_all_f(const si32_t* const words, const si32_t word_count, const si32_t valid_bits)
{
    si32_t i = (si32_t)0;
    si32_t full_words = (si32_t)0;
    if(words == SI32_NULL_PTR)
    {
        return SI32_FALSE;
    }

    if(valid_bits <= (si32_t)0)
    {
        return SI32_TRUE;
    }

    full_words = valid_bits / (si32_t)32;
    if(full_words > word_count)
    {
        full_words = word_count;
    }

    for(i = (si32_t)0; i < full_words; i++)
    {
        if((si32_u32_t)words[i] != 0xFFFFFFFFU)
        {
            return SI32_FALSE;
        }
    }

    if(full_words < word_count)
    {
        const si32_t rem_bits = valid_bits % (si32_t)32;
        const si32_u32_t rem = (si32_u32_t)rem_bits;
        if(rem > 0U)
        {
            const si32_u32_t mask = ((si32_u32_t)1U << rem) - 1U;
            if(((si32_u32_t)words[full_words] & mask) != mask)
            {
                return SI32_FALSE;
            }
        }
    }

    return SI32_TRUE;
}

SI32_ATTR_PURE si32_bool_t si32_bmp_subset_f(const si32_t* const left, const si32_t* const right,
                                             const si32_t word_count)
{
    si32_t i = (si32_t)0;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR))
    {
        return SI32_FALSE;
    }

    for(i = (si32_t)0; i < word_count; i++)
    {
        const si32_u32_t l = (si32_u32_t)left[i];
        const si32_u32_t r = (si32_u32_t)right[i];
        if((l & r) != l)
        {
            return SI32_FALSE;
        }
    }

    return SI32_TRUE;
}

SI32_ATTR_PURE si32_bool_t si32_bmp_equal_f(const si32_t* const left, const si32_t* const right,
                                            const si32_t word_count)
{
    si32_t i = (si32_t)0;
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR))
    {
        return SI32_FALSE;
    }

    for(i = (si32_t)0; i < word_count; i++)
    {
        if(left[i] != right[i])
        {
            return SI32_FALSE;
        }
    }

    return SI32_TRUE;
}

si32_error_t si32_bmp_find_next_set_f(const si32_t* const words, const si32_t word_count, const si32_t start_bit,
                                      si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t total = (si32_t)0;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(word_count > (si32_t)(2147483647 / 32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    total = word_count * (si32_t)32;

    for(i = start_bit; i < total; i++)
    {
        if(((si32_u32_t)words[bmp_word_idx(i)] & bmp_bit_mask(i)) != 0U)
        {
            *result = i;
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_NOT_FOUND;
}

si32_error_t si32_bmp_find_next_clear_f(const si32_t* const words, const si32_t word_count, const si32_t start_bit,
                                        si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t total = (si32_t)0;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(word_count > (si32_t)(2147483647 / 32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    total = word_count * (si32_t)32;

    for(i = start_bit; i < total; i++)
    {
        if(((si32_u32_t)words[bmp_word_idx(i)] & bmp_bit_mask(i)) == 0U)
        {
            *result = i;
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_NOT_FOUND;
}

si32_error_t si32_bmp_select1_f(const si32_t* const words, const si32_t word_count, const si32_t rank,
                                si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t r = (si32_t)0;
    si32_t total = (si32_t)0;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(word_count > (si32_t)(2147483647 / 32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    total = word_count * (si32_t)32;

    if(rank <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    r = (si32_t)0;
    for(i = (si32_t)0; i < total; i++)
    {
        if(((si32_u32_t)words[bmp_word_idx(i)] & bmp_bit_mask(i)) != 0U)
        {
            r++;
            if(r == rank)
            {
                *result = i;
                return SI32_SUCCESS;
            }
        }
    }

    return SI32_ERROR_NOT_FOUND;
}

si32_error_t si32_bmp_range_popcount_f(const si32_t* const words, const si32_t word_count, const si32_t first_bit,
                                       const si32_t bit_count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t popcnt = (si32_t)0;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    popcnt = (si32_t)0;
    for(i = (si32_t)0; i < bit_count; i++)
    {
        const si32_t bit = first_bit + i;
        const si32_t wi = bmp_word_idx(bit);
        if(wi >= word_count)
        {
            return SI32_ERROR_OUT_OF_RANGE;
        }

        if(((si32_u32_t)words[wi] & bmp_bit_mask(bit)) != 0U)
        {
            popcnt++;
        }
    }

    *result = popcnt;
    return SI32_SUCCESS;
}
