// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_math.h
 * @brief Integer math: roots, logarithms, averages, distances, and combinatorics.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Provides non-trivial integer math functions that go beyond basic
 * arithmetic.  This header supplies operations to:
 *
 *  - compute integer square root and cube root;
 *  - evaluate floor(log2) and floor(log10) for positive values;
 *  - calculate overflow-safe averages (two-value and three-value);
 *  - measure Manhattan and Chebyshev distances;
 *  - compute GCD, LCM, and combinatorial helpers (factorial, binomial);
 *  - perform Q16 and Q31 fixed-point multiplication.
 *
 * All fallible functions are overflow-safe; pure fixed-point multiply
 * functions may silently wrap for out-of-range inputs.
 *
 * @see si32_division.h   Division with various rounding modes.
 * @see si32_numerics.h   Additional numeric utilities.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_MATH_H
#define SI32_MATH_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup integer_math Integer Math
 *  @brief Roots, logarithms, averages, distances, geometry, and miscellaneous integer math.
 *
 *  All functions in this module are pure and reentrant.  Functions that
 *  produce a result via pointer write SI32_ERROR_NULL_POINTER when the
 *  output pointer is NULL.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_fixed.h  Fixed-point arithmetic: Q16 and Q31 trigonometry, exponentials, and utility functions.
 *  @see si32_linalg.h  Integer linear algebra: vector dot product, matrix multiply, and determinant.
 *  @see si32_multiprecision.h  Multi-limb integer arithmetic: add, subtract, multiply, shift, and compare.
 *  @see si32_number_theory.h  GCD, LCM, modular arithmetic, primality, combinatorics, and sequences.
 *  @see si32_rational.h  Rational number arithmetic with exact fractions.
 *  @see si32_secd.h  Secondary-value protection: dual-store compare, inverse coding, and heartbeat.
 *  @see si32_stats.h  Integer statistics: min/max, mean, variance (Welford), median, and histogram.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                     | Effect                        | Detection                              | Mitigation                     |
 *  |----------------------------------|-------------------------------|----------------------------------------|--------------------------------|
 *  | Integer sqrt of negative input   | Undefined mathematical result | Sign check at entry                    | Return SI32_ERROR_DOMAIN       |
 *  | Log of zero or negative          | Undefined mathematical result | Positive-value check at entry          | Return SI32_ERROR_DOMAIN       |
 *  | NULL pointer passed              | No result written             | NULL check at entry                    | Return SI32_ERROR_NULL_POINTER |
 *  | Overflow in distance calculation | Incorrect magnitude           | 64-bit intermediate for sum-of-squares | Return SI32_ERROR_OVERFLOW     |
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
 *  - Character width: CHAR_BIT == 8.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Integer square root (floor): largest r such that r*r <= a.
 *
 * Computes floor(sqrt(a)) for a >= 0 using 64-bit Newton-Raphson iteration.
 *
 * @param[in]  a      Non-negative operand.
 * @param[out] result Pointer to store the integer square root.
 * @note Complexity: O(log a); iteration count bounded by input bit-width.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (a < 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_sqrt_f(const si32_t a, si32_t* const result);

/**
 * @brief Integer square root with remainder: a = root*root + rem.
 *
 * Computes the integer square root and remainder: root = isqrt(a),
 * rem = a - root*root. Both values are stored via the output pointers.
 *
 * @param[in]  a    Non-negative operand.
 * @param[out] root Pointer to store the integer square root.
 * @param[out] rem  Pointer to store the remainder (a - root*root).
 * @note Complexity: O(log a); iteration count bounded by input bit-width.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (a < 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *root and *rem are unchanged.
 * @req{MTH_002}
 */
si32_error_t si32_mth_isqrt_rem_f(const si32_t a, si32_t* const root, si32_t* const rem);

/**
 * @brief Check if a value is a perfect square.
 *
 * Computes isqrt(a) and returns SI32_TRUE when root * root == a.
 * Returns SI32_FALSE for negative values.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE if a >= 0 and a == k*k for some integer k, SI32_FALSE otherwise.
 * @req{MTH_003}
 */
SI32_ATTR_CONST si32_bool_t si32_mth_is_perfect_square_f(const si32_t a);

/**
 * @brief Integer cube root (floor): largest r such that r*r*r <= a (for a >= 0)
 *        or smallest r such that r*r*r >= a (for a < 0).
 *
 * Computes floor(cbrt(a)) via Newton's method with exact floor correction.
 * Handles both positive and negative operands symmetrically.
 *
 * @param[in]  a      Operand (any value).
 * @param[out] result Pointer to store the integer cube root.
 * @note Handles INT32_MIN via decrement loop for exact convergence.
 * @note Complexity: O(log a); iteration count bounded by input bit-width.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_004}
 */
si32_error_t si32_mth_cbrt_f(const si32_t a, si32_t* const result);

/**
 * @brief Check if a value is a perfect cube.
 *
 * Computes cbrt(a) and returns SI32_TRUE when k * k * k == a.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE if a == k*k*k for some integer k, SI32_FALSE otherwise.
 * @req{MTH_001}
 */
SI32_ATTR_CONST si32_bool_t si32_mth_is_perfect_cube_f(const si32_t a);

/**
 * @brief Integer base-2 logarithm (floor): floor(log2(a)).
 *
 * Counts bit-length minus one via repeated right-shift.
 *
 * @param[in]  a      Positive operand (a > 0).
 * @param[out] result Pointer to store the result.
 * @note Complexity: O(log a); bounded by bit-width iterations on 32-bit input.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (a <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_log2_f(const si32_t a, si32_t* const result);

/**
 * @brief Integer base-10 logarithm (floor): floor(log10(a)).
 *
 * Counts decimal orders via repeated division by 10.
 *
 * @param[in]  a      Positive operand (a > 0).
 * @param[out] result Pointer to store the result.
 * @note Complexity: O(log a); bounded by digit count of input.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (a <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_log10_f(const si32_t a, si32_t* const result);

/**
 * @brief Count the number of decimal digits in value. Zero has 1 digit.
 *
 * Counts decimal digits of |value| via repeated division by 10.
 * Uses safe absolute value that saturates INT32_MIN to INT32_MAX.
 *
 * @param[in]  value  Input value.
 * @param[out] result Pointer to store the digit count (>= 1).
 * @note Complexity: O(log a); bounded by digit count of input.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_digits10_f(const si32_t value, si32_t* const result);

/**
 * @brief Compute |a - b| without overflow.
 *
 * Computes the absolute difference using a 64-bit intermediate.
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[out] result Pointer to store the absolute difference.
 * @warning Overflows only if |a - b| > INT32_MAX (e.g. a = INT32_MAX, b = INT32_MIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW
 *         (only when |a - b| > INT32_MAX, e.g. a = INT32_MAX, b = INT32_MIN).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_abs_diff_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Overflow-safe midpoint: floor((a + b) / 2) without intermediate overflow.
 *
 * Computes (a + b) / 2 using 64-bit arithmetic to avoid intermediate overflow.
 *
 * @param[in]  a      First value.
 * @param[in]  b      Second value.
 * @param[out] result Pointer to store the midpoint.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_midpoint_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Overflow-safe average: floor((a + b) / 2) rounded toward zero.
 *
 * Computes (a + b) / 2 using 64-bit sum, rounded toward zero.
 *
 * @param[in]  a      First value.
 * @param[in]  b      Second value.
 * @param[out] result Pointer to store the average.
 * @note Rounds toward zero; equivalent to midpoint for same-sign operands.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_avg_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Median of three values (branchless).
 *
 * Selects the middle value of three operands via cascading conditional
 * comparisons without data-dependent branching.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @param[in] c Third value.
 * @return The median of a, b, c; result is always in [min(a,b,c), max(a,b,c)].
 * @req{MTH_001}
 */
SI32_ATTR_CONST si32_t si32_mth_median3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Sum of decimal digits of |n|. digsum(0) = 0.
 *
 * Sums all decimal digits of the absolute value via repeated modulo-10.
 * Uses safe absolute value that saturates INT32_MIN.
 *
 * @param[in]  n      Input value.
 * @param[out] result Pointer to store the digit sum.
 * @note Complexity: O(log a); bounded by digit count of input.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_digsum_f(const si32_t n, si32_t* const result);

/**
 * @brief Compute a*a + b*b with overflow checking.
 *
 * Squares each operand via 64-bit intermediate, sums them, and
 * returns SI32_ERROR_OVERFLOW if the result exceeds INT32_MAX.
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[out] result Pointer to store the sum of squares.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_sum_of_squares_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Integer hypotenuse: floor(sqrt(a*a + b*b)) via 64-bit intermediate.
 *
 * Computes floor(sqrt(a^2 + b^2)) using 64-bit sum-of-squares.
 * No overflow possible on the intermediate sum.
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[out] result Pointer to store the integer hypotenuse.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_hypot_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Return |magnitude| with the sign of sign_source.
 *
 * Computes the safe absolute value of magnitude (INT32_MIN saturates
 * to INT32_MAX), then negates when sign_source < 0.
 *
 * @param[in] magnitude Value whose absolute value is used.
 * @param[in] sign_source Value whose sign is copied.
 * @return |magnitude| with the sign of sign_source. Zero returns +0.
 * @req{MTH_001}
 */
SI32_ATTR_CONST si32_t si32_mth_copysign_f(const si32_t magnitude, const si32_t sign_source);

/**
 * @brief Integer logarithm in arbitrary base: floor(log_base(a)).
 *
 * Counts iterations of division by base until the quotient reaches zero.
 *
 * @param[in]  a      Positive operand (a > 0).
 * @param[in]  base   Logarithm base (must be > 1).
 * @param[out] result Pointer to store the result.
 * @note Complexity: O(log a); iteration count bounded by input bit-width.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (a <= 0 or base <= 1).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_log_f(const si32_t a, const si32_t base, si32_t* const result);

/**
 * @brief Integer n-th root (floor): largest r such that r^n <= a.
 *
 * Newton-style iteration with loop-based power evaluation.
 * Delegates to sqrt/cbrt for n=2,3; uses 64-bit power accumulation.
 *
 * @param[in]  a      Operand (must be >= 0 for even n).
 * @param[in]  n      Root degree (must be > 0).
 * @param[out] result Pointer to store the n-th root.
 * @note Complexity: O(log a); Newton-style iteration bounded by bit-width.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (n <= 0 or a < 0 for even n).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_nth_root_f(const si32_t a, const si32_t n, si32_t* const result);

/**
 * @brief Triangular number: T(n) = n*(n+1)/2 with overflow checking.
 *
 * Computes the n-th triangular number via 64-bit multiply and
 * division, checking that the result fits in 32 bits.
 *
 * @param[in]  n      Non-negative integer.
 * @param[out] result Pointer to store T(n).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (n < 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_triangular_f(const si32_t n, si32_t* const result);

/**
 * @brief Integer linear interpolation: a + (b - a) * t / t_max.
 *
 * Computes a + (b - a) * t / t_max via 64-bit intermediate.
 * The interpolation parameter is expressed as a ratio (t / t_max)
 * to avoid floating-point dependency.
 *
 * @param[in]  a     Start value.
 * @param[in]  b     End value.
 * @param[in]  t     Interpolation parameter.
 * @param[in]  t_max Maximum value of t (must be > 0).
 * @param[out] result Pointer to store the interpolated value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO (t_max == 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_lerp_f(const si32_t a, const si32_t b, const si32_t t, const si32_t t_max, si32_t* const result);

/**
 * @brief Digital root: iterative digit sum until a single digit remains.
 *
 * Computes the digital root by iteratively summing digits until a single
 * digit remains: dr(n) = 1 + ((n-1) mod 9) for n > 0.
 *
 * @param[in]  n      Input value.
 * @param[out] result Pointer to store the digital root (0..9).
 * @note Complexity: O(log a); bounded by digit count of input.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_digital_root_f(const si32_t n, si32_t* const result);

/**
 * @brief Q15.16 fixed-point multiplication.
 *
 * Widens both operands to 64-bit, multiplies, then divides by 2^16
 * to maintain Q15.16 scaling.
 *
 * @param[in] a First Q15.16 value.
 * @param[in] b Second Q15.16 value.
 * @warning For inputs outside the Q15.16 range [-32768, 32768), the result wraps silently.
 *          Callers must ensure operand values are valid Q15.16 representations.
 * @return Product in Q15.16 format (truncated).
 * @req{MTH_001}
 */
SI32_ATTR_CONST si32_t si32_mth_fixed_mul_q16_f(const si32_t a, const si32_t b);

/**
 * @brief Q1.31 fixed-point multiplication.
 *
 * Widens both operands to 64-bit, multiplies, then divides by 2^31
 * to maintain Q1.31 scaling.
 *
 * @param[in] a First Q1.31 value.
 * @param[in] b Second Q1.31 value.
 * @warning For inputs outside the Q1.31 range [-1, 1), the result wraps silently.
 *          Callers must ensure operand values are valid Q1.31 representations.
 * @return Product in Q1.31 format (truncated).
 * @req{MTH_001}
 */
SI32_ATTR_CONST si32_t si32_mth_fixed_mul_q31_f(const si32_t a, const si32_t b);

/**
 * @brief Ceiling log2: ceil(log2(a)).
 *
 * Computes floor(log2(a)) then adds 1 if a is not an exact power of 2.
 *
 * @param[in]  a      Positive operand (a > 0).
 * @param[out] result Pointer to store the result.
 * @note Returns k where 2^(k-1) < a <= 2^k.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (a <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_ilog2_ceil_f(const si32_t a, si32_t* const result);

/**
 * @brief Sum of integers from a to b inclusive using Gauss formula.
 *
 * Computes count*(a+b)/2 using 64-bit intermediate with overflow check.
 *
 * @param[in]  a      Start of range.
 * @param[in]  b      End of range (must be >= a).
 * @param[out] result Pointer to store the sum.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT (a > b),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_sum_range_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Check if a value is a perfect power (a = b^k for some k >= 2).
 *
 * Determines whether the given integer can be expressed as an integer base
 * raised to an integer exponent of at least 2. Tests candidate bases up to
 * a safe bound derived from the value's bit-width.
 *
 * @param[in]  a      Value to test.
 * @param[out] result Pointer to store SI32_TRUE or SI32_FALSE.
 * @note Complexity: O(log a); tests candidate bases bounded by bit-width of a.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result == SI32_TRUE or *result == SI32_FALSE.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_is_perfect_power_f(const si32_t a, si32_bool_t* const result);

/**
 * @brief Maximum of three values.
 *
 * Returns the largest of three values. Equivalent to a conditional select but
 * can be implemented branchlessly for consistent timing.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @param[in] c Third value.
 * @return max(a, b, c).
 * @req{MTH_001}
 */
SI32_ATTR_CONST si32_t si32_mth_max3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Minimum of three values.
 *
 * Returns the smallest of three values. Equivalent to a conditional select but
 * can be implemented branchlessly for consistent timing.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @param[in] c Third value.
 * @return min(a, b, c).
 * @req{MTH_001}
 */
SI32_ATTR_CONST si32_t si32_mth_min3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Clamp value to [-limit, +limit] symmetrically.
 *
 * Returns value if |value| <= limit, otherwise returns +limit or -limit.
 *
 * @param[in]  value  Value to clamp.
 * @param[in]  limit  Positive limit (must be >= 0).
 * @param[out] result Pointer to store the clamped value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (limit < 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_clamp_symmetric_f(const si32_t value, const si32_t limit, si32_t* const result);

/**
 * @brief Sign of the product a * b without computing the product.
 *
 * Determines the sign from the operand signs alone: returns zero if
 * either is zero, negative if signs differ, positive if signs match.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @return SI32_SIGN_NEGATIVE, SI32_SIGN_ZERO, or SI32_SIGN_POSITIVE.
 * @req{MTH_001}
 */
SI32_ATTR_CONST si32_sign_t si32_mth_sign_of_product_f(const si32_t a, const si32_t b);

/**
 * @brief Manhattan distance in 2D: |dx| + |dy| with overflow check.
 *
 * Computes the absolute values of dx and dy via 64-bit widening
 * (handling INT32_MIN safely) and sums them, returning
 * SI32_ERROR_OVERFLOW if the sum exceeds INT32_MAX.
 *
 * @param[in]  dx     Horizontal distance.
 * @param[in]  dy     Vertical distance.
 * @param[out] result Pointer to store the Manhattan distance.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_manhattan2d_f(const si32_t dx, const si32_t dy, si32_t* const result);

/**
 * @brief Chebyshev distance in 2D: max(|dx|, |dy|).
 *
 * Computes the absolute value of each component and returns the maximum.
 *
 * @param[in]  dx     Horizontal distance.
 * @param[in]  dy     Vertical distance.
 * @param[out] result Pointer to store the Chebyshev distance.
 * @warning Returns SI32_ERROR_OVERFLOW if either component is INT32_MIN.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW
 *         (abs(INT32_MIN) is unrepresentable).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_chebyshev2d_f(const si32_t dx, const si32_t dy, si32_t* const result);

/**
 * @brief Weighted average: (a * wa + b * wb) / (wa + wb) via 64-bit intermediate.
 *
 * Computes the weighted average using 64-bit numerator and denominator.
 *
 * @param[in]  a      First value.
 * @param[in]  wa     Weight for a (must be >= 0).
 * @param[in]  b      Second value.
 * @param[in]  wb     Weight for b (must be >= 0).
 * @param[out] result Pointer to store the weighted average.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO (wa + wb == 0),
 *         SI32_ERROR_DOMAIN (negative weight), or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_weighted_avg_f(const si32_t a, const si32_t wa, const si32_t b, const si32_t wb,
                                     si32_t* const result);

/**
 * @brief Overflow-safe arithmetic mean of three values: floor((a + b + c) / 3).
 *
 * Computes (a + b + c) / 3 using a 64-bit sum to avoid intermediate overflow.
 *
 * @param[in]  a      First value.
 * @param[in]  b      Second value.
 * @param[in]  c      Third value.
 * @param[out] result Pointer to store the mean.
 * @note Truncates toward zero; no overflow possible on 3-element 32-bit sum.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_arithmetic_mean3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result);

/**
 * @brief Square of the geometric mean: a * b (useful for ratio comparison without sqrt).
 *
 * Computes a * b using 64-bit widening with overflow check.
 *
 * @param[in]  a      First value.
 * @param[in]  b      Second value.
 * @param[out] result Pointer to store a * b.
 * @warning Returns SI32_ERROR_OVERFLOW if product exceeds INT32 range.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_geometric_mean_sq_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Smallest Fibonacci number greater than or equal to n.
 *
 * Iterates F_k = F_{k-1} + F_{k-2} starting from F_0=0, F_1=1
 * until F_k >= n. Detects overflow on the sum check.
 *
 * @param[in]  n      Non-negative target value.
 * @param[out] result Pointer to store the Fibonacci number.
 * @note Complexity: O(n); iterates until the Fibonacci value meets or exceeds input.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (n < 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_next_fibonacci_f(const si32_t n, si32_t* const result);

/**
 * @brief Compute the n-th Catalan number with overflow checking.
 *
 * Iteratively computes C_n = C(2n, n) / (n + 1) via 64-bit
 * intermediate, checking for overflow at each multiplication step.
 *
 * @param[in]  n      Non-negative integer.
 * @param[out] result Pointer to store C_n.
 * @note Complexity: O(n); iterates n steps to compute the n-th Catalan number.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (n < 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_catalan_f(const si32_t n, si32_t* const result);

/**
 * @brief Permutation P(n, k) = n! / (n - k)! with overflow checking.
 *
 * Iteratively multiplies n * (n-1) * ... * (n-k+1) via 64-bit
 * intermediate, checking for overflow at each step.
 *
 * @param[in]  n      Total items (must be >= 0).
 * @param[in]  k      Items chosen (must be in [0, n]).
 * @param[out] result Pointer to store P(n, k).
 * @note Complexity: O(k); iterates k multiplications to compute P(n,k).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (n < 0 or k < 0),
 *         SI32_ERROR_INVALID_ARGUMENT (k > n), or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_permutation_f(const si32_t n, const si32_t k, si32_t* const result);

/**
 * @brief Compute percentage: (value * percent) / 100 via 64-bit intermediate.
 *
 * Computes (value * percent) / 100 using a 64-bit product.
 *
 * @param[in]  value   Base value.
 * @param[in]  percent Percentage (can be negative).
 * @param[out] result  Pointer to store the result.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_percent_f(const si32_t value, const si32_t percent, si32_t* const result);

/**
 * @brief Compute per-mille: (value * permille) / 1000 via 64-bit intermediate.
 *
 * Computes (value * permille) / 1000 using a 64-bit product.
 *
 * @param[in]  value    Base value.
 * @param[in]  permille Per-mille factor (can be negative).
 * @param[out] result   Pointer to store the result.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_permille_f(const si32_t value, const si32_t permille, si32_t* const result);

/**
 * @brief Check if a/b == c/d by testing a*d == b*c via 64-bit cross-multiply.
 *
 * Tests whether two fractions are equal without performing actual division,
 * using 64-bit cross-multiplication to avoid intermediate overflow. This is
 * exact for all 32-bit numerator/denominator pairs.
 *
 * @param[in] a Numerator of first fraction.
 * @param[in] b Denominator of first fraction (not validated by the function; must not be 0).
 * @param[in] c Numerator of second fraction.
 * @param[in] d Denominator of second fraction (not validated by the function; must not be 0).
 * @return SI32_TRUE if proportional, SI32_FALSE otherwise.
 * @req{MTH_001}
 */
SI32_ATTR_CONST si32_bool_t si32_mth_proportion_f(const si32_t a, const si32_t b, const si32_t c, const si32_t d);

/**
 * @brief 2D cross product: ax*by - ay*bx via 64-bit intermediate.
 *
 * Computes the cross product, which yields a vector (3D) or scalar (2D)
 * perpendicular to the input vectors. Used for orientation tests and area
 * computations.
 *
 * @param[in]  ax X component of first vector.
 * @param[in]  ay Y component of first vector.
 * @param[in]  bx X component of second vector.
 * @param[in]  by Y component of second vector.
 * @param[out] result Pointer to store the cross product.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_cross2d_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by,
                                si32_t* const result);

/**
 * @brief 2D dot product: ax*bx + ay*by via 64-bit intermediate.
 *
 * Computes the dot (inner) product of two vectors, which is the sum of
 * element-wise products. Overflow is checked using wider intermediate
 * arithmetic.
 *
 * @param[in]  ax X component of first vector.
 * @param[in]  ay Y component of first vector.
 * @param[in]  bx X component of second vector.
 * @param[in]  by Y component of second vector.
 * @param[out] result Pointer to store the dot product.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_dot2d_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by, si32_t* const result);

/**
 * @brief Orientation of triangle PQR: -1 (CW), 0 (collinear), +1 (CCW).
 *
 * Computes the signed area via 2D cross product (Q-P) x (R-P)
 * using 64-bit intermediate to avoid overflow.
 *
 * @param[in]  px X coordinate of point P.
 * @param[in]  py Y coordinate of point P.
 * @param[in]  qx X coordinate of point Q.
 * @param[in]  qy Y coordinate of point Q.
 * @param[in]  rx X coordinate of point R.
 * @param[in]  ry Y coordinate of point R.
 * @param[out] result Pointer to store the orientation (-1, 0, or +1).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_orientation2d_f(const si32_t px, const si32_t py, const si32_t qx, const si32_t qy,
                                      const si32_t rx, const si32_t ry, si32_t* const result);

/**
 * @brief 3D integer hypotenuse: floor(sqrt(a^2 + b^2 + c^2)).
 *
 * Computes floor(sqrt(a^2 + b^2 + c^2)) using 64-bit sum-of-squares.
 * No overflow possible on the intermediate sum.
 *
 * @param[in]  a      First component.
 * @param[in]  b      Second component.
 * @param[in]  c      Third component.
 * @param[out] result Pointer to store the hypotenuse.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_hypot3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result);

/**
 * @brief 3D dot product: ax*bx + ay*by + az*bz with overflow check.
 *
 * Computes all three 64-bit partial products and sums them,
 * returning SI32_ERROR_OVERFLOW if the result does not fit in
 * 32 bits.
 *
 * @param[in]  ax X component of first vector.
 * @param[in]  ay Y component of first vector.
 * @param[in]  az Z component of first vector.
 * @param[in]  bx X component of second vector.
 * @param[in]  by Y component of second vector.
 * @param[in]  bz Z component of second vector.
 * @param[out] result Pointer to store the dot product.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_dot3d_f(const si32_t ax, const si32_t ay, const si32_t az, const si32_t bx, const si32_t by,
                              const si32_t bz, si32_t* const result);

/**
 * @brief X component of 3D cross product: ay*bz - az*by.
 *
 * Computes the cross product, which yields a vector (3D) or scalar (2D)
 * perpendicular to the input vectors. Used for orientation tests and area
 * computations.
 *
 * @param[in]  ay Y component of first vector.
 * @param[in]  az Z component of first vector.
 * @param[in]  by Y component of second vector.
 * @param[in]  bz Z component of second vector.
 * @param[out] result Pointer to store the X component.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_cross3d_x_f(const si32_t ay, const si32_t az, const si32_t by, const si32_t bz,
                                  si32_t* const result);

/**
 * @brief Y component of 3D cross product: az*bx - ax*bz.
 *
 * Computes the cross product, which yields a vector (3D) or scalar (2D)
 * perpendicular to the input vectors. Used for orientation tests and area
 * computations.
 *
 * @param[in]  az Z component of first vector.
 * @param[in]  ax X component of first vector.
 * @param[in]  bz Z component of second vector.
 * @param[in]  bx X component of second vector.
 * @param[out] result Pointer to store the Y component.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_cross3d_y_f(const si32_t az, const si32_t ax, const si32_t bz, const si32_t bx,
                                  si32_t* const result);

/**
 * @brief Z component of 3D cross product: ax*by - ay*bx.
 *
 * Computes the cross product, which yields a vector (3D) or scalar (2D)
 * perpendicular to the input vectors. Used for orientation tests and area
 * computations.
 *
 * @param[in]  ax X component of first vector.
 * @param[in]  ay Y component of first vector.
 * @param[in]  bx X component of second vector.
 * @param[in]  by Y component of second vector.
 * @param[out] result Pointer to store the Z component.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_cross3d_z_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by,
                                  si32_t* const result);

/**
 * @brief Ceiling log base 10: ceil(log10(a)).
 *
 * Computes floor(log10(a)) then adds 1 if a is not an exact power of 10.
 *
 * @param[in]  a      Operand (must be > 0).
 * @param[out] result Pointer to store the ceiling log10.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_ilog10_ceil_f(const si32_t a, si32_t* const result);

/**
 * @brief Integer harmonic mean: 2*a*b / (a + b) via 64-bit intermediate.
 *
 * Computes 2ab/(a+b) using 64-bit numerator and integer division.
 *
 * @param[in]  a      First value (must be > 0).
 * @param[in]  b      Second value (must be > 0).
 * @param[out] result Pointer to store the harmonic mean.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_harmonic_mean_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief 3D Manhattan distance: |dx| + |dy| + |dz|.
 *
 * Computes the sum of absolute values of three components using
 * 64-bit intermediate with overflow check.
 *
 * @param[in]  dx     Delta X.
 * @param[in]  dy     Delta Y.
 * @param[in]  dz     Delta Z.
 * @param[out] result Pointer to store the distance.
 * @warning Returns SI32_ERROR_OVERFLOW if any component is INT32_MIN.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_manhattan3d_f(const si32_t dx, const si32_t dy, const si32_t dz, si32_t* const result);

/**
 * @brief 3D Chebyshev distance: max(|dx|, |dy|, |dz|).
 *
 * Computes the absolute value of each component and returns the maximum.
 *
 * @param[in]  dx     Delta X.
 * @param[in]  dy     Delta Y.
 * @param[in]  dz     Delta Z.
 * @param[out] result Pointer to store the distance.
 * @warning Returns SI32_ERROR_OVERFLOW if any component is INT32_MIN.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW
 *         (abs(INT32_MIN) is unrepresentable).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{MTH_001}
 */
si32_error_t si32_mth_chebyshev3d_f(const si32_t dx, const si32_t dy, const si32_t dz, si32_t* const result);

/**
 * @brief Check if two values have the same sign (zero matches both).
 *
 * Returns SI32_TRUE when both values are non-negative, both are
 * non-positive, or either is zero.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE if same sign or either is zero, SI32_FALSE otherwise.
 * @req{MTH_001}
 */
SI32_ATTR_CONST si32_bool_t si32_mth_same_sign_f(const si32_t a, const si32_t b);

/** @} */

#endif /* SI32_MATH_H */
