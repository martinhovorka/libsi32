// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_kalman.h
 * @brief Scalar Kalman filter primitives in Q16 fixed-point arithmetic.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Provides the individual predict and update steps of the discrete-time
 * Kalman filter for a scalar (1-D) state.  Each function maps to exactly one
 * equation from the standard Kalman algorithm, allowing the caller to compose
 * them into full predict-update cycles without hidden state.
 *
 * All quantities are expressed in Q15.16 fixed-point format (65536 = 1.0)
 * unless otherwise noted.
 *
 * Typical usage per cycle:
 *   1. `si32_kf_predict_state_q16_f`  -> compute predicted state x^-
 *   2. `si32_kf_predict_cov_q16_f`    -> compute predicted covariance P^-
 *   3. `si32_kf_gain_q16_f`           -> compute Kalman gain K
 *   4. `si32_kf_innovation_q16_f`     -> compute measurement residual y
 *   5. `si32_kf_update_state_q16_f`   -> update state estimate x
 *   6. `si32_kf_update_cov_q16_f`     -> update covariance P
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_KALMAN_H
#define SI32_KALMAN_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup kalman Scalar Kalman Filter Primitives
 *  @brief Individual predict/update equations of the 1-D Kalman filter in Q16.
 *
 *  Designed for safety-critical sensor fusion, dead-reckoning, health
 *  monitoring, and anomaly detection in ISO 26262, DO-178C, and EN 50128
 *  environments.  All functions are free of dynamic allocation, global state,
 *  and recursion.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  @par Numerical Stability
 *  All Q16 operations truncate toward zero. Intermediate widening to
 *  si32_i64_t prevents overflow but final results lose the lower 16 bits.
 *  Repeated multiply-then-shift chains accumulate truncation error.

 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_linalg.h
 *  @see si32_signal.h
 *
 *  @par Numerical Properties
 *  - All computations use Q15.16 fixed-point (see si32_fixed.h).
 *  - Kalman gain: Computed as P/(P+R) in Q16; division overflow-checked.
 *  - Numerical stability: Covariance update uses Joseph form where possible.
 *  - Maximum error: Bounded by Q16 truncation (1 ULP per multiply step).
 *  - Monotonicity: Gain decreases monotonically as R increases (for fixed P).
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                    | Effect                       | Detection                         | Mitigation                       |
 *  |---------------------------------|------------------------------|-----------------------------------|----------------------------------|
 *  | Covariance goes negative        | Filter diverges              | Non-negativity check after update | Clamp covariance to zero minimum |
 *  | Gain overflow in Q16 multiply   | Incorrect correction applied | 64-bit intermediate product       | Return SI32_ERROR_OVERFLOW       |
 *  | NULL pointer passed             | No filter state updated      | NULL check at entry               | Return SI32_ERROR_NULL_POINTER   |
 *  | Measurement noise variance zero | Division by zero in gain     | Variance > 0 check at entry       | Return SI32_ERROR_DIVIDE_BY_ZERO |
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

/**
 * @brief Kalman predict step -- propagate the state estimate forward.
 *
 * Implements x^- = A*x + B*u where:
 *   - @p x_q16  is the previous state estimate.
 *   - @p u_q16  is the control input (set to 0 if none).
 *   - @p a_q16  is the state transition scalar (e.g. 65536 = 1.0 for a constant
 *               model, or a dt-scaled value for a velocity model).
 *   - @p b_q16  is the control-input gain (e.g. 0 if no control input).
 *
 * @param[in]  x_q16      Previous (posterior) state estimate in Q16.
 * @param[in]  u_q16      Control input in Q16.
 * @param[in]  a_q16      State transition scalar in Q16.
 * @param[in]  b_q16      Control-input scalar in Q16.
 * @param[out] result_q16 Pointer to store the predicted (prior) state in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{KF_001}
 */
si32_error_t si32_kf_predict_state_q16_f(const si32_t x_q16, const si32_t u_q16, const si32_t a_q16, const si32_t b_q16,
                                         si32_t* const result_q16);

/**
 * @brief Kalman predict step -- propagate the error covariance.
 *
 * Implements P^- = A^2*P + Q where:
 *   - @p p_q16  is the previous (posterior) error covariance.
 *   - @p a_q16  is the state transition scalar (squared in the formula).
 *   - @p q_q16  is the process noise covariance (must be >= 0).
 *
 * @param[in]  p_q16      Previous error covariance in Q16 (must be >= 0).
 * @param[in]  a_q16      State transition scalar in Q16.
 * @param[in]  q_q16      Process noise covariance in Q16 (must be >= 0).
 * @param[out] result_q16 Pointer to store the predicted covariance in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{KF_002}
 */
si32_error_t si32_kf_predict_cov_q16_f(const si32_t p_q16, const si32_t a_q16, const si32_t q_q16,
                                       si32_t* const result_q16);

/**
 * @brief Kalman gain calculation -- compute the optimal Kalman gain.
 *
 * Implements K = P^-*H / (H^2*P^- + R) where:
 *   - @p p_q16  is the predicted (prior) error covariance.
 *   - @p h_q16  is the observation model scalar (often 65536 = 1.0).
 *   - @p r_q16  is the measurement noise covariance (must be > 0).
 *
 * The result K lies in [0, 1/H] and is returned in Q16.
 *
 * @param[in]  p_q16      Predicted covariance in Q16 (must be > 0).
 * @param[in]  h_q16      Observation model scalar in Q16 (must not be 0).
 * @param[in]  r_q16      Measurement noise covariance in Q16 (must be > 0).
 * @param[out] result_q16 Pointer to store the Kalman gain in Q16.
 * @note Pre-compute S using si32_kf_innov_cov_q16_f when both K and S are needed.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{KF_003}
 */
si32_error_t si32_kf_gain_q16_f(const si32_t p_q16, const si32_t h_q16, const si32_t r_q16, si32_t* const result_q16);

/**
 * @brief Kalman measurement residual (innovation) computation.
 *
 * Implements y = z - H*x^- where:
 *   - @p z_q16  is the raw measurement.
 *   - @p x_q16  is the predicted (prior) state estimate.
 *   - @p h_q16  is the observation model scalar.
 *
 * @param[in]  z_q16      Measurement in Q16.
 * @param[in]  x_q16      Predicted state estimate in Q16.
 * @param[in]  h_q16      Observation model scalar in Q16.
 * @param[out] result_q16 Pointer to store the innovation (residual) in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{KF_004}
 */
si32_error_t si32_kf_innovation_q16_f(const si32_t z_q16, const si32_t x_q16, const si32_t h_q16,
                                      si32_t* const result_q16);

/**
 * @brief Kalman update step -- fuse measurement into state estimate.
 *
 * Implements x = x^- + K*y where:
 *   - @p x_q16      is the predicted (prior) state.
 *   - @p k_q16      is the Kalman gain.
 *   - @p innov_q16  is the innovation from si32_kf_innovation_q16_f.
 *
 * @param[in]  x_q16      Predicted state in Q16.
 * @param[in]  k_q16      Kalman gain in Q16.
 * @param[in]  innov_q16  Innovation (residual) in Q16.
 * @param[out] result_q16 Pointer to store the updated (posterior) state in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{KF_001}
 */
si32_error_t si32_kf_update_state_q16_f(const si32_t x_q16, const si32_t k_q16, const si32_t innov_q16,
                                        si32_t* const result_q16);

/**
 * @brief Kalman update step -- update the error covariance.
 *
 * Implements P = (1 - K*H)*P^- (Joseph/simplified form for scalar case) where:
 *   - @p p_q16  is the predicted (prior) covariance.
 *   - @p k_q16  is the Kalman gain.
 *   - @p h_q16  is the observation model scalar.
 *
 * @param[in]  p_q16      Predicted covariance in Q16 (must be >= 0).
 * @param[in]  k_q16      Kalman gain in Q16.
 * @param[in]  h_q16      Observation model scalar in Q16.
 * @param[out] result_q16 Pointer to store the updated (posterior) covariance in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{KF_001}
 */
si32_error_t si32_kf_update_cov_q16_f(const si32_t p_q16, const si32_t k_q16, const si32_t h_q16,
                                      si32_t* const result_q16);

/**
 * @brief Mahalanobis-distance-squared gate test for outlier rejection.
 *
 * Computes the normalized innovation squared: NIS = y^2 / S where
 * S = H^2*P^- + R is the innovation covariance.  Returns
 * SI32_TRUE if the NIS exceeds @p gate_q16, indicating a potential outlier
 * (measurement shall be rejected or flagged).
 *
 * @param[in] innov_sq_q16    Innovation squared in Q16.
 * @param[in] inno_cov_q16    Innovation covariance S in Q16 (must be > 0).
 * @param[in] gate_q16        Gate threshold in Q16 (typical: 9.0 * 65536 for 3sigma).
 * @return SI32_TRUE if the innovation exceeds the gate (outlier), SI32_FALSE otherwise.
 * @req{KF_001}
 */
SI32_ATTR_CONST si32_bool_t si32_kf_gate_test_q16_f(const si32_t innov_sq_q16, const si32_t inno_cov_q16,
                                                    const si32_t gate_q16);

/**
 * @brief Compute the innovation covariance S = H^2*P^- + R.
 *
 * This scalar is needed both for the gate test and for gain computation.
 * Pre-computing it avoids repeated work when both are needed.
 *
 * @param[in]  p_q16      Predicted covariance in Q16 (must be >= 0).
 * @param[in]  h_q16      Observation model scalar in Q16.
 * @param[in]  r_q16      Measurement noise covariance in Q16 (must be > 0).
 * @param[out] result_q16 Pointer to store the innovation covariance S in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{KF_001}
 */
si32_error_t si32_kf_innov_cov_q16_f(const si32_t p_q16, const si32_t h_q16, const si32_t r_q16,
                                     si32_t* const result_q16);

/**
 * @brief Adaptive noise covariance scaling for adaptive Kalman filtering.
 *
 * Scales a noise covariance (Q or R) up or down based on a consistency
 * metric (e.g. normalized innovation squared vs. expected value).  If
 * NIS >> 1 the covariance is increased (filter becomes more uncertain);
 * if NIS << 1 the covariance is decreased.
 *
 * Implements: cov_new = clamp(cov * nis / expected, min_cov, max_cov)
 *
 * @param[in]  cov_q16      Current covariance value in Q16 (must be > 0).
 * @param[in]  nis_q16      Normalized innovation squared in Q16.
 * @param[in]  expected_q16 Expected NIS (typically 65536 = 1.0) in Q16 (must be > 0).
 * @param[in]  min_q16      Minimum allowed covariance in Q16 (must be > 0). (not validated by the function)
 * @param[in]  max_q16      Maximum allowed covariance in Q16 (must be >= min). (not validated by the function)
 * @param[out] result_q16   Pointer to store the adapted covariance in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{KF_001}
 */
si32_error_t si32_kf_adapt_cov_q16_f(const si32_t cov_q16, const si32_t nis_q16, const si32_t expected_q16,
                                     const si32_t min_q16, const si32_t max_q16, si32_t* const result_q16);

/**
 * @brief Complementary filter step (first-order: alternative to full Kalman).
 *
 * Blends a high-frequency source (e.g. gyroscope integration) and a
 * low-frequency source (e.g. accelerometer) with a complementary weighting:
 *   out = alpha * high_rate_q16 + (65536 - alpha) * low_rate_q16
 *
 * Lighter alternative to full Kalman for attitude estimation on MCUs.
 *
 * @param[in]  high_rate_q16 High-frequency (fast) estimate in Q16.
 * @param[in]  low_rate_q16  Low-frequency (slow/absolute) estimate in Q16.
 * @param[in]  alpha_q16     High-pass weight in Q16 (0 = all slow, 65536 = all fast).
 * @param[out] result_q16    Pointer to store the blended estimate in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{KF_001}
 */
si32_error_t si32_kf_complementary_step_q16_f(const si32_t high_rate_q16, const si32_t low_rate_q16,
                                              const si32_t alpha_q16, si32_t* const result_q16);

/**
 * @brief Chi-squared innovation gate: reject an innovation that exceeds a threshold.
 *
 * For scalar Kalman filters, the gating test is:
 *   reject if innovation_squared > gate_threshold_squared
 * This function returns SI32_TRUE when the innovation should be REJECTED
 * (i.e. the measurement is classified as an outlier).
 *
 * @param[in] innov_sq_q16  Squared innovation in Q16 (innovation^2 in engineering units Q16).
 * @param[in] gate_sq_q16   Squared gate threshold in Q16 (gate^2).
 * @return SI32_TRUE if the innovation should be rejected (outlier), SI32_FALSE otherwise.
 * @req{KF_001}
 */
SI32_ATTR_CONST si32_bool_t si32_kf_outlier_reject_q16_f(const si32_t innov_sq_q16, const si32_t gate_sq_q16);

/**
 * @brief Single step of the Rauch-Tung-Striebel (RTS) backward smoother in Q16.
 *
 * Updates the smoothed state estimate for time k given the forward-pass
 * result at time k+1.  All values are Q16 fixed-point.
 *
 * Smoother gain: G_k = P_fwd_k * A^T / P_pred_{k+1}
 * Smoothed state: x_s_k = x_fwd_k + G_k * (x_next_smooth - A * x_fwd_k)
 *
 * @param[in]  x_fwd_q16    Forward-pass state estimate at time k (Q16).
 * @param[in]  p_fwd_q16    Forward-pass error covariance at time k (Q16).
 * @param[in]  x_next_q16   Smoothed state estimate at time k+1 (Q16).
 * @param[in]  p_next_q16   Smoothed covariance at time k+1 (Q16).
 * @param[in]  a_q16        State transition scalar (Q16).
 * @param[in]  gain_s_q16   Pre-computed smoother gain G_k (Q16).
 * @param[out] result_q16   Pointer to store the smoothed state at time k.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{KF_001}
 */
si32_error_t si32_kf_smoother_step_q16_f(const si32_t x_fwd_q16, const si32_t p_fwd_q16, const si32_t x_next_q16,
                                         const si32_t p_next_q16, const si32_t a_q16, const si32_t gain_s_q16,
                                         si32_t* const result_q16);

/**
 * @brief Accumulate a Normalised Innovation Squared (NIS) term for filter consistency.
 *
 * Adds the scalar NIS contribution: innovation^2 / innovation_covariance
 * to the running accumulator.  The NIS sum is used in chi-squared whiteness
 * tests over a window of N observations.
 *
 * @param[in,out] nis_sum        Running NIS accumulator (Q16).
 * @param[in]     innovation_q16 Innovation value (Q16).
 * @param[in]     innov_cov_q16  Innovation covariance (Q16, must be > 0).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *nis_sum is unchanged.
 * @req{KF_001}
 */
si32_error_t si32_kf_nis_accumulate_f(si32_t* const nis_sum, const si32_t innovation_q16, const si32_t innov_cov_q16);

/**
 * @brief Test whether the filter error covariance has converged (steady state).
 *
 * Returns SI32_TRUE when |@p p_q16 - @p p_prev_q16| <= @p tol_q16, indicating
 * the Riccati recursion has effectively converged and the steady-state Kalman
 * gain can be used directly.
 *
 * @param[in] p_q16      Current error covariance (Q16).
 * @param[in] p_prev_q16 Previous error covariance (Q16).
 * @param[in] tol_q16    Convergence tolerance (Q16, must be >= 0).
 * @return SI32_TRUE if converged, SI32_FALSE otherwise.
 * @req{KF_001}
 */
SI32_ATTR_CONST si32_bool_t si32_kf_steady_state_ok_q16_f(const si32_t p_q16, const si32_t p_prev_q16,
                                                          const si32_t tol_q16);

/**
 * @brief Compute a negative-log-likelihood proxy for a scalar Gaussian innovation.
 *
 * Returns innovation^2 / innovation_covariance (Q16).  A lower value indicates
 * a more likely measurement.  This proxy is used for sensor selection and
 * multiple-hypothesis tracking without requiring floating-point operations.
 *
 * @param[in]  innovation_q16 Innovation value (Q16).
 * @param[in]  innov_cov_q16  Innovation covariance (Q16, must be > 0).
 * @param[out] result_q16     Pointer to store the NLL proxy value (Q16).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result_q16 is unchanged.
 * @req{KF_001}
 */
si32_error_t si32_kf_nll_q16_f(const si32_t innovation_q16, const si32_t innov_cov_q16, si32_t* const result_q16);

/** @} */

#endif /* SI32_KALMAN_H */
