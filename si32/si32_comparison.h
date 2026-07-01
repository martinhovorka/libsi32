// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_comparison.h
 * @brief Integer comparison predicates and relational tests.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Pure comparison predicates and relational tests on si32_t values.
 * This header provides operations to:
 *
 *  - perform three-way comparison (less/equal/greater);
 *  - test equality, inequality, and all relational operators;
 *  - compute min, max, and min/max pairs for 2 and 3 values;
 *  - clamp a value to a closed interval [lo, hi];
 *  - classify sign (negative, zero, positive);
 *  - test zero, positive, negative, even, odd, and divisibility;
 *  - check inclusive and exclusive range membership;
 *  - compare values by absolute magnitude.
 *
 * All functions are marked SI32_ATTR_CONST and suitable for use in
 * constant expressions and signal-processing inner loops.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_COMPARISON_H
#define SI32_COMPARISON_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup comparison Comparison and Predicates
 *  @brief Three-way and relational comparisons, sign classification, and value predicates.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_constants.h
 *  @see si32_algorithm.h
 *  @see si32_constant_time.h  Branchless, constant-time operations to resist timing side-channels.
 *  @see si32_interval.h  Closed-interval arithmetic: construction, set operations, and clamping.
 *  @see si32_range.h  Range mapping, clamping, and scaling helpers.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                         | Effect                                  | Detection                                | Mitigation                               |
 *  |--------------------------------------|-----------------------------------------|------------------------------------------|------------------------------------------|
 *  | Three-way compare returns wrong sign | Incorrect sort/branch decision          | Full boundary-value coverage             | Subtraction via 64-bit to avoid overflow |
 *  | Sign classification error at zero    | Zero misidentified as positive/negative | Explicit zero-check branch               | Separate zero path in logic              |
 *  | NULL pointer passed                  | No result written                       | NULL check at entry                      | Return SI32_ERROR_NULL_POINTER           |
 *  | Near-equal tolerance overflow        | False equality for distant values       | Unsigned absolute-difference computation | Check tolerance <= INT32_MAX             |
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
 *  - Compiler flags: @c -std=c99 -Wall -Wextra; 64-bit widening via @c si32_i64_t requires no special flags on ILP32/LP64 targets.
 *  - CHAR_BIT == 8 (required for correct type-width interpretation).
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Three-way comparison.
 *
 * Performs a three-way comparison returning a trichotomy value that indicates
 * whether the first operand is less than, equal to, or greater than the
 * second.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_LESS, SI32_EQUAL, or SI32_GREATER.
 * @req{CMP_001}
 */
SI32_ATTR_CONST si32_comparison_t si32_cmp_cmp_f(const si32_t a, const si32_t b);

/**
 * @brief Equality test: a == b.
 *
 * Tests whether two values are numerically equal. Returns a library boolean
 * type suitable for use in branchless conditional expressions.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_002}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_eq_f(const si32_t a, const si32_t b);

/**
 * @brief Inequality test: a != b.
 *
 * Tests whether two values differ numerically. Returns a library boolean type
 * suitable for use in branchless conditional expressions.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_003}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_ne_f(const si32_t a, const si32_t b);

/**
 * @brief Less-than test: a < b.
 *
 * Tests the strict less-than ordering relation between two values. Returns a
 * library boolean type for consistent predicate composition.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_004}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_lt_f(const si32_t a, const si32_t b);

/**
 * @brief Less-than-or-equal test: a <= b.
 *
 * Tests the non-strict less-than-or-equal ordering relation. Returns a library
 * boolean type for consistent predicate composition.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_005}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_le_f(const si32_t a, const si32_t b);

/**
 * @brief Greater-than test: a > b.
 *
 * Tests the strict greater-than ordering relation between two values. Returns
 * a library boolean type for consistent predicate composition.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_006}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_gt_f(const si32_t a, const si32_t b);

/**
 * @brief Greater-than-or-equal test: a >= b.
 *
 * Tests the non-strict greater-than-or-equal ordering relation. Returns a
 * library boolean type for consistent predicate composition.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_007}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_ge_f(const si32_t a, const si32_t b);

/**
 * @brief Return both min and max of two values in a single call.
 *
 * Computes both the minimum and maximum of two values simultaneously, storing
 * each through a separate output pointer. More efficient than calling min and
 * max separately when both extremes are needed.
 *
 * @param[in]  a   First value.
 * @param[in]  b   Second value.
 * @param[out] min Pointer to store the minimum.
 * @param[out] max Pointer to store the maximum.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *min and *max contain the minimum and maximum of {a, b}, respectively.
 * @post On any error return, *min and *max are unchanged.
 * @req{CMP_008}
 */
si32_error_t si32_cmp_minmax_f(const si32_t a, const si32_t b, si32_t* const min, si32_t* const max);

/**
 * @brief Return min and max of three values.
 *
 * Finds both the minimum and maximum among three input values using an optimal
 * number of comparisons, storing each through a separate output pointer.
 *
 * @param[in]  a   First value.
 * @param[in]  b   Second value.
 * @param[in]  c   Third value.
 * @param[out] min Pointer to store the minimum.
 * @param[out] max Pointer to store the maximum.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *min <= *max and both values are elements of {a, b, c}.
 * @post On any error return, *min and *max are unchanged.
 * @req{CMP_009}
 */
si32_error_t si32_cmp_minmax3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const min, si32_t* const max);

/**
 * @brief Clamp value to closed interval [lo, hi].
 *
 * Returns lo if value < lo, hi if value > hi, otherwise value unchanged.
 * Standard clamping operation suitable for saturating arithmetic.
 *
 * @pre lo <= hi (not validated by the function).
 *
 * @param[in] value Input value.
 * @param[in] lo    Lower bound.
 * @param[in] hi    Upper bound.
 * @return Clamped value: lo, value, or hi.
 * @note If lo > hi, the result is implementation-defined. Caller is responsible for ensuring lo <= hi.
 * @req{CMP_026}
 */
SI32_ATTR_CONST si32_t si32_cmp_clamp_to_range_f(const si32_t value, const si32_t lo, const si32_t hi);

/**
 * @brief Classify the sign of a value.
 *
 * Returns the sign classification (negative, zero, or positive) as an
 * enumerated type. Useful for dispatch tables and sign-dependent branching.
 *
 * @param[in] a Value to classify.
 * @return SI32_SIGN_NEGATIVE, SI32_SIGN_ZERO, or SI32_SIGN_POSITIVE.
 * @req{CMP_010}
 */
SI32_ATTR_CONST si32_sign_t si32_cmp_sign_f(const si32_t a);

/**
 * @brief Check if a == 0.
 *
 * Returns SI32_TRUE when a equals zero.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_011}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_is_zero_f(const si32_t a);

/**
 * @brief Check if a > 0.
 *
 * Returns SI32_TRUE when a is strictly positive.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_012}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_is_positive_f(const si32_t a);

/**
 * @brief Check if a < 0.
 *
 * Returns SI32_TRUE when a is strictly negative.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_013}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_is_negative_f(const si32_t a);

/**
 * @brief Check if a <= 0.
 *
 * Returns SI32_TRUE when a is zero or negative.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_014}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_is_non_positive_f(const si32_t a);

/**
 * @brief Check if a >= 0.
 *
 * Returns SI32_TRUE when a is zero or positive.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_015}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_is_non_negative_f(const si32_t a);

/**
 * @brief Check if a is even (a % 2 == 0).
 *
 * Returns SI32_TRUE when the least-significant bit of a is 0.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_016}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_is_even_f(const si32_t a);

/**
 * @brief Check if a is odd (a % 2 != 0).
 *
 * Returns SI32_TRUE when the least-significant bit of a is 1.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_017}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_is_odd_f(const si32_t a);

/**
 * @brief Check if a is divisible by b (a % b == 0).
 *
 * Returns SI32_TRUE when b != 0 and a % b == 0.
 * Returns SI32_FALSE when b == 0.
 *
 * @param[in] a Dividend.
 * @param[in] b Divisor (returns SI32_FALSE if b == 0).
 * @return SI32_TRUE or SI32_FALSE.
 * @req{CMP_018}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_is_divisible_f(const si32_t a, const si32_t b);

/**
 * @brief Check if value is within [min, max] (inclusive).
 *
 * Returns SI32_TRUE when min <= value && value <= max.
 *
 * @param[in] value Value to test.
 * @param[in] min   Lower bound.
 * @param[in] max   Upper bound.
 * @return SI32_TRUE if min <= value <= max, SI32_FALSE otherwise.
 * @req{CMP_019}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_in_range_f(const si32_t value, const si32_t min, const si32_t max);

/**
 * @brief Exclusive range check: lo < value < hi.
 *
 * Returns SI32_TRUE when value is strictly between lo and hi.
 *
 * @param[in] value Value to check.
 * @param[in] lo    Lower bound (exclusive).
 * @param[in] hi    Upper bound (exclusive).
 * @return SI32_TRUE if value is strictly between lo and hi, SI32_FALSE otherwise.
 * @req{CMP_020}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_is_between_exclusive_f(const si32_t value, const si32_t lo, const si32_t hi);

/**
 * @brief Compare two values by absolute value: cmp(|a|, |b|).
 *
 * Computes the absolute values of both operands using 64-bit widening
 * (safe for INT32_MIN) and returns the three-way comparison result.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_LESS, SI32_EQUAL, or SI32_GREATER.
 * @req{CMP_021}
 */
SI32_ATTR_CONST si32_comparison_t si32_cmp_cmp_abs_f(const si32_t a, const si32_t b);

/**
 * @brief Check if a is a multiple of b (a % b == 0).
 *
 * Returns SI32_TRUE when b != 0 and a % b == 0.
 * Returns SI32_FALSE when b == 0.
 *
 * @param[in] a Dividend.
 * @param[in] b Divisor (zero yields SI32_FALSE).
 * @return SI32_TRUE if b != 0 and a is exactly divisible by b, SI32_FALSE
 *         otherwise.
 * @req{CMP_022}
 */
SI32_ATTR_CONST si32_bool_t si32_cmp_is_multiple_of_f(const si32_t a, const si32_t b);

/** @} */

#endif /* SI32_COMPARISON_H */
