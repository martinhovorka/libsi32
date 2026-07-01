// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_physics.h
 * @brief Integer physics: kinematics, projectile motion, collision, and gravity.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Integer kinematics and classical mechanics for simulation, control,
 * and safety verification.  This header provides operations to:
 *
 *  - compute displacement from velocity and acceleration (SUVAT);
 *  - derive final velocity from initial velocity, acceleration, and time;
 *  - compute projectile maximum height, horizontal range, and time of
 *    flight;
 *  - evaluate 1-D elastic collision outcomes;
 *  - compute kinetic and gravitational potential energy;
 *  - evaluate Newton's gravitational force at a given separation;
 *  - compute Hooke's law spring force;
 *  - approximate simple-pendulum period;
 *  - evaluate drag force from velocity and drag coefficient;
 *  - compute momentum and impulse.
 *
 * All physical quantities are expressed as plain integers in caller-
 * defined units (e.g., mm, mm/s, mm/s^2).  Widening to si32_i64_t
 * prevents intermediate overflow in squared and product terms.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_PHYSICS_H
#define SI32_PHYSICS_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup physics Physics and Simulation
 *  @brief Kinematics, dynamics, thermodynamics, electrostatics, 2D collision
 *         detection, and embedded simulation state-machine helpers.
 *
 *  Continuous quantities are represented as Q16 fixed-point (1 unit = 1/65536)
 *  unless the parameter name or documentation specifies otherwise.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_dimunits.h
 *  @see si32_fixed.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                            | Effect                            | Detection                       | Mitigation                     |
 *  |-----------------------------------------|-----------------------------------|---------------------------------|--------------------------------|
 *  | Velocity squared overflow               | Kinetic energy computation wraps  | 64-bit intermediate for v*v     | Return SI32_ERROR_OVERFLOW     |
 *  | Negative mass or time input             | Physically meaningless result     | Domain check (mass > 0, dt > 0) | Return SI32_ERROR_DOMAIN       |
 *  | NULL pointer passed                     | No physics result written         | NULL check at entry             | Return SI32_ERROR_NULL_POINTER |
 *  | Accumulation drift over long simulation | Position diverges from true value | Bounded-step size enforcement   | Caller limits dt magnitude     |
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
 *  - Integer width: CHAR_BIT == 8; Q16 arithmetic and state-encode/decode bit-packing assume 8-bit bytes.
 *
 *  @{
 */
/* clang-format on */

/* --- Kinematics ---------------------------------------------------------- */

/**
 * @brief Linear displacement under constant acceleration: s = v0*t + (a*t^2)/2 (Q16).
 *
 * Uses 64-bit intermediate arithmetic to compute the quadratic
 * displacement formula. Result is truncated, not rounded.
 *
 * @param[in]  v0     Initial velocity (Q16).
 * @param[in]  a      Acceleration (Q16).
 * @param[in]  t      Time (Q16).
 * @param[out] result Pointer to store the displacement (Q16).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_displacement_q16_f(const si32_t v0, const si32_t a, const si32_t t, si32_t* const result);

/**
 * @brief Final velocity under constant acceleration: v = v0 + a*t (Q16).
 *
 * Computes the product a*t in Q16 via 64-bit widening, adds v0,
 * and checks the result against INT32 bounds.
 *
 * @param[in]  v0     Initial velocity (Q16).
 * @param[in]  a      Acceleration (Q16).
 * @param[in]  t      Time (Q16).
 * @param[out] result Pointer to store the velocity (Q16).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_002}
 */
si32_error_t si32_phy_velocity_q16_f(const si32_t v0, const si32_t a, const si32_t t, si32_t* const result);

/**
 * @brief Projectile height at time t: h = v0y*t - (g*t^2)/2 (integer scaled).
 *
 * Uses 64-bit arithmetic for the quadratic term and checks overflow
 * bounds before storing.
 *
 * @param[in]  v0y    Initial vertical velocity (same units as result).
 * @param[in]  g      Gravitational acceleration (same units; typically positive).
 * @param[in]  t      Time step.
 * @param[out] result Pointer to store the height.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_003}
 */
si32_error_t si32_phy_projectile_height_f(const si32_t v0y, const si32_t g, const si32_t t, si32_t* const result);

/**
 * @brief Time to peak of projectile: t_peak = v0y / g.
 *
 * Integer truncating division; returns SI32_ERROR_DIVIDE_BY_ZERO
 * when g == 0.
 *
 * @param[in]  v0y    Initial vertical velocity.
 * @param[in]  g      Gravitational acceleration (must be > 0).
 * @param[out] result Pointer to store the time to peak.
 * @warning Truncating division rounds toward zero, not floor.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO (g == 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_004}
 */
si32_error_t si32_phy_projectile_peak_time_f(const si32_t v0y, const si32_t g, si32_t* const result);

/**
 * @brief Verlet integration step: x_next = 2*x_curr - x_prev + a * dt^2 (Q16).
 *
 * Second-order symplectic integrator using the Stormer-Verlet formula.
 * Uses 64-bit intermediates for the acceleration term.
 *
 * @param[in]  x_curr   Current position (Q16).
 * @param[in]  x_prev   Previous position (Q16).
 * @param[in]  a        Acceleration (Q16).
 * @param[in]  dt_sq_q16 dt^2 in Q16.
 * @param[out] x_next   Pointer to store the next position (Q16).
 * @note Energy-preserving for conservative systems.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_verlet_step_q16_f(const si32_t x_curr, const si32_t x_prev, const si32_t a,
                                        const si32_t dt_sq_q16, si32_t* const x_next);

/**
 * @brief Euler integration step: x_next = x + v*dt (Q16).
 *
 * Forward Euler step using Q16 multiplication. No overflow check
 * on the accumulated result.
 *
 * @param[in]  x       Current value (Q16).
 * @param[in]  v       Rate of change (Q16).
 * @param[in]  dt_q16  Time step (Q16).
 * @param[out] result  Pointer to store the updated value (Q16).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_euler_step_q16_f(const si32_t x, const si32_t v, const si32_t dt_q16, si32_t* const result);

/* --- Dynamics ------------------------------------------------------------ */

/**
 * @brief Momentum: p = m * v (Q16).
 *
 * Multiplies mass and velocity via 64-bit Q16 multiply helper
 * (product >> 16) with overflow detection.
 *
 * @param[in]  m      Mass (Q16).
 * @param[in]  v      Velocity (Q16).
 * @param[out] result Pointer to store the momentum (Q16).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_momentum_q16_f(const si32_t m, const si32_t v, si32_t* const result);

/**
 * @brief Kinetic energy: KE = (m * v^2) / 2 (Q16 scaled, overflow checked).
 *
 * Computes v^2 via unsigned magnitude squaring (>> 16), then
 * multiplies by m and divides by 2 via Q17 floor division.
 *
 * @param[in]  m      Mass (Q16).
 * @param[in]  v      Velocity (Q16).
 * @param[out] result Pointer to store kinetic energy (Q16).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_kinetic_energy_q16_f(const si32_t m, const si32_t v, si32_t* const result);

/**
 * @brief Spring (Hooke's law) restoring force: F = -k * x.
 *
 * Computes the product -k*x using 64-bit intermediate and checks
 * overflow bounds before storing.
 *
 * @param[in]  k      Spring constant (positive).
 * @param[in]  x      Displacement from equilibrium.
 * @param[out] result Pointer to store the force.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_spring_force_f(const si32_t k, const si32_t x, si32_t* const result);

/**
 * @brief 1D elastic collision: compute post-collision velocities for two bodies.
 *
 * Applies conservation of momentum and kinetic energy:
 * v1' = ((m1-m2)*v1 + 2*m2*v2) / (m1+m2),
 * v2' = ((m2-m1)*v2 + 2*m1*v1) / (m1+m2).
 *
 * @param[in]  m1     Mass of body 1 (> 0).
 * @param[in]  v1     Velocity of body 1.
 * @param[in]  m2     Mass of body 2 (> 0).
 * @param[in]  v2     Velocity of body 2.
 * @param[out] v1_out Pointer to store post-collision velocity of body 1.
 * @param[out] v2_out Pointer to store post-collision velocity of body 2.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_elastic_collision_1d_f(const si32_t m1, const si32_t v1, const si32_t m2, const si32_t v2,
                                             si32_t* const v1_out, si32_t* const v2_out);

/**
 * @brief 1D center of mass: x_cm = (m1*x1 + m2*x2) / (m1 + m2).
 *
 * Weighted average of two positions using 64-bit intermediate
 * arithmetic. Returns SI32_ERROR_DOMAIN if either mass is <= 0.
 *
 * @param[in]  m1     Mass of body 1 (> 0).
 * @param[in]  x1     Position of body 1.
 * @param[in]  m2     Mass of body 2 (> 0).
 * @param[in]  x2     Position of body 2.
 * @param[out] result Pointer to store the center of mass position.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_center_of_mass_1d_f(const si32_t m1, const si32_t x1, const si32_t m2, const si32_t x2,
                                          si32_t* const result);

/**
 * @brief Impulse: J = F * dt (Q16, overflow checked).
 *
 * Multiplies force and time interval via 64-bit Q16 multiply
 * helper (product >> 16), truncating the result to 32 bits.
 *
 * @param[in]  f       Force (Q16).
 * @param[in]  dt_q16  Time interval (Q16).
 * @param[out] result  Pointer to store the impulse (Q16).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_impulse_q16_f(const si32_t f, const si32_t dt_q16, si32_t* const result);

/* --- Thermodynamics / Electrostatics ------------------------------------- */

/**
 * @brief Newton's law of cooling step: T_new = T + alpha*(T_ambient - T) (Q16).
 *
 * Performs one Euler step of Newton's law of cooling:
 * T_next = T + alpha * (T_ambient - T), all in Q16 fixed-point.
 *
 * @param[in] t         Current temperature (Q16).
 * @param[in] t_amb     Ambient temperature (Q16).
 * @param[in] alpha_q16 Cooling coefficient in Q16 (0 = no cooling, 65536 = instant).
 * @return Updated temperature (Q16).
 * @req{PHY_001}
 */
SI32_ATTR_CONST si32_t si32_phy_newton_cooling_step_q16_f(const si32_t t, const si32_t t_amb, const si32_t alpha_q16);

/**
 * @brief Ohm's law: V_mV = I_mA * R_ohm.
 *
 * Multiplies current by resistance using 64-bit intermediate and
 * truncates to 32-bit.
 *
 * @param[in]  i_ma   Current in milliamperes.
 * @param[in]  r_ohm  Resistance in ohms.
 * @param[out] v_mv   Pointer to store voltage in millivolts.
 * @note Units: mA * ohm = mV.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_ohms_law_f(const si32_t i_ma, const si32_t r_ohm, si32_t* const v_mv);

/**
 * @brief Electrical power: P_uW = V_mV * I_mA.
 *
 * Computes electrical power in microwatts from voltage in millivolts and
 * current in milliamperes using a 64-bit intermediate product to avoid
 * overflow during the multiplication.
 *
 * @param[in]  v_mv  Voltage in millivolts.
 * @param[in]  i_ma  Current in milliamperes.
 * @param[out] p_uw  Pointer to store power in microwatts.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_electric_power_f(const si32_t v_mv, const si32_t i_ma, si32_t* const p_uw);

/* --- Geometry and Collision Detection ------------------------------------ */

/**
 * @brief 2D axis-aligned bounding box (AABB) overlap test.
 *
 * Returns SI32_TRUE when the projections of both boxes overlap on
 * both the X and Y axes.
 *
 * @param[in] ax X position of box A (top-left corner).
 * @param[in] ay Y position of box A (top-left corner).
 * @param[in] aw Width of box A.
 * @param[in] ah Height of box A.
 * @param[in] bx X position of box B.
 * @param[in] by Y position of box B.
 * @param[in] bw Width of box B.
 * @param[in] bh Height of box B.
 * @return SI32_TRUE if the boxes overlap, SI32_FALSE otherwise.
 * @req{PHY_001}
 */
SI32_ATTR_CONST si32_bool_t si32_phy_aabb_overlap_f(const si32_t ax, const si32_t ay, const si32_t aw, const si32_t ah,
                                                    const si32_t bx, const si32_t by, const si32_t bw, const si32_t bh);

/**
 * @brief 2D circle-circle overlap test.
 *
 * Returns SI32_TRUE when (x1-x2)^2 + (y1-y2)^2 <= (r1+r2)^2.
 *
 * @param[in] x1 Center X of circle 1.
 * @param[in] y1 Center Y of circle 1.
 * @param[in] r1 Radius of circle 1.
 * @param[in] x2 Center X of circle 2.
 * @param[in] y2 Center Y of circle 2.
 * @param[in] r2 Radius of circle 2.
 * @return SI32_TRUE if circles overlap (distance^2 < (r1+r2)^2), SI32_FALSE otherwise.
 * @req{PHY_001}
 */
SI32_ATTR_CONST si32_bool_t si32_phy_circle_overlap_f(const si32_t x1, const si32_t y1, const si32_t r1,
                                                      const si32_t x2, const si32_t y2, const si32_t r2);

/**
 * @brief Point-in-AABB test.
 *
 * Returns SI32_TRUE when ax <= px < ax+aw and ay <= py < ay+ah.
 *
 * @param[in] px Point X.
 * @param[in] py Point Y.
 * @param[in] ax Box top-left X.
 * @param[in] ay Box top-left Y.
 * @param[in] aw Box width.
 * @param[in] ah Box height.
 * @return SI32_TRUE if the point is inside the box, SI32_FALSE otherwise.
 * @req{PHY_001}
 */
SI32_ATTR_CONST si32_bool_t si32_phy_point_in_aabb_f(const si32_t px, const si32_t py, const si32_t ax, const si32_t ay,
                                                     const si32_t aw, const si32_t ah);

/**
 * @brief Approximate angle of a 2-D vector as a Q16 fraction of 90 degrees.
 *
 * Computes angle ~= |dy| / (|dx| + |dy|) scaled to [0, 65536].  The sign
 * is negative when dx and dy have opposite signs.  Result is zero when
 * both components are zero.
 *
 * @param[in]  dx     X component of the direction vector.
 * @param[in]  dy     Y component of the direction vector.
 * @param[out] result Pointer to store the approximate angle.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_angle_approx_q16_f(const si32_t dx, const si32_t dy, si32_t* const result);

/**
 * @brief Scaled gravitational force between two point masses: F ~ m1*m2 / dist_sq.
 *
 * Computes (m1 * m2) / dist_sq using 64-bit intermediate.
 * G is not included; caller scales as needed.
 *
 * @param[in]  m1      Mass 1 (> 0).
 * @param[in]  m2      Mass 2 (> 0).
 * @param[in]  dist_sq Squared distance between the masses (> 0).
 * @param[out] result  Pointer to store the force (arbitrary scaled units).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_gravity_scaled_f(const si32_t m1, const si32_t m2, const si32_t dist_sq, si32_t* const result);

/* --- State Machines ------------------------------------------------------ */

/**
 * @brief Encode a state ID and flags into a single packed word.
 *
 * Packs flags and state_id into a single integer: flags * max_states +
 * (state_id % max_states). Returns -1 when max_states <= 0.
 *
 * @param[in] flags      Bitfield of flags (occupies upper bits).
 * @param[in] state_id   State index (0 .. max_states-1).
 * @param[in] max_states Maximum number of states (determines bit width).
 * @return Packed state word, or -1 on invalid arguments.
 * @req{PHY_001}
 */
SI32_ATTR_CONST si32_t si32_phy_state_encode_f(const si32_t flags, const si32_t state_id, const si32_t max_states);

/**
 * @brief Decode a packed state word into flags and state ID.
 *
 * Inverse of si32_phy_state_encode_f: extracts state_id = word %
 * max_states and flags = word / max_states.
 *
 * @param[in]  word       Packed state word (produced by si32_phy_state_encode_f).
 * @param[in]  max_states Maximum number of states.
 * @param[out] flags      Pointer to store extracted flags.
 * @param[out] state_id   Pointer to store extracted state ID.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT
 *         (max_states <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_state_decode_f(const si32_t word, const si32_t max_states, si32_t* const flags,
                                     si32_t* const state_id);

/**
 * @brief Friction force: F = -mu * N in Q16.
 *
 * Computes the product -(mu_q16 * normal) >> 16.
 *
 * @param[in]  normal Normal force.
 * @param[in]  mu_q16 Friction coefficient in Q16.
 * @param[out] result Pointer to store the friction force.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_friction_force_f(const si32_t normal, const si32_t mu_q16, si32_t* const result);

/**
 * @brief Damped spring force: F = -k*x - c*v.
 *
 * Computes the sum of restoring and damping forces using 64-bit
 * intermediates and checks overflow bounds before storing.
 *
 * @param[in]  k      Spring constant.
 * @param[in]  x      Displacement.
 * @param[in]  c      Damping coefficient.
 * @param[in]  v      Velocity.
 * @param[out] result Pointer to store the force.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_damped_spring_force_f(const si32_t k, const si32_t x, const si32_t c, const si32_t v,
                                            si32_t* const result);

/**
 * @brief Centripetal acceleration: a = v^2 / r.
 *
 * Squares velocity using 64-bit intermediate, then divides by radius.
 * Returns SI32_ERROR_DIVIDE_BY_ZERO when r == 0.
 *
 * @param[in]  v      Velocity.
 * @param[in]  r      Radius (must not be 0).
 * @param[out] result Pointer to store the acceleration.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_centripetal_accel_f(const si32_t v, const si32_t r, si32_t* const result);

/**
 * @brief Point-in-circle test: (px-cx)^2 + (py-cy)^2 <= r^2.
 *
 * Computes squared distance and compares against r^2
 * using 64-bit intermediate to avoid overflow.
 *
 * @param[in] px Point X coordinate.
 * @param[in] py Point Y coordinate.
 * @param[in] cx Circle center X.
 * @param[in] cy Circle center Y.
 * @param[in] r  Circle radius.
 * @return SI32_TRUE if point is inside or on the circle, SI32_FALSE otherwise.
 * @req{PHY_001}
 */
SI32_ATTR_CONST si32_bool_t si32_phy_point_in_circle_f(const si32_t px, const si32_t py, const si32_t cx,
                                                       const si32_t cy, const si32_t r);

/**
 * @brief Determine which side of line segment AB point P is on.
 *
 * Computes the 2-D cross product (B-A) x (P-A) using 64-bit widening
 * and returns the sign: +1 (left/CCW), -1 (right/CW), or 0 (collinear).
 *
 * @param[in] ax Line start X.
 * @param[in] ay Line start Y.
 * @param[in] bx Line end X.
 * @param[in] by Line end Y.
 * @param[in] px Point X.
 * @param[in] py Point Y.
 * @return -1 (right/CW), 0 (on line), or +1 (left/CCW).
 * @req{PHY_001}
 */
SI32_ATTR_CONST si32_t si32_phy_line_segment_side_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by,
                                                    const si32_t px, const si32_t py);

/**
 * @brief Symplectic Euler integration step (energy-conserving) in Q16.
 *
 * Updates velocity first (v_new = v + a*dt), then position using
 * the updated velocity (x_new = x + v_new*dt). Uses 64-bit
 * intermediates for the Q16 products.
 *
 * @param[in]  x      Current position.
 * @param[in]  v      Current velocity.
 * @param[in]  a      Acceleration.
 * @param[in]  dt_q16 Time step in Q16.
 * @param[out] x_out  Pointer to store updated position.
 * @param[out] v_out  Pointer to store updated velocity.
 * @note Preserves phase-space volume (symplectic property).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_symplectic_euler_step_q16_f(const si32_t x, const si32_t v, const si32_t a, const si32_t dt_q16,
                                                  si32_t* const x_out, si32_t* const v_out);

/**
 * @brief Squared perpendicular distance from point P to infinite line through AB.
 *
 * Computes cross_product(AB, AP)^2 / |AB|^2 using 64-bit arithmetic.
 * Returns SI32_ERROR_DOMAIN when A == B (degenerate line).
 *
 * @param[in]  ax     Segment start X.
 * @param[in]  ay     Segment start Y.
 * @param[in]  bx     Segment end X.
 * @param[in]  by     Segment end Y.
 * @param[in]  px     Point X.
 * @param[in]  py     Point Y.
 * @param[out] result Pointer to store the squared distance.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_distance_point_line_sq_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by,
                                               const si32_t px, const si32_t py, si32_t* const result);

/**
 * @brief Gravitational potential energy: PE = m * g * h.
 *
 * Two-stage overflow detection: first m*g in 64-bit, then checks
 * if (m*g)*h fits INT32 before storing.
 *
 * @param[in]  m      Mass.
 * @param[in]  g      Gravitational acceleration.
 * @param[in]  h      Height.
 * @param[out] result Pointer to store the potential energy.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_gravitational_pe_f(const si32_t m, const si32_t g, const si32_t h, si32_t* const result);

/**
 * @brief Compute scaled aerodynamic drag force proportional to speed^2.
 *
 * Computes F = coeff * |speed|^2 / 2 using Q16 scaling.
 *
 * @param[in]  speed_q16   Speed in Q16.
 * @param[in]  coeff_q16   Lumped drag coefficient in Q16.
 * @param[out] result      Pointer to store drag-force proxy.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_drag_force_scaled_f(const si32_t speed_q16, const si32_t coeff_q16, si32_t* const result);

/**
 * @brief Compute stopping distance under constant deceleration.
 *
 * Computes d = v0^2 / (2 * decel) using 64-bit intermediate for v0^2.
 *
 * @param[in]  v0      Initial speed.
 * @param[in]  decel   Positive deceleration magnitude.
 * @param[out] result  Pointer to store braking distance.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_braking_distance_f(const si32_t v0, const si32_t decel, si32_t* const result);

/**
 * @brief Compute time required to stop under constant deceleration.
 *
 * Computes t = v0 / decel using truncating integer division.
 *
 * @param[in]  v0      Initial speed.
 * @param[in]  decel   Positive deceleration magnitude.
 * @param[out] result  Pointer to store stopping time.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_time_to_stop_f(const si32_t v0, const si32_t decel, si32_t* const result);

/**
 * @brief Compute headway time as distance / speed in Q16.
 *
 * Computes (distance * 65536) / speed to produce a Q16 time value.
 *
 * @param[in]  distance     Separation distance.
 * @param[in]  speed        Relative or vehicle speed.
 * @param[out] result_q16   Pointer to store headway time in Q16.
 * @note Result is in Q16 time units.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_headway_time_q16_f(const si32_t distance, const si32_t speed, si32_t* const result_q16);

/**
 * @brief Compute wheel-slip ratio in Q16.
 *
 * Computes ((wheel_speed - vehicle_speed) * 65536) / vehicle_speed.
 *
 * @param[in]  vehicle_speed  Vehicle reference speed.
 * @param[in]  wheel_speed    Wheel circumferential speed.
 * @param[out] result_q16     Pointer to store slip ratio in Q16.
 * @note 0 = no slip; positive = spin-up; negative = lockup.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_wheel_slip_ratio_q16_f(const si32_t vehicle_speed, const si32_t wheel_speed,
                                             si32_t* const result_q16);

/**
 * @brief Thermal RC network update step in Q16.
 *
 * Euler step of the thermal RC model:
 * dT = (power*Rth + (ambient - temp)) * dt / (Rth * Cth).
 *
 * @param[in]  temp_q16      Current temperature.
 * @param[in]  ambient_q16   Ambient temperature.
 * @param[in]  power_q16     Applied thermal power.
 * @param[in]  rth_q16       Thermal resistance.
 * @param[in]  cth_q16       Thermal capacitance.
 * @param[in]  dt_q16        Time step.
 * @param[out] result_q16    Pointer to store updated temperature.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_thermal_rc_step_q16_f(const si32_t temp_q16, const si32_t ambient_q16, const si32_t power_q16,
                                            const si32_t rth_q16, const si32_t cth_q16, const si32_t dt_q16,
                                            si32_t* const result_q16);

/**
 * @brief Compute force from pressure and area.
 *
 * Computes F = pressure * area using 64-bit intermediate with
 * overflow check.
 *
 * @param[in]  area     Effective area.
 * @param[in]  pressure Pressure.
 * @param[out] result   Pointer to store force.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_pressure_force_f(const si32_t area, const si32_t pressure, si32_t* const result);

/**
 * @brief Compute torque from force and moment arm.
 *
 * Computes torque = force * arm using 64-bit intermediate with
 * overflow check.
 *
 * @param[in]  force   Applied force.
 * @param[in]  arm     Lever arm length.
 * @param[out] result  Pointer to store torque.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_torque_from_force_f(const si32_t force, const si32_t arm, si32_t* const result);

/**
 * @brief Compute power from torque and angular speed.
 *
 * Computes mechanical power as the product of applied torque and angular
 * velocity (in Q16 fixed-point). Uses a wider intermediate to avoid
 * overflow.
 *
 * @param[in]  torque     Applied torque.
 * @param[in]  omega_q16  Angular speed in Q16.
 * @param[out] result     Pointer to store power.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_power_from_torque_speed_f(const si32_t torque, const si32_t omega_q16, si32_t* const result);

/**
 * @brief Test whether available braking distance exceeds required stopping distance.
 *
 * Returns SI32_TRUE when available_distance >= stopping_distance.
 *
 * @param[in] stopping_distance   Required stopping distance.
 * @param[in] available_distance  Available distance to stop.
 * @return SI32_TRUE if the margin is non-negative, SI32_FALSE otherwise.
 * @req{PHY_001}
 */
SI32_ATTR_CONST si32_bool_t si32_phy_brake_margin_ok_f(const si32_t stopping_distance, const si32_t available_distance);

/**
 * @brief Compute the RC time to reach a target voltage fraction.
 *
 * Returns the number of time constants tau (* 1000, i.e. millitau) required for
 * an RC circuit to charge from 0 to @p fraction_q16 of Vcc:
 *   t/tau = -ln(1 - fraction)
 * approximated in integer arithmetic via the Q16 ln function.
 *
 * @param[in]  fraction_q16  Target voltage fraction in Q16 (must be in
 *                           [0, 65535]; 65536 = Vcc is unreachable).
 * @param[out] result_mtau   Pointer to store the time in milli-time-constants.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_rc_charge_time_f(const si32_t fraction_q16, si32_t* const result_mtau);

/**
 * @brief Integrate a gyroscope rate with first-order drift compensation.
 *
 * Implements a discrete-time gyro integration step:
 *   angle += (rate - drift_q16) * dt_ms / 1000
 * in Q16 arithmetic, where @p drift_q16 is the estimated constant bias.
 * The result is wrapped to [-18000, +18000) (0.01deg units, full circle = 36000).
 *
 * @param[in]     angle_deg100  Current integrated angle in 0.01deg.
 * @param[in]     rate_deg100   Measured angular rate in 0.01deg/s.
 * @param[in]     drift_q16     Estimated gyro bias in Q16 0.01deg/s.
 * @param[in]     dt_ms         Time step in milliseconds (must be > 0).
 * @param[out]    result        Pointer to store updated angle in 0.01deg.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_gyro_drift_integrate_f(const si32_t angle_deg100, const si32_t rate_deg100,
                                             const si32_t drift_q16, const si32_t dt_ms, si32_t* const result);

/**
 * @brief Estimate mass air flow from pressure differential and orifice constant.
 *
 * Computes a simplified linear orifice flow estimate:
 *   flow = k_q16 * delta_p_pa  (Q16 multiply)
 * where @p k_q16 is the combined orifice constant in Q16 (mg/s per Pa)
 * and @p delta_p_pa is the pressure differential in Pascals.
 *
 * @param[in]  delta_p_pa  Pressure differential in Pa (must be >= 0).
 * @param[in]  k_q16       Orifice constant in Q16 (mg/s per sqrt(Pa)).
 * @param[out] result      Pointer to store the estimated mass air flow in mg/s.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_air_mass_flow_f(const si32_t delta_p_pa, const si32_t k_q16, si32_t* const result);

/**
 * @brief Approximate vehicle tire slip angle from velocity components.
 *
 * Computes the ratio vy/vx as a Q16 fixed-point value, representing
 * the small-angle approximation of atan2(vy, vx) in Q16 radians.
 *
 * @param[in]  vy_mmps  Lateral velocity component in mm/s.
 * @param[in]  vx_mmps  Longitudinal velocity component in mm/s (must be != 0).
 * @param[out] result   Pointer to store the slip angle in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_slip_angle_approx_f(const si32_t vy_mmps, const si32_t vx_mmps, si32_t* const result);

/**
 * @brief Compute lateral load transfer in cornering (Q16).
 *
 * Implements the quasi-static load transfer formula:
 *   DeltaFz = m * ay * hcg / track_width
 * where all mass, height, and width values are in mm and g-units (mg):
 *   delta_fz = (mass_g * ay_mg * hcg_mm) / track_mm
 * using 64-bit intermediate arithmetic.
 *
 * @param[in]  mass_g       Vehicle mass in grams.
 * @param[in]  ay_mg        Lateral acceleration in milli-g (1000 = 1 g).
 * @param[in]  hcg_mm       Centre-of-gravity height in mm.
 * @param[in]  track_mm     Track width in mm (must be > 0).
 * @param[out] result_mg    Pointer to store load transfer in milli-g * grams.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{PHY_001}
 */
si32_error_t si32_phy_load_transfer_q16_f(const si32_t mass_g, const si32_t ay_mg, const si32_t hcg_mm,
                                          const si32_t track_mm, si32_t* const result_mg);

/** @} */

#endif /* SI32_PHYSICS_H */
