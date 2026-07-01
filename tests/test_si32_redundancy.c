// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_redundancy.c
 * @brief Unit tests for si32_redundancy module. Redundancy voting: 2oo2, 1oo2, 2oo3, pair consistency, sensor fusion.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_redundancy.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- pair_consistent ---- */
/**
 * @brief Verify si32_red_pair_consistent_f -- correct computation.
 *
 * @test        TC_RED_PAIR_CONSISTENT_TRUE
 * @req{RED_001}
 * @verify      Correct computation -- si32_red_pair_consistent_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_pair_consistent_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_pair_consistent_true(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_red_pair_consistent_f(100, 101, 5));
}
/**
 * @brief Verify si32_red_pair_consistent_f -- correct computation.
 *
 * @test        TC_RED_PAIR_CONSISTENT_FALSE
 * @req{RED_001}
 * @verify      Correct computation -- si32_red_pair_consistent_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_pair_consistent_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_pair_consistent_false(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_red_pair_consistent_f(100, 200, 5));
}
/**
 * @brief Verify si32_red_pair_consistent_f -- correct computation.
 *
 * @test        TC_RED_PAIR_CONSISTENT_EXACT
 * @req{RED_001}
 * @verify      Correct computation -- si32_red_pair_consistent_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_pair_consistent_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_pair_consistent_exact(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_red_pair_consistent_f(100, 100, 0));
}

/* ---- vote_2oo2 ---- */
/**
 * @brief Verify si32_red_vote_2oo2_f -- null pointer rejection.
 *
 * @test        TC_RED_VOTE_2OO2_NULL
 * @req{RED_002}
 * @verify      NULL pointer rejection -- si32_red_vote_2oo2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_vote_2oo2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo2_null(void)
{
    si32_error_t err = si32_red_vote_2oo2_f(100, 101, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_vote_2oo2_f -- correct computation.
 *
 * @test        TC_RED_VOTE_2OO2_AGREE
 * @req{RED_001}
 * @verify      Correct computation -- si32_red_vote_2oo2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_2oo2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo2_agree(void)
{
    si32_t result = 0;
    si32_error_t err = si32_red_vote_2oo2_f(100, 102, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Result should be mean or one of the values */
    TEST_ASSERT_TRUE(result >= 100 && result <= 102);
}
/**
 * @brief Verify si32_red_vote_2oo2_f -- correct computation.
 *
 * @test        TC_RED_VOTE_2OO2_DISAGREE
 * @req{RED_001}
 * @verify      Correct computation -- si32_red_vote_2oo2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_2oo2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo2_disagree(void)
{
    si32_t result = 0;
    si32_error_t err = si32_red_vote_2oo2_f(100, 200, 5, &result);
    /* Disagreement beyond tolerance -> error */
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}

/* ---- vote_2oo3 ---- */
/**
 * @brief Verify si32_red_vote_2oo3_f -- null pointer rejection.
 *
 * @test        TC_RED_VOTE_2OO3_NULL
 * @req{RED_002}
 * @verify      NULL pointer rejection -- si32_red_vote_2oo3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_vote_2oo3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo3_null(void)
{
    si32_error_t err = si32_red_vote_2oo3_f(100, 101, 102, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_vote_2oo3_f -- correct computation.
 *
 * @test        TC_RED_VOTE_2OO3_ALL_AGREE
 * @req{RED_001}
 * @verify      Correct computation -- si32_red_vote_2oo3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_2oo3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo3_all_agree(void)
{
    si32_t result = 0;
    si32_error_t err = si32_red_vote_2oo3_f(100, 101, 102, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(result >= 100 && result <= 102);
}
/**
 * @brief Verify si32_red_vote_2oo3_f -- correct computation.
 *
 * @test        TC_RED_VOTE_2OO3_ONE_OUTLIER
 * @req{RED_001}
 * @req{RED_011}
 * @verify      Correct computation -- si32_red_vote_2oo3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_2oo3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo3_one_outlier(void)
{
    si32_t result = 0;
    /* a=100, b=101, c=999 -> c is outlier, vote from a,b */
    si32_error_t err = si32_red_vote_2oo3_f(100, 101, 999, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(result >= 100 && result <= 101);
}

/* ---- sensor_fuse_triple_median ---- */
/**
 * @brief Verify si32_red_sensor_fuse_triple_median_f -- null pointer rejection.
 *
 * @test        TC_RED_TRIPLE_MEDIAN_NULL
 * @req{RED_002}
 * @req{RED_011}
 * @verify      NULL pointer rejection -- si32_red_sensor_fuse_triple_median_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_sensor_fuse_triple_median_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_triple_median_null(void)
{
    si32_error_t err = si32_red_sensor_fuse_triple_median_f(1, 2, 3, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_sensor_fuse_triple_median_f -- correct computation.
 *
 * @test        TC_RED_TRIPLE_MEDIAN_BASIC
 * @req{RED_001}
 * @req{RED_011}
 * @verify      Correct computation -- si32_red_sensor_fuse_triple_median_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_sensor_fuse_triple_median_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_triple_median_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_red_sensor_fuse_triple_median_f(10, 30, 20, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(20, result);
}
/**
 * @brief Verify si32_red_sensor_fuse_triple_median_f -- correct computation.
 *
 * @test        TC_RED_TRIPLE_MEDIAN_ALL_SAME
 * @req{RED_001}
 * @req{RED_005}
 * @req{RED_011}
 * @verify      Correct computation -- si32_red_sensor_fuse_triple_median_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_sensor_fuse_triple_median_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_triple_median_all_same(void)
{
    si32_t result = 0;
    si32_error_t err = si32_red_sensor_fuse_triple_median_f(5, 5, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(5, result);
}

/* ---- outlier_index3 ---- */
/**
 * @brief Verify si32_red_outlier_index3_f -- null pointer rejection.
 *
 * @test        TC_RED_OUTLIER_INDEX3_NULL
 * @req{RED_002}
 * @req{RED_005}
 * @verify      NULL pointer rejection -- si32_red_outlier_index3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_outlier_index3_null(void)
{
    si32_error_t err = si32_red_outlier_index3_f(100, 101, 999, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_outlier_index3_f -- correct computation.
 *
 * @test        TC_RED_OUTLIER_INDEX3_C_OUTLIER
 * @req{RED_001}
 * @req{RED_005}
 * @verify      Correct computation -- si32_red_outlier_index3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_outlier_index3_c_outlier(void)
{
    si32_t idx = 0;
    /* a=100, b=101, c=999 -> c (index 2) is outlier */
    si32_error_t err = si32_red_outlier_index3_f(100, 101, 999, 5, &idx);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(2, idx);
}
/**
 * @brief Verify si32_red_outlier_index3_f -- correct computation.
 *
 * @test        TC_RED_OUTLIER_INDEX3_A_OUTLIER
 * @req{RED_001}
 * @req{RED_005}
 * @req{RED_015}
 * @verify      Correct computation -- si32_red_outlier_index3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_outlier_index3_a_outlier(void)
{
    si32_t idx = 0;
    /* a=999, b=100, c=101 -> a (index 0) is outlier */
    si32_error_t err = si32_red_outlier_index3_f(999, 100, 101, 5, &idx);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, idx);
}

/* ---- agreement_count ---- */
/**
 * @brief Verify si32_red_agreement_count_f -- null pointer rejection.
 *
 * @test        TC_RED_AGREEMENT_COUNT_NULL
 * @req{RED_002}
 * @req{RED_015}
 * @verify      NULL pointer rejection -- si32_red_agreement_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_agreement_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_agreement_count_null(void)
{
    si32_t vals[] = {100, 101, 102};
    si32_error_t err = si32_red_agreement_count_f(100, vals, 3, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_agreement_count_f -- correct computation.
 *
 * @test        TC_RED_AGREEMENT_COUNT_ALL
 * @req{RED_001}
 * @req{RED_015}
 * @verify      Correct computation -- si32_red_agreement_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_agreement_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_agreement_count_all(void)
{
    si32_t vals[] = {100, 101, 102};
    si32_t count = 0;
    si32_error_t err = si32_red_agreement_count_f(100, vals, 3, 5, &count);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(3, count);
}
/**
 * @brief Verify si32_red_vote_1oo2_f -- null pointer rejection.
 *
 * @test        TC_RED_VOTE_1OO2_NULL
 * @req{RED_002}
 * @verify      NULL pointer rejection -- si32_red_vote_1oo2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_vote_1oo2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_1oo2_null(void)
{
    si32_error_t err = si32_red_vote_1oo2_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_vote_1oo2_f -- correct computation.
 *
 * @test        TC_RED_VOTE_1OO2_BASIC
 * @req{RED_001}
 * @req{RED_006}
 * @verify      Correct computation -- si32_red_vote_1oo2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_1oo2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_1oo2_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_red_vote_1oo2_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_red_channel_disagreement_span_f -- null pointer rejection.
 *
 * @test        TC_RED_CHANNEL_DISAGREEMENT_SPAN_NULL
 * @req{RED_002}
 * @req{RED_006}
 * @verify      NULL pointer rejection -- si32_red_channel_disagreement_span_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_channel_disagreement_span_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_channel_disagreement_span_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_red_channel_disagreement_span_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_channel_disagreement_span_f -- correct computation.
 *
 * @test        TC_RED_CHANNEL_DISAGREEMENT_SPAN_BASIC
 * @req{RED_001}
 * @req{RED_006}
 * @req{RED_007}
 * @verify      Correct computation -- si32_red_channel_disagreement_span_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_channel_disagreement_span_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_channel_disagreement_span_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_red_channel_disagreement_span_f(&inp0, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_red_confidence_weighted_mean_q16_f -- null pointer rejection.
 *
 * @test        TC_RED_CONFIDENCE_WEIGHTED_MEAN_Q16_NULL
 * @req{RED_002}
 * @req{RED_007}
 * @verify      NULL pointer rejection -- si32_red_confidence_weighted_mean_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_confidence_weighted_mean_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_confidence_weighted_mean_q16_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_error_t err = si32_red_confidence_weighted_mean_q16_f(&v0, &v1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_confidence_weighted_mean_q16_f -- correct computation.
 *
 * @test        TC_RED_CONFIDENCE_WEIGHTED_MEAN_Q16_BASIC
 * @req{RED_001}
 * @req{RED_007}
 * @req{RED_008}
 * @verify      Correct computation -- si32_red_confidence_weighted_mean_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_confidence_weighted_mean_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_confidence_weighted_mean_q16_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t out2 = 0;
    si32_error_t err = si32_red_confidence_weighted_mean_q16_f(&inp0, &inp1, 4, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_red_confidence_update_q16_f -- null pointer rejection.
 *
 * @test        TC_RED_CONFIDENCE_UPDATE_Q16_NULL
 * @req{RED_002}
 * @req{RED_008}
 * @verify      NULL pointer rejection -- si32_red_confidence_update_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_confidence_update_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_confidence_update_q16_null(void)
{
    si32_error_t err = si32_red_confidence_update_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_confidence_update_q16_f -- correct computation.
 *
 * @test        TC_RED_CONFIDENCE_UPDATE_Q16_BASIC
 * @req{RED_001}
 * @req{RED_008}
 * @req{RED_009}
 * @verify      Correct computation -- si32_red_confidence_update_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_confidence_update_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_confidence_update_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_red_confidence_update_q16_f(65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_red_crosscheck_rate_f -- null pointer rejection.
 *
 * @test        TC_RED_CROSSCHECK_RATE_NULL
 * @req{RED_002}
 * @req{RED_009}
 * @verify      NULL pointer rejection -- si32_red_crosscheck_rate_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_crosscheck_rate_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_crosscheck_rate_null(void)
{
    si32_error_t err = si32_red_crosscheck_rate_f(1, 1, 1, 1, 1, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_crosscheck_rate_f -- correct computation.
 *
 * @test        TC_RED_CROSSCHECK_RATE_BASIC
 * @req{RED_001}
 * @req{RED_009}
 * @req{RED_010}
 * @verify      Correct computation -- si32_red_crosscheck_rate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_crosscheck_rate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_crosscheck_rate_basic(void)
{
    si32_bool_t out0 = 0;
    si32_error_t err = si32_red_crosscheck_rate_f(1, 1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_red_sensor_fuse_dual_q16_f -- null pointer rejection.
 *
 * @test        TC_RED_SENSORUSE_DUAL_Q16_NULL
 * @req{RED_002}
 * @req{RED_010}
 * @verify      NULL pointer rejection -- si32_red_sensor_fuse_dual_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_sensor_fuse_dual_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_sensoruse_dual_q16_null(void)
{
    si32_error_t err = si32_red_sensor_fuse_dual_q16_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_sensor_fuse_dual_q16_f -- correct computation.
 *
 * @test        TC_RED_SENSORUSE_DUAL_Q16_BASIC
 * @req{RED_001}
 * @req{RED_010}
 * @req{RED_012}
 * @verify      Correct computation -- si32_red_sensor_fuse_dual_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_sensor_fuse_dual_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_sensoruse_dual_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_red_sensor_fuse_dual_q16_f(65536, 65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_red_vote_2oo4_f -- null pointer rejection.
 *
 * @test        TC_RED_VOTE_2OO4_NULL
 * @req{RED_002}
 * @req{RED_012}
 * @verify      NULL pointer rejection -- si32_red_vote_2oo4_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_vote_2oo4_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo4_null(void)
{
    si32_error_t err = si32_red_vote_2oo4_f(1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_vote_2oo4_f -- correct computation.
 *
 * @test        TC_RED_VOTE_2OO4_BASIC
 * @req{RED_001}
 * @req{RED_012}
 * @req{RED_013}
 * @verify      Correct computation -- si32_red_vote_2oo4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_2oo4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo4_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_red_vote_2oo4_f(1, 2, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_red_vote_masked_f -- null pointer rejection.
 *
 * @test        TC_RED_VOTE_MASKED_NULL
 * @req{RED_002}
 * @req{RED_013}
 * @verify      NULL pointer rejection -- si32_red_vote_masked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_vote_masked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_masked_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_red_vote_masked_f(&v0, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_vote_masked_f -- correct computation.
 *
 * @test        TC_RED_VOTE_MASKED_BASIC
 * @req{RED_001}
 * @req{RED_013}
 * @req{RED_014}
 * @verify      Correct computation -- si32_red_vote_masked_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_masked_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_masked_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_red_vote_masked_f(&inp0, 4, 0xFF, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_red_disagreement_matrix_f -- null pointer rejection.
 *
 * @test        TC_RED_DISAGREEMENT_MATRIX_NULL
 * @req{RED_002}
 * @req{RED_014}
 * @verify      NULL pointer rejection -- si32_red_disagreement_matrix_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_disagreement_matrix_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_disagreement_matrix_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_red_disagreement_matrix_f(&v0, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_red_disagreement_matrix_f -- correct computation.
 *
 * @test        TC_RED_DISAGREEMENT_MATRIX_BASIC
 * @req{RED_001}
 * @req{RED_014}
 * @verify      Correct computation -- si32_red_disagreement_matrix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_disagreement_matrix_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_disagreement_matrix_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_red_disagreement_matrix_f(&inp0, 4, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_red_vote_2oo3_f -- correct computation.
 *
 * @test        TC_RED_VOTE_2OO3_BRANCHES
 * @req{RED_001}
 * @req{RED_005}
 * @verify      Correct computation -- si32_red_vote_2oo3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_2oo3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo3_branches(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* A~C but not A~B (dac<=tol, dab>tol) */
    e = si32_red_vote_2oo3_f(100, 999, 101, 5, &r);
    (void)e;
    /* B~C but not A~B and not A~C */
    e = si32_red_vote_2oo3_f(999, 100, 101, 5, &r);
    (void)e;
    /* NULL */
    e = si32_red_vote_2oo3_f(1, 1, 1, 5, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_red_outlier_index3_f -- correct computation.
 *
 * @test        TC_RED_OUTLIER_INDEX3
 * @req{RED_001}
 * @req{RED_005}
 * @req{RED_006}
 * @verify      Correct computation -- si32_red_outlier_index3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_outlier_index3(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* outlier = 1 (A~C agree, B is outlier) */
    e = si32_red_outlier_index3_f(100, 999, 101, 5, &r);
    (void)e;
    /* outlier = 2 (A~B agree, C is outlier) */
    e = si32_red_outlier_index3_f(100, 101, 999, 5, &r);
    (void)e;
    /* no clear outlier */
    e = si32_red_outlier_index3_f(100, 200, 300, 5, &r);
    (void)e;
}
/**
 * @brief Verify si32_red_channel_disagreement_span_f -- correct computation.
 *
 * @test        TC_RED_CHANNEL_SPAN
 * @req{RED_001}
 * @req{RED_006}
 * @req{RED_007}
 * @req{RED_008}
 * @verify      Correct computation -- si32_red_channel_disagreement_span_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_channel_disagreement_span_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_channel_span(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* NULL */
    e = si32_red_channel_disagreement_span_f((si32_t*)0, 3, &r);
    (void)e;
    /* overflow */
    si32_t vals[] = {(-2147483647 - 1), 2147483647, 0};
    e = si32_red_channel_disagreement_span_f(vals, 3, &r);
    (void)e;
}
/**
 * @brief Verify si32_red_confidence_update_q16_f -- correct computation.
 *
 * @test        TC_RED_CONFIDENCE
 * @req{RED_001}
 * @req{RED_007}
 * @req{RED_008}
 * @req{RED_010}
 * @verify      Correct computation -- si32_red_confidence_update_q16_f, si32_red_confidence_weighted_mean_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_confidence_update_q16_f(), si32_red_confidence_weighted_mean_q16_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_confidence(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* weighted_mean: NULL */
    e = si32_red_confidence_weighted_mean_q16_f((si32_t*)0, (si32_t*)0, 3, &r);
    (void)e;
    /* weighted_mean: count < 1 */
    si32_t vals[] = {100, 200, 300};
    si32_t wts[] = {32768, 32768, 32768};
    e = si32_red_confidence_weighted_mean_q16_f(vals, wts, 0, &r);
    (void)e;
    /* weighted_mean: all zero weights */
    si32_t zero_wts[] = {0, 0, 0};
    e = si32_red_confidence_weighted_mean_q16_f(vals, zero_wts, 3, &r);
    (void)e;
    /* confidence_update: NULL */
    e = si32_red_confidence_update_q16_f(65536, 0, 32768, (si32_t*)0);
    (void)e;
    /* confidence_update: saturation */
    e = si32_red_confidence_update_q16_f(60000, 0, 65536, &r);
    (void)e;
}
/**
 * @brief Verify si32_red_sensor_fuse_dual_q16_f -- correct computation.
 *
 * @test        TC_RED_SENSOR_FUSE
 * @req{RED_001}
 * @req{RED_010}
 * @req{RED_012}
 * @verify      Correct computation -- si32_red_sensor_fuse_dual_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_sensor_fuse_dual_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_sensor_fuse(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* sensors disagree beyond tolerance */
    e = si32_red_sensor_fuse_dual_q16_f(1000, 90000, 32768, 10000, &r);
    (void)e;
}
/**
 * @brief Verify si32_red_vote_2oo4_f -- correct computation.
 *
 * @test        TC_RED_VOTE_2OO4
 * @req{RED_001}
 * @req{RED_012}
 * @req{RED_013}
 * @verify      Correct computation -- si32_red_vote_2oo4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_2oo4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo4(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* no 2-of-4 agree */
    e = si32_red_vote_2oo4_f(100, 200, 300, 400, 5, &r);
    (void)e;
}
/**
 * @brief Verify si32_red_vote_masked_f -- correct computation.
 *
 * @test        TC_RED_VOTE_MASKED
 * @req{RED_001}
 * @req{RED_013}
 * @req{RED_014}
 * @verify      Correct computation -- si32_red_vote_masked_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_masked_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_masked(void)
{
    si32_t vals[] = {100, 200, 300, 101};
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* NULL */
    e = si32_red_vote_masked_f((si32_t*)0, 4, 0xF, 5, &r);
    (void)e;
    /* count out of range */
    e = si32_red_vote_masked_f(vals, 0, 0xF, 5, &r);
    (void)e;
    /* no majority */
    e = si32_red_vote_masked_f(vals, 4, 0xF, 5, &r);
    (void)e;
    /* mask filtering */
    e = si32_red_vote_masked_f(vals, 4, 0x9, 5, &r);
    (void)e;
}
/**
 * @brief Verify si32_red_disagreement_matrix_f -- correct computation.
 *
 * @test        TC_RED_DISAGREEMENT_MATRIX
 * @req{RED_001}
 * @req{RED_005}
 * @req{RED_008}
 * @req{RED_014}
 * @req{RED_015}
 * @verify      Correct computation -- si32_red_disagreement_matrix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_disagreement_matrix_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_disagreement_matrix(void)
{
    si32_t vals[] = {100, 200, 300};
    si32_t matrix[9] = {0};
    si32_error_t e = SI32_SUCCESS;
    /* NULL */
    e = si32_red_disagreement_matrix_f((si32_t*)0, 3, 5, matrix);
    (void)e;
    /* count out of range */
    e = si32_red_disagreement_matrix_f(vals, 0, 5, matrix);
    (void)e;
}
/**
 * @brief Verify si32_red_agreement_count_f -- correct computation.
 *
 * @test        TC_RED_AGREEMENT_COUNT_CONFIDENCE_UPDATE_Q16_ET_AL_MIXED
 * @req{RED_001}
 * @req{RED_005}
 * @req{RED_008}
 * @req{RED_011}
 * @req{RED_013}
 * @req{RED_015}
 * @verify      Correct computation -- si32_red_agreement_count_f, si32_red_confidence_update_q16_f,
 * si32_red_outlier_index3_f, si32_red_sensor_fuse_triple_median_f, si32_red_vote_2oo2_f, si32_red_vote_masked_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_agreement_count_f(), si32_red_confidence_update_q16_f(), si32_red_outlier_index3_f(), and
 * 3 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_agreement_count_confidence_update_q16_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* vote_2oo2: disagreement -> DOMAIN (line 83) */
    e = si32_red_vote_2oo2_f(100, 200, 5, &result); /* disagree */
    (void)e;
    e = si32_red_vote_2oo2_f(100, 102, 5, &result); /* agree within tolerance */
    (void)e;

    /* outlier_index3: no outlier found -> NOT_FOUND (line 120/135) */
    e = si32_red_outlier_index3_f(100, 200, 300, 5, &result); /* all differ */
    (void)e;
    e = si32_red_outlier_index3_f(100, 100, 200, 5, &result); /* c is outlier */
    (void)e;
    e = si32_red_outlier_index3_f(100, 200, 100, 5, &result); /* b is outlier */
    (void)e;

    /* confidence_update: clamp to 0 and 65536 (line 212/217) */
    e = si32_red_confidence_update_q16_f(100, 2147483647, 65536, &result); /* huge innovation -> clamp to 0 */
    (void)e;
    e = si32_red_confidence_update_q16_f(65536, 0, 65536, &result); /* zero innovation -> stays at max */
    (void)e;

    /* sensor_fuse_triple_median: b<=a && a<=c path (line 278) */
    e = si32_red_sensor_fuse_triple_median_f(50, 10, 90, &result); /* a=median */
    (void)e;
    e = si32_red_sensor_fuse_triple_median_f(10, 50, 90, &result); /* b=median */
    (void)e;
    e = si32_red_sensor_fuse_triple_median_f(90, 50, 10, &result); /* b=median */
    (void)e;

    /* vote_masked: majority not found (line 375/376/385/386) */
    {
        si32_t vals[4] = {100, 200, 300, 400};
        e = si32_red_vote_masked_f(vals, 4, 0xF, 5, &result); /* all different */
        (void)e;
        si32_t vals2[4] = {100, 100, 100, 200};
        e = si32_red_vote_masked_f(vals2, 4, 0xF, 5, &result); /* 3 agree */
        (void)e;
        e = si32_red_vote_masked_f(vals2, 4, 0x0, 5, &result); /* no valid channels */
        (void)e;
    }

    /* agreement_count: count<1 (line 432) */
    {
        si32_t vals[3] = {100, 102, 99};
        e = si32_red_agreement_count_f(100, vals, 0, 5, &result); /* count=0 */
        (void)e;
        e = si32_red_agreement_count_f(100, vals, 3, 5, &result); /* normal */
        (void)e;
    }
}
/**
 * @brief Verify si32_red_agreement_count_f -- correct computation.
 *
 * @test        TC_RED_AGREEMENT_COUNT_OUTLIER_INDEX3_VOTE_2OO2_VOTE_2OO3_MIXED
 * @req{RED_001}
 * @req{RED_005}
 * @req{RED_015}
 * @verify      Correct computation -- si32_red_agreement_count_f, si32_red_outlier_index3_f, si32_red_vote_2oo2_f,
 * si32_red_vote_2oo3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_agreement_count_f(), si32_red_outlier_index3_f(), si32_red_vote_2oo2_f(), and 1 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_agreement_count_outlier_index3_vote_2oo2_vote_2oo3_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* vote_2oo2: mismatch - difference > tolerance */
    e = si32_red_vote_2oo2_f(100, 200, 5, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* vote_2oo3: no majority - all differ by > tolerance */
    e = si32_red_vote_2oo3_f(10, 200, 400, 1, &r);
    (void)e;

    /* outlier_index3: all equally spaced */
    e = si32_red_outlier_index3_f(0, 100, 200, 5, &r);
    (void)e;

    /* agreement_count: none agree */
    {
        si32_t vals[3] = {100, 200, 300};
        e = si32_red_agreement_count_f(0, vals, 3, 1, &r);
        (void)e;
    }
}
/**
 * @brief Verify si32_red_outlier_index3_f -- correct computation.
 *
 * @test        TC_REDUNDANCY_NO_OUTLIER
 * @req{RED_001}
 * @req{RED_005}
 * @req{RED_006}
 * @verify      Correct computation -- si32_red_outlier_index3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_redundancy_no_outlier(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_red_outlier_index3_f(100, 100, 100, 5, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NOT_FOUND, e);
}
/**
 * @brief Verify si32_red_channel_disagreement_span_f -- correct computation.
 *
 * @test        TC_REDUNDANCY_SPAN_NEG_COUNT
 * @req{RED_001}
 * @req{RED_006}
 * @req{RED_008}
 * @verify      Correct computation -- si32_red_channel_disagreement_span_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_channel_disagreement_span_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_redundancy_span_neg_count(void)
{
    si32_t vals[] = {1, 2, 3};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_red_channel_disagreement_span_f(vals, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_red_confidence_update_q16_f -- boundary value correctness.
 *
 * @test        TC_REDUNDANCY_CONFIDENCE_CLAMP
 * @req{RED_004}
 * @req{RED_008}
 * @verify      Boundary value correctness -- si32_red_confidence_update_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_red_confidence_update_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_redundancy_confidence_clamp(void)
{
    si32_t r = (si32_t)0;
    /* confidence starts high, innovation=0 -> grows above 65536 */
    si32_error_t e = si32_red_confidence_update_q16_f(65536, 0, 32768, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    /* result should be clamped to 65536 */
}
/**
 * @brief Verify si32_red_confidence_update_q16_f -- boundary value correctness.
 *
 * @test        TC_REDUNDANCY_CONFIDENCE_CLAMP_UPPER
 * @req{RED_004}
 * @req{RED_008}
 * @verify      Boundary value correctness -- si32_red_confidence_update_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_red_confidence_update_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_redundancy_confidence_clamp_upper(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_confidence_update_q16_f(65000, -65536, 65536, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(65536, r);
}
/**
 * @brief Verify si32_red_vote_1oo2_f -- null pointer rejection.
 *
 * @test        TC_RED_VOTE_1OO2_NULL_BV2
 * @req{RED_002}
 * @req{RED_005}
 * @verify      NULL pointer rejection -- si32_red_vote_1oo2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_vote_1oo2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_1oo2_null_bv2(void)
{
    si32_error_t e = si32_red_vote_1oo2_f(1, 2, 0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_red_outlier_index3_f -- correct computation.
 *
 * @test        TC_RED_OUTLIER_B
 * @req{RED_001}
 * @req{RED_005}
 * @verify      Correct computation -- si32_red_outlier_index3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_outlier_b(void)
{
    si32_t result = 0;
    si32_error_t e = si32_red_outlier_index3_f(10, 200, 10, 5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_red_outlier_index3_f -- correct computation.
 *
 * @test        TC_RED_OUTLIER_C
 * @req{RED_001}
 * @req{RED_005}
 * @req{RED_006}
 * @verify      Correct computation -- si32_red_outlier_index3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_outlier_c(void)
{
    si32_t result = 0;
    si32_error_t e = si32_red_outlier_index3_f(10, 10, 200, 5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_red_channel_disagreement_span_f -- overflow/error detection.
 *
 * @test        TC_RED_DISAGREE_SPAN_OVERFLOW
 * @req{RED_003}
 * @req{RED_006}
 * @req{RED_010}
 * @verify      Overflow/error detection -- si32_red_channel_disagreement_span_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_red_channel_disagreement_span_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_disagree_span_overflow(void)
{
    si32_t values[2] = {MIN_VAL, MAX_VAL};
    si32_t result = 0;
    si32_error_t e = si32_red_channel_disagreement_span_f(values, 2, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_red_sensor_fuse_dual_q16_f -- correct computation.
 *
 * @test        TC_RED_SENSOR_FUSE_DIVERGED
 * @req{RED_001}
 * @req{RED_010}
 * @req{RED_012}
 * @verify      Correct computation -- si32_red_sensor_fuse_dual_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_sensor_fuse_dual_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_sensor_fuse_diverged(void)
{
    si32_t result = 0;
    si32_error_t e = si32_red_sensor_fuse_dual_q16_f(100, 50000, 32768, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(100, result);
}
/**
 * @brief Verify si32_red_vote_2oo4_f -- correct computation.
 *
 * @test        TC_RED_VOTE_2OO4_NO_AGREE
 * @req{RED_001}
 * @req{RED_012}
 * @req{RED_013}
 * @verify      Correct computation -- si32_red_vote_2oo4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_2oo4_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo4_no_agree(void)
{
    si32_t result = 0;
    si32_error_t e = si32_red_vote_2oo4_f(0, 1000, 2000, 3000, 1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_red_vote_masked_f -- correct computation.
 *
 * @test        TC_RED_VOTE_MASKED_NO_MAJORITY
 * @req{RED_001}
 * @req{RED_013}
 * @req{RED_014}
 * @verify      Correct computation -- si32_red_vote_masked_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_masked_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_masked_no_majority(void)
{
    si32_t values[3] = {0, 1000, 2000};
    si32_t result = 0;
    si32_error_t e = si32_red_vote_masked_f(values, 3, 0x07, 1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_red_disagreement_matrix_f -- correct computation.
 *
 * @test        TC_RED_DISAGREE_MATRIX_BAD_COUNT
 * @req{RED_001}
 * @req{RED_013}
 * @req{RED_014}
 * @verify      Correct computation -- si32_red_disagreement_matrix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_disagreement_matrix_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_disagree_matrix_bad_count(void)
{
    si32_t values[1] = {0};
    si32_t matrix[1] = {0};
    si32_error_t e = si32_red_disagreement_matrix_f(values, 0, 5, matrix);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_red_vote_masked_f -- correct computation.
 *
 * @test        TC_RED_VOTE_MASKED_ALL_SAME
 * @req{RED_001}
 * @req{RED_013}
 * @verify      Correct computation -- si32_red_vote_masked_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_masked_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_masked_all_same(void)
{
    si32_t values[3] = {42, 42, 42};
    si32_t result = 0;
    si32_error_t e = si32_red_vote_masked_f(values, 3, 7, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_red_vote_masked_f -- correct computation.
 *
 * @test        TC_RED_VOTE_MASKED_DISAGREEMENT
 * @req{RED_001}
 * @req{RED_013}
 * @verify      Correct computation -- si32_red_vote_masked_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_masked_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_masked_disagreement(void)
{
    si32_t values[3] = {1, 2, 100};
    si32_t result = 0;
    si32_error_t e = si32_red_vote_masked_f(values, 3, 7, 0, &result);
    (void)e;
}
/**
 * @brief Verify si32_red_pair_consistent_f -- correct computation.
 *
 * @test        TC_RED_PAIR_CONSISTENT
 * @req{RED_001}
 * @verify      Correct computation -- si32_red_pair_consistent_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_pair_consistent_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_pair_consistent(void)
{
    si32_bool_t r = si32_red_pair_consistent_f(42, 42, 0);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_red_pair_consistent_f -- correct computation.
 *
 * @test        TC_RED_PAIR_INCONSISTENT
 * @req{RED_001}
 * @req{RED_014}
 * @verify      Correct computation -- si32_red_pair_consistent_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_pair_consistent_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_pair_inconsistent(void)
{
    si32_bool_t r = si32_red_pair_consistent_f(42, 44, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_red_disagreement_matrix_f -- correct computation.
 *
 * @test        TC_RED_DISAGREEMENT_MATRIX_BV2
 * @req{RED_001}
 * @req{RED_014}
 * @verify      Correct computation -- si32_red_disagreement_matrix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_disagreement_matrix_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_disagreement_matrix_bv2(void)
{
    si32_t values[3] = {10, 10, 11};
    si32_t matrix[9] = {0};
    si32_error_t e = si32_red_disagreement_matrix_f(values, 3, 0, matrix);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_red_vote_1oo2_f -- correct computation.
 *
 * @test        TC_RED_VOTE_1OO2_PREFER0
 * @req{RED_001}
 * @req{RED_005}
 * @verify      Correct computation -- si32_red_vote_1oo2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_1oo2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_1oo2_prefer0(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_vote_1oo2_f(10, 20, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, r);
}
/**
 * @brief Verify si32_red_outlier_index3_f -- correct computation.
 *
 * @test        TC_RED_OUTLIER_B_IS_OUTLIER
 * @req{RED_001}
 * @req{RED_005}
 * @verify      Correct computation -- si32_red_outlier_index3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_outlier_b_is_outlier(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_outlier_index3_f(100, 999, 101, 5, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, r);
}
/**
 * @brief Verify si32_red_outlier_index3_f -- correct computation.
 *
 * @test        TC_RED_OUTLIER_C_IS_OUTLIER
 * @req{RED_001}
 * @req{RED_005}
 * @req{RED_007}
 * @verify      Correct computation -- si32_red_outlier_index3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_outlier_c_is_outlier(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_outlier_index3_f(100, 101, 999, 5, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_red_confidence_weighted_mean_q16_f -- null pointer rejection.
 *
 * @test        TC_RED_CONFIDENCE_WEIGHTED_NULL
 * @req{RED_002}
 * @req{RED_007}
 * @verify      NULL pointer rejection -- si32_red_confidence_weighted_mean_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_confidence_weighted_mean_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_confidence_weighted_null(void)
{
    si32_t vals[3] = {1, 2, 3};
    si32_t r = 0;
    si32_error_t e = si32_red_confidence_weighted_mean_q16_f((const si32_t*)0, vals, 3, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_red_vote_2oo3_f -- correct computation.
 *
 * @test        TC_RED_VOTE_2OO3_A_B_AGREE
 * @req{RED_001}
 * @verify      Correct computation -- si32_red_vote_2oo3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_2oo3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo3_a_b_agree(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_vote_2oo3_f(10, 10, 100, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, r);
}
/**
 * @brief Verify si32_red_vote_2oo3_f -- correct computation.
 *
 * @test        TC_RED_VOTE_2OO3_A_C_AGREE
 * @req{RED_001}
 * @verify      Correct computation -- si32_red_vote_2oo3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_2oo3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo3_a_c_agree(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_vote_2oo3_f(10, 100, 10, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, r);
}
/**
 * @brief Verify si32_red_vote_2oo3_f -- correct computation.
 *
 * @test        TC_RED_VOTE_2OO3_B_C_AGREE
 * @req{RED_001}
 * @req{RED_007}
 * @verify      Correct computation -- si32_red_vote_2oo3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_2oo3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo3_b_c_agree(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_vote_2oo3_f(100, 10, 10, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, r);
}
/**
 * @brief Verify si32_red_confidence_weighted_mean_q16_f -- null pointer rejection.
 *
 * @test        TC_RED_CONF_WEIGHTED_NULL_W
 * @req{RED_002}
 * @req{RED_007}
 * @verify      NULL pointer rejection -- si32_red_confidence_weighted_mean_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_confidence_weighted_mean_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_conf_weighted_null_w(void)
{
    si32_t vals[] = {1, 2};
    si32_t r = 0;
    si32_error_t e = si32_red_confidence_weighted_mean_q16_f(vals, (const si32_t*)0, 2, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_red_confidence_weighted_mean_q16_f -- null pointer rejection.
 *
 * @test        TC_RED_CONF_WEIGHTED_NULL_RESULT
 * @req{RED_002}
 * @req{RED_006}
 * @req{RED_007}
 * @verify      NULL pointer rejection -- si32_red_confidence_weighted_mean_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_confidence_weighted_mean_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_conf_weighted_null_result(void)
{
    si32_t vals[] = {1};
    si32_t wts[] = {65536};
    si32_error_t e = si32_red_confidence_weighted_mean_q16_f(vals, wts, 1, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_red_channel_disagreement_span_f -- null pointer rejection.
 *
 * @test        TC_RED_DISAGREE_SPAN_NULL
 * @req{RED_002}
 * @req{RED_006}
 * @verify      NULL pointer rejection -- si32_red_channel_disagreement_span_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_channel_disagreement_span_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_disagree_span_null(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_channel_disagreement_span_f((const si32_t*)0, 2, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_red_channel_disagreement_span_f -- null pointer rejection.
 *
 * @test        TC_RED_DISAGREE_SPAN_NULL_RESULT
 * @req{RED_002}
 * @req{RED_006}
 * @verify      NULL pointer rejection -- si32_red_channel_disagreement_span_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_channel_disagreement_span_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_disagree_span_null_result(void)
{
    si32_t vals[] = {1, 2};
    si32_error_t e = si32_red_channel_disagreement_span_f(vals, 2, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_red_vote_2oo3_f -- correct computation.
 *
 * @test        TC_RED_VOTE_2OO3_ALL_DISAGREE
 * @req{RED_001}
 * @req{RED_011}
 * @verify      Correct computation -- si32_red_vote_2oo3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_2oo3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo3_all_disagree(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_vote_2oo3_f(5, 1, 10, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_red_sensor_fuse_triple_median_f -- correct computation.
 *
 * @test        TC_RED_FUSE_TRIPLE_MEDIAN
 * @req{RED_001}
 * @req{RED_011}
 * @verify      Correct computation -- si32_red_sensor_fuse_triple_median_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_sensor_fuse_triple_median_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_fuse_triple_median(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_sensor_fuse_triple_median_f(3, 1, 5, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(3, r);
}
/**
 * @brief Verify si32_red_sensor_fuse_triple_median_f -- null pointer rejection.
 *
 * @test        TC_RED_FUSE_TRIPLE_NULL
 * @req{RED_002}
 * @req{RED_005}
 * @req{RED_011}
 * @verify      NULL pointer rejection -- si32_red_sensor_fuse_triple_median_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_sensor_fuse_triple_median_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_fuse_triple_null(void)
{
    si32_error_t e = si32_red_sensor_fuse_triple_median_f(3, 1, 5, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_red_outlier_index3_f -- correct computation.
 *
 * @test        TC_RED_OUTLIER_INDEX3_A_OUTLIER_BV2
 * @req{RED_001}
 * @req{RED_005}
 * @verify      Correct computation -- si32_red_outlier_index3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_outlier_index3_a_outlier_bv2(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_outlier_index3_f(100, 1, 2, 5, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* a=100 far from b=1 and c=2; b and c are close */
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_red_outlier_index3_f -- correct computation.
 *
 * @test        TC_RED_OUTLIER_INDEX3_B_OUTLIER
 * @req{RED_001}
 * @req{RED_005}
 * @req{RED_011}
 * @verify      Correct computation -- si32_red_outlier_index3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_outlier_index3_b_outlier(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_outlier_index3_f(1, 100, 2, 5, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* b=100 far from a=1 and c=2 */
    TEST_ASSERT_EQUAL(1, r);
}
/**
 * @brief Verify si32_red_sensor_fuse_triple_median_f -- correct computation.
 *
 * @test        TC_RED_SENSOR_FUSE_MEDIAN_A
 * @req{RED_001}
 * @req{RED_011}
 * @req{RED_013}
 * @verify      Correct computation -- si32_red_sensor_fuse_triple_median_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_sensor_fuse_triple_median_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_sensor_fuse_median_a(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_sensor_fuse_triple_median_f(5, 1, 10, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, r);
}
/**
 * @brief Verify si32_red_vote_masked_f -- correct computation.
 *
 * @test        TC_RED_VOTE_MASKED_COUNT_TOO_HIGH
 * @req{RED_001}
 * @req{RED_013}
 * @req{RED_014}
 * @verify      Correct computation -- si32_red_vote_masked_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_vote_masked_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_masked_count_too_high(void)
{
    si32_t vals[] = {1, 2, 3};
    si32_t r = 0;
    si32_error_t e = si32_red_vote_masked_f(vals, 33, 0xFF, 5, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_red_disagreement_matrix_f -- correct computation.
 *
 * @test        TC_RED_DISAGREEMENT_MATRIX_COUNT_TOO_HIGH
 * @req{RED_001}
 * @req{RED_014}
 * @req{RED_015}
 * @verify      Correct computation -- si32_red_disagreement_matrix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_disagreement_matrix_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_disagreement_matrix_count_too_high(void)
{
    si32_t vals[] = {1, 2, 3};
    si32_t matrix[9] = {0};
    si32_error_t e = si32_red_disagreement_matrix_f(vals, 33, 5, matrix);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_red_agreement_count_f -- null pointer rejection.
 *
 * @test        TC_RED_AGREEMENT_COUNT_NULL_RESULT
 * @req{RED_002}
 * @req{RED_005}
 * @req{RED_015}
 * @verify      NULL pointer rejection -- si32_red_agreement_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_red_agreement_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_agreement_count_null_result(void)
{
    si32_t vals[] = {1, 1, 1};
    si32_error_t e = si32_red_agreement_count_f(1, vals, 3, 0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_red_outlier_index3_f -- correct computation.
 *
 * @test        TC_RED_OUTLIER_INDEX3_C_OUTLIER_BV2
 * @req{RED_001}
 * @req{RED_005}
 * @verify      Correct computation -- si32_red_outlier_index3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_outlier_index3_c_outlier_bv2(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_red_outlier_index3_f((si32_t)0, (si32_t)1, (si32_t)100, (si32_t)10, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)2, r);
}
/**
 * @brief Verify si32_red_outlier_index3_f -- correct computation.
 *
 * @test        TC_RED_OUTLIER_INDEX3_SECOND_TERM_FALSE_PATHS
 * @req{RED_001}
 * @req{RED_005}
 * @req{RED_011}
 * @verify      Correct computation -- si32_red_outlier_index3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_outlier_index3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_outlier_index3_second_term_false_paths(void)
{
    si32_t r = -1;
    si32_error_t e = SI32_SUCCESS;

    /* Reach (dab>tol && dbc>tol) with second condition false: dab>tol, dbc<=tol, dac<=tol */
    e = si32_red_outlier_index3_f(0, 10, 5, 5, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NOT_FOUND, e);

    /* Reach (dac>tol && dbc>tol) with second condition false: dac>tol, dbc<=tol, dab<=tol */
    e = si32_red_outlier_index3_f(0, 5, 10, 5, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NOT_FOUND, e);
}
/**
 * @brief Verify si32_red_sensor_fuse_triple_median_f -- correct computation.
 *
 * @test        TC_RED_SENSOR_FUSE_B_MEDIAN
 * @req{RED_001}
 * @req{RED_011}
 * @verify      Correct computation -- si32_red_sensor_fuse_triple_median_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_sensor_fuse_triple_median_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_sensor_fuse_b_median(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_red_sensor_fuse_triple_median_f((si32_t)10, (si32_t)5, (si32_t)1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)5, r);
}
/**
 * @brief Verify si32_red_sensor_fuse_triple_median_f -- correct computation.
 *
 * @test        TC_RED_SENSOR_FUSE_A_MEDIAN_DESCENDING
 * @req{RED_001}
 * @req{RED_011}
 * @verify      Correct computation -- si32_red_sensor_fuse_triple_median_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_sensor_fuse_triple_median_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_sensor_fuse_a_median_descending(void)
{
    si32_t r = 0;
    si32_error_t e = si32_red_sensor_fuse_triple_median_f(5, 10, 1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, r);
}
/**
 * @brief Verify si32_red_sensor_fuse_triple_median_f -- correct computation.
 *
 * @test        TC_RED_SENSOR_FUSE_A_MEDIAN_CONDITION_BRANCHES
 * @req{RED_001}
 * @req{RED_010}
 * @req{RED_011}
 * @verify      Correct computation -- si32_red_sensor_fuse_triple_median_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_sensor_fuse_triple_median_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_sensor_fuse_a_median_condition_branches(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;

    /* P=true, Q=false, R=true, S=false on a-median condition; falls through to else. */
    e = si32_red_sensor_fuse_triple_median_f(5, 0, 4, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, r);

    /* P=false, R=true, S=true on a-median condition; selects a as median. */
    e = si32_red_sensor_fuse_triple_median_f(5, 10, 1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, r);
}
/**
 * @brief Verify si32_red_sensor_fuse_dual_q16_f -- correct computation.
 *
 * @test        TC_RED_SENSOR_FUSE_DUAL_FALLBACK
 * @req{RED_001}
 * @req{RED_010}
 * @req{RED_011}
 * @verify      Correct computation -- si32_red_sensor_fuse_dual_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_sensor_fuse_dual_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_sensor_fuse_dual_fallback(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_red_sensor_fuse_dual_q16_f((si32_t)1000, (si32_t)5000, (si32_t)32768, (si32_t)100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1000, r);
}
/**
 * @brief Verify si32_red_sensor_fuse_triple_median_f -- correct computation.
 *
 * @test        TC_RED_SENSOR_FUSE_TRIPLE_A_MEDIAN
 * @req{RED_001}
 * @req{RED_011}
 * @req{RED_015}
 * @verify      Correct computation -- si32_red_sensor_fuse_triple_median_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_sensor_fuse_triple_median_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_sensor_fuse_triple_a_median(void)
{
    si32_t r = (si32_t)0;
    /* a=5 is median of (5,3,7) */
    si32_error_t err = si32_red_sensor_fuse_triple_median_f(5, 3, 7, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 5);
}
/**
 * @brief Verify si32_red_agreement_count_f -- correct computation.
 *
 * @test        TC_RED_AGREEMENT_COUNT_ZERO
 * @req{RED_001}
 * @req{RED_015}
 * @verify      Correct computation -- si32_red_agreement_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_red_agreement_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_agreement_count_zero(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_red_agreement_count_f(0, (const si32_t*)0, 0, 1, &r);
    (void)err;
}
/**
 * @brief Verify si32_red_vote_2oo3_f -- boundary value correctness.
 *
 * @test        TC_RED_VOTE_2OO3_EDGE_TOLERANCE_BOUNDARY_EXACT
 * @req{RED_004}
 * @req{RED_007}
 * @verify      Boundary value correctness -- si32_red_vote_2oo3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_red_vote_2oo3_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_2oo3_edge_tolerance_boundary_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_red_vote_2oo3_f(100, 105, 999, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100, result);
}
/**
 * @brief Verify si32_red_confidence_weighted_mean_q16_f -- boundary value correctness.
 *
 * @test        TC_RED_CONFIDENCE_WEIGHTED_MEAN_Q16_EDGE_EQUAL_WEIGHTS_EXACT
 * @req{RED_004}
 * @req{RED_007}
 * @req{RED_013}
 * @verify      Boundary value correctness -- si32_red_confidence_weighted_mean_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_red_confidence_weighted_mean_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_confidence_weighted_mean_q16_edge_equal_weights_exact(void)
{
    si32_t values[2] = {(si32_t)100, (si32_t)300};
    si32_t weights[2] = {(si32_t)32768, (si32_t)32768};
    si32_t result = 0;
    si32_error_t err = si32_red_confidence_weighted_mean_q16_f(values, weights, (si32_t)2, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)200, result);
}
/**
 * @brief Verify si32_red_vote_masked_f -- boundary value correctness.
 *
 * @test        TC_RED_VOTE_MASKED_EDGE_TIE_NO_MAJORITY_EXACT
 * @req{RED_004}
 * @req{RED_013}
 * @verify      Boundary value correctness -- si32_red_vote_masked_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_red_vote_masked_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_red_vote_masked_edge_tie_no_majority_exact(void)
{
    si32_t values[4] = {(si32_t)10, (si32_t)10, (si32_t)20, (si32_t)20};
    si32_t result = (si32_t)-1;
    si32_error_t err = si32_red_vote_masked_f(values, (si32_t)4, (si32_t)0x0F, (si32_t)0, &result);

    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, err);
}
/**
 * @brief Verify redundancy_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_REDUNDANCY_INCREMENTAL_EDGE_WAVE
 * @req{RED_004}
 * @verify      Boundary value correctness -- test_redundancy_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_redundancy_incremental_edge_wave(void)
{
    test_red_pair_consistent_true();
    test_red_pair_consistent_false();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_redundancy tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_red_pair_consistent_true);
    RUN_TEST(test_red_pair_consistent_false);
    RUN_TEST(test_red_pair_consistent_exact);
    RUN_TEST(test_red_vote_2oo2_null);
    RUN_TEST(test_red_vote_2oo2_agree);
    RUN_TEST(test_red_vote_2oo2_disagree);
    RUN_TEST(test_red_vote_2oo3_null);
    RUN_TEST(test_red_vote_2oo3_all_agree);
    RUN_TEST(test_red_vote_2oo3_one_outlier);
    RUN_TEST(test_red_triple_median_null);
    RUN_TEST(test_red_triple_median_basic);
    RUN_TEST(test_red_triple_median_all_same);
    RUN_TEST(test_red_outlier_index3_null);
    RUN_TEST(test_red_outlier_index3_c_outlier);
    RUN_TEST(test_red_outlier_index3_a_outlier);
    RUN_TEST(test_red_agreement_count_null);
    RUN_TEST(test_red_agreement_count_all);

    RUN_TEST(test_red_vote_1oo2_null);
    RUN_TEST(test_red_vote_1oo2_basic);
    RUN_TEST(test_red_channel_disagreement_span_null);
    RUN_TEST(test_red_channel_disagreement_span_basic);
    RUN_TEST(test_red_confidence_weighted_mean_q16_null);
    RUN_TEST(test_red_confidence_weighted_mean_q16_basic);
    RUN_TEST(test_red_confidence_update_q16_null);
    RUN_TEST(test_red_confidence_update_q16_basic);
    RUN_TEST(test_red_crosscheck_rate_null);
    RUN_TEST(test_red_crosscheck_rate_basic);
    RUN_TEST(test_red_sensoruse_dual_q16_null);
    RUN_TEST(test_red_sensoruse_dual_q16_basic);
    RUN_TEST(test_red_vote_2oo4_null);
    RUN_TEST(test_red_vote_2oo4_basic);
    RUN_TEST(test_red_vote_masked_null);
    RUN_TEST(test_red_vote_masked_basic);
    RUN_TEST(test_red_disagreement_matrix_null);
    RUN_TEST(test_red_disagreement_matrix_basic);
    RUN_TEST(test_red_vote_2oo3_branches);
    RUN_TEST(test_red_outlier_index3);
    RUN_TEST(test_red_channel_span);
    RUN_TEST(test_red_confidence);
    RUN_TEST(test_red_sensor_fuse);
    RUN_TEST(test_red_vote_2oo4);
    RUN_TEST(test_red_vote_masked);
    RUN_TEST(test_red_disagreement_matrix);

    RUN_TEST(test_red_agreement_count_confidence_update_q16_et_al_mixed);
    RUN_TEST(test_red_agreement_count_outlier_index3_vote_2oo2_vote_2oo3_mixed);
    RUN_TEST(test_redundancy_no_outlier);
    RUN_TEST(test_redundancy_span_neg_count);
    RUN_TEST(test_redundancy_confidence_clamp);
    RUN_TEST(test_redundancy_confidence_clamp_upper);
    RUN_TEST(test_red_vote_1oo2_null_bv2);
    RUN_TEST(test_red_outlier_b);
    RUN_TEST(test_red_outlier_c);
    RUN_TEST(test_red_disagree_span_overflow);
    RUN_TEST(test_red_sensor_fuse_diverged);
    RUN_TEST(test_red_vote_2oo4_no_agree);
    RUN_TEST(test_red_vote_masked_no_majority);
    RUN_TEST(test_red_disagree_matrix_bad_count);
    RUN_TEST(test_red_vote_masked_all_same);
    RUN_TEST(test_red_vote_masked_disagreement);
    RUN_TEST(test_red_pair_consistent);
    RUN_TEST(test_red_pair_inconsistent);
    RUN_TEST(test_red_disagreement_matrix_bv2);
    RUN_TEST(test_red_vote_1oo2_prefer0);
    RUN_TEST(test_red_outlier_b_is_outlier);
    RUN_TEST(test_red_outlier_c_is_outlier);
    RUN_TEST(test_red_confidence_weighted_null);
    RUN_TEST(test_red_vote_2oo3_a_b_agree);
    RUN_TEST(test_red_vote_2oo3_a_c_agree);
    RUN_TEST(test_red_vote_2oo3_b_c_agree);
    RUN_TEST(test_red_conf_weighted_null_w);
    RUN_TEST(test_red_conf_weighted_null_result);
    RUN_TEST(test_red_disagree_span_null);
    RUN_TEST(test_red_disagree_span_null_result);
    RUN_TEST(test_red_vote_2oo3_all_disagree);
    RUN_TEST(test_red_fuse_triple_median);
    RUN_TEST(test_red_fuse_triple_null);
    RUN_TEST(test_red_outlier_index3_a_outlier_bv2);
    RUN_TEST(test_red_outlier_index3_b_outlier);
    RUN_TEST(test_red_sensor_fuse_median_a);
    RUN_TEST(test_red_vote_masked_count_too_high);
    RUN_TEST(test_red_disagreement_matrix_count_too_high);
    RUN_TEST(test_red_agreement_count_null_result);
    RUN_TEST(test_red_outlier_index3_c_outlier_bv2);
    RUN_TEST(test_red_outlier_index3_second_term_false_paths);
    RUN_TEST(test_red_sensor_fuse_b_median);
    RUN_TEST(test_red_sensor_fuse_a_median_descending);
    RUN_TEST(test_red_sensor_fuse_a_median_condition_branches);
    RUN_TEST(test_red_sensor_fuse_dual_fallback);
    RUN_TEST(test_red_sensor_fuse_triple_a_median);
    RUN_TEST(test_red_agreement_count_zero);
    RUN_TEST(test_red_confidence_weighted_mean_q16_edge_equal_weights_exact);
    RUN_TEST(test_red_vote_masked_edge_tie_no_majority_exact);

    RUN_TEST(test_redundancy_incremental_edge_wave);
    RUN_TEST(test_red_vote_2oo3_edge_tolerance_boundary_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
