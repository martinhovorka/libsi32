// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_e2e.c
 * @brief End-to-end protection: AUTOSAR E2E Profile 1/2/4/5 primitives.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_e2e.h"
#include "si32_types.h"

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_e2e_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_u8_t si32_e2e_u8_from_u32_f(const si32_u32_t value)
{
    return (si32_u8_t)value;
}

si32_error_t si32_e2e_counter_next_f(const si32_t counter, const si32_t modulus, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(modulus <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (counter + (si32_t)1) % modulus;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_e2e_counter_delta_ok_f(const si32_t prev, const si32_t curr, const si32_t modulus,
                                                        const si32_t max_delta)
{
    si32_t delta = (si32_t)0;
    if(modulus <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    delta = (curr - prev + modulus) % modulus;
    return ((delta >= (si32_t)1) && (delta <= max_delta)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_t si32_e2e_crc8_autosar_step_f(const si32_t crc, const si32_u8_t byte)
{
    /* AUTOSAR CRC8 (0x1D polynomial, reflected) */
    static const si32_u8_t table[256] = {
        0x00U, 0x1dU, 0x3aU, 0x27U, 0x74U, 0x69U, 0x4eU, 0x53U, 0xe8U, 0xf5U, 0xd2U, 0xcfU, 0x9cU, 0x81U, 0xa6U, 0xbbU,
        0xcdU, 0xd0U, 0xf7U, 0xeaU, 0xb9U, 0xa4U, 0x83U, 0x9eU, 0x25U, 0x38U, 0x1fU, 0x02U, 0x51U, 0x4cU, 0x6bU, 0x76U,
        0x87U, 0x9aU, 0xbdU, 0xa0U, 0xf3U, 0xeeU, 0xc9U, 0xd4U, 0x6fU, 0x72U, 0x55U, 0x48U, 0x1bU, 0x06U, 0x21U, 0x3cU,
        0x4aU, 0x57U, 0x70U, 0x6dU, 0x3eU, 0x23U, 0x04U, 0x19U, 0xa2U, 0xbfU, 0x98U, 0x85U, 0xd6U, 0xcbU, 0xecU, 0xf1U,
        0x13U, 0x0eU, 0x29U, 0x34U, 0x67U, 0x7aU, 0x5dU, 0x40U, 0xfbU, 0xe6U, 0xc1U, 0xdcU, 0x8fU, 0x92U, 0xb5U, 0xa8U,
        0xdeU, 0xc3U, 0xe4U, 0xf9U, 0xaaU, 0xb7U, 0x90U, 0x8dU, 0x36U, 0x2bU, 0x0cU, 0x11U, 0x42U, 0x5fU, 0x78U, 0x65U,
        0x94U, 0x89U, 0xaeU, 0xb3U, 0xe0U, 0xfdU, 0xdaU, 0xc7U, 0x7cU, 0x61U, 0x46U, 0x5bU, 0x08U, 0x15U, 0x32U, 0x2fU,
        0x59U, 0x44U, 0x63U, 0x7eU, 0x2dU, 0x30U, 0x17U, 0x0aU, 0xb1U, 0xacU, 0x8bU, 0x96U, 0xc5U, 0xd8U, 0xffU, 0xe2U,
        0x26U, 0x3bU, 0x1cU, 0x01U, 0x52U, 0x4fU, 0x68U, 0x75U, 0xceU, 0xd3U, 0xf4U, 0xe9U, 0xbaU, 0xa7U, 0x80U, 0x9dU,
        0xebU, 0xf6U, 0xd1U, 0xccU, 0x9fU, 0x82U, 0xa5U, 0xb8U, 0x03U, 0x1eU, 0x39U, 0x24U, 0x77U, 0x6aU, 0x4dU, 0x50U,
        0xa1U, 0xbcU, 0x9bU, 0x86U, 0xd5U, 0xc8U, 0xefU, 0xf2U, 0x49U, 0x54U, 0x73U, 0x6eU, 0x3dU, 0x20U, 0x07U, 0x1aU,
        0x6cU, 0x71U, 0x56U, 0x4bU, 0x18U, 0x05U, 0x22U, 0x3fU, 0x84U, 0x99U, 0xbeU, 0xa3U, 0xf0U, 0xedU, 0xcaU, 0xd7U,
        0x35U, 0x28U, 0x0fU, 0x12U, 0x41U, 0x5cU, 0x7bU, 0x66U, 0xddU, 0xc0U, 0xe7U, 0xfaU, 0xa9U, 0xb4U, 0x93U, 0x8eU,
        0xf8U, 0xe5U, 0xc2U, 0xdfU, 0x8cU, 0x91U, 0xb6U, 0xabU, 0x10U, 0x0dU, 0x2aU, 0x37U, 0x64U, 0x79U, 0x5eU, 0x43U,
        0xb2U, 0xafU, 0x88U, 0x95U, 0xc6U, 0xdbU, 0xfcU, 0xe1U, 0x5aU, 0x47U, 0x60U, 0x7dU, 0x2eU, 0x33U, 0x14U, 0x09U,
        0x7fU, 0x62U, 0x45U, 0x58U, 0x0bU, 0x16U, 0x31U, 0x2cU, 0x97U, 0x8aU, 0xadU, 0xb0U, 0xe3U, 0xfeU, 0xd9U, 0xc4U};
    return (si32_t)table[((si32_u32_t)crc ^ (si32_u32_t)byte) & 0xFFU];
}

si32_error_t si32_e2e_p1_data_id_nibble_f(const si32_t data_id, const si32_t counter, si32_t* const result)
{
    si32_t nibble_idx = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    nibble_idx = counter & (si32_t)1;
    if(nibble_idx == (si32_t)0)
    {
        *result = si32_e2e_from_u32_f(((si32_u32_t)data_id >> 8U) & 0x0FU);
    }

    else
    {
        *result = data_id & (si32_t)0x0F;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_e2e_p4_header_pack_f(const si32_t length, const si32_t counter, const si32_t data_id,
                                       si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_e2e_from_u32_f((((si32_u32_t)length & 0xFFFFU) << 16U) | (((si32_u32_t)counter & 0xFFU) << 8U)
                                  | ((si32_u32_t)data_id & 0xFFU));
    return SI32_SUCCESS;
}

si32_error_t si32_e2e_p4_header_unpack_f(const si32_t word, si32_t* const length, si32_t* const counter,
                                         si32_t* const data_id)
{
    const si32_u32_t word_u = (si32_u32_t)word;

    if((length == SI32_NULL_PTR) || (counter == SI32_NULL_PTR) || (data_id == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *length = si32_e2e_from_u32_f((word_u >> 16U) & 0xFFFFU);
    *counter = si32_e2e_from_u32_f((word_u >> 8U) & 0xFFU);
    *data_id = si32_e2e_from_u32_f(word_u & 0xFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_e2e_p5_header_pack_f(const si32_t counter, const si32_t crc4, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_e2e_from_u32_f((((si32_u32_t)counter & 0x0FU) << 4U) | ((si32_u32_t)crc4 & 0x0FU));
    return SI32_SUCCESS;
}

si32_error_t si32_e2e_p5_header_unpack_f(const si32_t byte, si32_t* const counter, si32_t* const crc4)
{
    if((counter == SI32_NULL_PTR) || (crc4 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *counter = si32_e2e_from_u32_f(((si32_u32_t)byte >> 4U) & 0x0FU);
    *crc4 = si32_e2e_from_u32_f((si32_u32_t)byte & 0x0FU);
    return SI32_SUCCESS;
}

si32_error_t si32_e2e_state_step_f(const si32_t state, const si32_bool_t data_available, const si32_bool_t check_ok,
                                   const si32_t max_error_count, si32_t* const error_count, si32_t* const result)
{
    if((error_count == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(data_available == SI32_FALSE)
    {
        *result = (si32_t)SI32_E2E_STATE_NO_DATA;
        return SI32_SUCCESS;
    }

    /* INVALID is sticky */
    if(state == (si32_t)SI32_E2E_STATE_INVALID)
    {
        *result = (si32_t)SI32_E2E_STATE_INVALID;
        return SI32_SUCCESS;
    }

    if(check_ok == SI32_TRUE)
    {
        *error_count = (si32_t)0;
        *result = (si32_t)SI32_E2E_STATE_VALID;
    }

    else
    {
        if(*error_count < (si32_t)2147483647)
        {
            (*error_count)++;
        }

        *result = (*error_count >= max_error_count) ? (si32_t)SI32_E2E_STATE_INVALID : state;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_e2e_check_f(const si32_bool_t crc_ok, const si32_bool_t counter_ok,
                                             const si32_bool_t length_ok)
{
    return ((crc_ok == SI32_TRUE) && (counter_ok == SI32_TRUE) && (length_ok == SI32_TRUE)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_t si32_e2e_crc8_init_f(const si32_t data_id_low, const si32_t data_id_high)
{
    si32_t crc = (si32_t)0xFF;
    crc = si32_e2e_crc8_autosar_step_f(crc, si32_e2e_u8_from_u32_f((si32_u32_t)data_id_low & 0xFFU));
    crc = si32_e2e_crc8_autosar_step_f(crc, si32_e2e_u8_from_u32_f((si32_u32_t)data_id_high & 0xFFU));
    return crc;
}

SI32_ATTR_CONST si32_t si32_e2e_crc8_byte_step_f(const si32_t crc, const si32_u8_t byte)
{
    return si32_e2e_crc8_autosar_step_f(crc, byte);
}

SI32_ATTR_CONST si32_bool_t si32_e2e_max_delta_ok_f(const si32_t delta, const si32_t max_delta)
{
    if(delta < (si32_t)0)
    {
        return SI32_FALSE;
    }

    return (delta <= max_delta) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_e2e_state_reset_f(si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)SI32_E2E_STATE_INIT;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_e2e_p2_crc16_step_f(const si32_t crc, const si32_u8_t byte)
{
    /* CRC16/IBM-3740 (CCITT): poly 0x1021 */
    si32_u32_t c = (si32_u32_t)crc;
    si32_u32_t b = (si32_u32_t)byte;
    si32_u32_t x = (c ^ (b << 8U)) & 0xFFFFU;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 8U; i++)
    {
        x = ((x & 0x8000U) != 0U) ? ((x << 1U) ^ 0x1021U) : (x << 1U);
    }

    return si32_e2e_from_u32_f(x & 0xFFFFU);
}
