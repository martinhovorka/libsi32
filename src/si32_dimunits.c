// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_dimunits.c
 * @brief Dimensional units packing, SI prefix scaling, ARINC 429 BNR, and BCD.
 * @version 1.0.0
 * @date 2026-05-20
 * Packed
 * format: bits [31:24] = unit_tag (8-bit), bits [23:0] = value (24-bit signed).
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_dimunits.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define DU_VALUE_MASK ((si32_t)0x00FFFFFF)
#define DU_TAG_SHIFT 24
#define DU_TAG_MASK ((si32_t)0xFF)
#define DU_VALUE_MAX ((si32_t)0x007FFFFF)
#define DU_VALUE_MIN ((si32_t)(-8388608)) /* -2^23 */

/** @endcond */


SI32_ATTR_CONST static si32_t si32_du_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/** @brief Floor division by power-of-two using 64-bit intermediate. */
SI32_ATTR_CONST static si32_i64_t si32_du_floor_div_pow2_i64(const si32_i64_t value, const si32_u32_t shift)
{
    si32_u64_t magnitude = (si32_u64_t)0U;
    si32_u64_t quotient = (si32_u64_t)0U;
    si32_u64_t remainder_mask = (si32_u64_t)0U;

    magnitude = (value < (si32_i64_t)0) ? ((si32_u64_t)0U - (si32_u64_t)value) : (si32_u64_t)value;
    quotient = magnitude >> shift;
    remainder_mask = ((si32_u64_t)1U << shift) - (si32_u64_t)1U;

    if((value < (si32_i64_t)0) && ((magnitude & remainder_mask) != (si32_u64_t)0U))
    {
        quotient++;
    }

    if(value < (si32_i64_t)0)
    {
        const si32_u64_t negative_quotient = (si32_u64_t)0U - quotient;

        return (si32_i64_t)negative_quotient;
    }

    return (si32_i64_t)quotient;
}

si32_error_t si32_du_pack_f(const si32_t value, const si32_t unit_tag, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((unit_tag < (si32_t)0) || (unit_tag > DU_TAG_MASK))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if((value < DU_VALUE_MIN) || (value > DU_VALUE_MAX))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = si32_du_from_u32_f(((si32_u32_t)unit_tag << (si32_u32_t)DU_TAG_SHIFT)
                                 | ((si32_u32_t)value & (si32_u32_t)DU_VALUE_MASK));
    return SI32_SUCCESS;
}

si32_error_t si32_du_unpack_f(const si32_t packed, si32_t* const value, si32_t* const unit_tag)
{
    si32_u32_t raw_val = (si32_u32_t)0U;

    if((value == SI32_NULL_PTR) || (unit_tag == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *unit_tag = si32_du_from_u32_f(((si32_u32_t)packed >> (si32_u32_t)DU_TAG_SHIFT) & (si32_u32_t)DU_TAG_MASK);
    raw_val = (si32_u32_t)packed & (si32_u32_t)DU_VALUE_MASK;

    /* Sign-extend 24-bit value */
    if((raw_val & 0x800000U) != 0U)
    {
        raw_val |= 0xFF000000U;
    }

    *value = (si32_t)raw_val;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_du_unit_ok_f(const si32_t packed, const si32_t expected_tag)
{
    const si32_t actual_tag =
        si32_du_from_u32_f(((si32_u32_t)packed >> (si32_u32_t)DU_TAG_SHIFT) & (si32_u32_t)DU_TAG_MASK);
    return (actual_tag == expected_tag) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_du_si_prefix_f(const si32_t value, const si32_t prefix_exp, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t acc = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(prefix_exp == (si32_t)(-2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    acc = value;
    if(prefix_exp >= (si32_t)0)
    {
        for(i = (si32_t)0; i < prefix_exp; i++)
        {
            if((acc > (si32_t)214748364) || (acc < (si32_t)(-214748364)))
            {
                return SI32_ERROR_OVERFLOW;
            }

            acc = acc * (si32_t)10;
        }
    }

    else
    {
        for(i = (si32_t)0; i < -prefix_exp; i++)
        {
            acc = acc / (si32_t)10;
        }
    }

    *result = acc;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_du_plausible_f(const si32_t converted_value, const si32_t plausible_min,
                                                const si32_t plausible_max)
{
    return ((converted_value >= plausible_min) && (converted_value <= plausible_max)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_du_arinc429_bnr_encode_f(const si32_t value, const si32_t lsb_q16, const si32_t field_bits,
                                           si32_t* const result)
{
    si32_t raw = (si32_t)0;
    si32_i64_t scaled = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(lsb_q16 <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if((field_bits <= (si32_t)0) || (field_bits > (si32_t)31))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    /* Convert real value to BNR: raw = value / LSB = value * 65536 / lsb_q16 */
    scaled = ((si32_i64_t)value * (si32_i64_t)65536) / (si32_i64_t)lsb_q16;

    /* Check that scaled value fits within the field_bits-wide signed BNR field */
    {
        si32_t fb_minus1 = field_bits - (si32_t)1;
        si32_u32_t shift_u = (si32_u32_t)fb_minus1;
        si32_u64_t half_u = (si32_u64_t)1U << shift_u;
        const si32_i64_t half = (si32_i64_t)half_u;
        if((scaled >= half) || (scaled < -half))
        {
            return SI32_ERROR_OVERFLOW;
        }
    }

    raw = (si32_t)scaled;

    /* Mask to field width */
    {
        const si32_u32_t mask = ((si32_u32_t)1U << (si32_u32_t)field_bits) - 1U;
        *result = si32_du_from_u32_f((si32_u32_t)raw & mask);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_du_arinc429_bnr_decode_f(const si32_t bnr_field, const si32_t lsb_q16, const si32_t field_bits,
                                           si32_t* const result)
{
    si32_u32_t raw = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(lsb_q16 <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if((field_bits <= (si32_t)0) || (field_bits > (si32_t)31))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    raw = (si32_u32_t)bnr_field;

    /* Sign extend based on MSB of field */
    if(((raw >> ((si32_u32_t)field_bits - 1U)) & 1U) != 0U)
    {
        raw |= ~(((si32_u32_t)1U << (si32_u32_t)field_bits) - 1U);
    }

    /* result = raw * lsb_q16 / 65536 */
    *result = (si32_t)si32_du_floor_div_pow2_i64(((si32_i64_t)(si32_t)raw * (si32_i64_t)lsb_q16), 16U);
    return SI32_SUCCESS;
}

si32_error_t si32_du_bcd_encode_f(const si32_t value, si32_t* const result)
{
    si32_t v = (si32_t)0;
    si32_u32_t bcd = (si32_u32_t)0U;
    si32_u32_t shift = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((value < (si32_t)0) || (value > (si32_t)99999999))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    v = value;
    bcd = 0U;
    shift = 0U;

    while(v > (si32_t)0)
    {
        const si32_t digit = v % (si32_t)10;
        bcd |= ((si32_u32_t)digit << shift);
        shift += 4U;
        v /= (si32_t)10;
    }

    *result = (si32_t)bcd;
    return SI32_SUCCESS;
}

si32_error_t si32_du_bcd_decode_f(const si32_t bcd, si32_t* const result)
{
    si32_u32_t b = (si32_u32_t)0U;
    si32_t acc = (si32_t)0;
    si32_t mult = (si32_t)0;
    si32_u32_t i = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    b = (si32_u32_t)bcd;
    acc = (si32_t)0;
    mult = (si32_t)1;

    for(i = 0U; i < 8U; i++)
    {
        const si32_u32_t digit_u32 = (b >> (i * 4U)) & 0xFU;
        const si32_t digit = (si32_t)digit_u32;
        if(digit > (si32_t)9)
        {
            return SI32_ERROR_INVALID_FORMAT;
        }

        acc += digit * mult;
        mult *= (si32_t)10;
    }

    *result = acc;
    return SI32_SUCCESS;
}
