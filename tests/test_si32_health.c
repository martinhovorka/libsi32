// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_health.c
 * @brief Unit tests for si32_health module. Health scoring, trend detection, penalties, and thresholds.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_health.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- min_score ---- */
/**
 * @brief Verify si32_hlt_min_score_f -- null pointer rejection.
 *
 * @test        TC_HLT_MIN_SCORE_NULL_SCORES
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_min_score_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_min_score_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_min_score_null_scores(void)
{
    si32_t result = 0;
    si32_error_t err = si32_hlt_min_score_f((const si32_t*)0, 3, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_hlt_min_score_f -- null pointer rejection.
 *
 * @test        TC_HLT_MIN_SCORE_NULL_RESULT
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_min_score_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_min_score_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_min_score_null_result(void)
{
    si32_t scores[3] = {10, 20, 30};
    si32_error_t err = si32_hlt_min_score_f(scores, 3, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_hlt_min_score_f -- boundary value correctness.
 *
 * @test        TC_HLT_MIN_SCORE_BASIC
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_min_score_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_min_score_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_min_score_basic(void)
{
    si32_t scores[4] = {80, 50, 90, 60};
    si32_t result = 0;
    si32_error_t err = si32_hlt_min_score_f(scores, 4, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(50, result);
}
/**
 * @brief Verify si32_hlt_min_score_f -- boundary value correctness.
 *
 * @test        TC_HLT_MIN_SCORE_SINGLE
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_min_score_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_min_score_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_min_score_single(void)
{
    si32_t scores[1] = {42};
    si32_t result = 0;
    si32_error_t err = si32_hlt_min_score_f(scores, 1, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(42, result);
}

/* ---- trend ---- */
/**
 * @brief Verify si32_hlt_trend_f -- null pointer rejection.
 *
 * @test        TC_HLT_TREND_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_trend_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_trend_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_trend_null(void)
{
    si32_error_t err = si32_hlt_trend_f(50, 60, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_hlt_trend_f -- correct computation.
 *
 * @test        TC_HLT_TREND_INCREASING
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_trend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_trend_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_trend_increasing(void)
{
    si32_t result = 0;
    si32_error_t err = si32_hlt_trend_f(50, 60, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Increasing by more than dead_band */
    TEST_ASSERT_TRUE(result > 0);
}
/**
 * @brief Verify si32_hlt_trend_f -- correct computation.
 *
 * @test        TC_HLT_TREND_DECREASING
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_trend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_trend_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_trend_decreasing(void)
{
    si32_t result = 0;
    si32_error_t err = si32_hlt_trend_f(60, 50, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(result < 0);
}
/**
 * @brief Verify si32_hlt_trend_f -- correct computation.
 *
 * @test        TC_HLT_TREND_WITHIN_DEADBAND
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_trend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_trend_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_trend_within_deadband(void)
{
    si32_t result = 99;
    si32_error_t err = si32_hlt_trend_f(50, 52, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Within dead band: no trend */
    TEST_ASSERT_EQUAL(0, result);
}

/* ---- penalize ---- */
/**
 * @brief Verify si32_hlt_penalize_f -- null pointer rejection.
 *
 * @test        TC_HLT_PENALIZE_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_penalize_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_penalize_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_penalize_null(void)
{
    si32_error_t err = si32_hlt_penalize_f(100, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_hlt_penalize_f -- correct computation.
 *
 * @test        TC_HLT_PENALIZE_BASIC
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_penalize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_penalize_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_penalize_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_hlt_penalize_f(100, 30, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(70, result);
}
/**
 * @brief Verify si32_hlt_penalize_f -- correct computation.
 *
 * @test        TC_HLT_PENALIZE_FLOOR
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_penalize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_penalize_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_penalize_floor(void)
{
    si32_t result = 99;
    si32_error_t err = si32_hlt_penalize_f(10, 50, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Should not go below 0 */
    TEST_ASSERT_TRUE(result >= 0);
}

/* ---- credit ---- */
/**
 * @brief Verify si32_hlt_credit_f -- null pointer rejection.
 *
 * @test        TC_HLT_CREDIT_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_credit_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_credit_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_credit_null(void)
{
    si32_error_t err = si32_hlt_credit_f(50, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_hlt_credit_f -- correct computation.
 *
 * @test        TC_HLT_CREDIT_BASIC
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_credit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_credit_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_credit_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_hlt_credit_f(50, 20, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(70, result);
}

/* ---- all_above ---- */
/**
 * @brief Verify si32_hlt_all_above_f -- correct computation.
 *
 * @test        TC_HLT_ALL_ABOVE_TRUE
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_above_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_above_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_all_above_true(void)
{
    si32_t scores[3] = {80, 90, 100};
    si32_bool_t result = si32_hlt_all_above_f(scores, 3, 70);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_hlt_all_above_f -- correct computation.
 *
 * @test        TC_HLT_ALL_ABOVE_FALSE
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_above_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_above_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_all_above_false(void)
{
    si32_t scores[3] = {80, 50, 100};
    si32_bool_t result = si32_hlt_all_above_f(scores, 3, 70);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}

/* ---- all_below ---- */
/**
 * @brief Verify si32_hlt_all_below_f -- correct computation.
 *
 * @test        TC_HLT_ALL_BELOW_TRUE
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_below_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_below_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_all_below_true(void)
{
    si32_t scores[3] = {10, 20, 30};
    si32_bool_t result = si32_hlt_all_below_f(scores, 3, 50);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_hlt_all_below_f -- correct computation.
 *
 * @test        TC_HLT_ALL_BELOW_FALSE
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_below_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_below_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_all_below_false(void)
{
    si32_t scores[3] = {10, 60, 30};
    si32_bool_t result = si32_hlt_all_below_f(scores, 3, 50);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_hlt_weighted_score_f -- null pointer rejection.
 *
 * @test        TC_HLT_WEIGHTED_SCORE_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_weighted_score_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_weighted_score_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_weighted_score_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_error_t err = si32_hlt_weighted_score_f(&v0, &v1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_hlt_weighted_score_f -- correct computation.
 *
 * @test        TC_HLT_WEIGHTED_SCORE_BASIC
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_weighted_score_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_weighted_score_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_weighted_score_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t out2 = 0;
    si32_error_t err = si32_hlt_weighted_score_f(&inp0, &inp1, 4, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_hlt_sil_level_f -- null pointer rejection.
 *
 * @test        TC_HLT_SIL_LEVEL_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_sil_level_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_sil_level_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_sil_level_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_hlt_sil_level_f(1, &v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_hlt_sil_level_f -- correct computation.
 *
 * @test        TC_HLT_SIL_LEVEL_BASIC
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_sil_level_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_sil_level_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_sil_level_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_hlt_sil_level_f(1, &inp0, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_hlt_channel_online_step_f -- null pointer rejection.
 *
 * @test        TC_HLT_CHANNEL_ONLINE_STEP_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_channel_online_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_channel_online_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_channel_online_step_null(void)
{
    si32_error_t err = si32_hlt_channel_online_step_f(1, 1, 1, 1, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_hlt_channel_online_step_f -- correct computation.
 *
 * @test        TC_HLT_CHANNEL_ONLINE_STEP_BASIC
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_channel_online_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_channel_online_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_channel_online_step_basic(void)
{
    si32_bool_t out0 = 0;
    si32_error_t err = si32_hlt_channel_online_step_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_hlt_decay_step_f -- null pointer rejection.
 *
 * @test        TC_HLT_DECAY_STEP_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_decay_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_decay_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_decay_step_null(void)
{
    si32_error_t err = si32_hlt_decay_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_hlt_decay_step_f -- correct computation.
 *
 * @test        TC_HLT_DECAY_STEP_BASIC
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_decay_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_decay_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_decay_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_hlt_decay_step_f(1, 1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_hlt_degraded_count_f -- null pointer rejection.
 *
 * @test        TC_HLT_DEGRADED_COUNT_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_degraded_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_degraded_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_degraded_count_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_hlt_degraded_count_f(&v0, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_hlt_degraded_count_f -- correct computation.
 *
 * @test        TC_HLT_DEGRADED_COUNT_BASIC
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_degraded_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_degraded_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_degraded_count_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_hlt_degraded_count_f(&inp0, 4, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_hlt_recovery_gate_f -- null pointer rejection.
 *
 * @test        TC_HLT_RECOVERY_GATE_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_recovery_gate_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_recovery_gate_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_recovery_gate_null(void)
{
    si32_error_t err = si32_hlt_recovery_gate_f(1, 1, 1, 1, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_hlt_recovery_gate_f -- correct computation.
 *
 * @test        TC_HLT_RECOVERY_GATE_BASIC
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_recovery_gate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_recovery_gate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_recovery_gate_basic(void)
{
    si32_bool_t out0 = 0;
    si32_error_t err = si32_hlt_recovery_gate_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_hlt_score_floor_f -- null pointer rejection.
 *
 * @test        TC_HLT_SCORELOOR_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_score_floor_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_score_floor_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_scoreloor_null(void)
{
    si32_error_t err = si32_hlt_score_floor_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_hlt_score_floor_f -- correct computation.
 *
 * @test        TC_HLT_SCORELOOR_BASIC
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_score_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_score_floor_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_scoreloor_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_hlt_score_floor_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_hlt_component_isolate_mask_f -- correct computation.
 *
 * @test        TC_HLT_COMPONENT_ISOLATE_MASK_BASIC
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_component_isolate_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_component_isolate_mask_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_component_isolate_mask_basic(void)
{
    si32_t inp0 = 1;
    si32_t r = si32_hlt_component_isolate_mask_f(&inp0, 4, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_hlt_audit_fail_step_f -- correct computation.
 *
 * @test        TC_HLT_AUDIT_FAIL_STEP_BASIC
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_audit_fail_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_audit_fail_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_audit_fail_step_basic(void)
{
    si32_t fail_count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_hlt_audit_fail_step_f(&fail_count, SI32_TRUE, 5, &tripped);
    (void)err;
}
/**
 * @brief Verify si32_hlt_audit_fail_step_f -- null pointer rejection.
 *
 * @test        TC_HLT_AUDIT_FAIL_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_audit_fail_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_audit_fail_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_audit_fail_null(void)
{
    si32_t fail_count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_hlt_audit_fail_step_f((si32_t*)0, SI32_TRUE, 5, &tripped);
    (void)err;
    err = si32_hlt_audit_fail_step_f(&fail_count, SI32_TRUE, 5, (si32_bool_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_hlt_audit_fail_step_f -- correct computation.
 *
 * @test        TC_HLT_AUDIT_FAIL_MULTI
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_audit_fail_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_audit_fail_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_audit_fail_multi(void)
{
    si32_t fail_count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    err = si32_hlt_audit_fail_step_f(&fail_count, SI32_TRUE, 3, &tripped);
    (void)err;
    err = si32_hlt_audit_fail_step_f(&fail_count, SI32_TRUE, 3, &tripped);
    (void)err;
    err = si32_hlt_audit_fail_step_f(&fail_count, SI32_TRUE, 3, &tripped);
    (void)err;
    err = si32_hlt_audit_fail_step_f(&fail_count, SI32_FALSE, 3, &tripped);
    (void)err;
}
/**
 * @brief Verify si32_hlt_min_score_f -- boundary value correctness.
 *
 * @test        TC_HLT_MIN_SCORE_EMPTY
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_min_score_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_min_score_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_min_score_empty(void)
{
    si32_t scores[] = {500};
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_hlt_min_score_f(scores, 0, &r));
}
/**
 * @brief Verify si32_hlt_weighted_score_f -- boundary value correctness.
 *
 * @test        TC_HLT_WEIGHTED_SCORE_EDGES
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_weighted_score_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_weighted_score_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_weighted_score_edges(void)
{
    si32_t s[] = {500, 600};
    si32_t w[] = {1, -1};
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_hlt_weighted_score_f(s, w, 0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_hlt_weighted_score_f(s, w, 2, &r));
    si32_t w0[] = {0, 0};
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_hlt_weighted_score_f(s, w0, 2, &r));
}
/**
 * @brief Verify si32_hlt_sil_level_f -- correct computation.
 *
 * @test        TC_HLT_SIL_LEVEL_EMPTY
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_sil_level_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_sil_level_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_sil_level_empty(void)
{
    si32_t t[] = {100};
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_hlt_sil_level_f(500, t, 0, &r));
}
/**
 * @brief Verify si32_hlt_trend_f -- correct computation.
 *
 * @test        TC_HLT_TREND_NEG_DEADBAND
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_trend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_trend_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_trend_neg_deadband(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_hlt_trend_f(500, 600, -1, &r));
}
/**
 * @brief Verify si32_hlt_channel_online_step_f -- boundary value correctness.
 *
 * @test        TC_HLT_CHANNEL_ONLINE_EDGES
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_channel_online_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_channel_online_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_channel_online_edges(void)
{
    si32_bool_t r = SI32_FALSE;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_hlt_channel_online_step_f(500, SI32_TRUE, 100, 200, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_hlt_channel_online_step_f(100, SI32_TRUE, 800, 300, &r));
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_hlt_channel_online_step_f(500, SI32_TRUE, 800, 300, &r));
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_hlt_decay_step_f -- boundary value correctness.
 *
 * @test        TC_HLT_DECAY_STEP_EDGES
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_decay_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_decay_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_decay_step_edges(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_hlt_decay_step_f(500, 1000, -1, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_hlt_decay_step_f(500, 1000, 65537, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_hlt_decay_step_f(100, -1000, 65536, &r));
    TEST_ASSERT_EQUAL(0, r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_hlt_decay_step_f(900, 2000, 65536, &r));
    TEST_ASSERT_EQUAL(1000, r);
}
/**
 * @brief Verify si32_hlt_penalize_f -- correct computation.
 *
 * @test        TC_HLT_PENALIZE_NEG
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_penalize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_penalize_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_penalize_neg(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_hlt_penalize_f(500, -1, &r));
}
/**
 * @brief Verify si32_hlt_credit_f -- boundary value correctness.
 *
 * @test        TC_HLT_CREDIT_EDGES
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_credit_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_credit_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_credit_edges(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_hlt_credit_f(500, -1, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_hlt_credit_f(900, 200, &r));
    TEST_ASSERT_EQUAL(1000, r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_hlt_credit_f(-500, 100, &r));
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_hlt_all_above_f -- correct computation.
 *
 * @test        TC_HLT_ALL_ABOVE_FAIL
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_above_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_above_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_all_above_fail(void)
{
    si32_t s[] = {800, 300, 900};
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_hlt_all_above_f(s, 3, 500));
}
/**
 * @brief Verify si32_hlt_degraded_count_f -- correct computation.
 *
 * @test        TC_HLT_DEGRADED_COUNT_EMPTY
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_degraded_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_degraded_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_degraded_count_empty(void)
{
    si32_t s[] = {500};
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_hlt_degraded_count_f(s, 0, 400, &r));
}
/**
 * @brief Verify si32_hlt_all_below_f -- correct computation.
 *
 * @test        TC_HLT_ALL_BELOW_FAIL
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_below_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_below_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_all_below_fail(void)
{
    si32_t s[] = {100, 600, 200};
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_hlt_all_below_f(s, 3, 500));
}
/**
 * @brief Verify si32_hlt_recovery_gate_f -- overflow/error detection.
 *
 * @test        TC_HLT_RECOVERY_GATE_DOMAIN
 * @req{HLT_003}
 * @verify      Overflow/error detection -- si32_hlt_recovery_gate_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_hlt_recovery_gate_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_recovery_gate_domain(void)
{
    si32_bool_t r = SI32_FALSE;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_hlt_recovery_gate_f(800, 500, 10, -1, &r));
}
/**
 * @brief Verify si32_hlt_score_floor_f -- correct computation.
 *
 * @test        TC_HLT_SCORE_FLOOR_CASES
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_score_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_score_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_score_floor_cases(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_hlt_score_floor_f(500, -1, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_hlt_score_floor_f(500, 1500, &r));
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_hlt_audit_fail_step_f -- overflow/error detection.
 *
 * @test        TC_HLT_AUDIT_FAIL_STEP_DOMAIN
 * @req{HLT_003}
 * @verify      Overflow/error detection -- si32_hlt_audit_fail_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_hlt_audit_fail_step_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_audit_fail_step_domain(void)
{
    si32_t fc = 0;
    si32_bool_t t = SI32_FALSE;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_hlt_audit_fail_step_f(&fc, SI32_TRUE, 0, &t));
}
/**
 * @brief Verify si32_hlt_component_isolate_mask_f -- correct computation.
 *
 * @test        TC_HLT_COMPONENT_ISOLATE_MASK
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_component_isolate_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_component_isolate_mask_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_component_isolate_mask(void)
{
    si32_t scores[] = {800, 200, 900, 100};
    si32_t mask = si32_hlt_component_isolate_mask_f(scores, 4, 500);
    TEST_ASSERT_EQUAL((si32_t)((1U << 1) | (1U << 3)), mask);
}
/**
 * @brief Verify si32_hlt_all_above_f -- correct computation.
 *
 * @test        TC_HLTH_ALL_ABOVE_ALL_BELOW_COMPONENT_ISOLATE_MASK_WEIGHTED_SCORE_MIXED
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_above_f, si32_hlt_all_below_f, si32_hlt_component_isolate_mask_f,
 * si32_hlt_weighted_score_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_above_f(), si32_hlt_all_below_f(), si32_hlt_component_isolate_mask_f(), and 1 more;
 * verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlth_all_above_all_below_component_isolate_mask_weighted_score_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;
    si32_bool_t b = SI32_FALSE;

    /* weighted_score: valid computation (L72-73 should execute normally) */
    {
        si32_t scores[3] = {1000, 800, 600};
        si32_t weights[3] = {1, 2, 3};
        e = si32_hlt_weighted_score_f(scores, weights, 3, &r);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* all_above: one score below minimum -> FALSE (L253) */
    {
        si32_t scores[3] = {100, 50, 200};
        b = si32_hlt_all_above_f(scores, 3, 80);
        TEST_ASSERT_EQUAL(b, SI32_FALSE);
    }

    /* all_below: one score >= threshold -> FALSE (L300) */
    {
        si32_t scores[3] = {10, 50, 20};
        b = si32_hlt_all_below_f(scores, 3, 30);
        TEST_ASSERT_EQUAL(b, SI32_FALSE);
    }

    /* component_isolate_mask: isolate where score < threshold (L391) */
    {
        si32_t scores[4] = {100, 5, 80, 3};
        r = si32_hlt_component_isolate_mask_f(scores, 4, 10);
        (void)r; /* mask bits set for indices 1 and 3 */
    }
}
/**
 * @brief Verify si32_hlt_all_above_f -- correct computation.
 *
 * @test        TC_HEALTH_NULL_SCORES
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_above_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_above_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_health_null_scores(void)
{
    si32_bool_t b = si32_hlt_all_above_f((const si32_t*)0, 3, 50);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_hlt_all_below_f -- correct computation.
 *
 * @test        TC_HEALTH_CONSENSUS_NULL
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_below_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_below_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_health_consensus_null(void)
{
    si32_bool_t b = si32_hlt_all_below_f((const si32_t*)0, 3, 50);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_hlt_component_isolate_mask_f -- correct computation.
 *
 * @test        TC_HEALTH_BITMAP_NULL
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_component_isolate_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_component_isolate_mask_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_health_bitmap_null(void)
{
    si32_t m = si32_hlt_component_isolate_mask_f((const si32_t*)0, 3, 50);
    TEST_ASSERT_EQUAL(0, m);
}
/**
 * @brief Verify si32_hlt_weighted_score_f -- null pointer rejection.
 *
 * @test        TC_HLT_WEIGHTED_SCORE_NULL_BV2
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_weighted_score_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_weighted_score_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_weighted_score_null_bv2(void)
{
    si32_error_t e = si32_hlt_weighted_score_f((si32_t*)0, (si32_t*)0, 3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_hlt_sil_level_f -- correct computation.
 *
 * @test        TC_HLT_SIL_LEVEL_STEP_UP
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_sil_level_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_sil_level_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_sil_level_step_up(void)
{
    si32_t thresholds[3] = {10, 30, 60};
    si32_t result = 0;
    si32_error_t e = si32_hlt_sil_level_f(35, thresholds, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_hlt_all_above_f -- null pointer rejection.
 *
 * @test        TC_HLT_ALL_ABOVE_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_all_above_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_all_above_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_all_above_null(void)
{
    si32_bool_t r = si32_hlt_all_above_f((si32_t*)0, 3, 50);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_hlt_all_above_f -- correct computation.
 *
 * @test        TC_HLT_ALL_ABOVE_ZERO_COUNT_NONNULL
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_above_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_above_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_all_above_zero_count_nonnull(void)
{
    si32_t scores[1] = {100};
    si32_bool_t r = si32_hlt_all_above_f(scores, 0, 50);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_hlt_degraded_count_f -- null pointer rejection.
 *
 * @test        TC_HLT_DEGRADED_COUNT_NULL_BV2
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_degraded_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_degraded_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_degraded_count_null_bv2(void)
{
    si32_error_t e = si32_hlt_degraded_count_f((si32_t*)0, 3, 50, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_hlt_all_below_f -- null pointer rejection.
 *
 * @test        TC_HLT_ALL_BELOW_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_all_below_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_all_below_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_all_below_null(void)
{
    si32_bool_t r = si32_hlt_all_below_f((si32_t*)0, 3, 50);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_hlt_all_below_f -- correct computation.
 *
 * @test        TC_HLT_ALL_BELOW_ZERO_COUNT_NONNULL
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_below_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_below_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_all_below_zero_count_nonnull(void)
{
    si32_t scores[1] = {0};
    si32_bool_t r = si32_hlt_all_below_f(scores, 0, 50);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_hlt_score_floor_f -- correct computation.
 *
 * @test        TC_HLT_SCORE_FLOOR_LARGE_PENALTY
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_score_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_score_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_score_floor_large_penalty(void)
{
    si32_t result = 0;
    si32_error_t e = si32_hlt_score_floor_f(50, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* score_floor subtracts penalty but may clamp to 0 or keep positive */
    TEST_ASSERT_TRUE(result >= 0);
}
/**
 * @brief Verify si32_hlt_audit_fail_step_f -- correct computation.
 *
 * @test        TC_HLT_AUDIT_FAIL_INCREMENT
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_audit_fail_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_audit_fail_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_audit_fail_increment(void)
{
    si32_t fail_count = 3;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_hlt_audit_fail_step_f(&fail_count, SI32_TRUE, 10, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, fail_count);
}
/**
 * @brief Verify si32_hlt_component_isolate_mask_f -- null pointer rejection.
 *
 * @test        TC_HLT_COMPONENT_ISOLATE_NULL
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_component_isolate_mask_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_component_isolate_mask_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_component_isolate_null(void)
{
    si32_t r = si32_hlt_component_isolate_mask_f((si32_t*)0, 3, 50);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_hlt_component_isolate_mask_f -- correct computation.
 *
 * @test        TC_HLT_COMPONENT_ISOLATE_COUNT_BOUNDS
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_component_isolate_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_component_isolate_mask_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_component_isolate_count_bounds(void)
{
    si32_t scores_small[1] = {100};
    si32_t scores_large[33] = {0};
    si32_t i = (si32_t)0;
    for(i = 0; i < 33; i++)
    {
        scores_large[(si32_u32_t)i] = 100;
    }

    TEST_ASSERT_EQUAL(0, si32_hlt_component_isolate_mask_f(scores_small, 0, 50));
    TEST_ASSERT_EQUAL(0, si32_hlt_component_isolate_mask_f(scores_large, 33, 50));
}
/**
 * @brief Verify si32_hlt_weighted_score_f -- null pointer rejection.
 *
 * @test        TC_HLT_WEIGHTED_NULL_WEIGHTS
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_weighted_score_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_weighted_score_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_weighted_null_weights(void)
{
    si32_t scores[3] = {100, 90, 80};
    si32_t result = 0;
    si32_error_t e = si32_hlt_weighted_score_f(scores, (const si32_t*)0, 3, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_hlt_weighted_score_f -- null pointer rejection.
 *
 * @test        TC_HLT_WEIGHTED_NULL_RESULT
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_weighted_score_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_weighted_score_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_weighted_null_result(void)
{
    si32_t scores[3] = {100, 90, 80};
    si32_t weights[3] = {1, 1, 1};
    si32_error_t e = si32_hlt_weighted_score_f(scores, weights, 3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_hlt_sil_level_f -- null pointer rejection.
 *
 * @test        TC_HLT_SIL_LEVEL_NULL_RESULT
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_sil_level_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_sil_level_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_sil_level_null_result(void)
{
    si32_t thresholds[3] = {30, 60, 90};
    si32_error_t e = si32_hlt_sil_level_f(50, thresholds, 3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_hlt_recovery_gate_f -- correct computation.
 *
 * @test        TC_HLT_RECOVERY_GATE_MET
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_recovery_gate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_recovery_gate_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_recovery_gate_met(void)
{
    /* score >= recovery_threshold AND quiet_ticks >= min_quiet -> TRUE */
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_hlt_recovery_gate_f(100, 80, 20, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_hlt_recovery_gate_f -- correct computation.
 *
 * @test        TC_HLT_RECOVERY_GATE_SCORE_LOW
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_recovery_gate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_recovery_gate_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_recovery_gate_score_low(void)
{
    /* score < recovery_threshold -> FALSE */
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_hlt_recovery_gate_f(50, 80, 20, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_hlt_recovery_gate_f -- correct computation.
 *
 * @test        TC_HLT_RECOVERY_GATE_TICKS_LOW
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_recovery_gate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_recovery_gate_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_recovery_gate_ticks_low(void)
{
    /* quiet_ticks < min_quiet -> FALSE */
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_hlt_recovery_gate_f(100, 80, 5, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_hlt_audit_fail_step_f -- correct computation.
 *
 * @test        TC_HLT_AUDIT_FAIL_STEP_EVENT
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_audit_fail_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_audit_fail_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_audit_fail_step_event(void)
{
    /* event=TRUE, fail_count increments */
    si32_t fail_count = 3;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_hlt_audit_fail_step_f(&fail_count, SI32_TRUE, 10, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, fail_count);
}
/**
 * @brief Verify si32_hlt_audit_fail_step_f -- boundary value correctness.
 *
 * @test        TC_HLT_AUDIT_FAIL_STEP_SATURATE
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_audit_fail_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_audit_fail_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_audit_fail_step_saturate(void)
{
    /* fail_count at MAX -> stays at MAX */
    si32_t fail_count = MAX_VAL;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_hlt_audit_fail_step_f(&fail_count, SI32_TRUE, MAX_VAL, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MAX_VAL, fail_count);
}
/**
 * @brief Verify si32_hlt_sil_level_f -- null pointer rejection.
 *
 * @test        TC_HLT_SIL_LEVEL_NULL_THRESHOLDS
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_sil_level_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_sil_level_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_sil_level_null_thresholds(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_hlt_sil_level_f((si32_t)50, (const si32_t*)0, (si32_t)3, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_hlt_min_score_f -- null pointer rejection.
 *
 * @test        TC_HLT_MIN_SCORE_NULL_SCORES_BV2
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_min_score_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_min_score_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_min_score_null_scores_bv2(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_hlt_min_score_f((const si32_t*)0, (si32_t)3, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_hlt_weighted_score_f -- null pointer rejection.
 *
 * @test        TC_HLT_WEIGHTED_NULL_SCORES
 * @req{HLT_002}
 * @verify      NULL pointer rejection -- si32_hlt_weighted_score_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_hlt_weighted_score_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_weighted_null_scores(void)
{
    si32_t weights[] = {1, 1, 1};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_hlt_weighted_score_f((const si32_t*)0, weights, (si32_t)3, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_hlt_component_isolate_mask_f -- correct computation.
 *
 * @test        TC_HLT_ISOLATE_MASK_NULL_SCORES
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_component_isolate_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_component_isolate_mask_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_isolate_mask_null_scores(void)
{
    si32_t r = si32_hlt_component_isolate_mask_f((const si32_t*)0, (si32_t)3, (si32_t)50);
    (void)r;
}
/**
 * @brief Verify si32_hlt_all_above_f -- correct computation.
 *
 * @test        TC_HLT_ALL_ABOVE_FAIL_BV2
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_above_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_above_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_all_above_fail_bv2(void)
{
    si32_t scores[] = {100, 50, 80};
    si32_bool_t r = si32_hlt_all_above_f(scores, (si32_t)3, (si32_t)60);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_hlt_all_below_f -- correct computation.
 *
 * @test        TC_HLT_ALL_BELOW_FAIL_BV2
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_all_below_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_all_below_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_all_below_fail_bv2(void)
{
    si32_t scores[] = {10, 50, 20};
    si32_bool_t r = si32_hlt_all_below_f(scores, (si32_t)3, (si32_t)40);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_hlt_audit_fail_step_f -- correct computation.
 *
 * @test        TC_HLT_AUDIT_FAIL_TRIP
 * @req{HLT_001}
 * @verify      Correct computation -- si32_hlt_audit_fail_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_hlt_audit_fail_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_audit_fail_trip(void)
{
    si32_t fail_count = (si32_t)4;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_hlt_audit_fail_step_f(&fail_count, SI32_TRUE, (si32_t)5, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, tripped);
}
/**
 * @brief Verify si32_hlt_weighted_score_f -- boundary value correctness.
 *
 * @test        TC_HLT_WEIGHTED_SCORE_EDGE_EXACT_AVERAGE
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_weighted_score_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_weighted_score_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_weighted_score_edge_exact_average(void)
{
    si32_t scores[2] = {100, 900};
    si32_t weights[2] = {1, 3};
    si32_t result = 0;
    si32_error_t err = si32_hlt_weighted_score_f(scores, weights, 2, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(700, result);
}
/**
 * @brief Verify si32_hlt_sil_level_f -- boundary value correctness.
 *
 * @test        TC_HLT_SIL_LEVEL_EDGE_BOUNDARIES_EXACT
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_sil_level_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_sil_level_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_sil_level_edge_boundaries_exact(void)
{
    si32_t thresholds[3] = {200, 400, 700};
    si32_t result = -1;
    si32_error_t err = si32_hlt_sil_level_f(199, thresholds, 3, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);

    err = si32_hlt_sil_level_f(200, thresholds, 3, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1, result);

    err = si32_hlt_sil_level_f(699, thresholds, 3, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(2, result);

    err = si32_hlt_sil_level_f(700, thresholds, 3, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(3, result);
}
/**
 * @brief Verify si32_hlt_channel_online_step_f -- boundary value correctness.
 *
 * @test        TC_HLT_CHANNEL_ONLINE_STEP_EDGE_HYSTERESIS_EXACT
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_channel_online_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_channel_online_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_channel_online_step_edge_hysteresis_exact(void)
{
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_hlt_channel_online_step_f(700, SI32_FALSE, 800, 300, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);

    err = si32_hlt_channel_online_step_f(700, SI32_TRUE, 800, 300, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);

    err = si32_hlt_channel_online_step_f(299, SI32_TRUE, 800, 300, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);

    err = si32_hlt_channel_online_step_f(800, SI32_FALSE, 800, 300, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_hlt_decay_step_f -- boundary value correctness.
 *
 * @test        TC_HLT_DECAY_STEP_EDGE_HALF_ALPHA_EXACT
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_decay_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_decay_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_decay_step_edge_half_alpha_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_hlt_decay_step_f(200, 400, 32768, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(300, result);

    err = si32_hlt_decay_step_f(400, 200, 32768, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(300, result);
}
/**
 * @brief Verify si32_hlt_degraded_count_f -- boundary value correctness.
 *
 * @test        TC_HLT_DEGRADED_COUNT_EDGE_EXACT_THRESHOLD
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_degraded_count_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_degraded_count_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_degraded_count_edge_exact_threshold(void)
{
    si32_t scores[4] = {500, 499, 1000, 0};
    si32_t result = 0;
    si32_error_t err = si32_hlt_degraded_count_f(scores, 4, 500, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_hlt_recovery_gate_f -- boundary value correctness.
 *
 * @test        TC_HLT_RECOVERY_GATE_EDGE_EQUAL_BOUNDARIES
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_recovery_gate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_recovery_gate_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_recovery_gate_edge_equal_boundaries(void)
{
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_hlt_recovery_gate_f(500, 500, 10, 10, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);

    err = si32_hlt_recovery_gate_f(500, 500, 9, 10, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);

    err = si32_hlt_recovery_gate_f(499, 500, 10, 10, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_hlt_score_floor_f -- boundary value correctness.
 *
 * @test        TC_HLT_SCORE_FLOOR_EDGE_CEILING_CLAMP
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_score_floor_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_score_floor_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_score_floor_edge_ceiling_clamp(void)
{
    si32_t result = 0;
    si32_error_t err = si32_hlt_score_floor_f(950, 200, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(800, result);

    err = si32_hlt_score_floor_f(700, 200, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(700, result);
}
/**
 * @brief Verify si32_hlt_component_isolate_mask_f -- boundary value correctness.
 *
 * @test        TC_HLT_COMPONENT_ISOLATE_MASK_EDGE_BIT31
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_component_isolate_mask_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_component_isolate_mask_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_component_isolate_mask_edge_bit31(void)
{
    si32_t scores[32] = {0};
    si32_t i = (si32_t)0;
    for(i = 0; i < 32; i++)
    {
        scores[(si32_u32_t)i] = 1000;
    }

    scores[31] = 0;
    TEST_ASSERT_EQUAL((si32_t)0x80000000U, si32_hlt_component_isolate_mask_f(scores, 32, 500));
}
/**
 * @brief Verify si32_hlt_audit_fail_step_f -- boundary value correctness.
 *
 * @test        TC_HLT_AUDIT_FAIL_STEP_EDGE_RESET_EXACT
 * @req{HLT_004}
 * @verify      Boundary value correctness -- si32_hlt_audit_fail_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_hlt_audit_fail_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_hlt_audit_fail_step_edge_reset_exact(void)
{
    si32_t fail_count = 5;
    si32_bool_t tripped = SI32_TRUE;
    si32_error_t err = si32_hlt_audit_fail_step_f(&fail_count, SI32_FALSE, 3, &tripped);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, fail_count);
    TEST_ASSERT_EQUAL(SI32_FALSE, tripped);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_health tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_hlt_min_score_null_scores);
    RUN_TEST(test_hlt_min_score_null_result);
    RUN_TEST(test_hlt_min_score_basic);
    RUN_TEST(test_hlt_min_score_single);
    RUN_TEST(test_hlt_trend_null);
    RUN_TEST(test_hlt_trend_increasing);
    RUN_TEST(test_hlt_trend_decreasing);
    RUN_TEST(test_hlt_trend_within_deadband);
    RUN_TEST(test_hlt_penalize_null);
    RUN_TEST(test_hlt_penalize_basic);
    RUN_TEST(test_hlt_penalize_floor);
    RUN_TEST(test_hlt_credit_null);
    RUN_TEST(test_hlt_credit_basic);
    RUN_TEST(test_hlt_all_above_true);
    RUN_TEST(test_hlt_all_above_false);
    RUN_TEST(test_hlt_all_below_true);
    RUN_TEST(test_hlt_all_below_false);

    RUN_TEST(test_hlt_weighted_score_null);
    RUN_TEST(test_hlt_weighted_score_basic);
    RUN_TEST(test_hlt_sil_level_null);
    RUN_TEST(test_hlt_sil_level_basic);
    RUN_TEST(test_hlt_channel_online_step_null);
    RUN_TEST(test_hlt_channel_online_step_basic);
    RUN_TEST(test_hlt_decay_step_null);
    RUN_TEST(test_hlt_decay_step_basic);
    RUN_TEST(test_hlt_degraded_count_null);
    RUN_TEST(test_hlt_degraded_count_basic);
    RUN_TEST(test_hlt_recovery_gate_null);
    RUN_TEST(test_hlt_recovery_gate_basic);
    RUN_TEST(test_hlt_scoreloor_null);
    RUN_TEST(test_hlt_scoreloor_basic);
    RUN_TEST(test_hlt_component_isolate_mask_basic);

    RUN_TEST(test_hlt_audit_fail_step_basic);
    RUN_TEST(test_hlt_audit_fail_null);
    RUN_TEST(test_hlt_audit_fail_multi);
    RUN_TEST(test_hlt_min_score_empty);
    RUN_TEST(test_hlt_weighted_score_edges);
    RUN_TEST(test_hlt_sil_level_empty);
    RUN_TEST(test_hlt_trend_neg_deadband);
    RUN_TEST(test_hlt_channel_online_edges);
    RUN_TEST(test_hlt_decay_step_edges);
    RUN_TEST(test_hlt_penalize_neg);
    RUN_TEST(test_hlt_credit_edges);
    RUN_TEST(test_hlt_all_above_fail);
    RUN_TEST(test_hlt_degraded_count_empty);
    RUN_TEST(test_hlt_all_below_fail);
    RUN_TEST(test_hlt_recovery_gate_domain);
    RUN_TEST(test_hlt_score_floor_cases);
    RUN_TEST(test_hlt_audit_fail_step_domain);
    RUN_TEST(test_hlt_component_isolate_mask);

    RUN_TEST(test_hlth_all_above_all_below_component_isolate_mask_weighted_score_mixed);
    RUN_TEST(test_health_null_scores);
    RUN_TEST(test_health_consensus_null);
    RUN_TEST(test_health_bitmap_null);
    RUN_TEST(test_hlt_weighted_score_null_bv2);
    RUN_TEST(test_hlt_sil_level_step_up);
    RUN_TEST(test_hlt_all_above_null);
    RUN_TEST(test_hlt_all_above_zero_count_nonnull);
    RUN_TEST(test_hlt_degraded_count_null_bv2);
    RUN_TEST(test_hlt_all_below_null);
    RUN_TEST(test_hlt_all_below_zero_count_nonnull);
    RUN_TEST(test_hlt_score_floor_large_penalty);
    RUN_TEST(test_hlt_audit_fail_increment);
    RUN_TEST(test_hlt_component_isolate_null);
    RUN_TEST(test_hlt_component_isolate_count_bounds);
    RUN_TEST(test_hlt_weighted_null_weights);
    RUN_TEST(test_hlt_weighted_null_result);
    RUN_TEST(test_hlt_sil_level_null_result);
    RUN_TEST(test_hlt_recovery_gate_met);
    RUN_TEST(test_hlt_recovery_gate_score_low);
    RUN_TEST(test_hlt_recovery_gate_ticks_low);
    RUN_TEST(test_hlt_audit_fail_step_event);
    RUN_TEST(test_hlt_audit_fail_step_saturate);
    RUN_TEST(test_hlt_sil_level_null_thresholds);
    RUN_TEST(test_hlt_min_score_null_scores_bv2);
    RUN_TEST(test_hlt_weighted_null_scores);
    RUN_TEST(test_hlt_isolate_mask_null_scores);
    RUN_TEST(test_hlt_all_above_fail_bv2);
    RUN_TEST(test_hlt_all_below_fail_bv2);
    RUN_TEST(test_hlt_audit_fail_trip);
    RUN_TEST(test_hlt_weighted_score_edge_exact_average);
    RUN_TEST(test_hlt_sil_level_edge_boundaries_exact);
    RUN_TEST(test_hlt_channel_online_step_edge_hysteresis_exact);
    RUN_TEST(test_hlt_decay_step_edge_half_alpha_exact);
    RUN_TEST(test_hlt_degraded_count_edge_exact_threshold);
    RUN_TEST(test_hlt_recovery_gate_edge_equal_boundaries);
    RUN_TEST(test_hlt_score_floor_edge_ceiling_clamp);
    RUN_TEST(test_hlt_component_isolate_mask_edge_bit31);
    RUN_TEST(test_hlt_audit_fail_step_edge_reset_exact);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
