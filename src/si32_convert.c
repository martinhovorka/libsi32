// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_convert.c
 * @brief Implementation of si32_convert.h -- safe type conversions.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_convert.h"
#include "si32_types.h"

/** @cond INTERNAL */


/* INT32_MIN/MAX without <limits.h> */
#define SI32_I32_MIN (((si32_t) - 2147483647) - (si32_t)1)
#define SI32_U32_I32_MAX ((si32_u32_t)2147483647U)
#define SI32_SIZE_I32_MAX ((si32_size_t)2147483647U)

/* Limits for checked conversions */
#define SI32_U16_MAX ((si32_u32_t)0xFFFFu)
#define SI32_U8_MAX ((si32_u32_t)0xFFu)

/** @endcond */


SI32_ATTR_CONST static si32_t si32_cvt_from_u32_wrapping_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/* ------------------------------------------------------------------------- * Conversions from unsigned to si32_t *
 * ---------------------------------------------------------------------- */

si32_error_t si32_cvt_from_u32_checked_f(const si32_u32_t value, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value > SI32_U32_I32_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)value;
    return SI32_SUCCESS;
}

si32_error_t si32_cvt_from_u16_checked_f(const si32_u16_t value, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* u16 always fits in si32_t */
    *result = (si32_t)(si32_u32_t)value;
    return SI32_SUCCESS;
}

si32_error_t si32_cvt_from_u8_checked_f(const si32_u8_t value, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)(si32_u32_t)value;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Conversions from si32_t to unsigned *
 * ---------------------------------------------------------------------- */

si32_error_t si32_cvt_to_u32_checked_f(const si32_t value, si32_u32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value < (si32_t)0)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_u32_t)value;
    return SI32_SUCCESS;
}

si32_error_t si32_cvt_to_u16_checked_f(const si32_t value, si32_u16_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((value < (si32_t)0) || ((si32_u32_t)value > SI32_U16_MAX))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_u16_t)(si32_u32_t)value;
    return SI32_SUCCESS;
}

si32_error_t si32_cvt_to_u8_checked_f(const si32_t value, si32_u8_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((value < (si32_t)0) || ((si32_u32_t)value > SI32_U8_MAX))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_u8_t)(si32_u32_t)value;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_u16_t si32_cvt_to_u16_sat_f(const si32_t value)
{
    if(value < (si32_t)0)
    {
        return (si32_u16_t)0U;
    }

    if((si32_u32_t)value > SI32_U16_MAX)
    {
        return (si32_u16_t)0xFFFFU;
    }

    return (si32_u16_t)(si32_u32_t)value;
}

SI32_ATTR_CONST si32_u8_t si32_cvt_to_u8_sat_f(const si32_t value)
{
    if(value < (si32_t)0)
    {
        return (si32_u8_t)0U;
    }

    if((si32_u32_t)value > SI32_U8_MAX)
    {
        return (si32_u8_t)0xFFU;
    }

    return (si32_u8_t)(si32_u32_t)value;
}

SI32_ATTR_CONST si32_u16_t si32_cvt_to_u16_wrap_f(const si32_t value)
{
    return (si32_u16_t)((si32_u32_t)value & 0xFFFFU);
}

SI32_ATTR_CONST si32_u8_t si32_cvt_to_u8_wrap_f(const si32_t value)
{
    return (si32_u8_t)((si32_u32_t)value & 0xFFU);
}

/* ------------------------------------------------------------------------- * Bit-width conversions *
 * ---------------------------------------------------------------------- */

si32_error_t si32_cvt_sign_extend24_f(const si32_t value, si32_t* const result)
{
    si32_u32_t uv = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    uv = (si32_u32_t)value & 0x00FFFFFFU;
    /* If bit 23 is set, fill upper 8 bits with 1 */
    if((uv & 0x00800000U) != 0U)
    {
        uv |= 0xFF000000U;
    }

    *result = (si32_t)uv;
    return SI32_SUCCESS;
}

si32_error_t si32_cvt_zero_extend24_f(const si32_t value, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_cvt_from_u32_wrapping_f((si32_u32_t)value & 0x00FFFFFFU);
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * size_t conversions *
 * ---------------------------------------------------------------------- */

si32_error_t si32_cvt_try_from_size_f(const si32_size_t value, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value > SI32_SIZE_I32_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)value;
    return SI32_SUCCESS;
}

si32_error_t si32_cvt_to_size_checked_f(const si32_t value, si32_size_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value < (si32_t)0)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_size_t)(si32_u32_t)value;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Gray code *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_cvt_to_gray_f(const si32_t binary)
{
    si32_u32_t b = (si32_u32_t)binary;
    return si32_cvt_from_u32_wrapping_f(b ^ (b >> 1U));
}

SI32_ATTR_CONST si32_t si32_cvt_from_gray_f(const si32_t gray)
{
    si32_u32_t g = (si32_u32_t)gray;
    si32_u32_t mask = (si32_u32_t)0U;

    for(mask = g >> 1U; mask != 0U; mask >>= 1U)
    {
        g ^= mask;
    }

    return (si32_t)g;
}

/* ------------------------------------------------------------------------- * BCD *
 * ---------------------------------------------------------------------- */

si32_error_t si32_cvt_to_bcd_f(const si32_t value, si32_u8_t* const result)
{
    si32_u8_t tens = (si32_u8_t)0U;
    si32_u8_t units = (si32_u8_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((value < (si32_t)0) || (value > (si32_t)99))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    tens = (si32_u8_t)((si32_u32_t)value / 10U);
    units = (si32_u8_t)((si32_u32_t)value % 10U);
    *result = (si32_u8_t)((tens << 4U) | units);
    return SI32_SUCCESS;
}

si32_error_t si32_cvt_from_bcd_f(const si32_u8_t bcd, si32_t* const result)
{
    si32_u8_t tens = (si32_u8_t)0U;
    si32_u8_t units = (si32_u8_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    tens = (si32_u8_t)((si32_u32_t)bcd >> 4U) & 0x0FU;
    units = (si32_u8_t)((si32_u32_t)bcd & 0x0FU);

    if((tens > (si32_u8_t)9U) || (units > (si32_u8_t)9U))
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = si32_cvt_from_u32_wrapping_f(((si32_u32_t)tens * 10U) + (si32_u32_t)units);
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Sign-magnitude *
 * ---------------------------------------------------------------------- */

si32_error_t si32_cvt_to_sign_magnitude_f(const si32_t value, si32_u32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value == SI32_I32_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(value < (si32_t)0)
    {
        *result = 0x80000000U | (-(si32_u32_t)value);
    }

    else
    {
        *result = (si32_u32_t)value;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cvt_from_sign_magnitude_f(const si32_u32_t sm, si32_t* const result)
{
    si32_u32_t magnitude = (si32_u32_t)0U;
    si32_u32_t sign_bit = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    sign_bit = sm & 0x80000000U;
    magnitude = sm & 0x7FFFFFFFU;

    if((sign_bit != 0U) && (magnitude == 0U))
    {
        /* -0 in sign-magnitude; no two's-complement equivalent */
        return SI32_ERROR_OVERFLOW;
    }

    if(sign_bit != 0U)
    {
        *result = (si32_t)(-magnitude);
    }

    else
    {
        *result = (si32_t)magnitude;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_cvt_is_negative_f(const si32_t value)
{
    return ((((si32_u32_t)value & 0x80000000U) != 0U) ? SI32_TRUE : SI32_FALSE);
}
