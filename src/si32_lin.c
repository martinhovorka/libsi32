// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_lin.c
 * @brief LIN (Local Interconnect Network) protocol framing primitives.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_lin.h"
#include "si32_types.h"

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_lin_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

si32_error_t si32_lin_pid_pack_f(const si32_t id, si32_t* const result)
{
    si32_u32_t i = (si32_u32_t)0U;
    si32_u32_t p0 = (si32_u32_t)0U;
    si32_u32_t p1 = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((id < (si32_t)0) || (id > (si32_t)63))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    i = (si32_u32_t)id;
    p0 = (i ^ (i >> 1U) ^ (i >> 2U) ^ (i >> 4U)) & 1U;
    p1 = ~((i >> 1U) ^ (i >> 3U) ^ (i >> 4U) ^ (i >> 5U)) & 1U;
    *result = si32_lin_from_u32_f(i | (p0 << 6U) | (p1 << 7U));
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_lin_pid_check_f(const si32_t pid)
{
    si32_t expected = (si32_t)0;
    si32_t id = pid & (si32_t)0x3F;
    (void)si32_lin_pid_pack_f(id, &expected);

    return (expected == pid) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_t si32_lin_pid_to_id_f(const si32_t pid)
{
    return pid & (si32_t)0x3F;
}

si32_error_t si32_lin_checksum_classic_step_f(const si32_t acc, const si32_u8_t byte, si32_t* const result)
{
    si32_u32_t sum = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    sum = (si32_u32_t)acc + (si32_u32_t)byte;
    if(sum > 0xFFU)
    {
        sum -= 0xFFU;
    }

    *result = (si32_t)sum;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_checksum_enhanced_step_f(const si32_t acc, const si32_u8_t byte, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_lin_checksum_classic_step_f(acc, byte, result);
}

si32_error_t si32_lin_checksum_finalize_f(const si32_t acc, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_lin_from_u32_f((~(si32_u32_t)acc) & 0xFFU);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_lin_break_valid_f(const si32_t dominant_count, const si32_t threshold)
{
    return (dominant_count >= threshold) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_lin_sync_valid_f(const si32_t byte)
{
    return (byte == (si32_t)0x55) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_lin_frame_length_f(const si32_t pid, si32_t* const result)
{
    si32_t id = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    id = pid & (si32_t)0x3F;
    if(id <= (si32_t)31)
    {
        *result = (si32_t)2;
    }

    else if(id <= (si32_t)47)
    {
        *result = (si32_t)4;
    }

    else
    {
        *result = (si32_t)8;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_lin_checksum_verify_f(const si32_t acc, const si32_t received_checksum)
{
    si32_t expected = (si32_t)0;
    (void)si32_lin_checksum_finalize_f(acc, &expected);

    return (expected == received_checksum) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_lin_wakeup_valid_f(const si32_t pulse_us)
{
    return ((pulse_us >= (si32_t)250) && (pulse_us <= (si32_t)5000)) ? SI32_TRUE : SI32_FALSE;
}
