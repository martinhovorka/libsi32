// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_angle.h
 * @brief Integer angle arithmetic: normalization, shortest-distance, and interpolation.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Modular angle arithmetic that correctly handles the wrap-around
 * discontinuity inherent in angular quantities.  This header provides
 * the integer operations needed to:
 *
 *  - normalize an angle to symmetric [-half, +half) or positive [0, period) range;
 *  - compute the shortest signed arc and unsigned distance between two headings;
 *  - add angles with full-circle wrapping;
 *  - perform wrap-aware linear interpolation (slerp-equivalent for integers);
 *  - classify an angle into N equal sectors (quadrant, octant, etc.);
 *  - test whether an angle lies within a symmetric arc tolerance;
 *  - integrate angular velocity over one time step;
 *  - compute the angular midpoint of two headings via shortest path.
 *
 * All functions accept a caller-supplied @p period (full-circle count),
 * making them resolution-agnostic: 360 for degrees, 36000 for
 * centidegrees, 65536 for binary angles, etc.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_ANGLE_H
#define SI32_ANGLE_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup angle Angle and Heading Arithmetic
 *  @brief Wrap-safe angle arithmetic suitable for headings, steering angles,
 *         attitude references, and rotary encoder values.
 *
 *  All functions are period-generic: pass the full-circle integer period that
 *  matches the application's resolution, for example:
 *  - 36000  for 0.01deg resolution (full circle = 36000)
 *  - 65536  for Q16 radians (full circle = 2pi ~= 65536)
 *  - 360    for 1deg resolution
 *  - 3600000 for 1 murad resolution (approx)
 *
 *  The @p period parameter must be > 0 on all functions that accept it.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_geometry.h
 *  @see si32_fixed.h
 *  @see si32_nav.h  Navigation helpers: bearing, distance approximation, and waypoint sequencing.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                                         | Effect                                   | Detection                                | Mitigation                                                                       |
 *  |------------------------------------------------------|------------------------------------------|------------------------------------------|----------------------------------------------------------------------------------|
 *  | Wrap-around discontinuity at boundary                | Sudden jump in interpolated heading      | Shortest-distance logic via signed delta | Always use wrap-safe subtraction                                                 |
 *  | Normalization to wrong range                         | Heading offset by 360 degrees equivalent | Unit test of boundary values             | Signed modulo reduction with two's-complement correction for negative remainders |
 *  | NULL pointer passed                                  | No result written                        | NULL check at entry                      | Return SI32_ERROR_NULL_POINTER                                                   |
 *  | Overflow in angle sum                                | Incorrect bearing computation            | 64-bit widening intermediate             | Widen both operands to si32_i64_t before addition, then reduce modulo period     |
 *  | Invalid domain parameter (period, sector_count <= 0) | No result computed                       | Entry validation                         | Return SI32_ERROR_INVALID_ARGUMENT                                               |
 *  | half_period too large for period computation         | Overflow in 2*half_period                | half_period range check                  | Return SI32_ERROR_OVERFLOW                                                       |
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
 * @brief Normalize an angle to the half-open symmetric range [-half_period, +half_period).
 *
 * Reduces an arbitrary integer angle value into the canonical range using
 * modular arithmetic, ensuring the result lies within the specified bounds
 * regardless of input magnitude.
 *
 * @param[in]  angle       Raw angle value (any integer).
 * @param[in]  half_period Half of the full-circle period;
 *                         SI32_ERROR_INVALID_ARGUMENT is returned for half_period <= 0;
 *                         SI32_ERROR_OVERFLOW is returned for half_period > 1073741823.
 * @param[out] result      Pointer to store the normalized angle.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         or SI32_ERROR_OVERFLOW (half_period > 1073741823).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ANG_001}
 */
si32_error_t si32_ang_normalize_f(const si32_t angle, const si32_t half_period, si32_t* const result);

/**
 * @brief Normalize an angle to the half-open positive range [0, period).
 *
 * Reduces an arbitrary integer angle value into the canonical range using
 * modular arithmetic, ensuring the result lies within the specified bounds
 * regardless of input magnitude.
 *
 * @param[in]  angle   Raw angle value (any integer).
 * @param[in]  period  Full-circle period;
 *                     SI32_ERROR_INVALID_ARGUMENT is returned for period <= 0.
 * @param[out] result  Pointer to store the normalized angle in [0, period).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ANG_002}
 */
si32_error_t si32_ang_normalize_positive_f(const si32_t angle, const si32_t period, si32_t* const result);

/**
 * @brief Compute the shortest signed arc from @p from to @p to.
 *
 * The result lies in (-half_period, +half_period] with the sign indicating
 * rotation direction.  A positive result means a counter-clockwise (increasing
 * angle) rotation is shorter; negative means clockwise.
 *
 * @param[in]  from        Start angle.
 * @param[in]  to          End angle.
 * @param[in]  period      Full-circle period;
 *                         SI32_ERROR_INVALID_ARGUMENT is returned for period <= 0.
 * @param[out] result      Pointer to store the signed shortest arc.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ANG_003}
 */
si32_error_t si32_ang_shortest_distance_f(const si32_t from, const si32_t to, const si32_t period,
                                          si32_t* const result);

/**
 * @brief Unsigned angular distance between two angles (always non-negative).
 *
 * Returns the magnitude of the shortest arc, i.e. the minimum of the two
 * possible arc lengths between @p a and @p b.  Result is in [0, half_period].
 *
 * @param[in]  a       First angle.
 * @param[in]  b       Second angle.
 * @param[in]  period  Full-circle period;
 *                     SI32_ERROR_INVALID_ARGUMENT is returned for period <= 0.
 * @param[out] result  Pointer to store the unsigned angular distance.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ANG_004}
 */
si32_error_t si32_ang_diff_magnitude_f(const si32_t a, const si32_t b, const si32_t period, si32_t* const result);

/**
 * @brief Add two angles with full-circle wrapping.
 *
 * Computes the sum of two angle values and normalizes the result into the
 * range [0, period). This ensures that the returned angle always stays within
 * one full revolution regardless of input magnitudes.
 *
 * @param[in]  a       First angle.
 * @param[in]  b       Second angle.
 * @param[in]  period  Full-circle period;
 *                     SI32_ERROR_INVALID_ARGUMENT is returned for period <= 0.
 * @param[out] result  Pointer to store (a + b) normalized to [0, period).
 * @note Overflow prevention: the sum is computed using a 64-bit intermediate before modulo reduction.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ANG_001}
 */
si32_error_t si32_ang_add_f(const si32_t a, const si32_t b, const si32_t period, si32_t* const result);

/**
 * @brief Wrap-aware angular linear interpolation.
 *
 * Interpolates from @p from toward @p to along the shortest arc by fraction
 * @p t / @p t_max, wrapping the result into [0, period).
 *
 * @param[in]  from    Start angle.
 * @param[in]  to      End angle.
 * @param[in]  t       Interpolation numerator; values outside [0, t_max] produce
 *                     extrapolation (defined behaviour, no error returned).
 * @param[in]  t_max   Interpolation denominator;
 *                     SI32_ERROR_INVALID_ARGUMENT is returned for t_max <= 0.
 * @param[in]  period  Full-circle period;
 *                     SI32_ERROR_INVALID_ARGUMENT is returned for period <= 0.
 * @param[out] result  Pointer to store the interpolated angle in [0, period).
 * @note Overflow prevention: dist, t, and t_max are widened to 64-bit before multiplication.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ANG_001}
 */
si32_error_t si32_ang_lerp_f(const si32_t from, const si32_t to, const si32_t t, const si32_t t_max,
                             const si32_t period, si32_t* const result);

/**
 * @brief Compute the sector (quadrant, octant, or N-sector) index for an angle.
 *
 * Maps any normalized angle to a sector index in [0, sector_count).
 *
 * @param[in]  angle        Angle value (will be normalized internally).
 * @param[in]  sector_count Number of sectors;
 *                          SI32_ERROR_INVALID_ARGUMENT is returned for sector_count <= 0.
 * @param[in]  period       Full-circle period;
 *                          SI32_ERROR_INVALID_ARGUMENT is returned for period <= 0.
 * @param[out] result       Pointer to store the sector index in [0, sector_count).
 * @note Overflow prevention: the sector product is computed using a 64-bit intermediate.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ANG_001}
 */
si32_error_t si32_ang_sector_f(const si32_t angle, const si32_t sector_count, const si32_t period,
                               si32_t* const result);

/**
 * @brief Test whether an angle lies within a symmetric arc centered on @p center.
 *
 * Returns SI32_TRUE if the shortest arc from @p center to @p angle has
 * magnitude <= @p half_width, i.e. the angle lies in the arc
 * [center - half_width, center + half_width] (modular).
 *
 * @param[in] angle      Query angle.
 * @param[in] center     Arc center angle.
 * @param[in] half_width Half-width of the arc; negative half_width always returns SI32_FALSE.
 * @param[in] period     Full-circle period (must be > 0).
 * @return SI32_TRUE if within the arc, SI32_FALSE otherwise or if period <= 0.
 * @req{ANG_001}
 */
SI32_ATTR_CONST si32_bool_t si32_ang_within_arc_f(const si32_t angle, const si32_t center, const si32_t half_width,
                                                  const si32_t period);

/**
 * @brief Integrate an angular velocity for one time step.
 *
 * Computes new_angle = (angle + omega * dt) normalized to [0, period).
 * The multiplication uses a 64-bit intermediate to avoid overflow before
 * the wrapping reduction.
 *
 * @param[in]  angle   Current angle.
 * @param[in]  omega   Angular velocity (same units as angle per unit of dt).
 * @param[in]  dt      Time step (positive).
 * @param[in]  period  Full-circle period;
 *                     SI32_ERROR_INVALID_ARGUMENT is returned for period <= 0.
 * @param[out] result  Pointer to store the updated angle.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ANG_001}
 */
si32_error_t si32_ang_velocity_step_f(const si32_t angle, const si32_t omega, const si32_t dt, const si32_t period,
                                      si32_t* const result);

/**
 * @brief Compute the angular mean of two angles (shortest-path midpoint).
 *
 * The result is the angle lying halfway along the shortest arc from @p a
 * to @p b, normalized to [0, period).
 *
 * @param[in]  a       First angle.
 * @param[in]  b       Second angle.
 * @param[in]  period  Full-circle period;
 *                     SI32_ERROR_INVALID_ARGUMENT is returned for period <= 0.
 * @param[out] result  Pointer to store the angular mean.
 * @note Overflow prevention: intermediate arithmetic uses 64-bit widening.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ANG_001}
 */
si32_error_t si32_ang_mean_f(const si32_t a, const si32_t b, const si32_t period, si32_t* const result);

/**
 * @brief Test whether two angles are within a given tolerance of each other.
 *
 * Uses the shortest arc between the angles.  Both angles and the tolerance
 * are expressed in the same integer units as the period.
 *
 * @param[in] a         First angle.
 * @param[in] b         Second angle.
 * @param[in] tolerance Maximum allowed shortest-arc distance;
 *                      negative tolerance always returns SI32_FALSE.
 * @param[in] period    Full-circle period (must be > 0).
 * @return SI32_TRUE if |shortest arc| <= tolerance, SI32_FALSE otherwise.
 * @req{ANG_001}
 */
SI32_ATTR_CONST si32_bool_t si32_ang_within_tolerance_f(const si32_t a, const si32_t b, const si32_t tolerance,
                                                        const si32_t period);

/** @} */

#endif /* SI32_ANGLE_H */
