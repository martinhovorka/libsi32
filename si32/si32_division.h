// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_division.h
 * @brief Division variants with floor, ceiling, rounding, Euclidean, and
 *        modular semantics.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Provides division operations beyond C's truncation-toward-zero default.
 * Each variant defines a specific rounding mode for the quotient and/or
 * remainder.  This header provides operations to:
 *
 *  - divide with floor rounding (round toward negative infinity);
 *  - divide with ceiling rounding (round toward positive infinity);
 *  - divide with half-up rounding (round to nearest, ties away from zero);
 *  - compute the Euclidean quotient and non-negative remainder;
 *  - compute the true mathematical modulus (always non-negative);
 *  - perform combined divmod yielding both quotient and remainder.
 *
 * All fallible functions guard against NULL pointers, division by zero,
 * and the INT32_MIN / -1 overflow case.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_DIVISION_H
#define SI32_DIVISION_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup division_variants Division Variants
 *  @brief Division with various rounding modes and composite operations.
 *
 *  All functions in this module are pure and reentrant.  Each division
 *  function guards against NULL pointers, division by zero, and the
 *  INT32_MIN / -1 overflow case.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *
 *  @see si32_arithmetic_checked.h  Checked basic arithmetic.
 *  @see si32_math.h  Related integer math operations.
 *  @see si32_number_theory.h  GCD, LCM, modular arithmetic, primality, combinatorics, and sequences.
 *
 *  @par Numerical Properties
 *  - Rounding: Truncation toward zero (C99 division semantics).
 *  - Remainder sign: Same sign as dividend (C99 modulus semantics).
 *  - Round-to-nearest: Available via dedicated rounding functions.
 *  - Precision: Exact integer arithmetic; no approximation error.
 *  - Commutativity: Division is not commutative.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                | Effect                       | Detection                           | Mitigation                                 |
 *  |-----------------------------|------------------------------|-------------------------------------|--------------------------------------------|
 *  | Division by zero            | Undefined behavior           | Divisor == 0 check at entry         | Return SI32_ERROR_DIVIDE_BY_ZERO           |
 *  | INT32_MIN / -1 overflow     | Result unrepresentable       | Explicit operand-pair check         | Return SI32_ERROR_OVERFLOW                 |
 *  | NULL pointer passed         | No quotient/remainder stored | NULL check at entry                 | Return SI32_ERROR_NULL_POINTER             |
 *  | Wrong rounding mode applied | Off-by-one in quotient       | MC/DC coverage of rounding branches | Boundary-value testing (positive/negative) |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *  - CHAR_BIT == 8; type widths match stdint.h definitions.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Floor division: quotient rounded toward negative infinity.
 *
 * Computes the integer quotient rounded toward negative infinity, unlike C's
 * truncation toward zero. For positive divisors, the result is <= the true
 * quotient; for negative divisors, >= the true quotient.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor (must not be zero, else SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the floor quotient; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the floor quotient.
 * @post On any error return, *result is unchanged.
 * @req{DIV_001}
 */
si32_error_t si32_div_floor_div_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Ceiling division: quotient rounded toward positive infinity.
 *
 * Computes the integer quotient rounded toward positive infinity. Commonly
 * used for computing the number of fixed-size blocks needed to cover a given
 * total size.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor (must not be zero, else SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the ceiling quotient; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the ceiling quotient.
 * @post On any error return, *result is unchanged.
 * @req{DIV_002}
 */
si32_error_t si32_div_ceil_div_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Rounding division: quotient rounded to nearest, ties away from zero.
 *
 * Computes the quotient of @p a / @p b rounded to the nearest integer.
 * When the remainder is exactly half the divisor magnitude, the quotient
 * is rounded away from zero.  Uses a 64-bit intermediate to avoid
 * overflow during the rounding bias addition.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor (must not be zero, else SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the rounded quotient; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the rounded quotient.
 * @post On any error return, *result is unchanged.
 * @req{DIV_003}
 */
si32_error_t si32_div_round_div_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Euclidean division: quotient such that remainder is non-negative.
 *
 * Computes the Euclidean quotient: the unique integer q such that
 * a = q*b + r where r is in [0, |b|).
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor (must not be zero, else SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the Euclidean quotient; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the Euclidean quotient.
 * @post On any error return, *result is unchanged.
 * @req{DIV_004}
 */
si32_error_t si32_div_div_euclid_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Euclidean remainder: always in [0, |b|).
 *
 * Computes the Euclidean remainder: always non-negative, in the range
 * [0, |b|). Adjusts the C remainder when negative.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor (must not be zero, else SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the non-negative remainder; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *result contains the Euclidean remainder.
 * @post On any error return, *result is unchanged.
 * @req{DIV_005}
 */
si32_error_t si32_div_rem_euclid_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Combined division and modulus in a single operation.
 *
 * Computes quot = a / b (truncated toward zero) and rem = a - quot * b
 * in one pass.
 *
 * @param[in]  a    Dividend.
 * @param[in]  b    Divisor (must not be zero, else SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] quot Pointer to store the truncated quotient; must not be
 *                   SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @param[out] rem  Pointer to store the remainder; must not be
 *                   SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *quot and *rem contain the truncated quotient and remainder.
 * @post On any error return, *quot and *rem are unchanged.
 * @req{DIV_006}
 */
si32_error_t si32_div_divmod_f(const si32_t a, const si32_t b, si32_t* const quot, si32_t* const rem);

/**
 * @brief Fused multiply-divide: compute (a * b) / c using a 64-bit intermediate.
 *
 * Multiplies @p a and @p b into a 64-bit product, then divides by @p c
 * (truncation toward zero) and checks that the final quotient fits in
 * 32 bits.  This avoids the intermediate-overflow problem inherent in
 * computing @c a*b first in 32-bit arithmetic.
 *
 * @param[in]  a      First factor.
 * @param[in]  b      Second factor.
 * @param[in]  c      Divisor (must not be zero, else SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the result; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains floor((a * b) / c).
 * @post On any error return, *result is unchanged.
 * @req{DIV_007}
 */
si32_error_t si32_div_muldiv_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result);

/**
 * @brief Floor modulus: remainder with the sign of the divisor.
 *
 * Computes the floor modulus: a - floor_div(a,b)*b. The result has the
 * same sign as the divisor b.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor (must not be zero, else SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the floor remainder; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *result contains the floor-mode remainder.
 * @post On any error return, *result is unchanged.
 * @req{DIV_008}
 */
si32_error_t si32_div_mod_floor_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Combined Euclidean division and remainder in a single operation.
 *
 * Computes both the Euclidean quotient and non-negative remainder in one
 * pass, avoiding redundant division.
 *
 * @param[in]  a    Dividend.
 * @param[in]  b    Divisor (must not be zero, else SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] quot Pointer to store the Euclidean quotient; must not be
 *                   SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @param[out] rem  Pointer to store the non-negative remainder; must not be
 *                   SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *quot and *rem contain the Euclidean quotient and remainder.
 * @post On any error return, *quot and *rem are unchanged.
 * @req{DIV_009}
 */
si32_error_t si32_div_divmod_euclid_f(const si32_t a, const si32_t b, si32_t* const quot, si32_t* const rem);

/**
 * @brief Exact division: errors if a is not exactly divisible by b.
 *
 * Returns a / b only when a % b == 0; otherwise returns
 * SI32_ERROR_INVALID_ARGUMENT.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor (must not be zero, else SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the exact quotient; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         SI32_ERROR_OVERFLOW, or SI32_ERROR_INVALID_ARGUMENT (a % b != 0).
 * @post On success, *result contains the exact quotient.
 * @post On any error return, *result is unchanged.
 * @req{DIV_010}
 */
si32_error_t si32_div_div_exact_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Divide by 2^shift with rounding to nearest integer.
 *
 * Computes floor(a / 2^shift + 0.5), i.e. the floor of (a + 2^(shift-1)) / 2^shift.
 * Uses a 64-bit intermediate to avoid overflow when adding the rounding bias.
 *
 * @param[in]  a      Dividend.
 * @param[in]  shift  Number of bits to shift; must be in [0, 31], else
 *                     SI32_ERROR_INVALID_ARGUMENT is returned.
 * @param[out] result Pointer to store the rounded quotient; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER,
 *         or SI32_ERROR_INVALID_ARGUMENT (shift outside [0, 31]).
 * @post On success, *result contains floor(a / 2^shift + 0.5).
 * @post On any error return, *result is unchanged.
 * @req{DIV_011}
 */
si32_error_t si32_div_round_div_pow2_f(const si32_t a, const si32_t shift, si32_t* const result);

/**
 * @brief Truncating division rounding away from zero.
 *
 * Computes the quotient of @p a / @p b rounded away from zero: when the
 * remainder is non-zero, the quotient magnitude is increased by one.
 * This is the complement of C's default truncation toward zero.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor (must not be zero, else SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the quotient; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the quotient rounded away from zero.
 * @post On any error return, *result is unchanged.
 * @req{DIV_012}
 */
si32_error_t si32_div_div_trunc_away_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Compute the high 32 bits of a 64-bit signed product.
 *
 * Returns (a * b) >> 32, i.e. the upper half of the full 64-bit product.
 * Computed via int64_t with no UB.  Useful for Q-format multiply-high
 * operations and fixed-point saturation checks without a 64-bit divide.
 *
 * @param[in]  a       First operand.
 * @param[in]  b       Second operand.
 * @param[out] result  Pointer to store the high 32 bits of a * b; must not be
 *                      SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the high 32 bits of (a * b).
 * @post On any error return, *result is unchanged.
 * @req{DIV_013}
 */
si32_error_t si32_div_mul_high_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Ceiling-divide a non-negative value by a power of two.
 *
 * Computes ceil(a / 2^n) without overflow for all valid inputs.  This is a
 * faster specialisation of si32_div_ceil_div_f for power-of-two denominators.
 *
 * @param[in]  a       Dividend; must be >= 0, else SI32_ERROR_DOMAIN is returned.
 * @param[in]  shift   Exponent n; must be in [0, 30], else SI32_ERROR_DOMAIN is returned.
 * @param[out] result  Pointer to store ceil(a / 2^n); must not be
 *                      SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (a < 0 or shift out of range).
 * @post On success, *result contains ceil(a / 2^n).
 * @post On any error return, *result is unchanged.
 * @req{DIV_014}
 */
si32_error_t si32_div_ceil_div_pow2_f(const si32_t a, const si32_t shift, si32_t* const result);

/**
 * @brief Truncate a value down to the nearest multiple of a divisor.
 *
 * Computes (a / d) * d (integer truncation toward zero) so the result is
 * the largest multiple of @p d with |result| <= |a| and the same sign as @p a.
 *
 * @param[in]  a       Value to truncate.
 * @param[in]  d       Divisor; must not be zero, else SI32_ERROR_DIVIDE_BY_ZERO is returned.
 * @param[out] result  Pointer to store the truncated multiple; must not be
 *                      SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW (a == INT32_MIN and d == -1).
 * @post On success, *result contains (a / d) * d.
 * @post On any error return, *result is unchanged.
 * @req{DIV_015}
 */
si32_error_t si32_div_truncate_to_multiple_f(const si32_t a, const si32_t d, si32_t* const result);

/**
 * @brief Round a non-negative value up to the nearest multiple of a divisor.
 *
 * Computes ceil(a / d) * d -- the smallest multiple of @p d that is >= @p a.
 * Uses the identity (a + d - 1) / d * d with overflow guarding.
 *
 * @param[in]  a       Value to round up; must be >= 0, else SI32_ERROR_DOMAIN is returned.
 * @param[in]  d       Divisor; must be > 0, else SI32_ERROR_DOMAIN is returned.
 * @param[out] result  Pointer to store the rounded-up multiple; must not be
 *                      SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains ceil(a / d) * d.
 * @post On any error return, *result is unchanged.
 * @req{DIV_016}
 */
si32_error_t si32_div_round_up_to_multiple_f(const si32_t a, const si32_t d, si32_t* const result);

/**
 * @brief Modular multiplicative inverse via extended Euclidean algorithm.
 *
 * Computes x such that (a * x) == 1 (mod m) using the iterative extended
 * Euclidean algorithm.  Returns SI32_ERROR_DOMAIN if gcd(a, m) != 1
 * (i.e. the inverse does not exist).
 *
 * @param[in]  a       Value to invert; must be in [1, m-1], else
 *                      SI32_ERROR_DOMAIN is returned.
 * @param[in]  m       Modulus; must be > 1, else SI32_ERROR_DOMAIN is returned.
 * @param[out] result  Pointer to store the modular inverse in [1, m-1]; must
 *                      not be SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @note Complexity: O(log(min(a, m))).
 * @note Execution time is data-dependent and not suitable for constant-time
 *       security contexts; see si32_cry_modinv_ct_f for a constant-time variant.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, *result contains the modular inverse of a modulo m.
 * @post On any error return, *result is unchanged.
 * @req{DIV_017}
 */
si32_error_t si32_div_mod_inverse_f(const si32_t a, const si32_t m, si32_t* const result);

/** @} */

#endif /* SI32_DIVISION_H */
