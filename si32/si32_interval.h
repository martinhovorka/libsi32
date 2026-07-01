// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_interval.h
 * @brief Closed-interval arithmetic: construction, set operations, and clamping.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Closed-interval [a, b] arithmetic for range analysis, tolerance
 * checking, and interval propagation in safety computations.  This
 * header provides operations to:
 *
 *  - construct and normalize intervals;
 *  - test point containment and interval overlap;
 *  - compute width, midpoint, and exterior distance;
 *  - compute intersection and convex hull (union);
 *  - expand intervals symmetrically by a radius;
 *  - perform Minkowski sum, difference, product, and quotient;
 *  - clamp values to interval bounds;
 *  - test interval equality with normalization;
 *  - shift intervals by a constant offset;
 *  - scale intervals by a Q16 factor.
 *
 * Intervals are represented as (minimum, maximum) pairs of si32_t;
 * all operations validate the ordering invariant or normalize on demand.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_INTERVAL_H
#define SI32_INTERVAL_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup interval Interval Arithmetic and Bounds Propagation
 *  @brief Conservative interval construction, queries, and arithmetic.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_range.h
 *  @see si32_comparison.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                       | Effect                                  | Detection                          | Mitigation                     |
 *  |------------------------------------|-----------------------------------------|------------------------------------|--------------------------------|
 *  | Interval lo > hi                   | Invalid (empty) interval                | Domain check at construction       | Return SI32_ERROR_DOMAIN       |
 *  | Arithmetic width overflow          | Interval wider than representable range | 64-bit intermediate for width      | Return SI32_ERROR_OVERFLOW     |
 *  | NULL pointer passed                | No interval result stored               | NULL check at entry                | Return SI32_ERROR_NULL_POINTER |
 *  | Intersection of disjoint intervals | Nonsensical result                      | Disjoint check before intersection | Return SI32_ERROR_DOMAIN       |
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
 *  - Character width: CHAR_BIT == 8; si32_t is exactly 32 bits.
 *  - Arithmetic: Compiler provides si32_i64_t (64-bit signed integer) for widening operations.
 *
 *  @{
 */
/* clang-format on */

/** @brief Closed interval [minimum, maximum]. */
typedef struct
{
    si32_t minimum; /**< Lower bound (inclusive). */
    si32_t maximum; /**< Upper bound (inclusive). */
} si32_interval_t;

/**
 * @brief Construct an interval from minimum and maximum bounds.
 *
 * Constructs a closed interval, validating that minimum <= maximum.
 *
 * @param[in]  minimum Lower bound.
 * @param[in]  maximum Upper bound.
 * @param[out] result  Pointer to store the constructed interval.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (minimum > maximum).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_001}
 */
si32_error_t si32_ivl_make_f(const si32_t minimum, const si32_t maximum, si32_interval_t* const result);

/**
 * @brief Normalize an interval so that minimum <= maximum.
 *
 * Swaps bounds if the interval is inverted (minimum > maximum).
 *
 * @param[in]  interval Input interval (can be inverted).
 * @param[out] result   Pointer to store the normalized interval.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_002}
 */
si32_error_t si32_ivl_normalize_f(const si32_interval_t interval, si32_interval_t* const result);

/**
 * @brief Test whether a value lies within a closed interval.
 *
 * Returns SI32_TRUE when lo <= value <= hi.
 *
 * @param[in] interval The interval to test against.
 * @param[in] value    The value to test.
 * @return SI32_TRUE if minimum <= value <= maximum, SI32_FALSE otherwise.
 * @req{IVL_003}
 */
SI32_ATTR_CONST si32_bool_t si32_ivl_contains_f(const si32_interval_t interval, const si32_t value);

/**
 * @brief Test whether two intervals overlap.
 *
 * Returns SI32_TRUE when the intervals share at least one point:
 * a.lo <= b.hi && b.lo <= a.hi.
 *
 * @param[in] left  First interval.
 * @param[in] right Second interval.
 * @return SI32_TRUE if the intervals share at least one point, SI32_FALSE otherwise.
 * @req{IVL_004}
 */
SI32_ATTR_CONST si32_bool_t si32_ivl_overlaps_f(const si32_interval_t left, const si32_interval_t right);

/**
 * @brief Compute the width (maximum - minimum) of an interval.
 *
 * Computes maximum - minimum with overflow check via 64-bit widening.
 *
 * @param[in]  interval Input interval.
 * @param[out] result   Pointer to store the width.
 * @warning Overflows if interval spans more than INT32_MAX.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_003}
 */
si32_error_t si32_ivl_width_f(const si32_interval_t interval, si32_t* const result);

/**
 * @brief Compute the midpoint of an interval.
 *
 * Returns (min + max) / 2 using a wider intermediate to avoid overflow.
 * The result is truncated toward zero.
 *
 * @param[in]  interval Input interval.
 * @param[out] result   Pointer to store the midpoint.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_003}
 */
si32_error_t si32_ivl_midpoint_f(const si32_interval_t interval, si32_t* const result);

/**
 * @brief Compute the intersection of two intervals.
 *
 * Computes [max(lo1, lo2), min(hi1, hi2)]; returns SI32_ERROR_DOMAIN
 * if the intervals are disjoint.
 *
 * @param[in]  left   First interval.
 * @param[in]  right  Second interval.
 * @param[out] result Pointer to store the intersection (empty if non-overlapping).
 * @warning Returns SI32_ERROR_DOMAIN if intervals do not overlap.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (no overlap).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_004}
 */
si32_error_t si32_ivl_intersect_f(const si32_interval_t left, const si32_interval_t right,
                                  si32_interval_t* const result);

/**
 * @brief Compute the convex hull (smallest containing interval) of two intervals.
 *
 * Returns [min(lo1, lo2), max(hi1, hi2)].
 *
 * @param[in]  left   First interval.
 * @param[in]  right  Second interval.
 * @param[out] result Pointer to store the hull interval.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_004}
 */
si32_error_t si32_ivl_hull_f(const si32_interval_t left, const si32_interval_t right, si32_interval_t* const result);

/**
 * @brief Expand an interval symmetrically by a given radius.
 *
 * Subtracts amount from minimum and adds amount to maximum.
 * Negative values contract the interval.
 *
 * @param[in]  interval Input interval.
 * @param[in]  amount   Expansion radius.  Negative values contract the interval.
 * @param[out] result   Pointer to store the expanded interval.
 * @warning Overflows if expanded bounds exceed INT32 range.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_001}
 */
si32_error_t si32_ivl_expand_f(const si32_interval_t interval, const si32_t amount, si32_interval_t* const result);

/**
 * @brief Add two intervals (Minkowski sum).
 *
 * Computes [left.lo + right.lo, left.hi + right.hi] with overflow check.
 *
 * @param[in]  left   First interval.
 * @param[in]  right  Second interval.
 * @param[out] result Pointer to store the sum interval.
 * @warning Returns SI32_ERROR_OVERFLOW if any endpoint overflows.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_001}
 */
si32_error_t si32_ivl_add_f(const si32_interval_t left, const si32_interval_t right, si32_interval_t* const result);

/**
 * @brief Subtract two intervals (Minkowski difference).
 *
 * Computes [left.lo - right.hi, left.hi - right.lo] with overflow check.
 *
 * @param[in]  left   First interval.
 * @param[in]  right  Second interval.
 * @param[out] result Pointer to store the difference interval.
 * @warning Returns SI32_ERROR_OVERFLOW if any endpoint overflows.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_001}
 */
si32_error_t si32_ivl_sub_f(const si32_interval_t left, const si32_interval_t right, si32_interval_t* const result);

/**
 * @brief Multiply two intervals (conservative bounds).
 *
 * Computes all four corner products and takes [min, max] using
 * 64-bit widening for overflow detection.
 *
 * @param[in]  left   First interval.
 * @param[in]  right  Second interval.
 * @param[out] result Pointer to store the product interval.
 * @warning Returns SI32_ERROR_OVERFLOW if any corner product exceeds INT32 range.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_001}
 */
si32_error_t si32_ivl_mul_f(const si32_interval_t left, const si32_interval_t right, si32_interval_t* const result);

/**
 * @brief Divide two intervals (conservative bounds).
 *
 * Computes all four corner quotients and takes [min, max].
 * The divisor interval must not contain zero.
 *
 * @param[in]  left   Dividend interval.
 * @param[in]  right  Divisor interval (must not contain zero).
 * @param[out] result Pointer to store the quotient interval.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_001}
 */
si32_error_t si32_ivl_div_f(const si32_interval_t left, const si32_interval_t right, si32_interval_t* const result);

/**
 * @brief Clamp a value to the closed interval [minimum, maximum].
 *
 * Returns @p value clamped to [@p interval.minimum, @p interval.maximum].
 * The interval need not be normalised; the function calls
 * si32_ivl_normalize_f internally.
 *
 * @param[in]  value     Value to clamp.
 * @param[in]  interval  Interval defining the clamping bounds.
 * @param[out] result    Pointer to store the clamped value.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_002}
 */
si32_error_t si32_ivl_clamp_f(const si32_t value, const si32_interval_t interval, si32_t* const result);

/**
 * @brief Test two intervals for equality, normalising bounds first.
 *
 * Both intervals are normalised (min = min(minimum, maximum),
 * max = max(minimum, maximum)) before comparison, so inverted-bound
 * representations of the same closed interval compare as equal
 * (e.g., {lo=5, hi=3} == {lo=3, hi=5}).
 *
 * @param[in] a  First interval (may have inverted bounds).
 * @param[in] b  Second interval (may have inverted bounds).
 * @return SI32_TRUE if the normalised intervals have equal endpoints, SI32_FALSE otherwise.
 * @req{IVL_004}
 */
SI32_ATTR_CONST si32_bool_t si32_ivl_equal_f(const si32_interval_t a, const si32_interval_t b);

/**
 * @brief Compute the exterior distance from a point to a closed interval.
 *
 * Returns 0 when @p value lies inside or on the boundary of
 * [ivl.minimum, ivl.maximum].  Returns the positive distance to the nearer
 * endpoint when @p value is outside the interval:
 *   - value < ivl.minimum : result = ivl.minimum - value
 *   - value > ivl.maximum : result = value - ivl.maximum
 *   - otherwise           : result = 0
 *
 * @param[in]  value   Query point.
 * @param[in]  ivl     Closed interval [minimum, maximum].
 * @param[out] result  Pointer to store the non-negative exterior distance.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result >= 0; equals 0 iff value is in [minimum, maximum].
 * @post On any error return, *result is unchanged.
 * @req{IVL_003}
 */
si32_error_t si32_ivl_dist_to_edge_f(const si32_t value, const si32_interval_t ivl, si32_t* const result);

/**
 * @brief Shift an interval by a constant offset.
 *
 * Computes [ivl.lo + offset, ivl.hi + offset] with overflow detection.
 *
 * @param[in]  ivl     Input interval.
 * @param[in]  offset  Signed offset to add to both endpoints.
 * @param[out] result  Pointer to store the shifted interval.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_001}
 */
si32_error_t si32_ivl_shift_f(const si32_interval_t ivl, const si32_t offset, si32_interval_t* const result);

/**
 * @brief Scale an interval by a Q16 factor.
 *
 * Computes [ivl.lo * scale_q16 / 65536, ivl.hi * scale_q16 / 65536]
 * using 64-bit intermediates.  The result is normalised if scale_q16 < 0.
 *
 * @param[in]  ivl       Input interval.
 * @param[in]  scale_q16 Scale factor in Q16.
 * @param[out] result    Pointer to store the scaled interval.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{IVL_001}
 */
si32_error_t si32_ivl_scale_q16_f(const si32_interval_t ivl, const si32_t scale_q16, si32_interval_t* const result);

/** @} */

#endif /* SI32_INTERVAL_H */
