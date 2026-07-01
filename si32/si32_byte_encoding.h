// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_byte_encoding.h
 * @brief BCD, CRC, Hamming, and hex/decimal string encoding.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Byte-level encoding, serialization, and numeric string conversion
 * helpers for protocol framing and data interchange.  This header
 * provides operations to:
 *
 *  - extract and replace individual bytes and nibbles within a 32-bit word;
 *  - serialize/deserialize 32-bit values to/from byte arrays in both
 *    little-endian and big-endian order;
 *  - convert between binary integers and packed BCD representation;
 *  - accumulate XOR checksums and single-byte CRC-32 update steps;
 *  - convert nibbles to lowercase hex characters and parse hex digits;
 *  - parse decimal digit strings to si32_t with overflow checking;
 *  - format si32_t values as decimal strings into caller-supplied buffers;
 *  - swap 16-bit halves within a 32-bit word;
 *  - convert between native, little-endian, and big-endian byte order.
 *
 * All serialization is endian-explicit: the caller selects LE or BE
 * regardless of the host byte order.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_BYTE_ENCODING_H
#define SI32_BYTE_ENCODING_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup byte_encoding Byte Encoding and Representation
 *  @brief Byte-level access, endian conversion, BCD, CRC, and string conversion.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_endian.h
 *  @see si32_serialization.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                    | Effect                       | Detection                                | Mitigation                               |
 *  |---------------------------------|------------------------------|------------------------------------------|------------------------------------------|
 *  | CRC polynomial mismatch         | Undetected data corruption   | Configuration-time polynomial validation | Named constants for standard polynomials |
 *  | BCD nibble exceeds 9            | Invalid digit produced       | Nibble range check on encode/decode      | Return SI32_ERROR_INVALID_ARGUMENT       |
 *  | NULL pointer passed             | No encoding performed        | NULL check at entry                      | Return SI32_ERROR_NULL_POINTER           |
 *  | Hamming syndrome miscalculation | Incorrect error-bit position | Unit test with all single-bit errors     | Full syndrome truth-table coverage       |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Functions operate on explicit byte-order conversions.
 *  - Compiler: ISO C99 conformant; no extensions required.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *  - CHAR_BIT == 8: required for correct byte-extraction, nibble-extraction, and endian-conversion operations.
 *  - Compiler flags: -std=c99 -Wall -Wextra -Werror -Wconversion -Wsign-conversion.
 *
 *  @{
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 */
/* clang-format on */

/**
 * @brief Extract a single byte from a 32-bit value.
 *
 * Extracts byte at position index via (value >> (index * 8)) & 0xFF.
 *
 * @param[in]  value  Source value.
 * @param[in]  index  Byte index (0 = least significant, 3 = most significant); if index < 0 or index > 3, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the extracted byte; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (index < 0 or index > 3).
 * @post On success, *result contains the extracted byte value.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_byte_get_f(const si32_t value, const si32_t index, si32_u8_t* const result);

/**
 * @brief Replace a single byte in a 32-bit value.
 *
 * Clears the target byte position and ORs in the replacement byte.
 *
 * @param[in]  value  Original value.
 * @param[in]  index  Byte index (0 = least significant, 3 = most significant); if index < 0 or index > 3, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  byte   Replacement byte.
 * @param[out] result Pointer to store the modified value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (index < 0 or index > 3).
 * @post On success, *result contains the value with the specified byte replaced.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_002}
 */
si32_error_t si32_byt_byte_set_f(const si32_t value, const si32_t index, const si32_u8_t byte, si32_t* const result);

/**
 * @brief Serialize a 32-bit value to 4 bytes in little-endian order.
 *
 * Stores the individual bytes of the 32-bit value into the output buffer
 * with the least-significant byte first.
 *
 * @param[in]  value Source value.
 * @param[out] bytes Output buffer (must be at least 4 bytes); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, bytes contains the 4-byte little-endian serialization.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_003}
 */
si32_error_t si32_byt_to_le_bytes_f(const si32_t value, si32_u8_t bytes[4]);

/**
 * @brief Serialize a 32-bit value to 4 bytes in big-endian order.
 *
 * Stores the individual bytes of the 32-bit value into the output buffer
 * with the most-significant byte first.
 *
 * @param[in]  value Source value.
 * @param[out] bytes Output buffer (must be at least 4 bytes); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, bytes contains the 4-byte big-endian serialization.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_004}
 */
si32_error_t si32_byt_to_be_bytes_f(const si32_t value, si32_u8_t bytes[4]);

/**
 * @brief Deserialize 4 little-endian bytes to a 32-bit value.
 *
 * Assembles four bytes from the input buffer into a 32-bit integer,
 * interpreting the first byte as the least-significant.
 *
 * @param[in]  bytes  Input buffer (must be at least 4 bytes).
 * @param[out] result Pointer to store the deserialized value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *result contains the deserialized 32-bit value.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_le_bytes_f(const si32_u8_t bytes[4], si32_t* const result);

/**
 * @brief Deserialize 4 big-endian bytes to a 32-bit value.
 *
 * Assembles four bytes from the input buffer into a 32-bit integer,
 * interpreting the first byte as the most-significant.
 *
 * @param[in]  bytes  Input buffer (must be at least 4 bytes).
 * @param[out] result Pointer to store the deserialized value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *result contains the deserialized 32-bit value.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_be_bytes_f(const si32_u8_t bytes[4], si32_t* const result);

/**
 * @brief Convert a non-negative integer to packed BCD representation.
 *
 * Packs each decimal digit into a 4-bit nibble via repeated
 * modulo-10 extraction.
 *
 * @param[in]  value  Non-negative value (0..99999999 for 32-bit BCD); if value < 0, returns SI32_ERROR_DOMAIN; if value > 99999999, returns SI32_ERROR_OVERFLOW.
 * @param[out] result Pointer to store the BCD-encoded value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (value < 0),
 *         or SI32_ERROR_OVERFLOW (value too large for packed BCD in 32 bits).
 * @post On success, *result contains the packed BCD representation.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_to_bcd_f(const si32_t value, si32_t* const result);

/**
 * @brief Convert a packed BCD value back to binary integer.
 *
 * Unpacks each nibble and accumulates via positional powers of 10.
 * Returns SI32_ERROR_INVALID_FORMAT if any nibble exceeds 9.
 *
 * @param[in]  value  BCD-encoded value (each nibble must be 0..9).
 * @param[out] result Pointer to store the decoded integer; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_FORMAT
 *         (nibble > 9).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *result contains the decoded integer.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_bcd_f(const si32_t value, si32_t* const result);

/**
 * @brief Extract a 4-bit nibble from a 32-bit value.
 *
 * Extracts nibble at position index via (value >> (index * 4)) & 0xF.
 *
 * @param[in]  value  Source value.
 * @param[in]  index  Nibble index (0 = least significant, 7 = most significant); if index < 0 or index > 7, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the nibble value (0..15); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (index < 0 or index > 7).
 * @post On success, *result contains the extracted nibble (0..15).
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_nibble_get_f(const si32_t value, const si32_t index, si32_t* const result);

/**
 * @brief Replace a 4-bit nibble in a 32-bit value.
 *
 * Clears the target nibble position and ORs in the replacement nibble.
 *
 * @param[in]  value  Original value.
 * @param[in]  index  Nibble index (0 = least significant, 7 = most significant); if index < 0 or index > 7, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  nibble Replacement nibble (0..15); if nibble < 0 or nibble > 15, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result Pointer to store the modified value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_INVALID_ARGUMENT (nibble > 15).
 * @post On success, *result contains the value with the specified nibble replaced.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_nibble_set_f(const si32_t value, const si32_t index, const si32_t nibble, si32_t* const result);

/**
 * @brief XOR-accumulate checksum: a ^ b.
 *
 * Computes the bitwise exclusive-OR of two values in unsigned
 * arithmetic and converts back to signed representation.
 *
 * @param[in] a Accumulator.
 * @param[in] b New data word.
 * @return a ^ b.
 * @req{BYT_001}
 */
SI32_ATTR_CONST si32_t si32_byt_checksum_xor_f(const si32_t a, const si32_t b);

/**
 * @brief Single-byte CRC-32 update step.
 *
 * Implements a step of CRC computation using polynomial division. The caller
 * manages the running CRC state across data segments.
 *
 * @param[in] crc  Current CRC value (initial: 0xFFFFFFFF or previous CRC).
 * @param[in] byte Input byte to process.
 * @return Updated CRC value.
 * @req{BYT_001}
 */
SI32_ATTR_CONST si32_t si32_byt_crc32_step_f(const si32_t crc, const si32_u8_t byte);

/**
 * @brief Convert a nibble value (0..15) to a lowercase hexadecimal character.
 *
 * Maps 0-9 to '0'-'9' and 10-15 to 'a'-'f'.
 *
 * @param[in]  nibble Value to convert (0..15); if nibble < 0 or nibble > 15, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the hex character ('0'..'9', 'a'..'f'); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (nibble < 0 or nibble > 15).
 * @post On success, *result contains the lowercase hex character.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_to_hex_char_f(const si32_t nibble, char* const result);

/**
 * @brief Parse a hexadecimal character to its numeric value.
 *
 * Maps '0'-'9' to 0-9 and 'a'-'f'/'A'-'F' to 10-15.
 *
 * @param[in]  c      Hex character ('0'..'9', 'a'..'f', 'A'..'F').
 * @param[out] result Pointer to store the numeric value (0..15); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_FORMAT.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *result contains the numeric value (0..15).
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_hex_char_f(const char c, si32_t* const result);

/**
 * @brief Parse a decimal string to si32_t with overflow and format checking.
 *
 * Parses a NUL-terminated decimal string character-by-character with
 * optional leading sign and overflow detection.
 *
 * @param[in]  str    Null-terminated decimal string (optional leading '-' or '+').
 * @param[out] result Pointer to store the parsed value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_INVALID_ARGUMENT.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @note Complexity: O(string length).
 * @post On success, *result contains the parsed integer value.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_str_f(const char* const str, si32_t* const result);

/**
 * @brief Write decimal string representation of a value to a buffer.
 *
 * Emits digits in reverse order via modulo-10 extraction, then reverses
 * the buffer. Handles negative values with a leading '-'.
 *
 * @param[in]  value    Value to convert.
 * @param[out] buf      Output buffer (must be at least 12 bytes for "-2147483648\0"); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[in]  buf_size Size of the output buffer; if too small, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] len      Pointer to store the number of characters written (excluding '\0'); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_INVALID_ARGUMENT.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, buf and *len contain the string and its length.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_to_str_f(const si32_t value, char* const buf, const si32_t buf_size, si32_t* const len);

/**
 * @brief Convert a value from assumed little-endian layout to native byte order.
 *
 * On big-endian platforms this reverses the byte order; on little-endian
 * platforms this is a no-op. The function provides a portable abstraction
 * for endianness conversion.
 *
 * @param[in] a Little-endian value.
 * @return Value in native byte order.
 * @req{BYT_001}
 */
SI32_ATTR_CONST si32_t si32_byt_to_native_le_f(const si32_t a);

/**
 * @brief Convert a value from assumed big-endian layout to native byte order.
 *
 * On little-endian platforms this reverses the byte order; on big-endian
 * platforms this is a no-op. The function provides a portable abstraction
 * for endianness conversion.
 *
 * @param[in] a Big-endian value.
 * @return Value in native byte order.
 * @req{BYT_001}
 */
SI32_ATTR_CONST si32_t si32_byt_to_native_be_f(const si32_t a);

/**
 * @brief Convert a value from native byte order to little-endian layout.
 *
 * On big-endian platforms this reverses the byte order; on little-endian
 * platforms this is a no-op. The function provides a portable abstraction
 * for endianness conversion.
 *
 * @param[in] a Native value.
 * @return Value in little-endian byte order.
 * @req{BYT_001}
 */
SI32_ATTR_CONST si32_t si32_byt_from_native_le_f(const si32_t a);

/**
 * @brief Convert a value from native byte order to big-endian layout.
 *
 * On little-endian platforms this reverses the byte order; on big-endian
 * platforms this is a no-op. The function provides a portable abstraction
 * for endianness conversion.
 *
 * @param[in] a Native value.
 * @return Value in big-endian byte order.
 * @req{BYT_001}
 */
SI32_ATTR_CONST si32_t si32_byt_from_native_be_f(const si32_t a);

/**
 * @brief Swap the two 16-bit halves within the 32-bit word.
 *
 * Exchanges the upper and lower 16-bit halves of the input value via
 * ((a << 16) | ((si32_u32_t)a >> 16)).
 *
 * @param[in] a Value whose halves to swap.
 * @return Value with upper and lower 16-bit halves exchanged.
 * @req{BYT_001}
 */
SI32_ATTR_CONST si32_t si32_byt_swap_16_f(const si32_t a);

/**
 * @brief Parse a string as a signed integer in a given base (2..36).
 *
 * Parses a NUL-terminated string character-by-character in the given radix
 * with sign handling and overflow detection.
 *
 * @param[in]  str    Null-terminated string (can start with '-' or '+').
 * @param[in]  base   Radix (2..36); if base < 2 or base > 36, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result Pointer to store the parsed value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT
 *         (bad base or invalid characters), or SI32_ERROR_OVERFLOW.
 * @note Complexity: O(string length).
 * @post On success, *result contains the parsed value.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_str_base_f(const char* const str, const si32_t base, si32_t* const result);

/**
 * @brief Write string representation of a value in a given base (2..36).
 *
 * Emits digits in reverse order via modulo-base extraction, then reverses
 * the buffer. Uses lowercase for digits above 9.
 *
 * @param[in]  value    Value to convert.
 * @param[in]  base     Radix (2..36); if base < 2 or base > 36, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] buf      Output buffer; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[in]  buf_size Size of the output buffer; if too small, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] len      Pointer to store the number of characters written; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT
 *         (bad base), or SI32_ERROR_OUT_OF_RANGE (buffer too small).
 * @post On success, buf and *len contain the string and its length.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_to_str_base_f(const si32_t value, const si32_t base, char* const buf, const si32_t buf_size,
                                    si32_t* const len);

/**
 * @brief Parse a hexadecimal string (with optional "0x"/"0X" prefix).
 *
 * Strips optional "0x"/"0X" prefix, then delegates to
 * si32_byt_from_str_base_f with base 16.
 *
 * @param[in]  str    Null-terminated hex string.
 * @param[out] result Pointer to store the parsed value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @note Complexity: O(string length).
 * @post On success, *result contains the parsed value.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_str_hex_f(const char* const str, si32_t* const result);

/**
 * @brief Parse a binary string (with optional "0b"/"0B" prefix).
 *
 * Strips optional "0b"/"0B" prefix, then delegates to
 * si32_byt_from_str_base_f with base 2.
 *
 * @param[in]  str    Null-terminated binary string.
 * @param[out] result Pointer to store the parsed value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @note Complexity: O(string length).
 * @post On success, *result contains the parsed value.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_str_bin_f(const char* const str, si32_t* const result);

/**
 * @brief Write hexadecimal string representation (lowercase, no prefix).
 *
 * Delegates to si32_byt_to_str_base_f with base 16.
 *
 * @param[in]  value    Value to convert.
 * @param[out] buf      Output buffer (must hold at least 9 bytes for 8 hex digits + '\0'); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[in]  buf_size Size of the output buffer; if buf_size < 9, returns SI32_ERROR_OUT_OF_RANGE.
 * @note Output uses lowercase hex digits.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE
 *         (buffer too small).
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, buf contains the hex string.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_to_str_hex_f(const si32_t value, char* const buf, const si32_t buf_size);

/**
 * @brief Write binary string representation (no prefix).
 *
 * Delegates to si32_byt_to_str_base_f with base 2.
 *
 * @param[in]  value    Value to convert.
 * @param[out] buf      Output buffer (must hold at least 33 bytes for 32 digits + '\0'); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[in]  buf_size Size of the output buffer; if buf_size < 33, returns SI32_ERROR_OUT_OF_RANGE.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE
 *         (buffer too small).
 * @post On success, buf contains the binary string.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_to_str_bin_f(const si32_t value, char* const buf, const si32_t buf_size);

/**
 * @brief Count the number of digits needed to represent a value in a given base.
 *
 * Converts to unsigned magnitude, then repeatedly divides by the base
 * until the quotient reaches zero, counting iterations (minimum 1).
 *
 * @param[in] value Value (sign is ignored; uses absolute value).
 * @param[in] base  Radix (must be >= 2).
 * @return Number of digits (at least 1).
 * @req{BYT_001}
 */
SI32_ATTR_CONST si32_t si32_byt_count_digits_base_f(const si32_t value, const si32_t base);

/**
 * @brief Luhn algorithm accumulation step for check-digit validation.
 *
 * Doubles the digit when position is even; if the doubled result exceeds
 * 9, subtracts 9. Adds the processed digit to the running sum.
 *
 * @param[in] sum      Running sum accumulator.
 * @param[in] digit    Current digit (0..9).
 * @param[in] position Position index (0-based from right; even positions are doubled).
 * @return Updated accumulator value.
 * @req{BYT_001}
 */
SI32_ATTR_CONST si32_t si32_byt_luhn_step_f(const si32_t sum, const si32_t digit, const si32_t position);

/**
 * @brief Hamming(7,4) encode: map 4 data bits (0..15) to a 7-bit codeword.
 *
 * Extracts 4 data bits and computes 3 parity bits via XOR gates,
 * then packs all 7 bits into the canonical Hamming(7,4) codeword layout.
 *
 * @param[in] nibble Data nibble (bits 0..3 used).
 * @return 7-bit Hamming codeword.
 * @req{BYT_001}
 */
SI32_ATTR_CONST si32_t si32_byt_hamming_encode_7_4_f(const si32_t nibble);

/**
 * @brief Hamming(7,4) decode with single-error correction.
 *
 * Computes the syndrome via parity checks, corrects single-bit errors
 * if present, and extracts the 4 data bits from the corrected codeword.
 *
 * @param[in]  code  7-bit codeword.
 * @param[out] data  Pointer to store the corrected 4-bit data; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[out] error Pointer to store 1 if an error was corrected, 0 otherwise; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *data and *error contain the decoded values.
 * @post On any error return, *data and *error are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_hamming_decode_7_4_f(const si32_t code, si32_t* const data, si32_t* const error);

/**
 * @brief Compute parity bit of a single byte (0 or 1).
 *
 * Folds the low 8 bits by cascading XOR-shifts (>> 4, >> 2, >> 1)
 * and extracts the final parity from bit 0.
 *
 * @param[in] byte Input byte (bits 0..7 used).
 * @return 0 if even number of set bits, 1 if odd.
 * @req{BYT_001}
 */
SI32_ATTR_CONST si32_t si32_byt_parity_byte_f(const si32_t byte);

/**
 * @brief Parse octal string (optional "0o"/"0O" prefix) to si32_t.
 *
 * Strips optional "0o"/"0O" prefix, then delegates to
 * si32_byt_from_str_base_f with base 8.
 *
 * @param[in]  str    NUL-terminated octal string.
 * @param[out] result Pointer to store the parsed value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         or SI32_ERROR_OVERFLOW.
 * @note Complexity: O(string length).
 * @post On success, *result contains the parsed value.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_str_oct_f(const char* const str, si32_t* const result);

/**
 * @brief Write octal string representation (no prefix).
 *
 * Delegates to si32_byt_to_str_base_f with base 8.
 *
 * @param[in]  value    Value to convert.
 * @param[out] buf      Output buffer; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[in]  buf_size Size of the output buffer; if too small, returns SI32_ERROR_OUT_OF_RANGE.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_INVALID_ARGUMENT.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, buf contains the octal string.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_to_str_oct_f(const si32_t value, char* const buf, const si32_t buf_size);

/**
 * @brief Parse decimal string with explicit length (no NUL terminator required).
 *
 * Delegates to si32_byt_from_str_base_n_f with base 10.
 *
 * @param[in]  str    Input string (not necessarily NUL-terminated).
 * @param[in]  len    Number of characters to parse.
 * @param[out] result Pointer to store the parsed value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         or SI32_ERROR_OVERFLOW.
 * @note Complexity: O(len).
 * @post On success, *result contains the parsed value.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_str_n_f(const char* const str, const si32_t len, si32_t* const result);

/**
 * @brief Parse string with explicit length in a given base (no NUL required).
 *
 * Parses len characters in the given radix with sign handling and
 * overflow detection via 64-bit intermediate.
 *
 * @param[in]  str    Input string (not necessarily NUL-terminated).
 * @param[in]  len    Number of characters to parse.
 * @param[in]  base   Numeric base (2-36); if base < 2 or base > 36, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result Pointer to store the parsed value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         or SI32_ERROR_OVERFLOW.
 * @note Complexity: O(len).
 * @post On success, *result contains the parsed value.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_str_base_n_f(const char* const str, const si32_t len, const si32_t base,
                                        si32_t* const result);

/**
 * @brief Check if all nibbles in the value are valid BCD digits (0-9).
 *
 * Tests each 4-bit nibble (from LSB to MSB) and returns SI32_TRUE
 * when every nibble is in [0, 9].
 *
 * @param[in] value Value to check.
 * @return SI32_TRUE if valid BCD, SI32_FALSE otherwise.
 * @req{BYT_001}
 */
SI32_ATTR_CONST si32_bool_t si32_byt_is_valid_bcd_f(const si32_t value);

/**
 * @brief Convert nibble (0-15) to uppercase hex character ('0'-'9', 'A'-'F').
 *
 * Maps 0-9 to '0'-'9' and 10-15 to 'A'-'F'.
 *
 * @param[in]  nibble Value in range 0-15; if nibble < 0 or nibble > 15, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result Pointer to store the character (as si32_t); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT
 *         (nibble < 0 or nibble > 15).
 * @post On success, *result contains the uppercase hex character.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_to_hex_char_upper_f(const si32_t nibble, si32_t* const result);

/**
 * @brief Write uppercase hexadecimal string (no prefix).
 *
 * Delegates to si32_byt_to_str_base_f with base 16 and converts
 * lowercase hex digits to uppercase.
 *
 * @param[in]  value    Value to convert.
 * @param[out] buf      Output buffer (must hold at least 9 bytes); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[in]  buf_size Size of the output buffer; if buf_size < 9, returns SI32_ERROR_OUT_OF_RANGE.
 * @note Output uses uppercase hex digits ('A'-'F').
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE
 *         (buffer too small).
 * @post On success, buf contains the uppercase hex string.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_to_str_hex_upper_f(const si32_t value, char* const buf, const si32_t buf_size);

/**
 * @brief Deserialize 3 little-endian bytes into the low 24 bits of si32_t.
 *
 * Assembles three bytes from the input buffer into the low 24 bits of a
 * 32-bit integer, interpreting the first byte as the least-significant.
 * The upper byte of the result is zero.
 *
 * @param[in]  bytes  Input 3-byte buffer; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[out] result Pointer to store the decoded value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *result contains the 24-bit value (zero-extended to 32 bits).
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_le24_f(const si32_u8_t bytes[3], si32_t* const result);

/**
 * @brief Deserialize 3 big-endian bytes into the low 24 bits of si32_t.
 *
 * Assembles three bytes from the input buffer into the low 24 bits of a
 * 32-bit integer, interpreting the first byte as the most-significant.
 * The upper byte of the result is zero.
 *
 * @param[in]  bytes  Input 3-byte buffer; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[out] result Pointer to store the decoded value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *result contains the 24-bit value (zero-extended to 32 bits).
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_from_be24_f(const si32_u8_t bytes[3], si32_t* const result);

/**
 * @brief Serialize the low 24 bits of a value to little-endian byte order.
 *
 * Writes the lowest three bytes of the value into the output buffer with
 * the least-significant byte first. The upper byte of the input is ignored.
 *
 * @param[in]  value Value to encode.
 * @param[out] bytes Output 3-byte buffer; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, bytes contains the 3-byte little-endian serialization.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_to_le24_f(const si32_t value, si32_u8_t bytes[3]);

/**
 * @brief Serialize the low 24 bits of a value to big-endian byte order.
 *
 * Writes the lowest three bytes of the value into the output buffer with
 * the most-significant byte first. The upper byte of the input is ignored.
 *
 * @param[in]  value Value to encode.
 * @param[out] bytes Output 3-byte buffer; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, bytes contains the 3-byte big-endian serialization.
 * @post On any error return, output parameters are unchanged.
 * @req{BYT_001}
 */
si32_error_t si32_byt_to_be24_f(const si32_t value, si32_u8_t bytes[3]);

/** @} */

#endif /* SI32_BYTE_ENCODING_H */
