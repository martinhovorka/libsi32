// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_slew.h
 * @brief Slew-rate limiting: symmetric and asymmetric rate clamping with Q16 sub-step support.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Slew-rate limiting for smooth actuator commanding and signal
 * conditioning.  This header provides operations to:
 *
 *  - limit the rate of change of a value symmetrically (equal rising
 *    and falling rate limits);
 *  - limit rates asymmetrically (different rising and falling bounds);
 *  - support Q16 sub-step fractional rate limits for fine-grained
 *    control at low update rates.
 *
 * Slew limiting prevents discontinuous jumps in output signals,
 * protecting mechanical actuators, power stages, and downstream
 * filters from excessive transients.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_SLEW_H
#define SI32_SLEW_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup slew Rate Limiting and Ramp Generation
 *  @brief Actuator slew-rate limiters, ramp generators, and rate-of-change
 *         monitors for flight control surfaces, railway traction commands,
 *         automotive EPS setpoints, and space thruster throttle profiles.
 *
 *  Slew-rate limiting prevents mechanical stress, electrical transients, and
 *  control instability caused by step changes in commanded values.
 *  These helpers operate on integer values; Q16 variants are provided
 *  where sub-unity rates are required.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_control.h
 *  @see si32_signal.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                       | Effect                              | Detection                                        | Mitigation                         |
 *  |------------------------------------|-------------------------------------|--------------------------------------------------|------------------------------------|
 *  | Rate limit of zero                 | Output never changes                | Rate > 0 validation                              | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | Asymmetric limit sign error        | Rising rate applied to falling edge | Separate positive/negative rate params           | Unit test both directions          |
 *  | NULL pointer passed                | No slew output computed             | NULL check at entry                              | Return SI32_ERROR_NULL_POINTER     |
 *  | Step-size overflow in Q16 multiply | Excessive single-step change        | 64-bit intermediate product                      | Saturate at rate limit             |
 *  | Delta computation overflow         | Rejected delta                      | Signed overflow detection via 64-bit subtraction | Return SI32_ERROR_OVERFLOW         |
 *  | Step index out of bounds           | Rejected ramp position              | step_now / steps_total range check at entry      | Return SI32_ERROR_OUT_OF_RANGE     |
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
 * @brief Asymmetric slew-rate limiter with separate rise and fall rate limits.
 *
 * On each call, advances @p current toward @p target by at most:
 * - @p max_rise ticks in the positive direction (target > current)
 * - @p max_fall ticks in the negative direction (target < current)
 *
 * @param[in]  current   Current output value.
 * @param[in]  target    Desired target value.
 * @param[in]  max_rise  Maximum allowed increase per step (must be >= 0).
 * @param[in]  max_fall  Maximum allowed decrease per step (must be >= 0).
 * @param[out] result    Pointer to store the new (rate-limited) output value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SLW_001}
 */
si32_error_t si32_slw_limit_step_f(const si32_t current, const si32_t target, const si32_t max_rise,
                                   const si32_t max_fall, si32_t* const result);

/**
 * @brief Symmetric slew-rate limiter (equal rise and fall rate).
 *
 * Advances @p current toward @p target by at most +/-@p max_rate per step.
 * Equivalent to si32_slw_limit_step_f with max_rise == max_fall.
 *
 * @param[in]  current   Current output value.
 * @param[in]  target    Desired target value.
 * @param[in]  max_rate  Maximum allowed change per step in either direction (must be >= 0).
 * @param[out] result    Pointer to store the new (rate-limited) output value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SLW_002}
 */
si32_error_t si32_slw_symmetric_step_f(const si32_t current, const si32_t target, const si32_t max_rate,
                                       si32_t* const result);

/**
 * @brief Test whether the observed change from @p previous to @p current exceeded a limit.
 *
 * Computes |current - previous| and tests against @p max_rate.  Used in
 * monitoring roles to detect unexpected actuator jumps or sensor spikes.
 *
 * @param[in] previous  Value at the previous time step.
 * @param[in] current   Value at the current time step.
 * @param[in] max_rate  Maximum allowed change in absolute value (must be >= 0).
 * @return SI32_TRUE if |current - previous| > max_rate, SI32_FALSE otherwise
 *         or if max_rate < 0.
 * @req{SLW_003}
 */
SI32_ATTR_CONST si32_bool_t si32_slw_rate_exceeded_f(const si32_t previous, const si32_t current,
                                                     const si32_t max_rate);

/**
 * @brief Count consecutive rate-limit violations and trip a flag at threshold.
 *
 * Updates a consecutive-violation counter:
 * - Increments if |current - previous| > @p limit.
 * - Decrements by 1 (to a minimum of 0) on any non-violating step.
 * - Sets @p tripped to SI32_TRUE once counter reaches @p threshold.
 *
 * @param[in]  previous   Value at the previous time step.
 * @param[in]  current    Value at the current time step.
 * @param[in]  limit      Per-step change limit (must be >= 0).
 * @param[in,out] count   Pointer to the consecutive-violation counter.
 * @param[in]  threshold  Trip threshold (must be > 0).
 * @param[out] tripped    Pointer to store SI32_TRUE when threshold is reached.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SLW_004}
 */
si32_error_t si32_slw_rate_monitor_step_f(const si32_t previous, const si32_t current, const si32_t limit,
                                          si32_t* const count, const si32_t threshold, si32_bool_t* const tripped);

/**
 * @brief Test whether a ramp has reached its target within a tolerance band.
 *
 * Returns SI32_TRUE when |current - target| <= @p tolerance, indicating
 * that the ramp has settled and further slew steps are not needed.
 *
 * @param[in] current    Current ramp output value.
 * @param[in] target     Ramp target value.
 * @param[in] tolerance  Settling tolerance (must be >= 0).
 * @return SI32_TRUE if settled (within tolerance), SI32_FALSE otherwise.
 * @req{SLW_005}
 */
SI32_ATTR_CONST si32_bool_t si32_slw_ramp_finished_f(const si32_t current, const si32_t target, const si32_t tolerance);

/**
 * @brief Q16 asymmetric slew-rate limiter for fractional rate limits.
 *
 * Identical in semantics to si32_slw_limit_step_f, but @p max_rise_q16
 * and @p max_fall_q16 are expressed in Q16 fixed-point so that rates
 * smaller than 1 LSB/step can be represented.
 *
 * The limiter maintains a Q16 accumulator in @p residual to carry
 * sub-integer increments across steps.
 *
 * @param[in]     current       Current integer output value.
 * @param[in]     target        Desired target value.
 * @param[in]     max_rise_q16  Maximum rise rate per step in Q16 (must be >= 0).
 * @param[in]     max_fall_q16  Maximum fall rate per step in Q16 (must be >= 0).
 * @param[in,out] residual      Pointer to the Q16 sub-step residual accumulator.
 * @param[out]    result        Pointer to store the new integer output value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SLW_006}
 */
si32_error_t si32_slw_limit_step_q16_f(const si32_t current, const si32_t target, const si32_t max_rise_q16,
                                       const si32_t max_fall_q16, si32_t* const residual, si32_t* const result);

/**
 * @brief Clamp an observed value change to a symmetric rate limit.
 *
 * Produces a corrected @p current clamped so that
 * |result - previous| <= max_rate.  Unlike si32_slw_limit_step_f, this
 * function has no target; it simply bounds the rate of an already-observed
 * signal, useful for sensor spike rejection.
 *
 * @param[in]  previous  Value at the previous time step.
 * @param[in]  current   Observed value at the current time step.
 * @param[in]  max_rate  Maximum allowed change per step in either direction (must be >= 0).
 * @param[out] result    Pointer to store the rate-clamped value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SLW_007}
 */
si32_error_t si32_slw_clamp_rate_f(const si32_t previous, const si32_t current, const si32_t max_rate,
                                   si32_t* const result);

/**
 * @brief Compute the signed delta between two time-step values with overflow detection.
 *
 * Calculates current - previous and detects integer overflow for the case
 * where the two values span the signed int32 range boundary.
 *
 * @param[in]  previous Value at the previous time step.
 * @param[in]  current  Value at the current time step.
 * @param[out] result   Pointer to store the signed delta (current - previous).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SLW_008}
 */
si32_error_t si32_slw_delta_f(const si32_t previous, const si32_t current, si32_t* const result);

/**
 * @brief Compute the number of slew steps required to reach @p target from @p current.
 *
 * Returns ceil(|target - current| / max_rate) -- the minimum number of unit steps
 * needed to bring the output to the target value.
 *
 * @param[in]  current   Current output value.
 * @param[in]  target    Desired target value.
 * @param[in]  max_rate  Allowed change per step (must be > 0).
 * @param[out] result    Pointer to store the step count (0 if already at target).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SLW_009}
 */
si32_error_t si32_slw_steps_to_target_f(const si32_t current, const si32_t target, const si32_t max_rate,
                                        si32_t* const result);

/**
 * @brief Compute the output at @p step_now along a linear ramp from @p start to @p end.
 *
 * Interpolates: result = start + (end - start) * step_now / steps_total.
 * Returns @p end when step_now >= steps_total.
 *
 * @param[in]  start        Ramp start value.
 * @param[in]  end          Ramp end value.
 * @param[in]  steps_total  Total number of steps in the ramp (must be > 0).
 * @param[in]  step_now     Current step index (0-based, clamped to [0, steps_total]).
 * @param[out] result       Pointer to store the interpolated ramp value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SLW_010}
 */
si32_error_t si32_slw_ramp_position_f(const si32_t start, const si32_t end, const si32_t steps_total,
                                      const si32_t step_now, si32_t* const result);

/** @} */

#endif /* SI32_SLEW_H */
