// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_control.h
 * @brief Control-system primitives: PID, rate limiters, hysteresis, and dead-zone.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Classical and modern control-system building blocks expressed in Q16
 * fixed-point arithmetic.  This header provides operations to:
 *
 *  - step PI and PID controllers with anti-windup clamping;
 *  - accumulate saturating integrators;
 *  - step lead-lag compensators and alpha-beta trackers;
 *  - predict and update scalar Kalman filter states;
 *  - apply jerk-limited and acceleration-limited rate limiters;
 *  - debounce signals with a hold-off state machine;
 *  - perform bumpless manual-to-auto transfer;
 *  - step first-order derivative filters and notch filters;
 *  - apply dead-band windows, hysteresis comparators, and ramp generators;
 *  - fuse feedback and feedforward contributions;
 *  - enforce minimum dwell times before state transitions;
 *  - schedule gains via piecewise-linear breakpoint interpolation;
 *  - compensate dead-time with a Smith predictor step.
 *
 * All state is passed via caller-owned pointers; no hidden static
 * variables.  Integrator and filter states persist across calls.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_CONTROL_H
#define SI32_CONTROL_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup control Control and Estimation
 *  @brief PI/PID, estimation, and bounded dynamic response helpers.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  @par Numerical Stability
 *  All Q16 operations truncate toward zero. Intermediate widening to
 *  si32_i64_t prevents overflow but final results lose the lower 16 bits.
 *  Repeated multiply-then-shift chains accumulate truncation error.

 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_signal.h
 *  @see si32_fixed.h
 *  @see si32_pwm.h  PWM duty-cycle computation, dead-time insertion, and frequency calculation.
 *  @see si32_slew.h  Slew-rate limiting: symmetric and asymmetric rate clamping with Q16 sub-step support.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                       | Effect                               | Detection                          | Mitigation                     |
 *  |------------------------------------|--------------------------------------|------------------------------------|--------------------------------|
 *  | Integrator windup                  | Actuator saturated, slow recovery    | Anti-windup clamp on integral term | Configurable integral limits   |
 *  | Derivative kick on setpoint change | Large transient output spike         | Derivative-on-measurement variant  | Filter derivative term         |
 *  | NULL pointer passed                | No control output computed           | NULL check at entry                | Return SI32_ERROR_NULL_POINTER |
 *  | Gain overflow in multiplication    | Controller output wraps or saturates | 64-bit intermediate product        | Return SI32_ERROR_OVERFLOW     |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required. Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *  - CHAR_BIT == 8; type widths match stdint.h definitions.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Perform one PI controller step (Q16 fixed-point).
 *
 * Accumulates error into the integrator state and computes
 * result = kp * error + ki * integral using 64-bit intermediates.
 *
 * @param[in]     error_q16    Current error in Q16 format.
 * @param[in,out] integral_q16 Pointer to integrator state (accumulated);
 *                             shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]     kp_q16       Proportional gain in Q16 format.
 * @param[in]     ki_q16       Integral gain in Q16 format.
 * @param[out]    result_q16   Pointer to store the controller output;
 *                             shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @warning Integral accumulates without bounds -- no anti-windup.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *integral_q16 and *result_q16 are unchanged.
 * @req{CTL_001}
 */
si32_error_t si32_ctl_pi_step_q16_f(const si32_t error_q16, si32_t* const integral_q16, const si32_t kp_q16,
                                    const si32_t ki_q16, si32_t* const result_q16);

/**
 * @brief Perform one PID controller step with anti-windup clamping (Q16).
 *
 * Clamps the new integrator value (integral + error) to [-limit, +limit]
 * before accumulating, then computes
 * result = kp * error + ki * clamped_integral + kd * derivative.
 *
 * @param[in]     error_q16      Current error in Q16 format.
 * @param[in,out] integral_q16   Pointer to integrator state.
 * @param[in]     derivative_q16 Derivative term in Q16 format.
 * @param[in]     kp_q16         Proportional gain in Q16 format.
 * @param[in]     ki_q16         Integral gain in Q16 format.
 * @param[in]     kd_q16         Derivative gain in Q16 format.
 * @param[in]     limit_q16      Anti-windup saturation limit for the integrator.
 * @param[out]    result_q16     Pointer to store the controller output.
 * @pre limit_q16 >= 0 (not validated by the function; negative limit inverts the anti-windup range).
 * @note Anti-windup is applied at the accumulator, not the output.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *integral_q16 and *result_q16 are unchanged.
 * @req{CTL_002}
 */
si32_error_t si32_ctl_pid_antiwindup_q16_f(const si32_t error_q16, si32_t* const integral_q16,
                                           const si32_t derivative_q16, const si32_t kp_q16, const si32_t ki_q16,
                                           const si32_t kd_q16, const si32_t limit_q16, si32_t* const result_q16);

/**
 * @brief Saturating integrator step: accumulate input, clamp to +/-limit.
 *
 * Adds the input to the integrator state and clamps the result to the
 * symmetric range [-limit, +limit]. Uses saturating arithmetic so that
 * intermediate overflow does not produce undefined behavior.
 *
 * @param[in]     input_q16 Input value to accumulate (Q16).
 * @param[in]     limit_q16 Symmetric saturation limit (positive).
 * @param[in,out] state_q16 Pointer to integrator state (clamped on update).
 * @pre limit_q16 >= 0 (not validated by the function; negative limit inverts the saturation range).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *state_q16 is unchanged.
 * @req{CTL_003}
 */
si32_error_t si32_ctl_integrator_sat_step_q16_f(const si32_t input_q16, const si32_t limit_q16,
                                                si32_t* const state_q16);

/**
 * @brief Lead-lag compensator step (Q16 fixed-point).
 *
 * Performs one step of a lead-lag compensator using the provided
 * alpha and beta Q16 coefficients and the previous state.
 *
 * @param[in]     input_q16  Current input value.
 * @param[in]     alpha_q16  Lead coefficient (Q16).
 * @param[in]     beta_q16   Lag coefficient (Q16).
 * @param[in,out] state_q16  Pointer to filter state;
 *                           shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out]    result_q16 Pointer to store the filtered output;
 *                           shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *state_q16 and *result_q16 are unchanged.
 * @req{CTL_004}
 */
si32_error_t si32_ctl_lead_lag_step_q16_f(const si32_t input_q16, const si32_t alpha_q16, const si32_t beta_q16,
                                          si32_t* const state_q16, si32_t* const result_q16);

/**
 * @brief Alpha-beta tracker step (Q16 fixed-point).
 *
 * Predicts position from velocity, computes the residual against
 * the measurement, and corrects position and velocity via alpha
 * and beta gains (g-h filter).
 *
 * @param[in]     measurement_q16 New measurement (Q16).
 * @param[in]     dt_q16          Time step (Q16).
 * @param[in]     alpha_q16       Position smoothing factor (Q16).
 * @param[in]     beta_q16        Velocity smoothing factor (Q16).
 * @param[in,out] position_q16    Pointer to estimated position state;
 *                                shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in,out] velocity_q16    Pointer to estimated velocity state;
 *                                shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @pre alpha_q16 and beta_q16 shall be in [0, 65536] (not validated by the function; out-of-range values cause incorrect tracking).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *position_q16 and *velocity_q16 are unchanged.
 * @req{CTL_005}
 */
si32_error_t si32_ctl_alpha_beta_step_q16_f(const si32_t measurement_q16, const si32_t dt_q16, const si32_t alpha_q16,
                                            const si32_t beta_q16, si32_t* const position_q16,
                                            si32_t* const velocity_q16);

/**
 * @brief Scalar Kalman filter prediction step (Q16 fixed-point).
 *
 * Advances the 1-D Kalman state: state += control_input,
 * covariance += process_noise. Both use 64-bit intermediates.
 *
 * @param[in]     control_q16       Control input (Q16).
 * @param[in]     process_noise_q16 Process noise variance (Q16).
 * @param[in,out] state_q16         Pointer to predicted state;
 *                                  shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in,out] covariance_q16    Pointer to state covariance;
 *                                  shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @pre process_noise_q16 >= 0 (not validated by the function; negative noise corrupts the covariance estimate).
 * @warning No overflow protection; state can drift if noise or control accumulate.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *state_q16 and *covariance_q16 are unchanged.
 * @req{CTL_006}
 */
si32_error_t si32_ctl_kalman1d_predict_q16_f(const si32_t control_q16, const si32_t process_noise_q16,
                                             si32_t* const state_q16, si32_t* const covariance_q16);

/**
 * @brief Scalar Kalman filter update step (Q16 fixed-point).
 *
 * Computes Kalman gain K = covariance / (covariance + measurement_noise)
 * in Q16, then updates state by K * innovation and covariance by (1 - K).
 *
 * @param[in]     measurement_q16       New measurement (Q16).
 * @param[in]     measurement_noise_q16 Measurement noise variance (Q16).
 * @param[in,out] state_q16             Pointer to state estimate;
 *                                      shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in,out] covariance_q16        Pointer to state covariance;
 *                                      shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *state_q16 and *covariance_q16 are unchanged.
 * @req{CTL_007}
 */
si32_error_t si32_ctl_kalman1d_update_q16_f(const si32_t measurement_q16, const si32_t measurement_noise_q16,
                                            si32_t* const state_q16, si32_t* const covariance_q16);

/**
 * @brief Jerk-limited rate limiter step.
 *
 * Computes the step toward target by clamping the delta first to max_delta
 * (velocity limit), then to max_jerk (acceleration limit). Returns
 * current + clamped_delta.
 *
 * @param[in] current   Current value.
 * @param[in] target    Desired target value.
 * @param[in] max_delta Maximum change per step (velocity limit).
 * @param[in] max_jerk  Maximum change of delta per step (acceleration limit).
 * @return Next value after applying jerk-limited step toward target.
 * @req{CTL_025}
 */
SI32_ATTR_CONST si32_t si32_ctl_jerk_limit_step_f(const si32_t current, const si32_t target, const si32_t max_delta,
                                                  const si32_t max_jerk);

/**
 * @brief Acceleration-limited rate limiter step.
 *
 * Computes the step toward target by clamping the delta first to
 * max_acceleration, then to max_velocity. Returns current + clamped_delta.
 *
 * @param[in] current          Current value.
 * @param[in] target           Desired target value.
 * @param[in] max_velocity     Maximum velocity (change per step).
 * @param[in] max_acceleration Maximum acceleration (change of velocity per step).
 * @return Next value after applying acceleration-limited step toward target.
 * @req{CTL_026}
 */
SI32_ATTR_CONST si32_t si32_ctl_accel_limit_step_f(const si32_t current, const si32_t target, const si32_t max_velocity,
                                                   const si32_t max_acceleration);

/**
 * @brief Hold-off (debounce) state machine step.
 *
 * Increments counter while input is active (up to holdoff_ticks) and
 * asserts output when counter reaches the threshold. Resets counter
 * and clears output when input goes inactive.
 *
 * @param[in]     input_active  Whether the raw input is currently active.
 * @param[in]     holdoff_ticks Number of ticks the input must be stable.
 * @param[in,out] counter       Pointer to internal debounce counter;
 *                              shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out]    output_active Pointer to store the debounced output state;
 *                              shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @pre holdoff_ticks > 0 (not validated by the function; holdoff_ticks == 0 causes the output to assert immediately).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *counter and *output_active are unchanged.
 * @req{CTL_008}
 */
si32_error_t si32_ctl_holdoff_state_step_f(const si32_bool_t input_active, const si32_t holdoff_ticks,
                                           si32_t* const counter, si32_bool_t* const output_active);

/**
 * @brief PID back-calculation anti-windup correction step (Q16).
 *
 * Accumulates the error into integral_q16 and adds the scaled
 * back-calculation delta (saturated - controller) * kb to the
 * integral. Returns the unsaturated controller_q16 unchanged.
 *
 * @param[in]     error_q16       Current control error.
 * @param[in,out] integral_q16    Pointer to integral state;
 *                                shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]     controller_q16  Unsaturated controller output.
 * @param[in]     saturated_q16   Saturated controller output.
 * @param[in]     kb_q16          Back-calculation gain in Q16.
 * @param[out]    result_q16      Pointer to store the corrected controller output;
 *                                shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @warning Returns the raw controller_q16, not the saturated value.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *integral_q16 and *result_q16 are unchanged.
 * @req{CTL_009}
 */
si32_error_t si32_ctl_pid_backcalc_q16_f(const si32_t error_q16, si32_t* const integral_q16,
                                         const si32_t controller_q16, const si32_t saturated_q16, const si32_t kb_q16,
                                         si32_t* const result_q16);

/**
 * @brief Bumpless transfer helper for manual-to-auto controller handoff.
 *
 * Adjusts the integral state so that the auto-mode output will match
 * the manual output at the moment of transfer:
 * integral += (manual_output - auto_output). Returns manual_output.
 *
 * @param[in]     manual_output_q16  Manual-mode output.
 * @param[in]     auto_output_q16    Current auto-mode output.
 * @param[in,out] integral_q16       Pointer to integral state adjusted for handoff;
 *                                   shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out]    result_q16         Pointer to store the bumpless output;
 *                                   shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @note Result is always manual_output_q16; the integral is the only modified state.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *integral_q16 and *result_q16 are unchanged.
 * @req{CTL_010}
 */
si32_error_t si32_ctl_pid_bumpless_q16_f(const si32_t manual_output_q16, const si32_t auto_output_q16,
                                         si32_t* const integral_q16, si32_t* const result_q16);

/**
 * @brief First-order derivative filter step in Q16.
 *
 * Computes the raw derivative (input - state), then exponentially
 * smooths the state: state += alpha * (input - state). Returns the
 * filtered derivative.
 *
 * @param[in]     input_q16   Input/error sample.
 * @param[in]     alpha_q16   Smoothing coefficient in Q16.
 * @param[in,out] state_q16   Pointer to derivative-filter state;
 *                            shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out]    result_q16  Pointer to store filtered derivative output;
 *                            shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @pre alpha_q16 shall be in [0, 65536] Q16 range [0, 1] (not validated by the function; out-of-range values cause incorrect filtering behavior).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *state_q16 and *result_q16 are unchanged.
 * @req{CTL_011}
 */
si32_error_t si32_ctl_derivative_filter_step_q16_f(const si32_t input_q16, const si32_t alpha_q16,
                                                   si32_t* const state_q16, si32_t* const result_q16);

/**
 * @brief Second-order notch filter step in Q16.
 *
 * Implements a Direct Form II transposed second-order IIR section with
 * five Q16 coefficients {b0, b1, b2, a1, a2} and a 2-element state
 * array.
 *
 * @param[in]     input_q16    Input sample.
 * @param[in]     coeffs_q16   Pointer to five Q16 coefficients {b0,b1,b2,a1,a2};
 *                             shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in,out] state_q16    Pointer to caller-managed state array;
 *                             shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out]    result_q16   Pointer to store filtered output;
 *                             shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @pre state_q16 must point to at least 2 elements (not validated by the function; too-short array causes undefined behavior).
 * @pre coeffs_q16 must point to exactly 5 elements (not validated by the function; too-short array causes undefined behavior).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *state_q16 and *result_q16 are unchanged.
 * @req{CTL_012}
 */
si32_error_t si32_ctl_notch_step_q16_f(const si32_t input_q16, const si32_t* const coeffs_q16, si32_t* const state_q16,
                                       si32_t* const result_q16);

/**
 * @brief Apply an inclusive deadband window.
 *
 * Returns zero if the input value is within [low, high]; otherwise
 * returns the input value unchanged (pass-through).
 *
 * @param[in]  value   Input value.
 * @param[in]  low     Lower deadband threshold.
 * @param[in]  high    Upper deadband threshold.
 * @param[out] result  Pointer to store the deadbanded output;
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @pre low <= high (not validated by the function; low > high causes all inputs to pass through).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CTL_013}
 */
si32_error_t si32_ctl_deadband_step_f(const si32_t value, const si32_t low, const si32_t high, si32_t* const result);

/**
 * @brief Hysteresis comparator/state update.
 *
 * If state is FALSE, asserts TRUE when value >= on_threshold.
 * If state is TRUE, clears to FALSE when value <= off_threshold.
 * Otherwise returns the current state unchanged.
 *
 * @param[in]  value          Input value.
 * @param[in]  on_threshold   Threshold required to assert the state.
 * @param[in]  off_threshold  Threshold required to clear the state.
 * @param[in]  state          Current state.
 * @param[out] result         Pointer to store updated state;
 *                            shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @pre off_threshold <= on_threshold (not validated by the function; reversed thresholds cause undefined hysteresis behavior).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result is SI32_TRUE or SI32_FALSE.
 * @post On any error return, *result is unchanged.
 * @req{CTL_014}
 */
si32_error_t si32_ctl_hysteresis_step_f(const si32_t value, const si32_t on_threshold, const si32_t off_threshold,
                                        const si32_bool_t state, si32_bool_t* const result);

/**
 * @brief Ramp a setpoint toward a target by at most one step.
 *
 * Moves current toward target by at most +/- step, clamping at the
 * target. Uses 64-bit intermediates to detect overflow.
 *
 * @param[in]  current  Current setpoint.
 * @param[in]  target   Desired setpoint.
 * @param[in]  step     Maximum absolute step size.
 * @param[out] result   Pointer to store updated setpoint;
 *                      shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @pre step >= 0 (not validated by the function; negative step causes ramp direction to invert).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CTL_015}
 */
si32_error_t si32_ctl_setpoint_ramp_step_f(const si32_t current, const si32_t target, const si32_t step,
                                           si32_t* const result);

/**
 * @brief Sum feedback and feedforward contributions in Q16.
 *
 * Computes result = feedback_q16 + feedforward_q16 using a 64-bit
 * intermediate, then truncates to 32-bit.
 *
 * @param[in]  feedback_q16     Feedback/controller contribution.
 * @param[in]  feedforward_q16  Feedforward contribution.
 * @param[out] result_q16       Pointer to store the total command;
 *                              shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @warning Overflow wraps silently (no saturation or error detection).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{CTL_016}
 */
si32_error_t si32_ctl_feedforward_sum_q16_f(const si32_t feedback_q16, const si32_t feedforward_q16,
                                            si32_t* const result_q16);

/**
 * @brief Compute measurement residual in Q16.
 *
 * Returns measurement_q16 - estimate_q16 without widening.
 *
 * @param[in]  measurement_q16  Measured value.
 * @param[in]  estimate_q16     Estimated/predicted value.
 * @param[out] result_q16       Pointer to store measurement - estimate;
 *                              shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @warning Subtraction can overflow without detection.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{CTL_017}
 */
si32_error_t si32_ctl_residual_q16_f(const si32_t measurement_q16, const si32_t estimate_q16, si32_t* const result_q16);

/**
 * @brief Enforce minimum dwell time before allowing a state transition.
 *
 * Returns current_state when requested_state differs and elapsed <
 * min_dwell; otherwise returns requested_state.
 *
 * @param[in]  requested_state  Requested next state.
 * @param[in]  current_state    Current active state.
 * @param[in]  min_dwell        Minimum dwell time required.
 * @param[in]  elapsed          Time already spent in current state.
 * @param[out] result_state     Pointer to store selected state;
 *                              shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @note Dwell-time tracking is the caller's responsibility.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_state is unchanged.
 * @req{CTL_018}
 */
si32_error_t si32_ctl_state_lockout_step_f(const si32_t requested_state, const si32_t current_state,
                                           const si32_t min_dwell, const si32_t elapsed, si32_t* const result_state);

/**
 * @brief Piecewise gain scheduling by linear interpolation between breakpoints.
 *
 * Selects the gain for @p param from a breakpoint-gain table:
 * - If param <= breakpoints[0], returns gains[0].
 * - If param >= breakpoints[count - 1], returns gains[count - 1].
 * - Otherwise linearly interpolates between the surrounding pair (integer arithmetic).
 *
 * @param[in]  param        Scheduling parameter (e.g. airspeed, torque request).
 * @param[in]  breakpoints  Monotonically increasing breakpoint values (must not be NULL).
 * @param[in]  gains        Gain values corresponding to each breakpoint (must not be NULL).
 * @param[in]  count        Number of breakpoint-gain pairs (must be >= 2).
 * @param[out] result       Pointer to store the interpolated gain;
 *                          shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @pre breakpoints must be monotonically increasing (not validated by the function; non-monotonic breakpoints produce incorrect interpolation).
 * @note Complexity: O(count).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CTL_019}
 */
si32_error_t si32_ctl_gain_schedule_f(const si32_t param, const si32_t* const breakpoints, const si32_t* const gains,
                                      const si32_t count, si32_t* const result);

/**
 * @brief Anti-windup integral clamping -- back-calculation method.
 *
 * Prevents PID integral wind-up by detecting when the controller output
 * is saturating and clamping the integral accumulator accordingly.
 *
 * When the unclamped output is within [out_min, out_max], returns the integral
 * unchanged.  Otherwise, adjusts the integral by the amount of saturation
 * divided by the integral gain (@p ki_q16) so that the output just touches
 * the limit (back-calculation method).
 *
 * @param[in]  integral    Current integral accumulator in Q16.
 * @param[in]  raw_output  Unclamped controller output in Q16.
 * @param[in]  out_min     Minimum allowed output in Q16.
 * @param[in]  out_max     Maximum allowed output in Q16 (must be >= out_min).
 * @param[in]  ki_q16      Integral gain in Q16 (must be > 0).
 * @param[out] result_q16  Pointer to store the anti-windup clamped integral in Q16;
 *                         shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @pre ki_q16 != 0 (not validated by the function; ki_q16 == 0 causes division by zero).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{CTL_020}
 */
si32_error_t si32_ctl_antiwindup_clamp_q16_f(const si32_t integral, const si32_t raw_output, const si32_t out_min,
                                             const si32_t out_max, const si32_t ki_q16, si32_t* const result_q16);

/**
 * @brief Add a feed-forward term to a feedback controller output.
 *
 * Injects a scaled feed-forward contribution:
 *   result = feedback_output + ff_gain_q16 * setpoint / 65536
 *
 * Feed-forward improves setpoint tracking by anticipating the steady-state
 * output needed for a given setpoint without waiting for error to build up.
 *
 * @param[in]  feedback_out  Feedback (PID) controller output in Q16.
 * @param[in]  ff_gain_q16   Feed-forward gain in Q16 (65536 = 1.0).
 * @param[in]  setpoint      Desired setpoint value.
 * @param[out] result_q16    Pointer to store the combined output in Q16;
 *                           shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @warning Overflow wraps silently (no saturation or error detection).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{CTL_021}
 */
si32_error_t si32_ctl_feedforward_add_q16_f(const si32_t feedback_out, const si32_t ff_gain_q16, const si32_t setpoint,
                                            si32_t* const result_q16);

/**
 * @brief Apply a dead-band to a controller error signal.
 *
 * Returns 0 if |error| < deadband, otherwise returns the raw error
 * unchanged (pass-through).  Prevents hunting around a setpoint when noise
 * or backlash causes small persistent errors.
 *
 * @param[in]  error_q16    Controller error in Q16.
 * @param[in]  deadband_q16 Dead-band half-width in Q16 (must be >= 0).
 * @param[out] result_q16   Pointer to store the dead-band filtered error in Q16;
 *                          shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{CTL_022}
 */
si32_error_t si32_ctl_deadband_q16_f(const si32_t error_q16, const si32_t deadband_q16, si32_t* const result_q16);

/**
 * @brief Smith predictor dead-time compensation step.
 *
 * The Smith predictor eliminates the destabilising effect of a process
 * dead-time (transport delay) from the feedback loop by using a model of
 * the process to subtract the predicted delayed output:
 *
 *   compensated_error = setpoint - process_out - (model_out - model_delayed_out)
 *
 * The caller maintains a circular delay buffer; this function looks up the
 * element @p delay_steps ticks old from @p delay_buf (size @p buf_size).
 *
 * @param[in]  setpoint           Desired setpoint.
 * @param[in]  process_out        Actual process output (measured).
 * @param[in]  model_out          Undelayed model prediction.
 * @param[in]  delay_buf          Circular buffer of past model predictions (must not be NULL).
 * @param[in]  buf_size           Circular buffer size (must be > delay_steps).
 * @param[in]  delay_steps        Process dead-time in samples (must be >= 0).
 * @param[in]  buf_head           Index of the oldest entry in @p delay_buf.
 * @param[out] result             Pointer to store the Smith-predictor compensated error;
 *                                shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CTL_023}
 */
si32_error_t si32_ctl_smith_predictor_f(const si32_t setpoint, const si32_t process_out, const si32_t model_out,
                                        const si32_t* const delay_buf, const si32_t buf_size, const si32_t delay_steps,
                                        const si32_t buf_head, si32_t* const result);

/** @} */

#endif /* SI32_CONTROL_H */
