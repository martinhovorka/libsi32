// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_constants.h
 * @brief Named constants and error-code-to-string conversion.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Provides accessor functions for library-wide compile-time constants
 * and a small set of primitive value-level utilities.  This header
 * supplies operations to:
 *
 *  - retrieve the extreme representable values (INT32_MIN, INT32_MAX);
 *  - retrieve the identity constants zero and one;
 *  - compute a safe absolute value without signed-overflow UB;
 *  - clamp a value to a [lo, hi] range in a single branchless call;
 *  - map an si32_error_t code to a human-readable string literal.
 *
 * All functions are pure, stateless, and execute in constant time O(1).
 *
 * @see si32_types.h  Definitions of si32_t and si32_error_t.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_CONSTANTS_H
#define SI32_CONSTANTS_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup constants Constants
 *  @brief Named constant accessors and utilities.
 *
 *  All functions in this module are pure and reentrant.  Functions marked
 *  with @c SI32_ATTR_CONST depend only on their arguments and are safe to
 *  call from any execution context.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_bitwise.h  Bitwise shift, rotate, and logical operations.
 *  @see si32_comparison.h  Integer comparison predicates and relational tests.
 *  @see si32_primitives.h  Low-level primitives: S-box lookup, bit manipulation, and building blocks.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                    | Effect                                | Detection                                                                                 | Mitigation                                          |
 *  |---------------------------------|---------------------------------------|-------------------------------------------------------------------------------------------|-----------------------------------------------------|
 *  | Constant value corrupted in ROM | Wrong numeric literal used at runtime | CRC over constant table at startup                                                        | BIST verification of critical constants             |
 *  | Error code string mismatch      | Misleading diagnostic message         | Static assertion of enum-to-string table size                                             | Unit test all enum values                           |
 *  | NULL pointer passed             | No string returned                    | NULL check at entry                                                                       | Return SI32_ERROR_NULL_POINTER                      |
 *  | Out-of-range error code queried | Misleading or missing diagnostic      | SI32_ATTR_RETURNS_CONST_NONNULL guarantees non-null; switch default catches unknown codes | Return fallback string (e.g., "Unknown error code") |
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
 * @brief Return the minimum representable value (INT32_MIN).
 *
 * Returns the compile-time constant -2147483648.
 * @return INT32_MIN (-2147483648).
 * @req{CON_001}
 */
SI32_ATTR_CONST si32_t si32_con_minimum_f(void);

/**
 * @brief Return the maximum representable value (INT32_MAX).
 *
 * Returns the compile-time constant 2147483647.
 * @return INT32_MAX (2147483647).
 * @req{CON_002}
 */
SI32_ATTR_CONST si32_t si32_con_maximum_f(void);

/**
 * @brief Return zero.
 *
 * Returns the compile-time constant 0.
 * @return 0.
 * @req{CON_003}
 */
SI32_ATTR_CONST si32_t si32_con_zero_f(void);

/**
 * @brief Return one.
 *
 * Returns the compile-time constant 1.
 * @return 1.
 * @req{CON_006}
 */
SI32_ATTR_CONST si32_t si32_con_one_f(void);

/**
 * @brief Swap two values.
 *
 * Exchanges the values stored at two memory locations.  Both pointers are
 * validated before the exchange is performed.
 *
 * @param[in,out] a Pointer to first value; shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in,out] b Pointer to second value; shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @post On success, the value at @p a equals the prior value at @p b, and vice versa.
 * @post On any error return, the values at *a and *b are unchanged.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @req{CON_008}
 */
si32_error_t si32_con_swap_f(si32_t* const a, si32_t* const b);

/**
 * @brief Map an error code to a human-readable string.
 *
 * Maps a library error code to a constant null-terminated string describing
 * the error condition. The returned pointer remains valid for the lifetime of
 * the program.
 *
 * @param[in] err Error code.
 * @return Pointer to a static null-terminated string describing the error.
 *         For unrecognised error codes, returns the static string "Unknown error code".
 * @req{CON_009}
 */
SI32_ATTR_RETURNS_CONST_NONNULL const char* si32_con_error_string_f(const si32_error_t err);

/**
 * @brief Test whether a value equals INT32_MIN.
 *
 * @param[in] value Value to test.
 * @return SI32_TRUE if value == INT32_MIN, SI32_FALSE otherwise.
 * @req{CON_010}
 */
SI32_ATTR_CONST si32_bool_t si32_con_is_min_f(const si32_t value);

/**
 * @brief Test whether a value equals INT32_MAX.
 *
 * @param[in] value Value to test.
 * @return SI32_TRUE if value == INT32_MAX, SI32_FALSE otherwise.
 * @req{CON_004}
 */
SI32_ATTR_CONST si32_bool_t si32_con_is_max_f(const si32_t value);

/**
 * @brief Return the arithmetic sign of a value as -1, 0, or +1.
 *
 * @param[in] value Value to test.
 * @return -1 if value < 0, 0 if value == 0, +1 if value > 0.
 * @req{CON_007}
 */
SI32_ATTR_CONST si32_t si32_con_sign_f(const si32_t value);

/**
 * @brief Compute the absolute value of @p value with saturating behaviour.
 *
 * Unlike the C standard abs(), this function handles INT32_MIN by returning
 * INT32_MAX instead of producing undefined behaviour.
 *
 * @param[in]  value  Input value.
 * @param[out] result Pointer to store the saturating absolute value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @post On success, *result is in the range [0, INT32_MAX].
 * @post On any error return, *result is unchanged.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @req{CON_005}
 */
si32_error_t si32_con_abs_safe_f(const si32_t value, si32_t* const result);

/**
 * @brief Clamp a value to the closed interval [@p lo, @p hi].
 *
 * Returns @p lo if value < lo, @p hi if value > hi, and value otherwise.
 * Returns SI32_ERROR_DOMAIN if lo > hi.
 *
 * @param[in]  value  Value to clamp.
 * @param[in]  lo     Lower bound; returns SI32_ERROR_DOMAIN if lo > hi.
 * @param[in]  hi     Upper bound; returns SI32_ERROR_DOMAIN if lo > hi.
 * @param[out] result Pointer to store the clamped value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @post On success, *result is in the range [lo, hi].
 * @post On any error return, *result is unchanged.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (lo > hi).
 * @req{CON_011}
 */
si32_error_t si32_con_clamp_f(const si32_t value, const si32_t lo, const si32_t hi, si32_t* const result);

/** @} */

#endif /* SI32_CONSTANTS_H */
