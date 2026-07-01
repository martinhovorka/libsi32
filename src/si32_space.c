// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_space.c
 * @brief Spacecraft protocol helpers: CCSDS, SpaceWire RMAP, ARINC 653.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_space.h"
#include "si32_types.h"

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_spc_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

si32_error_t si32_spc_ccsds_version_f(const si32_t primary_header_word0, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Version is bits [31:29] of the first 16-bit primary header word */
    *result = si32_spc_from_u32_f(((si32_u32_t)primary_header_word0 >> 13U) & 0x7U);
    return SI32_SUCCESS;
}

si32_error_t si32_spc_ccsds_apid_f(const si32_t primary_header_word0, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* APID is bits [10:0] of the first primary header word */
    *result = si32_spc_from_u32_f((si32_u32_t)primary_header_word0 & 0x7FFU);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_spc_ccsds_seq_ok_f(const si32_t prev_seq, const si32_t current_seq,
                                                    const si32_t expected_delta)
{
    /* Sequence count wraps at 16384 (14-bit) */
    const si32_t actual_delta = (current_seq - prev_seq + (si32_t)16384) & (si32_t)0x3FFF;
    return (actual_delta == expected_delta) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_spc_ccsds_length_ok_f(const si32_t data_length_field, const si32_t max_payload_bytes)
{
    /* data_length_field = n_octets - 1; valid if <= max - 1 */
    if((data_length_field < (si32_t)0) || (max_payload_bytes <= (si32_t)0))
    {
        return SI32_FALSE;
    }

    return ((si32_u32_t)data_length_field < (si32_u32_t)max_payload_bytes) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_spc_spw_logical_addr_ok_f(const si32_t logical_address)
{
    /* SpaceWire logical addresses: 0x00-0xFE valid; 0xFF is broadcast */
    return ((logical_address >= (si32_t)0x00) && (logical_address <= (si32_t)0xFE)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_t si32_spc_spw_rmap_crc8_step_f(const si32_t crc, const si32_t byte)
{
    /* RMAP CRC-8: polynomial 0x07 (ECMA-182) */
    si32_u32_t c = ((si32_u32_t)crc ^ (si32_u32_t)byte) & 0xFFU;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 8U; i++)
    {
        if((c & 0x80U) != 0U)
        {
            c = (c << 1U) ^ 0x07U;
        }

        else
        {
            c = c << 1U;
        }

        c &= 0xFFU;
    }

    return (si32_t)c;
}

SI32_ATTR_CONST si32_bool_t si32_spc_a653_window_ok_f(const si32_t offset_ticks, const si32_t duration_ticks,
                                                      const si32_t minor_frame_ticks)
{
    if(minor_frame_ticks <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    /* offset must be within [0, minor_frame - duration) */
    return ((offset_ticks >= (si32_t)0) && (duration_ticks > (si32_t)0)
            && ((si32_i64_t)offset_ticks + (si32_i64_t)duration_ticks <= (si32_i64_t)minor_frame_ticks))
               ? SI32_TRUE
               : SI32_FALSE;
}

si32_error_t si32_spc_a653_budget_remaining_f(const si32_t now_tick, const si32_t window_end_tick,
                                              si32_t* const remaining)
{
    if(remaining == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_t diff = window_end_tick - now_tick;
        *remaining = (diff > (si32_t)0) ? diff : (si32_t)0;
    }
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_spc_tm_seq_gap_f(const si32_t prev_seq, const si32_t current_seq)
{
    /* Virtual Channel Frame Counter wraps at 256 (8-bit) */
    const si32_t expected = (prev_seq + (si32_t)1) & (si32_t)0xFF;
    return (current_seq != expected) ? SI32_TRUE : SI32_FALSE;
}
