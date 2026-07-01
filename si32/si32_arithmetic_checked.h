// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_arithmetic_checked.h
 * @brief Checked arithmetic operations with overflow detection.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Every operation in this module uses a wider intermediate type (typically
 * @c si32_i64_t) to detect whether the mathematical result can be represented
 * as a 32-bit signed integer.  This header provides operations to:
 *
 *  - add, subtract, multiply, and negate with overflow detection;
 *  - compute absolute value and square with overflow detection;
 *  - shift left with overflow detection;
 *  - pre-test operand pairs via pure overflow predicates (will-overflow queries);
 *  - guarantee the unchanged-on-error contract for all output pointers.
 *
 * Fallible functions return @c SI32_ERROR_OVERFLOW when the result is
 * unrepresentable and leave the output pointer unchanged.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_ARITHMETIC_CHECKED_H
#define SI32_ARITHMETIC_CHECKED_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup arithmetic_checked Arithmetic -- Checked
 *  @brief Checked arithmetic with overflow detection and overflow predicates.
 *
 *  All functions in this module are pure and reentrant.  Functions that
 *  produce a result via pointer write SI32_ERROR_NULL_POINTER when the
 *  output pointer is NULL; the pointed-to value is left unchanged on error.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *
 *  @see si32_arithmetic_saturating.h  Saturating (clamping) arithmetic variant.
 *  @see si32_arithmetic_wrapping.h  Wrapping (modular) arithmetic variant.
 *  @see si32_division.h  Division variants with floor, ceiling, rounding, Euclidean, and.
 *  @see si32_fixed.h  Fixed-point arithmetic: Q16 and Q31 trigonometry, exponentials, and utility functions.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                            | Effect                                | Detection                                                            | Mitigation                                                                                                             |
 *  |-----------------------------------------|---------------------------------------|----------------------------------------------------------------------|------------------------------------------------------------------------------------------------------------------------|
 *  | Overflow not detected                   | Incorrect result silently stored      | 64-bit widening and range check                                      | Return SI32_ERROR_OVERFLOW                                                                                             |
 *  | NULL output pointer                     | No result written                     | NULL check at entry                                                  | Return SI32_ERROR_NULL_POINTER                                                                                         |
 *  | Compiler optimizes away overflow check  | Signed overflow becomes UB            | Widening both operands to si32_i64_t before the arithmetic operation | No signed overflow occurs in the 64-bit intermediate; GCC/Clang undefined-behaviour sanitizers verify no UB under test |
 *  | Predicate returns wrong overflow status | Caller proceeds with unsafe operation | MC/DC coverage of predicate logic                                    | Full boundary-value test suite                                                                                         |
 *  | Division by zero (b == 0)               | No result computed; divider stalls    | b == 0 check at entry                                                | Return SI32_ERROR_DIVIDE_BY_ZERO                                                                                       |
 *  | Negative exponent passed to pow_f       | No result computed                    | exp < 0 check at entry                                               | Return SI32_ERROR_INVALID_ARGUMENT                                                                                     |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Char width: CHAR_BIT == 8 assumed throughout.
 *  - Widening: A 64-bit signed integer type (si32_i64_t) is available for widening operations.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required.
 *  - Compiler flags: -std=c99 -Wall -Wextra -Werror -Wconversion -Wsign-conversion assumed.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 */
/* clang-format on */

/**
 * @brief Compute a + b with overflow checking.
 *
 * Widens both operands to 64 bits, adds, and checks whether the
 * result fits in [INT32_MIN, INT32_MAX] before storing.
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[out] result Pointer to store the sum.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_add_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Compute a - b with overflow checking.
 *
 * Widens both operands to 64 bits, subtracts, and checks whether
 * the result fits in [INT32_MIN, INT32_MAX] before storing.
 *
 * @param[in]  a      Minuend.
 * @param[in]  b      Subtrahend.
 * @param[out] result Pointer to store the difference.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_002}
 */
si32_error_t si32_chk_sub_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Compute a * b with overflow checking.
 *
 * Multiplies via 64-bit intermediate and checks whether the product
 * fits in [INT32_MIN, INT32_MAX] before truncating back to 32 bits.
 *
 * @param[in]  a      First factor.
 * @param[in]  b      Second factor.
 * @param[out] result Pointer to store the product.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_003}
 */
si32_error_t si32_chk_mul_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Compute a / b (truncated toward zero) with error checking.
 *
 * Performs truncated signed division, detecting division by zero
 * and the INT32_MIN / -1 overflow case.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor; SI32_ERROR_DIVIDE_BY_ZERO is returned for b == 0.
 * @param[out] result Pointer to store the quotient.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW (INT32_MIN / -1).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_004}
 */
si32_error_t si32_chk_div_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Compute a % b (remainder, sign follows dividend) with error checking.
 *
 * Performs checked modulo with the same precondition checks as division:
 * null pointer, zero divisor, and INT32_MIN % -1 (which is undefined in C).
 * If any precondition fails the output pointer is left unchanged.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor; SI32_ERROR_DIVIDE_BY_ZERO is returned for b == 0.
 * @param[out] result Pointer to store the remainder.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW (INT32_MIN %% -1).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_mod_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Compute -a with overflow checking.
 *
 * Performs checked negation. The only 32-bit value that cannot be negated is
 * INT32_MIN, as its positive counterpart exceeds INT32_MAX. If the result is
 * unrepresentable, SI32_ERROR_OVERFLOW is returned and the output pointer is
 * left unchanged.
 *
 * @param[in]  a      Operand.
 * @param[out] result Pointer to store the negation.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW (a == INT32_MIN).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_neg_f(const si32_t a, si32_t* const result);

/**
 * @brief Compute |a| with overflow checking.
 *
 * Returns the absolute value of a. The only unrepresentable case is
 * a == INT32_MIN, for which SI32_ERROR_OVERFLOW is returned.
 *
 * @param[in]  a      Operand.
 * @param[out] result Pointer to store the absolute value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW (a == INT32_MIN).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_abs_f(const si32_t a, si32_t* const result);

/**
 * @brief Compute base^exp with overflow checking.
 *
 * Uses binary exponentiation (repeated squaring) with 64-bit
 * intermediate overflow checks at each multiply step.
 *
 * @param[in]  base   Base value.
 * @param[in]  exp    Exponent; SI32_ERROR_INVALID_ARGUMENT is returned for exp < 0.
 * @param[out] result Pointer to store the power.
 * @note Complexity: O(log exp).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER,
 *         SI32_ERROR_INVALID_ARGUMENT (exp < 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_pow_f(const si32_t base, const si32_t exp, si32_t* const result);

/**
 * @brief Fused multiply-add: compute a * b + c using a 64-bit intermediate.
 *
 * Computes a * b + c using a 64-bit intermediate for the product, avoiding
 * premature overflow that would occur if the multiplication were performed
 * separately in 32-bit arithmetic. The final sum is checked for 32-bit
 * representability.
 *
 * @param[in]  a      First factor.
 * @param[in]  b      Second factor.
 * @param[in]  c      Addend.
 * @param[out] result Pointer to store the result.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_fma_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result);

/**
 * @brief Multiply-accumulate: acc + a * b using a 64-bit intermediate.
 *
 * Adds the product a * b to the accumulator using a 64-bit intermediate for
 * the multiplication step, preventing premature overflow. It is a fundamental
 * building block for dot products and FIR filter computations.
 *
 * @param[in]  acc    Accumulator.
 * @param[in]  a      First factor.
 * @param[in]  b      Second factor.
 * @param[out] result Pointer to store the result.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_mac_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Compute a + 1 with overflow checking.
 *
 * Returns SI32_ERROR_OVERFLOW when a == INT32_MAX.
 *
 * @param[in]  a      Operand.
 * @param[out] result Pointer to store the incremented value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_incr_f(const si32_t a, si32_t* const result);

/**
 * @brief Compute a - 1 with overflow checking.
 *
 * Returns SI32_ERROR_OVERFLOW when a == INT32_MIN.
 *
 * @param[in]  a      Operand.
 * @param[out] result Pointer to store the decremented value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_decr_f(const si32_t a, si32_t* const result);

/**
 * @brief Compute a + b + c with overflow checking.
 *
 * Sums all three operands via 64-bit intermediate and checks
 * whether the result fits in [INT32_MIN, INT32_MAX].
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[in]  c      Third operand.
 * @param[out] result Pointer to store the sum.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_add3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result);

/**
 * @brief Full 64-bit product of a * b, split into two 32-bit halves.
 *
 * Produces the full 64-bit signed product of two 32-bit operands, returning
 * the result split into high and low halves. Useful for multi-precision
 * arithmetic and detecting overflow without discarding the upper bits.
 *
 * @param[in]  a   First factor.
 * @param[in]  b   Second factor.
 * @param[out] hi  Pointer to store the high 32 bits of the 64-bit product.
 * @param[out] lo  Pointer to store the low 32 bits of the 64-bit product.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_widening_mul_f(const si32_t a, const si32_t b, si32_t* const hi, si32_t* const lo);

/**
 * @brief High 32 bits of the 64-bit product a * b.
 *
 * Returns the upper 32 bits of the signed 64-bit product, useful for
 * fixed-point multiplication where only the high word is needed, overflow
 * detection, and multi-precision arithmetic chains.
 *
 * @param[in] a First factor.
 * @param[in] b Second factor.
 * @return Upper 32 bits of the signed 64-bit product.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_t si32_chk_mulhi_f(const si32_t a, const si32_t b);

/**
 * @brief Compute a*a + b*b + c*c with overflow checking using a 64-bit intermediate.
 *
 * Squares each operand via 64-bit multiply, accumulating term by
 * term and checking for 32-bit overflow after each addition.
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[in]  c      Third operand.
 * @param[out] result Pointer to store the sum of squares.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_sumsq3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result);

/**
 * @brief Checked square: a * a with overflow detection via 64-bit intermediate.
 *
 * Computes a * a using a 64-bit intermediate to correctly detect whether the
 * result fits within 32-bit signed range before storing it.
 *
 * @param[in]  a      Operand.
 * @param[out] result Pointer to store a^2.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_square_f(const si32_t a, si32_t* const result);

/**
 * @brief Checked cube: a * a * a with overflow detection via 64-bit intermediate.
 *
 * Computes a * a * a using 64-bit intermediates to correctly detect overflow
 * at each multiplication step before storing the final result.
 *
 * @param[in]  a      Operand.
 * @param[out] result Pointer to store a^3.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_cube_f(const si32_t a, si32_t* const result);

/**
 * @brief Checked difference of squares: a^2 - b^2.
 *
 * Computes a^2 - b^2 using 64-bit intermediates to avoid overflow during
 * the squaring operations. The final difference is checked for 32-bit
 * representability before storing.
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[out] result Pointer to store a^2 - b^2.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_diff_of_squares_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Check if a + b would overflow.
 *
 * Widens to 64 bits and tests whether the sum falls outside
 * [INT32_MIN, INT32_MAX].
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @return SI32_TRUE if overflow would occur, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_add_overflows_f(const si32_t a, const si32_t b);

/**
 * @brief Check if a - b would overflow.
 *
 * Widens to 64 bits and tests whether the difference falls outside
 * [INT32_MIN, INT32_MAX].
 *
 * @param[in] a Minuend.
 * @param[in] b Subtrahend.
 * @return SI32_TRUE if overflow would occur, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_sub_overflows_f(const si32_t a, const si32_t b);

/**
 * @brief Check if a * b would overflow.
 *
 * Multiplies via 64-bit intermediate and tests whether the product
 * falls outside [INT32_MIN, INT32_MAX].
 *
 * @param[in] a First factor.
 * @param[in] b Second factor.
 * @return SI32_TRUE if overflow would occur, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_mul_overflows_f(const si32_t a, const si32_t b);

/**
 * @brief Check if a / b would overflow (INT32_MIN / -1).
 *
 * Returns SI32_TRUE only when a == INT32_MIN and b == -1.
 *
 * @param[in] a Dividend.
 * @param[in] b Divisor.
 * @return SI32_TRUE if overflow would occur, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_div_overflows_f(const si32_t a, const si32_t b);

/**
 * @brief Check if -a would overflow (a == INT32_MIN).
 *
 * Returns SI32_TRUE only when a == INT32_MIN.
 *
 * @param[in] a Operand.
 * @return SI32_TRUE if overflow would occur, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_neg_overflows_f(const si32_t a);

/**
 * @brief Check if |a| would overflow (a == INT32_MIN).
 *
 * Returns SI32_TRUE only when a == INT32_MIN.
 *
 * @param[in] a Operand.
 * @return SI32_TRUE if overflow would occur, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_abs_overflows_f(const si32_t a);

/**
 * @brief Check if base^exp would overflow.
 *
 * Iteratively multiplies via 64-bit intermediate, returning
 * SI32_TRUE as soon as the accumulated product exceeds the
 * 32-bit range.
 *
 * @note Returns @c SI32_FALSE when @p exp is negative (a negative exponent
 *       does not cause integer overflow; it produces a fractional result
 *       that is not representable in integer arithmetic).
 * @note Complexity: O(exp). For large exponents, prefer si32_chk_pow_f which has O(log exp) complexity.
 *
 * @param[in] base Base value.
 * @param[in] exp  Exponent (non-negative for meaningful results).
 * @return SI32_TRUE if overflow would occur, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_pow_overflows_f(const si32_t base, const si32_t exp);

/**
 * @brief Check if a * b + c would overflow.
 *
 * Computes the fused multiply-add via 64-bit intermediate and
 * tests whether the result falls outside [INT32_MIN, INT32_MAX].
 *
 * @param[in] a First factor.
 * @param[in] b Second factor.
 * @param[in] c Addend.
 * @return SI32_TRUE if overflow would occur, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_fma_overflows_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Check if a << shift would overflow.
 *
 * Tests whether any set bit of |a| would be shifted into or past
 * bit 31, using unsigned magnitude and a 31-bit capacity check.
 *
 * @param[in] a     Value to shift.
 * @param[in] shift Number of positions to shift left.
 * @return SI32_TRUE if overflow would occur, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_shl_overflows_f(const si32_t a, const si32_t shift);

/**
 * @brief Compute a - b - c with overflow checking.
 *
 * Subtracts both operands via 64-bit intermediate and checks
 * whether the result fits in [INT32_MIN, INT32_MAX].
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[in]  c      Third operand.
 * @param[out] result Pointer to store the difference.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_sub3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result);

/**
 * @brief Compute a + b + c + d with overflow checking.
 *
 * Sums all four operands via 64-bit intermediate and checks
 * whether the result fits in [INT32_MIN, INT32_MAX].
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[in]  c      Third operand.
 * @param[in]  d      Fourth operand.
 * @param[out] result Pointer to store the sum.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all output parameters are unchanged.
 * @req{CHK_001}
 */
si32_error_t si32_chk_add4_f(const si32_t a, const si32_t b, const si32_t c, const si32_t d, si32_t* const result);

/**
 * @brief Check if a + 1 would overflow (a == INT32_MAX).
 *
 * Returns SI32_TRUE only when a == INT32_MAX.
 *
 * @param[in] a Operand.
 * @return SI32_TRUE if overflow would occur, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_incr_overflows_f(const si32_t a);

/**
 * @brief Check if a - 1 would overflow (a == INT32_MIN).
 *
 * Returns SI32_TRUE only when a == INT32_MIN.
 *
 * @param[in] a Operand.
 * @return SI32_TRUE if overflow would occur, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_decr_overflows_f(const si32_t a);

/**
 * @brief Check if a + b + c would overflow.
 *
 * Sums all three operands via 64-bit intermediate and tests
 * whether the result falls outside [INT32_MIN, INT32_MAX].
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @param[in] c Third operand.
 * @return SI32_TRUE if overflow would occur, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_add3_overflows_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Check if a * b would overflow a 64-bit result.
 *
 * Tests whether the product of two 32-bit signed operands would exceed the
 * representable range of a 64-bit signed integer.  Because the product of
 * two 32-bit values always fits in 64 bits, this function currently returns
 * @c SI32_FALSE for all inputs.  It is provided for interface symmetry with
 * the 32-bit overflow predicates and for forward-compatibility if the
 * library extend to wider operand types.
 *
 * @param[in] a First factor.
 * @param[in] b Second factor.
 * @return SI32_TRUE if the 64-bit product would overflow, SI32_FALSE otherwise.
 * @req{CHK_001}
 */
SI32_ATTR_CONST si32_bool_t si32_chk_mul_overflows_64_f(const si32_t a, const si32_t b);

/** @} */

#endif /* SI32_ARITHMETIC_CHECKED_H */
