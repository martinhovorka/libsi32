// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_stats.h
 * @brief Integer statistics: min/max, mean, variance (Welford), median, and histogram.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Incremental integer statistics for real-time data monitoring and
 * quality assessment.  This header provides operations to:
 *
 *  - compute min, max, and arithmetic mean of sample sets;
 *  - maintain running variance via Welford's online algorithm;
 *  - extract median from pre-sorted arrays;
 *  - accumulate histogram bins for a given value;
 *  - update running min, max, and mean statistics incrementally;
 *  - approximate integer standard deviation;
 *  - extract percentiles from sorted data;
 *  - detect statistical outliers via threshold comparison;
 *  - accumulate covariance and correlation estimates.
 *
 * All statistics are maintained via caller-owned accumulators (sum,
 * count, M2) updated one sample at a time.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_STATS_H
#define SI32_STATS_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup stats Statistics and Data Reduction
 *  @brief Batch and streaming statistics for integer data.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_math.h
 *  @see si32_algorithm.h
 *  @see si32_ml.h  Integer machine-learning primitives: activation functions, quantisation, and dot product.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                          | Effect                       | Detection                              | Mitigation                       |
 *  |---------------------------------------|------------------------------|----------------------------------------|----------------------------------|
 *  | Variance accumulator overflow         | Incorrect standard deviation | 64-bit intermediate for sum-of-squares | Return SI32_ERROR_OVERFLOW       |
 *  | Division by zero in mean (count == 0) | Undefined average            | Count > 0 check before divide          | Return SI32_ERROR_DIVIDE_BY_ZERO |
 *  | NULL pointer passed                   | No statistic computed        | NULL check at entry                    | Return SI32_ERROR_NULL_POINTER   |
 *  | Welford update numeric instability    | Variance goes negative       | Non-negativity clamp                   | Clamp to zero if negative        |
 *  | Count or index out of range           | Invalid statistical result   | Range guard before computation         | Return SI32_ERROR_OUT_OF_RANGE   |
 *  | Domain violation (bucket, variance)   | Operation rejected           | Domain guard at entry                  | Return SI32_ERROR_DOMAIN         |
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

/** @brief Welford online variance accumulator state (Q16 fixed-point). */
typedef struct
{
    si32_t count;    /**< Number of samples accumulated. */
    si32_t mean_q16; /**< Running mean in Q16. */
    si32_t m2_q16;   /**< Sum of squared deviations in Q16. */
} si32_welford_q16_t;

/**
 * @brief Compute the sum of an integer array.
 *
 * Accumulates array values into a 64-bit sum. Returns SI32_ERROR_OVERFLOW
 * if the accumulated sum exceeds 32-bit range.
 *
 * @param[in]  values Array of values.
 * @param[in]  count  Number of elements.
 * @param[out] result Pointer to store the sum.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE, or SI32_ERROR_OVERFLOW.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_001}
 */
si32_error_t si32_sta_sum_array_f(const si32_t* const values, const si32_t count, si32_t* const result);

/**
 * @brief Compute the integer mean (truncated) of an array.
 *
 * Accumulates all values into a 64-bit sum, then divides by count.
 * The quotient is truncated toward zero.
 *
 * @param[in]  values Array of values.
 * @param[in]  count  Number of elements (must be > 0).
 * @param[out] result Pointer to store the mean.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_002}
 */
si32_error_t si32_sta_mean_array_f(const si32_t* const values, const si32_t count, si32_t* const result);

/**
 * @brief Find the minimum and maximum values in an array.
 *
 * Single-pass scan comparing each element against the running min/max.
 *
 * @param[in]  values  Array of values.
 * @param[in]  count   Number of elements (must be > 0).
 * @param[out] minimum Pointer to store the minimum value.
 * @param[out] maximum Pointer to store the maximum value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_003}
 */
si32_error_t si32_sta_minmax_array_f(const si32_t* const values, const si32_t count, si32_t* const minimum,
                                     si32_t* const maximum);

/**
 * @brief Initialize a Welford variance accumulator.
 *
 * Sets count, mean_q16, and m2_q16 to zero.
 *
 * @param[out] state Pointer to the accumulator state to initialize.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_004}
 */
si32_error_t si32_sta_welford_init_q16_f(si32_welford_q16_t* const state);

/**
 * @brief Add a sample to the Welford variance accumulator.
 *
 * Increments count, computes the delta before and after the mean update,
 * and accumulates M2 in Q16 fixed-point. Saturates count at INT32_MAX.
 *
 * @param[in,out] state  Pointer to the accumulator state.
 * @param[in]     sample New integer sample value.
 * @warning Silently clamps M2 to INT32_MAX when overflow is detected.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_005}
 */
si32_error_t si32_sta_welford_update_q16_f(si32_welford_q16_t* const state, const si32_t sample);

/**
 * @brief Retrieve the current variance estimate from a Welford accumulator (Q16).
 *
 * Retrieves the current variance estimate from a Welford accumulator
 * by computing the running sum of squares divided by (count - 1) in Q16.
 *
 * @param[in]  state  Accumulator state.
 * @param[out] result Pointer to store the variance in Q16 format.
 * @note Uses Bessel's correction (divides M2 by count - 1).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (count < 2).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_006}
 */
si32_error_t si32_sta_welford_variance_q16_f(const si32_welford_q16_t state, si32_t* const result);

/**
 * @brief Compute the standard deviation from a Welford accumulator (Q16).
 *
 * Computes the integer-approximated standard deviation of a Welford
 * accumulator using the square root of variance in Q16.
 *
 * @param[in]  state  Accumulator state.
 * @param[out] result Pointer to store the standard deviation in Q16 format.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (count < 2).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_007}
 */
si32_error_t si32_sta_stddev_q16_f(const si32_welford_q16_t state, si32_t* const result);

/**
 * @brief Compute the median of a pre-sorted array.
 *
 * For odd count, returns the middle element. For even count, averages the
 * two middle elements via 64-bit widening (truncated toward zero).
 *
 * @param[in]  values Sorted array of values.
 * @param[in]  count  Number of elements (must be > 0).
 * @param[out] result Pointer to store the median (average of two middle values if even count).
 * @pre values must be sorted in ascending order.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_008}
 */
si32_error_t si32_sta_median_sorted_f(const si32_t* const values, const si32_t count, si32_t* const result);

/**
 * @brief Compute a percentile from a pre-sorted array (Q16 percentile).
 *
 * Returns the value at the given Q16 percentile from a pre-sorted array
 * using linear interpolation.
 *
 * @param[in]  values         Sorted array of values.
 * @param[in]  count          Number of elements (must be > 0).
 * @param[in]  percentile_q16 Percentile in Q16 (0 = 0%, 65536 = 100%).
 * @param[out] result         Pointer to store the interpolated percentile value.
 * @pre values must be sorted in ascending order.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_009}
 */
si32_error_t si32_sta_percentile_sorted_q16_f(const si32_t* const values, const si32_t count,
                                              const si32_t percentile_q16, si32_t* const result);

/**
 * @brief Compute the trimmed mean of a pre-sorted array.
 *
 * Excludes trim_each_side elements from each end, then computes the
 * mean of the remaining elements using 64-bit accumulation.
 *
 * @param[in]  values          Sorted array of values.
 * @param[in]  count           Number of elements.
 * @param[in]  trim_each_side  Number of elements to exclude from each end.
 * @param[out] result          Pointer to store the trimmed mean.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_010}
 */
si32_error_t si32_sta_trimmed_mean_sorted_f(const si32_t* const values, const si32_t count, const si32_t trim_each_side,
                                            si32_t* const result);

/**
 * @brief Compute the median absolute deviation (MAD) of a pre-sorted array.
 *
 * Computes the median, calculates absolute deviations from it, sorts
 * the deviations via insertion sort, and returns their median.
 *
 * @param[in]  values Sorted array of values.
 * @param[in]  count  Number of elements (must be > 0).
 * @param[out] result Pointer to store the MAD value.
 * @warning Limited to 32 elements (internal fixed-size buffer).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_011}
 */
si32_error_t si32_sta_mad_sorted_f(const si32_t* const values, const si32_t count, si32_t* const result);

/**
 * @brief Compute one CDF step for histogram equalization.
 *
 * Computes cumulative * 65536 / bin_count in Q16 fixed-point.
 *
 * @param[in]  cumulative Running cumulative count.
 * @param[in]  bin_count  Total number of bins.
 * @param[out] result     Pointer to store the normalized CDF value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_012}
 */
si32_error_t si32_sta_histogram_cdf_step_f(const si32_t cumulative, const si32_t bin_count, si32_t* const result);

/**
 * @brief Compute covariance of two paired series in Q16.
 *
 * Computes (sum_xy - n * mean_x * mean_y) / (n - 1) scaled by Q16
 * using 64-bit intermediates.
 *
 * @param[in]  x_values  First sample array.
 * @param[in]  y_values  Second sample array.
 * @param[in]  count     Number of paired samples.
 * @param[out] result    Pointer to store covariance in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_OVERFLOW.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_013}
 */
si32_error_t si32_sta_covariance_q16_f(const si32_t* const x_values, const si32_t* const y_values, const si32_t count,
                                       si32_t* const result);

/**
 * @brief Compute Pearson correlation coefficient in Q16.
 *
 * Computes the Pearson r using sum-of-products formulas with 64-bit
 * intermediates. The denominator is computed via integer square root.
 *
 * @param[in]  x_values  First sample array.
 * @param[in]  y_values  Second sample array.
 * @param[in]  count     Number of paired samples.
 * @param[out] result    Pointer to store correlation in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_DIVIDE_BY_ZERO.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_014}
 */
si32_error_t si32_sta_correlation_q16_f(const si32_t* const x_values, const si32_t* const y_values, const si32_t count,
                                        si32_t* const result);

/**
 * @brief Compute linear-regression slope and intercept in Q16.
 *
 * Ordinary least-squares fit: slope = (n*Sxy - Sx*Sy) / (n*Sxx - Sx^2)
 * scaled to Q16; intercept = (Sy - slope/Q16 * Sx) * Q16 / n.
 *
 * @param[in]  x_values        Independent-variable samples.
 * @param[in]  y_values        Dependent-variable samples.
 * @param[in]  count           Number of paired samples.
 * @param[out] slope_q16       Pointer to store slope in Q16.
 * @param[out] intercept_q16   Pointer to store intercept in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_DIVIDE_BY_ZERO, or SI32_ERROR_OVERFLOW.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_015}
 */
si32_error_t si32_sta_linear_regression_q16_f(const si32_t* const x_values, const si32_t* const y_values,
                                              const si32_t count, si32_t* const slope_q16, si32_t* const intercept_q16);

/**
 * @brief Compute interquartile range from sorted data.
 *
 * Computes Q1 and Q3 via si32_sta_quartile_sorted_f and returns
 * Q3 - Q1.
 *
 * @param[in]  values  Sorted sample array.
 * @param[in]  count   Number of samples.
 * @param[out] result  Pointer to store Q3 - Q1.
 * @pre values must be sorted.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_016}
 */
si32_error_t si32_sta_iqr_sorted_f(const si32_t* const values, const si32_t count, si32_t* const result);

/**
 * @brief Compute a requested quartile from sorted data.
 *
 * Maps quartile_index (1, 2, or 3) to Q16 percentiles (16384, 32768,
 * 49152) and delegates to si32_sta_percentile_sorted_q16_f.
 *
 * @param[in]  values           Sorted sample array.
 * @param[in]  count            Number of samples.
 * @param[in]  quartile_index   Quartile selector (1, 2, or 3).
 * @param[out] result           Pointer to store the quartile value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_017}
 */
si32_error_t si32_sta_quartile_sorted_f(const si32_t* const values, const si32_t count, const si32_t quartile_index,
                                        si32_t* const result);

/**
 * @brief Compute percentile rank of a value within sorted data in Q16.
 *
 * Counts the number of elements strictly less than the query value and
 * returns (count_below * 65536) / count.
 *
 * @param[in]  values       Sorted sample array.
 * @param[in]  count        Number of samples.
 * @param[in]  value        Query value.
 * @param[out] result_q16   Pointer to store percentile rank in Q16.
 * @pre values must be sorted.
 * @note Uses strict < comparison: tied values at the query are not counted.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_018}
 */
si32_error_t si32_sta_percentile_rank_sorted_f(const si32_t* const values, const si32_t count, const si32_t value,
                                               si32_t* const result_q16);

/**
 * @brief Compute z-score in Q16 from mean and standard deviation.
 *
 * Computes the z-score of a value given the mean and standard
 * deviation: z = (value - mean) * 65536 / stddev.
 *
 * @param[in]  value        Sample value.
 * @param[in]  mean         Mean value.
 * @param[in]  stddev_q16   Standard deviation in Q16.
 * @param[out] result_q16   Pointer to store z-score in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_019}
 */
si32_error_t si32_sta_zscore_q16_f(const si32_t value, const si32_t mean, const si32_t stddev_q16,
                                   si32_t* const result_q16);

/**
 * @brief Exponentially weighted moving average update step in Q16.
 *
 * Computes new_state = (1 - alpha) * state + alpha * sample in Q16
 * fixed-point, using 64-bit intermediates to prevent overflow.
 *
 * @param[in]  state_q16    Previous EWMA state.
 * @param[in]  sample_q16   New sample in Q16.
 * @param[in]  alpha_q16    Weighting factor in Q16.
 * @param[out] result_q16   Pointer to store updated EWMA state.
 * @warning Silently saturates result to 32-bit bounds on overflow.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_020}
 */
si32_error_t si32_sta_ewma_step_q16_f(const si32_t state_q16, const si32_t sample_q16, const si32_t alpha_q16,
                                      si32_t* const result_q16);

/**
 * @brief Exponentially weighted mean/variance update step in Q16.
 *
 * Updates both the exponentially weighted mean and variance with a new
 * sample: new_mean = (1-alpha)*mean + alpha*sample;
 * new_var = (1-alpha)*(var + alpha*(sample-mean)^2).
 *
 * @param[in]  mean_q16       Previous EW mean in Q16.
 * @param[in]  var_q16        Previous EW variance in Q16.
 * @param[in]  sample_q16     New sample in Q16.
 * @param[in]  alpha_q16      Weighting factor in Q16.
 * @param[out] new_mean_q16   Pointer to store updated mean.
 * @param[out] new_var_q16    Pointer to store updated variance.
 * @warning Silently saturates mean and variance to 32-bit bounds on
 *          overflow.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_021}
 */
si32_error_t si32_sta_ewvar_step_q16_f(const si32_t mean_q16, const si32_t var_q16, const si32_t sample_q16,
                                       const si32_t alpha_q16, si32_t* const new_mean_q16, si32_t* const new_var_q16);

/**
 * @brief Find the modal bin index from a histogram.
 *
 * Linear scan to find the bin with the highest count. On ties, the
 * first (lowest-index) bin wins.
 *
 * @param[in]  hist       Histogram bin counts.
 * @param[in]  bin_count  Number of bins.
 * @param[out] result     Pointer to store the modal index.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_022}
 */
si32_error_t si32_sta_mode_from_histogram_f(const si32_t* const hist, const si32_t bin_count, si32_t* const result);

/**
 * @brief CUSUM (Cumulative Sum) change-detection step.
 *
 * Advances the one-sided upper CUSUM accumulator by one sample:
 *   acc = max(0, acc + (sample - target) - slack)
 *
 * A rising @p acc indicates a sustained positive shift above the target
 * plus slack.  The caller compares @p result against a decision threshold
 * to declare a detected change.
 *
 * @param[in]  acc       Current CUSUM accumulator (must be >= 0).
 * @param[in]  sample    New observed sample.
 * @param[in]  target    Expected (in-control) mean value.
 * @param[in]  slack     Allowable deviation before accumulation begins (must be >= 0).
 * @param[out] result    Pointer to store the updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (slack < 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_023}
 */
si32_error_t si32_sta_cusum_step_f(const si32_t acc, const si32_t sample, const si32_t target, const si32_t slack,
                                   si32_t* const result);

/**
 * @brief Detect a level crossing (rising or falling through a threshold).
 *
 * Returns SI32_TRUE if the sample sequence crosses @p threshold between
 * the previous and current values.  Detects both rising (prev < threshold
 * <= curr) and falling (prev >= threshold > curr) crossings.
 *
 * @param[in] prev      Sample at the previous time step.
 * @param[in] curr      Sample at the current time step.
 * @param[in] threshold Threshold level.
 * @return SI32_TRUE if a crossing occurred this step; SI32_FALSE if no crossing occurred.
 * @req{STA_024}
 */
SI32_ATTR_CONST si32_bool_t si32_sta_threshold_crossed_f(const si32_t prev, const si32_t curr, const si32_t threshold);

/**
 * @brief Map a value to a histogram bucket index.
 *
 * Computes bucket = (value - @p min_val) / @p bucket_width, clamped to
 * [0, @p bucket_count - 1].  Values below @p min_val map to bucket 0;
 * values beyond the last bucket map to @p bucket_count - 1.
 *
 * @param[in]  value        Input value to classify.
 * @param[in]  min_val      Value corresponding to the start of bucket 0.
 * @param[in]  bucket_width Width of each bucket (must be > 0).
 * @param[in]  bucket_count Number of histogram buckets (must be > 0).
 * @param[out] result       Pointer to store the bucket index in [0, bucket_count - 1].
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (bucket_width <= 0 or bucket_count <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STA_025}
 */
si32_error_t si32_sta_histogram_bucket_f(const si32_t value, const si32_t min_val, const si32_t bucket_width,
                                         const si32_t bucket_count, si32_t* const result);

/** @} */

#endif /* SI32_STATS_H */
