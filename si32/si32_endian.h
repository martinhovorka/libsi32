// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_endian.h
 * @brief Byte-swap and endianness conversion for 16-bit and 32-bit integers.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Explicit byte-order manipulation for cross-platform data interchange
 * and protocol framing.  This header provides operations to:
 *
 *  - swap byte order of 16-bit and 32-bit unsigned values;
 *  - encode 16-bit and 32-bit values to byte arrays in little-endian
 *    or big-endian order;
 *  - decode 16-bit and 32-bit values from byte arrays in either order;
 *  - determine host byte order at compile-time or runtime;
 *  - convert between network byte order (big-endian) and host order.
 *
 * All functions are endian-explicit: the caller chooses LE or BE
 * regardless of native byte order, eliminating implicit ordering bugs.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_ENDIAN_H
#define SI32_ENDIAN_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup endian Endianness and Byte-Order Conversion Helpers
 *  @brief Portable byte-swap, endian-tagged read/write, and network-to-host
 *         conversion helpers.  All operations work on integer values already
 *         loaded into registers; no pointer aliasing or type-punning is used.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_byte_encoding.h
 *  @see si32_serialization.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                          | Effect                                       | Detection                                     | Mitigation                        |
 *  |---------------------------------------|----------------------------------------------|-----------------------------------------------|-----------------------------------|
 *  | Double byte-swap                      | Value swapped to original then swapped again | Endian-tagged type prevents double conversion | Compile-time endian detection     |
 *  | Partial swap on 32-bit value          | Upper/lower halves transposed only           | Full 4-byte reversal in one operation         | Unit test with 0xDEADBEEF pattern |
 *  | NULL pointer passed                   | No conversion performed                      | NULL check at entry                           | Return SI32_ERROR_NULL_POINTER    |
 *  | Wrong endianness assumed for platform | All multi-byte I/O corrupted                 | Compile-time endian probe macro               | Static assertion at build time    |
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
 *  - Types: CHAR_BIT == 8; type widths match stdint.h definitions. Required for byte-lane operations.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Swap the byte order of a 16-bit unsigned value.
 *
 * @param[in]  value  Value whose bytes are to be swapped.
 * @param[out] result Pointer to receive the swapped value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the byte-swapped value.
 * @post On any error return, *result is unchanged.
 * @req{END_001}
 */
si32_error_t si32_end_bswap16_f(si32_u16_t value, si32_u16_t* const result);

/**
 * @brief Swap the byte order of a 32-bit unsigned value.
 *
 * @param[in]  value  Value whose bytes are to be swapped.
 * @param[out] result Pointer to receive the swapped value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the byte-swapped value.
 * @post On any error return, *result is unchanged.
 * @req{END_002}
 */
si32_error_t si32_end_bswap32_f(si32_u32_t value, si32_u32_t* const result);

/**
 * @brief Encode a 16-bit value in little-endian byte order into two bytes.
 *
 * Writes the low byte to out[0] and the high byte to out[1].
 *
 * @param[in]  value  Source 16-bit value.
 * @param[out] out    Two-byte output buffer (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *out contains the value encoded in little-endian byte order.
 * @post On any error return, *out is unchanged.
 * @req{END_003}
 */
si32_error_t si32_end_u16_to_le_f(si32_u16_t value, si32_u8_t* const out);

/**
 * @brief Encode a 16-bit value in big-endian byte order into two bytes.
 *
 * Writes the high byte to out[0] and the low byte to out[1].
 *
 * @param[in]  value  Source 16-bit value.
 * @param[out] out    Two-byte output buffer (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *out contains the value encoded in big-endian byte order.
 * @post On any error return, *out is unchanged.
 * @req{END_004}
 */
si32_error_t si32_end_u16_to_be_f(si32_u16_t value, si32_u8_t* const out);

/**
 * @brief Decode a 16-bit little-endian value from two bytes.
 *
 * @param[in]  in     Two-byte source buffer (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned; in[0] = low byte).
 * @param[out] result Pointer to receive the decoded value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the decoded 16-bit value.
 * @post On any error return, *result is unchanged.
 * @req{END_005}
 */
si32_error_t si32_end_le_to_u16_f(const si32_u8_t* const in, si32_u16_t* const result);

/**
 * @brief Decode a 16-bit big-endian value from two bytes.
 *
 * @param[in]  in     Two-byte source buffer (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned; in[0] = high byte).
 * @param[out] result Pointer to receive the decoded value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the decoded 16-bit value.
 * @post On any error return, *result is unchanged.
 * @req{END_006}
 */
si32_error_t si32_end_be_to_u16_f(const si32_u8_t* const in, si32_u16_t* const result);

/**
 * @brief Encode a 32-bit value in little-endian byte order into four bytes.
 *
 * @param[in]  value  Source 32-bit value.
 * @param[out] out    Four-byte output buffer (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *out contains the value encoded in little-endian byte order.
 * @post On any error return, *out is unchanged.
 * @req{END_007}
 */
si32_error_t si32_end_u32_to_le_f(si32_u32_t value, si32_u8_t* const out);

/**
 * @brief Encode a 32-bit value in big-endian byte order into four bytes.
 *
 * @param[in]  value  Source 32-bit value.
 * @param[out] out    Four-byte output buffer (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *out contains the value encoded in big-endian byte order.
 * @post On any error return, *out is unchanged.
 * @req{END_008}
 */
si32_error_t si32_end_u32_to_be_f(si32_u32_t value, si32_u8_t* const out);

/**
 * @brief Decode a 32-bit little-endian value from four bytes.
 *
 * @param[in]  in     Four-byte source buffer (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned; in[0] = LSB).
 * @param[out] result Pointer to receive the decoded value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the decoded 32-bit value.
 * @post On any error return, *result is unchanged.
 * @req{END_009}
 */
si32_error_t si32_end_le_to_u32_f(const si32_u8_t* const in, si32_u32_t* const result);

/**
 * @brief Decode a 32-bit big-endian value from four bytes.
 *
 * @param[in]  in     Four-byte source buffer (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned; in[0] = MSB).
 * @param[out] result Pointer to receive the decoded value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the decoded 32-bit value.
 * @post On any error return, *result is unchanged.
 * @req{END_010}
 */
si32_error_t si32_end_be_to_u32_f(const si32_u8_t* const in, si32_u32_t* const result);

/**
 * @brief Determine the host byte order at compile-time or runtime.
 *
 * Returns 1 if the host is little-endian, 0 if big-endian.  This is an
 * integer-only, aliasing-free test based on a known constant.
 *
 * @return 1 for little-endian, 0 for big-endian.
 * @req{END_016}
 */
SI32_ATTR_CONST si32_t si32_end_host_is_le_f(void);

/**
 * @brief Convert a 32-bit network-byte-order (big-endian) value to host order.
 *
 * @param[in]  net    Value in network byte order (big-endian).
 * @param[out] result Pointer to receive the host-order value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the converted host-order value.
 * @post On any error return, *result is unchanged.
 * @req{END_011}
 */
si32_error_t si32_end_ntoh32_f(si32_u32_t net, si32_u32_t* const result);

/**
 * @brief Convert a 32-bit host-order value to network byte order (big-endian).
 *
 * @param[in]  host   Value in host byte order.
 * @param[out] result Pointer to receive the network-order value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the converted network-order value.
 * @post On any error return, *result is unchanged.
 * @req{END_012}
 */
si32_error_t si32_end_hton32_f(si32_u32_t host, si32_u32_t* const result);

/** @} */
#endif /* SI32_ENDIAN_H */
