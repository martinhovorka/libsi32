// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_protected.c
 * @brief Fault-tolerant storage: pair encoding, triple redundancy, checksum.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_protected.h"
#include "si32_types.h"

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_prot_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

si32_error_t si32_prot_pair_write_f(si32_t value, si32_t* const value_out, si32_t* const complement_out)
{
    if((value_out == SI32_NULL_PTR) || (complement_out == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *value_out = value;
    *complement_out = si32_prot_from_u32_f(~(si32_u32_t)value);
    return SI32_SUCCESS;
}

si32_error_t si32_prot_pair_read_f(const si32_t* const value_stored, const si32_t* const complement,
                                   si32_t* const result)
{
    if((value_stored == SI32_NULL_PTR) || (complement == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(((si32_u32_t)*value_stored ^ (si32_u32_t)*complement) != 0xFFFFFFFFU)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = *value_stored;
    return SI32_SUCCESS;
}

SI32_ATTR_PURE si32_bool_t si32_prot_pair_ok_f(const si32_t* const value_stored, const si32_t* const complement)
{
    if((value_stored == SI32_NULL_PTR) || (complement == SI32_NULL_PTR))
    {
        return SI32_FALSE;
    }

    return (((si32_u32_t)*value_stored ^ (si32_u32_t)*complement) == 0xFFFFFFFFU) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_prot_triple_write_f(si32_t value, si32_t* const copy0, si32_t* const copy1, si32_t* const copy2)
{
    if((copy0 == SI32_NULL_PTR) || (copy1 == SI32_NULL_PTR) || (copy2 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *copy0 = value;
    *copy1 = value;
    *copy2 = value;
    return SI32_SUCCESS;
}

si32_error_t si32_prot_triple_read_f(const si32_t* const copy0, const si32_t* const copy1, const si32_t* const copy2,
                                     si32_t* const result)
{
    if((copy0 == SI32_NULL_PTR) || (copy1 == SI32_NULL_PTR) || (copy2 == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(*copy0 == *copy1)
    {
        *result = *copy0;
        return SI32_SUCCESS;
    }

    if(*copy0 == *copy2)
    {
        *result = *copy0;
        return SI32_SUCCESS;
    }

    if(*copy1 == *copy2)
    {
        *result = *copy1;
        return SI32_SUCCESS;
    }

    return SI32_ERROR_DOMAIN;
}

SI32_ATTR_CONST si32_t si32_prot_checksum_f(si32_t value)
{
    si32_u32_t v = (si32_u32_t)value;
    v ^= v >> 16U;
    v ^= v >> 8U;
    v ^= v >> 4U;
    return si32_prot_from_u32_f(v ^ 0xA5U);
}

SI32_ATTR_CONST si32_bool_t si32_prot_checksum_ok_f(si32_t value, si32_t stored_checksum)
{
    return (si32_prot_checksum_f(value) == stored_checksum) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_prot_encode_f(si32_t value, si32_t data_id, si32_t* const result)
{
    si32_u32_t encoded = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    encoded = (si32_u32_t)value ^ ((si32_u32_t)data_id * (si32_u32_t)0x9e3779b9U);
    *result = si32_prot_from_u32_f(encoded);
    return SI32_SUCCESS;
}

si32_error_t si32_prot_decode_f(si32_t encoded, si32_t data_id, si32_t* const result)
{
    si32_u32_t decoded = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    decoded = (si32_u32_t)encoded ^ ((si32_u32_t)data_id * (si32_u32_t)0x9e3779b9U);
    *result = si32_prot_from_u32_f(decoded);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_prot_triple_consistent_f(si32_t copy0, si32_t copy1, si32_t copy2)
{
    return ((copy0 == copy1) && (copy0 == copy2)) ? SI32_TRUE : SI32_FALSE;
}
