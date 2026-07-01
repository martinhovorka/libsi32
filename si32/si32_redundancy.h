// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_redundancy.h
 * @brief Redundancy voting, sensor cross-checking, and confidence-based fusion.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Multi-channel high-integrity sensing primitives for safety-critical
 * systems requiring hardware-fault tolerance.  This header provides
 * operations to:
 *
 *  - perform pair and triple voting (1oo2, 2oo2, 2oo3, 2oo4);
 *  - vote N channels with a bitmask of valid inputs;
 *  - detect disagreement exceeding a configurable tolerance;
 *  - fuse dual-channel measurements with confidence weighting;
 *  - cross-check sensor rates of change for plausibility;
 *  - select the median of three or five redundant values.
 *
 * All functions use tolerance-based agreement thresholds and 64-bit
 * intermediates to avoid signed-overflow undefined behavior.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_REDUNDANCY_H
#define SI32_REDUNDANCY_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup redundancy Redundancy Voting and Sensor Cross-Checking
 *  @brief Pair/triple voting, disagreement metrics, and confidence-based fusion
 *         primitives for redundant channels and high-integrity sensing.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_tmr.h
 *  @see si32_protected.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                     | Effect                           | Detection                    | Mitigation                     |
 *  |----------------------------------|----------------------------------|------------------------------|--------------------------------|
 *  | Single channel divergence        | One value out of tolerance       | 2oo3 vote excludes outlier   | Return voted median            |
 *  | Two channels diverge             | No majority agreement in 2oo3    | Agreement count < 2          | Return SI32_ERROR_DOMAIN       |
 *  | All channels identical but wrong | Undetectable common-mode failure | Not detectable by vote alone | Diversity at system level      |
 *  | NULL pointer passed              | No result written                | NULL check at entry          | Return SI32_ERROR_NULL_POINTER |
 *  | Count out of valid range         | No computation performed         | Count boundary check         | Return SI32_ERROR_OUT_OF_RANGE |
 *  | Span computation overflow        | Incorrect span returned          | 64-bit span detection        | Return SI32_ERROR_OVERFLOW     |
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
 * @brief Test whether two channels agree within a tolerance.
 *
 * Returns @c SI32_TRUE when |@p left - @p right| <= @p tolerance,
 * using a 64-bit difference to avoid signed-overflow UB.
 *
 * @param[in] left       First channel value.
 * @param[in] right      Second channel value.
 * @param[in] tolerance  Maximum allowed absolute difference.
 * @return SI32_TRUE if the pair is consistent, SI32_FALSE otherwise.
 * @req{RED_001}
 */
SI32_ATTR_CONST si32_bool_t si32_red_pair_consistent_f(const si32_t left, const si32_t right, const si32_t tolerance);

/**
 * @brief Two-out-of-two vote: accept only if both channels agree.
 *
 * Returns @c SI32_ERROR_DOMAIN when the channels disagree (|left - right|
 * exceeds @p tolerance).  On agreement the result is the overflow-safe
 * integer average of the two values.
 *
 * @param[in]  left       First channel value.
 * @param[in]  right      Second channel value.
 * @param[in]  tolerance  Maximum allowed disagreement.
 * @param[out] result     Pointer to store the voted value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_002}
 */
si32_error_t si32_red_vote_2oo2_f(const si32_t left, const si32_t right, const si32_t tolerance, si32_t* const result);

/**
 * @brief One-out-of-two vote with caller-selected preferred channel.
 *
 * Returns the value of the preferred channel unconditionally.
 * When @p preferred_index is 0 the left channel is selected;
 * any other value selects the right channel.
 *
 * @param[in]  left             First channel value.
 * @param[in]  right            Second channel value.
 * @param[in]  preferred_index  Preferred channel index (0 = left, non-zero = right).
 * @param[out] result           Pointer to store the voted value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_003}
 */
si32_error_t si32_red_vote_1oo2_f(const si32_t left, const si32_t right, const si32_t preferred_index,
                                  si32_t* const result);

/**
 * @brief Two-out-of-three majority vote with tolerance-based agreement.
 *
 * Tests pairs (a,b), (a,c), (b,c) in order.  Returns the first value of
 * the first agreeing pair (|x - y| <= tolerance).  Returns
 * @c SI32_ERROR_DOMAIN when no two channels agree.
 *
 * @param[in]  a          First channel value.
 * @param[in]  b          Second channel value.
 * @param[in]  c          Third channel value.
 * @param[in]  tolerance  Maximum allowed disagreement for agreement.
 * @param[out] result     Pointer to store the voted value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_004}
 */
si32_error_t si32_red_vote_2oo3_f(const si32_t a, const si32_t b, const si32_t c, const si32_t tolerance,
                                  si32_t* const result);

/**
 * @brief Detect the outlier index of a three-channel redundant set.
 *
 * Identifies the channel that disagrees with both others beyond
 * @p tolerance.  Returns the outlier index (0, 1, or 2) on success.
 * Returns @c SI32_ERROR_NOT_FOUND when no single outlier can be
 * identified (e.g. all three disagree or all three agree).
 *
 * @param[in]  a          First channel value.
 * @param[in]  b          Second channel value.
 * @param[in]  c          Third channel value.
 * @param[in]  tolerance  Agreement tolerance.
 * @param[out] result     Pointer to store the outlier index (0, 1, or 2).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_NOT_FOUND.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_005}
 */
si32_error_t si32_red_outlier_index3_f(const si32_t a, const si32_t b, const si32_t c, const si32_t tolerance,
                                       si32_t* const result);

/**
 * @brief Compute max(values) - min(values) across redundant channels.
 *
 * Measures the largest disagreement between redundant channel readings. A
 * large span indicates that at least one channel has deviated significantly
 * from the others.
 *
 * @param[in]  values  Channel values.
 * @param[in]  count   Number of channels.
 * @param[out] result  Pointer to store the disagreement span.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre count >= 1 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE
 *         (count < 1), or SI32_ERROR_OVERFLOW (span exceeds INT32_MAX).
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_006}
 */
si32_error_t si32_red_channel_disagreement_span_f(const si32_t* const values, const si32_t count, si32_t* const result);

/**
 * @brief Compute a confidence-weighted mean in Q16.
 *
 * Computes the weighted average sum(weights[i]*values[i]) / sum(weights[i]).
 * Returns @c SI32_ERROR_DOMAIN when the total weight is zero (no influence).
 *
 * @param[in]  values        Sample values.
 * @param[in]  weights_q16   Corresponding confidence weights in Q16.
 * @param[in]  count         Number of samples.
 * @param[out] result        Pointer to store the weighted mean.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre count >= 1 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @note If all entries of weights_q16 are zero, the total weight will be zero and SI32_ERROR_DOMAIN is returned.
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_007}
 */
si32_error_t si32_red_confidence_weighted_mean_q16_f(const si32_t* const values, const si32_t* const weights_q16,
                                                     const si32_t count, si32_t* const result);

/**
 * @brief Update a confidence score from innovation magnitude and gain.
 *
 * Computes @c confidence - (innovation * gain / 65536) and clamps the
 * result to [0, 65536].  A large innovation reduces confidence; gain
 * controls the sensitivity of the update.
 *
 * @param[in]  confidence_q16  Current confidence in Q16.
 * @param[in]  innovation_q16  Innovation / residual magnitude in Q16.
 * @param[in]  gain_q16        Update gain in Q16.
 * @param[out] result          Pointer to store the updated confidence.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_008}
 */
si32_error_t si32_red_confidence_update_q16_f(const si32_t confidence_q16, const si32_t innovation_q16,
                                              const si32_t gain_q16, si32_t* const result);

/**
 * @brief Cross-check rate-of-change consistency between two channels.
 *
 * Compares the delta of two redundant channels over consecutive samples. If
 * the deltas disagree beyond the specified tolerance the channels are
 * considered inconsistent, indicating a possible fault.
 *
 * @param[in]  left_prev   Previous left-channel value.
 * @param[in]  left_curr   Current left-channel value.
 * @param[in]  right_prev  Previous right-channel value.
 * @param[in]  right_curr  Current right-channel value.
 * @param[in]  tolerance   Maximum allowed disagreement between deltas.
 * @param[out] result      Pointer to store the consistency decision.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result is SI32_TRUE or SI32_FALSE.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_009}
 */
si32_error_t si32_red_crosscheck_rate_f(const si32_t left_prev, const si32_t left_curr, const si32_t right_prev,
                                        const si32_t right_curr, const si32_t tolerance, si32_bool_t* const result);

/**
 * @brief Fuse two Q16 sensor values with primary weighting and tolerance gating.
 *
 * Fuses two redundant sensor readings using a Q16 weight factor,
 * producing a weighted average of primary and secondary.
 *
 * @note If the sensors disagree by more than @p tolerance_q16, no fusion is
 *       performed and the primary value is returned unchanged.
 *
 * @param[in]  primary_q16          Primary sensor value in Q16.
 * @param[in]  secondary_q16        Secondary sensor value in Q16.
 * @param[in]  weight_primary_q16   Primary weight in Q16.
 * @param[in]  tolerance_q16        Maximum allowed disagreement in Q16.
 * @param[out] result_q16           Pointer to store the fused value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_010}
 */
si32_error_t si32_red_sensor_fuse_dual_q16_f(const si32_t primary_q16, const si32_t secondary_q16,
                                             const si32_t weight_primary_q16, const si32_t tolerance_q16,
                                             si32_t* const result_q16);

/**
 * @brief Fuse three sensors by taking the median value.
 *
 * Returns the middle value of the three inputs (the value that is
 * neither the minimum nor the maximum).  This is equivalent to a
 * 2-out-of-3 selection that naturally rejects a single outlier.
 *
 * @param[in]  a       First sensor value.
 * @param[in]  b       Second sensor value.
 * @param[in]  c       Third sensor value.
 * @param[out] result  Pointer to store the median-fused value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_011}
 */
si32_error_t si32_red_sensor_fuse_triple_median_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result);

/**
 * @brief 2-out-of-4 (2oo4) majority vote.
 *
 * Selects the value nearest to the median of four channels where at least
 * two channels agree within @p tolerance.  If no two channels agree, returns
 * SI32_ERROR_DOMAIN.
 *
 * @param[in]  a         First  channel value.
 * @param[in]  b         Second channel value.
 * @param[in]  c         Third  channel value.
 * @param[in]  d         Fourth channel value.
 * @param[in]  tolerance Maximum difference for two values to be in agreement.
 * @param[out] result    Pointer to store the voted value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (no pair agrees).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_012}
 */
si32_error_t si32_red_vote_2oo4_f(const si32_t a, const si32_t b, const si32_t c, const si32_t d,
                                  const si32_t tolerance, si32_t* const result);

/**
 * @brief Vote from an N-channel array with a per-channel validity mask.
 *
 * Only channels whose corresponding bit in @p valid_mask is 1 participate
 * in the vote.  Among valid channels, returns the value agreed upon by
 * the majority (agree count strictly > count / 2) within @p tolerance.
 *
 * @param[in]  values      Array of channel values (must not be NULL).
 * @param[in]  count       Total number of channels (must be >= 1, <= 32).
 * @param[in]  valid_mask  Bitmask of participating channels (bit i = channel i).
 * @param[in]  tolerance   Maximum difference for two values to agree.
 * @param[out] result      Pointer to store the voted value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre count >= 1 and count <= 32 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @note Complexity: O(count^2) in the worst case.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE
 *         (count < 1 or count > 32), or SI32_ERROR_DOMAIN (no majority among valid channels).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_013}
 */
si32_error_t si32_red_vote_masked_f(const si32_t* const values, const si32_t count, const si32_t valid_mask,
                                    const si32_t tolerance, si32_t* const result);

/**
 * @brief Compute a pairwise disagreement matrix for N channels.
 *
 * Fills an N-element bitmask array where bit j of entry [i] is 1 when
 * |values[i] - values[j]| > @p tolerance (channels i and j disagree),
 * and 0 otherwise.  The diagonal bit is always 0.
 *
 * Allows the caller to identify which pair is the outlier without
 * assuming any particular number of faults.
 *
 * @param[in]  values       Array of N channel values (must not be NULL).
 * @param[in]  count        Number of channels N (must be >= 1, N <= 32).
 * @param[in]  tolerance    Disagreement threshold.
 * @param[out] matrix       N-element bitmask array, caller-allocated (must not be NULL).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre count >= 1 and count <= 32 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @note Complexity: O(count^2).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (count < 1 or > 32).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_014}
 */
si32_error_t si32_red_disagreement_matrix_f(const si32_t* const values, const si32_t count, const si32_t tolerance,
                                            si32_t* const matrix);

/**
 * @brief Count the number of channels that agree with a reference value.
 *
 * Returns the count of channels in @p values for which
 * |values[i] - reference| <= @p tolerance.  Useful for determining
 * whether a specific voted result has sufficient support.
 *
 * @param[in]  reference  Reference value to compare against.
 * @param[in]  values     Array of channel values (must not be NULL).
 * @param[in]  count      Number of channels (must be >= 1).
 * @param[in]  tolerance  Maximum difference to be considered agreement.
 * @param[out] result     Pointer to store the agreement count.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre count >= 1 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @note Complexity: O(count).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (count < 1).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RED_015}
 */
si32_error_t si32_red_agreement_count_f(const si32_t reference, const si32_t* const values, const si32_t count,
                                        const si32_t tolerance, si32_t* const result);

/** @} */

#endif /* SI32_REDUNDANCY_H */
