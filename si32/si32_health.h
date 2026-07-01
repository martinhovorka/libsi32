// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_health.h
 * @brief System health aggregation, SIL level tracking, and degradation monitoring.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Mission-critical systems must continuously estimate their own health and
 * decide how to respond to partial failures: continue at full capability,
 * degrade gracefully, or shut down safely.  This header provides the
 * integer arithmetic needed to:
 *
 *  - compute a composite health score from multiple channel scores;
 *  - map a health score to an effective SIL / ASIL level;
 *  - detect rising, falling, or stable health trends;
 *  - derive a "minimum health" across N independent channels;
 *  - determine whether a channel is sufficiently healthy to remain online;
 *  - apply confidence-weighted health fusion from redundant monitors.
 *
 * Health scores are expressed in permille (0-1000):
 *   0   = completely degraded / failed
 *   1000 = fully healthy
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_HEALTH_H
#define SI32_HEALTH_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup health System Health Aggregation and SIL Tracking
 *  @brief Composite health scoring, SIL mapping, trend detection, and
 *         channel online/offline decisions for safety-critical systems.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_fault.h
 *  @see si32_diag.h
 *  @see si32_bist.h  Built-in self-test patterns: RAM march, CRC flash check, and register verify.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                    | Effect                      | Detection                       | Mitigation                     |
 *  |---------------------------------|-----------------------------|---------------------------------|--------------------------------|
 *  | Health metric saturated         | Loss of trending visibility | Saturation detection at max/min | Reset or wider accumulator     |
 *  | Stale health data               | Decisions on outdated info  | Timestamp freshness check       | Age-of-information gating      |
 *  | NULL pointer passed             | No metric update            | NULL check at entry             | Return SI32_ERROR_NULL_POINTER |
 *  | Counter overflow in accumulator | Incorrect aggregate         | Checked arithmetic internally   | Return SI32_ERROR_OVERFLOW     |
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
 * @brief Compute the minimum health score across N channels.
 *
 * The overall system health cannot exceed that of its weakest channel.
 * Returns the minimum value from @p scores.
 *
 * @param[in]  scores  Array of channel health scores in permille (must not be NULL).
 * @param[in]  count   Number of channels (must be >= 1).
 * @param[out] result  Pointer to store the minimum channel score.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (count < 1).
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{HLT_001}
 */
si32_error_t si32_hlt_min_score_f(const si32_t* const scores, const si32_t count, si32_t* const result);

/**
 * @brief Compute a confidence-weighted composite health score.
 *
 * Computes the weighted mean of @p scores using @p weights (sum of weights
 * must be > 0).  Weights and scores are plain integers; the result is scaled
 * back to permille.  Uses si32_i64_t widening for the weighted sum to avoid overflow.
 *
 * @param[in]  scores   Array of channel health scores in permille (must not be NULL).
 * @param[in]  weights  Array of non-negative integer weights (must not be NULL).
 * @param[in]  count    Number of channels (must be >= 1).
 * @param[out] result   Pointer to store the weighted composite score in permille.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE (count < 1),
 *         or SI32_ERROR_DOMAIN (any weight is negative, or all weights are zero).
 * @note Complexity: O(count).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{HLT_002}
 */
si32_error_t si32_hlt_weighted_score_f(const si32_t* const scores, const si32_t* const weights, const si32_t count,
                                       si32_t* const result);

/**
 * @brief Map a health score to an effective SIL/ASIL level.
 *
 * Returns the highest safety integrity level that can be maintained at the
 * given health score using the caller-supplied mapping table.  The table is
 * an array of @p count thresholds in ascending order; level i is returned
 * when score >= thresholds[i].
 *
 * Example (IEC 61508 SIL 1-4):
 *   thresholds = {200, 400, 700, 900}  -> score 800 returns level 3 (SIL 3).
 *
 * @pre thresholds array is sorted in ascending order (not validated by the
 *      function).
 *
 * @param[in]  score       Health score in permille (0-1000).
 * @param[in]  thresholds  Ascending threshold array (must not be NULL; must have count entries).
 * @param[in]  count       Number of levels (must be >= 1).
 * @param[out] result      Pointer to store the effective level (0 = none, count = max).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (count < 1).
 * @note Complexity: O(count).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{HLT_003}
 */
si32_error_t si32_hlt_sil_level_f(const si32_t score, const si32_t* const thresholds, const si32_t count,
                                  si32_t* const result);

/**
 * @brief Detect the health trend over a short window.
 *
 * Compares the current score against the previous score with a dead-band
 * to filter noise.  Returns:
 *   +1  score is rising  (curr > prev + dead_band)
 *    0  score is stable  (|curr - prev| <= dead_band)
 *   -1  score is falling (curr < prev - dead_band)
 *
 * @param[in]  prev      Health score at the previous assessment.
 * @param[in]  curr      Health score at the current assessment.
 * @param[in]  dead_band Hysteresis: changes <= dead_band are treated as stable
 *                       (must be >= 0).
 * @param[out] result    Pointer to store -1, 0, or +1.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (dead_band < 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{HLT_004}
 */
si32_error_t si32_hlt_trend_f(const si32_t prev, const si32_t curr, const si32_t dead_band, si32_t* const result);

/**
 * @brief Determine whether a channel is sufficiently healthy to remain online.
 *
 * Returns SI32_TRUE if score >= online_threshold.
 * Returns SI32_FALSE if score < offline_threshold.
 * Holds the current state (@p online) unchanged in the hysteresis band
 * [offline_threshold, online_threshold).
 *
 * @param[in]  score               Current channel health score in permille.
 * @param[in]  online              Current online/offline state.
 * @param[in]  online_threshold    Score at or above which the channel goes online
 *                                 (must be >= offline_threshold).
 * @param[in]  offline_threshold   Score below which the channel goes offline.
 * @param[out] result              Pointer to store the new online state.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (online_threshold < offline_threshold).
 * @post On success, *result == SI32_TRUE or *result == SI32_FALSE.
 * @post On any error return, *result is unchanged.
 * @req{HLT_001}
 */
si32_error_t si32_hlt_channel_online_step_f(const si32_t score, const si32_bool_t online, const si32_t online_threshold,
                                            const si32_t offline_threshold, si32_bool_t* const result);

/**
 * @brief Step an exponential health decay toward a target score.
 *
 * Models health recovering (or degrading) toward a @p target each tick via
 * an exponential filter:
 *   new_score = prev + (target - prev) * alpha_q16 / 65536
 *
 * Useful for gradual fault recovery or accumulated degradation modelling.
 *
 * @note Output is clamped to [0, 1000] after the exponential step.
 *
 * @param[in]  prev_score  Previous health score in permille.
 * @param[in]  target      Target health score in permille (0-1000).
 * @param[in]  alpha_q16   Step fraction per tick in Q16 (0 = no change, 65536 = instant).
 * @param[out] result      Pointer to store the updated health score in permille.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (alpha_q16 outside [0, 65536]).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{HLT_001}
 */
si32_error_t si32_hlt_decay_step_f(const si32_t prev_score, const si32_t target, const si32_t alpha_q16,
                                   si32_t* const result);

/**
 * @brief Apply a penalty to a health score and clamp to [0, 1000].
 *
 * Subtracts @p penalty from @p score, clamped to 0 at the lower end.
 * Used when a diagnostic event degrades the channel health.
 *
 * @param[in]  score    Current health score in permille.
 * @param[in]  penalty  Penalty to subtract (must be >= 0).
 * @param[out] result   Pointer to store the penalized score.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (penalty < 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{HLT_001}
 */
si32_error_t si32_hlt_penalize_f(const si32_t score, const si32_t penalty, si32_t* const result);

/**
 * @brief Apply a recovery credit to a health score and clamp to [0, 1000].
 *
 * Adds @p credit to @p score, clamped to 1000 at the upper end.
 *
 * @param[in]  score   Current health score in permille.
 * @param[in]  credit  Credit to add (must be >= 0).
 * @param[out] result  Pointer to store the credited score.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (credit < 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{HLT_001}
 */
si32_error_t si32_hlt_credit_f(const si32_t score, const si32_t credit, si32_t* const result);

/**
 * @brief Test whether all channels meet a minimum health requirement.
 *
 * Returns SI32_TRUE if every element of @p scores is >= @p minimum.
 * Used as a pre-flight / readiness gate.
 *
 * @param[in] scores   Array of channel health scores in permille (must not be NULL).
 * @param[in] count    Number of channels (must be >= 1).
 * @param[in] minimum  Minimum required score per channel.
 * @return SI32_TRUE if all channels are healthy, SI32_FALSE otherwise.
 * @note Complexity: O(n) where n is the input count/size.
 * @req{HLT_001}
 */
SI32_ATTR_PURE si32_bool_t si32_hlt_all_above_f(const si32_t* const scores, const si32_t count, const si32_t minimum);

/**
 * @brief Count how many channels are below a health threshold.
 *
 * @param[in]  scores     Array of channel health scores in permille (must not be NULL).
 * @param[in]  count      Number of channels (must be >= 1).
 * @param[in]  threshold  Score below which a channel is considered degraded.
 * @param[out] result     Pointer to store the number of degraded channels.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (count < 1).
 * @note Complexity: O(count).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{HLT_001}
 */
si32_error_t si32_hlt_degraded_count_f(const si32_t* const scores, const si32_t count, const si32_t threshold,
                                       si32_t* const result);

/**
 * @brief Test whether all channel health scores fall below a threshold.
 *
 * Returns SI32_TRUE only when every element of @p scores is strictly less
 * than @p threshold.  A "all below" condition typically indicates a
 * system-wide degradation requiring a safe-state transition.
 *
 * @param[in] scores     Array of health scores (count elements, must not be NULL).
 * @param[in] count      Number of elements (must be > 0).
 * @param[in] threshold  Score value below which a channel is considered degraded.
 * @return SI32_TRUE if all scores < threshold, SI32_FALSE otherwise.
 *         Returns SI32_FALSE when scores is NULL or count <= 0 (defensive).
 * @note Complexity: O(count).
 * @req{HLT_001}
 */
SI32_ATTR_PURE si32_bool_t si32_hlt_all_below_f(const si32_t* const scores, const si32_t count, const si32_t threshold);

/**
 * @brief Gate health recovery: require both a minimum score and a minimum quiet time.
 *
 * A recovery shall only be granted when:
 *   1. @p score >= @p recovery_threshold, AND
 *   2. @p quiet_ticks >= @p min_quiet
 *
 * Sets @p *result to SI32_TRUE when both conditions are met, SI32_FALSE otherwise.
 *
 * @param[in]  score               Current health score.
 * @param[in]  recovery_threshold  Minimum score to allow recovery.
 * @param[in]  quiet_ticks         Ticks elapsed since last fault event.
 * @param[in]  min_quiet           Minimum required quiet interval (must be >= 0).
 * @param[out] result              Pointer to store SI32_TRUE/SI32_FALSE decision.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (min_quiet < 0).
 * @post On success, *result is SI32_TRUE or SI32_FALSE.
 * @post On any error return, *result is unchanged.
 * @req{HLT_001}
 */
si32_error_t si32_hlt_recovery_gate_f(const si32_t score, const si32_t recovery_threshold, const si32_t quiet_ticks,
                                      const si32_t min_quiet, si32_bool_t* const result);

/**
 * @brief Apply a permanent floor penalty that clamps the score ceiling.
 *
 * After a severe fault, the maximum attainable score can be permanently
 * reduced.  This function computes result = min(score, SI32_HEALTH_MAX - floor_penalty),
 * ensuring the score can never recover to full after serious degradation.
 *
 * @param[in]  score         Current health score.
 * @param[in]  floor_penalty Non-negative penalty applied to the score ceiling.
 * @param[out] result        Pointer to store the floor-penalised score.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (floor_penalty < 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{HLT_001}
 */
si32_error_t si32_hlt_score_floor_f(const si32_t score, const si32_t floor_penalty, si32_t* const result);

/**
 * @brief Accumulate audit failures and trip when a threshold is reached.
 *
 * Increments @p *fail_count when @p event is SI32_TRUE; resets to zero
 * when SI32_FALSE.  Sets @p *tripped to SI32_TRUE when the count reaches
 * @p threshold, indicating persistent audit failures.
 *
 * @note fail_count saturates at SI32_INT32_MAX to prevent signed overflow.
 *
 * @param[in,out] fail_count Running count of consecutive audit failures.
 * @param[in]     event      SI32_TRUE if an audit failure occurred this tick.
 * @param[in]     threshold  Consecutive failures required to trip (must be > 0).
 * @param[out]    tripped    Set to SI32_TRUE when fail_count reaches threshold.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (threshold <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *fail_count and *tripped are unchanged.
 * @req{HLT_001}
 */
si32_error_t si32_hlt_audit_fail_step_f(si32_t* const fail_count, const si32_bool_t event, const si32_t threshold,
                                        si32_bool_t* const tripped);

/**
 * @brief Compute a bitmask of components whose health score is below a threshold.
 *
 * Sets bit i of the returned mask when scores[i] < threshold.  A set bit
 * indicates a component that shall be isolated or have its outputs inhibited.
 * At most 32 components are supported (count must be 1..32).
 *
 * @param[in] health_scores Array of health scores (count elements, must not be NULL).
 * @param[in] count         Number of components (1..32).
 * @param[in] threshold     Score threshold; components below this are flagged.
 * @return Bitmask of degraded components.  Returns 0 when scores is NULL or count
 *         is out of range (defensive).
 * @req{HLT_001}
 */
SI32_ATTR_PURE si32_t si32_hlt_component_isolate_mask_f(const si32_t* const health_scores, const si32_t count,
                                                        const si32_t threshold);

/** @} */

#endif /* SI32_HEALTH_H */
