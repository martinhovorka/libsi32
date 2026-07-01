// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_arithmetic_wrapping.h
 * @brief Wrapping (two's-complement modular) arithmetic operations.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Every pure function in this module uses unsigned intermediate arithmetic
 * to guarantee well-defined two's-complement wrap-around on overflow,
 * avoiding signed-overflow undefined behavior.  This header provides
 * operations to:
 *
 *  - add, subtract, and multiply with modular (wrapping) semantics;
 *  - negate and compute absolute value with wrapping semantics;
 *  - divide and compute remainder (fallible -- guards against zero divisor);
 *  - shift left and right with wrapping semantics;
 *  - square a value with modular wrap.
 *
 * All wrap operations cast to @c si32_u32_t internally so that overflow
 * is implementation-defined two's-complement wrap rather than UB.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_ARITHMETIC_WRAPPING_H
#define SI32_ARITHMETIC_WRAPPING_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup arithmetic_wrapping Arithmetic -- Wrapping
 *  @brief Two's-complement wraparound semantics.  Never fail.
 *
 *  All functions in this module are pure and reentrant.  Each function uses
 *  unsigned intermediate arithmetic to guarantee well-defined two's-complement
 *  wrap-around, avoiding signed-overflow undefined behaviour.  Division and
 *  modulo operations return @c SI32_ERROR_DIVIDE_BY_ZERO when the divisor is
 *  zero; all other functions are infallible.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *
 *  @see si32_arithmetic_checked.h     Checked arithmetic (returns overflow error).
 *  @see si32_arithmetic_saturating.h  Saturating (clamping) arithmetic.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                            | Effect                                            | Detection                                                                                        | Mitigation                                   |
 *  |-----------------------------------------|---------------------------------------------------|--------------------------------------------------------------------------------------------------|----------------------------------------------|
 *  | Wrap-around undetected by caller        | Silently incorrect result after modular reduction | Application-level range check post-call                                                          | Use checked variant when detection required  |
 *  | Signed representation of wrapped result | Implementation-defined behavior on cast-back      | Unsigned intermediate arithmetic                                                                 | Two's-complement cast via (si32_t)(u32)      |
 *  | NULL pointer passed                     | No result written                                 | NULL check at entry                                                                              | Return SI32_ERROR_NULL_POINTER               |
 *  | Division by zero (b == 0)               | No result computed                                | b == 0 check at entry                                                                            | Return SI32_ERROR_DIVIDE_BY_ZERO             |
 *  | Misuse as checked arithmetic            | Overflow silently tolerated                       | Procedural: code review and cppcheck `--rule-file` enforcing saturating/checked API segregation. | Naming convention distinguishes wrapping ops |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - CHAR_BIT: Exactly 8 bits per byte (CHAR_BIT == 8).
 *  - Compiler: ISO C99 conformant; compiled with -std=c99 -Wall -Wextra -Werror -Wconversion -Wsign-conversion; no extensions required.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Wrapping addition: two's-complement wraparound on overflow.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @return Wrapped sum.
 * @post The return value is the modular (wrapping) result truncated to 32 bits.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_add_f(const si32_t a, const si32_t b);

/**
 * @brief Wrapping subtraction: two's-complement wraparound on overflow.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] a Minuend.
 * @param[in] b Subtrahend.
 * @return Wrapped difference.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_sub_f(const si32_t a, const si32_t b);

/**
 * @brief Wrapping multiplication: two's-complement wraparound on overflow.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] a First factor.
 * @param[in] b Second factor.
 * @return Wrapped product.
 * @post The return value is the modular (wrapping) result truncated to 32 bits.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_mul_f(const si32_t a, const si32_t b);

/**
 * @brief Wrapping negation: wraps INT32_MIN to INT32_MIN.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] a Operand.
 * @warning neg(INT32_MIN) wraps to INT32_MIN (no positive representation in
 *          32-bit two's complement).
 * @return Wrapped negation.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_neg_f(const si32_t a);

/**
 * @brief Wrapping left shift: discards bits shifted past MSB.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @note The shift count is masked to the range [0, 31] via @c (shift & 31).
 *       Out-of-range values (negative or >= 32) are silently reduced modulo 32.
 *
 * @param[in] a     Value to shift.
 * @param[in] shift Number of positions to shift left (masked to 5 bits).
 * @return Wrapped shifted value.
 * @post The return value is the modular (wrapping) result truncated to 32 bits.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_shl_f(const si32_t a, const si32_t shift);

/**
 * @brief Wrapping increment: two's-complement wraparound for a + 1.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] a Operand.
 * @return Wrapped incremented value.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_incr_f(const si32_t a);

/**
 * @brief Wrapping decrement: two's-complement wraparound for a - 1.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] a Operand.
 * @return Wrapped decremented value.
 * @post The return value is the modular (wrapping) result truncated to 32 bits.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_decr_f(const si32_t a);

/**
 * @brief Wrapping absolute value: INT32_MIN stays INT32_MIN.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] a Operand.
 * @warning abs(INT32_MIN) wraps to INT32_MIN (no positive representation in
 *          32-bit two's complement).
 * @return Wrapped absolute value.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_abs_f(const si32_t a);

/**
 * @brief Wrapping multiply-accumulate: two's-complement wraparound for acc + a * b.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] acc Accumulator.
 * @param[in] a   First factor.
 * @param[in] b   Second factor.
 * @return Wrapped result.
 * @post The return value is the modular (wrapping) result truncated to 32 bits.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_mac_f(const si32_t acc, const si32_t a, const si32_t b);

/**
 * @brief Wrapping fused multiply-add: two's-complement wraparound for a * b + c.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] a First factor.
 * @param[in] b Second factor.
 * @param[in] c Addend.
 * @return Wrapped result.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_fma_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Wrapping division: MIN / -1 wraps to MIN instead of overflowing.
 *
 * Computes the quotient using wrapping semantics so that the special case
 * of INT32_MIN / -1 wraps to INT32_MIN rather than triggering undefined
 * behavior. The divisor must not be zero.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor. If b == 0, SI32_ERROR_DIVIDE_BY_ZERO is returned.
 * @param[out] result Pointer to store the wrapped quotient.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *result is the modular (wrapping) result truncated to 32 bits.
 * @post On any error return, *result is unchanged.
 * @req{WRP_001}
 */
si32_error_t si32_wrp_div_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Wrapping remainder: MIN % -1 returns 0 instead of triggering overflow.
 *
 * Computes the remainder using wrapping semantics so that the special case
 * of INT32_MIN % -1 produces zero rather than triggering undefined behavior.
 * The divisor must not be zero.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor. If b == 0, SI32_ERROR_DIVIDE_BY_ZERO is returned.
 * @param[out] result Pointer to store the wrapped remainder.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *result contains the wrapping remainder.
 * @post On any error return, *result is unchanged.
 * @req{WRP_002}
 */
si32_error_t si32_wrp_mod_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Wrapping exponentiation: two's-complement wraparound for base^exp.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] base Base value.
 * @param[in] exp  Exponent. If negative, returns 0 (integer exponentiation
 *                 with a negative exponent produces a fractional result,
 *                 which truncates to zero in integer arithmetic).
 * @return Wrapped result (0 when @p exp < 0).
 * @post The return value is the modular (wrapping) result truncated to 32 bits.
 * @note Complexity: O(log exp).
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_pow_f(const si32_t base, const si32_t exp);

/**
 * @brief Wrapping Euclidean division: MIN / -1 wraps to MIN.
 *
 * Computes the Euclidean quotient using wrapping semantics so that the
 * special case of INT32_MIN / -1 wraps rather than triggering undefined
 * behavior. The divisor must not be zero.
 *
 * @note Euclidean division rounds the quotient toward negative infinity,
 *       ensuring the corresponding remainder is always non-negative.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor. If b == 0, SI32_ERROR_DIVIDE_BY_ZERO is returned.
 * @param[out] result Pointer to store the wrapped Euclidean quotient.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *result is the modular (wrapping) result truncated to 32 bits.
 * @post On any error return, *result is unchanged.
 * @req{WRP_003}
 */
si32_error_t si32_wrp_div_euclid_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Wrapping Euclidean remainder: MIN % -1 returns 0.
 *
 * Computes the Euclidean remainder using wrapping semantics so that the
 * special case of INT32_MIN % -1 produces zero rather than triggering
 * undefined behavior. The divisor must not be zero.
 *
 * @note The Euclidean remainder is always non-negative, in the range
 *       [0, abs(b) - 1].
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor. If b == 0, SI32_ERROR_DIVIDE_BY_ZERO is returned.
 * @param[out] result Pointer to store the wrapped Euclidean remainder.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *result contains the Euclidean remainder.
 * @post On any error return, *result is unchanged.
 * @req{WRP_004}
 */
si32_error_t si32_wrp_rem_euclid_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Wrapping a + b + c with two's-complement wraparound.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @param[in] c Third operand.
 * @return Wrapped sum.
 * @post The return value is the modular (wrapping) result truncated to 32 bits.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_add3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Wrapping a - b - c with two's-complement wraparound.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @param[in] c Third operand.
 * @return Wrapped difference.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_sub3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Wrapping square: a * a with two's-complement wraparound.
 *
 * Uses modular two's-complement semantics so that the result wraps around on
 * overflow rather than triggering undefined behavior. The function is
 * infallible and always returns a well-defined 32-bit signed integer value.
 *
 * @param[in] a Operand.
 * @return Wrapped square.
 * @post The return value is the modular (wrapping) result truncated to 32 bits.
 * @req{WRP_001}
 */
SI32_ATTR_CONST si32_t si32_wrp_square_f(const si32_t a);

/** @} */

#endif /* SI32_ARITHMETIC_WRAPPING_H */
