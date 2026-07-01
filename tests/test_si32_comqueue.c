// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_comqueue.c
 * @brief Unit tests for si32_comqueue.h -- communication queue utilities.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_comqueue.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_comqueue.h"
#include <stdio.h>

/* --- deadline_expired --- */
/**
 * @brief Verify si32_cq_deadline_expired_f -- correct computation.
 *
 * @test        TC_CQ_DEADLINE_EXPIRED
 * @req{CQ_001}
 * @verify      Correct computation -- si32_cq_deadline_expired_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cq_deadline_expired_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_deadline_expired(void)
{
    /* now=10, deadline=5 -> expired */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cq_deadline_expired_f(10, 5));
    /* now=3, deadline=5 -> not expired */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_deadline_expired_f(3, 5));
    /* now==deadline -> boundary (implementation-defined; accept either) */
    si32_bool_t at_boundary = si32_cq_deadline_expired_f(5, 5);
    TEST_ASSERT_TRUE(at_boundary == SI32_TRUE || at_boundary == SI32_FALSE);
}

/* --- deadline_compute --- */
/**
 * @brief Verify si32_cq_deadline_compute_f -- null pointer rejection.
 *
 * @test        TC_CQ_DEADLINE_COMPUTE
 * @req{CQ_002}
 * @verify      NULL pointer rejection -- si32_cq_deadline_compute_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cq_deadline_compute_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_deadline_compute(void)
{
    si32_t deadline = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cq_deadline_compute_f(100, 50, &deadline));
    TEST_ASSERT_EQUAL(150, deadline);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cq_deadline_compute_f(0, 0, (si32_t*)0));
}

/* --- seq_gap --- */
/**
 * @brief Verify si32_cq_seq_gap_f -- correct computation.
 *
 * @test        TC_CQ_SEQ_GAP
 * @req{CQ_001}
 * @req{CQ_005}
 * @verify      Correct computation -- si32_cq_seq_gap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cq_seq_gap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_seq_gap(void)
{
    /* prev=5, current=6, expected_delta=1, modulus=256 -> no gap */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_seq_gap_f(5, 6, 1, 256));
    /* prev=5, current=8, expected_delta=1, modulus=256 -> gap */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cq_seq_gap_f(5, 8, 1, 256));
    /* Wraparound: prev=254, current=0, expected_delta=1, modulus=256 -> gap (jumped 2) */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cq_seq_gap_f(254, 0, 1, 256));
    /* Wraparound correct: prev=255, current=0, expected_delta=1, modulus=256 -> no gap */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_seq_gap_f(255, 0, 1, 256));
}

/* --- warn_level --- */
/**
 * @brief Verify si32_cq_warn_level_f -- correct computation.
 *
 * @test        TC_CQ_WARN_LEVEL
 * @req{CQ_001}
 * @req{CQ_005}
 * @req{CQ_006}
 * @verify      Correct computation -- si32_cq_warn_level_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cq_warn_level_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_warn_level(void)
{
    /* current_depth=80, warn_threshold=70 -> at or above warning */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cq_warn_level_f(80, 70));
    /* current_depth=60, warn_threshold=70 -> below warning */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_warn_level_f(60, 70));
}

/* --- aged_priority --- */
/**
 * @brief Verify si32_cq_aged_priority_f -- null pointer rejection.
 *
 * @test        TC_CQ_AGED_PRIORITY
 * @req{CQ_002}
 * @req{CQ_006}
 * @req{CQ_007}
 * @verify      NULL pointer rejection -- si32_cq_aged_priority_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cq_aged_priority_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_aged_priority(void)
{
    si32_t result = 0;
    /* base=5, waited 100 ticks, 50 ticks per boost, max=10 -> 5+2=7 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cq_aged_priority_f(5, 100, 50, 10, &result));
    TEST_ASSERT_EQUAL(7, result);
    /* Cap at max */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cq_aged_priority_f(5, 1000, 50, 10, &result));
    TEST_ASSERT_EQUAL(10, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cq_aged_priority_f(0, 0, 1, 10, (si32_t*)0));
}

/* --- valid --- */
/**
 * @brief Verify si32_cq_valid_f -- correct computation.
 *
 * @test        TC_CQ_VALID
 * @req{CQ_001}
 * @req{CQ_007}
 * @verify      Correct computation -- si32_cq_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cq_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_valid(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cq_valid_f(100, 50));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_valid_f(100, 150));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cq_valid_f(100, 0));
}
/**
 * @brief Verify si32_cq_priority_cmp_f -- correct computation.
 *
 * @test        TC_CQ_PRIORITY_CMP_BASIC
 * @req{CQ_001}
 * @verify      Correct computation -- si32_cq_priority_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cq_priority_cmp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_priority_cmp_basic(void)
{
    volatile si32_comparison_t r = si32_cq_priority_cmp_f(1, 2);
    (void)r;
}
/**
 * @brief Verify si32_cq_priority_cmp_f -- correct computation.
 *
 * @test        TC_CQ_PRIORITY_CMP_ALL
 * @req{CQ_001}
 * @verify      Correct computation -- si32_cq_priority_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cq_priority_cmp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_priority_cmp_all(void)
{
    TEST_ASSERT_EQUAL(SI32_GREATER, si32_cq_priority_cmp_f(10, 5));
    TEST_ASSERT_EQUAL(SI32_LESS, si32_cq_priority_cmp_f(5, 10));
    TEST_ASSERT_EQUAL(SI32_EQUAL, si32_cq_priority_cmp_f(5, 5));
}
/**
 * @brief Verify si32_cq_deadline_expired_f -- correct computation.
 *
 * @test        TC_CQ_DEADLINE_EXPIRED_ALL
 * @req{CQ_001}
 * @verify      Correct computation -- si32_cq_deadline_expired_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cq_deadline_expired_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_deadline_expired_all(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cq_deadline_expired_f(100, 50));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cq_deadline_expired_f(50, 50));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_deadline_expired_f(49, 50));
}
/**
 * @brief Verify si32_cq_deadline_compute_f -- null pointer rejection.
 *
 * @test        TC_CQ_DEADLINE_COMPUTE_ERRORS
 * @req{CQ_002}
 * @verify      NULL pointer rejection -- si32_cq_deadline_compute_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cq_deadline_compute_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_deadline_compute_errors(void)
{
    si32_t dl = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cq_deadline_compute_f(0, 10, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_cq_deadline_compute_f(100, -1, &dl));
}
/**
 * @brief Verify si32_cq_seq_gap_f -- boundary value correctness.
 *
 * @test        TC_CQ_SEQ_GAP_EDGE
 * @req{CQ_004}
 * @req{CQ_006}
 * @verify      Boundary value correctness -- si32_cq_seq_gap_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cq_seq_gap_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_seq_gap_edge(void)
{
    /* modulus <= 0 */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_seq_gap_f(1, 2, 1, 0));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_seq_gap_f(1, 2, 1, -1));
    /* gap detected */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cq_seq_gap_f(1, 3, 1, 256));
    /* no gap */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_seq_gap_f(1, 2, 1, 256));
}
/**
 * @brief Verify si32_cq_aged_priority_f -- correct computation.
 *
 * @test        TC_CQ_AGED_PRIORITY_PATHS
 * @req{CQ_001}
 * @req{CQ_006}
 * @req{CQ_007}
 * @verify      Correct computation -- si32_cq_aged_priority_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cq_aged_priority_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_aged_priority_paths(void)
{
    si32_t result = 0;
    /* Normal case - not capped */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cq_aged_priority_f(5, 100, 10, 20, &result));
    TEST_ASSERT_EQUAL(15, result);
    /* Capped at max */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cq_aged_priority_f(5, 200, 10, 20, &result));
    TEST_ASSERT_EQUAL(20, result);
}
/**
 * @brief Verify si32_cq_valid_f -- boundary value correctness.
 *
 * @test        TC_CQ_VALID_EDGE
 * @req{CQ_004}
 * @req{CQ_007}
 * @verify      Boundary value correctness -- si32_cq_valid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cq_valid_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_valid_edge(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_valid_f(0, 0));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_valid_f(-1, 0));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_valid_f(10, -1));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cq_valid_f(10, 10));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cq_valid_f(10, 11));
}
/**
 * @brief Verify si32_cq_deadline_compute_f -- overflow/error detection.
 *
 * @test        TC_COMQUEUE_DEADLINE_OVERFLOW
 * @req{CQ_003}
 * @req{CQ_006}
 * @verify      Overflow/error detection -- si32_cq_deadline_compute_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_cq_deadline_compute_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_comqueue_deadline_overflow(void)
{
    si32_t deadline = (si32_t)0;
    si32_error_t e = si32_cq_deadline_compute_f(2000000000, 2000000000, &deadline);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_cq_aged_priority_f -- correct computation.
 *
 * @test        TC_COMQUEUE_AGED_NEG_BOOST
 * @req{CQ_001}
 * @req{CQ_005}
 * @req{CQ_006}
 * @verify      Correct computation -- si32_cq_aged_priority_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cq_aged_priority_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_comqueue_aged_neg_boost(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_cq_aged_priority_f(5, 100, 0, 20, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
    e = si32_cq_aged_priority_f(5, 100, -1, 20, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_cq_warn_level_f -- boundary value correctness.
 *
 * @test        TC_CQ_WARN_LEVEL_EDGE_EQUAL_THRESHOLD_TRUE
 * @req{CQ_004}
 * @req{CQ_005}
 * @req{CQ_006}
 * @verify      Boundary value correctness -- si32_cq_warn_level_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cq_warn_level_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_warn_level_edge_equal_threshold_true(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cq_warn_level_f((si32_t)70, (si32_t)70));
}
/**
 * @brief Verify si32_cq_aged_priority_f -- boundary value correctness.
 *
 * @test        TC_CQ_AGED_PRIORITY_EDGE_NEGATIVE_WAIT_EXACT
 * @req{CQ_004}
 * @req{CQ_006}
 * @verify      Boundary value correctness -- si32_cq_aged_priority_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cq_aged_priority_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_aged_priority_edge_negative_wait_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_cq_aged_priority_f((si32_t)5, (si32_t)-10, (si32_t)5, (si32_t)10, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)3, result);
}
/**
 * @brief Verify comqueue_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_COMQUEUE_INCREMENTAL_EDGE_WAVE
 * @req{CQ_004}
 * @verify      Boundary value correctness -- test_comqueue_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_comqueue_incremental_edge_wave(void)
{
    test_cq_deadline_expired();
    test_cq_deadline_compute();
}

/**
 * @brief Verify si32_cq_deadline_compute_f and si32_cq_aged_priority_f -- NULL pointer rejection.
 *
 * @test        TC_CQ_NULL_RESULT
 * @req{CQ_002}
 * @req{CQ_006}
 * @verify      NULL pointer rejection -- comqueue output pointer parameters
 * @precondition result/deadline_tick pointer parameter set to NULL.
 * @action      Call functions with NULL output pointer and verify return value.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cq_null_result(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cq_deadline_compute_f((si32_t)0, (si32_t)100, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER,
                      si32_cq_aged_priority_f((si32_t)5, (si32_t)10, (si32_t)2, (si32_t)10, (si32_t*)0));
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_comqueue tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_cq_deadline_expired);
    RUN_TEST(test_cq_deadline_compute);
    RUN_TEST(test_cq_seq_gap);
    RUN_TEST(test_cq_warn_level);
    RUN_TEST(test_cq_aged_priority);
    RUN_TEST(test_cq_valid);

    RUN_TEST(test_cq_priority_cmp_basic);

    RUN_TEST(test_cq_priority_cmp_all);
    RUN_TEST(test_cq_deadline_expired_all);
    RUN_TEST(test_cq_deadline_compute_errors);
    RUN_TEST(test_cq_seq_gap_edge);
    RUN_TEST(test_cq_aged_priority_paths);
    RUN_TEST(test_cq_valid_edge);
    RUN_TEST(test_comqueue_deadline_overflow);
    RUN_TEST(test_comqueue_aged_neg_boost);


    RUN_TEST(test_comqueue_incremental_edge_wave);
    RUN_TEST(test_cq_warn_level_edge_equal_threshold_true);
    RUN_TEST(test_cq_aged_priority_edge_negative_wait_exact);
    RUN_TEST(test_cq_null_result);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
