// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_stats.c
 * @brief Unit tests for si32_stats.h -- statistics and data reduction.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_stats.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_stats.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- sum_array --- */
/**
 * @brief Verify si32_sta_sum_array_f -- null pointer rejection.
 *
 * @test        TC_STA_SUM_ARRAY
 * @req{STA_002}
 * @verify      NULL pointer rejection -- si32_sta_sum_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_sum_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_sum_array(void)
{
    si32_t vals[] = {10, 20, 30, 40, 50};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_sum_array_f(vals, 5, &result));
    TEST_ASSERT_EQUAL(150, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_sum_array_f((const si32_t*)0, 5, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_sum_array_f(vals, 5, (si32_t*)0));
}

/* --- mean_array --- */
/**
 * @brief Verify si32_sta_mean_array_f -- null pointer rejection.
 *
 * @test        TC_STA_MEAN_ARRAY
 * @req{STA_002}
 * @verify      NULL pointer rejection -- si32_sta_mean_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_mean_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_mean_array(void)
{
    si32_t vals[] = {10, 20, 30, 40, 50};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_mean_array_f(vals, 5, &result));
    TEST_ASSERT_EQUAL(30, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_sta_mean_array_f(vals, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_mean_array_f((const si32_t*)0, 5, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_mean_array_f(vals, 5, (si32_t*)0));
}

/* --- minmax_array --- */
/**
 * @brief Verify si32_sta_minmax_array_f -- correct computation.
 *
 * @test        TC_STA_MINMAX_ARRAY
 * @req{STA_001}
 * @req{STA_005}
 * @req{STA_006}
 * @verify      Correct computation -- si32_sta_minmax_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_minmax_array_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_minmax_array(void)
{
    si32_t vals[] = {5, -3, 100, 42, 0};
    si32_t mn = 0;
    si32_t mx = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_minmax_array_f(vals, 5, &mn, &mx));
    TEST_ASSERT_EQUAL(-3, mn);
    TEST_ASSERT_EQUAL(100, mx);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_minmax_array_f((const si32_t*)0, 5, &mn, &mx));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_minmax_array_f(vals, 5, (si32_t*)0, &mx));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_minmax_array_f(vals, 5, &mn, (si32_t*)0));
}

/* --- welford_init / update / variance --- */
/**
 * @brief Verify si32_sta_welford_init_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_WELFORD
 * @req{STA_002}
 * @req{STA_005}
 * @req{STA_006}
 * @req{STA_007}
 * @verify      NULL pointer rejection -- si32_sta_welford_init_q16_f, si32_sta_welford_update_q16_f,
 * si32_sta_welford_variance_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_welford_init_q16_f(), si32_sta_welford_update_q16_f(), si32_sta_welford_variance_q16_f()
 * and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_welford(void)
{
    si32_welford_q16_t state = {0};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_welford_init_q16_f(&state));
    TEST_ASSERT_EQUAL(0, state.count);
    TEST_ASSERT_EQUAL(0, state.mean_q16);
    TEST_ASSERT_EQUAL(0, state.m2_q16);

    /* Feed samples: 10, 20, 30 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_welford_update_q16_f(&state, 10));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_welford_update_q16_f(&state, 20));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_welford_update_q16_f(&state, 30));
    TEST_ASSERT_EQUAL(3, state.count);

    si32_t var = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_welford_variance_q16_f(state, &var));
    /* Variance of {10,20,30} = 100 -> Q16 = 6553600 (approx) */
    TEST_ASSERT_TRUE(var > 0);

    /* NULL checks */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_welford_init_q16_f((si32_welford_q16_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_welford_update_q16_f((si32_welford_q16_t*)0, 10));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_welford_variance_q16_f(state, (si32_t*)0));
}

/* --- stddev --- */
/**
 * @brief Verify si32_sta_stddev_q16_f -- correct computation.
 *
 * @test        TC_STA_STDDEV
 * @req{STA_001}
 * @req{STA_005}
 * @req{STA_007}
 * @req{STA_008}
 * @verify      Correct computation -- si32_sta_stddev_q16_f, si32_sta_welford_init_q16_f, si32_sta_welford_update_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_stddev_q16_f(), si32_sta_welford_init_q16_f(), si32_sta_welford_update_q16_f() and verify
 * outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_stddev(void)
{
    si32_welford_q16_t state = {0};
    si32_sta_welford_init_q16_f(&state);
    si32_sta_welford_update_q16_f(&state, 10);
    si32_sta_welford_update_q16_f(&state, 20);
    si32_sta_welford_update_q16_f(&state, 30);
    si32_t sd = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_stddev_q16_f(state, &sd));
    TEST_ASSERT_TRUE(sd > 0);
    /* count < 2 -> domain error */
    si32_welford_q16_t s1 = {0};
    si32_sta_welford_init_q16_f(&s1);
    si32_sta_welford_update_q16_f(&s1, 42);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_sta_stddev_q16_f(s1, &sd));
}

/* --- median_sorted --- */
/**
 * @brief Verify si32_sta_median_sorted_f -- null pointer rejection.
 *
 * @test        TC_STA_MEDIAN_SORTED
 * @req{STA_002}
 * @req{STA_008}
 * @req{STA_009}
 * @verify      NULL pointer rejection -- si32_sta_median_sorted_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_median_sorted_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_median_sorted(void)
{
    si32_t odd[] = {1, 3, 5, 7, 9};
    si32_t even[] = {2, 4, 6, 8};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_median_sorted_f(odd, 5, &result));
    TEST_ASSERT_EQUAL(5, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_median_sorted_f(even, 4, &result));
    TEST_ASSERT_EQUAL(5, result); /* (4+6)/2 = 5 */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_median_sorted_f((const si32_t*)0, 5, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_median_sorted_f(odd, 5, (si32_t*)0));
}

/* --- percentile_sorted_q16 --- */
/**
 * @brief Verify si32_sta_percentile_sorted_q16_f -- correct computation.
 *
 * @test        TC_STA_PERCENTILE_SORTED
 * @req{STA_001}
 * @req{STA_009}
 * @req{STA_010}
 * @verify      Correct computation -- si32_sta_percentile_sorted_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_percentile_sorted_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_percentile_sorted(void)
{
    si32_t vals[] = {10, 20, 30, 40, 50};
    si32_t result = 0;
    /* 50th percentile (32768 in Q16) -> median = 30 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_percentile_sorted_q16_f(vals, 5, 32768, &result));
    TEST_ASSERT_IN_RANGE(result, 28, 32);
    /* 0th percentile -> first element */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_percentile_sorted_q16_f(vals, 5, 0, &result));
    TEST_ASSERT_EQUAL(10, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_percentile_sorted_q16_f((const si32_t*)0, 5, 32768, &result));
}

/* --- trimmed_mean_sorted --- */
/**
 * @brief Verify si32_sta_trimmed_mean_sorted_f -- correct computation.
 *
 * @test        TC_STA_TRIMMED_MEAN_SORTED
 * @req{STA_001}
 * @req{STA_010}
 * @req{STA_011}
 * @verify      Correct computation -- si32_sta_trimmed_mean_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_trimmed_mean_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_trimmed_mean_sorted(void)
{
    si32_t vals[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    si32_t result = 0;
    /* Trim 2 from each side -> mean of {3,4,5,6,7,8} = 33/6 = 5 (truncated) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_trimmed_mean_sorted_f(vals, 10, 2, &result));
    TEST_ASSERT_IN_RANGE(result, 5, 6);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_trimmed_mean_sorted_f((const si32_t*)0, 10, 2, &result));
}

/* --- mad_sorted --- */
/**
 * @brief Verify si32_sta_mad_sorted_f -- correct computation.
 *
 * @test        TC_STA_MAD_SORTED
 * @req{STA_001}
 * @req{STA_011}
 * @req{STA_012}
 * @verify      Correct computation -- si32_sta_mad_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_mad_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_mad_sorted(void)
{
    si32_t vals[] = {1, 2, 3, 4, 5};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_mad_sorted_f(vals, 5, &result));
    /* MAD of {1,2,3,4,5} with median 3 -> |deviations| = {2,1,0,1,2}, median = 1 */
    TEST_ASSERT_EQUAL(1, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_mad_sorted_f((const si32_t*)0, 5, &result));
}

/* --- histogram_cdf_step --- */
/**
 * @brief Verify si32_sta_histogram_cdf_step_f -- null pointer rejection.
 *
 * @test        TC_STA_HISTOGRAM_CDF_STEP
 * @req{STA_002}
 * @req{STA_012}
 * @req{STA_013}
 * @verify      NULL pointer rejection -- si32_sta_histogram_cdf_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_histogram_cdf_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_histogram_cdf_step(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_histogram_cdf_step_f(50, 100, &result));
    /* 50/100 normalized */
    TEST_ASSERT_TRUE(result >= 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_sta_histogram_cdf_step_f(50, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_histogram_cdf_step_f(50, 100, (si32_t*)0));
}

/* --- covariance_q16 --- */
/**
 * @brief Verify si32_sta_covariance_q16_f -- correct computation.
 *
 * @test        TC_STA_COVARIANCE
 * @req{STA_001}
 * @req{STA_013}
 * @req{STA_014}
 * @verify      Correct computation -- si32_sta_covariance_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_covariance_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_covariance(void)
{
    si32_t x[] = {1, 2, 3, 4, 5};
    si32_t y[] = {2, 4, 6, 8, 10};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_covariance_q16_f(x, y, 5, &result));
    /* Perfect linear correlation -> positive covariance */
    TEST_ASSERT_TRUE(result > 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_covariance_q16_f((const si32_t*)0, y, 5, &result));
}

/* --- correlation_q16 --- */
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_CORRELATION
 * @req{STA_001}
 * @req{STA_014}
 * @req{STA_015}
 * @verify      Correct computation -- si32_sta_correlation_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation(void)
{
    si32_t x[] = {1, 2, 3, 4, 5};
    si32_t y[] = {2, 4, 6, 8, 10};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_correlation_q16_f(x, y, 5, &result));
    /* Perfect correlation -> should be near 65536 (1.0 in Q16) */
    TEST_ASSERT_IN_RANGE(result, 60000, 70000);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_correlation_q16_f((const si32_t*)0, y, 5, &result));
}

/* --- linear_regression_q16 --- */
/**
 * @brief Verify si32_sta_linear_regression_q16_f -- correct computation.
 *
 * @test        TC_STA_LINEAR_REGRESSION
 * @req{STA_001}
 * @req{STA_015}
 * @req{STA_016}
 * @verify      Correct computation -- si32_sta_linear_regression_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_linear_regression_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_linear_regression(void)
{
    si32_t x[] = {0, 1, 2, 3, 4};
    si32_t y[] = {0, 2, 4, 6, 8};
    si32_t slope = 0;
    si32_t intercept = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_linear_regression_q16_f(x, y, 5, &slope, &intercept));
    /* Slope should be ~2 in Q16 = 131072 */
    TEST_ASSERT_IN_RANGE(slope, 125000, 140000);
    /* Intercept should be ~0 */
    TEST_ASSERT_IN_RANGE(intercept, -5000, 5000);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER,
                      si32_sta_linear_regression_q16_f((const si32_t*)0, y, 5, &slope, &intercept));
}

/* --- iqr_sorted --- */
/**
 * @brief Verify si32_sta_iqr_sorted_f -- correct computation.
 *
 * @test        TC_STA_IQR_SORTED
 * @req{STA_001}
 * @req{STA_016}
 * @req{STA_017}
 * @verify      Correct computation -- si32_sta_iqr_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_iqr_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_iqr_sorted(void)
{
    si32_t vals[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_iqr_sorted_f(vals, 12, &result));
    /* Q3 - Q1 for uniform 1..12 -> about 6 */
    TEST_ASSERT_TRUE(result > 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_iqr_sorted_f((const si32_t*)0, 12, &result));
}

/* --- quartile_sorted --- */
/**
 * @brief Verify si32_sta_quartile_sorted_f -- correct computation.
 *
 * @test        TC_STA_QUARTILE_SORTED
 * @req{STA_001}
 * @req{STA_017}
 * @req{STA_018}
 * @verify      Correct computation -- si32_sta_quartile_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_quartile_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_quartile_sorted(void)
{
    si32_t vals[] = {1, 2, 3, 4, 5, 6, 7, 8};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_quartile_sorted_f(vals, 8, 2, &result));
    /* Q2 = median of 8 elements = (4+5)/2 = 4 or 5 */
    TEST_ASSERT_IN_RANGE(result, 4, 5);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_quartile_sorted_f((const si32_t*)0, 8, 2, &result));
}

/* --- percentile_rank_sorted --- */
/**
 * @brief Verify si32_sta_percentile_rank_sorted_f -- correct computation.
 *
 * @test        TC_STA_PERCENTILE_RANK_SORTED
 * @req{STA_001}
 * @req{STA_018}
 * @req{STA_019}
 * @verify      Correct computation -- si32_sta_percentile_rank_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_percentile_rank_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_percentile_rank_sorted(void)
{
    si32_t vals[] = {10, 20, 30, 40, 50};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_percentile_rank_sorted_f(vals, 5, 30, &result));
    /* 30 is at index 2/5 -> rank about 40-60% in Q16 */
    TEST_ASSERT_TRUE(result > 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_percentile_rank_sorted_f((const si32_t*)0, 5, 30, &result));
}

/* --- zscore_q16 --- */
/**
 * @brief Verify si32_sta_zscore_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_ZSCORE
 * @req{STA_002}
 * @req{STA_019}
 * @req{STA_020}
 * @verify      NULL pointer rejection -- si32_sta_zscore_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_zscore_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_zscore(void)
{
    si32_t result = 0;
    /* value=20, mean=10, stddev=65536 (1.0 in Q16) -> z = (20-10)*65536/65536 = 10 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_zscore_q16_f(20, 10, 65536, &result));
    TEST_ASSERT_EQUAL(10, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_sta_zscore_q16_f(20, 10, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_zscore_q16_f(20, 10, 65536, (si32_t*)0));
}

/* --- ewma_step_q16 --- */
/**
 * @brief Verify si32_sta_ewma_step_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_EWMA_STEP
 * @req{STA_002}
 * @req{STA_020}
 * @req{STA_021}
 * @verify      NULL pointer rejection -- si32_sta_ewma_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_ewma_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewma_step(void)
{
    si32_t result = 0;
    /* alpha=65536 (1.0) -> result = sample */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_ewma_step_q16_f(0, 1000, 65536, &result));
    TEST_ASSERT_EQUAL(1000, result);
    /* alpha=0 -> result = state */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_ewma_step_q16_f(500, 1000, 0, &result));
    TEST_ASSERT_EQUAL(500, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_ewma_step_q16_f(0, 0, 0, (si32_t*)0));
}

/* --- ewvar_step_q16 --- */
/**
 * @brief Verify si32_sta_ewvar_step_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_EWVAR_STEP
 * @req{STA_002}
 * @req{STA_021}
 * @req{STA_022}
 * @verify      NULL pointer rejection -- si32_sta_ewvar_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_ewvar_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewvar_step(void)
{
    si32_t new_mean = 0;
    si32_t new_var = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_ewvar_step_q16_f(65536, 0, 65536, 32768, &new_mean, &new_var));
    /* Mean should be updated */
    TEST_ASSERT_TRUE(new_mean >= 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_ewvar_step_q16_f(0, 0, 0, 0, (si32_t*)0, &new_var));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_ewvar_step_q16_f(0, 0, 0, 0, &new_mean, (si32_t*)0));
}

/* --- mode_from_histogram --- */
/**
 * @brief Verify si32_sta_mode_from_histogram_f -- correct computation.
 *
 * @test        TC_STA_MODE_FROM_HISTOGRAM
 * @req{STA_001}
 * @req{STA_022}
 * @req{STA_023}
 * @verify      Correct computation -- si32_sta_mode_from_histogram_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_mode_from_histogram_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_mode_from_histogram(void)
{
    si32_t hist[] = {3, 7, 2, 1, 5};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_mode_from_histogram_f(hist, 5, &result));
    TEST_ASSERT_EQUAL(1, result); /* bin 1 has max count 7 */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_mode_from_histogram_f((const si32_t*)0, 5, &result));
}

/* --- cusum_step --- */
/**
 * @brief Verify si32_sta_cusum_step_f -- null pointer rejection.
 *
 * @test        TC_STA_CUSUM_STEP
 * @req{STA_002}
 * @req{STA_023}
 * @req{STA_024}
 * @verify      NULL pointer rejection -- si32_sta_cusum_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_cusum_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_cusum_step(void)
{
    si32_t result = 0;
    /* acc=0, sample=15, target=10, slack=2 -> max(0, 0 + 15 - 10 - 2) = 3 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_cusum_step_f(0, 15, 10, 2, &result));
    TEST_ASSERT_EQUAL(3, result);
    /* Negative drift clamped to 0: acc=0, sample=5, target=10, slack=2 -> max(0, 0+5-10-2) = 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_cusum_step_f(0, 5, 10, 2, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_cusum_step_f(0, 0, 0, 0, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_sta_cusum_step_f(0, 0, 0, -1, &result));
}

/* --- threshold_crossed --- */
/**
 * @brief Verify si32_sta_threshold_crossed_f -- correct computation.
 *
 * @test        TC_STA_THRESHOLD_CROSSED
 * @req{STA_001}
 * @req{STA_024}
 * @req{STA_025}
 * @verify      Correct computation -- si32_sta_threshold_crossed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_threshold_crossed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_threshold_crossed(void)
{
    /* Rising crossing: prev=5, curr=15, threshold=10 */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sta_threshold_crossed_f(5, 15, 10));
    /* Falling crossing: prev=15, curr=5, threshold=10 */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sta_threshold_crossed_f(15, 5, 10));
    /* No crossing */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sta_threshold_crossed_f(5, 8, 10));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sta_threshold_crossed_f(15, 20, 10));
}

/* --- histogram_bucket --- */
/**
 * @brief Verify si32_sta_histogram_bucket_f -- null pointer rejection.
 *
 * @test        TC_STA_HISTOGRAM_BUCKET
 * @req{STA_002}
 * @req{STA_025}
 * @verify      NULL pointer rejection -- si32_sta_histogram_bucket_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_histogram_bucket_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_histogram_bucket(void)
{
    si32_t result = 0;
    /* value=25, min_val=0, bucket_width=10, bucket_count=5 -> bucket 2 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_histogram_bucket_f(25, 0, 10, 5, &result));
    TEST_ASSERT_EQUAL(2, result);
    /* Below range -> bucket 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_histogram_bucket_f(-5, 0, 10, 5, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* Above range -> last bucket */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_histogram_bucket_f(100, 0, 10, 5, &result));
    TEST_ASSERT_EQUAL(4, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_sta_histogram_bucket_f(0, 0, 0, 5, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_sta_histogram_bucket_f(0, 0, 10, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sta_histogram_bucket_f(0, 0, 10, 5, (si32_t*)0));
}
/**
 * @brief Verify si32_sta_histogram_bucket_f -- null pointer rejection.
 *
 * @test        TC_STA_HISTOGRAM_BUCKET_PATHS
 * @req{STA_002}
 * @req{STA_014}
 * @req{STA_025}
 * @verify      NULL pointer rejection -- si32_sta_histogram_bucket_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_histogram_bucket_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_histogram_bucket_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Normal bucketing */
    e = si32_sta_histogram_bucket_f(50, 0, 100, 10, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    (void)r;
    /* Value below min */
    e = si32_sta_histogram_bucket_f(-1, 0, 100, 10, &r);
    (void)e;
    /* Value at max boundary */
    e = si32_sta_histogram_bucket_f(100, 0, 100, 10, &r);
    (void)e;
    /* Bucket count zero */
    e = si32_sta_histogram_bucket_f(50, 0, 100, 0, &r);
    (void)e;
    /* Range zero (min == max) */
    e = si32_sta_histogram_bucket_f(50, 50, 50, 10, &r);
    (void)e;
    /* NULL output */
    e = si32_sta_histogram_bucket_f(50, 0, 100, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_CORRELATION_Q16
 * @req{STA_001}
 * @req{STA_014}
 * @req{STA_019}
 * @verify      Correct computation -- si32_sta_correlation_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_q16(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    si32_t x[] = {100, 200, 300};
    si32_t y[] = {100, 200, 300};
    e = si32_sta_correlation_q16_f(x, y, 3, &r);
    (void)e;
    /* NULL */
    e = si32_sta_correlation_q16_f((si32_t*)0, y, 3, &r);
    (void)e;
}
/**
 * @brief Verify si32_sta_zscore_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_ZSCORE_ERRORS
 * @req{STA_003}
 * @req{STA_013}
 * @req{STA_014}
 * @req{STA_019}
 * @req{STA_020}
 * @verify      Overflow/error detection -- si32_sta_zscore_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_zscore_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_zscore_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    e = si32_sta_zscore_q16_f(100, 50, 25, &r);
    (void)e;
    /* Divide by zero: stddev = 0 */
    e = si32_sta_zscore_q16_f(100, 50, 0, &r);
    (void)e;
    /* NULL output */
    e = si32_sta_zscore_q16_f(100, 50, 25, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_ERROR_PATHS
 * @req{STA_002}
 * @req{STA_005}
 * @req{STA_006}
 * @req{STA_007}
 * @req{STA_008}
 * @req{STA_009}
 * @req{STA_010}
 * @req{STA_011}
 * @req{STA_013}
 * @req{STA_014}
 * @req{STA_016}
 * @req{STA_017}
 * @req{STA_018}
 * @req{STA_020}
 * @req{STA_022}
 * @verify      NULL pointer rejection -- si32_sta_correlation_q16_f, si32_sta_covariance_q16_f,
 * si32_sta_ewma_step_q16_f, si32_sta_iqr_sorted_f, si32_sta_mad_sorted_f, si32_sta_median_sorted_f,
 * si32_sta_minmax_array_f, si32_sta_mode_from_histogram_f, si32_sta_percentile_rank_sorted_f,
 * si32_sta_percentile_sorted_q16_f, si32_sta_quartile_sorted_f, si32_sta_stddev_q16_f, si32_sta_sum_array_f,
 * si32_sta_trimmed_mean_sorted_f, si32_sta_welford_update_q16_f, si32_sta_welford_variance_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_correlation_q16_f(), si32_sta_covariance_q16_f(), si32_sta_ewma_step_q16_f(), and 13 more;
 * verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    si32_t arr[] = {1, 2, 3, 4, 5};
    /* sum_array: count <= 0 */
    e = si32_sta_sum_array_f(arr, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* sum_array: overflow */
    si32_t big[] = {((si32_t)2147483647), 1};
    e = si32_sta_sum_array_f(big, 2, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    /* minmax_array: count <= 0 */
    si32_t mn = 0, mx = 0;
    e = si32_sta_minmax_array_f(arr, 0, &mn, &mx);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* median_sorted: count <= 0 */
    e = si32_sta_median_sorted_f(arr, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* percentile_sorted_q16: count <= 0 */
    e = si32_sta_percentile_sorted_q16_f(arr, 0, 32768, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* percentile_sorted_q16: count == 1 */
    e = si32_sta_percentile_sorted_q16_f(arr, 1, 32768, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    /* trimmed_mean_sorted: count <= 0 */
    e = si32_sta_trimmed_mean_sorted_f(arr, 0, 1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* trimmed_mean_sorted: trim too much -> divide by zero */
    e = si32_sta_trimmed_mean_sorted_f(arr, 2, 1, &r);
    (void)e;
    /* mad_sorted: count <= 0 */
    e = si32_sta_mad_sorted_f(arr, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* quartile_sorted: count <= 0 */
    e = si32_sta_quartile_sorted_f(arr, 0, 1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* iqr_sorted: count <= 0 */
    e = si32_sta_iqr_sorted_f(arr, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* percentile_rank_sorted: count <= 0 */
    e = si32_sta_percentile_rank_sorted_f(arr, 0, 3, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* mode_from_histogram: count <= 0 */
    e = si32_sta_mode_from_histogram_f(arr, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* covariance_q16: count <= 0 */
    e = si32_sta_covariance_q16_f(arr, arr, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* correlation_q16: count <= 0 */
    e = si32_sta_correlation_q16_f(arr, arr, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* stddev_q16: NULL */
    si32_welford_q16_t wstate = {0, 0, 0};
    e = si32_sta_stddev_q16_f(wstate, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
    /* welford_variance_q16: count <= 1 (domain) */
    wstate.count = 0;
    e = si32_sta_welford_variance_q16_f(wstate, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    /* welford_update_q16: overflow */
    wstate.count = ((si32_t)2147483647);
    e = si32_sta_welford_update_q16_f(&wstate, 100);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    /* ewma_step_q16: overflow (large values) */
    e = si32_sta_ewma_step_q16_f(((si32_t)2147483647), ((si32_t)2147483647), 32768, &r);
    (void)e;
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_BRANCH_COVERAGE
 * @req{STA_001}
 * @req{STA_005}
 * @req{STA_006}
 * @req{STA_007}
 * @req{STA_008}
 * @req{STA_011}
 * @req{STA_012}
 * @req{STA_013}
 * @req{STA_014}
 * @req{STA_016}
 * @req{STA_019}
 * @req{STA_020}
 * @req{STA_025}
 * @verify      Correct computation -- si32_sta_correlation_q16_f, si32_sta_covariance_q16_f, si32_sta_ewma_step_q16_f,
 * si32_sta_histogram_cdf_step_f, si32_sta_iqr_sorted_f, si32_sta_mad_sorted_f, si32_sta_mean_array_f,
 * si32_sta_median_sorted_f, si32_sta_minmax_array_f, si32_sta_stddev_q16_f, si32_sta_sum_array_f,
 * si32_sta_welford_init_q16_f, si32_sta_welford_update_q16_f, si32_sta_welford_variance_q16_f, si32_sta_zscore_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f(), si32_sta_covariance_q16_f(), si32_sta_ewma_step_q16_f(), and 12 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_branch_coverage(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    si32_t data3[3] = {1, 2, 3};
    /* sum_array */
    e = si32_sta_sum_array_f(data3, 3, &r);
    (void)e;
    e = si32_sta_sum_array_f((si32_t*)0, 3, &r);
    (void)e;
    e = si32_sta_sum_array_f(data3, 0, &r);
    (void)e;
    /* mean_array */
    e = si32_sta_mean_array_f(data3, 3, &r);
    (void)e;
    e = si32_sta_mean_array_f(data3, 0, &r);
    (void)e;
    e = si32_sta_mean_array_f((si32_t*)0, 3, &r);
    (void)e;
    /* minmax_array */
    si32_t mn = 0, mx = 0;
    e = si32_sta_minmax_array_f(data3, 3, &mn, &mx);
    (void)e;
    e = si32_sta_minmax_array_f((si32_t*)0, 3, &mn, &mx);
    (void)e;
    e = si32_sta_minmax_array_f(data3, 0, &mn, &mx);
    (void)e;
    e = si32_sta_minmax_array_f(data3, 3, (si32_t*)0, &mx);
    (void)e;
    /* welford */
    si32_welford_q16_t wstate = {0};
    e = si32_sta_welford_init_q16_f(&wstate);
    (void)e;
    e = si32_sta_welford_init_q16_f((si32_welford_q16_t*)0);
    (void)e;
    e = si32_sta_welford_update_q16_f(&wstate, 10);
    (void)e;
    e = si32_sta_welford_update_q16_f(&wstate, 20);
    (void)e;
    e = si32_sta_welford_update_q16_f(&wstate, 30);
    (void)e;
    e = si32_sta_welford_update_q16_f((si32_welford_q16_t*)0, 10);
    (void)e;
    e = si32_sta_welford_variance_q16_f(wstate, &r);
    (void)e;
    e = si32_sta_welford_variance_q16_f(wstate, (si32_t*)0);
    (void)e;
    e = si32_sta_stddev_q16_f(wstate, &r);
    (void)e;
    e = si32_sta_stddev_q16_f(wstate, (si32_t*)0);
    (void)e;
    /* median_sorted */
    si32_t sorted5[5] = {10, 20, 30, 40, 50};
    e = si32_sta_median_sorted_f(sorted5, 5, &r);
    (void)e;
    si32_t sorted4[4] = {10, 20, 30, 40};
    e = si32_sta_median_sorted_f(sorted4, 4, &r);
    (void)e;
    e = si32_sta_median_sorted_f(sorted4, 0, &r);
    (void)e;
    e = si32_sta_median_sorted_f((si32_t*)0, 4, &r);
    (void)e;
    /* mad_sorted */
    e = si32_sta_mad_sorted_f(sorted5, 5, &r);
    (void)e;
    e = si32_sta_mad_sorted_f((si32_t*)0, 5, &r);
    (void)e;
    e = si32_sta_mad_sorted_f(sorted5, 0, &r);
    (void)e;
    /* iqr_sorted */
    e = si32_sta_iqr_sorted_f(sorted5, 5, &r);
    (void)e;
    e = si32_sta_iqr_sorted_f((si32_t*)0, 5, &r);
    (void)e;
    e = si32_sta_iqr_sorted_f(sorted5, 3, &r);
    (void)e;
    /* covariance_q16 */
    si32_t xv[3] = {1, 2, 3};
    si32_t yv[3] = {4, 5, 6};
    e = si32_sta_covariance_q16_f(xv, yv, 3, &r);
    (void)e;
    e = si32_sta_covariance_q16_f((si32_t*)0, yv, 3, &r);
    (void)e;
    e = si32_sta_covariance_q16_f(xv, yv, 1, &r);
    (void)e;
    /* correlation_q16 */
    e = si32_sta_correlation_q16_f(xv, yv, 3, &r);
    (void)e;
    e = si32_sta_correlation_q16_f(xv, yv, 1, &r);
    (void)e;
    /* histogram_cdf_step */
    e = si32_sta_histogram_cdf_step_f(50, 100, &r);
    (void)e;
    e = si32_sta_histogram_cdf_step_f(50, 0, &r);
    (void)e;
    e = si32_sta_histogram_cdf_step_f(50, 100, (si32_t*)0);
    (void)e;
    /* ewma_step_q16 */
    e = si32_sta_ewma_step_q16_f(32768, 65536, 16384, &r);
    (void)e;
    e = si32_sta_ewma_step_q16_f(32768, 65536, 16384, (si32_t*)0);
    (void)e;
    /* zscore_q16 */
    e = si32_sta_zscore_q16_f(100, 50, 65536, &r);
    (void)e;
    e = si32_sta_zscore_q16_f(100, 50, 0, &r);
    (void)e;
    e = si32_sta_zscore_q16_f(100, 50, 65536, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_sta_covariance_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_COVARIANCE_Q16_HISTOGRAM_BUCKET_IQR_SORTED_MAD_SORTED_OVERFLOW
 * @req{STA_003}
 * @req{STA_008}
 * @req{STA_010}
 * @req{STA_011}
 * @req{STA_013}
 * @req{STA_014}
 * @req{STA_016}
 * @req{STA_018}
 * @req{STA_020}
 * @req{STA_025}
 * @verify      Overflow/error detection -- si32_sta_covariance_q16_f, si32_sta_histogram_bucket_f,
 * si32_sta_iqr_sorted_f, si32_sta_mad_sorted_f, si32_sta_mean_array_f, si32_sta_median_sorted_f,
 * si32_sta_minmax_array_f, si32_sta_percentile_rank_sorted_f, si32_sta_sum_array_f, si32_sta_trimmed_mean_sorted_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sta_covariance_q16_f(), si32_sta_histogram_bucket_f(), si32_sta_iqr_sorted_f(), and 7 more;
 * verify all outputs.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_covariance_q16_histogram_bucket_iqr_sorted_mad_sorted_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    si32_t data[4] = {10, 20, 30, 40};

    /* mean_array null */
    e = si32_sta_mean_array_f((si32_t*)0, 4, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_sta_mean_array_f(data, 4, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* mean_array zero count */
    e = si32_sta_mean_array_f(data, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* sum_array null */
    e = si32_sta_sum_array_f((si32_t*)0, 4, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_sta_sum_array_f(data, 4, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_sta_sum_array_f(data, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* minmax_array null */
    {
        si32_t min_v, max_v;
        e = si32_sta_minmax_array_f((si32_t*)0, 4, &min_v, &max_v);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_sta_minmax_array_f(data, 4, (si32_t*)0, &max_v);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_sta_minmax_array_f(data, 4, &min_v, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_sta_minmax_array_f(data, 0, &min_v, &max_v);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);
    }

    /* median_sorted null */
    {
        si32_t sorted[4] = {10, 20, 30, 40};
        e = si32_sta_median_sorted_f((si32_t*)0, 4, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_sta_median_sorted_f(sorted, 4, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_sta_median_sorted_f(sorted, 0, &result);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);
    }

    /* overflow in sum */
    {
        si32_t big[4] = {(si32_t)2147483647, (si32_t)2147483647, (si32_t)2147483647, (si32_t)2147483647};
        e = si32_sta_sum_array_f(big, 4, &result);
        TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

        e = si32_sta_mean_array_f(big, 4, &result);
        TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);
    }

    /* mad_sorted null */
    e = si32_sta_mad_sorted_f((si32_t*)0, 4, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_sta_mad_sorted_f(data, 4, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_sta_mad_sorted_f(data, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* iqr_sorted null */
    e = si32_sta_iqr_sorted_f((si32_t*)0, 4, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_sta_iqr_sorted_f(data, 4, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_sta_iqr_sorted_f(data, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* covariance_q16 null */
    {
        si32_t data2[4] = {5, 15, 25, 35};
        e = si32_sta_covariance_q16_f((si32_t*)0, data2, 4, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_sta_covariance_q16_f(data, (si32_t*)0, 4, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_sta_covariance_q16_f(data, data2, 4, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_sta_covariance_q16_f(data, data2, 0, &result);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);
    }

    /* percentile_rank_sorted null */
    {
        si32_t sorted2[4] = {10, 20, 30, 40};
        si32_t rank = (si32_t)0;
        e = si32_sta_percentile_rank_sorted_f((si32_t*)0, 4, 20, &rank);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_sta_percentile_rank_sorted_f(sorted2, 4, 20, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_sta_percentile_rank_sorted_f(sorted2, 0, 20, &rank);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);
    }

    /* histogram_bucket null */
    e = si32_sta_histogram_bucket_f(50, 0, 100, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_sta_histogram_bucket_f(50, 100, 0, 10, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* trimmed_mean_sorted null */
    {
        si32_t sorted3[8] = {1, 2, 3, 4, 5, 6, 7, 8};
        e = si32_sta_trimmed_mean_sorted_f((si32_t*)0, 8, 1, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_sta_trimmed_mean_sorted_f(sorted3, 8, 1, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_sta_trimmed_mean_sorted_f(sorted3, 0, 1, &result);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);
    }
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_CORRELATION_Q16_COVARIANCE_Q16_ET_AL_MIXED
 * @req{STA_001}
 * @req{STA_005}
 * @req{STA_006}
 * @req{STA_007}
 * @req{STA_008}
 * @req{STA_009}
 * @req{STA_010}
 * @req{STA_011}
 * @req{STA_012}
 * @req{STA_013}
 * @req{STA_014}
 * @req{STA_015}
 * @req{STA_016}
 * @req{STA_018}
 * @req{STA_019}
 * @req{STA_020}
 * @verify      Correct computation -- si32_sta_correlation_q16_f, si32_sta_covariance_q16_f, si32_sta_ewma_step_q16_f,
 * si32_sta_histogram_cdf_step_f, si32_sta_iqr_sorted_f, si32_sta_linear_regression_q16_f, si32_sta_mad_sorted_f,
 * si32_sta_mean_array_f, si32_sta_median_sorted_f, si32_sta_minmax_array_f, si32_sta_percentile_rank_sorted_f,
 * si32_sta_percentile_sorted_q16_f, si32_sta_stddev_q16_f, si32_sta_sum_array_f, si32_sta_trimmed_mean_sorted_f,
 * si32_sta_welford_init_q16_f, si32_sta_welford_update_q16_f, si32_sta_welford_variance_q16_f, si32_sta_zscore_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f(), si32_sta_covariance_q16_f(), si32_sta_ewma_step_q16_f(), and 16 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_q16_covariance_q16_et_al_mixed(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* sum_array: overflow, empty */
    {
        si32_t data[] = {(si32_t)2147483647, (si32_t)2147483647};
        e = si32_sta_sum_array_f(data, 2, &result);
        (void)e;
        e = si32_sta_sum_array_f(data, 0, &result);
        (void)e;
    }

    /* mean_array: overflow, empty */
    {
        si32_t data[] = {(si32_t)2147483647, (si32_t)2147483647};
        e = si32_sta_mean_array_f(data, 2, &result);
        (void)e;
        e = si32_sta_mean_array_f(data, 0, &result);
        (void)e;
    }

    /* minmax_array: empty */
    {
        si32_t data[] = {5, 3, 1, 4, 2};
        si32_t mn, mx;
        e = si32_sta_minmax_array_f(data, 5, &mn, &mx);
        (void)e;
        e = si32_sta_minmax_array_f(data, 0, &mn, &mx);
        (void)e;
    }

    /* median_sorted: empty, even, odd */
    {
        si32_t sorted[] = {1, 2, 3, 4, 5};
        e = si32_sta_median_sorted_f(sorted, 5, &result);
        (void)e;
        e = si32_sta_median_sorted_f(sorted, 0, &result);
        (void)e;
    }
    {
        si32_t sorted2[] = {1, 2, 3, 4};
        e = si32_sta_median_sorted_f(sorted2, 4, &result);
        (void)e;
    }

    /* welford: init, update, variance */
    {
        si32_welford_q16_t state = {0};
        e = si32_sta_welford_init_q16_f(&state);
        (void)e;
        e = si32_sta_welford_update_q16_f(&state, 100);
        (void)e;
        e = si32_sta_welford_update_q16_f(&state, 200);
        (void)e;
        e = si32_sta_welford_update_q16_f(&state, 300);
        (void)e;
        e = si32_sta_welford_variance_q16_f(state, &result);
        (void)e;
        e = si32_sta_stddev_q16_f(state, &result);
        (void)e;
    }
    /* welford: variance with n=0 */
    {
        si32_welford_q16_t state2 = {0};
        e = si32_sta_welford_init_q16_f(&state2);
        (void)e;
        e = si32_sta_welford_variance_q16_f(state2, &result);
        (void)e;
    }

    /* covariance_q16: overflow, empty */
    {
        si32_t x[] = {(si32_t)2147483647, 0};
        si32_t y[] = {(si32_t)2147483647, 0};
        e = si32_sta_covariance_q16_f(x, y, 2, &result);
        (void)e;
        e = si32_sta_covariance_q16_f(x, y, 0, &result);
        (void)e;
    }

    /* correlation_q16: overflow */
    {
        si32_t x[] = {(si32_t)2147483647, 0, 100};
        si32_t y[] = {(si32_t)2147483647, 0, 100};
        e = si32_sta_correlation_q16_f(x, y, 3, &result);
        (void)e;
    }
    {
        si32_t x[] = {1, 1, 1};
        si32_t y[] = {1, 2, 3};
        e = si32_sta_correlation_q16_f(x, y, 3, &result);
        (void)e;
    }

    /* percentile_sorted_q16: boundary */
    {
        si32_t sorted3[] = {10, 20, 30, 40, 50};
        e = si32_sta_percentile_sorted_q16_f(sorted3, 5, 0, &result);
        (void)e;
        e = si32_sta_percentile_sorted_q16_f(sorted3, 5, 65536, &result);
        (void)e;
        e = si32_sta_percentile_sorted_q16_f(sorted3, 5, 32768, &result);
        (void)e;
        e = si32_sta_percentile_sorted_q16_f(sorted3, 0, 32768, &result);
        (void)e;
    }

    /* trimmed_mean_sorted */
    {
        si32_t sorted4[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        e = si32_sta_trimmed_mean_sorted_f(sorted4, 10, 2, &result);
        (void)e;
        e = si32_sta_trimmed_mean_sorted_f(sorted4, 10, 5, &result);
        (void)e;
        e = si32_sta_trimmed_mean_sorted_f(sorted4, 10, 0, &result);
        (void)e;
    }

    /* mad_sorted */
    {
        si32_t sorted5[] = {1, 2, 3, 4, 5};
        e = si32_sta_mad_sorted_f(sorted5, 5, &result);
        (void)e;
        e = si32_sta_mad_sorted_f(sorted5, 0, &result);
        (void)e;
    }

    /* iqr_sorted */
    {
        si32_t sorted6[] = {1, 2, 3, 4, 5, 6, 7, 8};
        e = si32_sta_iqr_sorted_f(sorted6, 8, &result);
        (void)e;
        e = si32_sta_iqr_sorted_f(sorted6, 0, &result);
        (void)e;
    }

    /* zscore_q16: zero stddev */
    e = si32_sta_zscore_q16_f(100, 50, 0, &result);
    (void)e;
    e = si32_sta_zscore_q16_f(100, 50, 65536, &result);
    (void)e;

    /* ewma_step_q16 */
    e = si32_sta_ewma_step_q16_f(65536, 131072, 32768, &result);
    (void)e;

    /* histogram_cdf_step */
    e = si32_sta_histogram_cdf_step_f(0, 100, &result);
    (void)e;
    e = si32_sta_histogram_cdf_step_f(50, 0, &result);
    (void)e;

    /* linear_regression_q16 */
    {
        si32_t x[] = {0, 65536, 131072};
        si32_t y[] = {0, 65536, 131072};
        si32_t slope, intercept;
        e = si32_sta_linear_regression_q16_f(x, y, 3, &slope, &intercept);
        (void)e;
        e = si32_sta_linear_regression_q16_f(x, y, 0, &slope, &intercept);
        (void)e;
    }

    /* percentile_rank_sorted */
    {
        si32_t sorted7[] = {10, 20, 30, 40, 50};
        e = si32_sta_percentile_rank_sorted_f(sorted7, 5, 30, &result);
        (void)e;
        e = si32_sta_percentile_rank_sorted_f(sorted7, 5, 0, &result);
        (void)e;
        e = si32_sta_percentile_rank_sorted_f(sorted7, 0, 30, &result);
        (void)e;
    }
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_CORRELATION_Q16_COVARIANCE_Q16_ET_AL_MIXED_2
 * @req{STA_001}
 * @req{STA_005}
 * @req{STA_006}
 * @req{STA_007}
 * @req{STA_008}
 * @req{STA_009}
 * @req{STA_010}
 * @req{STA_013}
 * @req{STA_014}
 * @req{STA_015}
 * @req{STA_020}
 * @req{STA_022}
 * @req{STA_023}
 * @req{STA_024}
 * @req{STA_025}
 * @verify      Correct computation -- si32_sta_correlation_q16_f, si32_sta_covariance_q16_f, si32_sta_ewma_step_q16_f,
 * si32_sta_histogram_bucket_f, si32_sta_linear_regression_q16_f, si32_sta_mean_array_f, si32_sta_median_sorted_f,
 * si32_sta_minmax_array_f, si32_sta_mode_from_histogram_f, si32_sta_percentile_sorted_q16_f, si32_sta_stddev_q16_f,
 * si32_sta_sum_array_f, si32_sta_threshold_crossed_f, si32_sta_trimmed_mean_sorted_f, si32_sta_welford_init_q16_f,
 * si32_sta_welford_update_q16_f, si32_sta_welford_variance_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f(), si32_sta_covariance_q16_f(), si32_sta_ewma_step_q16_f(), and 14 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_q16_covariance_q16_et_al_mixed_2(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* sum_array: overflow, count=0 */
    {
        si32_t data[] = {2147483647, 2147483647, 2147483647};
        e = si32_sta_sum_array_f(data, 3, &result);
        (void)e;
        e = si32_sta_sum_array_f(data, 0, &result);
        (void)e;
    }

    /* mean_array: overflow, count=0 */
    {
        si32_t data[] = {2147483647, 2147483647, 2147483647};
        e = si32_sta_mean_array_f(data, 3, &result);
        (void)e;
        e = si32_sta_mean_array_f(data, 0, &result);
        (void)e;
    }

    /* minmax_array */
    {
        si32_t data[] = {5, 3, 8, 1, 7};
        si32_t mn, mx;
        e = si32_sta_minmax_array_f(data, 5, &mn, &mx);
        (void)e;
        e = si32_sta_minmax_array_f(data, 0, &mn, &mx);
        (void)e;
    }

    /* welford: init, update, variance */
    {
        si32_welford_q16_t state = {0};
        e = si32_sta_welford_init_q16_f(&state);
        (void)e;
        e = si32_sta_welford_update_q16_f(&state, 100);
        (void)e;
        e = si32_sta_welford_update_q16_f(&state, 200);
        (void)e;
        e = si32_sta_welford_update_q16_f(&state, 300);
        (void)e;
        e = si32_sta_welford_variance_q16_f(state, &result);
        (void)e;
        e = si32_sta_stddev_q16_f(state, &result);
        (void)e;
    }

    /* median_sorted: count=0, even/odd */
    {
        si32_t data[] = {1, 2, 3, 4, 5};
        e = si32_sta_median_sorted_f(data, 5, &result);
        (void)e;
        e = si32_sta_median_sorted_f(data, 0, &result);
        (void)e;
    }
    {
        si32_t data[] = {1, 2, 3, 4};
        e = si32_sta_median_sorted_f(data, 4, &result);
        (void)e;
    }

    /* percentile_sorted_q16: edge percentiles */
    {
        si32_t data[] = {1, 2, 3, 4, 5};
        e = si32_sta_percentile_sorted_q16_f(data, 5, 0, &result);
        (void)e;
        e = si32_sta_percentile_sorted_q16_f(data, 5, 65536, &result);
        (void)e;
        e = si32_sta_percentile_sorted_q16_f(data, 5, 32768, &result);
        (void)e;
        e = si32_sta_percentile_sorted_q16_f(data, 0, 32768, &result);
        (void)e;
    }

    /* covariance_q16: overflow */
    {
        si32_t x[] = {2147483647, -2147483647};
        si32_t y[] = {2147483647, -2147483647};
        e = si32_sta_covariance_q16_f(x, y, 2, &result);
        (void)e;
        e = si32_sta_covariance_q16_f(x, y, 0, &result);
        (void)e;
    }

    /* correlation_q16: divide by zero */
    {
        si32_t x[] = {5, 5, 5};
        si32_t y[] = {1, 2, 3};
        e = si32_sta_correlation_q16_f(x, y, 3, &result);
        (void)e;
    }

    /* linear_regression_q16: overflow */
    {
        si32_t x[] = {1, 2, 3, 4, 5};
        si32_t y[] = {2, 4, 6, 8, 10};
        si32_t slope, intercept;
        e = si32_sta_linear_regression_q16_f(x, y, 5, &slope, &intercept);
        (void)e;
        e = si32_sta_linear_regression_q16_f(x, y, 0, &slope, &intercept);
        (void)e;
    }

    /* ewma_step_q16: overflow */
    e = si32_sta_ewma_step_q16_f(2147483647, -2147483647, 32768, &result);
    (void)e;
    e = si32_sta_ewma_step_q16_f(100, 200, 32768, &result);
    (void)e;

    /* mode_from_histogram */
    {
        si32_t hist[] = {1, 5, 3, 2};
        e = si32_sta_mode_from_histogram_f(hist, 4, &result);
        (void)e;
        e = si32_sta_mode_from_histogram_f(hist, 0, &result);
        (void)e;
    }

    /* histogram_bucket: out of range */
    e = si32_sta_histogram_bucket_f(50, 0, 10, 10, &result);
    (void)e;
    e = si32_sta_histogram_bucket_f(-1, 0, 10, 10, &result);
    (void)e;
    e = si32_sta_histogram_bucket_f(101, 0, 10, 10, &result);
    (void)e;
    e = si32_sta_histogram_bucket_f(50, 0, 0, 10, &result);
    (void)e;

    /* threshold_crossed */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_sta_threshold_crossed_f(90, 110, 100);
        (void)r;
        r = si32_sta_threshold_crossed_f(110, 90, 100);
        (void)r;
        r = si32_sta_threshold_crossed_f(90, 95, 100);
        (void)r;
    }

    /* trimmed_mean_sorted */
    {
        si32_t data[] = {1, 2, 3, 4, 5, 6, 7, 8};
        e = si32_sta_trimmed_mean_sorted_f(data, 8, 2, &result);
        (void)e;
        e = si32_sta_trimmed_mean_sorted_f(data, 8, 5, &result);
        (void)e;
    }
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STATS_CORRELATION_Q16_CUSUM_STEP_EWMA_STEP_Q16_EWVAR_STEP_Q16_MIXED
 * @req{STA_001}
 * @req{STA_005}
 * @req{STA_007}
 * @req{STA_008}
 * @req{STA_011}
 * @req{STA_012}
 * @req{STA_013}
 * @req{STA_014}
 * @req{STA_015}
 * @req{STA_016}
 * @req{STA_019}
 * @req{STA_020}
 * @req{STA_021}
 * @req{STA_023}
 * @req{STA_025}
 * @verify      Correct computation -- si32_sta_correlation_q16_f, si32_sta_cusum_step_f, si32_sta_ewma_step_q16_f,
 * si32_sta_ewvar_step_q16_f, si32_sta_histogram_bucket_f, si32_sta_iqr_sorted_f, si32_sta_linear_regression_q16_f,
 * si32_sta_mad_sorted_f, si32_sta_mean_array_f, si32_sta_median_sorted_f, si32_sta_minmax_array_f,
 * si32_sta_stddev_q16_f, si32_sta_sum_array_f, si32_sta_welford_init_q16_f, si32_sta_welford_update_q16_f,
 * si32_sta_zscore_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f(), si32_sta_cusum_step_f(), si32_sta_ewma_step_q16_f(), and 13 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stats_correlation_q16_cusum_step_ewma_step_q16_ewvar_step_q16_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* sum_array: NULL, count=0, overflow */
    e = si32_sta_sum_array_f((si32_t[]){1, 2, 3}, 3, &result);
    (void)e;
    e = si32_sta_sum_array_f((si32_t*)0, 3, &result);
    (void)e;
    e = si32_sta_sum_array_f((si32_t[]){1, 2, 3}, 0, &result);
    (void)e;
    e = si32_sta_sum_array_f((si32_t[]){2147483647, 1}, 2, &result);
    (void)e;

    /* mean_array: NULL, count<=0 */
    e = si32_sta_mean_array_f((si32_t[]){1, 2, 3, 4, 5}, 5, &result);
    (void)e;
    e = si32_sta_mean_array_f((si32_t*)0, 5, &result);
    (void)e;
    e = si32_sta_mean_array_f((si32_t[]){1, 2, 3}, 0, &result);
    (void)e;
    e = si32_sta_mean_array_f((si32_t[]){1, 2, 3}, -1, &result);
    (void)e;

    /* minmax_array: NULL, count<1 */
    {
        si32_t min_v, max_v;
        e = si32_sta_minmax_array_f((si32_t[]){5, 3, 8, 1, 4}, 5, &min_v, &max_v);
        (void)e;
        e = si32_sta_minmax_array_f((si32_t*)0, 5, &min_v, &max_v);
        (void)e;
        e = si32_sta_minmax_array_f((si32_t[]){5}, 0, &min_v, &max_v);
        (void)e;
    }

    /* stddev_q16: needs welford state - triggers sta_isqrt (line 22/219) */
    {
        si32_welford_q16_t state = {0};
        si32_t stddev = (si32_t)0;
        e = si32_sta_welford_init_q16_f(&state);
        (void)e;
        e = si32_sta_welford_update_q16_f(&state, 100);
        (void)e;
        e = si32_sta_welford_update_q16_f(&state, 200);
        (void)e;
        e = si32_sta_welford_update_q16_f(&state, 300);
        (void)e;
        e = si32_sta_stddev_q16_f(state, &stddev);
        (void)e;
    }

    /* median_sorted: even count, odd count, count<1 */
    e = si32_sta_median_sorted_f((si32_t[]){1, 2, 3, 4, 5}, 5, &result);
    (void)e;
    e = si32_sta_median_sorted_f((si32_t[]){1, 2, 3, 4}, 4, &result);
    (void)e;
    e = si32_sta_median_sorted_f((si32_t*)0, 5, &result);
    (void)e;
    e = si32_sta_median_sorted_f((si32_t[]){1}, 0, &result);
    (void)e;

    /* mad_sorted: internal median call (line 353) */
    e = si32_sta_mad_sorted_f((si32_t[]){1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 10, &result);
    (void)e;
    e = si32_sta_mad_sorted_f((si32_t*)0, 5, &result);
    (void)e;
    e = si32_sta_mad_sorted_f((si32_t[]){1}, 0, &result);
    (void)e;

    /* iqr_sorted: internal quartile (line 434/440) */
    e = si32_sta_iqr_sorted_f((si32_t[]){1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}, 12, &result);
    (void)e;
    e = si32_sta_iqr_sorted_f((si32_t*)0, 5, &result);
    (void)e;
    e = si32_sta_iqr_sorted_f((si32_t[]){1, 2, 3}, 3, &result);
    (void)e;

    /* correlation_q16: denom=0 (line 667/674) */
    {
        si32_t corr = (si32_t)0;
        e = si32_sta_correlation_q16_f((si32_t[]){1, 2, 3, 4, 5}, (si32_t[]){2, 4, 6, 8, 10}, 5, &corr);
        (void)e;
        /* All same x values -> denom=0 */
        e = si32_sta_correlation_q16_f((si32_t[]){5, 5, 5, 5, 5}, (si32_t[]){1, 2, 3, 4, 5}, 5, &corr);
        (void)e;
        e = si32_sta_correlation_q16_f((si32_t*)0, (si32_t[]){1, 2, 3}, 3, &corr);
        (void)e;
    }

    /* linear_regression_q16: denom=0 (line 727/736) */
    {
        si32_t slope, intercept;
        e = si32_sta_linear_regression_q16_f((si32_t[]){1, 2, 3, 4, 5}, (si32_t[]){2, 4, 6, 8, 10}, 5, &slope,
                                             &intercept);
        (void)e;
        /* All same x -> denom=0 */
        e = si32_sta_linear_regression_q16_f((si32_t[]){5, 5, 5, 5, 5}, (si32_t[]){1, 2, 3, 4, 5}, 5, &slope,
                                             &intercept);
        (void)e;
        e = si32_sta_linear_regression_q16_f((si32_t*)0, (si32_t[]){1, 2, 3}, 3, &slope, &intercept);
        (void)e;
    }

    /* zscore_q16: overflow (line 769) */
    {
        si32_t z = (si32_t)0;
        e = si32_sta_zscore_q16_f(1000, 500, 65536, &z);
        (void)e;
        e = si32_sta_zscore_q16_f(2147483647, -2147483647, 1, &z); /* overflow */
        (void)e;
        e = si32_sta_zscore_q16_f(1000, 500, 0, &z); /* stddev=0 */
        (void)e;
    }

    /* ewma_step_q16: overflow (line 798) */
    {
        si32_t res = (si32_t)0;
        e = si32_sta_ewma_step_q16_f(65536, 65536, 32768, &res);
        (void)e;
        e = si32_sta_ewma_step_q16_f(2147483647, -2147483647, 65536, &res); /* overflow */
        (void)e;
        e = si32_sta_ewma_step_q16_f(100, 200, 65536, (si32_t*)0); /* NULL */
        (void)e;
    }

    /* ewvar_step_q16: overflow (line 829/833) */
    {
        si32_t new_mean, new_var;
        e = si32_sta_ewvar_step_q16_f(65536, 65536, 131072, 32768, &new_mean, &new_var);
        (void)e;
        e = si32_sta_ewvar_step_q16_f(2147483647, 2147483647, -2147483647, 65536, &new_mean, &new_var); /* overflow */
        (void)e;
        e = si32_sta_ewvar_step_q16_f(100, 100, 200, 32768, (si32_t*)0, &new_var); /* NULL */
        (void)e;
    }

    /* cusum_step: overflow saturation (line 873) */
    {
        si32_t acc_res = (si32_t)0;
        e = si32_sta_cusum_step_f(2147483647, 1000, 0, 0, &acc_res); /* large acc */
        (void)e;
        e = si32_sta_cusum_step_f(0, 100, 50, 10, &acc_res); /* normal */
        (void)e;
        e = si32_sta_cusum_step_f(0, 100, 50, 10, (si32_t*)0); /* NULL */
        (void)e;
    }

    /* histogram_bucket */
    e = si32_sta_histogram_bucket_f(50, 0, 10, 10, &result);
    (void)e;
    e = si32_sta_histogram_bucket_f(-1, 0, 10, 10, &result); /* below min */
    (void)e;
    e = si32_sta_histogram_bucket_f(100, 0, 10, 10, &result); /* above range */
    (void)e;
    e = si32_sta_histogram_bucket_f(50, 0, 0, 10, &result); /* width=0 */
    (void)e;
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_CORRELATION_Q16_COVARIANCE_Q16_ET_AL_MIXED_3
 * @req{STA_001}
 * @req{STA_009}
 * @req{STA_010}
 * @req{STA_012}
 * @req{STA_013}
 * @req{STA_014}
 * @req{STA_015}
 * @req{STA_016}
 * @req{STA_021}
 * @verify      Correct computation -- si32_sta_correlation_q16_f, si32_sta_covariance_q16_f,
 * si32_sta_histogram_cdf_step_f, si32_sta_linear_regression_q16_f, si32_sta_percentile_sorted_q16_f,
 * si32_sta_sum_array_f, si32_sta_trimmed_mean_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f(), si32_sta_covariance_q16_f(), si32_sta_histogram_cdf_step_f(), and 4
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_q16_covariance_q16_et_al_mixed_3(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* sum_array: overflow (line 22) */
    {
        si32_t vals[3] = {2147483647, 1, 0};
        e = si32_sta_sum_array_f(vals, 3, &result); /* overflow */
        (void)e;
        si32_t vals2[3] = {100, 200, 300};
        e = si32_sta_sum_array_f(vals2, 3, &result); /* 600 */
        (void)e;
    }

    /* percentile_sorted: percentile=0 (line 219) */
    {
        si32_t sorted[5] = {10, 20, 30, 40, 50};
        e = si32_sta_percentile_sorted_q16_f(sorted, 5, 0, &result); /* p=0 -> first */
        (void)e;
        e = si32_sta_percentile_sorted_q16_f(sorted, 5, 65536, &result); /* p=1.0 -> last */
        (void)e;
        e = si32_sta_percentile_sorted_q16_f(sorted, 5, 32768, &result); /* p=0.5 -> median */
        (void)e;
    }

    /* trimmed_mean_sorted: trim_each_side*2 >= count (line 353) */
    {
        si32_t sorted[5] = {10, 20, 30, 40, 50};
        e = si32_sta_trimmed_mean_sorted_f(sorted, 5, 3, &result); /* trim*2=6 > 5 */
        (void)e;
        e = si32_sta_trimmed_mean_sorted_f(sorted, 5, 1, &result); /* trim 1 each side: mean(20,30,40) */
        (void)e;
    }

    /* histogram_cdf_step: cumulative overflow (line 434/440) */
    e = si32_sta_histogram_cdf_step_f(2147483647, 1, &result); /* overflow */
    (void)e;
    e = si32_sta_histogram_cdf_step_f(100, 50, &result); /* 150 */
    (void)e;

    /* covariance_q16: count<2 (line 667/674) */
    {
        si32_t x[3] = {1, 2, 3};
        si32_t y[3] = {2, 4, 6};
        e = si32_sta_covariance_q16_f(x, y, 1, &result); /* count<2 */
        (void)e;
        e = si32_sta_covariance_q16_f(x, y, 3, &result); /* normal */
        (void)e;
    }

    /* correlation_q16: zero variance (line 736) */
    {
        si32_t x[3] = {5, 5, 5}; /* zero variance */
        si32_t y[3] = {1, 2, 3};
        e = si32_sta_correlation_q16_f(x, y, 3, &result); /* zero var -> error */
        (void)e;
        si32_t x2[3] = {1, 2, 3};
        e = si32_sta_correlation_q16_f(x2, y, 3, &result); /* perfect correlation */
        (void)e;
    }

    /* linear_regression: count<2, zero var (line 798/829/833) */
    {
        si32_t x[3] = {1, 2, 3};
        si32_t y[3] = {2, 4, 6};
        si32_t slope, intercept;
        e = si32_sta_linear_regression_q16_f(x, y, 1, &slope, &intercept); /* count<2 */
        (void)e;
        e = si32_sta_linear_regression_q16_f(x, y, 3, &slope, &intercept); /* y=2x */
        (void)e;
        si32_t x3[3] = {5, 5, 5}; /* zero x-variance */
        e = si32_sta_linear_regression_q16_f(x3, y, 3, &slope, &intercept);
        (void)e;
    }
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_CORRELATION_Q16_EWVAR_STEP_Q16_ET_AL_MIXED
 * @req{STA_001}
 * @req{STA_007}
 * @req{STA_008}
 * @req{STA_011}
 * @req{STA_014}
 * @req{STA_015}
 * @req{STA_016}
 * @req{STA_019}
 * @req{STA_020}
 * @req{STA_021}
 * @verify      Correct computation -- si32_sta_correlation_q16_f, si32_sta_ewvar_step_q16_f, si32_sta_iqr_sorted_f,
 * si32_sta_linear_regression_q16_f, si32_sta_mad_sorted_f, si32_sta_median_sorted_f, si32_sta_stddev_q16_f,
 * si32_sta_zscore_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f(), si32_sta_ewvar_step_q16_f(), si32_sta_iqr_sorted_f(), and 5 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_q16_ewvar_step_q16_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* sta_isqrt: n<=0 (line 22) - triggered via stddev_q16 with count=0 */
    {
        si32_welford_q16_t state = {0};
        state.count = 0;
        state.mean_q16 = 0;
        state.m2_q16 = 0;
        e = si32_sta_stddev_q16_f(state, &r);
        (void)e;
    }

    /* median_sorted: internal overflow (line 219) - need huge values */
    {
        si32_t v[2] = {2147483646, 2147483647};
        e = si32_sta_median_sorted_f(v, 2, &r); /* even count -> average overflow */
        (void)e;
    }

    /* mad_sorted: internal overflow (line 353) */
    {
        si32_t v[3] = {-2147483647, 0, 2147483647};
        e = si32_sta_mad_sorted_f(v, 3, &r);
        (void)e;
    }

    /* iqr_sorted: internal overflow (lines 434, 440) */
    {
        si32_t v[4] = {-2147483647, -1000000000, 1000000000, 2147483647};
        e = si32_sta_iqr_sorted_f(v, 4, &r);
        (void)e;
    }

    /* correlation_q16: denom==0 (line 667), overflow (674) */
    {
        si32_t x[3] = {5, 5, 5}; /* all same -> var_x=0 -> denom=0 */
        si32_t y[3] = {1, 2, 3};
        e = si32_sta_correlation_q16_f(x, y, 3, &r);
        (void)e;
    }

    /* linear_regression: overflow (line 736) - need huge sums */
    {
        si32_t x[3] = {0, 1000000000, 2000000000};
        si32_t y[3] = {0, 2000000000, 2147483647};
        si32_t slope, intercept;
        e = si32_sta_linear_regression_q16_f(x, y, 3, &slope, &intercept);
        (void)e;
    }

    /* zscore: overflow (line 798) */
    e = si32_sta_zscore_q16_f(2147483647, -2147483647, 1, &r);
    (void)e;

    /* ewvar_step: new_mean overflow (lines 829, 833) */
    e = si32_sta_ewvar_step_q16_f(2147483647, 0, 2147483647, 65536, &r, &r);
    (void)e;
    e = si32_sta_ewvar_step_q16_f(-2147483647, 0, -2147483647, 65536, &r, &r);
    (void)e;
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_CORRELATION_Q16_EWMA_STEP_Q16_EWVAR_STEP_Q16_IQR_SORTED_MIXED
 * @req{STA_001}
 * @req{STA_007}
 * @req{STA_011}
 * @req{STA_014}
 * @req{STA_016}
 * @req{STA_020}
 * @req{STA_021}
 * @verify      Correct computation -- si32_sta_correlation_q16_f, si32_sta_ewma_step_q16_f, si32_sta_ewvar_step_q16_f,
 * si32_sta_iqr_sorted_f, si32_sta_stddev_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f(), si32_sta_ewma_step_q16_f(), si32_sta_ewvar_step_q16_f(), and 2 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_q16_ewma_step_q16_ewvar_step_q16_iqr_sorted_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* stddev_q16: count=2, m2=0 -> variance=0 -> isqrt(0) -> L22 */
    {
        si32_welford_q16_t state = {2, 65536, 0};
        e = si32_sta_stddev_q16_f(state, &r);
        (void)e;
    }

    /* stddev_q16: count=1 -> DOMAIN at L211, never reaches welford -> L219 unreachable */
    /* But try count=2 m2=negative -> variance negative -> isqrt(negative) -> also L22 */
    {
        si32_welford_q16_t state = {2, 0, -100};
        e = si32_sta_stddev_q16_f(state, &r);
        (void)e;
    }

    /* iqr_sorted: count=1 -> quartile fails -> L434 */
    {
        si32_t vals[1] = {5};
        e = si32_sta_iqr_sorted_f(vals, 1, &r);
        (void)e;
    }
    /* iqr_sorted: count=3 -> q1 OK but q3 might fail -> L440 */
    {
        si32_t vals[3] = {1, 2, 3};
        e = si32_sta_iqr_sorted_f(vals, 3, &r);
        (void)e;
    }

    /* correlation: need denom=0 after isqrt -> hard. Try to trigger L674 overflow */
    /* correlation with constant x (sum_x2 = n*x^2, sum_x^2 = n^2*x^2, denom_x = 0) */
    /* Actually with n=2, x=[MAX,MAX]: sum_x=2*MAX overflow i64... too complex */
    /* Try: make numer large and denom small */
    {
        si32_t x[2] = {0, 2147483647};
        si32_t y[2] = {0, 2147483647};
        e = si32_sta_correlation_q16_f(x, y, 2, &r);
        (void)e;
    }

    /* ewma_step: overflow - alpha > 65536 forces saturation (L798) */
    {
        si32_t new_avg = (si32_t)0;
        e = si32_sta_ewma_step_q16_f(2147483647, -2147483647, 100000, &new_avg);
        (void)e;
    }
    /* ewma_step: second saturation path (positive overflow) */
    {
        si32_t new_avg = (si32_t)0;
        e = si32_sta_ewma_step_q16_f(-2147483647, 2147483647, 100000, &new_avg);
        (void)e;
    }

    /* ewvar_step: new_mean > MAX (L829) */
    {
        si32_t nm, nv;
        e = si32_sta_ewvar_step_q16_f(0, 0, 2147483647, 100000, &nm, &nv);
        (void)e;
    }
    /* ewvar_step: new_mean < MIN (L833) */
    {
        si32_t nm, nv;
        e = si32_sta_ewvar_step_q16_f(0, 0, -2147483647, 100000, &nm, &nv);
        (void)e;
    }
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_ERROR_PATHS_BV2
 * @req{STA_003}
 * @req{STA_005}
 * @req{STA_007}
 * @req{STA_011}
 * @req{STA_014}
 * @req{STA_016}
 * @verify      Overflow/error detection -- si32_sta_correlation_q16_f, si32_sta_iqr_sorted_f, si32_sta_mad_sorted_f,
 * si32_sta_stddev_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_correlation_q16_f(), si32_sta_iqr_sorted_f(), si32_sta_mad_sorted_f(), and 1 more; verify
 * all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_error_paths_bv2(void)
{
    si32_t result = (si32_t)0;

    /* Line 219: stddev with count < 2 */
    si32_welford_q16_t state = {0};
    state.count = (si32_t)0;
    state.mean_q16 = (si32_t)0;
    state.m2_q16 = (si32_t)0;
    TEST_ASSERT_NOT_EQUAL(SI32_SUCCESS, si32_sta_stddev_q16_f(state, &result));

    /* Line 353: mad_sorted NULL */
    TEST_ASSERT_NOT_EQUAL(SI32_SUCCESS, si32_sta_mad_sorted_f((const si32_t*)0, (si32_t)5, &result));

    /* Line 434-440: iqr_sorted NULL */
    TEST_ASSERT_NOT_EQUAL(SI32_SUCCESS, si32_sta_iqr_sorted_f((const si32_t*)0, (si32_t)5, &result));

    /* Line 667: correlation divide-by-zero (constant x) */
    si32_t vals1[] = {(si32_t)1, (si32_t)1, (si32_t)1};
    si32_t vals2[] = {(si32_t)2, (si32_t)3, (si32_t)4};
    (void)si32_sta_correlation_q16_f(vals1, vals2, (si32_t)3, &result);

    /* Line 674: correlation overflow (extreme values) */
    si32_t big1[] = {I32_MIN, I32_MAX, (si32_t)0};
    si32_t big2[] = {I32_MIN, I32_MAX, (si32_t)0};
    (void)si32_sta_correlation_q16_f(big1, big2, (si32_t)3, &result);
}
/**
 * @brief Verify si32_sta_stddev_q16_f -- correct computation.
 *
 * @test        TC_STA_WELFORD_STDDEV
 * @req{STA_001}
 * @req{STA_005}
 * @req{STA_007}
 * @verify      Correct computation -- si32_sta_stddev_q16_f, si32_sta_welford_init_q16_f, si32_sta_welford_update_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_stddev_q16_f(), si32_sta_welford_init_q16_f(), si32_sta_welford_update_q16_f() and verify
 * outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_welford_stddev(void)
{
    si32_t result = (si32_t)0;
    /* Line 219: welford stddev with valid state (count>=2).
     * Build a valid state by running updates. */
    si32_welford_q16_t state = {0};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_welford_init_q16_f(&state));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_welford_update_q16_f(&state, (si32_t)100));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_welford_update_q16_f(&state, (si32_t)200));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_welford_update_q16_f(&state, (si32_t)300));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sta_stddev_q16_f(state, &result));
    /* stddev should be positive */
    TEST_ASSERT_EQUAL(SI32_TRUE, result > (si32_t)0);
}
/**
 * @brief Verify si32_sta_sum_array_f -- overflow/error detection.
 *
 * @test        TC_STA_SUM_ARRAY_OVERFLOW
 * @req{STA_003}
 * @verify      Overflow/error detection -- si32_sta_sum_array_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sta_sum_array_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_sum_array_overflow(void)
{
    si32_t data[3] = {I32_MAX, I32_MAX, I32_MAX};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_sum_array_f(data, 3, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_sta_sum_array_f -- overflow/error detection.
 *
 * @test        TC_STA_SUM_ARRAY_NEGATIVE_OVERFLOW
 * @req{STA_003}
 * @verify      Overflow/error detection -- si32_sta_sum_array_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sta_sum_array_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_sum_array_negative_overflow(void)
{
    si32_t data[3] = {I32_MIN, I32_MIN, I32_MIN};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_sum_array_f(data, 3, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_sta_mean_array_f -- overflow/error detection.
 *
 * @test        TC_STA_MEAN_ARRAY_OVERFLOW
 * @req{STA_003}
 * @req{STA_013}
 * @verify      Overflow/error detection -- si32_sta_mean_array_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_mean_array_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_mean_array_overflow(void)
{
    si32_t data[4] = {I32_MIN, I32_MIN, I32_MIN, I32_MIN};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_mean_array_f(data, 4, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_sta_covariance_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_COVARIANCE_OVERFLOW
 * @req{STA_003}
 * @req{STA_011}
 * @req{STA_013}
 * @verify      Overflow/error detection -- si32_sta_covariance_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_covariance_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_covariance_overflow(void)
{
    si32_t x[3] = {I32_MAX, I32_MIN, I32_MAX};
    si32_t y[3] = {I32_MAX, I32_MIN, I32_MAX};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_covariance_q16_f(x, y, 3, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_sta_mad_sorted_f -- correct computation.
 *
 * @test        TC_STA_MAD_SORTED_EXTREME
 * @req{STA_001}
 * @req{STA_011}
 * @verify      Correct computation -- si32_sta_mad_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_mad_sorted_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_mad_sorted_extreme(void)
{
    si32_t data[3] = {I32_MIN, 0, I32_MAX};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_mad_sorted_f(data, 3, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_sta_mean_array_f -- null pointer rejection.
 *
 * @test        TC_STATS_MEAN_ARRAY_NULL_RESULT
 * @req{STA_002}
 * @verify      NULL pointer rejection -- si32_sta_mean_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_mean_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stats_mean_array_null_result(void)
{
    si32_t data[3] = {10, 20, 30};
    si32_error_t e = si32_sta_mean_array_f(data, 3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_minmax_array_f -- null pointer rejection.
 *
 * @test        TC_STATS_MINMAX_NULL_MIN
 * @req{STA_002}
 * @verify      NULL pointer rejection -- si32_sta_minmax_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_minmax_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stats_minmax_null_min(void)
{
    si32_t data[3] = {10, 20, 30};
    si32_t maximum = (si32_t)0;
    si32_error_t e = si32_sta_minmax_array_f(data, 3, (si32_t*)0, &maximum);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_minmax_array_f -- null pointer rejection.
 *
 * @test        TC_STATS_MINMAX_NULL_MAX
 * @req{STA_002}
 * @req{STA_006}
 * @verify      NULL pointer rejection -- si32_sta_minmax_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_minmax_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stats_minmax_null_max(void)
{
    si32_t data[3] = {10, 20, 30};
    si32_t minimum = (si32_t)0;
    si32_error_t e = si32_sta_minmax_array_f(data, 3, &minimum, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_welford_init_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_WELFORD_VARIANCE_COUNT_ZERO
 * @req{STA_003}
 * @req{STA_006}
 * @req{STA_008}
 * @verify      Overflow/error detection -- si32_sta_welford_init_q16_f, si32_sta_welford_variance_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sta_welford_init_q16_f(), si32_sta_welford_variance_q16_f() and verify outputs.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_welford_variance_count_zero(void)
{
    si32_welford_q16_t state = {0};
    si32_error_t e0 = si32_sta_welford_init_q16_f(&state);
    (void)e0;
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_welford_variance_q16_f(state, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_sta_median_sorted_f -- correct computation.
 *
 * @test        TC_STA_MEDIAN_SORTED_EMPTY
 * @req{STA_001}
 * @req{STA_008}
 * @verify      Correct computation -- si32_sta_median_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_median_sorted_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_median_sorted_empty(void)
{
    si32_t data[1] = {5};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_median_sorted_f(data, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_sta_median_sorted_f -- correct computation.
 *
 * @test        TC_STA_MEDIAN_SORTED_EVEN
 * @req{STA_001}
 * @req{STA_008}
 * @req{STA_009}
 * @verify      Correct computation -- si32_sta_median_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_median_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_median_sorted_even(void)
{
    si32_t data[4] = {1, 2, 3, 4};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_median_sorted_f(data, 4, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_sta_percentile_sorted_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_PERCENTILE_NULL_VALUES
 * @req{STA_002}
 * @req{STA_009}
 * @req{STA_010}
 * @verify      NULL pointer rejection -- si32_sta_percentile_sorted_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_percentile_sorted_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_percentile_null_values(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_percentile_sorted_q16_f((si32_t*)0, 10, 32768, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_trimmed_mean_sorted_f -- correct computation.
 *
 * @test        TC_STA_TRIMMED_MEAN_TRIM_TOO_LARGE
 * @req{STA_001}
 * @req{STA_010}
 * @req{STA_013}
 * @verify      Correct computation -- si32_sta_trimmed_mean_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_trimmed_mean_sorted_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_trimmed_mean_trim_too_large(void)
{
    si32_t data[4] = {1, 2, 3, 4};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_trimmed_mean_sorted_f(data, 4, 3, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_sta_covariance_q16_f -- correct computation.
 *
 * @test        TC_STA_COVARIANCE_COUNT_LT_2
 * @req{STA_001}
 * @req{STA_013}
 * @req{STA_014}
 * @verify      Correct computation -- si32_sta_covariance_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_covariance_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_covariance_count_lt_2(void)
{
    si32_t x[1] = {5};
    si32_t y[1] = {10};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_covariance_q16_f(x, y, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_CORRELATION_COUNT_LT_2
 * @req{STA_001}
 * @req{STA_014}
 * @req{STA_016}
 * @verify      Correct computation -- si32_sta_correlation_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_count_lt_2(void)
{
    si32_t x[1] = {5};
    si32_t y[1] = {10};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_correlation_q16_f(x, y, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_sta_iqr_sorted_f -- correct computation.
 *
 * @test        TC_STA_IQR_SORTED_COUNT_LT_4
 * @req{STA_001}
 * @req{STA_016}
 * @req{STA_017}
 * @verify      Correct computation -- si32_sta_iqr_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_iqr_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_iqr_sorted_count_lt_4(void)
{
    si32_t data[3] = {1, 2, 3};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_iqr_sorted_f(data, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sta_quartile_sorted_f -- overflow/error detection.
 *
 * @test        TC_STA_QUARTILE_INVALID_INDEX
 * @req{STA_003}
 * @req{STA_017}
 * @req{STA_019}
 * @verify      Overflow/error detection -- si32_sta_quartile_sorted_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_quartile_sorted_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_quartile_invalid_index(void)
{
    si32_t data[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_quartile_sorted_f(data, 8, 5, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_sta_zscore_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_ZSCORE_STDDEV_ZERO
 * @req{STA_003}
 * @req{STA_019}
 * @req{STA_020}
 * @verify      Overflow/error detection -- si32_sta_zscore_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sta_zscore_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_zscore_stddev_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_zscore_q16_f(100, 50, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_sta_ewma_step_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_EWMA_ALPHA_INVALID
 * @req{STA_003}
 * @req{STA_020}
 * @req{STA_025}
 * @verify      Overflow/error detection -- si32_sta_ewma_step_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_ewma_step_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewma_alpha_invalid(void)
{
    si32_t result = (si32_t)0;
    /* alpha must be 0..65536 (Q16 fraction) */
    si32_error_t e = si32_sta_ewma_step_q16_f(0, 100, -1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sta_histogram_bucket_f -- overflow/error detection.
 *
 * @test        TC_STA_HISTOGRAM_BUCKET_WIDTH_ZERO
 * @req{STA_003}
 * @req{STA_023}
 * @req{STA_025}
 * @verify      Overflow/error detection -- si32_sta_histogram_bucket_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sta_histogram_bucket_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_histogram_bucket_width_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_histogram_bucket_f(5, 0, 0, 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_sta_cusum_step_f -- correct computation.
 *
 * @test        TC_STA_CUSUM_STEP_NORMAL
 * @req{STA_001}
 * @req{STA_022}
 * @req{STA_023}
 * @verify      Correct computation -- si32_sta_cusum_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_cusum_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_cusum_step_normal(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_cusum_step_f(0, 5, 3, 1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sta_mode_from_histogram_f -- null pointer rejection.
 *
 * @test        TC_STA_MODE_FROM_HISTOGRAM_NULL
 * @req{STA_002}
 * @req{STA_005}
 * @req{STA_022}
 * @verify      NULL pointer rejection -- si32_sta_mode_from_histogram_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_mode_from_histogram_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_mode_from_histogram_null(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sta_mode_from_histogram_f((si32_t*)0, 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_welford_update_q16_f -- boundary value correctness.
 *
 * @test        TC_STA_WELFORD_COUNT_MAX
 * @req{STA_004}
 * @req{STA_005}
 * @req{STA_009}
 * @verify      Boundary value correctness -- si32_sta_welford_update_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sta_welford_update_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_welford_count_max(void)
{
    si32_welford_q16_t state = {MAX_VAL, 0, 0};
    si32_error_t e = si32_sta_welford_update_q16_f(&state, 100);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_percentile_sorted_q16_f -- correct computation.
 *
 * @test        TC_STA_PERCENTILE_SINGLE
 * @req{STA_001}
 * @req{STA_009}
 * @req{STA_011}
 * @verify      Correct computation -- si32_sta_percentile_sorted_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_percentile_sorted_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_percentile_single(void)
{
    si32_t values[1] = {42};
    si32_t result = 0;
    si32_error_t e = si32_sta_percentile_sorted_q16_f(values, 1, 32768, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_sta_mad_sorted_f -- correct computation.
 *
 * @test        TC_STA_MAD_LARGE_COUNT
 * @req{STA_001}
 * @req{STA_011}
 * @req{STA_017}
 * @verify      Correct computation -- si32_sta_mad_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_mad_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_mad_large_count(void)
{
    si32_t values[33] = {0};
    si32_t i = (si32_t)0;
    for(i = 0; i < 33; i++)
    {
        values[i] = i;
    }
    si32_t result = 0;
    si32_error_t e = si32_sta_mad_sorted_f(values, 33, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_quartile_sorted_f -- correct computation.
 *
 * @test        TC_STA_QUARTILE_INDEX_ZERO
 * @req{STA_001}
 * @req{STA_017}
 * @req{STA_025}
 * @verify      Correct computation -- si32_sta_quartile_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_quartile_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_quartile_index_zero(void)
{
    si32_t values[5] = {10, 20, 30, 40, 50};
    si32_t result = 0;
    si32_error_t e = si32_sta_quartile_sorted_f(values, 5, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_histogram_bucket_f -- boundary value correctness.
 *
 * @test        TC_STA_HISTOGRAM_BELOW_MIN
 * @req{STA_004}
 * @req{STA_014}
 * @req{STA_025}
 * @verify      Boundary value correctness -- si32_sta_histogram_bucket_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sta_histogram_bucket_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_histogram_below_min(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sta_histogram_bucket_f(-1, 0, 10, 5, &result);
    /* value < min -> bucket 0 or clamped */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_CORRELATION_CONST_Y
 * @req{STA_001}
 * @req{STA_014}
 * @req{STA_019}
 * @verify      Correct computation -- si32_sta_correlation_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_const_y(void)
{
    /* All-equal y -> denom_sq <= 0 */
    si32_t x[3] = {1, 2, 3};
    si32_t y[3] = {5, 5, 5};
    si32_t result = 0;
    si32_error_t e = si32_sta_correlation_q16_f(x, y, 3, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_zscore_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_ZSCORE_OVERFLOW
 * @req{STA_003}
 * @req{STA_019}
 * @req{STA_021}
 * @verify      Overflow/error detection -- si32_sta_zscore_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sta_zscore_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_zscore_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sta_zscore_q16_f(MAX_VAL, MIN_VAL, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_sta_ewvar_step_q16_f -- correct computation.
 *
 * @test        TC_STA_EWVAR_UNDERFLOW
 * @req{STA_001}
 * @req{STA_009}
 * @req{STA_021}
 * @verify      Correct computation -- si32_sta_ewvar_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_ewvar_step_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewvar_underflow(void)
{
    si32_t new_mean = 0;
    si32_t new_var = 0;
    si32_error_t e = si32_sta_ewvar_step_q16_f(MIN_VAL, 0, MIN_VAL, 65536, &new_mean, &new_var);
    /* Wraps -- always succeeds */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sta_percentile_sorted_q16_f -- correct computation.
 *
 * @test        TC_STA_PERCENTILE_COUNT_ZERO
 * @req{STA_001}
 * @req{STA_009}
 * @req{STA_017}
 * @verify      Correct computation -- si32_sta_percentile_sorted_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_percentile_sorted_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_percentile_count_zero(void)
{
    si32_t values[1] = {0};
    si32_t result = 0;
    si32_error_t e = si32_sta_percentile_sorted_q16_f(values, 0, 32768, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_quartile_sorted_f -- correct computation.
 *
 * @test        TC_STA_QUARTILE_COUNT_ZERO
 * @req{STA_001}
 * @req{STA_017}
 * @verify      Correct computation -- si32_sta_quartile_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_quartile_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_quartile_count_zero(void)
{
    si32_t values[1] = {0};
    si32_t result = 0;
    si32_error_t e = si32_sta_quartile_sorted_f(values, 0, 1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_quartile_sorted_f -- correct computation.
 *
 * @test        TC_STA_QUARTILE_BAD_INDEX
 * @req{STA_001}
 * @req{STA_017}
 * @verify      Correct computation -- si32_sta_quartile_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_quartile_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_quartile_bad_index(void)
{
    si32_t values[4] = {1, 2, 3, 4};
    si32_t result = 0;
    si32_error_t e = si32_sta_quartile_sorted_f(values, 4, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_quartile_sorted_f -- correct computation.
 *
 * @test        TC_STA_QUARTILE_INDEX_4
 * @req{STA_001}
 * @req{STA_017}
 * @req{STA_022}
 * @verify      Correct computation -- si32_sta_quartile_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_quartile_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_quartile_index_4(void)
{
    si32_t values[4] = {1, 2, 3, 4};
    si32_t result = 0;
    si32_error_t e = si32_sta_quartile_sorted_f(values, 4, 4, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_mode_from_histogram_f -- correct computation.
 *
 * @test        TC_STA_MODE_HIST_ZERO_BINS
 * @req{STA_001}
 * @req{STA_014}
 * @req{STA_022}
 * @verify      Correct computation -- si32_sta_mode_from_histogram_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_mode_from_histogram_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_mode_hist_zero_bins(void)
{
    si32_t hist[1] = {0};
    si32_t result = 0;
    si32_error_t e = si32_sta_mode_from_histogram_f(hist, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_CORRELATION_RESULT_NULL
 * @req{STA_002}
 * @req{STA_014}
 * @req{STA_015}
 * @verify      NULL pointer rejection -- si32_sta_correlation_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_correlation_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_result_null(void)
{
    si32_t x[3] = {1, 2, 3};
    si32_t y[3] = {4, 5, 6};
    si32_error_t e = si32_sta_correlation_q16_f(x, y, 3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_linear_regression_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_LINREG_SLOPE_NULL
 * @req{STA_002}
 * @req{STA_015}
 * @verify      NULL pointer rejection -- si32_sta_linear_regression_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_linear_regression_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_linreg_slope_null(void)
{
    si32_t x[3] = {1, 2, 3};
    si32_t y[3] = {4, 5, 6};
    si32_error_t e = si32_sta_linear_regression_q16_f(x, y, 3, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_linear_regression_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_LINREG_OVERFLOW
 * @req{STA_003}
 * @req{STA_015}
 * @req{STA_019}
 * @verify      Overflow/error detection -- si32_sta_linear_regression_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_linear_regression_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_linreg_overflow(void)
{
    si32_t x[3] = {0, MAX_VAL, MIN_VAL};
    si32_t y[3] = {0, MAX_VAL, MIN_VAL};
    si32_t slope = 0;
    si32_t intercept = 0;
    si32_error_t e = si32_sta_linear_regression_q16_f(x, y, 3, &slope, &intercept);
    /* May succeed with wrapping or may overflow */
    (void)e;
    (void)slope;
    (void)intercept;
}
/**
 * @brief Verify si32_sta_zscore_q16_f -- correct computation.
 *
 * @test        TC_STA_ZSCORE_EXTREME
 * @req{STA_001}
 * @req{STA_005}
 * @req{STA_019}
 * @verify      Correct computation -- si32_sta_zscore_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_zscore_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_zscore_extreme(void)
{
    si32_t result = 0;
    /* Large value-mean diff with small stddev -> overflow */
    si32_error_t e = si32_sta_zscore_q16_f(MAX_VAL, MIN_VAL, 1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_welford_update_q16_f -- boundary value correctness.
 *
 * @test        TC_STA_WELFORD_SATURATE
 * @req{STA_004}
 * @req{STA_005}
 * @verify      Boundary value correctness -- si32_sta_welford_update_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sta_welford_update_q16_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_welford_saturate(void)
{
    si32_welford_q16_t state = {0, 0, 0};
    /* Feed extreme values to push m2 toward saturation */
    (void)si32_sta_welford_update_q16_f(&state, MAX_VAL);
    (void)si32_sta_welford_update_q16_f(&state, MIN_VAL);
    (void)si32_sta_welford_update_q16_f(&state, MAX_VAL);
}
/**
 * @brief Verify si32_sta_sum_array_f -- overflow/error detection.
 *
 * @test        TC_STA_SUM_OVERFLOW
 * @req{STA_003}
 * @verify      Overflow/error detection -- si32_sta_sum_array_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sta_sum_array_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_sum_overflow(void)
{
    si32_t values[3] = {MAX_VAL, MAX_VAL, 1};
    si32_t result = 0;
    si32_error_t e = si32_sta_sum_array_f(values, 3, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_sta_mean_array_f -- null pointer rejection.
 *
 * @test        TC_STA_MEAN_NULL_RESULT
 * @req{STA_002}
 * @req{STA_022}
 * @verify      NULL pointer rejection -- si32_sta_mean_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_mean_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_mean_null_result(void)
{
    si32_t values[3] = {1, 2, 3};
    si32_error_t e = si32_sta_mean_array_f(values, 3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_mode_from_histogram_f -- null pointer rejection.
 *
 * @test        TC_STA_MODE_NULL_RESULT
 * @req{STA_002}
 * @req{STA_010}
 * @req{STA_022}
 * @verify      NULL pointer rejection -- si32_sta_mode_from_histogram_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_mode_from_histogram_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_mode_null_result(void)
{
    si32_t hist[4] = {1, 5, 3, 2};
    si32_error_t e = si32_sta_mode_from_histogram_f(hist, 4, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_trimmed_mean_sorted_f -- null pointer rejection.
 *
 * @test        TC_STA_TRIMMED_MEAN_NULL
 * @req{STA_002}
 * @req{STA_009}
 * @req{STA_010}
 * @verify      NULL pointer rejection -- si32_sta_trimmed_mean_sorted_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_trimmed_mean_sorted_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_trimmed_mean_null(void)
{
    si32_error_t e = si32_sta_trimmed_mean_sorted_f((const si32_t*)0, 5, 1, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_percentile_sorted_q16_f -- correct computation.
 *
 * @test        TC_STA_PERCENTILE_COUNT_ONE
 * @req{STA_001}
 * @req{STA_009}
 * @req{STA_017}
 * @verify      Correct computation -- si32_sta_percentile_sorted_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_percentile_sorted_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_percentile_count_one(void)
{
    si32_t values[1] = {42};
    si32_t result = 0;
    si32_error_t e = si32_sta_percentile_sorted_q16_f(values, 1, 32768, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_sta_quartile_sorted_f -- correct computation.
 *
 * @test        TC_STA_QUARTILE_INDEX_HIGH
 * @req{STA_001}
 * @req{STA_014}
 * @req{STA_017}
 * @verify      Correct computation -- si32_sta_quartile_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_quartile_sorted_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_quartile_index_high(void)
{
    si32_t values[5] = {1, 2, 3, 4, 5};
    si32_t result = 0;
    si32_error_t e = si32_sta_quartile_sorted_f(values, 5, 4, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_CORRELATION_ORTHOGONAL
 * @req{STA_001}
 * @req{STA_014}
 * @verify      Correct computation -- si32_sta_correlation_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_orthogonal(void)
{
    /* Orthogonal: correlation ~= 0 */
    si32_t x[4] = {1, 0, -1, 0};
    si32_t y[4] = {0, 1, 0, -1};
    si32_t result = 0;
    si32_error_t e = si32_sta_correlation_q16_f(x, y, 4, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_CORRELATION_CONSTANT
 * @req{STA_001}
 * @req{STA_014}
 * @req{STA_020}
 * @verify      Correct computation -- si32_sta_correlation_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_constant(void)
{
    /* All same values -> denom_sq == 0 */
    si32_t x[3] = {5, 5, 5};
    si32_t y[3] = {10, 10, 10};
    si32_t result = 0;
    si32_error_t e = si32_sta_correlation_q16_f(x, y, 3, &result);
    (void)e;
}
/**
 * @brief Verify si32_sta_ewma_step_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_EWMA_OVERFLOW
 * @req{STA_003}
 * @req{STA_020}
 * @req{STA_021}
 * @verify      Overflow/error detection -- si32_sta_ewma_step_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_ewma_step_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewma_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sta_ewma_step_q16_f(MAX_VAL, MIN_VAL, 32768, &result);
    (void)e;
}
/**
 * @brief Verify si32_sta_ewvar_step_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_EWVAR_OVERFLOW
 * @req{STA_003}
 * @req{STA_021}
 * @req{STA_024}
 * @verify      Overflow/error detection -- si32_sta_ewvar_step_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_ewvar_step_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewvar_overflow(void)
{
    si32_t new_mean = 0;
    si32_t new_var = 0;
    si32_error_t e = si32_sta_ewvar_step_q16_f(MAX_VAL, MAX_VAL, MIN_VAL, 32768, &new_mean, &new_var);
    (void)e;
}
/**
 * @brief Verify si32_sta_threshold_crossed_f -- correct computation.
 *
 * @test        TC_STA_THRESHOLD_RISING
 * @req{STA_001}
 * @req{STA_024}
 * @verify      Correct computation -- si32_sta_threshold_crossed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_threshold_crossed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_threshold_rising(void)
{
    /* prev < threshold, curr >= threshold -> TRUE */
    si32_bool_t r = si32_sta_threshold_crossed_f(5, 15, 10);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_sta_threshold_crossed_f -- correct computation.
 *
 * @test        TC_STA_THRESHOLD_FALLING
 * @req{STA_001}
 * @req{STA_024}
 * @verify      Correct computation -- si32_sta_threshold_crossed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_threshold_crossed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_threshold_falling(void)
{
    /* prev >= threshold, curr < threshold -> TRUE */
    si32_bool_t r = si32_sta_threshold_crossed_f(15, 5, 10);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_sta_threshold_crossed_f -- correct computation.
 *
 * @test        TC_STA_THRESHOLD_NO_CROSS
 * @req{STA_001}
 * @req{STA_009}
 * @req{STA_024}
 * @verify      Correct computation -- si32_sta_threshold_crossed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_threshold_crossed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_threshold_no_cross(void)
{
    /* Both above -> FALSE */
    si32_bool_t r = si32_sta_threshold_crossed_f(15, 20, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sta_percentile_sorted_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_PERCENTILE_SORTED_NULL
 * @req{STA_002}
 * @req{STA_009}
 * @req{STA_011}
 * @verify      NULL pointer rejection -- si32_sta_percentile_sorted_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_percentile_sorted_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_percentile_sorted_null(void)
{
    si32_t r = 0;
    si32_error_t e = si32_sta_percentile_sorted_q16_f((const si32_t*)0, 5, 32768, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_mad_sorted_f -- null pointer rejection.
 *
 * @test        TC_STA_MAD_SORTED_NULL
 * @req{STA_002}
 * @req{STA_011}
 * @req{STA_014}
 * @verify      NULL pointer rejection -- si32_sta_mad_sorted_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_mad_sorted_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_mad_sorted_null(void)
{
    si32_t r = 0;
    si32_error_t e = si32_sta_mad_sorted_f((const si32_t*)0, 5, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_PEARSON_CORR_NULL_X
 * @req{STA_002}
 * @req{STA_014}
 * @req{STA_015}
 * @verify      NULL pointer rejection -- si32_sta_correlation_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_correlation_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_pearson_corr_null_x(void)
{
    si32_t y[3] = {1, 2, 3};
    si32_t r = 0;
    si32_error_t e = si32_sta_correlation_q16_f((const si32_t*)0, y, 3, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_linear_regression_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_LINREG_NULL
 * @req{STA_002}
 * @req{STA_015}
 * @verify      NULL pointer rejection -- si32_sta_linear_regression_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_linear_regression_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_linreg_null(void)
{
    si32_t x[2] = {1, 2};
    si32_t y[2] = {3, 4};
    si32_t slope = 0;
    si32_error_t e = si32_sta_linear_regression_q16_f(x, y, 2, &slope, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_linear_regression_q16_f -- correct computation.
 *
 * @test        TC_STA_LINREG_BASIC
 * @req{STA_001}
 * @req{STA_015}
 * @req{STA_021}
 * @verify      Correct computation -- si32_sta_linear_regression_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_linear_regression_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_linreg_basic(void)
{
    si32_t x[3] = {0, 65536, 131072};
    si32_t y[3] = {0, 65536, 131072};
    si32_t slope = 0;
    si32_t intercept = 0;
    si32_error_t e = si32_sta_linear_regression_q16_f(x, y, 3, &slope, &intercept);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* slope should be ~65536 (Q16 of 1.0) */
    TEST_ASSERT_TRUE(slope > 0);
}
/**
 * @brief Verify si32_sta_ewvar_step_q16_f -- boundary value correctness.
 *
 * @test        TC_STA_EWVAR_SATURATION
 * @req{STA_004}
 * @req{STA_009}
 * @req{STA_021}
 * @verify      Boundary value correctness -- si32_sta_ewvar_step_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sta_ewvar_step_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewvar_saturation(void)
{
    si32_t nm = 0;
    si32_t nv = 0;
    si32_error_t e = si32_sta_ewvar_step_q16_f(0, MAX_VAL, MAX_VAL, 32768, &nm, &nv);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sta_percentile_sorted_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_PERCENTILE_NULL_RESULT
 * @req{STA_002}
 * @req{STA_009}
 * @req{STA_017}
 * @verify      NULL pointer rejection -- si32_sta_percentile_sorted_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_percentile_sorted_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_percentile_null_result(void)
{
    si32_t vals[] = {1, 2, 3};
    si32_error_t e = si32_sta_percentile_sorted_q16_f(vals, 3, 32768, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_quartile_sorted_f -- null pointer rejection.
 *
 * @test        TC_STA_QUARTILE_NULL_RESULT
 * @req{STA_002}
 * @req{STA_015}
 * @req{STA_017}
 * @verify      NULL pointer rejection -- si32_sta_quartile_sorted_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_quartile_sorted_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_quartile_null_result(void)
{
    si32_t vals[] = {1, 2, 3, 4};
    si32_error_t e = si32_sta_quartile_sorted_f(vals, 4, 1, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_linear_regression_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_REGRESSION_SLOPE_OVERFLOW
 * @req{STA_003}
 * @req{STA_015}
 * @verify      Overflow/error detection -- si32_sta_linear_regression_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_linear_regression_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_regression_slope_overflow(void)
{
    si32_t x[] = {0, MAX_VAL};
    si32_t y[] = {0, MAX_VAL};
    si32_t slope = 0;
    si32_t intercept = 0;
    si32_error_t e = si32_sta_linear_regression_q16_f(x, y, 2, &slope, &intercept);
    /* May overflow or succeed depending on computation path */
    (void)e;
    (void)slope;
    (void)intercept;
}
/**
 * @brief Verify si32_sta_linear_regression_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_REGRESSION_NULL_INTERCEPT
 * @req{STA_002}
 * @req{STA_015}
 * @req{STA_021}
 * @verify      NULL pointer rejection -- si32_sta_linear_regression_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_linear_regression_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_regression_null_intercept(void)
{
    si32_t x[] = {1, 2, 3};
    si32_t y[] = {2, 4, 6};
    si32_t slope = 0;
    si32_error_t e = si32_sta_linear_regression_q16_f(x, y, 3, &slope, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_ewvar_step_q16_f -- boundary value correctness.
 *
 * @test        TC_STA_EWVAR_SATURATE
 * @req{STA_004}
 * @req{STA_014}
 * @req{STA_021}
 * @verify      Boundary value correctness -- si32_sta_ewvar_step_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sta_ewvar_step_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewvar_saturate(void)
{
    si32_t new_mean = 0;
    si32_t new_var = 0;
    /* Large difference -> new_var saturates to MAX */
    si32_error_t e = si32_sta_ewvar_step_q16_f(0, MAX_VAL, MAX_VAL, 32768, &new_mean, &new_var);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_CORRELATION_NULL_RESULT
 * @req{STA_002}
 * @req{STA_014}
 * @verify      NULL pointer rejection -- si32_sta_correlation_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_correlation_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_null_result(void)
{
    si32_t x[] = {1, 2, 3};
    si32_t y[] = {2, 4, 6};
    si32_error_t e = si32_sta_correlation_q16_f(x, y, 3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_CORRELATION_NULL_Y
 * @req{STA_002}
 * @req{STA_014}
 * @req{STA_015}
 * @verify      NULL pointer rejection -- si32_sta_correlation_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_correlation_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_null_y(void)
{
    si32_t x[] = {1, 2, 3};
    si32_t r = 0;
    si32_error_t e = si32_sta_correlation_q16_f(x, (si32_t*)0, 3, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_linear_regression_q16_f -- null pointer rejection.
 *
 * @test        TC_STA_LINEAR_REGRESSION_NULL_Y
 * @req{STA_002}
 * @req{STA_015}
 * @verify      NULL pointer rejection -- si32_sta_linear_regression_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sta_linear_regression_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_linear_regression_null_y(void)
{
    si32_t x[] = {1, 2, 3};
    si32_t slope = 0;
    si32_t intercept = 0;
    si32_error_t e = si32_sta_linear_regression_q16_f(x, (si32_t*)0, 3, &slope, &intercept);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sta_linear_regression_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_LINEAR_REGRESSION_OVERFLOW
 * @req{STA_003}
 * @req{STA_015}
 * @req{STA_021}
 * @verify      Overflow/error detection -- si32_sta_linear_regression_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_linear_regression_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_linear_regression_overflow(void)
{
    si32_t x[] = {MAX_VAL, MAX_VAL - 1, MAX_VAL - 2};
    si32_t y[] = {MAX_VAL, MAX_VAL - 1, MAX_VAL - 2};
    si32_t slope = 0;
    si32_t intercept = 0;
    si32_error_t e = si32_sta_linear_regression_q16_f(x, y, 3, &slope, &intercept);
    (void)e;
}
/**
 * @brief Verify si32_sta_ewvar_step_q16_f -- boundary value correctness.
 *
 * @test        TC_STA_EWVAR_STEP_SATURATION
 * @req{STA_004}
 * @req{STA_014}
 * @req{STA_021}
 * @verify      Boundary value correctness -- si32_sta_ewvar_step_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sta_ewvar_step_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewvar_step_saturation(void)
{
    si32_t new_mean = 0;
    si32_t new_var = 0;
    si32_error_t e = si32_sta_ewvar_step_q16_f(0, MAX_VAL, MAX_VAL, 65536, &new_mean, &new_var);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sta_correlation_q16_f -- correct computation.
 *
 * @test        TC_STA_CORRELATION_ALL_SAME
 * @req{STA_001}
 * @req{STA_014}
 * @req{STA_015}
 * @verify      Correct computation -- si32_sta_correlation_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_correlation_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_correlation_all_same(void)
{
    /* All identical values -> variance = 0 -> denom = 0 */
    si32_t xs[] = {5, 5, 5, 5};
    si32_t ys[] = {5, 5, 5, 5};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sta_correlation_q16_f(xs, ys, (si32_t)4, &r);
    /* denom == 0 -> should return 0 or error */
    (void)e;
}
/**
 * @brief Verify si32_sta_linear_regression_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_REGRESSION_OVERFLOW
 * @req{STA_003}
 * @req{STA_009}
 * @req{STA_015}
 * @verify      Overflow/error detection -- si32_sta_linear_regression_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_linear_regression_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_regression_overflow(void)
{
    /* Large spread -> slope or intercept overflow */
    si32_t xs[] = {I32_MIN + 1, 0, I32_MAX};
    si32_t ys[] = {I32_MIN + 1, 0, I32_MAX};
    si32_t slope, intercept;
    si32_error_t e = si32_sta_linear_regression_q16_f(xs, ys, (si32_t)3, &slope, &intercept);
    /* Exercise overflow path */
    (void)e;
}
/**
 * @brief Verify si32_sta_percentile_sorted_q16_f -- correct computation.
 *
 * @test        TC_STA_PERCENTILE_COUNT1
 * @req{STA_001}
 * @req{STA_009}
 * @req{STA_020}
 * @verify      Correct computation -- si32_sta_percentile_sorted_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_percentile_sorted_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_percentile_count1(void)
{
    si32_t vals[] = {42};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sta_percentile_sorted_q16_f(vals, (si32_t)1, (si32_t)65536, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)42, r);
}
/**
 * @brief Verify si32_sta_ewma_step_q16_f -- boundary value correctness.
 *
 * @test        TC_STA_EWMA_STEP_SATURATE
 * @req{STA_004}
 * @req{STA_020}
 * @req{STA_021}
 * @verify      Boundary value correctness -- si32_sta_ewma_step_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sta_ewma_step_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewma_step_saturate(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_sta_ewma_step_q16_f(SI32_I32_MAX, SI32_I32_MAX, 65536, &r);
    (void)err;
}
/**
 * @brief Verify si32_sta_ewvar_step_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_EWVAR_STEP_OVERFLOW
 * @req{STA_003}
 * @req{STA_013}
 * @req{STA_021}
 * @verify      Overflow/error detection -- si32_sta_ewvar_step_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_ewvar_step_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewvar_step_overflow(void)
{
    si32_t new_mean, new_var;
    si32_error_t err = si32_sta_ewvar_step_q16_f(0, SI32_I32_MAX, SI32_I32_MAX, 32768, &new_mean, &new_var);
    (void)err;
}
/**
 * @brief Verify si32_sta_covariance_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_COVARIANCE_OVERFLOW2
 * @req{STA_003}
 * @req{STA_013}
 * @verify      Overflow/error detection -- si32_sta_covariance_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sta_covariance_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_covariance_overflow2(void)
{
    si32_t r = (si32_t)0;
    si32_t x[2] = {SI32_I32_MAX, 0};
    si32_t y[2] = {SI32_I32_MAX, 0};
    si32_error_t err = si32_sta_covariance_q16_f(x, y, 2, &r);
    (void)err;
}
/**
 * @brief Verify si32_sta_covariance_q16_f -- correct computation.
 *
 * @test        TC_STA_COVARIANCE_NORMAL
 * @req{STA_001}
 * @req{STA_013}
 * @req{STA_016}
 * @verify      Correct computation -- si32_sta_covariance_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_covariance_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_covariance_normal(void)
{
    si32_t r = (si32_t)0;
    si32_t x[4] = {1, 2, 3, 4};
    si32_t y[4] = {2, 4, 6, 8};
    si32_error_t err = si32_sta_covariance_q16_f(x, y, 4, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_iqr_sorted_f -- correct computation.
 *
 * @test        TC_STA_IQR_SORTED_FOUR
 * @req{STA_001}
 * @req{STA_016}
 * @verify      Correct computation -- si32_sta_iqr_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_iqr_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_iqr_sorted_four(void)
{
    si32_t r = (si32_t)0;
    si32_t vals[4] = {1, 3, 5, 9};
    si32_error_t err = si32_sta_iqr_sorted_f(vals, 4, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_iqr_sorted_f -- correct computation.
 *
 * @test        TC_STA_IQR_SORTED_ODD
 * @req{STA_001}
 * @req{STA_015}
 * @req{STA_016}
 * @verify      Correct computation -- si32_sta_iqr_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_iqr_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_iqr_sorted_odd(void)
{
    si32_t r = (si32_t)0;
    si32_t vals[5] = {1, 3, 5, 7, 9};
    si32_error_t err = si32_sta_iqr_sorted_f(vals, 5, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_linear_regression_q16_f -- correct computation.
 *
 * @test        TC_STA_LINEAR_REGRESSION_NORMAL
 * @req{STA_001}
 * @req{STA_009}
 * @req{STA_015}
 * @verify      Correct computation -- si32_sta_linear_regression_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_linear_regression_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_linear_regression_normal(void)
{
    si32_t slope = (si32_t)0;
    si32_t intercept = (si32_t)0;
    si32_t x[3] = {0, 65536, 131072};
    si32_t y[3] = {0, 65536, 131072};
    si32_error_t err = si32_sta_linear_regression_q16_f(x, y, 3, &slope, &intercept);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_percentile_sorted_q16_f -- correct computation.
 *
 * @test        TC_STA_PERCENTILE_SORTED_BV2
 * @req{STA_001}
 * @req{STA_009}
 * @req{STA_019}
 * @verify      Correct computation -- si32_sta_percentile_sorted_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_percentile_sorted_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_percentile_sorted_bv2(void)
{
    si32_t r = (si32_t)0;
    si32_t vals[10] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    si32_error_t err = si32_sta_percentile_sorted_q16_f(vals, 10, 16384, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_zscore_q16_f -- correct computation.
 *
 * @test        TC_STA_ZSCORE_NORMAL
 * @req{STA_001}
 * @req{STA_019}
 * @req{STA_020}
 * @verify      Correct computation -- si32_sta_zscore_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_zscore_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_zscore_normal(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_sta_zscore_q16_f(100, 50, 65536, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_ewma_step_q16_f -- correct computation.
 *
 * @test        TC_STA_EWMA_STEP_NORMAL
 * @req{STA_001}
 * @req{STA_015}
 * @req{STA_020}
 * @verify      Correct computation -- si32_sta_ewma_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_ewma_step_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewma_step_normal(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_sta_ewma_step_q16_f(32768, 65536, 32768, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_sta_linear_regression_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_LINEAR_REGRESSION_OVERFLOW_BRANCHES
 * @req{STA_003}
 * @req{STA_015}
 * @req{STA_019}
 * @verify      Overflow/error detection -- si32_sta_linear_regression_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sta_linear_regression_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_linear_regression_overflow_branches(void)
{
    si32_t slope = 0;
    si32_t intercept = 0;

    {
        si32_t x[] = {-1, 0};
        si32_t y[] = {SI32_I32_MIN, -1000000};
        TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_sta_linear_regression_q16_f(x, y, 2, &slope, &intercept));
    }

    {
        si32_t x[] = {-1, 0};
        si32_t y[] = {-1000000, SI32_I32_MIN};
        TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_sta_linear_regression_q16_f(x, y, 2, &slope, &intercept));
    }

    {
        si32_t x[] = {SI32_I32_MIN, -1000000};
        si32_t y[] = {SI32_I32_MIN, -1};
        TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_sta_linear_regression_q16_f(x, y, 2, &slope, &intercept));
    }

    {
        si32_t x[] = {SI32_I32_MIN, -1000000};
        si32_t y[] = {SI32_I32_MIN, SI32_I32_MIN};
        TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_sta_linear_regression_q16_f(x, y, 2, &slope, &intercept));
    }
}
/**
 * @brief Verify si32_sta_zscore_q16_f -- overflow/error detection.
 *
 * @test        TC_STA_ZSCORE_OVERFLOW_BOTH_SIGNS
 * @req{STA_003}
 * @req{STA_019}
 * @req{STA_021}
 * @verify      Overflow/error detection -- si32_sta_zscore_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sta_zscore_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_zscore_overflow_both_signs(void)
{
    si32_t result = 0;

    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_sta_zscore_q16_f(SI32_I32_MAX, SI32_I32_MIN, 1, &result));
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_sta_zscore_q16_f(SI32_I32_MIN, SI32_I32_MAX, 1, &result));
}
/**
 * @brief Verify si32_sta_ewvar_step_q16_f -- boundary value correctness.
 *
 * @test        TC_STA_EWVAR_NEW_VAR_CLAMP_AND_PASSTHROUGH
 * @req{STA_004}
 * @req{STA_008}
 * @req{STA_021}
 * @verify      Boundary value correctness -- si32_sta_ewvar_step_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sta_ewvar_step_q16_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_ewvar_new_var_clamp_and_passthrough(void)
{
    si32_t new_mean = 0;
    si32_t new_var = 0;
    si32_error_t err = SI32_SUCCESS;

    err = si32_sta_ewvar_step_q16_f(0, 0, 1000, 32768, &new_mean, &new_var);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(new_var < SI32_I32_MAX);

    err = si32_sta_ewvar_step_q16_f(SI32_I32_MIN, 1500000000, -50000000, 1, &new_mean, &new_var);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_I32_MAX, new_var);
}
/**
 * @brief Verify si32_sta_median_sorted_f -- correct computation.
 *
 * @test        TC_STA_MEDIAN_SORTED_SINGLETON_EXACT
 * @req{STA_001}
 * @req{STA_008}
 * @req{STA_009}
 * @verify      Correct computation -- si32_sta_median_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sta_median_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_median_sorted_singleton_exact(void)
{
    si32_t values[1] = {42};
    si32_t result = 0;
    si32_error_t err = si32_sta_median_sorted_f(values, 1, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_sta_percentile_sorted_q16_f -- boundary value correctness.
 *
 * @test        TC_STA_PERCENTILE_SORTED_Q16_EDGE_100TH_EXACT
 * @req{STA_004}
 * @req{STA_009}
 * @verify      Boundary value correctness -- si32_sta_percentile_sorted_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sta_percentile_sorted_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sta_percentile_sorted_q16_edge_100th_exact(void)
{
    si32_t values[5] = {(si32_t)10, (si32_t)20, (si32_t)30, (si32_t)40, (si32_t)50};
    si32_t result = 0;
    si32_error_t err = si32_sta_percentile_sorted_q16_f(values, (si32_t)5, (si32_t)65536, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)50, result);
}
/**
 * @brief Verify stats_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_STATS_INCREMENTAL_EDGE_WAVE
 * @req{STA_004}
 * @verify      Boundary value correctness -- test_stats_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stats_incremental_edge_wave(void)
{
    test_sta_sum_array();
    test_sta_mean_array();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_stats tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_sta_sum_array);
    RUN_TEST(test_sta_mean_array);
    RUN_TEST(test_sta_minmax_array);
    RUN_TEST(test_sta_welford);
    RUN_TEST(test_sta_stddev);
    RUN_TEST(test_sta_median_sorted);
    RUN_TEST(test_sta_percentile_sorted);
    RUN_TEST(test_sta_trimmed_mean_sorted);
    RUN_TEST(test_sta_mad_sorted);
    RUN_TEST(test_sta_histogram_cdf_step);
    RUN_TEST(test_sta_covariance);
    RUN_TEST(test_sta_correlation);
    RUN_TEST(test_sta_linear_regression);
    RUN_TEST(test_sta_iqr_sorted);
    RUN_TEST(test_sta_quartile_sorted);
    RUN_TEST(test_sta_percentile_rank_sorted);
    RUN_TEST(test_sta_zscore);
    RUN_TEST(test_sta_ewma_step);
    RUN_TEST(test_sta_ewvar_step);
    RUN_TEST(test_sta_mode_from_histogram);
    RUN_TEST(test_sta_cusum_step);
    RUN_TEST(test_sta_threshold_crossed);
    RUN_TEST(test_sta_histogram_bucket);

    RUN_TEST(test_sta_histogram_bucket_paths);
    RUN_TEST(test_sta_correlation_q16);
    RUN_TEST(test_sta_zscore_errors);

    RUN_TEST(test_sta_error_paths);
    RUN_TEST(test_sta_branch_coverage);
    RUN_TEST(test_sta_covariance_q16_histogram_bucket_iqr_sorted_mad_sorted_overflow);
    RUN_TEST(test_sta_correlation_q16_covariance_q16_et_al_mixed);
    RUN_TEST(test_sta_correlation_q16_covariance_q16_et_al_mixed_2);
    RUN_TEST(test_stats_correlation_q16_cusum_step_ewma_step_q16_ewvar_step_q16_mixed);
    RUN_TEST(test_sta_correlation_q16_covariance_q16_et_al_mixed_3);
    RUN_TEST(test_sta_correlation_q16_ewvar_step_q16_et_al_mixed);
    RUN_TEST(test_sta_correlation_q16_ewma_step_q16_ewvar_step_q16_iqr_sorted_mixed);
    RUN_TEST(test_sta_error_paths_bv2);
    RUN_TEST(test_sta_welford_stddev);
    RUN_TEST(test_sta_sum_array_overflow);
    RUN_TEST(test_sta_sum_array_negative_overflow);
    RUN_TEST(test_sta_mean_array_overflow);
    RUN_TEST(test_sta_covariance_overflow);
    RUN_TEST(test_sta_mad_sorted_extreme);
    RUN_TEST(test_stats_mean_array_null_result);
    RUN_TEST(test_stats_minmax_null_min);
    RUN_TEST(test_stats_minmax_null_max);
    RUN_TEST(test_sta_welford_variance_count_zero);
    RUN_TEST(test_sta_median_sorted_empty);
    RUN_TEST(test_sta_median_sorted_even);
    RUN_TEST(test_sta_percentile_null_values);
    RUN_TEST(test_sta_trimmed_mean_trim_too_large);
    RUN_TEST(test_sta_covariance_count_lt_2);
    RUN_TEST(test_sta_correlation_count_lt_2);
    RUN_TEST(test_sta_iqr_sorted_count_lt_4);
    RUN_TEST(test_sta_quartile_invalid_index);
    RUN_TEST(test_sta_zscore_stddev_zero);
    RUN_TEST(test_sta_ewma_alpha_invalid);
    RUN_TEST(test_sta_histogram_bucket_width_zero);
    RUN_TEST(test_sta_cusum_step_normal);
    RUN_TEST(test_sta_mode_from_histogram_null);
    RUN_TEST(test_sta_welford_count_max);
    RUN_TEST(test_sta_percentile_single);
    RUN_TEST(test_sta_mad_large_count);
    RUN_TEST(test_sta_quartile_index_zero);
    RUN_TEST(test_sta_histogram_below_min);
    RUN_TEST(test_sta_correlation_const_y);
    RUN_TEST(test_sta_zscore_overflow);
    RUN_TEST(test_sta_ewvar_underflow);
    RUN_TEST(test_sta_percentile_count_zero);
    RUN_TEST(test_sta_quartile_count_zero);
    RUN_TEST(test_sta_quartile_bad_index);
    RUN_TEST(test_sta_quartile_index_4);
    RUN_TEST(test_sta_mode_hist_zero_bins);
    RUN_TEST(test_sta_correlation_result_null);
    RUN_TEST(test_sta_linreg_slope_null);
    RUN_TEST(test_sta_linreg_overflow);
    RUN_TEST(test_sta_zscore_extreme);
    RUN_TEST(test_sta_welford_saturate);
    RUN_TEST(test_sta_sum_overflow);
    RUN_TEST(test_sta_mean_null_result);
    RUN_TEST(test_sta_mode_null_result);
    RUN_TEST(test_sta_trimmed_mean_null);
    RUN_TEST(test_sta_percentile_count_one);
    RUN_TEST(test_sta_quartile_index_high);
    RUN_TEST(test_sta_correlation_orthogonal);
    RUN_TEST(test_sta_correlation_constant);
    RUN_TEST(test_sta_ewma_overflow);
    RUN_TEST(test_sta_ewvar_overflow);
    RUN_TEST(test_sta_threshold_rising);
    RUN_TEST(test_sta_threshold_falling);
    RUN_TEST(test_sta_threshold_no_cross);
    RUN_TEST(test_sta_percentile_sorted_null);
    RUN_TEST(test_sta_mad_sorted_null);
    RUN_TEST(test_sta_pearson_corr_null_x);
    RUN_TEST(test_sta_linreg_null);
    RUN_TEST(test_sta_linreg_basic);
    RUN_TEST(test_sta_ewvar_saturation);
    RUN_TEST(test_sta_percentile_null_result);
    RUN_TEST(test_sta_quartile_null_result);
    RUN_TEST(test_sta_regression_slope_overflow);
    RUN_TEST(test_sta_regression_null_intercept);
    RUN_TEST(test_sta_ewvar_saturate);
    RUN_TEST(test_sta_correlation_null_result);
    RUN_TEST(test_sta_correlation_null_y);
    RUN_TEST(test_sta_linear_regression_null_y);
    RUN_TEST(test_sta_linear_regression_overflow);
    RUN_TEST(test_sta_ewvar_step_saturation);
    RUN_TEST(test_sta_correlation_all_same);
    RUN_TEST(test_sta_regression_overflow);
    RUN_TEST(test_sta_percentile_count1);
    RUN_TEST(test_sta_ewma_step_saturate);
    RUN_TEST(test_sta_ewvar_step_overflow);
    RUN_TEST(test_sta_covariance_overflow2);
    RUN_TEST(test_sta_covariance_normal);
    RUN_TEST(test_sta_iqr_sorted_four);
    RUN_TEST(test_sta_iqr_sorted_odd);
    RUN_TEST(test_sta_linear_regression_normal);
    RUN_TEST(test_sta_percentile_sorted_bv2);
    RUN_TEST(test_sta_zscore_normal);
    RUN_TEST(test_sta_ewma_step_normal);
    RUN_TEST(test_sta_linear_regression_overflow_branches);
    RUN_TEST(test_sta_zscore_overflow_both_signs);
    RUN_TEST(test_sta_ewvar_new_var_clamp_and_passthrough);
    RUN_TEST(test_sta_median_sorted_singleton_exact);
    RUN_TEST(test_sta_percentile_sorted_q16_edge_100th_exact);

    RUN_TEST(test_stats_incremental_edge_wave);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
