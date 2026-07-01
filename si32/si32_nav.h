// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_nav.h
 * @brief Navigation helpers: bearing, distance approximation, and waypoint sequencing.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Integer navigation mathematics for GPS/INS, UAV autopilots, and
 * ground-vehicle positioning systems.  This header provides operations
 * to:
 *
 *  - approximate sine and cosine in Q16 for angles in centidegrees;
 *  - compute bearing from North/East displacement;
 *  - perform single-step 2-D dead-reckoning position updates;
 *  - compute flat-earth distances from lat/lon deltas;
 *  - rotate NED vectors into body frame via yaw;
 *  - compute 2-D position error between estimate and reference;
 *  - compute signed course deviation and cross-track error;
 *  - test position against circular and rectangular geofences;
 *  - detect waypoint arrival;
 *  - compute instantaneous turn rate from heading pairs.
 *
 * Coordinates use integer centidegrees or milliarcseconds; distances
 * are in implementation-defined length units (typically millimetres).
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_NAV_H
#define SI32_NAV_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup nav Navigation and Dead Reckoning
 *  @brief Integer fixed-point navigation primitives for aerospace INS,
 *         space attitude/orbital mechanics, automotive ADAS dead reckoning,
 *         and railway position tracking.
 *
 *  @par Coordinate conventions
 *  - Positions are in integer millimeters (mm) unless noted otherwise.
 *  - Angles are in hundredths of a degree (0.01deg) unless noted otherwise.
 *    Full circle = 36000 units.  North = 0, East = 9000, South = 18000.
 *  - Q16 fixed-point (65536 = 1.0) is used for sine/cosine approximations.
 *  - Latitude/longitude deltas are in milliarcseconds (mas) where 1 degree
 *    = 3,600,000 mas.
 *
 *  @par Integer trigonometry
 *  Several functions require sin/cos of an angle.  A Q16-based integer
 *  approximation is used; callers can pass precomputed Q16 sin/cos values
 *  to avoid redundant computation.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_geometry.h
 *  @see si32_angle.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                                | Effect                              | Detection                           | Mitigation                       |
 *  |---------------------------------------------|-------------------------------------|-------------------------------------|----------------------------------|
 *  | Position quantization error                 | Accumulated drift in dead reckoning | Higher-resolution intermediate math | 64-bit position accumulator      |
 *  | Bearing wrap at 0/360 boundary              | Course discontinuity                | Wrap-safe angle subtraction         | Unsigned modular bearing         |
 *  | NULL pointer passed                         | No navigation result computed       | NULL check at entry                 | Return SI32_ERROR_NULL_POINTER   |
 *  | Distance approximation exceeds error budget | Safety margin violated              | Known worst-case error bound        | Document max approximation error |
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
 *  - Integer width: CHAR_BIT == 8; heading/angle units use byte-aligned arithmetic.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Compute an approximate integer sine in Q16 for an angle in 0.01deg.
 *
 * Uses a piecewise polynomial approximation accurate to better than +/-2 LSB
 * in Q16.  The angle is normalized internally to [0, 36000).
 *
 * @param[in]  angle_deg100  Angle in hundredths of a degree.
 * @param[out] result        Pointer to store sin(angle) in Q16 (-65536..65536).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NAV_001}
 */
si32_error_t si32_nav_sin_q16_f(const si32_t angle_deg100, si32_t* const result);

/**
 * @brief Compute an approximate integer cosine in Q16 for an angle in 0.01deg.
 *
 * Evaluates cos via sin(angle + 90deg) using the same polynomial
 * lookup as si32_nav_sin_q16_f.
 *
 * @param[in]  angle_deg100  Angle in hundredths of a degree.
 * @param[out] result        Pointer to store cos(angle) in Q16 (-65536..65536).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NAV_002}
 */
si32_error_t si32_nav_cos_q16_f(const si32_t angle_deg100, si32_t* const result);

/**
 * @brief Compute an approximate bearing from a North/East displacement.
 *
 * Returns the bearing from the origin to the point (dlat, dlon) as an
 * integer in hundredths of a degree [0, 36000).  Uses an integer atan2
 * approximation with +/-1deg worst-case error.
 *
 * @param[in]  dlat    North displacement (positive = north).
 * @param[in]  dlon    East displacement (positive = east).
 * @param[out] result  Pointer to store the bearing in 0.01deg units [0, 36000).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (dlat = 0 and dlon = 0 -- undefined bearing).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NAV_003}
 */
si32_error_t si32_nav_bearing_approx_f(const si32_t dlat, const si32_t dlon, si32_t* const result);

/**
 * @brief Perform one dead-reckoning position update in 2D.
 *
 * Computes:
 *   dx = speed * sin(heading) * dt / SCALE
 *   dy = speed * cos(heading) * dt / SCALE
 *   next_x = x + dx,  next_y = y + dy
 *
 * where sin/cos are the Q16 approximations from si32_nav_sin_q16_f /
 * si32_nav_cos_q16_f.  @p speed and @p dt must use consistent units.
 *
 * @param[in]  x           Current X position (East, in mm or chosen units).
 * @param[in]  y           Current Y position (North, in mm or chosen units).
 * @param[in]  speed       Speed in the same units as position per unit of dt.
 * @param[in]  heading_deg100 Heading in 0.01deg units (0 = North, 9000 = East).
 * @param[in]  dt          Time step in the same units as denominator of speed.
 * @param[out] next_x      Pointer to store the updated X position.
 * @param[out] next_y      Pointer to store the updated Y position.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NAV_004}
 */
si32_error_t si32_nav_dead_reckon_step_f(const si32_t x, const si32_t y, const si32_t speed,
                                         const si32_t heading_deg100, const si32_t dt, si32_t* const next_x,
                                         si32_t* const next_y);

/**
 * @brief Compute a flat-earth distance from lat/lon deltas in milliarcseconds.
 *
 * Uses the flat-earth approximation suitable for ranges up to ~50 km:
 *   dist_mm ~= sqrt((dlat_mas * MA2MM)^2 + (dlon_mas * COS_LAT_Q16 / 65536 * MA2MM)^2)
 *
 * where MA2MM = 1852000 / 3600000 (milliarcsecond to mm at equator, approximation).
 *
 * @param[in]  dlat_mas   Latitude delta in milliarcseconds.
 * @param[in]  dlon_mas   Longitude delta in milliarcseconds.
 * @param[in]  cos_lat_q16 Cosine of the reference latitude in Q16 (for longitude scaling).
 * @param[out] result_mm  Pointer to store the distance in millimeters.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NAV_001}
 */
si32_error_t si32_nav_flat_earth_dist_f(const si32_t dlat_mas, const si32_t dlon_mas, const si32_t cos_lat_q16,
                                        si32_t* const result_mm);

/**
 * @brief Rotate a 2D NED vector into the body frame using a yaw angle.
 *
 * Applies a 2D rotation (yaw only):
 *   body_x =  north * cos(yaw) + east * sin(yaw)
 *   body_y = -north * sin(yaw) + east * cos(yaw)
 *
 * @param[in]  north       North component of the NED vector.
 * @param[in]  east        East component of the NED vector.
 * @param[in]  yaw_deg100  Yaw angle in 0.01deg units.
 * @param[out] body_x      Pointer to store the forward body-frame component.
 * @param[out] body_y      Pointer to store the lateral (right) body-frame component.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NAV_001}
 */
si32_error_t si32_nav_ned_to_body_2d_f(const si32_t north, const si32_t east, const si32_t yaw_deg100,
                                       si32_t* const body_x, si32_t* const body_y);

/**
 * @brief Compute the Euclidean 2D position error between an estimate and a reference.
 *
 * result = floor(sqrt((est_x - ref_x)^2 + (est_y - ref_y)^2))
 *
 * @param[in]  est_x   Estimated X position.
 * @param[in]  est_y   Estimated Y position.
 * @param[in]  ref_x   Reference (truth) X position.
 * @param[in]  ref_y   Reference (truth) Y position.
 * @param[out] result  Pointer to store the integer position error.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NAV_001}
 */
si32_error_t si32_nav_position_error_f(const si32_t est_x, const si32_t est_y, const si32_t ref_x, const si32_t ref_y,
                                       si32_t* const result);

/**
 * @brief Compute signed course deviation between an actual and desired heading.
 *
 * Returns the shortest signed angular difference actual - desired, wrapped
 * to (-18000, +18000] (i.e. (-180deg, +180deg] in 0.01deg units).  A positive
 * value means the actual heading is to the right of the desired course.
 *
 * @param[in]  actual_deg100   Actual heading in 0.01deg units.
 * @param[in]  desired_deg100  Desired heading in 0.01deg units.
 * @param[out] result          Pointer to store the course deviation in 0.01deg units.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NAV_001}
 */
si32_error_t si32_nav_course_deviation_f(const si32_t actual_deg100, const si32_t desired_deg100, si32_t* const result);

/**
 * @brief Compute the perpendicular cross-track error from a point to a line.
 *
 * Given a track defined by two waypoints A = (@p ax, @p ay) and B = (@p bx,
 * @p by) and a vehicle position P = (@p px, @p py), computes the signed
 * perpendicular distance from P to line AB.  Positive values indicate P is
 * to the left of the AB track (in the direction of travel from A to B).
 *
 * Uses the 2D cross-product formula with a 64-bit intermediate.
 *
 * @param[in]  ax      Track start X.
 * @param[in]  ay      Track start Y.
 * @param[in]  bx      Track end X.
 * @param[in]  by      Track end Y.
 * @param[in]  px      Vehicle position X.
 * @param[in]  py      Vehicle position Y.
 * @param[out] result  Pointer to store the signed cross-track error (same units as input).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NAV_001}
 */
si32_error_t si32_nav_cross_track_error_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by,
                                          const si32_t px, const si32_t py, si32_t* const result);

/**
 * @brief Test whether a position is within a circular geofence.
 *
 * Returns SI32_TRUE if the squared Euclidean distance from (@p px, @p py) to
 * the fence centre (@p cx, @p cy) is less than or equal to @p radius squared.
 * The squared comparison avoids a square-root and overflow is guarded by
 * clamping the intermediate to INT32_MAX before comparison.
 *
 * @param[in] px      Vehicle position X (mm or consistent unit).
 * @param[in] py      Vehicle position Y.
 * @param[in] cx      Geofence centre X.
 * @param[in] cy      Geofence centre Y.
 * @param[in] radius  Geofence radius (same unit as positions, must be >= 0).
 * @return SI32_TRUE if inside or on the boundary, SI32_FALSE otherwise.
 * @req{NAV_001}
 */
SI32_ATTR_CONST si32_bool_t si32_nav_geofence_circle_f(const si32_t px, const si32_t py, const si32_t cx,
                                                       const si32_t cy, const si32_t radius);

/**
 * @brief Test whether a position is within an axis-aligned rectangular geofence.
 *
 * Returns SI32_TRUE if @p px in [@p x_min, @p x_max] and @p py in [@p y_min,
 * @p y_max].  The bounds are inclusive.  The function accepts @p x_min >
 * @p x_max (or y) and swaps internally so callers do not have to pre-sort.
 *
 * @param[in] px     Vehicle position X.
 * @param[in] py     Vehicle position Y.
 * @param[in] x_min  West boundary.
 * @param[in] x_max  East boundary.
 * @param[in] y_min  South boundary.
 * @param[in] y_max  North boundary.
 * @return SI32_TRUE if inside or on the boundary, SI32_FALSE otherwise.
 * @req{NAV_001}
 */
SI32_ATTR_CONST si32_bool_t si32_nav_geofence_rect_f(const si32_t px, const si32_t py, const si32_t x_min,
                                                     const si32_t x_max, const si32_t y_min, const si32_t y_max);

/**
 * @brief Test whether a waypoint has been reached.
 *
 * A waypoint at (@p wx, @p wy) is considered reached when the squared
 * distance from the vehicle at (@p px, @p py) to the waypoint is less than or
 * equal to @p proximity_radius squared.
 *
 * @param[in] px               Current vehicle X.
 * @param[in] py               Current vehicle Y.
 * @param[in] wx               Waypoint X.
 * @param[in] wy               Waypoint Y.
 * @param[in] proximity_radius Arrival radius (must be >= 0).
 * @return SI32_TRUE if within the arrival radius, SI32_FALSE otherwise.
 * @req{NAV_001}
 */
SI32_ATTR_CONST si32_bool_t si32_nav_wp_reached_f(const si32_t px, const si32_t py, const si32_t wx, const si32_t wy,
                                                  const si32_t proximity_radius);

/**
 * @brief Compute instantaneous turn rate from two successive heading readings.
 *
 * Returns the signed heading-change rate in 0.01deg per tick as the shortest
 * angular difference (prev -> curr, wrapped to (-18000, +18000]), divided by
 * @p dt_ticks.
 *
 * @param[in]  prev_deg100  Previous heading in 0.01deg.
 * @param[in]  curr_deg100  Current heading in 0.01deg.
 * @param[in]  dt_ticks     Elapsed time steps (must be > 0).
 * @param[out] result       Pointer to store the turn rate in 0.01deg/tick.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NAV_001}
 */
si32_error_t si32_nav_heading_rate_f(const si32_t prev_deg100, const si32_t curr_deg100, const si32_t dt_ticks,
                                     si32_t* const result);

/**
 * @brief Accumulate a trip-distance odometer from a speed and time step.
 *
 * Adds @p speed_mmps * @p dt_ms / 1000 mm to the odometer accumulator
 * @p trip_mm and stores the updated value.  The intermediate is computed in
 * 64-bit to prevent overflow; the result is clamped to INT32_MAX.
 *
 * @param[in]     trip_mm    Current odometer reading in mm.
 * @param[in]     speed_mmps Speed in mm/s (must be >= 0).
 * @param[in]     dt_ms      Elapsed time in milliseconds (must be >= 0).
 * @param[out]    result     Pointer to store the updated odometer value in mm.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (negative inputs).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NAV_001}
 */
si32_error_t si32_nav_trip_distance_step_f(const si32_t trip_mm, const si32_t speed_mmps, const si32_t dt_ms,
                                           si32_t* const result);

/**
 * @brief Estimate ground speed from two successive positions and a time step.
 *
 * Computes the Euclidean distance between (x0, y0) and (x1, y1) using the
 * hypot approximation, then divides by @p dt_ms to obtain a speed in mm/s.
 * Result is computed with a 64-bit intermediate to avoid overflow.
 *
 * @param[in]  x0      Previous position X (mm).
 * @param[in]  y0      Previous position Y (mm).
 * @param[in]  x1      Current position X (mm).
 * @param[in]  y1      Current position Y (mm).
 * @param[in]  dt_ms   Elapsed time in milliseconds (must be > 0).
 * @param[out] result  Pointer to store the estimated speed in mm/s.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NAV_001}
 */
si32_error_t si32_nav_doppler_speed_f(const si32_t x0, const si32_t y0, const si32_t x1, const si32_t y1,
                                      const si32_t dt_ms, si32_t* const result);

/** @} */

#endif /* SI32_NAV_H */
