// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_protocol.c
 * @brief Industrial / embedded protocol primitives.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_protocol.h"
#include "si32_types.h"

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_prt_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/* --- SLIP ----------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_prt_slip_escape_size_f(const si32_u8_t byte)
{
    return ((byte == (si32_u8_t)0xC0U) || (byte == (si32_u8_t)0xDBU)) ? (si32_t)2 : (si32_t)1;
}

si32_error_t si32_prt_slip_encode_byte_f(const si32_u8_t byte, si32_u8_t* const out0, si32_u8_t* const out1,
                                         si32_t* const out_count)
{
    if((out0 == SI32_NULL_PTR) || (out1 == SI32_NULL_PTR) || (out_count == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(byte == (si32_u8_t)0xC0U)
    {
        *out0 = (si32_u8_t)0xDBU;
        *out1 = (si32_u8_t)0xDCU;
        *out_count = (si32_t)2;
    }

    else if(byte == (si32_u8_t)0xDBU)
    {
        *out0 = (si32_u8_t)0xDBU;
        *out1 = (si32_u8_t)0xDDU;
        *out_count = (si32_t)2;
    }

    else
    {
        *out0 = byte;
        *out1 = (si32_u8_t)0;
        *out_count = (si32_t)1;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_prt_slip_decode_step_f(si32_bool_t* const escape_state, const si32_u8_t byte,
                                         si32_u8_t* const out_byte, si32_bool_t* const emitted)
{
    if((escape_state == SI32_NULL_PTR) || (out_byte == SI32_NULL_PTR) || (emitted == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(*escape_state == SI32_TRUE)
    {
        *escape_state = SI32_FALSE;
        *emitted = SI32_TRUE;
        if(byte == (si32_u8_t)0xDCU)
        {
            *out_byte = (si32_u8_t)0xC0U;
        }
        else if(byte == (si32_u8_t)0xDDU)
        {
            *out_byte = (si32_u8_t)0xDBU;
        }
        else
        {
            *out_byte = byte;
        }
    }

    else if(byte == (si32_u8_t)0xDBU)
    {
        *escape_state = SI32_TRUE;
        *emitted = SI32_FALSE;
        *out_byte = (si32_u8_t)0;
    }

    else if(byte == (si32_u8_t)0xC0U)
    {
        *emitted = SI32_FALSE;
        *out_byte = (si32_u8_t)0; /* frame boundary */
    }

    else
    {
        *out_byte = byte;
        *emitted = SI32_TRUE;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_prt_slip_escape_count_f(const si32_u8_t* const data, const si32_t length, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t cnt = 0;
    if((data == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < length; i++)
    {
        if((data[(si32_u32_t)i] == (si32_u8_t)0xC0U) || (data[(si32_u32_t)i] == (si32_u8_t)0xDBU))
        {
            cnt++;
        }
    }

    *result = cnt;
    return SI32_SUCCESS;
}

/* --- COBS ----------------------------------------------------------------- */

si32_error_t si32_prt_cobs_encoded_size_f(const si32_t payload_length, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(payload_length < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = payload_length + (payload_length / 254) + 2;
    return SI32_SUCCESS;
}

si32_error_t si32_prt_cobs_code_step_f(const si32_t run_length, const si32_u8_t byte, si32_u8_t* const code,
                                       si32_bool_t* const flush)
{
    if((code == SI32_NULL_PTR) || (flush == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(run_length < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if((byte == (si32_u8_t)0U) || (run_length >= (si32_t)254))
    {
        si32_t code_value = run_length + (si32_t)1;
        *code = (si32_u8_t)(si32_u32_t)code_value;
        *flush = SI32_TRUE;
    }

    else
    {
        *code = byte;
        *flush = SI32_FALSE;
    }

    return SI32_SUCCESS;
}

/* --- HDLC ----------------------------------------------------------------- */

si32_error_t si32_prt_hdlc_bitstuff_step_f(const si32_t run_ones, const si32_bool_t bit, si32_u8_t* const out_bits,
                                           si32_t* const out_count, si32_t* const next_run_ones)
{
    if((out_bits == SI32_NULL_PTR) || (out_count == SI32_NULL_PTR) || (next_run_ones == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((run_ones >= (si32_t)5) && (bit == SI32_TRUE))
    {
        *out_bits = (si32_u8_t)2; /* bit 0 = stuff-0, bit 1 = data-1 */
        *out_count = (si32_t)2;
        *next_run_ones = (si32_t)1; /* data bit was a 1 */
    }

    else
    {
        *out_bits = (bit == SI32_TRUE) ? (si32_u8_t)1 : (si32_u8_t)0;
        *out_count = (si32_t)1;
        *next_run_ones = (bit == SI32_TRUE) ? run_ones + (si32_t)1 : (si32_t)0;
    }

    return SI32_SUCCESS;
}

/* --- CAN ------------------------------------------------------------------ */

si32_error_t si32_prt_can_dlc_to_len_f(const si32_t dlc, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((dlc < 0) || (dlc > 8))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = dlc;
    return SI32_SUCCESS;
}

si32_error_t si32_prt_can_len_to_dlc_f(const si32_t length, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((length < 0) || (length > 8))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = length;
    return SI32_SUCCESS;
}

si32_error_t si32_prt_can_id11_pack_f(const si32_t base_id, const si32_bool_t rtr, const si32_bool_t ide,
                                      si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((si32_u32_t)base_id > 0x7FFU)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = si32_prt_from_u32_f(((si32_u32_t)base_id & 0x7FFU) | ((si32_u32_t)((rtr == SI32_TRUE) ? 1U : 0U) << 11U)
                                  | ((si32_u32_t)((ide == SI32_TRUE) ? 1U : 0U) << 12U));
    return SI32_SUCCESS;
}

si32_error_t si32_prt_can_id29_pack_f(const si32_t priority, const si32_t pgn, const si32_t source_address,
                                      si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_prt_from_u32_f((((si32_u32_t)priority & 0x7U) << 26U) | (((si32_u32_t)pgn & 0x3FFFFU) << 8U)
                                  | ((si32_u32_t)source_address & 0xFFU));
    return SI32_SUCCESS;
}

/* --- J1939 ---------------------------------------------------------------- */

si32_error_t si32_prt_j1939_pgn_from_id_f(const si32_t can_id, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_prt_from_u32_f(((si32_u32_t)can_id >> 8U) & 0x3FFFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_prt_j1939_source_from_id_f(const si32_t can_id, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_prt_from_u32_f((si32_u32_t)can_id & 0xFFU);
    return SI32_SUCCESS;
}

/* --- ARINC 429 ------------------------------------------------------------ */

si32_error_t si32_prt_arinc429_word_pack_f(const si32_t label, const si32_t sdi, const si32_t data, const si32_t ssm,
                                           const si32_bool_t odd_parity, si32_t* const result)
{
    si32_u32_t w = (si32_u32_t)0U;
    si32_u32_t bits = (si32_u32_t)0U;
    si32_u32_t cnt = (si32_u32_t)0U;
    si32_u32_t i = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    w = ((si32_u32_t)label & 0xFFU) | (((si32_u32_t)sdi & 0x3U) << 8U) | (((si32_u32_t)data & 0x7FFFFU) << 10U)
        | (((si32_u32_t)ssm & 0x3U) << 29U);
    /* Compute parity over bits 0-30 */
    bits = w & 0x7FFFFFFFU;
    cnt = 0U;
    for(i = 0U; i < 31U; i++)
    {
        cnt += (bits >> i) & 1U;
    }

    if(odd_parity == SI32_TRUE)
    {
        if((cnt & 1U) == 0U)
        {
            w |= 0x80000000U;
        } /* set bit 31 to make count odd */
    }

    else
    {
        if((cnt & 1U) != 0U)
        {
            w |= 0x80000000U;
        }
    }

    *result = (si32_t)w;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_prt_arinc429_parity_ok_f(const si32_t word)
{
    si32_u32_t w = (si32_u32_t)word;
    si32_u32_t cnt = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 32U; i++)
    {
        cnt += (w >> i) & 1U;
    }

    return ((cnt & 1U) == 1U) ? SI32_TRUE : SI32_FALSE; /* odd parity expected */
}

SI32_ATTR_CONST si32_t si32_prt_arinc429_label_reverse_f(const si32_t label)
{
    si32_u32_t v = (si32_u32_t)label & 0xFFU;
    si32_u32_t r = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 8U; i++)
    {
        r |= ((v >> i) & 1U) << (7U - i);
    }

    return (si32_t)r;
}

/* --- MIL-STD-1553 -------------------------------------------------------- */

SI32_ATTR_CONST si32_bool_t si32_prt_mil1553_word_parity_ok_f(const si32_t word)
{
    si32_u32_t w = (si32_u32_t)word;
    si32_u32_t cnt = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 16U; i++)
    {
        cnt += (w >> i) & 1U;
    }

    return ((cnt & 1U) == 1U) ? SI32_TRUE : SI32_FALSE;
}

/* --- UART parity --------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_prt_uart_even_parity_f(const si32_u8_t byte)
{
    si32_u32_t v = (si32_u32_t)byte;
    si32_u32_t cnt = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 8U; i++)
    {
        cnt += (v >> i) & 1U;
    }

    return si32_prt_from_u32_f(cnt & 1U);
}

SI32_ATTR_CONST si32_t si32_prt_uart_odd_parity_f(const si32_u8_t byte)
{
    return 1 - si32_prt_uart_even_parity_f(byte);
}

/* --- NMEA ----------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_prt_nmea_checksum_step_f(const si32_t acc, const si32_u8_t byte)
{
    return si32_prt_from_u32_f((si32_u32_t)acc ^ (si32_u32_t)byte);
}

SI32_ATTR_CONST si32_bool_t si32_prt_nmea_checksum_ok_f(const si32_t computed, const si32_t received)
{
    return ((computed & 0xFF) == (received & 0xFF)) ? SI32_TRUE : SI32_FALSE;
}

/* --- Modbus CRC16 --------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_prt_modbus_crc16_finalize_f(const si32_t crc)
{
    return crc; /* Modbus CRC16 does not need byte-swap in little-endian */
}

/* --- CRC guard ------------------------------------------------------------ */

SI32_ATTR_CONST si32_bool_t si32_prt_crc_guard_ok_f(const si32_t crc_computed, const si32_t crc_received)
{
    return (crc_computed == crc_received) ? SI32_TRUE : SI32_FALSE;
}

/* --- Manchester ----------------------------------------------------------- */

si32_error_t si32_prt_manchester_encode_f(const si32_t byte, si32_t* const result)
{
    si32_u32_t v = (si32_u32_t)byte & 0xFFU;
    si32_u32_t r = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0U; i < 8U; i++)
    {
        si32_u32_t bit = (v >> i) & 1U;
        /* 0 -> 01, 1 -> 10 */
        if(bit != 0U)
        {
            r |= (2U << (2U * i));
        }

        else
        {
            r |= (1U << (2U * i));
        }
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_prt_manchester_decode_f(const si32_t encoded, si32_t* const result)
{
    si32_u32_t v = (si32_u32_t)encoded;
    si32_u32_t r = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0U; i < 8U; i++)
    {
        si32_u32_t pair = (v >> (2U * i)) & 3U;
        if(pair == 2U)
        {
            r |= (1U << i);
        }

        else if(pair == 1U)
        { /* bit 0 */
        }

        else
        {
            return SI32_ERROR_DOMAIN;
        } /* invalid Manchester symbol */
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* --- Clock divider -------------------------------------------------------- */

si32_error_t si32_prt_clock_divider_f(const si32_t bus_hz, const si32_t target_hz, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(target_hz <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    {
        si32_t p2 = (si32_t)1;
        while((bus_hz / p2) > target_hz)
        {
            si32_u32_t p2_u = (si32_u32_t)p2 * (si32_u32_t)2U;
            p2 = (si32_t)p2_u;
        }
        *result = p2;
    }
    return SI32_SUCCESS;
}

/* --- I2C ------------------------------------------------------------------ */

SI32_ATTR_CONST si32_bool_t si32_prt_i2c_addr_valid_f(const si32_t addr)
{
    /* Reserved: 0x00-0x07, 0x78-0x7F; valid range 0x08-0x77 */
    return ((addr >= (si32_t)0x08) && (addr <= (si32_t)0x77)) ? SI32_TRUE : SI32_FALSE;
}
