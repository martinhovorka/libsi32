// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_convert.h
 * @brief Safe integer type conversions with range checking.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Safe integer type conversions with explicit range checking, saturation,
 * and wrapping semantics.  This header provides operations to:
 *
 *  - convert between si32_t and unsigned types (u32, u16, u8) with
 *    overflow/range checking;
 *  - saturate or wrap si32_t values to narrower unsigned widths;
 *  - sign-extend and zero-extend 24-bit values;
 *  - convert between platform size_t and si32_t;
 *  - encode and decode binary/Gray-code representations;
 *  - encode and decode packed BCD byte values;
 *  - encode and decode sign-magnitude representations;
 *  - extract the sign bit from a two's complement integer.
 *
 * Every fallible conversion returns an error code rather than silently
 * truncating, ensuring no implicit narrowing or sign-change can occur
 * without caller awareness.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_CONVERT_H
#define SI32_CONVERT_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup convert Safe Conversion and Interoperability
 *  @brief Checked, saturating, and wrapping conversions between `si32_t` and
 *         common scalar widths / ABI boundary types.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_fixed.h
 *  @see si32_decimal.h
 *  @see si32_units.h  Physical-unit conversions: temperature, pressure, length, and plausibility checks.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                         | Effect                          | Detection                                | Mitigation                     |
 *  |--------------------------------------|---------------------------------|------------------------------------------|--------------------------------|
 *  | Narrowing truncates significant bits | Silent data loss                | Range check before cast                  | Return SI32_ERROR_OVERFLOW     |
 *  | Sign loss on unsigned-to-signed      | Large positive becomes negative | Sign-bit check after conversion          | Return SI32_ERROR_OUT_OF_RANGE |
 *  | NULL pointer passed                  | No conversion result written    | NULL check at entry                      | Return SI32_ERROR_NULL_POINTER |
 *  | Implicit widening assumed safe       | Unexpected sign extension       | Explicit zero-extend for unsigned source | Cast through si32_u32_t        |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required. Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *  - CHAR_BIT == 8; type widths match stdint.h definitions.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Convert a 32-bit unsigned value to si32_t with overflow check.
 *
 * Converts a 32-bit unsigned integer to a signed 32-bit integer. Returns
 * SI32_ERROR_OVERFLOW if the value exceeds INT32_MAX (2147483647) and
 * the output pointer is left unchanged.
 *
 * @param[in]  value  Source unsigned 32-bit value.
 * @param[out] result Pointer to store the converted value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_020}
 */
si32_error_t si32_cvt_from_u32_checked_f(const si32_u32_t value, si32_t* const result);

/**
 * @brief Convert a 16-bit unsigned value to si32_t (always succeeds).
 *
 * Widens a 16-bit unsigned value to si32_t; every u16 value is
 * representable, so only the pointer is validated.
 *
 * @param[in]  value  Source unsigned 16-bit value.
 * @param[out] result Pointer to store the converted value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_021}
 */
si32_error_t si32_cvt_from_u16_checked_f(const si32_u16_t value, si32_t* const result);

/**
 * @brief Convert an 8-bit unsigned value to si32_t (always succeeds).
 *
 * Widens an 8-bit unsigned value to si32_t; every u8 value is
 * representable, so only the pointer is validated.
 *
 * @param[in]  value  Source unsigned 8-bit value.
 * @param[out] result Pointer to store the converted value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_022}
 */
si32_error_t si32_cvt_from_u8_checked_f(const si32_u8_t value, si32_t* const result);

/**
 * @brief Convert si32_t to 32-bit unsigned with range check.
 *
 * Returns SI32_ERROR_OVERFLOW if value < 0; otherwise casts to u32.
 *
 * @param[in]  value  Source signed value.
 * @param[out] result Pointer to store the converted unsigned value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW (value < 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_023}
 */
si32_error_t si32_cvt_to_u32_checked_f(const si32_t value, si32_u32_t* const result);

/**
 * @brief Convert si32_t to 16-bit unsigned with range check.
 *
 * Returns SI32_ERROR_OVERFLOW if value is outside [0, 65535].
 *
 * @param[in]  value  Source signed value.
 * @param[out] result Pointer to store the converted unsigned value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_005}
 */
si32_error_t si32_cvt_to_u16_checked_f(const si32_t value, si32_u16_t* const result);

/**
 * @brief Convert si32_t to 8-bit unsigned with range check.
 *
 * Returns SI32_ERROR_OVERFLOW if value is outside [0, 255].
 *
 * @param[in]  value  Source signed value.
 * @param[out] result Pointer to store the converted unsigned value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_006}
 */
si32_error_t si32_cvt_to_u8_checked_f(const si32_t value, si32_u8_t* const result);

/**
 * @brief Convert si32_t to 16-bit unsigned with saturation.
 *
 * Clamps negative values to 0 and values above 65535 to SI32_U16_MAX;
 * values in range are cast directly.
 *
 * @param[in] value Source signed value.
 * @return Value clamped to [0, 65535].
 * @req{CVT_007}
 */
SI32_ATTR_CONST si32_u16_t si32_cvt_to_u16_sat_f(const si32_t value);

/**
 * @brief Convert si32_t to 8-bit unsigned with saturation.
 *
 * Clamps negative values to 0 and values above 255 to SI32_U8_MAX;
 * values in range are cast directly.
 *
 * @param[in] value Source signed value.
 * @return Value clamped to [0, 255].
 * @req{CVT_008}
 */
SI32_ATTR_CONST si32_u8_t si32_cvt_to_u8_sat_f(const si32_t value);

/**
 * @brief Convert si32_t to 16-bit unsigned with wrapping.
 *
 * Extracts the low 16 bits of the source value, discarding the upper bits.
 * This is equivalent to a modular reduction and is always well-defined
 * regardless of the sign or magnitude of the input.
 *
 * @param[in] value Source signed value.
 * @return Low 16 bits of value; result is in [0, 65535].
 * @req{CVT_009}
 */
SI32_ATTR_CONST si32_u16_t si32_cvt_to_u16_wrap_f(const si32_t value);

/**
 * @brief Convert si32_t to 8-bit unsigned with wrapping.
 *
 * Extracts the low 8 bits of the source value, discarding the upper bits.
 * This is equivalent to a modular reduction and is always well-defined
 * regardless of the sign or magnitude of the input.
 *
 * @param[in] value Source signed value.
 * @return Low 8 bits of value; result is in [0, 255].
 * @req{CVT_010}
 */
SI32_ATTR_CONST si32_u8_t si32_cvt_to_u8_wrap_f(const si32_t value);

/**
 * @brief Sign-extend a 24-bit value stored in the low 24 bits of a si32_t.
 *
 * Replicates bit 23 through bits [24, 31] to produce a properly
 * sign-extended 32-bit value.
 *
 * @param[in]  value  Value with meaningful data in bits [23:0].
 * @param[out] result Pointer to store the sign-extended 32-bit value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_011}
 */
si32_error_t si32_cvt_sign_extend24_f(const si32_t value, si32_t* const result);

/**
 * @brief Zero-extend a 24-bit value (mask to low 24 bits).
 *
 * Returns value & 0x00FFFFFF, clearing the upper 8 bits.
 *
 * @param[in]  value  Value with meaningful data in bits [23:0].
 * @param[out] result Pointer to store the zero-extended value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_012}
 */
si32_error_t si32_cvt_zero_extend24_f(const si32_t value, si32_t* const result);

/**
 * @brief Convert a platform size_t to si32_t with overflow check.
 *
 * Performs the operation using a wider intermediate type where necessary to
 * detect overflow before writing the result. If the mathematical result cannot
 * be represented as a 32-bit signed integer, SI32_ERROR_OVERFLOW is returned
 * and the output pointer is left unchanged.
 *
 * @param[in]  value  Source size value.
 * @param[out] result Pointer to store the converted value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_013}
 */
si32_error_t si32_cvt_try_from_size_f(const si32_size_t value, si32_t* const result);

/**
 * @brief Convert si32_t to platform size_t with range check.
 *
 * Returns SI32_ERROR_OVERFLOW if value < 0; otherwise casts to size_t.
 *
 * @param[in]  value  Source signed value.
 * @param[out] result Pointer to store the size_t value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW (value < 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_014}
 */
si32_error_t si32_cvt_to_size_checked_f(const si32_t value, si32_size_t* const result);

/**
 * @brief Encode a binary value to Gray code.
 *
 * Gray code (reflected binary code) ensures that consecutive integers differ
 * in exactly one bit, which makes it ideal for shaft encoders, ADCs, and
 * multi-bit status registers that must be read without glitches.
 *
 *   gray = binary XOR (binary >> 1)
 *
 * @param[in] binary  Binary value to encode.
 * @return The corresponding Gray code value.
 * @req{CVT_029}
 */
SI32_ATTR_CONST si32_t si32_cvt_to_gray_f(const si32_t binary);

/**
 * @brief Decode a Gray code value to standard binary.
 *
 * Inverse of si32_cvt_to_gray_f.  Reconstructs the binary value from
 * a Gray-encoded reading (e.g. from a shaft encoder register).
 *
 * @param[in] gray  Gray code value to decode.
 * @return The corresponding binary value.
 * @req{CVT_031}
 */
SI32_ATTR_CONST si32_t si32_cvt_from_gray_f(const si32_t gray);

/**
 * @brief Encode a byte value (0-99) to two BCD nibbles.
 *
 * Converts a binary integer in [0, 99] to packed BCD: tens digit in bits
 * [7:4], units digit in bits [3:0].  Used when writing to BCD-formatted
 * RTC registers, 7-segment displays, and legacy serial protocols.
 *
 * @param[in]  value   Binary value to encode; must be in [0, 99]
 *                     (returns SI32_ERROR_OUT_OF_RANGE if outside this range).
 * @param[out] result  Pointer to store the packed BCD byte;
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE
 *         (value < 0 or value > 99).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_015}
 */
si32_error_t si32_cvt_to_bcd_f(const si32_t value, si32_u8_t* const result);

/**
 * @brief Decode a packed BCD byte to a binary integer.
 *
 * Converts a packed BCD byte (tens in [7:4], units in [3:0]) to an integer
 * in [0, 99].  Returns SI32_ERROR_DOMAIN if either nibble exceeds 9.
 *
 * @param[in]  bcd    Packed BCD byte; tens nibble (bits [7:4]) must be <= 9 and
 *                    units nibble (bits [3:0]) must be <= 9
 *                    (returns SI32_ERROR_DOMAIN if either nibble exceeds 9).
 * @param[out] result Pointer to store the decoded binary value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (invalid BCD digit).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_016}
 */
si32_error_t si32_cvt_from_bcd_f(const si32_u8_t bcd, si32_t* const result);

/**
 * @brief Encode a signed integer to sign-magnitude representation.
 *
 * Sign-magnitude uses bit 31 as the sign bit and bits [30:0] as the
 * magnitude.  Unlike two's complement, +0 and -0 are distinct encodings.
 * Used in some legacy communication protocols and analogue-to-digital
 * converter outputs.
 *
 *   sm = (value < 0) ? (0x80000000 | (-value)) : value
 *
 * @param[in]  value  Two's complement signed integer to encode.
 *                    INT32_MIN is not representable; returns SI32_ERROR_OVERFLOW.
 * @param[out] result Pointer to store the sign-magnitude encoding;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @warning INT32_MIN (-2147483648) cannot be represented in sign-magnitude
 *          because its magnitude exceeds 31 bits.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_017}
 */
si32_error_t si32_cvt_to_sign_magnitude_f(const si32_t value, si32_u32_t* const result);

/**
 * @brief Decode a sign-magnitude value to two's complement.
 *
 * Inverse of si32_cvt_to_sign_magnitude_f.
 *
 * @param[in]  sm     Sign-magnitude encoded word (bit 31 = sign).
 * @param[out] result Pointer to store the two's complement signed integer;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @warning Negative zero (0x80000000) has no two's complement equivalent
 *          and is rejected with SI32_ERROR_OVERFLOW.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW
 *         (sm encodes -0, which has no two's complement equivalent).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CVT_018}
 */
si32_error_t si32_cvt_from_sign_magnitude_f(const si32_u32_t sm, si32_t* const result);

/**
 * @brief Extract the sign bit from a two's complement integer.
 *
 * @param[in] value  Input integer.
 * @return SI32_TRUE if value < 0, SI32_FALSE if value >= 0.
 * @req{CVT_019}
 */
SI32_ATTR_CONST si32_bool_t si32_cvt_is_negative_f(const si32_t value);

/** @} */

#endif /* SI32_CONVERT_H */
