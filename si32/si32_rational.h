// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_rational.h
 * @brief Rational number arithmetic with exact fractions.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Exact rational-number arithmetic represented as (numerator,
 * denominator) pairs, enabling lossless computation where fixed-point
 * or integer division would introduce rounding error.  This header
 * provides operations to:
 *
 *  - construct rationals from integer numerator/denominator pairs;
 *  - normalize (reduce) rationals via GCD;
 *  - add, subtract, multiply, and divide rational values;
 *  - compare two rationals for ordering;
 *  - compute the mediant of two rationals;
 *  - extract integer and fractional parts;
 *  - negate, compute absolute value, and reciprocate;
 *  - construct a rational from a plain integer.
 *
 * All operations detect zero-denominator conditions and intermediate
 * overflow via si32_i64_t widening.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_RATIONAL_H
#define SI32_RATIONAL_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup rational Rational Arithmetic and Exact Rescaling
 *  @brief Exact ratios, safe rescaling, and overflow-aware rational helpers.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_math.h
 *  @see si32_number_theory.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                             | Effect                                   | Detection                          | Mitigation                       |
 *  |------------------------------------------|------------------------------------------|------------------------------------|----------------------------------|
 *  | Denominator becomes zero                 | Division by zero                         | Denominator != 0 invariant         | Return SI32_ERROR_DIVIDE_BY_ZERO |
 *  | Numerator overflow in addition           | Incorrect fraction result                | 64-bit intermediate cross-multiply | Return SI32_ERROR_OVERFLOW       |
 *  | NULL pointer passed                      | No rational result stored                | NULL check at entry                | Return SI32_ERROR_NULL_POINTER   |
 *  | GCD reduction produces wrong normal form | Comparison of equivalent fractions fails | GCD correctness unit tests         | Normalize after every operation  |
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
 *  - Integer width: CHAR_BIT == 8.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/** @brief Rational number represented as numerator/denominator pair. */
typedef struct
{
    si32_t numerator;   /**< Numerator value. */
    si32_t denominator; /**< Denominator value (must not be zero). */
} si32_ratio_t;

/**
 * @brief Construct a rational number.
 *
 * Stores the given numerator and denominator directly into the output
 * structure without reduction. The ratio is not normalised to lowest terms.
 *
 * @param[in]  numerator   Numerator value.
 * @param[in]  denominator Denominator value (must not be zero).
 * @param[out] result      Pointer to store the constructed ratio.
 * @pre denominator != 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @warning The result is not reduced; call si32_rat_reduce_f for canonical form.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_001}
 */
si32_error_t si32_rat_make_f(const si32_t numerator, const si32_t denominator, si32_ratio_t* const result);

/**
 * @brief Reduce a rational number to lowest terms.
 *
 * Divides numerator and denominator by their GCD (Euclidean algorithm) and
 * ensures the denominator is positive (canonical form).
 *
 * @param[in]  ratio  Input ratio.
 * @param[out] result Pointer to store the reduced ratio.
 * @pre ratio.denominator != 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @note If the input denominator is negative, both signs are flipped so
 *       the output always has a positive denominator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_002}
 */
si32_error_t si32_rat_reduce_f(const si32_ratio_t ratio, si32_ratio_t* const result);

/**
 * @brief Compare two rational numbers.
 *
 * Compares via cross-multiplication widened to 64 bits. When exactly one
 * denominator is negative, the sense of the comparison is flipped so the
 * result is correct regardless of denominator signs.
 *
 * @param[in]  left   First ratio.
 * @param[in]  right  Second ratio.
 * @param[out] result Pointer to store the comparison result
 *                    (SI32_LESS, SI32_EQUAL, or SI32_GREATER).
 * @pre left.denominator != 0 and right.denominator != 0 (mathematical invariant — the function does not check this at runtime).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_003}
 */
si32_error_t si32_rat_cmp_f(const si32_ratio_t left, const si32_ratio_t right, si32_comparison_t* const result);

/**
 * @brief Add two rational numbers.
 *
 * Computes (left.num * right.den + right.num * left.den) /
 * (left.den * right.den) using 64-bit widening, then reduces the
 * result by GCD.
 *
 * @param[in]  left   First ratio.
 * @param[in]  right  Second ratio.
 * @param[out] result Pointer to store the sum (reduced).
 * @pre left.denominator != 0 and right.denominator != 0 (mathematical invariant — the function does not check this at runtime).
 * @warning Returns SI32_ERROR_OVERFLOW if the intermediate or final
 *          numerator or denominator exceeds 32-bit range.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_004}
 */
si32_error_t si32_rat_add_f(const si32_ratio_t left, const si32_ratio_t right, si32_ratio_t* const result);

/**
 * @brief Subtract two rational numbers.
 *
 * Negates the right numerator and delegates to si32_rat_add_f.
 *
 * @param[in]  left   Minuend ratio.
 * @param[in]  right  Subtrahend ratio.
 * @param[out] result Pointer to store the difference (reduced).
 * @pre left.denominator != 0 and right.denominator != 0 (mathematical invariant — the function does not check this at runtime).
 * @warning Returns SI32_ERROR_OVERFLOW if right.numerator equals INT32_MIN
 *          (cannot be negated) or if the result exceeds 32-bit range.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_005}
 */
si32_error_t si32_rat_sub_f(const si32_ratio_t left, const si32_ratio_t right, si32_ratio_t* const result);

/**
 * @brief Multiply two rational numbers.
 *
 * Computes (left.num * right.num) / (left.den * right.den) using 64-bit
 * widening, then reduces the result by GCD.
 *
 * @param[in]  left   First ratio.
 * @param[in]  right  Second ratio.
 * @param[out] result Pointer to store the product (reduced).
 * @pre left.denominator != 0 and right.denominator != 0 (mathematical invariant — the function does not check this at runtime).
 * @warning Returns SI32_ERROR_OVERFLOW if the intermediate or final
 *          numerator or denominator exceeds 32-bit range.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_006}
 */
si32_error_t si32_rat_mul_f(const si32_ratio_t left, const si32_ratio_t right, si32_ratio_t* const result);

/**
 * @brief Divide two rational numbers.
 *
 * Inverts the right ratio (swaps numerator and denominator) and delegates
 * to si32_rat_mul_f.
 *
 * @param[in]  left   Dividend ratio.
 * @param[in]  right  Divisor ratio (numerator must not be zero).
 * @param[out] result Pointer to store the quotient (reduced).
 * @pre left.denominator != 0 and right.denominator != 0 (mathematical invariant — the function does not check this at runtime).
 * @pre right.numerator != 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @warning Returns SI32_ERROR_OVERFLOW if the intermediate product exceeds
 *          32-bit range after reduction.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_007}
 */
si32_error_t si32_rat_div_f(const si32_ratio_t left, const si32_ratio_t right, si32_ratio_t* const result);

/**
 * @brief Rescale a value by numerator/denominator, rounding toward negative infinity.
 *
 * Computes value * numerator using 64-bit widening, then performs floored
 * division. When the truncated quotient has a non-zero remainder whose sign
 * differs from the divisor, one is subtracted to round toward negative
 * infinity.
 *
 * @param[in]  value       Value to rescale.
 * @param[in]  numerator   Scale numerator.
 * @param[in]  denominator Scale denominator (must not be zero).
 * @param[out] result      Pointer to store floor(value * numerator / denominator).
 * @pre denominator != 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @warning Returns SI32_ERROR_OVERFLOW if the final quotient exceeds 32-bit range.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_008}
 */
si32_error_t si32_rat_rescale_floor_f(const si32_t value, const si32_t numerator, const si32_t denominator,
                                      si32_t* const result);

/**
 * @brief Rescale a value by numerator/denominator, rounding toward positive infinity.
 *
 * Computes value * numerator using 64-bit widening, then performs ceiling
 * division. When the truncated quotient has a non-zero remainder with the
 * same sign as the divisor, one is added to round toward positive infinity.
 *
 * @param[in]  value       Value to rescale.
 * @param[in]  numerator   Scale numerator.
 * @param[in]  denominator Scale denominator (must not be zero).
 * @param[out] result      Pointer to store ceil(value * numerator / denominator).
 * @pre denominator != 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @warning Returns SI32_ERROR_OVERFLOW if the final quotient exceeds 32-bit range.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_009}
 */
si32_error_t si32_rat_rescale_ceil_f(const si32_t value, const si32_t numerator, const si32_t denominator,
                                     si32_t* const result);

/**
 * @brief Rescale a value by numerator/denominator, rounding to nearest.
 *
 * Computes value * numerator using 64-bit widening, then rounds the quotient
 * half away from zero. The absolute remainder is compared against half the
 * absolute denominator to decide rounding direction.
 *
 * @param[in]  value       Value to rescale.
 * @param[in]  numerator   Scale numerator.
 * @param[in]  denominator Scale denominator (must not be zero).
 * @param[out] result      Pointer to store round(value * numerator / denominator).
 * @pre denominator != 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @warning Returns SI32_ERROR_OVERFLOW if the final quotient exceeds 32-bit range.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_010}
 */
si32_error_t si32_rat_rescale_nearest_f(const si32_t value, const si32_t numerator, const si32_t denominator,
                                        si32_t* const result);

/**
 * @brief Rescale a value by numerator/denominator using banker's rounding.
 *
 * Computes value * numerator using 64-bit widening, then applies banker's
 * rounding (round half to even). When the absolute remainder is exactly
 * half the absolute denominator, the quotient is rounded to the nearest
 * even value; otherwise it rounds to nearest.
 *
 * @param[in]  value       Value to rescale.
 * @param[in]  numerator   Scale numerator.
 * @param[in]  denominator Scale denominator (must not be zero).
 * @param[out] result      Pointer to store the banker's-rounded rescaled value.
 * @pre denominator != 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @warning Returns SI32_ERROR_OVERFLOW if the final quotient exceeds 32-bit range.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_011}
 */
si32_error_t si32_rat_rescale_bankers_f(const si32_t value, const si32_t numerator, const si32_t denominator,
                                        si32_t* const result);

/**
 * @brief Compute the mediant of two rational numbers.
 *
 * Computes the Stern-Brocot mediant (left.num + right.num) /
 * (left.den + right.den) using 64-bit widening for overflow detection.
 *
 * @param[in]  left   First ratio.
 * @param[in]  right  Second ratio.
 * @param[out] result Pointer to store (a+c)/(b+d).
 * @pre left.denominator + right.denominator != 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @note The mediant lies between two fractions when both denominators are
 *       positive and the fractions are ordered.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_012}
 */
si32_error_t si32_rat_mediant_f(const si32_ratio_t left, const si32_ratio_t right, si32_ratio_t* const result);

/**
 * @brief Find the best rational approximation to a Q16 value with bounded denominator.
 *
 * Performs a Stern-Brocot tree search (up to 64 iterations) to find the
 * best rational approximation p/q to value_q16 / 65536 such that
 * q <= max_denominator. If an exact match is found, it is returned
 * immediately; otherwise the closer of the two bounding fractions is chosen.
 *
 * @param[in]  value_q16       Target value in Q16 format.
 * @param[in]  max_denominator Maximum allowed denominator.
 * @param[out] result          Pointer to store the best approximation.
 * @pre max_denominator > 0 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @note The Stern-Brocot search is bounded to 64 iterations; convergence is
 *       guaranteed for all valid inputs within this limit.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (max_denominator <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RAT_013}
 */
si32_error_t si32_rat_best_rational_approx_q16_f(const si32_t value_q16, const si32_t max_denominator,
                                                 si32_ratio_t* const result);

/** @} */

#endif /* SI32_RATIONAL_H */
