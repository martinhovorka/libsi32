// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_stats.c
 * @brief Implementation of si32_stats.h -- statistics (si32_sta_* API).
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_stats.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_I32_MAX ((si32_t)2147483647)
#define SI32_I32_MIN (((si32_t)0 - (si32_t)2147483647) - (si32_t)1)
#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)
#define SI32_Q16_ONE ((si32_t)65536)

/* Internal: integer square-root (floor) using 64-bit arithmetic */

/** @endcond */

SI32_ATTR_CONST static si32_t sta_isqrt(const si32_i64_t n)
{
    si32_i64_t x = (si32_i64_t)0;
    si32_i64_t y = (si32_i64_t)0;

    if(n <= (si32_i64_t)0)
    {
        return (si32_t)0;
    }

    x = n;
    y = (x + 1) / (si32_i64_t)2;

    while(y < x)
    {
        x = y;
        y = (x + (n / x)) / (si32_i64_t)2;
    }

    return (si32_t)x;
}

/* ------------------------------------------------------------------------- * Array statistics *
 * ---------------------------------------------------------------------- */

si32_error_t si32_sta_sum_array_f(const si32_t* const values, const si32_t count, si32_t* const result)
{
    si32_i64_t sum = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    sum = (si32_i64_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        sum += (si32_i64_t)values[i];
    }

    if((sum > SI32_I64_BOUND_MAX) || (sum < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)sum;
    return SI32_SUCCESS;
}

si32_error_t si32_sta_mean_array_f(const si32_t* const values, const si32_t count, si32_t* const result)
{
    si32_i64_t sum = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    sum = (si32_i64_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        sum += (si32_i64_t)values[i];
    }

    *result = (si32_t)(sum / (si32_i64_t)count);
    return SI32_SUCCESS;
}

si32_error_t si32_sta_minmax_array_f(const si32_t* const values, const si32_t count, si32_t* const minimum,
                                     si32_t* const maximum)
{
    si32_t mn = (si32_t)0;
    si32_t mx = (si32_t)0;
    si32_t i = (si32_t)0;

    if((values == SI32_NULL_PTR) || (minimum == SI32_NULL_PTR) || (maximum == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    mn = values[0];
    mx = values[0];

    for(i = (si32_t)1; i < count; i++)
    {
        if(values[i] < mn)
        {
            mn = values[i];
        }

        if(values[i] > mx)
        {
            mx = values[i];
        }
    }

    *minimum = mn;
    *maximum = mx;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Welford online variance (Q16) *
 * ---------------------------------------------------------------------- */

si32_error_t si32_sta_welford_init_q16_f(si32_welford_q16_t* const state)
{
    if(state == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    state->count = (si32_t)0;
    state->mean_q16 = (si32_t)0;
    state->m2_q16 = (si32_t)0;
    return SI32_SUCCESS;
}

si32_error_t si32_sta_welford_update_q16_f(si32_welford_q16_t* const state, const si32_t sample)
{
    si32_i64_t delta = (si32_i64_t)0;
    si32_i64_t delta2 = (si32_i64_t)0;
    si32_i64_t sample_q16 = (si32_i64_t)0;

    if(state == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(state->count == (si32_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    state->count += (si32_t)1;

    sample_q16 = (si32_i64_t)sample * (si32_i64_t)SI32_Q16_ONE;
    delta = sample_q16 - (si32_i64_t)state->mean_q16;

    state->mean_q16 = (si32_t)((si32_i64_t)state->mean_q16 + (delta / (si32_i64_t)state->count));

    delta2 = sample_q16 - (si32_i64_t)state->mean_q16;

    {
        si32_i64_t m2 = (si32_i64_t)state->m2_q16 + ((delta * delta2) / (si32_i64_t)SI32_Q16_ONE);

        state->m2_q16 = (si32_t)((m2 > SI32_I64_BOUND_MAX) ? SI32_I32_MAX : m2);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_sta_welford_variance_q16_f(const si32_welford_q16_t state, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(state.count < (si32_t)2)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (si32_t)((si32_i64_t)state.m2_q16 / (si32_i64_t)(state.count - 1));
    return SI32_SUCCESS;
}

si32_error_t si32_sta_stddev_q16_f(const si32_welford_q16_t state, si32_t* const result)
{
    si32_t var = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(state.count < (si32_t)2)
    {
        return SI32_ERROR_DOMAIN;
    }

    (void)si32_sta_welford_variance_q16_f(state, &var);

    *result = sta_isqrt((si32_i64_t)var * (si32_i64_t)SI32_Q16_ONE);
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Order statistics on sorted arrays *
 * ---------------------------------------------------------------------- */

si32_error_t si32_sta_median_sorted_f(const si32_t* const values, const si32_t count, si32_t* const result)
{
    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if((count % (si32_t)2) == (si32_t)1)
    {
        *result = values[count / (si32_t)2];
    }

    else
    {
        si32_i64_t mid =
            ((si32_i64_t)values[(count / (si32_t)2) - (si32_t)1] + (si32_i64_t)values[count / (si32_t)2]) / 2;
        *result = (si32_t)mid;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_sta_percentile_sorted_q16_f(const si32_t* const values, const si32_t count,
                                              const si32_t percentile_q16, si32_t* const result)
{
    si32_i64_t idx_q16 = (si32_i64_t)0;
    si32_i64_t lo_idx = (si32_i64_t)0;
    si32_i64_t hi_idx = (si32_i64_t)0;
    si32_i64_t frac = (si32_i64_t)0;

    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if(count == (si32_t)1)
    {
        *result = values[0];
        return SI32_SUCCESS;
    }

    /* percentile_q16 is in [0, 65536]; map to [0, count-1] */
    idx_q16 = (si32_i64_t)percentile_q16 * ((si32_i64_t)count - (si32_i64_t)1);
    lo_idx = idx_q16 / (si32_i64_t)SI32_Q16_ONE;
    frac = idx_q16 % (si32_i64_t)SI32_Q16_ONE;
    hi_idx = lo_idx + 1;

    if(hi_idx >= (si32_i64_t)count)
    {
        hi_idx = (si32_i64_t)count - 1;
    }

    *result = (si32_t)(values[lo_idx]
                       + (si32_t)((frac * (si32_i64_t)(values[hi_idx] - values[lo_idx])) / (si32_i64_t)SI32_Q16_ONE));

    return SI32_SUCCESS;
}

si32_error_t si32_sta_trimmed_mean_sorted_f(const si32_t* const values, const si32_t count, const si32_t trim_each_side,
                                            si32_t* const result)
{
    si32_i64_t sum = (si32_i64_t)0;
    si32_t used = (si32_t)0;
    si32_t i = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    used = count - ((si32_t)2 * trim_each_side);

    if(used <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    sum = (si32_i64_t)0;
    for(i = trim_each_side; i < (count - trim_each_side); i++)
    {
        sum += (si32_i64_t)values[i];
    }

    *result = (si32_t)(sum / (si32_i64_t)used);
    return SI32_SUCCESS;
}

si32_error_t si32_sta_mad_sorted_f(const si32_t* const values, const si32_t count, si32_t* const result)
{
    si32_t med = (si32_t)0;
    si32_i64_t deviations[32] = {0}; /* static buffer -- 32 max for zero-alloc */
    si32_t i = (si32_t)0;
    si32_t n = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((count <= (si32_t)0) || (count > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    (void)si32_sta_median_sorted_f(values, count, &med);

    for(i = (si32_t)0; i < count; i++)
    {
        si32_i64_t d = (si32_i64_t)values[i] - (si32_i64_t)med;
        deviations[i] = (d < (si32_i64_t)0) ? -d : d;
    }

    /* Insertion sort the absolute deviations */
    for(i = (si32_t)1; i < count; i++)
    {
        si32_i64_t key = deviations[i];
        n = i - (si32_t)1;
        while(n >= (si32_t)0)
        {
            if(deviations[n] <= key)
            {
                break;
            }

            deviations[n + 1] = deviations[n];
            n--;
        }

        deviations[n + 1] = key;
    }

    /* Median of sorted deviations */
    if((count % (si32_t)2) == (si32_t)1)
    {
        *result = (si32_t)deviations[count / (si32_t)2];
    }

    else
    {
        *result = (si32_t)((deviations[(count / (si32_t)2) - (si32_t)1] + deviations[count / (si32_t)2]) / 2);
    }

    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Quartiles and IQR *
 * ---------------------------------------------------------------------- */

si32_error_t si32_sta_quartile_sorted_f(const si32_t* const values, const si32_t count, const si32_t quartile_index,
                                        si32_t* const result)
{
    si32_t pct_q16 = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((count <= (si32_t)0) || (quartile_index < (si32_t)1) || (quartile_index > (si32_t)3))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    /* Q1 = 25th pct = 16384/65536, Q2 = 50th = 32768, Q3 = 75th = 49152 */
    pct_q16 = (si32_t)(quartile_index * (si32_t)16384);

    return si32_sta_percentile_sorted_q16_f(values, count, pct_q16, result);
}

si32_error_t si32_sta_iqr_sorted_f(const si32_t* const values, const si32_t count, si32_t* const result)
{
    si32_t q1 = (si32_t)0;
    si32_t q3 = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    (void)si32_sta_quartile_sorted_f(values, count, (si32_t)1, &q1);
    (void)si32_sta_quartile_sorted_f(values, count, (si32_t)3, &q3);

    *result = q3 - q1;
    return SI32_SUCCESS;
}

si32_error_t si32_sta_percentile_rank_sorted_f(const si32_t* const values, const si32_t count, const si32_t value,
                                               si32_t* const result_q16)
{
    si32_t i = (si32_t)0;
    si32_t below = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    below = (si32_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        if(values[i] < value)
        {
            below++;
        }
    }

    *result_q16 = (si32_t)((si32_i64_t)below * (si32_i64_t)SI32_Q16_ONE / (si32_i64_t)count);
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Histogram *
 * ---------------------------------------------------------------------- */

si32_error_t si32_sta_histogram_cdf_step_f(const si32_t cumulative, const si32_t bin_count, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(bin_count == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)((si32_i64_t)cumulative * (si32_i64_t)SI32_Q16_ONE / (si32_i64_t)bin_count);
    return SI32_SUCCESS;
}

si32_error_t si32_sta_histogram_bucket_f(const si32_t value, const si32_t min_val, const si32_t bucket_width,
                                         const si32_t bucket_count, si32_t* const result)
{
    si32_t idx = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((bucket_width <= (si32_t)0) || (bucket_count <= (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    if(value < min_val)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    idx = (si32_t)(((si32_i64_t)value - (si32_i64_t)min_val) / (si32_i64_t)bucket_width);

    if(idx >= bucket_count)
    {
        idx = bucket_count - (si32_t)1;
    }

    *result = idx;
    return SI32_SUCCESS;
}

si32_error_t si32_sta_mode_from_histogram_f(const si32_t* const hist, const si32_t bin_count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t mode_idx = (si32_t)0;
    si32_t mode_val = (si32_t)0;

    if((hist == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(bin_count <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    mode_idx = (si32_t)0;
    mode_val = hist[0];

    for(i = (si32_t)1; i < bin_count; i++)
    {
        if(hist[i] > mode_val)
        {
            mode_val = hist[i];
            mode_idx = i;
        }
    }

    *result = mode_idx;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Covariance and correlation (Q16) *
 * ---------------------------------------------------------------------- */

si32_error_t si32_sta_covariance_q16_f(const si32_t* const x_values, const si32_t* const y_values, const si32_t count,
                                       si32_t* const result)
{
    si32_i64_t sum_x = (si32_i64_t)0;
    si32_i64_t sum_y = (si32_i64_t)0;
    si32_i64_t sum_xy = (si32_i64_t)0;
    si32_i64_t mean_x = (si32_i64_t)0;
    si32_i64_t mean_y = (si32_i64_t)0;
    si32_i64_t cov = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if((x_values == SI32_NULL_PTR) || (y_values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    sum_x = (si32_i64_t)0;
    sum_y = (si32_i64_t)0;
    sum_xy = (si32_i64_t)0;

    for(i = (si32_t)0; i < count; i++)
    {
        sum_x += (si32_i64_t)x_values[i];
        sum_y += (si32_i64_t)y_values[i];
        sum_xy += (si32_i64_t)x_values[i] * (si32_i64_t)y_values[i];
    }

    mean_x = sum_x / (si32_i64_t)count;
    mean_y = sum_y / (si32_i64_t)count;

    cov = (sum_xy - (((si32_i64_t)count * mean_x) * mean_y)) / ((si32_i64_t)count - (si32_i64_t)1);

    cov *= (si32_i64_t)SI32_Q16_ONE;

    if((cov > SI32_I64_BOUND_MAX) || (cov < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)cov;
    return SI32_SUCCESS;
}

si32_error_t si32_sta_correlation_q16_f(const si32_t* const x_values, const si32_t* const y_values, const si32_t count,
                                        si32_t* const result)
{
    si32_i64_t sum_x = (si32_i64_t)0;
    si32_i64_t sum_y = (si32_i64_t)0;
    si32_i64_t sum_xy = (si32_i64_t)0;
    si32_i64_t sum_x2 = (si32_i64_t)0;
    si32_i64_t sum_y2 = (si32_i64_t)0;
    si32_i64_t n = (si32_i64_t)0;
    si32_i64_t numer = (si32_i64_t)0;
    si32_i64_t denom_sq = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if((x_values == SI32_NULL_PTR) || (y_values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    n = (si32_i64_t)count;
    sum_x = (si32_i64_t)0;
    sum_y = (si32_i64_t)0;
    sum_xy = (si32_i64_t)0;
    sum_x2 = (si32_i64_t)0;
    sum_y2 = (si32_i64_t)0;

    for(i = (si32_t)0; i < count; i++)
    {
        si32_i64_t xi = (si32_i64_t)x_values[i];
        si32_i64_t yi = (si32_i64_t)y_values[i];
        sum_x += xi;
        sum_y += yi;
        sum_xy += xi * yi;
        sum_x2 += xi * xi;
        sum_y2 += yi * yi;
    }

    numer = ((n * sum_xy) - (sum_x * sum_y));
    denom_sq = (((n * sum_x2) - (sum_x * sum_x)) * ((n * sum_y2) - (sum_y * sum_y)));

    if(denom_sq <= (si32_i64_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    {
        si32_i64_t denom = sta_isqrt(denom_sq);
        si32_i64_t r = (si32_i64_t)0;

        r = numer * (si32_i64_t)SI32_Q16_ONE / denom;

        *result = (si32_t)r;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_sta_linear_regression_q16_f(const si32_t* const x_values, const si32_t* const y_values,
                                              const si32_t count, si32_t* const slope_q16, si32_t* const intercept_q16)
{
    si32_i64_t sum_x = (si32_i64_t)0;
    si32_i64_t sum_y = (si32_i64_t)0;
    si32_i64_t sum_xy = (si32_i64_t)0;
    si32_i64_t sum_x2 = (si32_i64_t)0;
    si32_i64_t n = (si32_i64_t)0;
    si32_i64_t denom = (si32_i64_t)0;
    si32_i64_t slope = (si32_i64_t)0;
    si32_i64_t intercept = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if((x_values == SI32_NULL_PTR) || (y_values == SI32_NULL_PTR) || (slope_q16 == SI32_NULL_PTR)
       || (intercept_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    n = (si32_i64_t)count;
    sum_x = (si32_i64_t)0;
    sum_y = (si32_i64_t)0;
    sum_xy = (si32_i64_t)0;
    sum_x2 = (si32_i64_t)0;

    for(i = (si32_t)0; i < count; i++)
    {
        si32_i64_t xi = (si32_i64_t)x_values[i];
        si32_i64_t yi = (si32_i64_t)y_values[i];
        sum_x += xi;
        sum_y += yi;
        sum_xy += xi * yi;
        sum_x2 += xi * xi;
    }

    denom = ((n * sum_x2) - (sum_x * sum_x));

    if(denom == (si32_i64_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    slope = (((n * sum_xy) - (sum_x * sum_y)) * (si32_i64_t)SI32_Q16_ONE) / denom;
    intercept = (sum_y - ((slope / (si32_i64_t)SI32_Q16_ONE) * sum_x)) * (si32_i64_t)SI32_Q16_ONE / n;

    if((slope > SI32_I64_BOUND_MAX) || (slope < SI32_I64_BOUND_MIN) || (intercept > SI32_I64_BOUND_MAX)
       || (intercept < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *slope_q16 = (si32_t)slope;
    *intercept_q16 = (si32_t)intercept;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Z-score *
 * ---------------------------------------------------------------------- */

si32_error_t si32_sta_zscore_q16_f(const si32_t value, const si32_t mean, const si32_t stddev_q16,
                                   si32_t* const result_q16)
{
    si32_i64_t diff = (si32_i64_t)0;
    si32_i64_t z = (si32_i64_t)0;

    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(stddev_q16 == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    diff = (si32_i64_t)value - (si32_i64_t)mean;
    z = diff * (si32_i64_t)SI32_Q16_ONE / (si32_i64_t)stddev_q16;

    if((z > SI32_I64_BOUND_MAX) || (z < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result_q16 = (si32_t)z;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Exponentially weighted statistics (Q16) *
 * ---------------------------------------------------------------------- */

si32_error_t si32_sta_ewma_step_q16_f(const si32_t state_q16, const si32_t sample_q16, const si32_t alpha_q16,
                                      si32_t* const result_q16)
{
    si32_i64_t one_minus_alpha = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;

    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    one_minus_alpha = (si32_i64_t)SI32_Q16_ONE - (si32_i64_t)alpha_q16;

    r = (((si32_i64_t)alpha_q16 * (si32_i64_t)sample_q16) + (one_minus_alpha * (si32_i64_t)state_q16))
        / (si32_i64_t)SI32_Q16_ONE;

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        r = (r > (si32_i64_t)0) ? SI32_I64_BOUND_MAX : SI32_I64_BOUND_MIN;
    }

    *result_q16 = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_sta_ewvar_step_q16_f(const si32_t mean_q16, const si32_t var_q16, const si32_t sample_q16,
                                       const si32_t alpha_q16, si32_t* const new_mean_q16, si32_t* const new_var_q16)
{
    si32_i64_t diff = (si32_i64_t)0;
    si32_i64_t incr = (si32_i64_t)0;
    si32_i64_t new_mean = (si32_i64_t)0;
    si32_i64_t new_var = (si32_i64_t)0;

    if((new_mean_q16 == SI32_NULL_PTR) || (new_var_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    diff = (si32_i64_t)sample_q16 - (si32_i64_t)mean_q16;
    incr = (si32_i64_t)alpha_q16 * diff / (si32_i64_t)SI32_Q16_ONE;
    new_mean = (si32_i64_t)mean_q16 + incr;

    new_var = ((si32_i64_t)SI32_Q16_ONE - (si32_i64_t)alpha_q16)
              * ((si32_i64_t)var_q16
                 + ((((si32_i64_t)alpha_q16 * diff * diff) / (si32_i64_t)SI32_Q16_ONE) / (si32_i64_t)SI32_Q16_ONE))
              / (si32_i64_t)SI32_Q16_ONE;

    if(new_mean > SI32_I64_BOUND_MAX)
    {
        *new_mean_q16 = SI32_I32_MAX;
    }
    else if(new_mean < SI32_I64_BOUND_MIN)
    {
        *new_mean_q16 = SI32_I32_MIN;
    }
    else
    {
        *new_mean_q16 = (si32_t)new_mean;
    }

    *new_var_q16 = (new_var > SI32_I64_BOUND_MAX) ? SI32_I32_MAX : (si32_t)new_var;

    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Change detection *
 * ---------------------------------------------------------------------- */

si32_error_t si32_sta_cusum_step_f(const si32_t acc, const si32_t sample, const si32_t target, const si32_t slack,
                                   si32_t* const result)
{
    si32_i64_t next = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(slack < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    next = (si32_i64_t)acc + ((si32_i64_t)sample - (si32_i64_t)target) - (si32_i64_t)slack;

    if(next < (si32_i64_t)0)
    {
        next = (si32_i64_t)0;
    }

    if(next > SI32_I64_BOUND_MAX)
    {
        next = SI32_I64_BOUND_MAX;
    }

    *result = (si32_t)next;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_sta_threshold_crossed_f(const si32_t prev, const si32_t curr, const si32_t threshold)
{
    /* Rising: prev < threshold <= curr */
    if((prev < threshold) && (curr >= threshold))
    {
        return SI32_TRUE;
    }

    /* Falling: prev >= threshold > curr */
    if((prev >= threshold) && (curr < threshold))
    {
        return SI32_TRUE;
    }

    return SI32_FALSE;
}
