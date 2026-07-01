// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_byte_encoding.c
 * @brief Byte encoding, BCD, CRC, Hamming, string conversion.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_byte_encoding.h"
#include "si32_types.h"

/** @cond INTERNAL */


/* ---- helpers ------------------------------------------------------------- */

/* Is running platform little-endian? Detected at compile time via macro test. */
#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#define BYT_HOST_LE 1
#elif defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__)
#define BYT_HOST_LE 0
#else
/* Conservative: assume little-endian (most common embedded target) */
#define BYT_HOST_LE 1
#endif

/** @endcond */


SI32_ATTR_CONST static si32_t byt_u32_to_i32(const si32_u32_t value)
{
    return (si32_t)value;
}

SI32_ATTR_CONST static char byt_i32_to_char(const si32_t value)
{
    return (char)value;
}

/** @brief Byte-swap a 32-bit value (reverse byte order). */
SI32_ATTR_CONST static si32_t byt_bswap32(const si32_t v)
{
    const si32_u32_t u = (si32_u32_t)v;
    const si32_u32_t r =
        ((u & 0x000000FFU) << 24U) | ((u & 0x0000FF00U) << 8U) | ((u & 0x00FF0000U) >> 8U) | ((u & 0xFF000000U) >> 24U);
    return byt_u32_to_i32(r);
}

/* digit value for base conversion */
SI32_ATTR_CONST static si32_t byt_digit_val(const char c)
{
    if((c >= '0') && (c <= '9'))
    {
        si32_t digit = (si32_t)c - (si32_t)'0';
        return digit;
    }

    if((c >= 'a') && (c <= 'z'))
    {
        si32_t digit = ((si32_t)c - (si32_t)'a') + (si32_t)10;
        return digit;
    }

    if((c >= 'A') && (c <= 'Z'))
    {
        si32_t digit = ((si32_t)c - (si32_t)'A') + (si32_t)10;
        return digit;
    }

    return (si32_t)-1;
}

/** @brief Convert a digit value (0-15) to lowercase hex character. */
SI32_ATTR_CONST static char byt_digit_char(const si32_t d)
{
    if(d < (si32_t)10)
    {
        si32_t code = (si32_t)'0' + d;
        return byt_i32_to_char(code);
    }

    {
        si32_t code = ((si32_t)'a' + d) - (si32_t)10;
        return byt_i32_to_char(code);
    }
}

/** @brief Convert a digit value (0-15) to uppercase hex character. */
SI32_ATTR_CONST static char byt_digit_char_upper(const si32_t d)
{
    if(d < (si32_t)10)
    {
        si32_t code = (si32_t)'0' + d;
        return byt_i32_to_char(code);
    }

    {
        si32_t code = ((si32_t)'A' + d) - (si32_t)10;
        return byt_i32_to_char(code);
    }
}

static si32_error_t byt_check_str_parse_overflow(const si32_t acc, const si32_t sign, const si32_t base,
                                                 const si32_t digit)
{
    const si32_t i32_max_val = (si32_t)2147483647;
    const si32_t i32_min_val = (si32_t)(-2147483647 - 1);

    if(sign > (si32_t)0)
    {
        if(acc > (i32_max_val - digit) / base)
        {
            return SI32_ERROR_OVERFLOW;
        }
    }
    else
    {
        const si32_t limit = (si32_t)(-(i32_min_val / base) - 1);
        if(acc > limit)
        {
            return SI32_ERROR_OVERFLOW;
        }

        if((acc == limit) && (digit > -(i32_min_val % base)))
        {
            return SI32_ERROR_OVERFLOW;
        }
    }

    return SI32_SUCCESS;
}

/* ---- implementations ----------------------------------------------------- */

si32_error_t si32_byt_byte_get_f(const si32_t value, const si32_t index, si32_u8_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((index < (si32_t)0) || (index > (si32_t)3))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = (si32_u8_t)((si32_u32_t)value >> ((si32_u32_t)index * 8U));
    return SI32_SUCCESS;
}

si32_error_t si32_byt_byte_set_f(const si32_t value, const si32_t index, const si32_u8_t byte, si32_t* const result)
{
    si32_u32_t mask = (si32_u32_t)0U;
    si32_u32_t positioned_byte = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Rule 12.2: use compile-time constant shift counts per case to avoid * variable-count shifts. The default case
     * handles out-of-range index, * replacing the prior explicit range check. */
    switch(index)
    {
        case 0:
            mask = 0xFFFFFF00U;
            positioned_byte = (si32_u32_t)byte;
            break;
        case 1:
            mask = 0xFFFF00FFU;
            positioned_byte = (si32_u32_t)byte << 8U;
            break;
        case 2:
            mask = 0xFF00FFFFU;
            positioned_byte = (si32_u32_t)byte << 16U;
            break;
        case 3:
            mask = 0x00FFFFFFU;
            positioned_byte = (si32_u32_t)byte << 24U;
            break;
        default:
            return SI32_ERROR_OUT_OF_RANGE;
    }
    *result = byt_u32_to_i32(((si32_u32_t)value & mask) | positioned_byte);
    return SI32_SUCCESS;
}

si32_error_t si32_byt_to_le_bytes_f(const si32_t value, si32_u8_t bytes[4])
{
    const si32_u32_t u = (si32_u32_t)value;
    if(bytes == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    bytes[0] = (si32_u8_t)(u & 0xFFU);
    bytes[1] = (si32_u8_t)((u >> 8U) & 0xFFU);
    bytes[2] = (si32_u8_t)((u >> 16U) & 0xFFU);
    bytes[3] = (si32_u8_t)((u >> 24U) & 0xFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_byt_to_be_bytes_f(const si32_t value, si32_u8_t bytes[4])
{
    const si32_u32_t u = (si32_u32_t)value;
    if(bytes == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    bytes[0] = (si32_u8_t)((u >> 24U) & 0xFFU);
    bytes[1] = (si32_u8_t)((u >> 16U) & 0xFFU);
    bytes[2] = (si32_u8_t)((u >> 8U) & 0xFFU);
    bytes[3] = (si32_u8_t)(u & 0xFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_byt_from_le_bytes_f(const si32_u8_t bytes[4], si32_t* const result)
{
    if((bytes == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_u32_t value_u32 = (si32_u32_t)bytes[0] | ((si32_u32_t)bytes[1] << 8U) | ((si32_u32_t)bytes[2] << 16U)
                               | ((si32_u32_t)bytes[3] << 24U);
        *result = byt_u32_to_i32(value_u32);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_byt_from_be_bytes_f(const si32_u8_t bytes[4], si32_t* const result)
{
    if((bytes == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_u32_t value_u32 = ((si32_u32_t)bytes[0] << 24U) | ((si32_u32_t)bytes[1] << 16U)
                               | ((si32_u32_t)bytes[2] << 8U) | (si32_u32_t)bytes[3];
        *result = byt_u32_to_i32(value_u32);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_byt_to_bcd_f(const si32_t value, si32_t* const result)
{
    si32_t v = (si32_t)0;
    si32_t bcd = (si32_t)0;
    si32_u32_t shift = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(value > (si32_t)99999999)
    {
        return SI32_ERROR_OVERFLOW;
    }

    v = value;
    bcd = (si32_t)0;
    shift = 0U;
    while(v > (si32_t)0)
    {
        si32_t digit = v % (si32_t)10;
        si32_u32_t digit_u32 = (si32_u32_t)digit;
        si32_u32_t encoded = (si32_u32_t)bcd | (digit_u32 << shift);
        bcd = byt_u32_to_i32(encoded);
        v /= (si32_t)10;
        shift += 4U;
    }

    *result = bcd;
    return SI32_SUCCESS;
}

si32_error_t si32_byt_from_bcd_f(const si32_t value, si32_t* const result)
{
    si32_u32_t u = (si32_u32_t)0U;
    si32_t res = (si32_t)0;
    si32_t mul = (si32_t)0;
    si32_u32_t shift = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    u = (si32_u32_t)value;
    res = (si32_t)0;
    mul = (si32_t)1;
    for(shift = 0U; shift < 32U; shift += 4U)
    {
        const si32_u32_t nibble = (u >> shift) & 0xFU;
        if(nibble > 9U)
        {
            return SI32_ERROR_INVALID_FORMAT;
        }

        res += (si32_t)nibble * mul;
        mul *= (si32_t)10;
    }

    *result = res;
    return SI32_SUCCESS;
}

si32_error_t si32_byt_nibble_get_f(const si32_t value, const si32_t index, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((index < (si32_t)0) || (index > (si32_t)7))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    {
        si32_u32_t nibble_u32 = ((si32_u32_t)value >> ((si32_u32_t)index * 4U)) & 0xFU;
        *result = byt_u32_to_i32(nibble_u32);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_byt_nibble_set_f(const si32_t value, const si32_t index, const si32_t nibble, si32_t* const result)
{
    si32_u32_t shift = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((index < (si32_t)0) || (index > (si32_t)7))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if((nibble < (si32_t)0) || (nibble > (si32_t)15))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    shift = (si32_u32_t)index * 4U;
    {
        si32_u32_t updated = ((si32_u32_t)value & ~(0xFU << shift)) | ((si32_u32_t)nibble << shift);
        *result = byt_u32_to_i32(updated);
    }
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_byt_checksum_xor_f(const si32_t a, const si32_t b)
{
    si32_u32_t mixed = (si32_u32_t)a ^ (si32_u32_t)b;
    return byt_u32_to_i32(mixed);
}

SI32_ATTR_CONST si32_t si32_byt_crc32_step_f(const si32_t crc, const si32_u8_t byte)
{
    /* CRC-32/ISO-HDLC polynomial 0xEDB88320 (reversed) */
    si32_u32_t c = (si32_u32_t)crc ^ (si32_u32_t)byte;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 8U; i++)
    {
        c = (c & 1U) ? (0xEDB88320U ^ (c >> 1U)) : (c >> 1U);
    }

    return (si32_t)c;
}

si32_error_t si32_byt_to_hex_char_f(const si32_t nibble, char* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((nibble < (si32_t)0) || (nibble > (si32_t)15))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = byt_digit_char(nibble);
    return SI32_SUCCESS;
}

si32_error_t si32_byt_from_hex_char_f(const char c, si32_t* const result)
{
    si32_t v = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    v = byt_digit_val(c);
    if((v < (si32_t)0) || (v > (si32_t)15))
    {
        return SI32_ERROR_INVALID_FORMAT;
    }

    *result = v;
    return SI32_SUCCESS;
}

si32_error_t si32_byt_from_str_f(const char* const str, si32_t* const result)
{
    if(str == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_byt_from_str_base_f(str, (si32_t)10, result);
}

si32_error_t si32_byt_to_str_f(const si32_t value, char* const buf, const si32_t buf_size, si32_t* const len)
{
    if(buf == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(len == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_byt_to_str_base_f(value, (si32_t)10, buf, buf_size, len);
}

SI32_ATTR_CONST si32_t si32_byt_to_native_le_f(const si32_t a)
{
#if BYT_HOST_LE
    return a;
#else
    return byt_bswap32(a);
#endif
}

SI32_ATTR_CONST si32_t si32_byt_to_native_be_f(const si32_t a)
{
#if BYT_HOST_LE
    return byt_bswap32(a);
#else
    return a;
#endif
}

SI32_ATTR_CONST si32_t si32_byt_from_native_le_f(const si32_t a)
{
#if BYT_HOST_LE
    return a;
#else
    return byt_bswap32(a);
#endif
}

SI32_ATTR_CONST si32_t si32_byt_from_native_be_f(const si32_t a)
{
#if BYT_HOST_LE
    return byt_bswap32(a);
#else
    return a;
#endif
}

SI32_ATTR_CONST si32_t si32_byt_swap_16_f(const si32_t a)
{
    const si32_u32_t u = (si32_u32_t)a;
    si32_u32_t swapped = ((u & 0x0000FFFFU) << 16U) | ((u & 0xFFFF0000U) >> 16U);
    return byt_u32_to_i32(swapped);
}

si32_error_t si32_byt_from_str_base_f(const char* const str, const si32_t base, si32_t* const result)
{
    const char* p;
    si32_t sign = (si32_t)0;
    si32_t acc = (si32_t)0;
    si32_t d = (si32_t)0;
    if((str == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((base < (si32_t)2) || (base > (si32_t)36))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    p = str;
    sign = (si32_t)1;
    if(*p == '-')
    {
        sign = (si32_t)-1;
        p++;
    }

    else if(*p == '+')
    {
        p++;
    }
    else
    { /* no action required */
    }

    if(*p == '\0')
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    acc = (si32_t)0;
    while(*p != '\0')
    {
        d = byt_digit_val(*p);
        if((d < (si32_t)0) || (d >= base))
        {
            return SI32_ERROR_INVALID_ARGUMENT;
        }

        {
            si32_error_t overflow_err = byt_check_str_parse_overflow(acc, sign, base, d);
            if(overflow_err != SI32_SUCCESS)
            {
                return overflow_err;
            }
        }

        acc = (acc * base) + d;
        p++;
    }

    *result = sign * acc;
    return SI32_SUCCESS;
}

si32_error_t si32_byt_to_str_base_f(const si32_t value, const si32_t base, char* const buf, const si32_t buf_size,
                                    si32_t* const len)
{
    /* Work with magnitude, then reverse */
    char tmp[34]; /* up to 32 binary digits + sign + nul */
    si32_t pos = (si32_t)0;
    si32_t neg = (si32_t)0;
    si32_t v = (si32_t)0;
    si32_t out_len = (si32_t)0;
    si32_t i = (si32_t)0;
    if((buf == SI32_NULL_PTR) || (len == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((base < (si32_t)2) || (base > (si32_t)36))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(buf_size <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    neg = (value < (si32_t)0) ? (si32_t)1 : (si32_t)0;
    /* Use unsigned arithmetic to handle INT_MIN */
    {
        si32_u32_t uv = neg ? ((~(si32_u32_t)value) + 1U) : (si32_u32_t)value;
        pos = (si32_t)0;
        if(uv == 0U)
        {
            tmp[pos] = '0';
            pos++;
        }

        else
        {
            while(uv > 0U)
            {
                si32_u32_t rem = uv % (si32_u32_t)base;
                tmp[pos] = byt_digit_char(byt_u32_to_i32(rem));
                pos++;
                uv /= (si32_u32_t)base;
            }
        }
    }

    v = pos; /* length of digit string */
    out_len = v + neg;
    if(out_len >= buf_size)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    i = (si32_t)0;
    if(neg != 0)
    {
        buf[i] = '-';
        i++;
    }

    while(pos > (si32_t)0)
    {
        pos--;
        buf[i] = tmp[pos];
        i++;
    }

    buf[i] = '\0';
    *len = out_len;
    return SI32_SUCCESS;
}

si32_error_t si32_byt_from_str_hex_f(const char* const str, si32_t* const result)
{
    if((str == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((str[0] == '0') && ((str[1] == 'x') || (str[1] == 'X')))
    {
        return si32_byt_from_str_base_f(&str[2], (si32_t)16, result);
    }

    return si32_byt_from_str_base_f(str, (si32_t)16, result);
}

si32_error_t si32_byt_from_str_bin_f(const char* const str, si32_t* const result)
{
    if((str == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((str[0] == '0') && ((str[1] == 'b') || (str[1] == 'B')))
    {
        return si32_byt_from_str_base_f(&str[2], (si32_t)2, result);
    }

    return si32_byt_from_str_base_f(str, (si32_t)2, result);
}

si32_error_t si32_byt_to_str_hex_f(const si32_t value, char* const buf, const si32_t buf_size)
{
    /* 8 hex digits + nul = 9 bytes min */
    si32_u32_t u = (si32_u32_t)0U;
    si32_t i = (si32_t)0;
    if(buf == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(buf_size < (si32_t)9)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    u = (si32_u32_t)value;
    for(i = (si32_t)7; i >= (si32_t)0; i--)
    {
        si32_u32_t nibble_u32 = u & 0xFU;
        buf[i] = byt_digit_char(byt_u32_to_i32(nibble_u32));
        u >>= 4U;
    }

    buf[8] = '\0';
    return SI32_SUCCESS;
}

si32_error_t si32_byt_to_str_bin_f(const si32_t value, char* const buf, const si32_t buf_size)
{
    si32_u32_t u = (si32_u32_t)0U;
    si32_t i = (si32_t)0;
    if(buf == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(buf_size < (si32_t)33)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    u = (si32_u32_t)value;
    for(i = (si32_t)31; i >= (si32_t)0; i--)
    {
        buf[i] = (char)('0' + (u & 1U));
        u >>= 1U;
    }

    buf[32] = '\0';
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_byt_count_digits_base_f(const si32_t value, const si32_t base)
{
    si32_u32_t u = (si32_u32_t)0U;
    si32_t count = (si32_t)0;
    if(base < (si32_t)2)
    {
        return (si32_t)1;
    }

    u = (value < (si32_t)0) ? ((~(si32_u32_t)value) + 1U) : (si32_u32_t)value;
    if(u == 0U)
    {
        return (si32_t)1;
    }

    count = (si32_t)0;
    while(u > 0U)
    {
        u /= (si32_u32_t)base;
        count++;
    }

    return count;
}

SI32_ATTR_CONST si32_t si32_byt_luhn_step_f(const si32_t sum, const si32_t digit, const si32_t position)
{
    si32_t d = digit;
    if((position % 2) == 0)
    {
        d *= 2;
        if(d > 9)
        {
            d -= 9;
        }
    }

    return sum + d;
}

SI32_ATTR_CONST si32_t si32_byt_hamming_encode_7_4_f(const si32_t nibble)
{
    /* Hamming(7,4): data bits d0..d3, parity bits p0,p1,p3 at positions 1,2,4 */
    const si32_u32_t d = (si32_u32_t)nibble & 0xFU;
    const si32_u32_t d0 = (d >> 0U) & 1U;
    const si32_u32_t d1 = (d >> 1U) & 1U;
    const si32_u32_t d2 = (d >> 2U) & 1U;
    const si32_u32_t d3 = (d >> 3U) & 1U;
    const si32_u32_t p0 = d0 ^ d1 ^ d3;
    const si32_u32_t p1 = d0 ^ d2 ^ d3;
    const si32_u32_t p2 = d1 ^ d2 ^ d3;
    si32_u32_t code = (p0) | (p1 << 1U) | (d0 << 2U) | (p2 << 3U) | (d1 << 4U) | (d2 << 5U) | (d3 << 6U);
    return byt_u32_to_i32(code);
}

si32_error_t si32_byt_hamming_decode_7_4_f(const si32_t code, si32_t* const data, si32_t* const error)
{
    si32_u32_t c = (si32_u32_t)0U;
    si32_u32_t s = (si32_u32_t)0U;
    si32_u32_t b0 = (si32_u32_t)0U;
    si32_u32_t b1 = (si32_u32_t)0U;
    si32_u32_t b2 = (si32_u32_t)0U;
    si32_u32_t b3 = (si32_u32_t)0U;
    si32_u32_t b4 = (si32_u32_t)0U;
    si32_u32_t b5 = (si32_u32_t)0U;
    si32_u32_t b6 = (si32_u32_t)0U;
    if((data == SI32_NULL_PTR) || (error == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    c = (si32_u32_t)code & 0x7FU;
    b0 = (c >> 0U) & 1U;
    b1 = (c >> 1U) & 1U;
    b2 = (c >> 2U) & 1U;
    b3 = (c >> 3U) & 1U;
    b4 = (c >> 4U) & 1U;
    b5 = (c >> 5U) & 1U;
    b6 = (c >> 6U) & 1U;
    s = (b0 ^ b2 ^ b4 ^ b6) | ((b1 ^ b2 ^ b5 ^ b6) << 1U) | ((b3 ^ b4 ^ b5 ^ b6) << 2U);
    *error = (s != 0U) ? 1 : 0;
    if(s != 0U)
    {
        c ^= ((si32_u32_t)1U << (s - 1U));
    }

    {
        si32_u32_t decoded =
            ((c >> 2U) & 1U) | (((c >> 4U) & 1U) << 1U) | (((c >> 5U) & 1U) << 2U) | (((c >> 6U) & 1U) << 3U);
        *data = byt_u32_to_i32(decoded);
    }
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_byt_parity_byte_f(const si32_t byte)
{
    si32_u32_t v = (si32_u32_t)byte & 0xFFU;
    v ^= v >> 4U;
    v ^= v >> 2U;
    v ^= v >> 1U;
    {
        si32_u32_t parity = v & 1U;
        return byt_u32_to_i32(parity);
    }
}

si32_error_t si32_byt_from_str_oct_f(const char* const str, si32_t* const result)
{
    if((str == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((str[0] == '0') && ((str[1] == 'o') || (str[1] == 'O')))
    {
        return si32_byt_from_str_base_f(&str[2], (si32_t)8, result);
    }

    return si32_byt_from_str_base_f(str, (si32_t)8, result);
}

si32_error_t si32_byt_to_str_oct_f(const si32_t value, char* const buf, const si32_t buf_size)
{
    si32_t dummy = (si32_t)0;
    if(buf == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    return si32_byt_to_str_base_f(value, (si32_t)8, buf, buf_size, &dummy);
}

si32_error_t si32_byt_from_str_n_f(const char* const str, const si32_t len, si32_t* const result)
{
    if(str == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_byt_from_str_base_n_f(str, len, (si32_t)10, result);
}

si32_error_t si32_byt_from_str_base_n_f(const char* const str, const si32_t len, const si32_t base,
                                        si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t sign = (si32_t)0;
    si32_t acc = (si32_t)0;
    si32_t d = (si32_t)0;
    si32_t start = (si32_t)0;
    if((str == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((base < (si32_t)2) || (base > (si32_t)36))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(len <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    sign = (si32_t)1;
    start = (si32_t)0;
    acc = (si32_t)0;
    if(str[0] == '-')
    {
        sign = (si32_t)-1;
        start = (si32_t)1;
    }

    else if(str[0] == '+')
    {
        start = (si32_t)1;
    }
    else
    { /* no action required */
    }

    for(i = start; i < len; i++)
    {
        d = byt_digit_val(str[i]);
        if((d < (si32_t)0) || (d >= base))
        {
            return SI32_ERROR_INVALID_ARGUMENT;
        }

        {
            si32_error_t overflow_err = byt_check_str_parse_overflow(acc, sign, base, d);
            if(overflow_err != SI32_SUCCESS)
            {
                return overflow_err;
            }
        }

        acc = (acc * base) + d;
    }

    *result = sign * acc;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_byt_is_valid_bcd_f(const si32_t value)
{
    si32_u32_t u = (si32_u32_t)value;
    si32_u32_t shift = (si32_u32_t)0U;
    for(shift = 0U; shift < 32U; shift += 4U)
    {
        if(((u >> shift) & 0xFU) > 9U)
        {
            return SI32_FALSE;
        }
    }

    return SI32_TRUE;
}

si32_error_t si32_byt_to_hex_char_upper_f(const si32_t nibble, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((nibble < (si32_t)0) || (nibble > (si32_t)15))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = (si32_t)byt_digit_char_upper(nibble);
    return SI32_SUCCESS;
}

si32_error_t si32_byt_to_str_hex_upper_f(const si32_t value, char* const buf, const si32_t buf_size)
{
    si32_u32_t u = (si32_u32_t)0U;
    si32_t i = (si32_t)0;
    if(buf == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(buf_size < (si32_t)9)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    u = (si32_u32_t)value;
    for(i = (si32_t)7; i >= (si32_t)0; i--)
    {
        si32_u32_t nibble_u32 = u & 0xFU;
        buf[i] = byt_digit_char_upper(byt_u32_to_i32(nibble_u32));
        u >>= 4U;
    }

    buf[8] = '\0';
    return SI32_SUCCESS;
}

si32_error_t si32_byt_from_le24_f(const si32_u8_t bytes[3], si32_t* const result)
{
    if((bytes == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_u32_t value_u32 = (si32_u32_t)bytes[0] | ((si32_u32_t)bytes[1] << 8U) | ((si32_u32_t)bytes[2] << 16U);
        *result = byt_u32_to_i32(value_u32);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_byt_from_be24_f(const si32_u8_t bytes[3], si32_t* const result)
{
    if((bytes == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_u32_t value_u32 = ((si32_u32_t)bytes[0] << 16U) | ((si32_u32_t)bytes[1] << 8U) | (si32_u32_t)bytes[2];
        *result = byt_u32_to_i32(value_u32);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_byt_to_le24_f(const si32_t value, si32_u8_t bytes[3])
{
    const si32_u32_t u = (si32_u32_t)value;
    if(bytes == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    bytes[0] = (si32_u8_t)(u & 0xFFU);
    bytes[1] = (si32_u8_t)((u >> 8U) & 0xFFU);
    bytes[2] = (si32_u8_t)((u >> 16U) & 0xFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_byt_to_be24_f(const si32_t value, si32_u8_t bytes[3])
{
    const si32_u32_t u = (si32_u32_t)value;
    if(bytes == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    bytes[0] = (si32_u8_t)((u >> 16U) & 0xFFU);
    bytes[1] = (si32_u8_t)((u >> 8U) & 0xFFU);
    bytes[2] = (si32_u8_t)(u & 0xFFU);
    return SI32_SUCCESS;
}
