// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_secd.c
 * @brief SEC-DED (Single Error Correction, Double Error Detection) for 32-bit words.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_secd.h"
#include "si32_types.h"

/** @cond INTERNAL */


SI32_ATTR_CONST static si32_t si32_sec_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/* Hamming(39,32) bit-position -> parity check bits (1-indexed) */
SI32_ATTR_CONST static si32_t sec_parity_bit_f(const si32_t data)
{
    /* XOR all data bits weighted by their position for each parity bit */
    si32_u32_t d = (si32_u32_t)data;
    si32_u32_t p = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 32U; i++)
    {
        if(((d >> i) & 1U) != 0U)
        {
            p ^= (i + 1U); /* code position = i+1 in simplified SEC */
        }
    }

    return (si32_t)p;
}

/** @endcond */


si32_error_t si32_sec_encode_32_f(const si32_t data, si32_t* const ecc)
{
    if(ecc == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *ecc = sec_parity_bit_f(data);
    return SI32_SUCCESS;
}

si32_error_t si32_sec_syndrome_32_f(const si32_t data, const si32_t ecc, si32_t* const syndrome)
{
    if(syndrome == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *syndrome = sec_parity_bit_f(data) ^ ecc;
    return SI32_SUCCESS;
}

si32_error_t si32_sec_correct_32_f(const si32_t data, const si32_t syndrome, const si32_bool_t overall_parity,
                                   si32_t* const corrected, si32_bool_t* const is_double_error)
{
    if((corrected == SI32_NULL_PTR) || (is_double_error == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(syndrome == (si32_t)0)
    {
        *corrected = data;
        *is_double_error = SI32_FALSE;
        return SI32_SUCCESS;
    }

    if(overall_parity == SI32_FALSE)
    {
        /* Even overall parity with non-zero syndrome => double error */
        *corrected = data;
        *is_double_error = SI32_TRUE;
        return SI32_SUCCESS;
    }

    if((syndrome >= (si32_t)1) && (syndrome <= (si32_t)32))
    {
        si32_t bit_index = syndrome - (si32_t)1;
        si32_u32_t bit_mask = (si32_u32_t)1U << (si32_u32_t)bit_index;
        *corrected = si32_sec_from_u32_f((si32_u32_t)data ^ bit_mask);
    }

    else
    {
        *corrected = data;
    }

    *is_double_error = SI32_FALSE;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_sec_is_double_error_f(const si32_t syndrome, const si32_bool_t overall_parity)
{
    return ((syndrome != (si32_t)0) && (overall_parity == SI32_FALSE)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_sec_is_single_error_f(const si32_t syndrome, const si32_bool_t overall_parity)
{
    return ((syndrome != (si32_t)0) && (overall_parity == SI32_TRUE)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_sec_ecc_only_error_f(const si32_t syndrome, const si32_bool_t overall_parity)
{
    if(syndrome == (si32_t)0)
    {
        return SI32_FALSE;
    }

    if(overall_parity != SI32_TRUE)
    {
        return SI32_FALSE;
    }

    if((syndrome < (si32_t)1) || (syndrome > (si32_t)32))
    {
        return SI32_TRUE;
    }

    return SI32_FALSE;
}

si32_error_t si32_sec_count_errors_f(const si32_t syndrome, const si32_bool_t overall_parity, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(syndrome == (si32_t)0)
    {
        *result = (si32_t)0;
    }

    else if(overall_parity == SI32_TRUE)
    {
        *result = (si32_t)1;
    }

    else
    {
        *result = (si32_t)2;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_sec_encode_16_f(const si32_t data, si32_t* const ecc)
{
    si32_u32_t d = (si32_u32_t)0U;
    si32_u32_t p = (si32_u32_t)0U;
    si32_t low_word = (si32_t)0;
    si32_u32_t i = (si32_u32_t)0U;
    if(ecc == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    low_word = data & (si32_t)0xFFFF;
    d = (si32_u32_t)low_word;
    p = 0U;
    for(i = 0U; i < 16U; i++)
    {
        if(((d >> i) & 1U) != 0U)
        {
            p ^= (i + 6U);
        }
    }

    *ecc = (si32_t)p;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_sec_parity_word_f(const si32_t data)
{
    si32_u32_t d = (si32_u32_t)data;
    d ^= d >> 16U;
    d ^= d >> 8U;
    d ^= d >> 4U;
    d ^= d >> 2U;
    d ^= d >> 1U;
    return si32_sec_from_u32_f(d & 1U);
}

si32_error_t si32_sec_flip_bit_f(const si32_t data, const si32_t bit_pos, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((bit_pos < (si32_t)0) || (bit_pos > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = si32_sec_from_u32_f((si32_u32_t)data ^ ((si32_u32_t)1U << (si32_u32_t)bit_pos));
    return SI32_SUCCESS;
}
