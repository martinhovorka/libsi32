// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_range.h
 * @brief Range mapping, clamping, and scaling helpers.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Value-range mapping and scaling utilities for sensor conditioning,
 * actuator commanding, and percentage computations.  This header
 * provides operations to:
 *
 *  - linearly map a value from one integer range to another;
 *  - scale a value by a Q16 factor with overflow protection;
 *  - compute a percentage (permille or per-cent) of a range;
 *  - interpolate between two endpoints (lerp) and invert (inverse lerp);
 *  - clamp a value to a [min, max] range;
 *  - test whether a value lies inside a range (inclusive or exclusive);
 *  - suppress small-magnitude values via dead-band filter;
 *  - apply hysteresis-band logic to a continuously varying input.
 *
 * All operations detect and report overflow rather than silently
 * wrapping or saturating.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_RANGE_H
#define SI32_RANGE_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup range Range
 *  @brief Clamping, interpolation, rounding to multiples, alignment, and min/max.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_interval.h
 *  @see si32_comparison.h
 *  @see si32_calibrate.h  Sensor calibration and signal conditioning primitives.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                    | Effect                               | Detection                          | Mitigation                       |
 *  |---------------------------------|--------------------------------------|------------------------------------|----------------------------------|
 *  | Clamp bounds inverted (lo > hi) | Value mapped to wrong end            | Domain check lo <= hi              | Return SI32_ERROR_DOMAIN         |
 *  | Interpolation overflow          | Intermediate product exceeds 32 bits | 64-bit widening for lerp numerator | Return SI32_ERROR_OVERFLOW       |
 *  | NULL pointer passed             | No result written                    | NULL check at entry                | Return SI32_ERROR_NULL_POINTER   |
 *  | Rounding to multiple of zero    | Division by zero                     | Multiple != 0 check                | Return SI32_ERROR_DIVIDE_BY_ZERO |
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

/**
 * @brief Clamp value into [min, max].
 *
 * Restricts the value to lie within the closed interval [min, max]. If the
 * value is already within bounds it is returned unchanged; otherwise it is
 * clamped to the nearest bound.
 *
 * @param[in]  value  Value to clamp.
 * @param[in]  min    Lower bound (inclusive).
 * @param[in]  max    Upper bound (inclusive).
 * @param[out] result Pointer to store the clamped value.
 * @pre min <= max (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_001}
 */
si32_error_t si32_rng_clamp_f(const si32_t value, const si32_t min, const si32_t max, si32_t* const result);

/**
 * @brief Round value down to the nearest multiple of @p multiple.
 *
 * Computes floor(value / multiple) * multiple.
 *
 * @param[in]  value    Value to round.
 * @param[in]  multiple Positive multiple.
 * @param[out] result   Pointer to store the rounded value.
 * @pre multiple > 0 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_002}
 */
si32_error_t si32_rng_round_down_to_multiple_f(const si32_t value, const si32_t multiple, si32_t* const result);

/**
 * @brief Round value up to the nearest multiple of @p multiple.
 *
 * Computes ceil(value / multiple) * multiple via 64-bit intermediate.
 *
 * @param[in]  value    Value to round.
 * @param[in]  multiple Positive multiple.
 * @param[out] result   Pointer to store the rounded value.
 * @pre multiple > 0 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_003}
 */
si32_error_t si32_rng_round_up_to_multiple_f(const si32_t value, const si32_t multiple, si32_t* const result);

/**
 * @brief Round value down to a power-of-two alignment boundary.
 *
 * Clears the low-order bits of the value so that the result is the largest
 * multiple of the alignment that does not exceed the input. The alignment
 * must be a positive power of two.
 *
 * @param[in]  value  Value to align.
 * @param[in]  align  Alignment (must be a positive power of 2).
 * @param[out] result Pointer to store the aligned value.
 * @pre align >= 1 and (align & (align - 1)) == 0 (must be a positive power of two,
 *      checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_004}
 */
si32_error_t si32_rng_align_down_pow2_f(const si32_t value, const si32_t align, si32_t* const result);

/**
 * @brief Round value up to a power-of-two alignment boundary.
 *
 * Rounds the value up to the next multiple of the given power-of-two
 * alignment. Returns an error if the aligned result would overflow the
 * signed 32-bit range.
 *
 * @param[in]  value  Value to align.
 * @param[in]  align  Alignment (must be a positive power of 2).
 * @param[out] result Pointer to store the aligned value.
 * @pre align >= 1 and (align & (align - 1)) == 0 (must be a positive power of two,
 *      checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_INVALID_ARGUMENT, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_005}
 */
si32_error_t si32_rng_align_up_pow2_f(const si32_t value, const si32_t align, si32_t* const result);

/**
 * @brief Check if value is aligned to a power-of-two boundary.
 *
 * Tests whether the value is an exact multiple of the specified power-of-two
 * alignment by checking that the relevant low-order bits are all zero.
 *
 * @param[in] value Value to check.
 * @param[in] align Alignment (must be a positive power of 2).
 * @return SI32_TRUE if value is aligned, SI32_FALSE otherwise (including invalid align).
 * @req{RNG_006}
 */
SI32_ATTR_CONST si32_bool_t si32_rng_is_aligned_pow2_f(const si32_t value, const si32_t align);

/**
 * @brief Return the larger of two values.
 *
 * Returns the larger of two values. Equivalent to a conditional select but can
 * be implemented branchlessly for consistent timing.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return max(a, b).
 * @req{RNG_027}
 */
SI32_ATTR_CONST si32_t si32_rng_max_f(const si32_t a, const si32_t b);

/**
 * @brief Return the smaller of two values.
 *
 * Returns the smaller of two values. Equivalent to a conditional select but
 * can be implemented branchlessly for consistent timing.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return min(a, b).
 * @req{RNG_028}
 */
SI32_ATTR_CONST si32_t si32_rng_min_f(const si32_t a, const si32_t b);

/**
 * @brief Map a value from one range to another: out_min + (value - in_min) * (out_max - out_min) / (in_max - in_min).
 *
 * Linear interpolation between ranges via 64-bit intermediate arithmetic.
 * Returns SI32_ERROR_DIVIDE_BY_ZERO if in_min == in_max.
 *
 * @param[in]  value   Input value.
 * @param[in]  in_min  Input range lower bound.
 * @param[in]  in_max  Input range upper bound.
 * @param[in]  out_min Output range lower bound.
 * @param[in]  out_max Output range upper bound.
 * @param[out] result  Pointer to store the mapped value.
 * @pre in_min != in_max (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO (in_min == in_max),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_007}
 */
si32_error_t si32_rng_map_range_f(const si32_t value, const si32_t in_min, const si32_t in_max, const si32_t out_min,
                                  const si32_t out_max, si32_t* const result);

/**
 * @brief Wrap a value into the range [lo, hi) with modular arithmetic.
 *
 * Reduces (value - lo) modulo (hi - lo) and adds lo, producing a
 * result in [lo, hi).
 *
 * @param[in]  value  Value to wrap.
 * @param[in]  lo     Lower bound (inclusive).
 * @param[in]  hi     Upper bound (exclusive).
 * @param[out] result Pointer to store the wrapped value.
 * @pre hi > lo (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_008}
 */
si32_error_t si32_rng_wrap_range_f(const si32_t value, const si32_t lo, const si32_t hi, si32_t* const result);

/**
 * @brief Shortest distance between two values on a circular number line.
 *
 * Computes min(|a-b| mod period, period - |a-b| mod period).
 *
 * @param[in]  a      First value.
 * @param[in]  b      Second value.
 * @param[in]  period Period of the circular range (must be > 0).
 * @param[out] result Pointer to store the shortest distance (>= 0).
 * @pre period > 0 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_009}
 */
si32_error_t si32_rng_distance_wrapped_f(const si32_t a, const si32_t b, const si32_t period, si32_t* const result);

/**
 * @brief Smallest multiple of @p multiple that is >= value.
 *
 * Computes ceil(value / multiple) * multiple via 64-bit intermediate.
 *
 * @param[in]  value    Input value.
 * @param[in]  multiple Positive multiple.
 * @param[out] result   Pointer to store the result.
 * @pre multiple > 0 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_010}
 */
si32_error_t si32_rng_next_multiple_f(const si32_t value, const si32_t multiple, si32_t* const result);

/**
 * @brief Step function: return 0 if x < edge, else 1.
 *
 * Returns 1 when x >= edge, 0 otherwise (Heaviside step).
 *
 * @param[in] edge Threshold value.
 * @param[in] x    Input value.
 * @return 0 or 1.
 * @req{RNG_029}
 */
SI32_ATTR_CONST si32_t si32_rng_step_f(const si32_t edge, const si32_t x);

/**
 * @brief Integer smoothstep approximation in [0, scale].
 *
 * Computes the Hermite smoothstep polynomial 3t^2 - 2t^3 (scaled to
 * [0, scale]) where t is the normalised position of x in [edge0, edge1].
 *
 * @param[in]  edge0  Lower edge.
 * @param[in]  edge1  Upper edge.
 * @param[in]  x      Input value.
 * @param[in]  scale  Output scale (result in [0, scale]).
 * @param[out] result Pointer to store the smoothstep value.
 * @pre edge0 < edge1 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_DIVIDE_BY_ZERO, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_011}
 */
si32_error_t si32_rng_smoothstep_i_f(const si32_t edge0, const si32_t edge1, const si32_t x, const si32_t scale,
                                     si32_t* const result);

/**
 * @brief Inverse linear interpolation: find t in Q15.16 such that lerp(a, b, t) ~= value.
 *
 * Returns the interpolation parameter as a Q15.16 fixed-point value.
 * A result of 0 means value == a, 65536 means value == b.
 *
 * @param[in]  a      Start of range.
 * @param[in]  b      End of range.
 * @param[in]  value  Target value.
 * @param[out] result Pointer to store t in Q15.16 (0 = at a, 65536 = at b).
 * @pre a != b (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO
 *         (a == b), or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_012}
 */
si32_error_t si32_rng_inverse_lerp_f(const si32_t a, const si32_t b, const si32_t value, si32_t* const result);

/**
 * @brief Quadratic Bezier interpolation at parameter t (Q15.16 fixed-point).
 *
 * Evaluates a quadratic Bezier curve defined by control points (p0, p1, p2)
 * at parameter t using De Casteljau's algorithm with 64-bit intermediates.
 *
 * @param[in]  p0     Start point.
 * @param[in]  p1     Control point.
 * @param[in]  p2     End point.
 * @param[in]  t_q16  Parameter in Q15.16 (0 = p0, 65536 = p2).
 * @param[out] result Pointer to store the interpolated value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_013}
 */
si32_error_t si32_rng_bezier2_f(const si32_t p0, const si32_t p1, const si32_t p2, const si32_t t_q16,
                                si32_t* const result);

/**
 * @brief Check if |a - b| <= tolerance without overflow.
 *
 * Tests whether the absolute difference between a and b is at most tolerance,
 * using 64-bit arithmetic to avoid overflow on the subtraction.
 *
 * @param[in] a         First value.
 * @param[in] b         Second value.
 * @param[in] tolerance Maximum allowed difference (must be >= 0).
 * @return SI32_TRUE if within tolerance, SI32_FALSE otherwise.
 * @req{RNG_014}
 */
SI32_ATTR_CONST si32_bool_t si32_rng_within_tolerance_f(const si32_t a, const si32_t b, const si32_t tolerance);

/**
 * @brief Map a value from one range to another with output clamped to [out_min, out_max].
 *
 * Linear interpolation between ranges (as map_range), with the result
 * clamped to the output bounds.
 *
 * @param[in]  value   Input value.
 * @param[in]  in_min  Input range minimum.
 * @param[in]  in_max  Input range maximum.
 * @param[in]  out_min Output range minimum.
 * @param[in]  out_max Output range maximum.
 * @param[out] result  Pointer to store the mapped and clamped value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_015}
 */
si32_error_t si32_rng_map_range_clamp_f(const si32_t value, const si32_t in_min, const si32_t in_max,
                                        const si32_t out_min, const si32_t out_max, si32_t* const result);

/**
 * @brief Weighted interpolation of three values (barycentric).
 *
 * Computes (a*wa + b*wb + c*wc) / w_total using 64-bit intermediate
 * arithmetic. Returns SI32_ERROR_DIVIDE_BY_ZERO if w_total == 0.
 *
 * @param[in]  a       First value.
 * @param[in]  b       Second value.
 * @param[in]  c       Third value.
 * @param[in]  wa      Weight for first value.
 * @param[in]  wb      Weight for second value.
 * @param[in]  wc      Weight for third value.
 * @param[in]  w_total Total weight divisor.
 * @param[out] result  Pointer to store the interpolated value.
 * @pre w_total != 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_016}
 */
si32_error_t si32_rng_lerp3_f(const si32_t a, const si32_t b, const si32_t c, const si32_t wa, const si32_t wb,
                              const si32_t wc, const si32_t w_total, si32_t* const result);

/**
 * @brief Cubic Hermite interpolation at parameter t (Q15.16 fixed-point).
 *
 * Evaluates a Catmull-Rom cubic spline through four sample points at
 * parameter t using 64-bit intermediate arithmetic.
 *
 * @param[in]  y0     Sample at position -1.
 * @param[in]  y1     Sample at position 0.
 * @param[in]  y2     Sample at position 1.
 * @param[in]  y3     Sample at position 2.
 * @param[in]  t_q16  Interpolation parameter in Q15.16 (0..65536).
 * @param[out] result Pointer to store the interpolated value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_017}
 */
si32_error_t si32_rng_cubic_interp_f(const si32_t y0, const si32_t y1, const si32_t y2, const si32_t y3,
                                     const si32_t t_q16, si32_t* const result);

/**
 * @brief Wrap a value into [lo, hi] inclusive range.
 *
 * Reduces (value - lo) modulo (hi - lo + 1) and adds lo, producing a
 * result in [lo, hi].
 *
 * @param[in]  value  Input value.
 * @param[in]  lo     Range lower bound.
 * @param[in]  hi     Range upper bound (must be >= lo).
 * @param[out] result Pointer to store the wrapped value.
 * @pre hi >= lo (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RNG_018}
 */
si32_error_t si32_rng_wrap_range_inc_f(const si32_t value, const si32_t lo, const si32_t hi, si32_t* const result);

/**
 * @brief Linear ramp function: max(0, slope * value + offset).
 *
 * Evaluates slope * value + offset using 64-bit intermediate arithmetic,
 * then clamps the result to [0, INT32_MAX].
 *
 * @param[in] value  Input value.
 * @param[in] slope  Slope of the ramp.
 * @param[in] offset Offset of the ramp.
 * @return Ramp output, clamped to non-negative.
 * @req{RNG_026}
 */
SI32_ATTR_CONST si32_t si32_rng_ramp_f(const si32_t value, const si32_t slope, const si32_t offset);

/** @} */

#endif /* SI32_RANGE_H */
