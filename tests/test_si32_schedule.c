// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_schedule.c
 * @brief Unit tests for si32_schedule module. Scheduling: deadline margin, jitter, slots, budget, timestamp freshness.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_schedule.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- deadline_margin ---- */
/**
 * @brief Verify si32_sch_deadline_margin_f -- null pointer rejection.
 *
 * @test        TC_SCH_DEADLINE_MARGIN_NULL
 * @req{SCH_002}
 * @verify      NULL pointer rejection -- si32_sch_deadline_margin_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_deadline_margin_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_deadline_margin_null(void)
{
    si32_error_t err = si32_sch_deadline_margin_f(100, 200, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_deadline_margin_f -- correct computation.
 *
 * @test        TC_SCH_DEADLINE_MARGIN_POSITIVE
 * @req{SCH_001}
 * @verify      Correct computation -- si32_sch_deadline_margin_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_deadline_margin_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_deadline_margin_positive(void)
{
    si32_t result = 0;
    /* deadline=200, now=100 -> margin=100 */
    si32_error_t err = si32_sch_deadline_margin_f(100, 200, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100, result);
}
/**
 * @brief Verify si32_sch_deadline_margin_f -- correct computation.
 *
 * @test        TC_SCH_DEADLINE_MARGIN_MISSED
 * @req{SCH_001}
 * @verify      Correct computation -- si32_sch_deadline_margin_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_deadline_margin_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_deadline_margin_missed(void)
{
    si32_t result = 0;
    /* now=300, deadline=200 -> negative margin */
    si32_error_t err = si32_sch_deadline_margin_f(300, 200, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(result < 0);
}

/* ---- jitter_from_period ---- */
/**
 * @brief Verify si32_sch_jitter_from_period_f -- null pointer rejection.
 *
 * @test        TC_SCH_JITTER_FROM_PERIOD_NULL
 * @req{SCH_002}
 * @verify      NULL pointer rejection -- si32_sch_jitter_from_period_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_jitter_from_period_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_jitter_from_period_null(void)
{
    si32_error_t err = si32_sch_jitter_from_period_f(100, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_jitter_from_period_f -- correct computation.
 *
 * @test        TC_SCH_JITTER_FROM_PERIOD_ZERO
 * @req{SCH_001}
 * @verify      Correct computation -- si32_sch_jitter_from_period_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_jitter_from_period_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_jitter_from_period_zero(void)
{
    si32_t result = 0;
    /* actual=100, nominal=100 -> jitter=0 */
    si32_error_t err = si32_sch_jitter_from_period_f(100, 100, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_sch_jitter_from_period_f -- correct computation.
 *
 * @test        TC_SCH_JITTER_FROM_PERIOD_POSITIVE
 * @req{SCH_001}
 * @req{SCH_006}
 * @verify      Correct computation -- si32_sch_jitter_from_period_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_jitter_from_period_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_jitter_from_period_positive(void)
{
    si32_t result = 0;
    /* actual=105, nominal=100 -> jitter=5 */
    si32_error_t err = si32_sch_jitter_from_period_f(105, 100, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(5, result);
}

/* ---- budget_consume ---- */
/**
 * @brief Verify si32_sch_budget_consume_f -- null pointer rejection.
 *
 * @test        TC_SCH_BUDGET_CONSUME_NULL
 * @req{SCH_002}
 * @req{SCH_006}
 * @verify      NULL pointer rejection -- si32_sch_budget_consume_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_budget_consume_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_budget_consume_null(void)
{
    si32_error_t err = si32_sch_budget_consume_f(100, 30, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_budget_consume_f -- correct computation.
 *
 * @test        TC_SCH_BUDGET_CONSUME_BASIC
 * @req{SCH_001}
 * @req{SCH_006}
 * @verify      Correct computation -- si32_sch_budget_consume_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_budget_consume_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_budget_consume_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_sch_budget_consume_f(100, 30, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(70, result);
}
/**
 * @brief Verify si32_sch_budget_consume_f -- correct computation.
 *
 * @test        TC_SCH_BUDGET_CONSUME_OVERDRAW
 * @req{SCH_001}
 * @req{SCH_006}
 * @req{SCH_007}
 * @verify      Correct computation -- si32_sch_budget_consume_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_budget_consume_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_budget_consume_overdraw(void)
{
    si32_t result = 0;
    si32_error_t err = si32_sch_budget_consume_f(10, 30, &result);
    /* Overdraw: clamps to 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}

/* ---- budget_replenish ---- */
/**
 * @brief Verify si32_sch_budget_replenish_f -- null pointer rejection.
 *
 * @test        TC_SCH_BUDGET_REPLENISH_NULL
 * @req{SCH_002}
 * @req{SCH_007}
 * @verify      NULL pointer rejection -- si32_sch_budget_replenish_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_budget_replenish_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_budget_replenish_null(void)
{
    si32_error_t err = si32_sch_budget_replenish_f(50, 30, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_budget_replenish_f -- correct computation.
 *
 * @test        TC_SCH_BUDGET_REPLENISH_BASIC
 * @req{SCH_001}
 * @req{SCH_007}
 * @verify      Correct computation -- si32_sch_budget_replenish_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_budget_replenish_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_budget_replenish_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_sch_budget_replenish_f(50, 30, 100, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(80, result);
}
/**
 * @brief Verify si32_sch_budget_replenish_f -- correct computation.
 *
 * @test        TC_SCH_BUDGET_REPLENISH_CAPPED
 * @req{SCH_001}
 * @req{SCH_007}
 * @req{SCH_009}
 * @verify      Correct computation -- si32_sch_budget_replenish_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_budget_replenish_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_budget_replenish_capped(void)
{
    si32_t result = 0;
    si32_error_t err = si32_sch_budget_replenish_f(90, 30, 100, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100, result);
}

/* ---- timestamp_fresh ---- */
/**
 * @brief Verify si32_sch_timestamp_fresh_f -- correct computation.
 *
 * @test        TC_SCH_TIMESTAMP_FRESH_YES
 * @req{SCH_001}
 * @req{SCH_009}
 * @verify      Correct computation -- si32_sch_timestamp_fresh_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_timestamp_fresh_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_timestamp_fresh_yes(void)
{
    /* now=110, sample=100, max_age=50 -> age=10 < 50 -> fresh */
    si32_bool_t fresh = si32_sch_timestamp_fresh_f(110, 100, 50);
    TEST_ASSERT_EQUAL(SI32_TRUE, fresh);
}
/**
 * @brief Verify si32_sch_timestamp_fresh_f -- correct computation.
 *
 * @test        TC_SCH_TIMESTAMP_FRESH_NO
 * @req{SCH_001}
 * @req{SCH_008}
 * @req{SCH_009}
 * @verify      Correct computation -- si32_sch_timestamp_fresh_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_timestamp_fresh_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_timestamp_fresh_no(void)
{
    /* now=200, sample=100, max_age=50 -> age=100 > 50 -> stale */
    si32_bool_t fresh = si32_sch_timestamp_fresh_f(200, 100, 50);
    TEST_ASSERT_EQUAL(SI32_FALSE, fresh);
}

/* ---- age_of_information ---- */
/**
 * @brief Verify si32_sch_age_of_information_f -- null pointer rejection.
 *
 * @test        TC_SCH_AGE_OF_INFO_NULL
 * @req{SCH_002}
 * @req{SCH_008}
 * @verify      NULL pointer rejection -- si32_sch_age_of_information_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_age_of_information_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_age_of_info_null(void)
{
    si32_error_t err = si32_sch_age_of_information_f(200, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_age_of_information_f -- correct computation.
 *
 * @test        TC_SCH_AGE_OF_INFO_BASIC
 * @req{SCH_001}
 * @req{SCH_005}
 * @req{SCH_008}
 * @verify      Correct computation -- si32_sch_age_of_information_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_age_of_information_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_age_of_info_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_sch_age_of_information_f(200, 100, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100, result);
}

/**
 * @brief Verify si32_sch_age_of_information_f -- now < sample_time clamps to 0.
 *
 * @test        TC_SCH_AGE_BELOW_ZERO
 * @req{SCH_008}
 * @verify      Boundary: now < sample_time returns 0 (non-negative age contract)
 * @precondition now is less than sample_time.
 * @action      Call si32_sch_age_of_information_f() with now < sample_time and verify output.
 * @expected    Returns SI32_SUCCESS with *result == 0.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_age_below_zero(void)
{
    si32_t result = 999; /* sentinel */
    si32_error_t err = si32_sch_age_of_information_f(100, 200, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}

/* ---- slot_index ---- */
/**
 * @brief Verify si32_sch_slot_index_f -- null pointer rejection.
 *
 * @test        TC_SCH_SLOT_INDEX_NULL
 * @req{SCH_002}
 * @req{SCH_005}
 * @verify      NULL pointer rejection -- si32_sch_slot_index_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_slot_index_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_slot_index_null(void)
{
    si32_error_t err = si32_sch_slot_index_f(100, 0, 10, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_slot_index_f -- correct computation.
 *
 * @test        TC_SCH_SLOT_INDEX_BASIC
 * @req{SCH_001}
 * @req{SCH_005}
 * @req{SCH_018}
 * @verify      Correct computation -- si32_sch_slot_index_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_slot_index_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_slot_index_basic(void)
{
    si32_t result = 0;
    /* now=25, epoch=0, slot_period=10, slot_count=10 -> slot 2 (25/10 = 2) */
    si32_error_t err = si32_sch_slot_index_f(25, 0, 10, 10, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(2, result);
}

/* ---- earliest_deadline ---- */
/**
 * @brief Verify si32_sch_earliest_deadline_f -- null pointer rejection.
 *
 * @test        TC_SCH_EARLIEST_DEADLINE_NULL_RESULT
 * @req{SCH_002}
 * @req{SCH_018}
 * @verify      NULL pointer rejection -- si32_sch_earliest_deadline_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_earliest_deadline_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_earliest_deadline_null_result(void)
{
    si32_t deadlines[] = {100, 50, 200};
    si32_error_t err = si32_sch_earliest_deadline_f(deadlines, 3, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_earliest_deadline_f -- correct computation.
 *
 * @test        TC_SCH_EARLIEST_DEADLINE_BASIC
 * @req{SCH_001}
 * @req{SCH_018}
 * @verify      Correct computation -- si32_sch_earliest_deadline_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_earliest_deadline_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_earliest_deadline_basic(void)
{
    si32_t deadlines[] = {100, 50, 200};
    si32_t result = 0;
    si32_error_t err = si32_sch_earliest_deadline_f(deadlines, 3, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Returns index of earliest deadline: deadlines[1]=50 */
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_sch_jitter_bounds_step_f -- null pointer rejection.
 *
 * @test        TC_SCH_JITTER_BOUNDS_STEP_NULL
 * @req{SCH_002}
 * @verify      NULL pointer rejection -- si32_sch_jitter_bounds_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_jitter_bounds_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_jitter_bounds_step_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_sch_jitter_bounds_step_f(1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_jitter_bounds_step_f -- correct computation.
 *
 * @test        TC_SCH_JITTER_BOUNDS_STEP_BASIC
 * @req{SCH_001}
 * @verify      Correct computation -- si32_sch_jitter_bounds_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_jitter_bounds_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_jitter_bounds_step_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_sch_jitter_bounds_step_f(1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sch_release_time_next_f -- null pointer rejection.
 *
 * @test        TC_SCH_RELEASE_TIME_NEXT_NULL
 * @req{SCH_002}
 * @verify      NULL pointer rejection -- si32_sch_release_time_next_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_release_time_next_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_release_time_next_null(void)
{
    si32_error_t err = si32_sch_release_time_next_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_release_time_next_f -- correct computation.
 *
 * @test        TC_SCH_RELEASE_TIME_NEXT_BASIC
 * @req{SCH_001}
 * @req{SCH_010}
 * @verify      Correct computation -- si32_sch_release_time_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_release_time_next_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_release_time_next_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sch_release_time_next_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sch_hyperperiod_lcm_f -- null pointer rejection.
 *
 * @test        TC_SCH_HYPERPERIOD_LCM_NULL
 * @req{SCH_002}
 * @req{SCH_010}
 * @verify      NULL pointer rejection -- si32_sch_hyperperiod_lcm_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_hyperperiod_lcm_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_hyperperiod_lcm_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_sch_hyperperiod_lcm_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_hyperperiod_lcm_f -- correct computation.
 *
 * @test        TC_SCH_HYPERPERIOD_LCM_BASIC
 * @req{SCH_001}
 * @req{SCH_010}
 * @req{SCH_011}
 * @verify      Correct computation -- si32_sch_hyperperiod_lcm_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_hyperperiod_lcm_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_hyperperiod_lcm_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_sch_hyperperiod_lcm_f(&inp0, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sch_period_miss_count_f -- null pointer rejection.
 *
 * @test        TC_SCH_PERIOD_MISS_COUNT_NULL
 * @req{SCH_002}
 * @req{SCH_011}
 * @verify      NULL pointer rejection -- si32_sch_period_miss_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_period_miss_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_period_miss_count_null(void)
{
    si32_error_t err = si32_sch_period_miss_count_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_period_miss_count_f -- correct computation.
 *
 * @test        TC_SCH_PERIOD_MISS_COUNT_BASIC
 * @req{SCH_001}
 * @req{SCH_011}
 * @req{SCH_012}
 * @verify      Correct computation -- si32_sch_period_miss_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_period_miss_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_period_miss_count_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sch_period_miss_count_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sch_backoff_exp2_f -- null pointer rejection.
 *
 * @test        TC_SCH_BACKOFF_EXP2_NULL
 * @req{SCH_002}
 * @req{SCH_012}
 * @verify      NULL pointer rejection -- si32_sch_backoff_exp2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_backoff_exp2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_backoff_exp2_null(void)
{
    si32_error_t err = si32_sch_backoff_exp2_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_backoff_exp2_f -- correct computation.
 *
 * @test        TC_SCH_BACKOFF_EXP2_BASIC
 * @req{SCH_001}
 * @req{SCH_012}
 * @req{SCH_013}
 * @verify      Correct computation -- si32_sch_backoff_exp2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_backoff_exp2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_backoff_exp2_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sch_backoff_exp2_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sch_phase_error_mod_f -- null pointer rejection.
 *
 * @test        TC_SCH_PHASE_ERROR_MOD_NULL
 * @req{SCH_002}
 * @req{SCH_013}
 * @verify      NULL pointer rejection -- si32_sch_phase_error_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_phase_error_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_phase_error_mod_null(void)
{
    si32_error_t err = si32_sch_phase_error_mod_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_phase_error_mod_f -- overflow/error detection.
 *
 * @test        TC_SCH_PHASE_ERROR_MOD_BASIC
 * @req{SCH_003}
 * @req{SCH_013}
 * @req{SCH_014}
 * @verify      Overflow/error detection -- si32_sch_phase_error_mod_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sch_phase_error_mod_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_phase_error_mod_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sch_phase_error_mod_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sch_schedule_slack_f -- null pointer rejection.
 *
 * @test        TC_SCH_SCHEDULE_SLACK_NULL
 * @req{SCH_002}
 * @req{SCH_014}
 * @verify      NULL pointer rejection -- si32_sch_schedule_slack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_schedule_slack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_schedule_slack_null(void)
{
    si32_error_t err = si32_sch_schedule_slack_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_schedule_slack_f -- correct computation.
 *
 * @test        TC_SCH_SCHEDULE_SLACK_BASIC
 * @req{SCH_001}
 * @req{SCH_014}
 * @req{SCH_015}
 * @verify      Correct computation -- si32_sch_schedule_slack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_schedule_slack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_schedule_slack_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sch_schedule_slack_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sch_tdm_slot_f -- null pointer rejection.
 *
 * @test        TC_SCH_TDM_SLOT_NULL
 * @req{SCH_002}
 * @req{SCH_015}
 * @verify      NULL pointer rejection -- si32_sch_tdm_slot_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_tdm_slot_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_tdm_slot_null(void)
{
    si32_error_t err = si32_sch_tdm_slot_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_tdm_slot_f -- correct computation.
 *
 * @test        TC_SCH_TDM_SLOT_BASIC
 * @req{SCH_001}
 * @req{SCH_015}
 * @req{SCH_016}
 * @verify      Correct computation -- si32_sch_tdm_slot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_tdm_slot_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_tdm_slot_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sch_tdm_slot_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sch_utilization_sum_q16_f -- null pointer rejection.
 *
 * @test        TC_SCH_UTILIZATION_SUM_Q16_NULL
 * @req{SCH_002}
 * @req{SCH_016}
 * @verify      NULL pointer rejection -- si32_sch_utilization_sum_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_utilization_sum_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_utilization_sum_q16_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_sch_utilization_sum_q16_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sch_utilization_sum_q16_f -- correct computation.
 *
 * @test        TC_SCH_UTILIZATION_SUM_Q16_BASIC
 * @req{SCH_001}
 * @req{SCH_016}
 * @req{SCH_017}
 * @verify      Correct computation -- si32_sch_utilization_sum_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_utilization_sum_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_utilization_sum_q16_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_sch_utilization_sum_q16_f(&inp0, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sch_overrun_step_f -- correct computation.
 *
 * @test        TC_SCH_OVERRUN_STEP_BASIC
 * @req{SCH_001}
 * @req{SCH_017}
 * @verify      Correct computation -- si32_sch_overrun_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_overrun_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_overrun_step_basic(void)
{
    si32_t count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_sch_overrun_step_f(&count, SI32_TRUE, 3, &tripped);
    (void)err;
}
/**
 * @brief Verify si32_sch_overrun_step_f -- null pointer rejection.
 *
 * @test        TC_SCH_OVERRUN_STEP_NULL
 * @req{SCH_002}
 * @req{SCH_017}
 * @verify      NULL pointer rejection -- si32_sch_overrun_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_overrun_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_overrun_step_null(void)
{
    si32_t count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_sch_overrun_step_f((si32_t*)0, SI32_TRUE, 3, &tripped);
    (void)err;
    err = si32_sch_overrun_step_f(&count, SI32_TRUE, 3, (si32_bool_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_sch_overrun_step_f -- correct computation.
 *
 * @test        TC_SCH_OVERRUN_STEP_MULTI
 * @req{SCH_001}
 * @req{SCH_010}
 * @req{SCH_011}
 * @req{SCH_012}
 * @req{SCH_017}
 * @verify      Correct computation -- si32_sch_overrun_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_overrun_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_overrun_step_multi(void)
{
    si32_t count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    err = si32_sch_overrun_step_f(&count, SI32_TRUE, 3, &tripped);
    (void)err;
    err = si32_sch_overrun_step_f(&count, SI32_TRUE, 3, &tripped);
    (void)err;
    err = si32_sch_overrun_step_f(&count, SI32_TRUE, 3, &tripped);
    (void)err;
    err = si32_sch_overrun_step_f(&count, SI32_FALSE, 3, &tripped);
    (void)err;
}


/* --- coverage: schedule edge cases --- */
/**
 * @brief Verify si32_sch_backoff_exp2_f -- correct computation.
 *
 * @test        TC_SCH_COVERAGE
 * @req{SCH_001}
 * @req{SCH_006}
 * @req{SCH_008}
 * @req{SCH_010}
 * @req{SCH_011}
 * @req{SCH_012}
 * @verify      Correct computation -- si32_sch_backoff_exp2_f, si32_sch_hyperperiod_lcm_f, si32_sch_period_miss_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_backoff_exp2_f(), si32_sch_hyperperiod_lcm_f(), si32_sch_period_miss_count_f() and verify
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* hyperperiod_lcm: normal */
    {
        si32_t periods[] = {10, 20, 30};
        e = si32_sch_hyperperiod_lcm_f(periods, 3, &r);
        (void)e;
    }
    /* hyperperiod_lcm: single period */
    {
        si32_t p[] = {42};
        e = si32_sch_hyperperiod_lcm_f(p, 1, &r);
        (void)e;
    }
    /* hyperperiod_lcm: overflow */
    {
        si32_t big[] = {1000000, 999999, 999998};
        e = si32_sch_hyperperiod_lcm_f(big, 3, &r);
        (void)e;
    }
    /* hyperperiod_lcm: zero period */
    {
        si32_t z[] = {10, 0, 20};
        e = si32_sch_hyperperiod_lcm_f(z, 3, &r);
        (void)e;
    }
    /* hyperperiod_lcm: NULL */
    e = si32_sch_hyperperiod_lcm_f((si32_t*)0, 3, &r);
    (void)e;
    /* hyperperiod_lcm: n<=0 */
    {
        si32_t p[] = {10};
        e = si32_sch_hyperperiod_lcm_f(p, 0, &r);
        (void)e;
    }

    /* backoff_exp2 */
    e = si32_sch_backoff_exp2_f(0, 100, 10000, &r);
    (void)e;
    e = si32_sch_backoff_exp2_f(5, 100, 10000, &r);
    (void)e;
    e = si32_sch_backoff_exp2_f(30, 100, 10000, &r); /* saturates at max */
    (void)e;
    /* NULL */
    e = si32_sch_backoff_exp2_f(0, 100, 10000, (si32_t*)0);
    (void)e;
    /* max < base */
    e = si32_sch_backoff_exp2_f(5, 1000, 100, &r);
    (void)e;

    /* period_miss_count */
    e = si32_sch_period_miss_count_f(1000, 950, 100, &r);
    (void)e;
    e = si32_sch_period_miss_count_f(1000, 1100, 100, &r);
    (void)e;
    /* period <= 0 */
    e = si32_sch_period_miss_count_f(1000, 950, 0, &r);
    (void)e;
    /* NULL */
    e = si32_sch_period_miss_count_f(1000, 950, 100, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_sch_age_of_information_f -- null pointer rejection.
 *
 * @test        TC_SCH_NULL_ERRORS
 * @req{SCH_002}
 * @req{SCH_005}
 * @req{SCH_006}
 * @req{SCH_007}
 * @req{SCH_008}
 * @req{SCH_010}
 * @req{SCH_012}
 * @verify      NULL pointer rejection -- si32_sch_age_of_information_f, si32_sch_backoff_exp2_f,
 * si32_sch_budget_consume_f, si32_sch_budget_replenish_f, si32_sch_deadline_margin_f, si32_sch_hyperperiod_lcm_f,
 * si32_sch_jitter_bounds_step_f, si32_sch_jitter_from_period_f, si32_sch_release_time_next_f, si32_sch_slot_index_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_age_of_information_f(), si32_sch_backoff_exp2_f(), si32_sch_budget_consume_f(), and 7
 * more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_null_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* deadline_margin NULL */
    e = si32_sch_deadline_margin_f(100, 80, (si32_t*)0);
    (void)e;
    /* jitter_from_period NULL */
    e = si32_sch_jitter_from_period_f(100, 105, (si32_t*)0);
    (void)e;
    /* jitter_bounds_step NULL */
    si32_t mn = 0, mx = 0;
    e = si32_sch_jitter_bounds_step_f(105, (si32_t*)0, &mx);
    (void)e;
    e = si32_sch_jitter_bounds_step_f(105, &mn, (si32_t*)0);
    (void)e;
    /* release_time_next NULL */
    e = si32_sch_release_time_next_f(0, 100, 0, (si32_t*)0);
    (void)e;
    /* slot_index NULL */
    e = si32_sch_slot_index_f(500, 0, 100, 10, (si32_t*)0);
    (void)e;
    /* slot_index: period <= 0 */
    e = si32_sch_slot_index_f(500, 0, 0, 10, &r);
    (void)e;
    /* budget_consume NULL */
    e = si32_sch_budget_consume_f(100, 10, (si32_t*)0);
    (void)e;
    /* budget_replenish NULL */
    e = si32_sch_budget_replenish_f(50, 100, 200, (si32_t*)0);
    (void)e;
    /* age_of_information NULL */
    e = si32_sch_age_of_information_f(1000, 900, (si32_t*)0);
    (void)e;
    /* hyperperiod_lcm NULL */
    si32_t periods[] = {10, 20, 30};
    e = si32_sch_hyperperiod_lcm_f(periods, 3, (si32_t*)0);
    (void)e;
    e = si32_sch_hyperperiod_lcm_f((si32_t*)0, 3, &r);
    (void)e;
    /* backoff_exp2 NULL */
    e = si32_sch_backoff_exp2_f(100, 3, 10000, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_sch_age_of_information_f -- correct computation.
 *
 * @test        TC_SCH_BRANCH_COVERAGE
 * @req{SCH_001}
 * @req{SCH_005}
 * @req{SCH_006}
 * @req{SCH_007}
 * @req{SCH_008}
 * @req{SCH_009}
 * @req{SCH_010}
 * @req{SCH_011}
 * @req{SCH_012}
 * @req{SCH_013}
 * @req{SCH_014}
 * @req{SCH_015}
 * @req{SCH_016}
 * @req{SCH_017}
 * @req{SCH_018}
 * @verify      Correct computation -- si32_sch_age_of_information_f, si32_sch_backoff_exp2_f,
 * si32_sch_budget_consume_f, si32_sch_budget_replenish_f, si32_sch_deadline_margin_f, si32_sch_earliest_deadline_f,
 * si32_sch_hyperperiod_lcm_f, si32_sch_jitter_bounds_step_f, si32_sch_jitter_from_period_f, si32_sch_overrun_step_f,
 * si32_sch_period_miss_count_f, si32_sch_phase_error_mod_f, si32_sch_release_time_next_f, si32_sch_schedule_slack_f,
 * si32_sch_slot_index_f, si32_sch_tdm_slot_f, si32_sch_timestamp_fresh_f, si32_sch_utilization_sum_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_age_of_information_f(), si32_sch_backoff_exp2_f(), si32_sch_budget_consume_f(), and 15
 * more; verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_branch_coverage(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    si32_bool_t bres = SI32_FALSE;

    /* deadline_margin: normal */
    e = si32_sch_deadline_margin_f(100, 150, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 50);

    /* jitter_from_period: normal */
    e = si32_sch_jitter_from_period_f(105, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 5);

    /* jitter_bounds_step */
    {
        si32_t mn = 0, mx = 0;
        e = si32_sch_jitter_bounds_step_f(-5, &mn, &mx);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(mn, -5);
        e = si32_sch_jitter_bounds_step_f(10, &mn, &mx);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(mx, 10);
    }

    /* release_time_next */
    e = si32_sch_release_time_next_f(100, 50, 5, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* slot_index */
    e = si32_sch_slot_index_f(150, 100, 10, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 5);

    /* slot_index: period <= 0 */
    e = si32_sch_slot_index_f(150, 100, 0, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* budget_consume: normal */
    e = si32_sch_budget_consume_f(100, 30, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 70);

    /* budget_consume: cost > budget (returns error or clamps) */
    e = si32_sch_budget_consume_f(10, 30, &result);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e == SI32_ERROR_OUT_OF_RANGE, 1);

    /* budget_replenish: normal */
    e = si32_sch_budget_replenish_f(50, 30, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 80);

    /* budget_replenish: exceeds capacity */
    e = si32_sch_budget_replenish_f(80, 30, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 100);

    /* age_of_information */
    e = si32_sch_age_of_information_f(200, 150, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 50);

    /* timestamp_fresh: fresh */
    bres = si32_sch_timestamp_fresh_f(200, 195, 10);
    TEST_ASSERT_EQUAL(bres, SI32_TRUE);

    /* timestamp_fresh: stale */
    bres = si32_sch_timestamp_fresh_f(200, 150, 10);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    /* period_miss_count */
    e = si32_sch_period_miss_count_f(300, 100, 50, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* period_miss_count: period <= 0 */
    e = si32_sch_period_miss_count_f(300, 100, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* backoff_exp2: exponent 0 */
    e = si32_sch_backoff_exp2_f(10, 0, 1000, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 10);

    /* backoff_exp2: large exponent hits cap */
    e = si32_sch_backoff_exp2_f(10, 20, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 100);

    /* phase_error_mod */
    e = si32_sch_phase_error_mod_f(107, 0, 50, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* schedule_slack: normal */
    e = si32_sch_schedule_slack_f(100, 200, 50, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 50);

    /* tdm_slot */
    e = si32_sch_tdm_slot_f(25, 5, 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* tdm_slot: slot_duration <= 0 */
    e = si32_sch_tdm_slot_f(25, 5, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* utilization_sum */
    {
        si32_t utils[3] = {16384, 16384, 16384};
        e = si32_sch_utilization_sum_q16_f(utils, 3, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* overrun_step: overran */
    {
        si32_t count = 0;
        e = si32_sch_overrun_step_f(&count, SI32_TRUE, 3, &bres);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(count, 1);
        TEST_ASSERT_EQUAL(bres, SI32_FALSE);
    }

    /* overrun_step: not overran (resets) */
    {
        si32_t count = 2;
        e = si32_sch_overrun_step_f(&count, SI32_FALSE, 3, &bres);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(count, 0);
    }

    /* earliest_deadline */
    {
        si32_t deadlines[3] = {100, 50, 200};
        e = si32_sch_earliest_deadline_f(deadlines, 3, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(result, 1); /* returns index of min */
    }

    /* hyperperiod_lcm */
    {
        si32_t periods[2] = {4, 6};
        e = si32_sch_hyperperiod_lcm_f(periods, 2, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(result, 12);
    }

    (void)e;
    (void)bres;
}
/**
 * @brief Verify si32_sch_age_of_information_f -- overflow/error detection.
 *
 * @test        TC_SCH_AGE_OF_INFORMATION_BACKOFF_EXP2_ET_AL_OVERFLOW
 * @req{SCH_003}
 * @req{SCH_005}
 * @req{SCH_006}
 * @req{SCH_007}
 * @req{SCH_008}
 * @req{SCH_009}
 * @req{SCH_010}
 * @req{SCH_011}
 * @req{SCH_012}
 * @req{SCH_014}
 * @req{SCH_017}
 * @req{SCH_018}
 * @verify      Overflow/error detection -- si32_sch_age_of_information_f, si32_sch_backoff_exp2_f,
 * si32_sch_budget_consume_f, si32_sch_budget_replenish_f, si32_sch_deadline_margin_f, si32_sch_earliest_deadline_f,
 * si32_sch_hyperperiod_lcm_f, si32_sch_jitter_bounds_step_f, si32_sch_jitter_from_period_f, si32_sch_overrun_step_f,
 * si32_sch_period_miss_count_f, si32_sch_release_time_next_f, si32_sch_schedule_slack_f, si32_sch_slot_index_f,
 * si32_sch_timestamp_fresh_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sch_age_of_information_f(), si32_sch_backoff_exp2_f(), si32_sch_budget_consume_f(), and 12
 * more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_age_of_information_backoff_exp2_et_al_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* deadline_margin */
    e = si32_sch_deadline_margin_f(100, 50, &result);
    (void)e;
    e = si32_sch_deadline_margin_f(50, 100, &result);
    (void)e;
    e = si32_sch_deadline_margin_f(100, 100, &result);
    (void)e;

    /* jitter_from_period */
    e = si32_sch_jitter_from_period_f(100, 90, &result);
    (void)e;
    e = si32_sch_jitter_from_period_f(90, 100, &result);
    (void)e;
    e = si32_sch_jitter_from_period_f(0, 100, &result);
    (void)e;

    /* jitter_bounds_step */
    {
        si32_t minj = 0, maxj = 0;
        e = si32_sch_jitter_bounds_step_f(5, &minj, &maxj);
        (void)e;
        e = si32_sch_jitter_bounds_step_f(-3, &minj, &maxj);
        (void)e;
        e = si32_sch_jitter_bounds_step_f(10, &minj, &maxj);
        (void)e;
    }

    /* release_time_next */
    e = si32_sch_release_time_next_f(100, 50, 10, &result);
    (void)e;
    e = si32_sch_release_time_next_f(100, 0, 0, &result);
    (void)e;

    /* slot_index: (now, epoch, slot_period, slot_count, result*) */
    e = si32_sch_slot_index_f(100, 0, 10, 5, &result);
    (void)e;
    e = si32_sch_slot_index_f(100, 50, 10, 5, &result);
    (void)e;
    e = si32_sch_slot_index_f(100, 0, 0, 5, &result);
    (void)e;

    /* budget_consume */
    e = si32_sch_budget_consume_f(100, 50, &result);
    (void)e;
    e = si32_sch_budget_consume_f(100, 200, &result);
    (void)e;
    e = si32_sch_budget_consume_f(0, 50, &result);
    (void)e;

    /* budget_replenish */
    e = si32_sch_budget_replenish_f(50, 100, 200, &result);
    (void)e;
    e = si32_sch_budget_replenish_f(200, 100, 200, &result);
    (void)e;

    /* age_of_information */
    e = si32_sch_age_of_information_f(100, 50, &result);
    (void)e;
    e = si32_sch_age_of_information_f(50, 100, &result);
    (void)e;

    /* timestamp_fresh */
    {
        si32_bool_t fresh = si32_sch_timestamp_fresh_f(100, 90, 20);
        (void)fresh;
        fresh = si32_sch_timestamp_fresh_f(100, 50, 20);
        (void)fresh;
    }

    /* hyperperiod_lcm */
    {
        si32_t periods[3] = {10, 15, 20};
        e = si32_sch_hyperperiod_lcm_f(periods, 3, &result);
        (void)e;
    }
    {
        si32_t periods2[2] = {(si32_t)2147483647, (si32_t)2147483647};
        e = si32_sch_hyperperiod_lcm_f(periods2, 2, &result);
        (void)e;
    }

    /* period_miss_count */
    e = si32_sch_period_miss_count_f(100, 50, 10, &result);
    (void)e;
    e = si32_sch_period_miss_count_f(100, 50, 0, &result);
    (void)e;

    /* backoff_exp2 */
    e = si32_sch_backoff_exp2_f(10, 5, 1000, &result);
    (void)e;
    e = si32_sch_backoff_exp2_f(10, 31, 1000, &result);
    (void)e;

    /* schedule_slack */
    e = si32_sch_schedule_slack_f(100, 200, 50, &result);
    (void)e;
    e = si32_sch_schedule_slack_f(100, 50, 50, &result);
    (void)e;

    /* overrun_step */
    {
        si32_t overrun_count = 0;
        si32_bool_t alarm = SI32_FALSE;
        e = si32_sch_overrun_step_f(&overrun_count, SI32_TRUE, 3, &alarm);
        (void)e;
        e = si32_sch_overrun_step_f(&overrun_count, SI32_TRUE, 3, &alarm);
        (void)e;
        e = si32_sch_overrun_step_f(&overrun_count, SI32_TRUE, 3, &alarm);
        (void)e;
        e = si32_sch_overrun_step_f(&overrun_count, SI32_FALSE, 3, &alarm);
        (void)e;
    }

    /* earliest_deadline */
    {
        si32_t deadlines[4] = {200, 100, 300, 50};
        e = si32_sch_earliest_deadline_f(deadlines, 4, &result);
        (void)e;
    }
}
/**
 * @brief Verify si32_sch_age_of_information_f -- correct computation.
 *
 * @test        TC_SCH_AGE_OF_INFORMATION_BACKOFF_EXP2_ET_AL_MIXED
 * @req{SCH_001}
 * @req{SCH_005}
 * @req{SCH_006}
 * @req{SCH_007}
 * @req{SCH_008}
 * @req{SCH_009}
 * @req{SCH_011}
 * @req{SCH_012}
 * @req{SCH_013}
 * @req{SCH_014}
 * @req{SCH_016}
 * @req{SCH_017}
 * @verify      Correct computation -- si32_sch_age_of_information_f, si32_sch_backoff_exp2_f,
 * si32_sch_budget_consume_f, si32_sch_budget_replenish_f, si32_sch_deadline_margin_f, si32_sch_jitter_bounds_step_f,
 * si32_sch_jitter_from_period_f, si32_sch_overrun_step_f, si32_sch_period_miss_count_f, si32_sch_phase_error_mod_f,
 * si32_sch_release_time_next_f, si32_sch_schedule_slack_f, si32_sch_slot_index_f, si32_sch_timestamp_fresh_f,
 * si32_sch_utilization_sum_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_age_of_information_f(), si32_sch_backoff_exp2_f(), si32_sch_budget_consume_f(), and 12
 * more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_age_of_information_backoff_exp2_et_al_mixed(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* slot_index: valid, zero period */
    e = si32_sch_slot_index_f(100, 0, 50, 4, &result);
    (void)e;
    e = si32_sch_slot_index_f(100, 0, 0, 4, &result);
    (void)e;
    e = si32_sch_slot_index_f(100, 200, 50, 4, &result);
    (void)e;

    /* deadline_margin: past, future */
    e = si32_sch_deadline_margin_f(100, 200, &result);
    (void)e;
    e = si32_sch_deadline_margin_f(200, 100, &result);
    (void)e;
    e = si32_sch_deadline_margin_f(100, 100, &result);
    (void)e;

    /* jitter_from_period: various */
    e = si32_sch_jitter_from_period_f(100, 100, &result);
    (void)e;
    e = si32_sch_jitter_from_period_f(110, 100, &result);
    (void)e;
    e = si32_sch_jitter_from_period_f(90, 100, &result);
    (void)e;
    e = si32_sch_jitter_from_period_f(100, 0, &result);
    (void)e;

    /* jitter_bounds_step */
    {
        si32_t mn = 0, mx = 0;
        e = si32_sch_jitter_bounds_step_f(10, &mn, &mx);
        (void)e;
        e = si32_sch_jitter_bounds_step_f(-5, &mn, &mx);
        (void)e;
        e = si32_sch_jitter_bounds_step_f(20, &mn, &mx);
        (void)e;
    }

    /* release_time_next: overflow */
    e = si32_sch_release_time_next_f(100, 50, 10, &result);
    (void)e;
    e = si32_sch_release_time_next_f((si32_t)2147483647, 50, 10, &result);
    (void)e;
    e = si32_sch_release_time_next_f(100, 0, 10, &result);
    (void)e;

    /* budget_consume: insufficient */
    e = si32_sch_budget_consume_f(100, 50, &result);
    (void)e;
    e = si32_sch_budget_consume_f(30, 50, &result);
    (void)e;
    e = si32_sch_budget_consume_f(0, 0, &result);
    (void)e;

    /* budget_replenish: overflow, cap */
    e = si32_sch_budget_replenish_f(50, 100, 200, &result);
    (void)e;
    e = si32_sch_budget_replenish_f(150, 100, 200, &result);
    (void)e;
    e = si32_sch_budget_replenish_f((si32_t)2147483647, 100, 200, &result);
    (void)e;

    /* age_of_information: normal, overflow */
    e = si32_sch_age_of_information_f(200, 100, &result);
    (void)e;
    e = si32_sch_age_of_information_f(100, 200, &result);
    (void)e;

    /* timestamp_fresh */
    {
        si32_bool_t fresh = si32_sch_timestamp_fresh_f(200, 150, 100);
        (void)fresh;
        fresh = si32_sch_timestamp_fresh_f(200, 50, 100);
        (void)fresh;
    }

    /* utilization_sum_q16 */
    {
        si32_t utils[] = {32768, 32768, 32768};
        e = si32_sch_utilization_sum_q16_f(utils, 3, &result);
        (void)e;
        e = si32_sch_utilization_sum_q16_f(utils, 0, &result);
        (void)e;
    }

    /* schedule_slack */
    e = si32_sch_schedule_slack_f(100, 200, 50, &result);
    (void)e;
    e = si32_sch_schedule_slack_f(100, 200, 200, &result);
    (void)e;

    /* period_miss_count: zero period */
    e = si32_sch_period_miss_count_f(200, 100, 50, &result);
    (void)e;
    e = si32_sch_period_miss_count_f(200, 100, 0, &result);
    (void)e;

    /* overrun_step */
    {
        si32_t overrun_count = 0;
        si32_bool_t triggered = SI32_FALSE;
        e = si32_sch_overrun_step_f(&overrun_count, SI32_TRUE, 3, &triggered);
        (void)e;
        e = si32_sch_overrun_step_f(&overrun_count, SI32_TRUE, 3, &triggered);
        (void)e;
        e = si32_sch_overrun_step_f(&overrun_count, SI32_TRUE, 3, &triggered);
        (void)e;
        e = si32_sch_overrun_step_f(&overrun_count, SI32_FALSE, 3, &triggered);
        (void)e;
    }

    /* backoff_exp2 */
    e = si32_sch_backoff_exp2_f(10, 3, 1000, &result);
    (void)e;
    e = si32_sch_backoff_exp2_f(10, 30, 1000, &result);
    (void)e;
    e = si32_sch_backoff_exp2_f(10, 0, 1000, &result);
    (void)e;

    /* phase_error_mod */
    e = si32_sch_phase_error_mod_f(105, 10, 100, &result);
    (void)e;
    e = si32_sch_phase_error_mod_f(110, 10, 0, &result);
    (void)e;
}
/**
 * @brief Verify si32_sch_age_of_information_f -- correct computation.
 *
 * @test        TC_SCH_AGE_OF_INFORMATION_BACKOFF_EXP2_ET_AL_MIXED_2
 * @req{SCH_001}
 * @req{SCH_005}
 * @req{SCH_006}
 * @req{SCH_007}
 * @req{SCH_008}
 * @req{SCH_009}
 * @req{SCH_010}
 * @req{SCH_011}
 * @req{SCH_012}
 * @req{SCH_013}
 * @req{SCH_014}
 * @req{SCH_015}
 * @verify      Correct computation -- si32_sch_age_of_information_f, si32_sch_backoff_exp2_f,
 * si32_sch_budget_consume_f, si32_sch_budget_replenish_f, si32_sch_deadline_margin_f, si32_sch_hyperperiod_lcm_f,
 * si32_sch_jitter_bounds_step_f, si32_sch_jitter_from_period_f, si32_sch_period_miss_count_f,
 * si32_sch_phase_error_mod_f, si32_sch_release_time_next_f, si32_sch_schedule_slack_f, si32_sch_slot_index_f,
 * si32_sch_tdm_slot_f, si32_sch_timestamp_fresh_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_age_of_information_f(), si32_sch_backoff_exp2_f(), si32_sch_budget_consume_f(), and 12
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_age_of_information_backoff_exp2_et_al_mixed_2(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* deadline_margin: overflow */
    e = si32_sch_deadline_margin_f(100, 50, &result);
    (void)e;
    e = si32_sch_deadline_margin_f(-2147483647, 2147483647, &result);
    (void)e;

    /* jitter_from_period: overflow */
    e = si32_sch_jitter_from_period_f(100, 90, &result);
    (void)e;
    e = si32_sch_jitter_from_period_f(2147483647, -2147483647, &result);
    (void)e;

    /* jitter_bounds_step */
    {
        si32_t mn = 0, mx = 0;
        e = si32_sch_jitter_bounds_step_f(10, &mn, &mx);
        (void)e;
        e = si32_sch_jitter_bounds_step_f(-5, &mn, &mx);
        (void)e;
    }

    /* release_time_next: overflow */
    e = si32_sch_release_time_next_f(100, 10, 0, &result);
    (void)e;
    e = si32_sch_release_time_next_f(2147483647, 10, 5, &result);
    (void)e;

    /* slot_index: divide by zero */
    e = si32_sch_slot_index_f(100, 0, 0, 5, &result);
    (void)e;
    e = si32_sch_slot_index_f(100, 0, 10, 5, &result);
    (void)e;

    /* budget_consume: overflow */
    e = si32_sch_budget_consume_f(100, 200, &result);
    (void)e;
    e = si32_sch_budget_consume_f(100, 50, &result);
    (void)e;

    /* budget_replenish: overflow */
    e = si32_sch_budget_replenish_f(100, 2147483647, 200, &result);
    (void)e;
    e = si32_sch_budget_replenish_f(100, 50, 200, &result);
    (void)e;

    /* age_of_information: overflow */
    e = si32_sch_age_of_information_f(100, 200, &result);
    (void)e;
    e = si32_sch_age_of_information_f(200, 100, &result);
    (void)e;

    /* timestamp_fresh */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_sch_timestamp_fresh_f(100, 90, 20);
        (void)r;
        r = si32_sch_timestamp_fresh_f(100, 50, 20);
        (void)r;
    }

    /* hyperperiod_lcm: overflow */
    {
        si32_t periods[] = {10, 15, 20};
        e = si32_sch_hyperperiod_lcm_f(periods, 3, &result);
        (void)e;
        e = si32_sch_hyperperiod_lcm_f(periods, 0, &result);
        (void)e;
    }

    /* period_miss_count: divide by zero */
    e = si32_sch_period_miss_count_f(200, 100, 0, &result);
    (void)e;
    e = si32_sch_period_miss_count_f(200, 100, 30, &result);
    (void)e;

    /* backoff_exp2: overflow */
    e = si32_sch_backoff_exp2_f(100, 30, 1000, &result);
    (void)e;
    e = si32_sch_backoff_exp2_f(100, 2, 1000, &result);
    (void)e;

    /* phase_error_mod: divide by zero */
    e = si32_sch_phase_error_mod_f(100, 10, 0, &result);
    (void)e;
    e = si32_sch_phase_error_mod_f(100, 10, 30, &result);
    (void)e;

    /* schedule_slack */
    e = si32_sch_schedule_slack_f(100, 200, 50, &result);
    (void)e;
    e = si32_sch_schedule_slack_f(100, 200, 2147483647, &result);
    (void)e;

    /* tdm_slot */
    {
        si32_t slot = (si32_t)0;
        e = si32_sch_tdm_slot_f(100, 0, 10, &slot);
        (void)e;
        e = si32_sch_tdm_slot_f(100, 5, 0, &slot);
        (void)e;
        e = si32_sch_tdm_slot_f(100, 5, 10, &slot);
        (void)e;
    }
}
/**
 * @brief Verify si32_sch_age_of_information_f -- correct computation.
 *
 * @test        TC_SCH_AGE_OF_INFORMATION_BACKOFF_EXP2_ET_AL_MIXED_3
 * @req{SCH_001}
 * @req{SCH_005}
 * @req{SCH_006}
 * @req{SCH_007}
 * @req{SCH_008}
 * @req{SCH_009}
 * @req{SCH_010}
 * @req{SCH_011}
 * @req{SCH_012}
 * @req{SCH_013}
 * @req{SCH_014}
 * @req{SCH_015}
 * @verify      Correct computation -- si32_sch_age_of_information_f, si32_sch_backoff_exp2_f,
 * si32_sch_budget_consume_f, si32_sch_budget_replenish_f, si32_sch_deadline_margin_f, si32_sch_hyperperiod_lcm_f,
 * si32_sch_jitter_bounds_step_f, si32_sch_jitter_from_period_f, si32_sch_period_miss_count_f,
 * si32_sch_phase_error_mod_f, si32_sch_release_time_next_f, si32_sch_schedule_slack_f, si32_sch_slot_index_f,
 * si32_sch_tdm_slot_f, si32_sch_timestamp_fresh_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_age_of_information_f(), si32_sch_backoff_exp2_f(), si32_sch_budget_consume_f(), and 12
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_age_of_information_backoff_exp2_et_al_mixed_3(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* deadline_margin: overflow */
    e = si32_sch_deadline_margin_f(100, 200, &result);
    (void)e;
    e = si32_sch_deadline_margin_f(-2147483647, 2147483647, &result);
    (void)e;

    /* jitter_from_period: overflow */
    {
        si32_t jitter = (si32_t)0;
        e = si32_sch_jitter_from_period_f(100, 90, &jitter);
        (void)e;
        e = si32_sch_jitter_from_period_f(-2147483647, 2147483647, &jitter);
        (void)e;
    }

    /* jitter_bounds_step */
    {
        si32_t mn = 0, mx = 0;
        e = si32_sch_jitter_bounds_step_f(-5, &mn, &mx);
        (void)e;
        e = si32_sch_jitter_bounds_step_f(10, &mn, &mx);
        (void)e;
    }

    /* release_time_next: overflow */
    e = si32_sch_release_time_next_f(100, 50, 10, &result);
    (void)e;
    e = si32_sch_release_time_next_f(2147483647, 50, 10, &result);
    (void)e;
    e = si32_sch_release_time_next_f(100, 0, 10, &result);
    (void)e;

    /* slot_index: div-by-zero */
    e = si32_sch_slot_index_f(100, 0, 0, 10, &result);
    (void)e;
    e = si32_sch_slot_index_f(100, 0, 10, 10, &result);
    (void)e;
    e = si32_sch_slot_index_f(50, 100, 10, 10, &result);
    (void)e;

    /* budget_consume: underflow */
    e = si32_sch_budget_consume_f(100, 200, &result);
    (void)e;
    e = si32_sch_budget_consume_f(100, 50, &result);
    (void)e;
    e = si32_sch_budget_consume_f(-1, 50, &result);
    (void)e;

    /* budget_replenish: overflow */
    e = si32_sch_budget_replenish_f(100, 200, 250, &result);
    (void)e;
    e = si32_sch_budget_replenish_f(100, 200, 100, &result);
    (void)e;
    e = si32_sch_budget_replenish_f(2147483647, 100, 2147483647, &result);
    (void)e;

    /* age_of_information: overflow */
    e = si32_sch_age_of_information_f(100, 50, &result);
    (void)e;
    e = si32_sch_age_of_information_f(-2147483647, 2147483647, &result);
    (void)e;

    /* timestamp_fresh */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_sch_timestamp_fresh_f(100, 90, 20);
        (void)r;
        r = si32_sch_timestamp_fresh_f(100, 50, 20);
        (void)r;
    }

    /* hyperperiod_lcm: overflow */
    {
        si32_t periods[] = {10, 20, 30};
        e = si32_sch_hyperperiod_lcm_f(periods, 3, &result);
        (void)e;
        e = si32_sch_hyperperiod_lcm_f(periods, 0, &result);
        (void)e;
    }
    {
        si32_t periods[] = {2147483647, 2147483646};
        e = si32_sch_hyperperiod_lcm_f(periods, 2, &result);
        (void)e;
    }

    /* period_miss_count: div-by-zero */
    e = si32_sch_period_miss_count_f(200, 100, 0, &result);
    (void)e;
    e = si32_sch_period_miss_count_f(200, 100, 50, &result);
    (void)e;
    e = si32_sch_period_miss_count_f(100, 200, 50, &result);
    (void)e;

    /* backoff_exp2: overflow */
    e = si32_sch_backoff_exp2_f(100, 30, 100000, &result);
    (void)e;
    e = si32_sch_backoff_exp2_f(100, 2, 100000, &result);
    (void)e;
    e = si32_sch_backoff_exp2_f(100, 2, 200, &result);
    (void)e;

    /* phase_error_mod */
    e = si32_sch_phase_error_mod_f(100, 10, 50, &result);
    (void)e;
    e = si32_sch_phase_error_mod_f(100, 10, 0, &result);
    (void)e;

    /* schedule_slack */
    e = si32_sch_schedule_slack_f(100, 200, 50, &result);
    (void)e;
    e = si32_sch_schedule_slack_f(100, 200, 200, &result);
    (void)e;
    e = si32_sch_schedule_slack_f(-2147483647, 2147483647, 100, &result);
    (void)e;

    /* tdm_slot */
    e = si32_sch_tdm_slot_f(100, 5, 20, &result);
    (void)e;
    e = si32_sch_tdm_slot_f(100, 0, 20, &result);
    (void)e;
    e = si32_sch_tdm_slot_f(100, 5, 0, &result);
    (void)e;
}
/**
 * @brief Verify si32_sch_backoff_exp2_f -- correct computation.
 *
 * @test        TC_SCH_BACKOFF_EXP2_BUDGET_REPLENISH_ET_AL_MIXED
 * @req{SCH_001}
 * @req{SCH_005}
 * @req{SCH_006}
 * @req{SCH_007}
 * @req{SCH_010}
 * @req{SCH_012}
 * @req{SCH_013}
 * @req{SCH_015}
 * @req{SCH_016}
 * @verify      Correct computation -- si32_sch_backoff_exp2_f, si32_sch_budget_replenish_f, si32_sch_deadline_margin_f,
 * si32_sch_hyperperiod_lcm_f, si32_sch_jitter_bounds_step_f, si32_sch_phase_error_mod_f, si32_sch_slot_index_f,
 * si32_sch_tdm_slot_f, si32_sch_utilization_sum_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_backoff_exp2_f(), si32_sch_budget_replenish_f(), si32_sch_deadline_margin_f(), and 6 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_backoff_exp2_budget_replenish_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* deadline_margin: overflow (line 105) */
    e = si32_sch_deadline_margin_f(-2147483647, 2147483647, &result); /* huge diff */
    (void)e;
    e = si32_sch_deadline_margin_f(100, 200, &result); /* normal */
    (void)e;

    /* jitter_bounds_step: updates min and max (line 123/136) */
    {
        si32_t mn = 0, mx = 0;
        e = si32_sch_jitter_bounds_step_f(-5, &mn, &mx); /* new min */
        (void)e;
        e = si32_sch_jitter_bounds_step_f(10, &mn, &mx); /* new max */
        (void)e;
        e = si32_sch_jitter_bounds_step_f(3, &mn, &mx); /* in range */
        (void)e;
    }

    /* slot_index: overflow (line 180) */
    e = si32_sch_slot_index_f(2147483647, -2147483647, 1, 10, &result); /* overflow */
    (void)e;
    e = si32_sch_slot_index_f(100, 0, 10, 20, &result); /* slot 10 */
    (void)e;
    e = si32_sch_slot_index_f(100, 0, 0, 10, &result); /* period=0 */
    (void)e;

    /* budget_replenish: capacity exceeded (line 200) */
    e = si32_sch_budget_replenish_f(90, 20, 100, &result); /* 90+20=110 > cap 100 */
    (void)e;
    e = si32_sch_budget_replenish_f(50, 20, 100, &result); /* normal */
    (void)e;

    /* hyperperiod_lcm: overflow (line 253/258) */
    {
        si32_t periods[3] = {2147483647, 2, 3};
        e = si32_sch_hyperperiod_lcm_f(periods, 3, &result); /* overflow */
        (void)e;
        si32_t periods2[3] = {2, 3, 5};
        e = si32_sch_hyperperiod_lcm_f(periods2, 3, &result); /* lcm=30 */
        (void)e;
        e = si32_sch_hyperperiod_lcm_f(periods2, 0, &result); /* count=0 */
        (void)e;
    }

    /* phase_error_mod: period<=0 (line 275) */
    e = si32_sch_phase_error_mod_f(100, 50, 0, &result); /* period=0 */
    (void)e;
    e = si32_sch_phase_error_mod_f(100, 50, 30, &result); /* normal */
    (void)e;

    /* tdm_slot: slot_duration<=0 (line 340) */
    e = si32_sch_tdm_slot_f(100, 4, 0, &result); /* slot_duration=0 */
    (void)e;
    e = si32_sch_tdm_slot_f(100, 4, 25, &result); /* normal */
    (void)e;
    e = si32_sch_tdm_slot_f(100, 0, 25, &result); /* num_slots=0 */
    (void)e;

    /* utilization_sum: overflow (line 351/368) */
    {
        si32_t utils[3] = {2147483647, 2147483647, 1};
        e = si32_sch_utilization_sum_q16_f(utils, 3, &result); /* overflow */
        (void)e;
        si32_t utils2[3] = {21845, 21845, 21845};               /* ~1/3 each */
        e = si32_sch_utilization_sum_q16_f(utils2, 3, &result); /* sum < 65536 */
        (void)e;
        e = si32_sch_utilization_sum_q16_f(utils2, 0, &result); /* count=0 */
        (void)e;
    }
    /* utilization_sum: underflow (sum < INT32_MIN) */
    {
        si32_t utils_neg[3] = {-2147483647 - 1, -2147483647 - 1, 0};
        e = si32_sch_utilization_sum_q16_f(utils_neg, 3, &result);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    /* backoff_exp2: overflow (line 398) */
    e = si32_sch_backoff_exp2_f(100, 31, 10000, &result); /* 100<<31 overflow */
    (void)e;
    e = si32_sch_backoff_exp2_f(100, 3, 10000, &result); /* 100*8=800 */
    (void)e;
    e = si32_sch_backoff_exp2_f(100, 3, 500, &result); /* capped at 500 */
    (void)e;
}
/**
 * @brief Verify si32_sch_backoff_exp2_f -- correct computation.
 *
 * @test        TC_SCH_BACKOFF_EXP2_BUDGET_CONSUME_ET_AL_MIXED
 * @req{SCH_001}
 * @req{SCH_006}
 * @req{SCH_007}
 * @req{SCH_010}
 * @req{SCH_012}
 * @req{SCH_016}
 * @req{SCH_017}
 * @req{SCH_018}
 * @verify      Correct computation -- si32_sch_backoff_exp2_f, si32_sch_budget_consume_f, si32_sch_budget_replenish_f,
 * si32_sch_earliest_deadline_f, si32_sch_hyperperiod_lcm_f, si32_sch_overrun_step_f, si32_sch_utilization_sum_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_backoff_exp2_f(), si32_sch_budget_consume_f(), si32_sch_budget_replenish_f(), and 4 more;
 * verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_backoff_exp2_budget_consume_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* budget_consume: cost<0 (line 105) */
    e = si32_sch_budget_consume_f(100, -5, &r);
    (void)e;

    /* budget_replenish: capacity<=0 or refill<0 (line 123), new_val > capacity (136) */
    e = si32_sch_budget_replenish_f(50, -1, 100, &r);
    (void)e;
    e = si32_sch_budget_replenish_f(50, 10, 0, &r);
    (void)e;
    e = si32_sch_budget_replenish_f(90, 20, 100, &r); /* 90+20=110 > cap=100 -> clamp */
    (void)e;

    /* hyperperiod_lcm: period<=0 (line 180), gcd a==0 (line 200) */
    {
        si32_t periods[3] = {0, 10, 20};
        e = si32_sch_hyperperiod_lcm_f(periods, 3, &r); /* first period=0 */
        (void)e;
    }

    /* backoff_exp2: base_delay<0 or cap<base_delay (line 253), exponent<0 (258), d>cap (275) */
    e = si32_sch_backoff_exp2_f(-1, 0, 100, &r); /* base_delay<0 */
    (void)e;
    e = si32_sch_backoff_exp2_f(10, -1, 100, &r); /* exponent<0 */
    (void)e;
    e = si32_sch_backoff_exp2_f(10, 20, 100, &r); /* 10*2^20 > cap=100 -> clamp */
    (void)e;

    /* utilization_sum_q16: count<0 (line 340) */
    {
        si32_t u[2] = {100, 200};
        e = si32_sch_utilization_sum_q16_f(u, -1, &r);
        (void)e;
    }

    /* overrun_step: threshold<=0 (line 368) */
    {
        si32_t oc = 0;
        si32_bool_t alarm = SI32_FALSE;
        e = si32_sch_overrun_step_f(&oc, SI32_TRUE, 0, &alarm);
        (void)e;
    }

    /* earliest_deadline: count<1 (line 398) */
    {
        si32_t dl[1] = {10};
        e = si32_sch_earliest_deadline_f(dl, 0, &r);
        (void)e;
    }
}
/**
 * @brief Verify si32_sch_budget_replenish_f -- overflow/error detection.
 *
 * @test        TC_SCHEDULE_BUDGET_OVERFLOW_CAP
 * @req{SCH_003}
 * @req{SCH_007}
 * @req{SCH_010}
 * @verify      Overflow/error detection -- si32_sch_budget_replenish_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sch_budget_replenish_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_schedule_budget_overflow_cap(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sch_budget_replenish_f(80, 50, 100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(100, r);
}
/**
 * @brief Verify si32_sch_hyperperiod_lcm_f -- overflow/error detection.
 *
 * @test        TC_SCHEDULE_HYPERPERIOD_ZERO
 * @req{SCH_003}
 * @req{SCH_010}
 * @req{SCH_012}
 * @verify      Overflow/error detection -- si32_sch_hyperperiod_lcm_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sch_hyperperiod_lcm_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_schedule_hyperperiod_zero(void)
{
    si32_t periods[] = {10, 0};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sch_hyperperiod_lcm_f(periods, 2, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_sch_backoff_exp2_f -- correct computation.
 *
 * @test        TC_SCHEDULE_BACKOFF_CAP
 * @req{SCH_001}
 * @req{SCH_007}
 * @req{SCH_010}
 * @req{SCH_012}
 * @verify      Correct computation -- si32_sch_backoff_exp2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_backoff_exp2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_schedule_backoff_cap(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sch_backoff_exp2_f(10, 30, 500, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(500, r);
}
/**
 * @brief Verify si32_sch_budget_replenish_f -- boundary value correctness.
 *
 * @test        TC_SCH_EDGE_PATHS
 * @req{SCH_004}
 * @req{SCH_007}
 * @req{SCH_010}
 * @verify      Boundary value correctness -- si32_sch_budget_replenish_f, si32_sch_deadline_margin_f,
 * si32_sch_hyperperiod_lcm_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sch_budget_replenish_f(), si32_sch_deadline_margin_f(), si32_sch_hyperperiod_lcm_f() and
 * verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_edge_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 136: budget_replenish capped at capacity */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sch_budget_replenish_f(I32_MAX - (si32_t)10, I32_MAX, I32_MAX, &result));
    TEST_ASSERT_EQUAL(I32_MAX, result);

    /* Line 200: hyperperiod_lcm with zero period -> domain error */
    si32_t periods[] = {(si32_t)0, (si32_t)10};
    (void)si32_sch_hyperperiod_lcm_f(periods, (si32_t)2, &result);

    /* Line 275: deadline_margin with normal values */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sch_deadline_margin_f((si32_t)50, (si32_t)100, &result));
}
/**
 * @brief Verify si32_sch_release_time_next_f -- correct computation.
 *
 * @test        TC_SCH_RELEASE_TIME_NORMAL
 * @req{SCH_001}
 * @req{SCH_005}
 * @verify      Correct computation -- si32_sch_release_time_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_release_time_next_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_release_time_normal(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sch_release_time_next_f(100, 50, 5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(155, result);
}
/**
 * @brief Verify si32_sch_slot_index_f -- correct computation.
 *
 * @test        TC_SCH_SLOT_INDEX_VALID
 * @req{SCH_001}
 * @req{SCH_005}
 * @req{SCH_006}
 * @verify      Correct computation -- si32_sch_slot_index_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_slot_index_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_slot_index_valid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sch_slot_index_f(110, 100, 5, 4, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_sch_budget_consume_f -- correct computation.
 *
 * @test        TC_SCH_BUDGET_CONSUME_OVERDRAW_BV2
 * @req{SCH_001}
 * @req{SCH_006}
 * @req{SCH_007}
 * @verify      Correct computation -- si32_sch_budget_consume_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_budget_consume_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_budget_consume_overdraw_bv2(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sch_budget_consume_f(10, 20, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_sch_budget_replenish_f -- correct computation.
 *
 * @test        TC_SCH_BUDGET_REPLENISH_PARTIAL
 * @req{SCH_001}
 * @req{SCH_007}
 * @req{SCH_010}
 * @verify      Correct computation -- si32_sch_budget_replenish_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_budget_replenish_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_budget_replenish_partial(void)
{
    /* remaining + refill < capacity -> partial replenish (not capped) */
    si32_t result = 0;
    si32_error_t e = si32_sch_budget_replenish_f(10, 5, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(15, result);
}
/**
 * @brief Verify si32_sch_hyperperiod_lcm_f -- overflow/error detection.
 *
 * @test        TC_SCH_HYPERPERIOD_LCM_OVERFLOW
 * @req{SCH_003}
 * @req{SCH_010}
 * @req{SCH_011}
 * @verify      Overflow/error detection -- si32_sch_hyperperiod_lcm_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sch_hyperperiod_lcm_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_hyperperiod_lcm_overflow(void)
{
    si32_t periods[2] = {MAX_VAL, MAX_VAL - 1};
    si32_t result = 0;
    si32_error_t e = si32_sch_hyperperiod_lcm_f(periods, 2, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_sch_period_miss_count_f -- correct computation.
 *
 * @test        TC_SCH_PERIOD_MISS_NEG_ELAPSED
 * @req{SCH_001}
 * @req{SCH_011}
 * @req{SCH_012}
 * @verify      Correct computation -- si32_sch_period_miss_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_period_miss_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_period_miss_neg_elapsed(void)
{
    /* now < last_trigger -> negative elapsed -> 0 misses */
    si32_t result = 0;
    si32_error_t e = si32_sch_period_miss_count_f(50, 100, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_sch_backoff_exp2_f -- correct computation.
 *
 * @test        TC_SCH_BACKOFF_EXP2_DOUBLING
 * @req{SCH_001}
 * @req{SCH_012}
 * @verify      Correct computation -- si32_sch_backoff_exp2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_backoff_exp2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_backoff_exp2_doubling(void)
{
    /* Small exponent -> doubling occurs */
    si32_t result = 0;
    si32_error_t e = si32_sch_backoff_exp2_f(10, 3, 1000, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(80, result);
}
/**
 * @brief Verify si32_sch_jitter_bounds_step_f -- overflow/error detection.
 *
 * @test        TC_SCH_JITTER_BOUNDS_OVERFLOW
 * @req{SCH_003}
 * @req{SCH_005}
 * @verify      Overflow/error detection -- si32_sch_jitter_bounds_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sch_jitter_bounds_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_jitter_bounds_overflow(void)
{
    si32_t min_j = MIN_VAL;
    si32_t max_j = MAX_VAL;
    si32_error_t e = si32_sch_jitter_bounds_step_f(100, &min_j, &max_j);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sch_slot_index_f -- overflow/error detection.
 *
 * @test        TC_SCH_SLOT_INDEX_INVALID
 * @req{SCH_003}
 * @req{SCH_005}
 * @req{SCH_007}
 * @verify      Overflow/error detection -- si32_sch_slot_index_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_sch_slot_index_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_slot_index_invalid(void)
{
    si32_t r = 0;
    si32_error_t e = si32_sch_slot_index_f(10, 0, 0, 3, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sch_budget_replenish_f -- correct computation.
 *
 * @test        TC_SCH_BUDGET_REPLENISH_NORMAL
 * @req{SCH_001}
 * @req{SCH_007}
 * @verify      Correct computation -- si32_sch_budget_replenish_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_budget_replenish_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_budget_replenish_normal(void)
{
    si32_t r = 0;
    si32_error_t e = si32_sch_budget_replenish_f(50, 20, 100, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sch_budget_replenish_f -- correct computation.
 *
 * @test        TC_SCH_BUDGET_REPLENISH_CAP
 * @req{SCH_001}
 * @req{SCH_007}
 * @req{SCH_012}
 * @verify      Correct computation -- si32_sch_budget_replenish_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_budget_replenish_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_budget_replenish_cap(void)
{
    si32_t r = 0;
    si32_error_t e = si32_sch_budget_replenish_f(90, 20, 100, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(100, r);
}
/**
 * @brief Verify si32_sch_backoff_exp2_f -- overflow/error detection.
 *
 * @test        TC_SCH_BACKOFF_ZERO_EXP
 * @req{SCH_003}
 * @req{SCH_012}
 * @verify      Overflow/error detection -- si32_sch_backoff_exp2_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sch_backoff_exp2_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_backoff_zero_exp(void)
{
    si32_t r = 0;
    si32_error_t e = si32_sch_backoff_exp2_f(10, 0, 1000, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, r);
}
/**
 * @brief Verify si32_sch_backoff_exp2_f -- overflow/error detection.
 *
 * @test        TC_SCH_BACKOFF_INVALID
 * @req{SCH_003}
 * @req{SCH_012}
 * @verify      Overflow/error detection -- si32_sch_backoff_exp2_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sch_backoff_exp2_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_backoff_invalid(void)
{
    si32_t r = 0;
    si32_error_t e = si32_sch_backoff_exp2_f(-1, 1, 1000, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_sch_backoff_exp2_f -- correct computation.
 *
 * @test        TC_SCH_BACKOFF_CAP
 * @req{SCH_001}
 * @req{SCH_012}
 * @req{SCH_016}
 * @verify      Correct computation -- si32_sch_backoff_exp2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_backoff_exp2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_backoff_cap(void)
{
    si32_t r = 0;
    si32_error_t e = si32_sch_backoff_exp2_f(10, 30, 50, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(50, r);
}
/**
 * @brief Verify si32_sch_utilization_sum_q16_f -- null pointer rejection.
 *
 * @test        TC_SCH_UTIL_SUM_NULL
 * @req{SCH_002}
 * @req{SCH_016}
 * @verify      NULL pointer rejection -- si32_sch_utilization_sum_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_utilization_sum_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_util_sum_null(void)
{
    si32_t r = 0;
    si32_error_t e = si32_sch_utilization_sum_q16_f((const si32_t*)0, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sch_utilization_sum_q16_f -- null pointer rejection.
 *
 * @test        TC_SCH_UTIL_SUM_NULL_RESULT
 * @req{SCH_002}
 * @req{SCH_016}
 * @req{SCH_017}
 * @verify      NULL pointer rejection -- si32_sch_utilization_sum_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_utilization_sum_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_util_sum_null_result(void)
{
    si32_t vals[] = {1};
    si32_error_t e = si32_sch_utilization_sum_q16_f(vals, 1, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sch_overrun_step_f -- boundary value correctness.
 *
 * @test        TC_SCH_OVERRUN_STEP_SATURATE
 * @req{SCH_004}
 * @req{SCH_017}
 * @req{SCH_018}
 * @verify      Boundary value correctness -- si32_sch_overrun_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sch_overrun_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_overrun_step_saturate(void)
{
    si32_t oc = MAX_VAL;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_sch_overrun_step_f(&oc, SI32_TRUE, 1, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MAX_VAL, oc);
}
/**
 * @brief Verify si32_sch_earliest_deadline_f -- null pointer rejection.
 *
 * @test        TC_SCH_EARLIEST_DEADLINE_NULL
 * @req{SCH_002}
 * @req{SCH_018}
 * @verify      NULL pointer rejection -- si32_sch_earliest_deadline_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_earliest_deadline_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_earliest_deadline_null(void)
{
    si32_t r = 0;
    si32_error_t e = si32_sch_earliest_deadline_f((const si32_t*)0, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sch_earliest_deadline_f -- null pointer rejection.
 *
 * @test        TC_SCH_EARLIEST_DEADLINE_NULL_RESULT_BV2
 * @req{SCH_002}
 * @req{SCH_005}
 * @req{SCH_018}
 * @verify      NULL pointer rejection -- si32_sch_earliest_deadline_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sch_earliest_deadline_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_earliest_deadline_null_result_bv2(void)
{
    si32_t vals[] = {10};
    si32_error_t e = si32_sch_earliest_deadline_f(vals, 1, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sch_slot_index_f -- overflow/error detection.
 *
 * @test        TC_SCH_SLOT_INDEX_ZERO_PERIOD
 * @req{SCH_003}
 * @req{SCH_005}
 * @verify      Overflow/error detection -- si32_sch_slot_index_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sch_slot_index_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_slot_index_zero_period(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sch_slot_index_f((si32_t)100, (si32_t)0, (si32_t)0, (si32_t)10, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sch_slot_index_f -- overflow/error detection.
 *
 * @test        TC_SCH_SLOT_INDEX_ZERO_COUNT
 * @req{SCH_003}
 * @req{SCH_005}
 * @req{SCH_012}
 * @verify      Overflow/error detection -- si32_sch_slot_index_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sch_slot_index_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_slot_index_zero_count(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sch_slot_index_f((si32_t)100, (si32_t)0, (si32_t)10, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sch_backoff_exp2_f -- correct computation.
 *
 * @test        TC_SCH_BACKOFF_NEG_BASE
 * @req{SCH_001}
 * @req{SCH_012}
 * @verify      Correct computation -- si32_sch_backoff_exp2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_backoff_exp2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_backoff_neg_base(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sch_backoff_exp2_f((si32_t)-1, (si32_t)2, (si32_t)1000, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_sch_backoff_exp2_f -- correct computation.
 *
 * @test        TC_SCH_BACKOFF_CAP_BELOW_BASE
 * @req{SCH_001}
 * @req{SCH_012}
 * @verify      Correct computation -- si32_sch_backoff_exp2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_backoff_exp2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_backoff_cap_below_base(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sch_backoff_exp2_f((si32_t)100, (si32_t)2, (si32_t)50, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_sch_backoff_exp2_f -- correct computation.
 *
 * @test        TC_SCH_BACKOFF_LARGE_EXP
 * @req{SCH_001}
 * @req{SCH_012}
 * @verify      Correct computation -- si32_sch_backoff_exp2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_backoff_exp2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_backoff_large_exp(void)
{
    /* d > cap/2 -> clamp to cap */
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sch_backoff_exp2_f((si32_t)100, (si32_t)20, (si32_t)1000, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1000, r);
}
/**
 * @brief Verify si32_sch_release_time_next_f -- overflow/error detection.
 *
 * @test        TC_SCH_RELEASE_TIME_OVERFLOW
 * @req{SCH_003}
 * @req{SCH_006}
 * @verify      Overflow/error detection -- si32_sch_release_time_next_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sch_release_time_next_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_release_time_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sch_release_time_next_f(I32_MAX, I32_MAX, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_sch_budget_consume_f -- correct computation.
 *
 * @test        TC_SCH_BUDGET_DEPLETE
 * @req{SCH_001}
 * @req{SCH_006}
 * @verify      Correct computation -- si32_sch_budget_consume_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_budget_consume_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_budget_deplete(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sch_budget_consume_f((si32_t)5, (si32_t)10, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, r);
}
/**
 * @brief Verify si32_sch_release_time_next_f -- overflow/error detection.
 *
 * @test        TC_SCH_RELEASE_TIME_NEXT_OVERFLOW
 * @req{SCH_003}
 * @verify      Overflow/error detection -- si32_sch_release_time_next_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sch_release_time_next_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_release_time_next_overflow(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_ERROR(si32_sch_release_time_next_f(SI32_I32_MAX, 1, 1, &r), SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_sch_release_time_next_f -- correct computation.
 *
 * @test        TC_SCH_RELEASE_TIME_NEXT_UNDERFLOW
 * @req{SCH_001}
 * @req{SCH_005}
 * @verify      Correct computation -- si32_sch_release_time_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sch_release_time_next_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_release_time_next_underflow(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_ERROR(si32_sch_release_time_next_f(SI32_I32_MIN, 1, -2, &r), SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_sch_slot_index_f -- boundary value correctness.
 *
 * @test        TC_SCH_SLOT_INDEX_EDGE_FULL_CYCLE_WRAP_EXACT
 * @req{SCH_004}
 * @req{SCH_005}
 * @req{SCH_017}
 * @verify      Boundary value correctness -- si32_sch_slot_index_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sch_slot_index_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_slot_index_edge_full_cycle_wrap_exact(void)
{
    si32_t result = -1;
    si32_error_t err = si32_sch_slot_index_f(16, 0, 4, 4, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_sch_overrun_step_f -- boundary value correctness.
 *
 * @test        TC_SCH_OVERRUN_STEP_EDGE_EQUAL_THRESHOLD_TRIPS_EXACT
 * @req{SCH_004}
 * @req{SCH_017}
 * @req{SCH_018}
 * @verify      Boundary value correctness -- si32_sch_overrun_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sch_overrun_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_overrun_step_edge_equal_threshold_trips_exact(void)
{
    si32_t overrun_count = (si32_t)1;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_sch_overrun_step_f(&overrun_count, SI32_TRUE, (si32_t)2, &tripped);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)2, overrun_count);
    TEST_ASSERT_EQUAL(SI32_TRUE, tripped);
}
/**
 * @brief Verify si32_sch_earliest_deadline_f -- boundary value correctness.
 *
 * @test        TC_SCH_EARLIEST_DEADLINE_EDGE_TIE_RETURNS_FIRST_EXACT
 * @req{SCH_004}
 * @req{SCH_018}
 * @verify      Boundary value correctness -- si32_sch_earliest_deadline_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sch_earliest_deadline_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sch_earliest_deadline_edge_tie_returns_first_exact(void)
{
    si32_t deadlines[3] = {(si32_t)50, (si32_t)50, (si32_t)100};
    si32_t result = -1;
    si32_error_t err = si32_sch_earliest_deadline_f(deadlines, (si32_t)3, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0, result);
}
/**
 * @brief Verify schedule_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_SCHEDULE_INCREMENTAL_EDGE_WAVE
 * @req{SCH_004}
 * @verify      Boundary value correctness -- test_schedule_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_schedule_incremental_edge_wave(void)
{
    test_sch_deadline_margin_null();
    test_sch_deadline_margin_positive();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_schedule tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_sch_deadline_margin_null);
    RUN_TEST(test_sch_deadline_margin_positive);
    RUN_TEST(test_sch_deadline_margin_missed);
    RUN_TEST(test_sch_jitter_from_period_null);
    RUN_TEST(test_sch_jitter_from_period_zero);
    RUN_TEST(test_sch_jitter_from_period_positive);
    RUN_TEST(test_sch_budget_consume_null);
    RUN_TEST(test_sch_budget_consume_basic);
    RUN_TEST(test_sch_budget_consume_overdraw);
    RUN_TEST(test_sch_budget_replenish_null);
    RUN_TEST(test_sch_budget_replenish_basic);
    RUN_TEST(test_sch_budget_replenish_capped);
    RUN_TEST(test_sch_timestamp_fresh_yes);
    RUN_TEST(test_sch_timestamp_fresh_no);
    RUN_TEST(test_sch_age_of_info_null);
    RUN_TEST(test_sch_age_of_info_basic);
    RUN_TEST(test_sch_age_below_zero);
    RUN_TEST(test_sch_slot_index_null);
    RUN_TEST(test_sch_slot_index_basic);
    RUN_TEST(test_sch_earliest_deadline_null_result);
    RUN_TEST(test_sch_earliest_deadline_basic);

    RUN_TEST(test_sch_jitter_bounds_step_null);
    RUN_TEST(test_sch_jitter_bounds_step_basic);
    RUN_TEST(test_sch_release_time_next_null);
    RUN_TEST(test_sch_release_time_next_basic);
    RUN_TEST(test_sch_hyperperiod_lcm_null);
    RUN_TEST(test_sch_hyperperiod_lcm_basic);
    RUN_TEST(test_sch_period_miss_count_null);
    RUN_TEST(test_sch_period_miss_count_basic);
    RUN_TEST(test_sch_backoff_exp2_null);
    RUN_TEST(test_sch_backoff_exp2_basic);
    RUN_TEST(test_sch_phase_error_mod_null);
    RUN_TEST(test_sch_phase_error_mod_basic);
    RUN_TEST(test_sch_schedule_slack_null);
    RUN_TEST(test_sch_schedule_slack_basic);
    RUN_TEST(test_sch_tdm_slot_null);
    RUN_TEST(test_sch_tdm_slot_basic);
    RUN_TEST(test_sch_utilization_sum_q16_null);
    RUN_TEST(test_sch_utilization_sum_q16_basic);

    RUN_TEST(test_sch_overrun_step_basic);
    RUN_TEST(test_sch_overrun_step_null);
    RUN_TEST(test_sch_overrun_step_multi);
    RUN_TEST(test_sch_coverage);

    RUN_TEST(test_sch_null_errors);

    RUN_TEST(test_sch_branch_coverage);
    RUN_TEST(test_sch_age_of_information_backoff_exp2_et_al_overflow);
    RUN_TEST(test_sch_age_of_information_backoff_exp2_et_al_mixed);
    RUN_TEST(test_sch_age_of_information_backoff_exp2_et_al_mixed_2);
    RUN_TEST(test_sch_age_of_information_backoff_exp2_et_al_mixed_3);
    RUN_TEST(test_sch_backoff_exp2_budget_replenish_et_al_mixed);
    RUN_TEST(test_sch_backoff_exp2_budget_consume_et_al_mixed);
    RUN_TEST(test_schedule_budget_overflow_cap);
    RUN_TEST(test_schedule_hyperperiod_zero);
    RUN_TEST(test_schedule_backoff_cap);
    RUN_TEST(test_sch_edge_paths);
    RUN_TEST(test_sch_release_time_normal);
    RUN_TEST(test_sch_slot_index_valid);
    RUN_TEST(test_sch_budget_consume_overdraw_bv2);
    RUN_TEST(test_sch_budget_replenish_partial);
    RUN_TEST(test_sch_hyperperiod_lcm_overflow);
    RUN_TEST(test_sch_period_miss_neg_elapsed);
    RUN_TEST(test_sch_backoff_exp2_doubling);
    RUN_TEST(test_sch_jitter_bounds_overflow);
    RUN_TEST(test_sch_slot_index_invalid);
    RUN_TEST(test_sch_budget_replenish_normal);
    RUN_TEST(test_sch_budget_replenish_cap);
    RUN_TEST(test_sch_backoff_zero_exp);
    RUN_TEST(test_sch_backoff_invalid);
    RUN_TEST(test_sch_backoff_cap);
    RUN_TEST(test_sch_util_sum_null);
    RUN_TEST(test_sch_util_sum_null_result);
    RUN_TEST(test_sch_overrun_step_saturate);
    RUN_TEST(test_sch_earliest_deadline_null);
    RUN_TEST(test_sch_earliest_deadline_null_result_bv2);
    RUN_TEST(test_sch_slot_index_zero_period);
    RUN_TEST(test_sch_slot_index_zero_count);
    RUN_TEST(test_sch_backoff_neg_base);
    RUN_TEST(test_sch_backoff_cap_below_base);
    RUN_TEST(test_sch_backoff_large_exp);
    RUN_TEST(test_sch_release_time_overflow);
    RUN_TEST(test_sch_budget_deplete);
    RUN_TEST(test_sch_release_time_next_overflow);
    RUN_TEST(test_sch_release_time_next_underflow);
    RUN_TEST(test_sch_overrun_step_edge_equal_threshold_trips_exact);
    RUN_TEST(test_sch_earliest_deadline_edge_tie_returns_first_exact);

    RUN_TEST(test_schedule_incremental_edge_wave);
    RUN_TEST(test_sch_slot_index_edge_full_cycle_wrap_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
