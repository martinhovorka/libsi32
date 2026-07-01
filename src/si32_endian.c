// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_endian.c
 * @brief Endian conversion utilities.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_endian.h"
#include "si32_types.h"

si32_error_t si32_end_bswap16_f(const si32_u16_t value, si32_u16_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_u16_t)(((value & 0x00FFU) << 8U) | ((value & 0xFF00U) >> 8U));
    return SI32_SUCCESS;
}

si32_error_t si32_end_bswap32_f(const si32_u32_t value, si32_u32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = ((value & 0x000000FFU) << 24U) | ((value & 0x0000FF00U) << 8U) | ((value & 0x00FF0000U) >> 8U)
              | ((value & 0xFF000000U) >> 24U);
    return SI32_SUCCESS;
}

si32_error_t si32_end_u16_to_le_f(const si32_u16_t value, si32_u8_t* const out)
{
    if(out == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    out[0] = (si32_u8_t)(value & 0xFFU);
    out[1] = (si32_u8_t)((value >> 8U) & 0xFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_end_u16_to_be_f(const si32_u16_t value, si32_u8_t* const out)
{
    if(out == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    out[0] = (si32_u8_t)((value >> 8U) & 0xFFU);
    out[1] = (si32_u8_t)(value & 0xFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_end_le_to_u16_f(const si32_u8_t* const in, si32_u16_t* const result)
{
    if((in == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_u16_t)((si32_u16_t)in[0] | ((si32_u16_t)in[1] << 8U));
    return SI32_SUCCESS;
}

si32_error_t si32_end_be_to_u16_f(const si32_u8_t* const in, si32_u16_t* const result)
{
    if((in == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_u16_t)(((si32_u16_t)in[0] << 8U) | (si32_u16_t)in[1]);
    return SI32_SUCCESS;
}

si32_error_t si32_end_u32_to_le_f(const si32_u32_t value, si32_u8_t* const out)
{
    if(out == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    out[0] = (si32_u8_t)(value & 0xFFU);
    out[1] = (si32_u8_t)((value >> 8U) & 0xFFU);
    out[2] = (si32_u8_t)((value >> 16U) & 0xFFU);
    out[3] = (si32_u8_t)((value >> 24U) & 0xFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_end_u32_to_be_f(const si32_u32_t value, si32_u8_t* const out)
{
    if(out == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    out[0] = (si32_u8_t)((value >> 24U) & 0xFFU);
    out[1] = (si32_u8_t)((value >> 16U) & 0xFFU);
    out[2] = (si32_u8_t)((value >> 8U) & 0xFFU);
    out[3] = (si32_u8_t)(value & 0xFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_end_le_to_u32_f(const si32_u8_t* const in, si32_u32_t* const result)
{
    if((in == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_u32_t)in[0] | ((si32_u32_t)in[1] << 8U) | ((si32_u32_t)in[2] << 16U) | ((si32_u32_t)in[3] << 24U);
    return SI32_SUCCESS;
}

si32_error_t si32_end_be_to_u32_f(const si32_u8_t* const in, si32_u32_t* const result)
{
    if((in == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = ((si32_u32_t)in[0] << 24U) | ((si32_u32_t)in[1] << 16U) | ((si32_u32_t)in[2] << 8U) | (si32_u32_t)in[3];
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_end_host_is_le_f(void)
{
    /* Evaluate at runtime; no float and no UB per C99 aliasing rules */
    si32_u32_t v = 1U;
    si32_byte_t b = (si32_byte_t)0U;

    /* Copy via memcpy equivalent using byte access */
    {
        const si32_byte_t* const p = (const si32_byte_t* const)&v;
        b = p[0];
    }

    return (b == 1U) ? (si32_t)1 : (si32_t)0;
}

si32_error_t si32_end_ntoh32_f(const si32_u32_t net, si32_u32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Network byte order is big-endian */
    return si32_end_bswap32_f(net, result);
}

si32_error_t si32_end_hton32_f(const si32_u32_t host, si32_u32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    return si32_end_bswap32_f(host, result);
}
