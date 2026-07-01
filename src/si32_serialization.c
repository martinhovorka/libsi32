// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_serialization.c
 * @brief Binary serialization: varint, bitstream, TLV, endian encode/decode.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_serialization.h"
#include "si32_types.h"

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_ser_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}


SI32_ATTR_CONST si32_t si32_ser_zigzag_encode_f(const si32_t value)
{
    si32_u32_t sign_mask = (value < (si32_t)0) ? 0xFFFFFFFFU : 0U;
    return si32_ser_from_u32_f(((si32_u32_t)value << 1U) ^ sign_mask);
}

SI32_ATTR_CONST si32_t si32_ser_zigzag_decode_f(const si32_t value)
{
    si32_u32_t v = (si32_u32_t)value;
    si32_u32_t sign_mask = ((v & 1U) != 0U) ? 0xFFFFFFFFU : 0U;
    return si32_ser_from_u32_f((v >> 1U) ^ sign_mask);
}

SI32_ATTR_CONST si32_t si32_ser_varint_size_u32_f(const si32_t value)
{
    si32_u32_t v = (si32_u32_t)value;
    if(v < 0x80U)
    {
        return (si32_t)1;
    }

    if(v < 0x4000U)
    {
        return (si32_t)2;
    }

    if(v < 0x200000U)
    {
        return (si32_t)3;
    }

    if(v < 0x10000000U)
    {
        return (si32_t)4;
    }

    return (si32_t)5;
}

si32_error_t si32_ser_varint_encode_u32_f(const si32_t value, si32_u8_t* const buffer, const si32_t buffer_size,
                                          si32_t* const bytes_written)
{
    si32_u32_t v = (si32_u32_t)0U;
    si32_t i = (si32_t)0;
    if((buffer == SI32_NULL_PTR) || (bytes_written == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    v = (si32_u32_t)value;
    i = (si32_t)0;
    while(v >= 0x80U)
    {
        if(i >= buffer_size)
        {
            return SI32_ERROR_OUT_OF_RANGE;
        }

        buffer[i] = (si32_u8_t)((v & 0x7FU) | 0x80U);
        i++;
        v >>= 7U;
    }

    if(i >= buffer_size)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    buffer[i] = (si32_u8_t)(v & 0x7FU);
    i++;
    *bytes_written = i;
    return SI32_SUCCESS;
}

si32_error_t si32_ser_varint_encode_si32_f(const si32_t value, si32_u8_t* const buffer, const si32_t buffer_size,
                                           si32_t* const bytes_written)
{
    si32_t enc = (si32_t)0;
    if(buffer == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(bytes_written == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    enc = si32_ser_zigzag_encode_f(value);
    return si32_ser_varint_encode_u32_f(enc, buffer, buffer_size, bytes_written);
}

si32_error_t si32_ser_varint_decode_u32_f(const si32_u8_t* const buffer, const si32_t buffer_size, si32_t* const value,
                                          si32_t* const bytes_read)
{
    si32_u32_t result = (si32_u32_t)0U;
    si32_t i = (si32_t)0;
    si32_u32_t shift = (si32_u32_t)0U;
    if((buffer == SI32_NULL_PTR) || (value == SI32_NULL_PTR) || (bytes_read == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    result = 0U;
    i = (si32_t)0;
    shift = 0U;
    while(i < buffer_size)
    {
        si32_u8_t b = buffer[i];
        si32_u32_t chunk = (si32_u32_t)0U;
        i++;
        chunk = (si32_u32_t)b & 0x7FU;
        result |= chunk << shift;
        shift += 7U;
        if((b & 0x80U) == 0U)
        {
            *value = (si32_t)result;
            *bytes_read = i;
            return SI32_SUCCESS;
        }

        if(shift >= 35U)
        {
            return SI32_ERROR_OVERFLOW;
        }
    }

    return SI32_ERROR_TRUNCATED;
}

si32_error_t si32_ser_varint_decode_si32_f(const si32_u8_t* const buffer, const si32_t buffer_size, si32_t* const value,
                                           si32_t* const bytes_read)
{
    si32_error_t err = SI32_SUCCESS;
    if(buffer == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(bytes_read == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    err = si32_ser_varint_decode_u32_f(buffer, buffer_size, value, bytes_read);
    if(err != SI32_SUCCESS)
    {
        return err;
    }

    *value = si32_ser_zigzag_decode_f(*value);
    return SI32_SUCCESS;
}

si32_error_t si32_ser_bitstream_get_f(const si32_u8_t* const data, const si32_t bit_count, const si32_t bit_offset,
                                      const si32_t width, si32_t* const result)
{
    si32_u32_t bit_count_u = (si32_u32_t)0U;
    si32_u32_t bit_offset_u = (si32_u32_t)0U;
    si32_u32_t width_u = (si32_u32_t)0U;
    si32_u32_t r = (si32_u32_t)0U;
    si32_u32_t i = (si32_u32_t)0U;
    if((data == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((width < (si32_t)1) || (width > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if((bit_count < (si32_t)0) || (bit_offset < (si32_t)0))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    bit_count_u = (si32_u32_t)bit_count;
    bit_offset_u = (si32_u32_t)bit_offset;
    width_u = (si32_u32_t)width;
    if((bit_offset_u > bit_count_u) || (width_u > (bit_count_u - bit_offset_u)))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    r = 0U;
    for(i = 0U; i < width_u; i++)
    {
        si32_u32_t abs_bit = bit_offset_u + i;
        si32_u32_t bit_in_byte = abs_bit & 7U;
        si32_u32_t bit_shift = 7U - bit_in_byte;
        si32_u32_t out_shift = (width_u - 1U) - i;
        si32_u32_t byte_index = (si32_u32_t)0U;
        si32_u32_t byte_val = (si32_u32_t)0U;
        si32_u32_t bit_val = (si32_u32_t)0U;

        byte_index = abs_bit >> 3U;
        byte_val = (si32_u32_t)data[byte_index];
        bit_val = (byte_val >> bit_shift) & 1U;
        r |= bit_val << out_shift;
    }

    *result = si32_ser_from_u32_f(r);
    return SI32_SUCCESS;
}

si32_error_t si32_ser_bitstream_put_f(si32_u8_t* const data, const si32_t bit_count, const si32_t bit_offset,
                                      const si32_t width, const si32_t value)
{
    si32_u32_t bit_count_u = (si32_u32_t)0U;
    si32_u32_t bit_offset_u = (si32_u32_t)0U;
    si32_u32_t width_u = (si32_u32_t)0U;
    si32_u32_t i = (si32_u32_t)0U;
    if(data == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((width < (si32_t)1) || (width > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if((bit_count < (si32_t)0) || (bit_offset < (si32_t)0))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    bit_count_u = (si32_u32_t)bit_count;
    bit_offset_u = (si32_u32_t)bit_offset;
    width_u = (si32_u32_t)width;
    if((bit_offset_u > bit_count_u) || (width_u > (bit_count_u - bit_offset_u)))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    for(i = 0U; i < width_u; i++)
    {
        si32_u32_t abs_bit = bit_offset_u + i;
        si32_u32_t out_shift = (width_u - 1U) - i;
        si32_u32_t bit_in_byte = abs_bit & 7U;
        si32_u32_t shift = 7U - bit_in_byte;
        si32_u32_t byte_index = (si32_u32_t)0U;
        si32_u32_t bit_val = (si32_u32_t)0U;

        byte_index = abs_bit >> 3U;
        bit_val = ((si32_u32_t)value >> out_shift) & 1U;
        if(bit_val != 0U)
        {
            data[byte_index] |= (si32_u8_t)((si32_u8_t)1U << shift);
        }

        else
        {
            data[byte_index] &= (si32_u8_t)(~((si32_u8_t)1U << shift));
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_ser_packed_u32_get_be_f(const si32_u8_t* const data, const si32_t offset, si32_t* const result)
{
    si32_u32_t offset0_u = (si32_u32_t)0U;
    si32_u32_t offset1_u = (si32_u32_t)0U;
    si32_u32_t offset2_u = (si32_u32_t)0U;
    si32_u32_t offset3_u = (si32_u32_t)0U;
    if((data == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(offset < (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    offset0_u = (si32_u32_t)offset;
    if(offset0_u > 2147483644U)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    offset1_u = offset0_u + 1U;
    offset2_u = offset0_u + 2U;
    offset3_u = offset0_u + 3U;

    *result = si32_ser_from_u32_f(((si32_u32_t)data[offset0_u] << 24U) | ((si32_u32_t)data[offset1_u] << 16U)
                                  | ((si32_u32_t)data[offset2_u] << 8U) | (si32_u32_t)data[offset3_u]);
    return SI32_SUCCESS;
}

si32_error_t si32_ser_packed_u32_put_be_f(si32_u8_t* const data, const si32_t offset, const si32_t value)
{
    si32_u32_t offset0_u = (si32_u32_t)0U;
    si32_u32_t offset1_u = (si32_u32_t)0U;
    si32_u32_t offset2_u = (si32_u32_t)0U;
    si32_u32_t offset3_u = (si32_u32_t)0U;
    if(data == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(offset < (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    offset0_u = (si32_u32_t)offset;
    if(offset0_u > 2147483644U)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    offset1_u = offset0_u + 1U;
    offset2_u = offset0_u + 2U;
    offset3_u = offset0_u + 3U;

    data[offset0_u] = (si32_u8_t)((si32_u32_t)value >> 24U);
    data[offset1_u] = (si32_u8_t)((si32_u32_t)value >> 16U);
    data[offset2_u] = (si32_u8_t)((si32_u32_t)value >> 8U);
    data[offset3_u] = (si32_u8_t)((si32_u32_t)value);
    return SI32_SUCCESS;
}

si32_error_t si32_ser_tlv_next_f(const si32_u8_t* const buffer, const si32_t buffer_size, const si32_t offset,
                                 si32_t* const type, si32_t* const length, si32_t* const value_offset,
                                 si32_t* const next_offset)
{
    si32_u32_t buffer_size_u = (si32_u32_t)0U;
    si32_u32_t offset_u = (si32_u32_t)0U;
    si32_u32_t remaining = (si32_u32_t)0U;
    if((buffer == SI32_NULL_PTR) || (type == SI32_NULL_PTR) || (length == SI32_NULL_PTR)
       || (value_offset == SI32_NULL_PTR) || (next_offset == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((buffer_size < (si32_t)0) || (offset < (si32_t)0))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    buffer_size_u = (si32_u32_t)buffer_size;
    offset_u = (si32_u32_t)offset;
    if(offset_u > buffer_size_u)
    {
        return SI32_ERROR_TRUNCATED;
    }

    remaining = buffer_size_u - offset_u;
    if(remaining < 2U)
    {
        return SI32_ERROR_TRUNCATED;
    }

    *type = (si32_t)buffer[offset_u];
    *length = (si32_t)buffer[offset_u + 1U];
    *value_offset = offset + (si32_t)2;
    remaining -= 2U;
    if((si32_u32_t)*length > remaining)
    {
        return SI32_ERROR_TRUNCATED;
    }

    *next_offset = *value_offset + *length;
    return SI32_SUCCESS;
}

si32_error_t si32_ser_tlv_skip_f(const si32_u8_t* const buffer, const si32_t buffer_size, const si32_t offset,
                                 si32_t* const next_offset)
{
    si32_t t = (si32_t)0;
    si32_t l = (si32_t)0;
    si32_t vo = (si32_t)0;
    if(buffer == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(next_offset == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    return si32_ser_tlv_next_f(buffer, buffer_size, offset, &t, &l, &vo, next_offset);
}

si32_error_t si32_ser_bitstream_align_up_f(const si32_t bit_offset, const si32_t align_bits, si32_t* const result)
{
    si32_t rem = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(align_bits <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    rem = bit_offset % align_bits;
    *result = (rem == (si32_t)0) ? bit_offset : (bit_offset + align_bits - rem);
    return SI32_SUCCESS;
}

si32_error_t si32_ser_packed_field_get_f(const si32_u8_t* const data, const si32_t bit_count, const si32_t bit_offset,
                                         const si32_t width, const si32_bool_t is_signed, si32_t* const result)
{
    si32_error_t err = SI32_SUCCESS;
    si32_t raw = (si32_t)0;

    if(data == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    err = si32_ser_bitstream_get_f(data, bit_count, bit_offset, width, &raw);
    if(err != SI32_SUCCESS)
    {
        return err;
    }

    if(is_signed == SI32_TRUE)
    {
        /* sign-extend */
        si32_u32_t width_u = (si32_u32_t)width;
        si32_u32_t sign_bit = (si32_u32_t)1U << (width_u - 1U);
        if(((si32_u32_t)raw & sign_bit) != 0U)
        {
            si32_u32_t mask = ~((sign_bit << 1U) - 1U);
            raw = si32_ser_from_u32_f((si32_u32_t)raw | mask);
        }
    }

    *result = raw;
    return SI32_SUCCESS;
}

si32_error_t si32_ser_packed_field_put_f(si32_u8_t* const data, const si32_t bit_count, const si32_t bit_offset,
                                         const si32_t width, const si32_t value)
{
    if(data == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_ser_bitstream_put_f(data, bit_count, bit_offset, width, value);
}

si32_error_t si32_ser_varint_decode_bounded_f(const si32_u8_t* const buffer, const si32_t buffer_size,
                                              const si32_t max_value, si32_t* const value, si32_t* const bytes_read)
{
    si32_error_t err = SI32_SUCCESS;

    if(buffer == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(bytes_read == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    err = si32_ser_varint_decode_u32_f(buffer, buffer_size, value, bytes_read);
    if(err != SI32_SUCCESS)
    {
        return err;
    }

    if(*value > max_value)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_ser_checksum_window_update_f(const si32_t old_checksum, const si32_u8_t old_byte,
                                               const si32_u8_t new_byte, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = old_checksum - (si32_t)old_byte + (si32_t)new_byte;
    return SI32_SUCCESS;
}

si32_error_t si32_ser_le32_encode_f(const si32_t value, si32_u8_t* const buf)
{
    if(buf == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    buf[0] = (si32_u8_t)((si32_u32_t)value & 0xFFU);
    buf[1] = (si32_u8_t)(((si32_u32_t)value >> 8U) & 0xFFU);
    buf[2] = (si32_u8_t)(((si32_u32_t)value >> 16U) & 0xFFU);
    buf[3] = (si32_u8_t)(((si32_u32_t)value >> 24U) & 0xFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_ser_le32_decode_f(const si32_u8_t* const buf, si32_t* const result)
{
    if((buf == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_ser_from_u32_f((si32_u32_t)buf[0] | ((si32_u32_t)buf[1] << 8U) | ((si32_u32_t)buf[2] << 16U)
                                  | ((si32_u32_t)buf[3] << 24U));
    return SI32_SUCCESS;
}

si32_error_t si32_ser_le16_encode_f(const si32_t value, si32_u8_t* const buf)
{
    if(buf == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    buf[0] = (si32_u8_t)((si32_u32_t)value & 0xFFU);
    buf[1] = (si32_u8_t)(((si32_u32_t)value >> 8U) & 0xFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_ser_le16_decode_f(const si32_u8_t* const buf, si32_t* const result)
{
    if((buf == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_ser_from_u32_f((si32_u32_t)buf[0] | ((si32_u32_t)buf[1] << 8U));
    return SI32_SUCCESS;
}

si32_error_t si32_ser_additive_checksum_f(const si32_u8_t* const buf, const si32_t length, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_u32_t sum = (si32_u32_t)0U;
    if((buf == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    sum = 0U;
    for(i = (si32_t)0; i < length; i++)
    {
        sum += (si32_u32_t)buf[i];
    }

    *result = si32_ser_from_u32_f(sum & 0xFFU);
    return SI32_SUCCESS;
}
