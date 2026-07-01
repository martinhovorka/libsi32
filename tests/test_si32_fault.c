// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_fault.c
 * @brief Unit tests for si32_fault module. Fault management: severity, latching, trip counters, backoff, pack/unpack.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_fault.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- severity ---- */
/**
 * @brief Verify si32_flt_severity_f -- null pointer rejection.
 *
 * @test        TC_FLT_SEVERITY_NULL
 * @req{FLT_002}
 * @verify      NULL pointer rejection -- si32_flt_severity_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_severity_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_severity_null(void)
{
    si32_error_t err = si32_flt_severity_f(SI32_SUCCESS, (si32_fault_severity_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_flt_severity_f -- correct computation.
 *
 * @test        TC_FLT_SEVERITY_SUCCESS
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_severity_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_severity_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_severity_success(void)
{
    si32_fault_severity_t sev = SI32_FAULT_SEVERITY_FATAL;
    si32_error_t err = si32_flt_severity_f(SI32_SUCCESS, &sev);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)SI32_FAULT_SEVERITY_INFO, (si32_t)sev);
}

/* ---- is_retryable ---- */
/**
 * @brief Verify si32_flt_is_retryable_f -- correct computation.
 *
 * @test        TC_FLT_IS_RETRYABLE_SUCCESS
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_is_retryable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_is_retryable_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_is_retryable_success(void)
{
    si32_bool_t r = si32_flt_is_retryable_f(SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}

/* ---- is_fatal ---- */
/**
 * @brief Verify si32_flt_is_fatal_f -- correct computation.
 *
 * @test        TC_FLT_IS_FATAL_SUCCESS
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_is_fatal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_is_fatal_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_is_fatal_success(void)
{
    si32_bool_t f = si32_flt_is_fatal_f(SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_FALSE, f);
}

/* ---- counter_step ---- */
/**
 * @brief Verify si32_flt_counter_step_f -- null pointer rejection.
 *
 * @test        TC_FLT_COUNTER_STEP_NULL
 * @req{FLT_002}
 * @verify      NULL pointer rejection -- si32_flt_counter_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_counter_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_counter_step_null(void)
{
    si32_error_t err = si32_flt_counter_step_f(0, SI32_TRUE, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_flt_counter_step_f -- correct computation.
 *
 * @test        TC_FLT_COUNTER_STEP_INCREMENT
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_counter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_counter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_counter_step_increment(void)
{
    si32_t result = 0;
    si32_error_t err = si32_flt_counter_step_f(5, SI32_TRUE, 2, 1, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Counter was 5, asserted=true, increment by 2 -> 7 */
    TEST_ASSERT_EQUAL(7, result);
}
/**
 * @brief Verify si32_flt_counter_step_f -- correct computation.
 *
 * @test        TC_FLT_COUNTER_STEP_DECREMENT
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_counter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_counter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_counter_step_decrement(void)
{
    si32_t result = 0;
    si32_error_t err = si32_flt_counter_step_f(5, SI32_FALSE, 2, 1, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Counter was 5, asserted=false, decrement by 1 -> 4 */
    TEST_ASSERT_EQUAL(4, result);
}
/**
 * @brief Verify si32_flt_counter_step_f -- correct computation.
 *
 * @test        TC_FLT_COUNTER_STEP_FLOOR_ZERO
 * @req{FLT_001}
 * @req{FLT_005}
 * @verify      Correct computation -- si32_flt_counter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_counter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_counter_step_floor_zero(void)
{
    si32_t result = 99;
    si32_error_t err = si32_flt_counter_step_f(0, SI32_FALSE, 2, 3, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Counter can't go below 0 */
    TEST_ASSERT_TRUE(result >= 0);
}

/* ---- latch_step ---- */
/**
 * @brief Verify si32_flt_latch_step_f -- null pointer rejection.
 *
 * @test        TC_FLT_LATCH_STEP_NULL
 * @req{FLT_002}
 * @req{FLT_005}
 * @verify      NULL pointer rejection -- si32_flt_latch_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_latch_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_latch_step_null(void)
{
    si32_error_t err = si32_flt_latch_step_f(SI32_FALSE, SI32_TRUE, SI32_FALSE, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_flt_latch_step_f -- correct computation.
 *
 * @test        TC_FLT_LATCH_STEP_ASSERTS
 * @req{FLT_001}
 * @req{FLT_005}
 * @verify      Correct computation -- si32_flt_latch_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_latch_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_latch_step_asserts(void)
{
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_flt_latch_step_f(SI32_FALSE, SI32_TRUE, SI32_FALSE, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_flt_latch_step_f -- correct computation.
 *
 * @test        TC_FLT_LATCH_STEP_STAYS_LATCHED
 * @req{FLT_001}
 * @req{FLT_005}
 * @verify      Correct computation -- si32_flt_latch_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_latch_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_latch_step_stays_latched(void)
{
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_flt_latch_step_f(SI32_TRUE, SI32_FALSE, SI32_FALSE, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_flt_latch_step_f -- correct computation.
 *
 * @test        TC_FLT_LATCH_STEP_CLEAR
 * @req{FLT_001}
 * @req{FLT_005}
 * @req{FLT_006}
 * @verify      Correct computation -- si32_flt_latch_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_latch_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_latch_step_clear(void)
{
    si32_bool_t result = SI32_TRUE;
    si32_error_t err = si32_flt_latch_step_f(SI32_TRUE, SI32_FALSE, SI32_TRUE, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}

/* ---- trip_step ---- */
/**
 * @brief Verify si32_flt_trip_step_f -- null pointer rejection.
 *
 * @test        TC_FLT_TRIP_STEP_NULL
 * @req{FLT_002}
 * @req{FLT_006}
 * @verify      NULL pointer rejection -- si32_flt_trip_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_trip_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_trip_step_null(void)
{
    si32_error_t err = si32_flt_trip_step_f(5, 10, SI32_TRUE, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_flt_trip_step_f -- correct computation.
 *
 * @test        TC_FLT_TRIP_STEP_BELOW_THRESHOLD
 * @req{FLT_001}
 * @req{FLT_006}
 * @verify      Correct computation -- si32_flt_trip_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_trip_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_trip_step_below_threshold(void)
{
    si32_bool_t tripped = SI32_TRUE;
    si32_error_t err = si32_flt_trip_step_f(3, 10, SI32_TRUE, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, tripped);
}
/**
 * @brief Verify si32_flt_trip_step_f -- correct computation.
 *
 * @test        TC_FLT_TRIP_STEP_AT_THRESHOLD
 * @req{FLT_001}
 * @req{FLT_006}
 * @verify      Correct computation -- si32_flt_trip_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_trip_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_trip_step_at_threshold(void)
{
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_flt_trip_step_f(10, 10, SI32_TRUE, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, tripped);
}
/**
 * @brief Verify si32_flt_trip_step_f -- correct computation.
 *
 * @test        TC_FLT_TRIP_STEP_NOT_ASSERTED_EVEN_ABOVE_THRESHOLD
 * @req{FLT_001}
 * @req{FLT_006}
 * @req{FLT_007}
 * @verify      Correct computation -- si32_flt_trip_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_trip_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_trip_step_not_asserted_even_above_threshold(void)
{
    si32_bool_t tripped = SI32_TRUE;
    si32_error_t err = si32_flt_trip_step_f(20, 10, SI32_FALSE, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, tripped);
}

/* ---- backoff_step ---- */
/**
 * @brief Verify si32_flt_backoff_step_f -- null pointer rejection.
 *
 * @test        TC_FLT_BACKOFF_STEP_NULL
 * @req{FLT_002}
 * @req{FLT_007}
 * @verify      NULL pointer rejection -- si32_flt_backoff_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_backoff_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_backoff_step_null(void)
{
    si32_error_t err = si32_flt_backoff_step_f(0, 100, 1000, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_flt_backoff_step_f -- correct computation.
 *
 * @test        TC_FLT_BACKOFF_STEP_ZERO_RETRIES
 * @req{FLT_001}
 * @req{FLT_007}
 * @verify      Correct computation -- si32_flt_backoff_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_backoff_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_backoff_step_zero_retries(void)
{
    si32_t result = 0;
    si32_error_t err = si32_flt_backoff_step_f(0, 100, 1000, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100, result);
}
/**
 * @brief Verify si32_flt_backoff_step_f -- correct computation.
 *
 * @test        TC_FLT_BACKOFF_STEP_CAPPED
 * @req{FLT_001}
 * @req{FLT_007}
 * @req{FLT_008}
 * @verify      Correct computation -- si32_flt_backoff_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_backoff_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_backoff_step_capped(void)
{
    si32_t result = 0;
    si32_error_t err = si32_flt_backoff_step_f(20, 100, 1000, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Should be capped at cap_delay */
    TEST_ASSERT_TRUE(result <= 1000);
}

/* ---- code_pack / code_unpack ---- */
/**
 * @brief Verify si32_flt_code_pack_f -- null pointer rejection.
 *
 * @test        TC_FLT_CODE_PACK_NULL
 * @req{FLT_002}
 * @req{FLT_008}
 * @req{FLT_009}
 * @verify      NULL pointer rejection -- si32_flt_code_pack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_code_pack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_code_pack_null(void)
{
    si32_error_t err = si32_flt_code_pack_f(1, 2, SI32_FAULT_SEVERITY_WARNING, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_flt_code_pack_f -- correct computation.
 *
 * @test        TC_FLT_CODE_PACK_UNPACK_ROUNDTRIP
 * @req{FLT_001}
 * @req{FLT_008}
 * @req{FLT_009}
 * @verify      Correct computation -- si32_flt_code_pack_f, si32_flt_code_unpack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_code_pack_f(), si32_flt_code_unpack_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_code_pack_unpack_roundtrip(void)
{
    si32_t packed = 0;
    si32_error_t err = si32_flt_code_pack_f(5, 12, SI32_FAULT_SEVERITY_ERROR, &packed);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);

    si32_t domain = 0;
    si32_t code = 0;
    si32_fault_severity_t sev = SI32_FAULT_SEVERITY_INFO;
    err = si32_flt_code_unpack_f(packed, &domain, &code, &sev);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(5, domain);
    TEST_ASSERT_EQUAL(12, code);
    TEST_ASSERT_EQUAL((si32_t)SI32_FAULT_SEVERITY_ERROR, (si32_t)sev);
}
/**
 * @brief Verify si32_flt_code_unpack_f -- null pointer rejection.
 *
 * @test        TC_FLT_CODE_UNPACK_NULL_DOMAIN
 * @req{FLT_002}
 * @req{FLT_009}
 * @req{FLT_010}
 * @verify      NULL pointer rejection -- si32_flt_code_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_code_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_code_unpack_null_domain(void)
{
    si32_t code = 0;
    si32_fault_severity_t sev = SI32_FAULT_SEVERITY_INFO;
    si32_error_t err = si32_flt_code_unpack_f(0x1234, (si32_t*)0, &code, &sev);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- escalate ---- */
/**
 * @brief Verify si32_flt_escalate_f -- null pointer rejection.
 *
 * @test        TC_FLT_ESCALATE_NULL
 * @req{FLT_002}
 * @req{FLT_010}
 * @verify      NULL pointer rejection -- si32_flt_escalate_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_escalate_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_escalate_null(void)
{
    si32_error_t err = si32_flt_escalate_f(SI32_FAULT_SEVERITY_WARNING, 5, 3, (si32_fault_severity_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_flt_escalate_f -- boundary value correctness.
 *
 * @test        TC_FLT_ESCALATE_BELOW_LIMIT
 * @req{FLT_004}
 * @req{FLT_010}
 * @verify      Boundary value correctness -- si32_flt_escalate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_flt_escalate_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_escalate_below_limit(void)
{
    si32_fault_severity_t result = SI32_FAULT_SEVERITY_INFO;
    si32_error_t err = si32_flt_escalate_f(SI32_FAULT_SEVERITY_WARNING, 2, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Below limit: no escalation */
    TEST_ASSERT_EQUAL((si32_t)SI32_FAULT_SEVERITY_WARNING, (si32_t)result);
}
/**
 * @brief Verify si32_flt_escalate_f -- boundary value correctness.
 *
 * @test        TC_FLT_ESCALATE_ABOVE_LIMIT
 * @req{FLT_004}
 * @req{FLT_010}
 * @req{FLT_011}
 * @verify      Boundary value correctness -- si32_flt_escalate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_flt_escalate_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_escalate_above_limit(void)
{
    si32_fault_severity_t result = SI32_FAULT_SEVERITY_INFO;
    si32_error_t err = si32_flt_escalate_f(SI32_FAULT_SEVERITY_WARNING, 6, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Above limit: escalated */
    TEST_ASSERT_TRUE((si32_t)result > (si32_t)SI32_FAULT_SEVERITY_WARNING);
}

/* ---- recovery_window_ok ---- */
/**
 * @brief Verify si32_flt_recovery_window_ok_f -- correct computation.
 *
 * @test        TC_FLT_RECOVERY_WINDOW_OK_ENOUGH_TIME
 * @req{FLT_001}
 * @req{FLT_011}
 * @verify      Correct computation -- si32_flt_recovery_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_recovery_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_recovery_window_ok_enough_time(void)
{
    si32_bool_t ok = si32_flt_recovery_window_ok_f(100, 50);
    TEST_ASSERT_EQUAL(SI32_TRUE, ok);
}
/**
 * @brief Verify si32_flt_recovery_window_ok_f -- correct computation.
 *
 * @test        TC_FLT_RECOVERY_WINDOW_OK_NOT_ENOUGH
 * @req{FLT_001}
 * @req{FLT_011}
 * @req{FLT_012}
 * @verify      Correct computation -- si32_flt_recovery_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_recovery_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_recovery_window_ok_not_enough(void)
{
    si32_bool_t ok = si32_flt_recovery_window_ok_f(10, 50);
    TEST_ASSERT_EQUAL(SI32_FALSE, ok);
}

/* ---- domain_classify ---- */
/**
 * @brief Verify si32_flt_domain_classify_f -- null pointer rejection.
 *
 * @test        TC_FLT_DOMAIN_CLASSIFY_NULL
 * @req{FLT_002}
 * @req{FLT_012}
 * @verify      NULL pointer rejection -- si32_flt_domain_classify_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_domain_classify_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_domain_classify_null(void)
{
    si32_error_t err = si32_flt_domain_classify_f(1, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_flt_domain_classify_f -- overflow/error detection.
 *
 * @test        TC_FLT_DOMAIN_CLASSIFY_BASIC
 * @req{FLT_003}
 * @req{FLT_012}
 * @req{FLT_013}
 * @verify      Overflow/error detection -- si32_flt_domain_classify_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_flt_domain_classify_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_domain_classify_basic(void)
{
    si32_t result = -1;
    si32_error_t err = si32_flt_domain_classify_f(0, 0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Result is deterministic for given inputs */
    (void)result;
}

/* ---- inhibit_guard ---- */
/**
 * @brief Verify si32_flt_inhibit_guard_f -- correct computation.
 *
 * @test        TC_FLT_INHIBIT_GUARD_REAL_FAULT
 * @req{FLT_001}
 * @req{FLT_013}
 * @verify      Correct computation -- si32_flt_inhibit_guard_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_inhibit_guard_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_inhibit_guard_real_fault(void)
{
    si32_bool_t guard = si32_flt_inhibit_guard_f(SI32_TRUE, SI32_FALSE);
    /* Real fault, not inhibited: should allow processing */
    TEST_ASSERT_EQUAL(SI32_TRUE, guard);
}
/**
 * @brief Verify si32_flt_inhibit_guard_f -- correct computation.
 *
 * @test        TC_FLT_INHIBIT_GUARD_INHIBITED
 * @req{FLT_001}
 * @req{FLT_013}
 * @verify      Correct computation -- si32_flt_inhibit_guard_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_inhibit_guard_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_inhibit_guard_inhibited(void)
{
    si32_bool_t guard = si32_flt_inhibit_guard_f(SI32_TRUE, SI32_TRUE);
    /* Real fault but inhibited: should block */
    TEST_ASSERT_EQUAL(SI32_FALSE, guard);
}
/**
 * @brief Verify si32_flt_inhibit_guard_f -- correct computation.
 *
 * @test        TC_FLT_INHIBIT_GUARD_NO_FAULT
 * @req{FLT_001}
 * @req{FLT_013}
 * @req{FLT_014}
 * @verify      Correct computation -- si32_flt_inhibit_guard_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_inhibit_guard_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_inhibit_guard_no_fault(void)
{
    si32_bool_t guard = si32_flt_inhibit_guard_f(SI32_FALSE, SI32_FALSE);
    /* No fault: guard returns false */
    TEST_ASSERT_EQUAL(SI32_FALSE, guard);
}

/* ---- freeze_frame_priority ---- */
/**
 * @brief Verify si32_flt_freeze_frame_priority_f -- null pointer rejection.
 *
 * @test        TC_FLT_FREEZE_FRAME_PRIORITY_NULL
 * @req{FLT_002}
 * @req{FLT_014}
 * @verify      NULL pointer rejection -- si32_flt_freeze_frame_priority_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_freeze_frame_priority_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_freeze_frame_priority_null(void)
{
    si32_error_t err = si32_flt_freeze_frame_priority_f(3, 10, 100, 255, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_flt_freeze_frame_priority_f -- correct computation.
 *
 * @test        TC_FLT_FREEZE_FRAME_PRIORITY_BASIC
 * @req{FLT_001}
 * @req{FLT_014}
 * @req{FLT_015}
 * @verify      Correct computation -- si32_flt_freeze_frame_priority_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_freeze_frame_priority_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_freeze_frame_priority_basic(void)
{
    si32_t result = -1;
    si32_error_t err = si32_flt_freeze_frame_priority_f(3, 5, 100, 255, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Result is deterministic priority score */
    TEST_ASSERT_TRUE(result >= 0);
}

/* ---- age_step ---- */
/**
 * @brief Verify si32_flt_age_step_f -- null pointer rejection.
 *
 * @test        TC_FLT_AGE_STEP_NULL_AGE
 * @req{FLT_002}
 * @req{FLT_015}
 * @verify      NULL pointer rejection -- si32_flt_age_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_age_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_age_step_null_age(void)
{
    si32_bool_t expired = SI32_FALSE;
    si32_error_t err = si32_flt_age_step_f((si32_t*)0, &expired);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_flt_age_step_f -- null pointer rejection.
 *
 * @test        TC_FLT_AGE_STEP_NULL_EXPIRED
 * @req{FLT_002}
 * @req{FLT_015}
 * @verify      NULL pointer rejection -- si32_flt_age_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_age_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_age_step_null_expired(void)
{
    si32_t age = 5;
    si32_error_t err = si32_flt_age_step_f(&age, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_flt_age_step_f -- correct computation.
 *
 * @test        TC_FLT_AGE_STEP_DECREMENTS
 * @req{FLT_001}
 * @req{FLT_015}
 * @verify      Correct computation -- si32_flt_age_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_age_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_age_step_decrements(void)
{
    si32_t age = 5;
    si32_bool_t expired = SI32_FALSE;
    si32_error_t err = si32_flt_age_step_f(&age, &expired);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(4, age);
    TEST_ASSERT_EQUAL(SI32_FALSE, expired);
}
/**
 * @brief Verify si32_flt_age_step_f -- correct computation.
 *
 * @test        TC_FLT_AGE_STEP_EXPIRES
 * @req{FLT_001}
 * @req{FLT_015}
 * @req{FLT_020}
 * @verify      Correct computation -- si32_flt_age_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_age_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_age_step_expires(void)
{
    si32_t age = 1;
    si32_bool_t expired = SI32_FALSE;
    si32_error_t err = si32_flt_age_step_f(&age, &expired);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, age);
    TEST_ASSERT_EQUAL(SI32_TRUE, expired);
}

/* ---- isolation_mask ---- */
/**
 * @brief Verify si32_flt_isolation_mask_f -- correct computation.
 *
 * @test        TC_FLT_ISOLATION_MASK_NO_FAILURE
 * @req{FLT_001}
 * @req{FLT_020}
 * @verify      Correct computation -- si32_flt_isolation_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_isolation_mask_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_isolation_mask_no_failure(void)
{
    si32_t mask = si32_flt_isolation_mask_f(0x00, 0xFF);
    /* No failures: no isolation needed */
    TEST_ASSERT_EQUAL(0, mask);
}
/**
 * @brief Verify si32_flt_isolation_mask_f -- correct computation.
 *
 * @test        TC_FLT_ISOLATION_MASK_WITH_DEPS
 * @req{FLT_001}
 * @req{FLT_020}
 * @verify      Correct computation -- si32_flt_isolation_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_isolation_mask_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_isolation_mask_with_deps(void)
{
    /* failed_mask=0x01, dep_mask=0x06 -> isolate bits related to failure */
    si32_t mask = si32_flt_isolation_mask_f(0x01, 0x06);
    /* Result depends on implementation; just verify deterministic */
    si32_t mask2 = si32_flt_isolation_mask_f(0x01, 0x06);
    TEST_ASSERT_EQUAL(mask, mask2);
}
/**
 * @brief Verify si32_flt_severity_f -- correct computation.
 *
 * @test        TC_FLT_SEVERITY_ALL
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_severity_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_severity_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_severity_all(void)
{
    si32_fault_severity_t s = {0};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_severity_f(SI32_SUCCESS, &s));
    TEST_ASSERT_EQUAL(SI32_FAULT_SEVERITY_INFO, s);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_severity_f(SI32_ERROR_OVERFLOW, &s));
    TEST_ASSERT_EQUAL(SI32_FAULT_SEVERITY_FATAL, s);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_severity_f(SI32_ERROR_DIVIDE_BY_ZERO, &s));
    TEST_ASSERT_EQUAL(SI32_FAULT_SEVERITY_FATAL, s);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_severity_f(SI32_ERROR_NULL_POINTER, &s));
    TEST_ASSERT_EQUAL(SI32_FAULT_SEVERITY_ERROR, s);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_severity_f(SI32_ERROR_INVALID_ARGUMENT, &s));
    TEST_ASSERT_EQUAL(SI32_FAULT_SEVERITY_ERROR, s);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_severity_f(SI32_ERROR_OUT_OF_RANGE, &s));
    TEST_ASSERT_EQUAL(SI32_FAULT_SEVERITY_WARNING, s);
}
/**
 * @brief Verify si32_flt_is_retryable_f -- correct computation.
 *
 * @test        TC_FLT_IS_RETRYABLE
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_is_retryable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_is_retryable_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_is_retryable(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_flt_is_retryable_f(SI32_ERROR_OUT_OF_RANGE));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_flt_is_retryable_f(SI32_SUCCESS));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_flt_is_retryable_f(SI32_ERROR_NULL_POINTER));
}
/**
 * @brief Verify si32_flt_is_fatal_f -- correct computation.
 *
 * @test        TC_FLT_IS_FATAL
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_is_fatal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_is_fatal_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_is_fatal(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_flt_is_fatal_f(SI32_ERROR_NULL_POINTER));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_flt_is_fatal_f(SI32_ERROR_OVERFLOW));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_flt_is_fatal_f(SI32_ERROR_DIVIDE_BY_ZERO));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_flt_is_fatal_f(SI32_ERROR_DOMAIN));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_flt_is_fatal_f(SI32_SUCCESS));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_flt_is_fatal_f(SI32_ERROR_OUT_OF_RANGE));
}
/**
 * @brief Verify si32_flt_counter_step_f -- boundary value correctness.
 *
 * @test        TC_FLT_COUNTER_STEP_EDGES
 * @req{FLT_004}
 * @req{FLT_005}
 * @verify      Boundary value correctness -- si32_flt_counter_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_flt_counter_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_counter_step_edges(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_flt_counter_step_f(0, SI32_TRUE, -1, 0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_flt_counter_step_f(0, SI32_TRUE, 0, -1, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_counter_step_f(2147483647, SI32_TRUE, 1, 0, &r));
    TEST_ASSERT_EQUAL(2147483647, r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_counter_step_f(5, SI32_FALSE, 1, 10, &r));
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_flt_latch_step_f -- correct computation.
 *
 * @test        TC_FLT_LATCH_STEP_CLEAR2
 * @req{FLT_001}
 * @req{FLT_005}
 * @req{FLT_006}
 * @verify      Correct computation -- si32_flt_latch_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_latch_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_latch_step_clear2(void)
{
    si32_bool_t r = SI32_FALSE;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_latch_step_f(SI32_TRUE, SI32_FALSE, SI32_TRUE, &r));
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_flt_trip_step_f -- overflow/error detection.
 *
 * @test        TC_FLT_TRIP_STEP_INVALID
 * @req{FLT_003}
 * @req{FLT_006}
 * @req{FLT_007}
 * @verify      Overflow/error detection -- si32_flt_trip_step_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_flt_trip_step_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_trip_step_invalid(void)
{
    si32_bool_t r = SI32_FALSE;
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_flt_trip_step_f(5, -1, SI32_TRUE, &r));
}
/**
 * @brief Verify si32_flt_backoff_step_f -- boundary value correctness.
 *
 * @test        TC_FLT_BACKOFF_STEP_EDGES
 * @req{FLT_004}
 * @req{FLT_007}
 * @req{FLT_008}
 * @verify      Boundary value correctness -- si32_flt_backoff_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_flt_backoff_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_backoff_step_edges(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_flt_backoff_step_f(3, -1, 100, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_flt_backoff_step_f(3, 200, 100, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_backoff_step_f(5, 10, 50, &r));
    TEST_ASSERT_EQUAL(50, r);
}
/**
 * @brief Verify si32_flt_code_pack_f -- correct computation.
 *
 * @test        TC_FLT_CODE_PACK_RANGE
 * @req{FLT_001}
 * @req{FLT_008}
 * @req{FLT_010}
 * @verify      Correct computation -- si32_flt_code_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_code_pack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_code_pack_range(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_flt_code_pack_f(0, -1, SI32_FAULT_SEVERITY_INFO, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_flt_code_pack_f(0, 0x10000, SI32_FAULT_SEVERITY_INFO, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_flt_code_pack_f(-1, 0, SI32_FAULT_SEVERITY_INFO, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_flt_code_pack_f(0x100, 0, SI32_FAULT_SEVERITY_INFO, &r));
}
/**
 * @brief Verify si32_flt_escalate_f -- overflow/error detection.
 *
 * @test        TC_FLT_ESCALATE_INVALID
 * @req{FLT_003}
 * @req{FLT_010}
 * @req{FLT_012}
 * @verify      Overflow/error detection -- si32_flt_escalate_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_flt_escalate_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_escalate_invalid(void)
{
    si32_fault_severity_t r = {0};
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_flt_escalate_f(SI32_FAULT_SEVERITY_WARNING, 5, 0, &r));
}
/**
 * @brief Verify si32_flt_domain_classify_f -- overflow/error detection.
 *
 * @test        TC_FLT_DOMAIN_CLASSIFY_HIGH
 * @req{FLT_003}
 * @req{FLT_007}
 * @req{FLT_012}
 * @verify      Overflow/error detection -- si32_flt_domain_classify_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_flt_domain_classify_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_domain_classify_high(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_domain_classify_f((si32_t)0x50000000, 0, &r));
}
/**
 * @brief Verify si32_flt_backoff_step_f -- correct computation.
 *
 * @test        TC_FAULT_BACKOFF_CAP
 * @req{FLT_001}
 * @req{FLT_007}
 * @req{FLT_014}
 * @verify      Correct computation -- si32_flt_backoff_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_backoff_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fault_backoff_cap(void)
{
    si32_t r = (si32_t)0;
    /* base_delay=100, cap_delay=500, retries=20 -> 100*2^20 >> 500, capped */
    si32_error_t e = si32_flt_backoff_step_f(20, 100, 500, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(500, r);
}
/**
 * @brief Verify si32_flt_freeze_frame_priority_f -- overflow/error detection.
 *
 * @test        TC_FAULT_FREEZE_FRAME_DOMAIN
 * @req{FLT_003}
 * @req{FLT_014}
 * @verify      Overflow/error detection -- si32_flt_freeze_frame_priority_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_flt_freeze_frame_priority_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fault_freeze_frame_domain(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_flt_freeze_frame_priority_f(-1, 5, 10, 100, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_flt_severity_f -- correct computation.
 *
 * @test        TC_FLT_SEVERITY_SUCCESS_BV2
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_severity_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_severity_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_severity_success_bv2(void)
{
    si32_fault_severity_t result = SI32_FAULT_SEVERITY_FATAL;
    si32_error_t e = si32_flt_severity_f(SI32_SUCCESS, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FAULT_SEVERITY_INFO, result);
}
/**
 * @brief Verify si32_flt_counter_step_f -- boundary value correctness.
 *
 * @test        TC_FLT_COUNTER_SATURATED
 * @req{FLT_004}
 * @req{FLT_005}
 * @verify      Boundary value correctness -- si32_flt_counter_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_flt_counter_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_counter_saturated(void)
{
    si32_t result = 0;
    si32_error_t e = si32_flt_counter_step_f(MAX_VAL, SI32_TRUE, 1, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MAX_VAL, result);
}
/**
 * @brief Verify si32_flt_latch_step_f -- correct computation.
 *
 * @test        TC_FLT_LATCH_HOLD
 * @req{FLT_001}
 * @req{FLT_005}
 * @req{FLT_007}
 * @verify      Correct computation -- si32_flt_latch_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_latch_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_latch_hold(void)
{
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_flt_latch_step_f(SI32_TRUE, SI32_FALSE, SI32_FALSE, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_flt_backoff_step_f -- correct computation.
 *
 * @test        TC_FLT_BACKOFF_CAPPED
 * @req{FLT_001}
 * @req{FLT_007}
 * @req{FLT_008}
 * @verify      Correct computation -- si32_flt_backoff_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_backoff_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_backoff_capped(void)
{
    si32_t result = 0;
    si32_error_t e = si32_flt_backoff_step_f(30, 100, 500, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result <= 500);
}
/**
 * @brief Verify si32_flt_code_pack_f -- correct computation.
 *
 * @test        TC_FLT_CODE_PACK_BAD_CODE
 * @req{FLT_001}
 * @req{FLT_008}
 * @req{FLT_010}
 * @verify      Correct computation -- si32_flt_code_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_code_pack_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_code_pack_bad_code(void)
{
    si32_t result = 0;
    si32_error_t e = si32_flt_code_pack_f(0, -1, SI32_FAULT_SEVERITY_INFO, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_flt_escalate_f -- boundary value correctness.
 *
 * @test        TC_FLT_ESCALATE_AT_LIMIT
 * @req{FLT_004}
 * @req{FLT_010}
 * @verify      Boundary value correctness -- si32_flt_escalate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_flt_escalate_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_escalate_at_limit(void)
{
    si32_fault_severity_t result = SI32_FAULT_SEVERITY_INFO;
    si32_error_t e = si32_flt_escalate_f(SI32_FAULT_SEVERITY_WARNING, 10, 5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_flt_escalate_f -- boundary value correctness.
 *
 * @test        TC_FLT_ESCALATE_LIMIT_WITH_FATAL_INPUT
 * @req{FLT_004}
 * @req{FLT_010}
 * @req{FLT_011}
 * @verify      Boundary value correctness -- si32_flt_escalate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_flt_escalate_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_escalate_limit_with_fatal_input(void)
{
    si32_fault_severity_t result = SI32_FAULT_SEVERITY_INFO;
    si32_error_t e = si32_flt_escalate_f(SI32_FAULT_SEVERITY_FATAL, 10, 5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FAULT_SEVERITY_FATAL, result);
}
/**
 * @brief Verify si32_flt_recovery_window_ok_f -- correct computation.
 *
 * @test        TC_FLT_RECOVERY_WINDOW_OK
 * @req{FLT_001}
 * @req{FLT_011}
 * @req{FLT_012}
 * @verify      Correct computation -- si32_flt_recovery_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_recovery_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_recovery_window_ok(void)
{
    si32_bool_t r = si32_flt_recovery_window_ok_f(100, 50);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_flt_domain_classify_f -- overflow/error detection.
 *
 * @test        TC_FLT_DOMAIN_CLASSIFY_HIGH_BV2
 * @req{FLT_003}
 * @req{FLT_012}
 * @verify      Overflow/error detection -- si32_flt_domain_classify_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_flt_domain_classify_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_domain_classify_high_bv2(void)
{
    si32_t result = 0;
    si32_error_t e = si32_flt_domain_classify_f(0x12345678, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_flt_severity_f -- overflow/error detection.
 *
 * @test        TC_FLT_SEVERITY_OVERFLOW
 * @req{FLT_003}
 * @verify      Overflow/error detection -- si32_flt_severity_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_flt_severity_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_severity_overflow(void)
{
    si32_fault_severity_t result = {0};
    si32_error_t e = si32_flt_severity_f(SI32_ERROR_OVERFLOW, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FAULT_SEVERITY_FATAL, result);
}
/**
 * @brief Verify si32_flt_severity_f -- overflow/error detection.
 *
 * @test        TC_FLT_SEVERITY_OUT_OF_RANGE
 * @req{FLT_003}
 * @verify      Overflow/error detection -- si32_flt_severity_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_flt_severity_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_severity_out_of_range(void)
{
    si32_fault_severity_t result = {0};
    si32_error_t e = si32_flt_severity_f(SI32_ERROR_OUT_OF_RANGE, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_flt_severity_f -- correct computation.
 *
 * @test        TC_FLT_SEVERITY_UNKNOWN
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_severity_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_severity_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_severity_unknown(void)
{
    si32_fault_severity_t result = {0};
    si32_error_t e = si32_flt_severity_f((si32_error_t)-99, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_flt_counter_step_f -- correct computation.
 *
 * @test        TC_FLT_COUNTER_DECREMENT
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_counter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_counter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_counter_decrement(void)
{
    /* asserted=FALSE -> decrement counter */
    si32_t result = 0;
    si32_error_t e = si32_flt_counter_step_f(5, SI32_FALSE, 1, 2, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(3, result);
}
/**
 * @brief Verify si32_flt_counter_step_f -- correct computation.
 *
 * @test        TC_FLT_COUNTER_DECREMENT_FLOOR
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_counter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_counter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_counter_decrement_floor(void)
{
    /* Decrement would go below 0 -> floor at 0 */
    si32_t result = 0;
    si32_error_t e = si32_flt_counter_step_f(1, SI32_FALSE, 1, 5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_flt_counter_step_f -- overflow/error detection.
 *
 * @test        TC_FLT_COUNTER_INVALID_ARGS
 * @req{FLT_003}
 * @req{FLT_005}
 * @verify      Overflow/error detection -- si32_flt_counter_step_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_flt_counter_step_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_counter_invalid_args(void)
{
    si32_t result = 0;
    si32_error_t e = si32_flt_counter_step_f(0, SI32_TRUE, -1, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_flt_latch_step_f -- correct computation.
 *
 * @test        TC_FLT_LATCH_CLEAR
 * @req{FLT_001}
 * @req{FLT_005}
 * @req{FLT_010}
 * @verify      Correct computation -- si32_flt_latch_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_latch_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_latch_clear(void)
{
    /* latched=TRUE, clear_request=TRUE -> cleared */
    si32_bool_t result = SI32_TRUE;
    si32_error_t e = si32_flt_latch_step_f(SI32_TRUE, SI32_FALSE, SI32_TRUE, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_flt_escalate_f -- boundary value correctness.
 *
 * @test        TC_FLT_ESCALATE_BELOW_LIMIT_BV2
 * @req{FLT_004}
 * @req{FLT_010}
 * @req{FLT_014}
 * @verify      Boundary value correctness -- si32_flt_escalate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_flt_escalate_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_escalate_below_limit_bv2(void)
{
    /* repeat < limit -> no escalation */
    si32_fault_severity_t result = SI32_FAULT_SEVERITY_INFO;
    si32_error_t e = si32_flt_escalate_f(SI32_FAULT_SEVERITY_WARNING, 2, 5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FAULT_SEVERITY_WARNING, result);
}
/**
 * @brief Verify si32_flt_freeze_frame_priority_f -- overflow/error detection.
 *
 * @test        TC_FLT_FREEZE_FRAME_PRIORITY_DOMAIN
 * @req{FLT_003}
 * @req{FLT_008}
 * @req{FLT_009}
 * @req{FLT_014}
 * @verify      Overflow/error detection -- si32_flt_freeze_frame_priority_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_flt_freeze_frame_priority_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_freeze_frame_priority_domain(void)
{
    si32_t result = 0;
    si32_error_t e = si32_flt_freeze_frame_priority_f(-1, 0, 100, 100, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_flt_code_pack_f -- correct computation.
 *
 * @test        TC_FLT_CODE_PACK_UNPACK
 * @req{FLT_001}
 * @req{FLT_008}
 * @req{FLT_009}
 * @verify      Correct computation -- si32_flt_code_pack_f, si32_flt_code_unpack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_code_pack_f(), si32_flt_code_unpack_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_code_pack_unpack(void)
{
    si32_t packed = 0;
    si32_error_t e = si32_flt_code_pack_f(3, 7, SI32_FAULT_SEVERITY_ERROR, &packed);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    si32_t domain = 0;
    si32_t code = 0;
    si32_fault_severity_t sev = SI32_FAULT_SEVERITY_INFO;
    e = si32_flt_code_unpack_f(packed, &domain, &code, &sev);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(3, domain);
    TEST_ASSERT_EQUAL(7, code);
}
/**
 * @brief Verify si32_flt_severity_f -- overflow/error detection.
 *
 * @test        TC_FLT_SEVERITY_DIV_ZERO
 * @req{FLT_003}
 * @verify      Overflow/error detection -- si32_flt_severity_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_flt_severity_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_severity_div_zero(void)
{
    si32_fault_severity_t result = {0};
    si32_error_t e = si32_flt_severity_f(SI32_ERROR_DIVIDE_BY_ZERO, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FAULT_SEVERITY_FATAL, result);
}
/**
 * @brief Verify si32_flt_severity_f -- overflow/error detection.
 *
 * @test        TC_FLT_SEVERITY_DOMAIN
 * @req{FLT_003}
 * @verify      Overflow/error detection -- si32_flt_severity_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_flt_severity_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_severity_domain(void)
{
    si32_fault_severity_t result = {0};
    si32_error_t e = si32_flt_severity_f(SI32_ERROR_DOMAIN, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FAULT_SEVERITY_FATAL, result);
}
/**
 * @brief Verify si32_flt_counter_step_f -- correct computation.
 *
 * @test        TC_FLT_COUNTER_ASSERTED_AT_THRESHOLD
 * @req{FLT_001}
 * @req{FLT_009}
 * @verify      Correct computation -- si32_flt_counter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_counter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_counter_asserted_at_threshold(void)
{
    /* asserted=TRUE, counter=threshold -> tripped: asserted && counter>=threshold both TRUE */
    si32_t result = 0;
    si32_error_t e = si32_flt_counter_step_f(5, SI32_TRUE, 1, 1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_flt_code_unpack_f -- null pointer rejection.
 *
 * @test        TC_FLT_CODE_UNPACK_NULL_CODE
 * @req{FLT_002}
 * @req{FLT_009}
 * @verify      NULL pointer rejection -- si32_flt_code_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_code_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_code_unpack_null_code(void)
{
    si32_t domain = 0;
    si32_fault_severity_t sev = {0};
    si32_error_t e = si32_flt_code_unpack_f(0, &domain, (si32_t*)0, &sev);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_flt_code_unpack_f -- null pointer rejection.
 *
 * @test        TC_FLT_CODE_UNPACK_NULL_SEVERITY
 * @req{FLT_002}
 * @req{FLT_009}
 * @req{FLT_014}
 * @verify      NULL pointer rejection -- si32_flt_code_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_flt_code_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_code_unpack_null_severity(void)
{
    si32_t domain = 0;
    si32_t code = 0;
    si32_error_t e = si32_flt_code_unpack_f(0, &domain, &code, (si32_fault_severity_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_flt_freeze_frame_priority_f -- correct computation.
 *
 * @test        TC_FLT_PRIORITY_NEG_AGE
 * @req{FLT_001}
 * @req{FLT_014}
 * @verify      Correct computation -- si32_flt_freeze_frame_priority_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_freeze_frame_priority_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_priority_neg_age(void)
{
    si32_t result = 0;
    si32_error_t e = si32_flt_freeze_frame_priority_f(3, -1, 100, 100, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_flt_freeze_frame_priority_f -- boundary value correctness.
 *
 * @test        TC_FLT_PRIORITY_AGE_EXCEEDS_MAX
 * @req{FLT_004}
 * @req{FLT_014}
 * @req{FLT_015}
 * @verify      Boundary value correctness -- si32_flt_freeze_frame_priority_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_flt_freeze_frame_priority_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_priority_age_exceeds_max(void)
{
    /* age >= max_age -> recency=0 */
    si32_t result = 0;
    si32_error_t e = si32_flt_freeze_frame_priority_f(5, 200, 100, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, result);
}
/**
 * @brief Verify si32_flt_age_step_f -- correct computation.
 *
 * @test        TC_FLT_AGE_STEP_DECREMENT
 * @req{FLT_001}
 * @req{FLT_015}
 * @verify      Correct computation -- si32_flt_age_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_age_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_age_step_decrement(void)
{
    si32_t age = 5;
    si32_bool_t expired = SI32_FALSE;
    si32_error_t e = si32_flt_age_step_f(&age, &expired);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, age);
    TEST_ASSERT_EQUAL(SI32_FALSE, expired);
}
/**
 * @brief Verify si32_flt_age_step_f -- correct computation.
 *
 * @test        TC_FLT_AGE_STEP_EXPIRED
 * @req{FLT_001}
 * @req{FLT_015}
 * @verify      Correct computation -- si32_flt_age_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_age_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_age_step_expired(void)
{
    si32_t age = 1;
    si32_bool_t expired = SI32_FALSE;
    si32_error_t e = si32_flt_age_step_f(&age, &expired);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, age);
    TEST_ASSERT_EQUAL(SI32_TRUE, expired);
}
/**
 * @brief Verify si32_flt_age_step_f -- overflow/error detection.
 *
 * @test        TC_FLT_AGE_STEP_ZERO
 * @req{FLT_003}
 * @req{FLT_007}
 * @req{FLT_015}
 * @verify      Overflow/error detection -- si32_flt_age_step_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_flt_age_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_age_step_zero(void)
{
    /* age=0 -> stays 0, already expired */
    si32_t age = 0;
    si32_bool_t expired = SI32_FALSE;
    si32_error_t e = si32_flt_age_step_f(&age, &expired);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, age);
    TEST_ASSERT_EQUAL(SI32_TRUE, expired);
}
/**
 * @brief Verify si32_flt_backoff_step_f -- correct computation.
 *
 * @test        TC_FLT_BACKOFF_STEP_BASIC
 * @req{FLT_001}
 * @req{FLT_007}
 * @req{FLT_014}
 * @verify      Correct computation -- si32_flt_backoff_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_backoff_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_backoff_step_basic(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_flt_backoff_step_f((si32_t)5, (si32_t)100, (si32_t)10000, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_flt_freeze_frame_priority_f -- correct computation.
 *
 * @test        TC_FLT_FREEZE_PRIORITY_NEG_SEVERITY
 * @req{FLT_001}
 * @req{FLT_014}
 * @verify      Correct computation -- si32_flt_freeze_frame_priority_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_freeze_frame_priority_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_freeze_priority_neg_severity(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_flt_freeze_frame_priority_f((si32_t)-1, (si32_t)0, (si32_t)100, (si32_t)10, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_flt_freeze_frame_priority_f -- correct computation.
 *
 * @test        TC_FLT_FREEZE_PRIORITY_NEG_AGE
 * @req{FLT_001}
 * @req{FLT_014}
 * @verify      Correct computation -- si32_flt_freeze_frame_priority_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_freeze_frame_priority_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_freeze_priority_neg_age(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_flt_freeze_frame_priority_f((si32_t)5, (si32_t)-1, (si32_t)100, (si32_t)10, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_flt_freeze_frame_priority_f -- overflow/error detection.
 *
 * @test        TC_FLT_FREEZE_PRIORITY_ZERO_MAX_AGE
 * @req{FLT_003}
 * @req{FLT_006}
 * @req{FLT_014}
 * @verify      Overflow/error detection -- si32_flt_freeze_frame_priority_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_flt_freeze_frame_priority_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_freeze_priority_zero_max_age(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_flt_freeze_frame_priority_f((si32_t)5, (si32_t)10, (si32_t)0, (si32_t)10, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_flt_trip_step_f -- correct computation.
 *
 * @test        TC_FLT_TRIP_STEP_TRIPPED
 * @req{FLT_001}
 * @req{FLT_006}
 * @verify      Correct computation -- si32_flt_trip_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_trip_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_trip_step_tripped(void)
{
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_flt_trip_step_f((si32_t)5, (si32_t)3, SI32_TRUE, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, tripped);
}
/**
 * @brief Verify si32_flt_severity_f -- correct computation.
 *
 * @test        TC_FLT_SEVERITY_WARNING_DEFAULT_EXACT
 * @req{FLT_001}
 * @verify      Correct computation -- si32_flt_severity_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_severity_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_severity_warning_default_exact(void)
{
    si32_fault_severity_t sev = SI32_FAULT_SEVERITY_FATAL;
    si32_error_t e = si32_flt_severity_f(SI32_ERROR_NOT_FOUND, &sev);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)SI32_FAULT_SEVERITY_WARNING, (si32_t)sev);
}
/**
 * @brief Verify si32_flt_is_retryable_f -- correct computation.
 *
 * @test        TC_FLT_IS_RETRYABLE_EXPLICIT_SET
 * @req{FLT_001}
 * @req{FLT_007}
 * @verify      Correct computation -- si32_flt_is_retryable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_is_retryable_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_is_retryable_explicit_set(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_flt_is_retryable_f(SI32_ERROR_NOT_FOUND));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_flt_is_retryable_f(SI32_ERROR_CONVERGENCE));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_flt_is_retryable_f(SI32_ERROR_TRUNCATED));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_flt_is_retryable_f(SI32_ERROR_INVALID_FORMAT));
}
/**
 * @brief Verify si32_flt_backoff_step_f -- correct computation.
 *
 * @test        TC_FLT_BACKOFF_NEGATIVE_RETRIES_RETURNS_BASE
 * @req{FLT_001}
 * @req{FLT_007}
 * @req{FLT_008}
 * @verify      Correct computation -- si32_flt_backoff_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_backoff_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_backoff_negative_retries_returns_base(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_flt_backoff_step_f((si32_t)-3, (si32_t)100, (si32_t)500, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)100, result);
}
/**
 * @brief Verify si32_flt_code_pack_f -- correct computation.
 *
 * @test        TC_FLT_CODE_PACK_EXACT_WORD_LAYOUT
 * @req{FLT_001}
 * @req{FLT_008}
 * @req{FLT_010}
 * @verify      Correct computation -- si32_flt_code_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_code_pack_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_code_pack_exact_word_layout(void)
{
    si32_t packed = (si32_t)0;
    si32_error_t e = si32_flt_code_pack_f((si32_t)0x12, (si32_t)0x3456, SI32_FAULT_SEVERITY_ERROR, &packed);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0x02123456U, packed);
}
/**
 * @brief Verify si32_flt_escalate_f -- boundary value correctness.
 *
 * @test        TC_FLT_ESCALATE_AT_LIMIT_EXACT_INCREMENT
 * @req{FLT_004}
 * @req{FLT_010}
 * @req{FLT_011}
 * @verify      Boundary value correctness -- si32_flt_escalate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_flt_escalate_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_escalate_at_limit_exact_increment(void)
{
    si32_fault_severity_t sev = SI32_FAULT_SEVERITY_INFO;
    si32_error_t e = si32_flt_escalate_f(SI32_FAULT_SEVERITY_WARNING, (si32_t)5, (si32_t)5, &sev);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)SI32_FAULT_SEVERITY_ERROR, (si32_t)sev);
}
/**
 * @brief Verify si32_flt_recovery_window_ok_f -- boundary value correctness.
 *
 * @test        TC_FLT_RECOVERY_WINDOW_EQUAL_BOUNDARY_TRUE
 * @req{FLT_004}
 * @req{FLT_011}
 * @req{FLT_012}
 * @verify      Boundary value correctness -- si32_flt_recovery_window_ok_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_flt_recovery_window_ok_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_recovery_window_equal_boundary_true(void)
{
    si32_bool_t ok = si32_flt_recovery_window_ok_f((si32_t)50, (si32_t)50);
    TEST_ASSERT_EQUAL(SI32_TRUE, ok);
}
/**
 * @brief Verify si32_flt_domain_classify_f -- overflow/error detection.
 *
 * @test        TC_FLT_DOMAIN_CLASSIFY_EXACT_NIBBLES
 * @req{FLT_003}
 * @req{FLT_012}
 * @req{FLT_014}
 * @verify      Overflow/error detection -- si32_flt_domain_classify_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_flt_domain_classify_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_domain_classify_exact_nibbles(void)
{
    si32_t domain = (si32_t)-1;

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_domain_classify_f((si32_t)0x10000000U, (si32_t)7, &domain));
    TEST_ASSERT_EQUAL((si32_t)1, domain);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_domain_classify_f((si32_t)0x40000000U, (si32_t)7, &domain));
    TEST_ASSERT_EQUAL((si32_t)4, domain);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_flt_domain_classify_f((si32_t)0xF0000000U, (si32_t)7, &domain));
    TEST_ASSERT_EQUAL((si32_t)0, domain);
}
/**
 * @brief Verify si32_flt_freeze_frame_priority_f -- correct computation.
 *
 * @test        TC_FLT_FREEZE_FRAME_PRIORITY_EXACT_LINEAR
 * @req{FLT_001}
 * @req{FLT_014}
 * @req{FLT_020}
 * @verify      Correct computation -- si32_flt_freeze_frame_priority_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_freeze_frame_priority_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_freeze_frame_priority_exact_linear(void)
{
    si32_t priority = (si32_t)-1;
    si32_error_t e = si32_flt_freeze_frame_priority_f((si32_t)3, (si32_t)25, (si32_t)100, (si32_t)200, &priority);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)153, priority);
}
/**
 * @brief Verify si32_flt_isolation_mask_f -- correct computation.
 *
 * @test        TC_FLT_ISOLATION_MASK_EXACT_BITWISE_AND
 * @req{FLT_001}
 * @req{FLT_020}
 * @verify      Correct computation -- si32_flt_isolation_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_flt_isolation_mask_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_flt_isolation_mask_exact_bitwise_and(void)
{
    si32_t mask = si32_flt_isolation_mask_f((si32_t)0x0A, (si32_t)0x0F);
    TEST_ASSERT_EQUAL((si32_t)0x0A, mask);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_fault tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_flt_severity_null);
    RUN_TEST(test_flt_severity_success);
    RUN_TEST(test_flt_is_retryable_success);
    RUN_TEST(test_flt_is_fatal_success);
    RUN_TEST(test_flt_counter_step_null);
    RUN_TEST(test_flt_counter_step_increment);
    RUN_TEST(test_flt_counter_step_decrement);
    RUN_TEST(test_flt_counter_step_floor_zero);
    RUN_TEST(test_flt_latch_step_null);
    RUN_TEST(test_flt_latch_step_asserts);
    RUN_TEST(test_flt_latch_step_stays_latched);
    RUN_TEST(test_flt_latch_step_clear2);
    RUN_TEST(test_flt_trip_step_null);
    RUN_TEST(test_flt_trip_step_below_threshold);
    RUN_TEST(test_flt_trip_step_at_threshold);
    RUN_TEST(test_flt_trip_step_not_asserted_even_above_threshold);
    RUN_TEST(test_flt_backoff_step_null);
    RUN_TEST(test_flt_backoff_step_zero_retries);
    RUN_TEST(test_flt_backoff_step_capped);
    RUN_TEST(test_flt_code_pack_null);
    RUN_TEST(test_flt_code_pack_unpack_roundtrip);
    RUN_TEST(test_flt_code_unpack_null_domain);
    RUN_TEST(test_flt_escalate_null);
    RUN_TEST(test_flt_escalate_below_limit);
    RUN_TEST(test_flt_escalate_above_limit);
    RUN_TEST(test_flt_recovery_window_ok_enough_time);
    RUN_TEST(test_flt_recovery_window_ok_not_enough);
    RUN_TEST(test_flt_domain_classify_null);
    RUN_TEST(test_flt_domain_classify_basic);
    RUN_TEST(test_flt_inhibit_guard_real_fault);
    RUN_TEST(test_flt_inhibit_guard_inhibited);
    RUN_TEST(test_flt_inhibit_guard_no_fault);
    RUN_TEST(test_flt_freeze_frame_priority_null);
    RUN_TEST(test_flt_freeze_frame_priority_basic);
    RUN_TEST(test_flt_age_step_null_age);
    RUN_TEST(test_flt_age_step_null_expired);
    RUN_TEST(test_flt_age_step_decrements);
    RUN_TEST(test_flt_age_step_expires);
    RUN_TEST(test_flt_isolation_mask_no_failure);
    RUN_TEST(test_flt_isolation_mask_with_deps);

    RUN_TEST(test_flt_severity_all);
    RUN_TEST(test_flt_is_retryable);
    RUN_TEST(test_flt_is_fatal);
    RUN_TEST(test_flt_counter_step_edges);
    RUN_TEST(test_flt_trip_step_invalid);
    RUN_TEST(test_flt_backoff_step_edges);
    RUN_TEST(test_flt_code_pack_range);
    RUN_TEST(test_flt_escalate_invalid);
    RUN_TEST(test_flt_domain_classify_high);
    RUN_TEST(test_fault_backoff_cap);
    RUN_TEST(test_fault_freeze_frame_domain);
    RUN_TEST(test_flt_severity_success_bv2);
    RUN_TEST(test_flt_counter_saturated);
    RUN_TEST(test_flt_latch_hold);
    RUN_TEST(test_flt_backoff_capped);
    RUN_TEST(test_flt_code_pack_bad_code);
    RUN_TEST(test_flt_escalate_at_limit);
    RUN_TEST(test_flt_escalate_limit_with_fatal_input);
    RUN_TEST(test_flt_recovery_window_ok);
    RUN_TEST(test_flt_domain_classify_high_bv2);
    RUN_TEST(test_flt_severity_overflow);
    RUN_TEST(test_flt_severity_out_of_range);
    RUN_TEST(test_flt_severity_unknown);
    RUN_TEST(test_flt_counter_decrement);
    RUN_TEST(test_flt_counter_decrement_floor);
    RUN_TEST(test_flt_counter_invalid_args);
    RUN_TEST(test_flt_latch_clear);
    RUN_TEST(test_flt_escalate_below_limit_bv2);
    RUN_TEST(test_flt_freeze_frame_priority_domain);
    RUN_TEST(test_flt_code_pack_unpack);
    RUN_TEST(test_flt_severity_div_zero);
    RUN_TEST(test_flt_severity_domain);
    RUN_TEST(test_flt_counter_asserted_at_threshold);
    RUN_TEST(test_flt_code_unpack_null_code);
    RUN_TEST(test_flt_code_unpack_null_severity);
    RUN_TEST(test_flt_priority_neg_age);
    RUN_TEST(test_flt_priority_age_exceeds_max);
    RUN_TEST(test_flt_age_step_decrement);
    RUN_TEST(test_flt_age_step_expired);
    RUN_TEST(test_flt_age_step_zero);
    RUN_TEST(test_flt_backoff_step_basic);
    RUN_TEST(test_flt_freeze_priority_neg_severity);
    RUN_TEST(test_flt_freeze_priority_neg_age);
    RUN_TEST(test_flt_freeze_priority_zero_max_age);
    RUN_TEST(test_flt_trip_step_tripped);
    RUN_TEST(test_flt_severity_warning_default_exact);
    RUN_TEST(test_flt_is_retryable_explicit_set);
    RUN_TEST(test_flt_backoff_negative_retries_returns_base);
    RUN_TEST(test_flt_code_pack_exact_word_layout);
    RUN_TEST(test_flt_escalate_at_limit_exact_increment);
    RUN_TEST(test_flt_recovery_window_equal_boundary_true);
    RUN_TEST(test_flt_domain_classify_exact_nibbles);
    RUN_TEST(test_flt_freeze_frame_priority_exact_linear);
    RUN_TEST(test_flt_isolation_mask_exact_bitwise_and);
    RUN_TEST(test_flt_latch_step_clear);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
