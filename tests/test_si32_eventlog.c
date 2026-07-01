// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_eventlog.c
 * @brief Unit tests for si32_eventlog module. Circular event log with push, read, filtering, and integrity operations.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_eventlog.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>

/* ---- push ---- */
/**
 * @brief Verify si32_evl_push_f -- correct computation.
 *
 * @test        TC_EVL_PUSH_BASIC
 * @req{EVL_001}
 * @verify      Correct computation -- si32_evl_push_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_push_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_push_basic(void)
{
    si32_t buf[4] = {0, 0, 0, 0};
    si32_t head = 0;
    si32_error_t err = si32_evl_push_f(buf, 4, &head, 100);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1, head);
    TEST_ASSERT_EQUAL(100, buf[0]);
}
/**
 * @brief Verify si32_evl_push_f -- boundary value correctness.
 *
 * @test        TC_EVL_PUSH_WRAP
 * @req{EVL_004}
 * @verify      Boundary value correctness -- si32_evl_push_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_evl_push_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_push_wrap(void)
{
    si32_t buf[3] = {0, 0, 0};
    si32_t head = 0;
    (void)si32_evl_push_f(buf, 3, &head, 10);
    (void)si32_evl_push_f(buf, 3, &head, 20);
    (void)si32_evl_push_f(buf, 3, &head, 30);
    /* head should wrap around */
    si32_error_t err = si32_evl_push_f(buf, 3, &head, 40);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
}
/**
 * @brief Verify si32_evl_push_f -- null pointer rejection.
 *
 * @test        TC_EVL_PUSH_NULL_BUF
 * @req{EVL_002}
 * @verify      NULL pointer rejection -- si32_evl_push_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_push_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_push_null_buf(void)
{
    si32_t head = 0;
    si32_error_t err = si32_evl_push_f((si32_t*)0, 4, &head, 10);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_evl_push_f -- null pointer rejection.
 *
 * @test        TC_EVL_PUSH_NULL_HEAD
 * @req{EVL_002}
 * @verify      NULL pointer rejection -- si32_evl_push_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_push_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_push_null_head(void)
{
    si32_t buf[4] = {0};
    si32_error_t err = si32_evl_push_f(buf, 4, (si32_t*)0, 10);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- read ---- */
/**
 * @brief Verify si32_evl_push_f -- correct computation.
 *
 * @test        TC_EVL_READ_MOST_RECENT
 * @req{EVL_001}
 * @verify      Correct computation -- si32_evl_push_f, si32_evl_read_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_push_f(), si32_evl_read_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_read_most_recent(void)
{
    si32_t buf[4] = {0, 0, 0, 0};
    si32_t head = 0;
    (void)si32_evl_push_f(buf, 4, &head, 111);
    (void)si32_evl_push_f(buf, 4, &head, 222);

    si32_t result = 0;
    si32_error_t err = si32_evl_read_f(buf, 4, head, 0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(222, result);
}
/**
 * @brief Verify si32_evl_push_f -- correct computation.
 *
 * @test        TC_EVL_READ_OLDER
 * @req{EVL_001}
 * @verify      Correct computation -- si32_evl_push_f, si32_evl_read_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_push_f(), si32_evl_read_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_read_older(void)
{
    si32_t buf[4] = {0, 0, 0, 0};
    si32_t head = 0;
    (void)si32_evl_push_f(buf, 4, &head, 111);
    (void)si32_evl_push_f(buf, 4, &head, 222);
    (void)si32_evl_push_f(buf, 4, &head, 333);

    si32_t result = 0;
    si32_error_t err = si32_evl_read_f(buf, 4, head, 2, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(111, result);
}
/**
 * @brief Verify si32_evl_read_f -- null pointer rejection.
 *
 * @test        TC_EVL_READ_NULL_BUF
 * @req{EVL_002}
 * @verify      NULL pointer rejection -- si32_evl_read_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_read_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_read_null_buf(void)
{
    si32_t result = 0;
    si32_error_t err = si32_evl_read_f((const si32_t*)0, 4, 2, 0, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_evl_read_f -- null pointer rejection.
 *
 * @test        TC_EVL_READ_NULL_RESULT
 * @req{EVL_002}
 * @verify      NULL pointer rejection -- si32_evl_read_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_read_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_read_null_result(void)
{
    si32_t buf[4] = {1, 2, 3, 4};
    si32_error_t err = si32_evl_read_f(buf, 4, 2, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- count ---- */
/**
 * @brief Verify si32_evl_count_f -- null pointer rejection.
 *
 * @test        TC_EVL_COUNT_NULL
 * @req{EVL_002}
 * @verify      NULL pointer rejection -- si32_evl_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_count_null(void)
{
    si32_error_t err = si32_evl_count_f(0, 4, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_evl_count_f -- correct computation.
 *
 * @test        TC_EVL_COUNT_BASIC
 * @req{EVL_001}
 * @verify      Correct computation -- si32_evl_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_count_basic(void)
{
    si32_t count = 0;
    si32_error_t err = si32_evl_count_f(3, 8, &count);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(3, count);
}

/* ---- push_filtered ---- */
/**
 * @brief Verify si32_evl_push_filtered_f -- correct computation.
 *
 * @test        TC_EVL_PUSH_FILTERED_ABOVE_THRESHOLD
 * @req{EVL_001}
 * @verify      Correct computation -- si32_evl_push_filtered_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_push_filtered_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_push_filtered_above_threshold(void)
{
    si32_t buf[4] = {0, 0, 0, 0};
    si32_t head = 0;
    /* severity=5 >= min_severity=3: should push */
    si32_error_t err = si32_evl_push_filtered_f(buf, 4, &head, 999, 5, 3);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1, head);
}
/**
 * @brief Verify si32_evl_push_filtered_f -- correct computation.
 *
 * @test        TC_EVL_PUSH_FILTERED_BELOW_THRESHOLD
 * @req{EVL_001}
 * @req{EVL_005}
 * @verify      Correct computation -- si32_evl_push_filtered_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_push_filtered_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_push_filtered_below_threshold(void)
{
    si32_t buf[4] = {0, 0, 0, 0};
    si32_t head = 0;
    /* severity=1 < min_severity=3: should NOT push */
    si32_error_t err = si32_evl_push_filtered_f(buf, 4, &head, 999, 1, 3);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, head);
}

/* ---- wrapped ---- */
/**
 * @brief Verify si32_evl_wrapped_f -- boundary value correctness.
 *
 * @test        TC_EVL_WRAPPED_FALSE
 * @req{EVL_004}
 * @req{EVL_005}
 * @verify      Boundary value correctness -- si32_evl_wrapped_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_evl_wrapped_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_wrapped_false(void)
{
    /* head < capacity means not wrapped */
    si32_bool_t w = si32_evl_wrapped_f(3, 8);
    TEST_ASSERT_EQUAL(SI32_FALSE, w);
}
/**
 * @brief Verify si32_evl_wrapped_f -- boundary value correctness.
 *
 * @test        TC_EVL_WRAPPED_TRUE
 * @req{EVL_004}
 * @req{EVL_005}
 * @req{EVL_006}
 * @verify      Boundary value correctness -- si32_evl_wrapped_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_evl_wrapped_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_wrapped_true(void)
{
    /* head >= capacity means wrapped */
    si32_bool_t w = si32_evl_wrapped_f(8, 8);
    TEST_ASSERT_EQUAL(SI32_TRUE, w);
}

/* ---- hwm_update ---- */
/**
 * @brief Verify si32_evl_hwm_update_f -- null pointer rejection.
 *
 * @test        TC_EVL_HWM_UPDATE_NULL
 * @req{EVL_002}
 * @req{EVL_006}
 * @verify      NULL pointer rejection -- si32_evl_hwm_update_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_hwm_update_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_hwm_update_null(void)
{
    si32_error_t err = si32_evl_hwm_update_f((si32_t*)0, 5);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_evl_hwm_update_f -- correct computation.
 *
 * @test        TC_EVL_HWM_UPDATE_HIGHER
 * @req{EVL_001}
 * @req{EVL_006}
 * @verify      Correct computation -- si32_evl_hwm_update_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_hwm_update_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_hwm_update_higher(void)
{
    si32_t hwm = 3;
    si32_error_t err = si32_evl_hwm_update_f(&hwm, 7);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(7, hwm);
}
/**
 * @brief Verify si32_evl_hwm_update_f -- correct computation.
 *
 * @test        TC_EVL_HWM_UPDATE_LOWER
 * @req{EVL_001}
 * @req{EVL_006}
 * @req{EVL_007}
 * @verify      Correct computation -- si32_evl_hwm_update_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_hwm_update_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_hwm_update_lower(void)
{
    si32_t hwm = 10;
    si32_error_t err = si32_evl_hwm_update_f(&hwm, 3);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* HWM should not decrease */
    TEST_ASSERT_EQUAL(10, hwm);
}

/* ---- freeze_gate ---- */
/**
 * @brief Verify si32_evl_freeze_gate_f -- correct computation.
 *
 * @test        TC_EVL_FREEZE_GATE_NOT_FULL
 * @req{EVL_001}
 * @req{EVL_007}
 * @verify      Correct computation -- si32_evl_freeze_gate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_freeze_gate_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_freeze_gate_not_full(void)
{
    /* Gate is TRUE (frozen) while log has not yet wrapped */
    si32_bool_t gate = si32_evl_freeze_gate_f(2, 8);
    TEST_ASSERT_EQUAL(SI32_TRUE, gate);
}
/**
 * @brief Verify si32_evl_freeze_gate_f -- boundary value correctness.
 *
 * @test        TC_EVL_FREEZE_GATE_WRAPPED
 * @req{EVL_004}
 * @req{EVL_007}
 * @req{EVL_008}
 * @verify      Boundary value correctness -- si32_evl_freeze_gate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_evl_freeze_gate_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_freeze_gate_wrapped(void)
{
    /* Gate opens (FALSE) once log wraps */
    si32_bool_t gate = si32_evl_freeze_gate_f(8, 8);
    TEST_ASSERT_EQUAL(SI32_FALSE, gate);
}

/* ---- window_hash ---- */
/**
 * @brief Verify si32_evl_window_hash_f -- null pointer rejection.
 *
 * @test        TC_EVL_WINDOW_HASH_NULL_BUF
 * @req{EVL_002}
 * @req{EVL_008}
 * @verify      NULL pointer rejection -- si32_evl_window_hash_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_window_hash_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_window_hash_null_buf(void)
{
    si32_t result = 0;
    si32_error_t err = si32_evl_window_hash_f((const si32_t*)0, 4, 2, 2, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_evl_window_hash_f -- null pointer rejection.
 *
 * @test        TC_EVL_WINDOW_HASH_NULL_RESULT
 * @req{EVL_002}
 * @req{EVL_008}
 * @verify      NULL pointer rejection -- si32_evl_window_hash_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_window_hash_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_window_hash_null_result(void)
{
    si32_t buf[4] = {1, 2, 3, 4};
    si32_error_t err = si32_evl_window_hash_f(buf, 4, 2, 2, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_evl_window_hash_f -- correct computation.
 *
 * @test        TC_EVL_WINDOW_HASH_DETERMINISTIC
 * @req{EVL_001}
 * @req{EVL_008}
 * @verify      Correct computation -- si32_evl_window_hash_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_window_hash_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_window_hash_deterministic(void)
{
    si32_t buf[4] = {10, 20, 30, 40};
    si32_t r1 = 0;
    si32_t r2 = 0;
    (void)si32_evl_window_hash_f(buf, 4, 3, 2, &r1);
    (void)si32_evl_window_hash_f(buf, 4, 3, 2, &r2);
    TEST_ASSERT_EQUAL(r1, r2);
}
/**
 * @brief Verify si32_evl_push_f -- null pointer rejection.
 *
 * @test        TC_EVL_PUSH_NULL
 * @req{EVL_002}
 * @verify      NULL pointer rejection -- si32_evl_push_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_push_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_push_null(void)
{
    si32_t head = 0;
    si32_t buf[4] = {0};
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_evl_push_f((si32_t*)0, 4, &head, 1));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_evl_push_f(buf, 4, (si32_t*)0, 1));
}
/**
 * @brief Verify si32_evl_read_f -- null pointer rejection.
 *
 * @test        TC_EVL_READ_NULL
 * @req{EVL_002}
 * @verify      NULL pointer rejection -- si32_evl_read_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_read_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_read_null(void)
{
    si32_t result = 0;
    si32_t buf[4] = {1, 2, 3, 4};
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_evl_read_f((const si32_t*)0, 4, 2, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_evl_read_f(buf, 4, 2, 0, (si32_t*)0));
}
/**
 * @brief Verify si32_evl_read_f -- overflow/error detection.
 *
 * @test        TC_EVL_READ_INVALID
 * @req{EVL_003}
 * @verify      Overflow/error detection -- si32_evl_read_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_evl_read_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_read_invalid(void)
{
    si32_t result = 0;
    si32_t buf[4] = {0};
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_evl_read_f(buf, 0, 2, 0, &result));
}
/**
 * @brief Verify si32_evl_count_f -- null pointer rejection.
 *
 * @test        TC_EVL_COUNT_NULL2
 * @req{EVL_002}
 * @verify      NULL pointer rejection -- si32_evl_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_count_null2(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_evl_count_f(5, 10, (si32_t*)0));
}
/**
 * @brief Verify si32_evl_count_f -- overflow/error detection.
 *
 * @test        TC_EVL_COUNT_INVALID
 * @req{EVL_003}
 * @verify      Overflow/error detection -- si32_evl_count_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_evl_count_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_count_invalid(void)
{
    si32_t count = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_evl_count_f(5, 0, &count));
}
/**
 * @brief Verify si32_evl_count_f -- correct computation.
 *
 * @test        TC_EVL_COUNT_CAPPED
 * @req{EVL_001}
 * @verify      Correct computation -- si32_evl_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_count_capped(void)
{
    si32_t count = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_evl_count_f(15, 10, &count));
    TEST_ASSERT_EQUAL(10, count);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_evl_count_f(5, 10, &count));
    TEST_ASSERT_EQUAL(5, count);
}
/**
 * @brief Verify si32_evl_push_filtered_f -- null pointer rejection.
 *
 * @test        TC_EVL_PUSH_FILTERED_NULL
 * @req{EVL_002}
 * @req{EVL_006}
 * @verify      NULL pointer rejection -- si32_evl_push_filtered_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_push_filtered_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_push_filtered_null(void)
{
    si32_t buf[4] = {0};
    si32_t head = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_evl_push_filtered_f((si32_t*)0, 4, &head, 1, 5, 3));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_evl_push_filtered_f(buf, 4, (si32_t*)0, 1, 5, 3));
}
/**
 * @brief Verify si32_evl_hwm_update_f -- null pointer rejection.
 *
 * @test        TC_EVL_HWM_NULL
 * @req{EVL_002}
 * @req{EVL_006}
 * @req{EVL_007}
 * @verify      NULL pointer rejection -- si32_evl_hwm_update_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_hwm_update_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_hwm_null(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_evl_hwm_update_f((si32_t*)0, 10));
}
/**
 * @brief Verify si32_evl_freeze_gate_f -- correct computation.
 *
 * @test        TC_EVL_FREEZE_GATE_CASES
 * @req{EVL_001}
 * @req{EVL_007}
 * @req{EVL_008}
 * @verify      Correct computation -- si32_evl_freeze_gate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_freeze_gate_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_freeze_gate_cases(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_evl_freeze_gate_f(0, 0));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_evl_freeze_gate_f(0, 10));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_evl_freeze_gate_f(10, 10));
}
/**
 * @brief Verify si32_evl_window_hash_f -- null pointer rejection.
 *
 * @test        TC_EVL_WINDOW_HASH_NULL
 * @req{EVL_002}
 * @req{EVL_008}
 * @verify      NULL pointer rejection -- si32_evl_window_hash_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_evl_window_hash_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_window_hash_null(void)
{
    si32_t buf[4] = {1, 2, 3, 4};
    si32_t hash = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_evl_window_hash_f((const si32_t*)0, 4, 3, 2, &hash));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_evl_window_hash_f(buf, 4, 3, 2, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_evl_window_hash_f(buf, 0, 3, 2, &hash));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_evl_window_hash_f(buf, 4, 3, 0, &hash));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_evl_window_hash_f(buf, 4, 3, 2, &hash));
}
/**
 * @brief Verify si32_evl_push_f -- correct computation.
 *
 * @test        TC_EVENTLOG_PUSH_NEG_CAPACITY
 * @req{EVL_001}
 * @verify      Correct computation -- si32_evl_push_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_push_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_eventlog_push_neg_capacity(void)
{
    si32_t buf[4] = {0};
    si32_t head = 0;
    si32_error_t e = si32_evl_push_f(buf, 0, &head, 42);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_evl_read_f -- overflow/error detection.
 *
 * @test        TC_EVENTLOG_READ_AGE_OVERFLOW
 * @req{EVL_003}
 * @req{EVL_005}
 * @verify      Overflow/error detection -- si32_evl_read_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_evl_read_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_eventlog_read_age_overflow(void)
{
    si32_t buf[4] = {10, 20, 30, 40};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_evl_read_f(buf, 4, 2, 5, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    e = si32_evl_read_f(buf, 4, 2, -1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_evl_wrapped_f -- boundary value correctness.
 *
 * @test        TC_EVENTLOG_WRAPPED_NEG_CAP
 * @req{EVL_004}
 * @req{EVL_005}
 * @verify      Boundary value correctness -- si32_evl_wrapped_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_evl_wrapped_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_eventlog_wrapped_neg_cap(void)
{
    si32_bool_t b = si32_evl_wrapped_f(5, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_evl_push_f -- boundary value correctness.
 *
 * @test        TC_EVL_PUSH_WRAP_EXACT_SLOT_AND_HEAD
 * @req{EVL_004}
 * @verify      Boundary value correctness -- si32_evl_push_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_evl_push_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_push_wrap_exact_slot_and_head(void)
{
    si32_t buf[3] = {0, 0, 0};
    si32_t head = 0;

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_evl_push_f(buf, 3, &head, 10));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_evl_push_f(buf, 3, &head, 20));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_evl_push_f(buf, 3, &head, 30));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_evl_push_f(buf, 3, &head, 40));

    TEST_ASSERT_EQUAL((si32_t)4, head);
    TEST_ASSERT_EQUAL((si32_t)40, buf[0]);
    TEST_ASSERT_EQUAL((si32_t)20, buf[1]);
    TEST_ASSERT_EQUAL((si32_t)30, buf[2]);
}
/**
 * @brief Verify si32_evl_read_f -- boundary value correctness.
 *
 * @test        TC_EVL_READ_AFTER_WRAP_EXACT_AGES
 * @req{EVL_004}
 * @verify      Boundary value correctness -- si32_evl_read_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_evl_read_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_read_after_wrap_exact_ages(void)
{
    si32_t buf[3] = {40, 20, 30};
    si32_t result = 0;

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_evl_read_f(buf, 3, 4, 0, &result));
    TEST_ASSERT_EQUAL((si32_t)40, result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_evl_read_f(buf, 3, 4, 1, &result));
    TEST_ASSERT_EQUAL((si32_t)30, result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_evl_read_f(buf, 3, 4, 2, &result));
    TEST_ASSERT_EQUAL((si32_t)20, result);
}
/**
 * @brief Verify si32_evl_push_filtered_f -- correct computation.
 *
 * @test        TC_EVL_PUSH_FILTERED_EQUAL_THRESHOLD_PUSHES
 * @req{EVL_001}
 * @req{EVL_008}
 * @verify      Correct computation -- si32_evl_push_filtered_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_push_filtered_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_push_filtered_equal_threshold_pushes(void)
{
    si32_t buf[2] = {0, 0};
    si32_t head = 0;
    si32_error_t err = si32_evl_push_filtered_f(buf, 2, &head, 777, 3, 3);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)1, head);
    TEST_ASSERT_EQUAL((si32_t)777, buf[0]);
}
/**
 * @brief Verify si32_evl_window_hash_f -- correct computation.
 *
 * @test        TC_EVL_WINDOW_HASH_SINGLE_ENTRY_EXACT
 * @req{EVL_001}
 * @req{EVL_008}
 * @verify      Correct computation -- si32_evl_window_hash_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_evl_window_hash_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_window_hash_single_entry_exact(void)
{
    si32_t buf[4] = {10, 20, 30, 40};
    si32_t hash = 0;
    si32_error_t err = si32_evl_window_hash_f(buf, 4, 1, 1, &hash);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)167776190, hash);
}
/**
 * @brief Verify si32_evl_count_f -- boundary value correctness.
 *
 * @test        TC_EVL_COUNT_FULL_CAPACITY_BOUNDARY
 * @req{EVL_004}
 * @verify      Boundary value correctness -- si32_evl_count_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_evl_count_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_evl_count_full_capacity_boundary(void)
{
    si32_t count = 0;
    si32_error_t err = si32_evl_count_f(8, 8, &count);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)8, count);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_eventlog tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_evl_push_basic);
    RUN_TEST(test_evl_push_wrap);
    RUN_TEST(test_evl_push_null_buf);
    RUN_TEST(test_evl_push_null_head);
    RUN_TEST(test_evl_read_most_recent);
    RUN_TEST(test_evl_read_older);
    RUN_TEST(test_evl_read_null_buf);
    RUN_TEST(test_evl_read_null_result);
    RUN_TEST(test_evl_count_null2);
    RUN_TEST(test_evl_count_basic);
    RUN_TEST(test_evl_push_filtered_above_threshold);
    RUN_TEST(test_evl_push_filtered_below_threshold);
    RUN_TEST(test_evl_wrapped_false);
    RUN_TEST(test_evl_wrapped_true);
    RUN_TEST(test_evl_hwm_update_null);
    RUN_TEST(test_evl_hwm_update_higher);
    RUN_TEST(test_evl_hwm_update_lower);
    RUN_TEST(test_evl_freeze_gate_not_full);
    RUN_TEST(test_evl_freeze_gate_wrapped);
    RUN_TEST(test_evl_window_hash_null_buf);
    RUN_TEST(test_evl_window_hash_null_result);
    RUN_TEST(test_evl_window_hash_deterministic);

    RUN_TEST(test_evl_push_null);
    RUN_TEST(test_evl_read_null);
    RUN_TEST(test_evl_read_invalid);
    RUN_TEST(test_evl_count_invalid);
    RUN_TEST(test_evl_count_capped);
    RUN_TEST(test_evl_push_filtered_null);
    RUN_TEST(test_evl_hwm_null);
    RUN_TEST(test_evl_freeze_gate_cases);
    RUN_TEST(test_evl_window_hash_null);
    RUN_TEST(test_eventlog_push_neg_capacity);
    RUN_TEST(test_eventlog_read_age_overflow);
    RUN_TEST(test_eventlog_wrapped_neg_cap);
    RUN_TEST(test_evl_push_wrap_exact_slot_and_head);
    RUN_TEST(test_evl_read_after_wrap_exact_ages);
    RUN_TEST(test_evl_push_filtered_equal_threshold_pushes);
    RUN_TEST(test_evl_window_hash_single_entry_exact);
    RUN_TEST(test_evl_count_full_capacity_boundary);
    RUN_TEST(test_evl_count_null);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
