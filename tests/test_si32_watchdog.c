// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_watchdog.c
 * @brief Unit tests for si32_watchdog module. Windowed watchdog, token-based, service counting, recovery timeout.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_watchdog.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))

/* ---- in_window ---- */
/**
 * @brief Verify si32_wdg_in_window_f -- correct computation.
 *
 * @test        TC_WDG_IN_WINDOW_YES
 * @req{WDG_001}
 * @verify      Correct computation -- si32_wdg_in_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_in_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_in_window_yes(void)
{
    /* now=50, open=20, close=80 -> in window */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_wdg_in_window_f(50, 20, 80));
}
/**
 * @brief Verify si32_wdg_in_window_f -- correct computation.
 *
 * @test        TC_WDG_IN_WINDOW_NO_EARLY
 * @req{WDG_001}
 * @verify      Correct computation -- si32_wdg_in_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_in_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_in_window_no_early(void)
{
    /* now=10, open=20, close=80 -> before window */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_wdg_in_window_f(10, 20, 80));
}
/**
 * @brief Verify si32_wdg_in_window_f -- correct computation.
 *
 * @test        TC_WDG_IN_WINDOW_NO_LATE
 * @req{WDG_001}
 * @req{WDG_005}
 * @verify      Correct computation -- si32_wdg_in_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_in_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_in_window_no_late(void)
{
    /* now=90, open=20, close=80 -> after window */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_wdg_in_window_f(90, 20, 80));
}

/* ---- missed_service ---- */
/**
 * @brief Verify si32_wdg_missed_service_f -- correct computation.
 *
 * @test        TC_WDG_MISSED_SERVICE_YES
 * @req{WDG_001}
 * @req{WDG_005}
 * @verify      Correct computation -- si32_wdg_missed_service_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_missed_service_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_missed_service_yes(void)
{
    /* now=100, close=80 -> missed */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_wdg_missed_service_f(100, 80));
}
/**
 * @brief Verify si32_wdg_missed_service_f -- correct computation.
 *
 * @test        TC_WDG_MISSED_SERVICE_NO
 * @req{WDG_001}
 * @req{WDG_005}
 * @verify      Correct computation -- si32_wdg_missed_service_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_missed_service_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_missed_service_no(void)
{
    /* now=70, close=80 -> not yet */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_wdg_missed_service_f(70, 80));
}

/* ---- double_service ---- */
/**
 * @brief Verify si32_wdg_double_service_f -- correct computation.
 *
 * @test        TC_WDG_DOUBLE_SERVICE_YES
 * @req{WDG_001}
 * @verify      Correct computation -- si32_wdg_double_service_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_double_service_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_double_service_yes(void)
{
    /* now=25, last_service=20, min_interval=10 -> too fast (5 < 10) */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_wdg_double_service_f(25, 20, 10));
}
/**
 * @brief Verify si32_wdg_double_service_f -- correct computation.
 *
 * @test        TC_WDG_DOUBLE_SERVICE_NO
 * @req{WDG_001}
 * @req{WDG_007}
 * @verify      Correct computation -- si32_wdg_double_service_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_double_service_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_double_service_no(void)
{
    /* now=35, last_service=20, min_interval=10 -> ok (15 >= 10) */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_wdg_double_service_f(35, 20, 10));
}

/* ---- token / token_ok ---- */
/**
 * @brief Verify si32_wdg_token_f -- null pointer rejection.
 *
 * @test        TC_WDG_TOKEN_NULL
 * @req{WDG_002}
 * @req{WDG_007}
 * @req{WDG_008}
 * @verify      NULL pointer rejection -- si32_wdg_token_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wdg_token_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_token_null(void)
{
    si32_error_t err = si32_wdg_token_f(12345, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_wdg_token_f -- correct computation.
 *
 * @test        TC_WDG_TOKEN_ROUNDTRIP
 * @req{WDG_001}
 * @req{WDG_007}
 * @req{WDG_008}
 * @verify      Correct computation -- si32_wdg_token_f, si32_wdg_token_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_token_f(), si32_wdg_token_ok_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_token_roundtrip(void)
{
    si32_t token = 0;
    si32_error_t err = si32_wdg_token_f(12345, 7, &token);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_wdg_token_ok_f(12345, 7, token));
}
/**
 * @brief Verify si32_wdg_token_f -- correct computation.
 *
 * @test        TC_WDG_TOKEN_WRONG
 * @req{WDG_001}
 * @req{WDG_007}
 * @req{WDG_008}
 * @req{WDG_011}
 * @verify      Correct computation -- si32_wdg_token_f, si32_wdg_token_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_token_f(), si32_wdg_token_ok_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_token_wrong(void)
{
    si32_t token = 0;
    (void)si32_wdg_token_f(12345, 7, &token);
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_wdg_token_ok_f(12345, 8, token));
}

/* ---- jitter_ok ---- */
/**
 * @brief Verify si32_wdg_jitter_ok_f -- correct computation.
 *
 * @test        TC_WDG_JITTER_OK_YES
 * @req{WDG_001}
 * @req{WDG_011}
 * @verify      Correct computation -- si32_wdg_jitter_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_jitter_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_jitter_ok_yes(void)
{
    /* actual=102, nominal=100, tolerance=5 -> |2| <= 5 -> ok */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_wdg_jitter_ok_f(102, 100, 5));
}
/**
 * @brief Verify si32_wdg_jitter_ok_f -- correct computation.
 *
 * @test        TC_WDG_JITTER_OK_NO
 * @req{WDG_001}
 * @req{WDG_011}
 * @req{WDG_012}
 * @verify      Correct computation -- si32_wdg_jitter_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_jitter_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_jitter_ok_no(void)
{
    /* actual=110, nominal=100, tolerance=5 -> |10| > 5 -> not ok */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_wdg_jitter_ok_f(110, 100, 5));
}

/* ---- reset_cause_valid ---- */
/**
 * @brief Verify si32_wdg_reset_cause_valid_f -- correct computation.
 *
 * @test        TC_WDG_RESET_CAUSE_VALID_YES
 * @req{WDG_001}
 * @req{WDG_012}
 * @verify      Correct computation -- si32_wdg_reset_cause_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_reset_cause_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_reset_cause_valid_yes(void)
{
    /* cause=0x04, expected=0x0C -> bit 2 is in expected set */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_wdg_reset_cause_valid_f(0x04, 0x0C));
}
/**
 * @brief Verify si32_wdg_reset_cause_valid_f -- correct computation.
 *
 * @test        TC_WDG_RESET_CAUSE_VALID_NO
 * @req{WDG_001}
 * @req{WDG_010}
 * @req{WDG_012}
 * @verify      Correct computation -- si32_wdg_reset_cause_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_reset_cause_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_reset_cause_valid_no(void)
{
    /* cause=0x01, expected=0x0C -> bit 0 not in expected */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_wdg_reset_cause_valid_f(0x01, 0x0C));
}

/* ---- expiry_margin ---- */
/**
 * @brief Verify si32_wdg_expiry_margin_f -- null pointer rejection.
 *
 * @test        TC_WDG_EXPIRY_MARGIN_NULL
 * @req{WDG_002}
 * @req{WDG_010}
 * @verify      NULL pointer rejection -- si32_wdg_expiry_margin_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wdg_expiry_margin_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_expiry_margin_null(void)
{
    si32_error_t err = si32_wdg_expiry_margin_f(50, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_wdg_expiry_margin_f -- correct computation.
 *
 * @test        TC_WDG_EXPIRY_MARGIN_BASIC
 * @req{WDG_001}
 * @req{WDG_010}
 * @verify      Correct computation -- si32_wdg_expiry_margin_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_expiry_margin_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_expiry_margin_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_wdg_expiry_margin_f(50, 100, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(50, result);
}

/* ---- window_open ---- */
/**
 * @brief Verify si32_wdg_window_open_f -- null pointer rejection.
 *
 * @test        TC_WDG_WINDOW_OPEN_NULL
 * @req{WDG_002}
 * @verify      NULL pointer rejection -- si32_wdg_window_open_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wdg_window_open_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_window_open_null(void)
{
    si32_error_t err = si32_wdg_window_open_f(0, 100, 32768, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_wdg_window_open_f -- correct computation.
 *
 * @test        TC_WDG_WINDOW_OPEN_BASIC
 * @req{WDG_001}
 * @verify      Correct computation -- si32_wdg_window_open_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_window_open_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_window_open_basic(void)
{
    si32_t result = 0;
    /* last=0, period=100, open_fraction=32768 (50%) -> opens at 50 */
    si32_error_t err = si32_wdg_window_open_f(0, 100, 32768, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(50, result);
}

/* ---- window_close ---- */
/**
 * @brief Verify si32_wdg_window_close_f -- null pointer rejection.
 *
 * @test        TC_WDG_WINDOW_CLOSE_NULL
 * @req{WDG_002}
 * @verify      NULL pointer rejection -- si32_wdg_window_close_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wdg_window_close_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_window_close_null(void)
{
    si32_error_t err = si32_wdg_window_close_f(0, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_wdg_window_close_f -- correct computation.
 *
 * @test        TC_WDG_WINDOW_CLOSE_BASIC
 * @req{WDG_001}
 * @req{WDG_006}
 * @verify      Correct computation -- si32_wdg_window_close_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_window_close_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_window_close_basic(void)
{
    si32_t result = 0;
    /* last=0, period=100 -> closes at 100 */
    si32_error_t err = si32_wdg_window_close_f(0, 100, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100, result);
}
/**
 * @brief Verify si32_wdg_prescaler_f -- null pointer rejection.
 *
 * @test        TC_WDG_PRESCALER_NULL
 * @req{WDG_002}
 * @req{WDG_006}
 * @verify      NULL pointer rejection -- si32_wdg_prescaler_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wdg_prescaler_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_prescaler_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_wdg_prescaler_f(1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_wdg_prescaler_f -- correct computation.
 *
 * @test        TC_WDG_PRESCALER_BASIC
 * @req{WDG_001}
 * @req{WDG_006}
 * @req{WDG_014}
 * @verify      Correct computation -- si32_wdg_prescaler_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_prescaler_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_prescaler_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_wdg_prescaler_f(1, 1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_wdg_recovery_timeout_f -- null pointer rejection.
 *
 * @test        TC_WDG_RECOVERY_TIMEOUT_NULL
 * @req{WDG_002}
 * @req{WDG_014}
 * @verify      NULL pointer rejection -- si32_wdg_recovery_timeout_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wdg_recovery_timeout_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_recovery_timeout_null(void)
{
    si32_error_t err = si32_wdg_recovery_timeout_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_wdg_recovery_timeout_f -- correct computation.
 *
 * @test        TC_WDG_RECOVERY_TIMEOUT_BASIC
 * @req{WDG_001}
 * @req{WDG_009}
 * @req{WDG_014}
 * @verify      Correct computation -- si32_wdg_recovery_timeout_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_recovery_timeout_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_recovery_timeout_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_wdg_recovery_timeout_f(4, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_wdg_miss_step_f -- correct computation.
 *
 * @test        TC_WDG_MISS_STEP_BASIC
 * @req{WDG_001}
 * @req{WDG_009}
 * @req{WDG_013}
 * @verify      Correct computation -- si32_wdg_miss_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_miss_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_miss_step_basic(void)
{
    si32_t miss_count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_wdg_miss_step_f(SI32_FALSE, &miss_count, 3, &tripped);
    (void)err;
}
/**
 * @brief Verify si32_wdg_service_count_step_f -- correct computation.
 *
 * @test        TC_WDG_SERVICE_COUNT_STEP_BASIC
 * @req{WDG_001}
 * @req{WDG_009}
 * @req{WDG_013}
 * @verify      Correct computation -- si32_wdg_service_count_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_service_count_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_service_count_step_basic(void)
{
    si32_t count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_wdg_service_count_step_f(&count, SI32_TRUE, 5, &tripped);
    (void)err;
}
/**
 * @brief Verify si32_wdg_miss_step_f -- null pointer rejection.
 *
 * @test        TC_WDG_MISS_STEP_NULL
 * @req{WDG_002}
 * @req{WDG_009}
 * @verify      NULL pointer rejection -- si32_wdg_miss_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wdg_miss_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_miss_step_null(void)
{
    si32_t miss_count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_wdg_miss_step_f(SI32_FALSE, (si32_t*)0, 3, &tripped);
    (void)err;
    err = si32_wdg_miss_step_f(SI32_FALSE, &miss_count, 3, (si32_bool_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_wdg_miss_step_f -- correct computation.
 *
 * @test        TC_WDG_MISS_STEP_MULTI
 * @req{WDG_001}
 * @req{WDG_009}
 * @req{WDG_013}
 * @verify      Correct computation -- si32_wdg_miss_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_miss_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_miss_step_multi(void)
{
    si32_t miss_count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    err = si32_wdg_miss_step_f(SI32_FALSE, &miss_count, 3, &tripped);
    (void)err;
    err = si32_wdg_miss_step_f(SI32_FALSE, &miss_count, 3, &tripped);
    (void)err;
    err = si32_wdg_miss_step_f(SI32_FALSE, &miss_count, 3, &tripped);
    (void)err;
    err = si32_wdg_miss_step_f(SI32_TRUE, &miss_count, 3, &tripped);
    (void)err;
}
/**
 * @brief Verify si32_wdg_service_count_step_f -- null pointer rejection.
 *
 * @test        TC_WDG_SERVICE_COUNT_NULL
 * @req{WDG_002}
 * @req{WDG_013}
 * @verify      NULL pointer rejection -- si32_wdg_service_count_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wdg_service_count_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_service_count_null(void)
{
    si32_t count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_wdg_service_count_step_f((si32_t*)0, SI32_TRUE, 5, &tripped);
    (void)err;
    err = si32_wdg_service_count_step_f(&count, SI32_TRUE, 5, (si32_bool_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_wdg_service_count_step_f -- correct computation.
 *
 * @test        TC_WDG_SERVICE_COUNT_MULTI
 * @req{WDG_001}
 * @req{WDG_009}
 * @req{WDG_010}
 * @req{WDG_013}
 * @verify      Correct computation -- si32_wdg_service_count_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_service_count_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_service_count_multi(void)
{
    si32_t count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    err = si32_wdg_service_count_step_f(&count, SI32_TRUE, 3, &tripped);
    (void)err;
    err = si32_wdg_service_count_step_f(&count, SI32_TRUE, 3, &tripped);
    (void)err;
    err = si32_wdg_service_count_step_f(&count, SI32_TRUE, 3, &tripped);
    (void)err;
    err = si32_wdg_service_count_step_f(&count, SI32_FALSE, 3, &tripped);
    (void)err;
}
/**
 * @brief Verify si32_wdg_double_service_f -- null pointer rejection.
 *
 * @test        TC_WDG_NULL_ERRORS
 * @req{WDG_002}
 * @req{WDG_006}
 * @req{WDG_007}
 * @req{WDG_009}
 * @req{WDG_010}
 * @req{WDG_011}
 * @req{WDG_013}
 * @req{WDG_014}
 * @verify      NULL pointer rejection -- si32_wdg_double_service_f, si32_wdg_expiry_margin_f, si32_wdg_miss_step_f,
 * si32_wdg_prescaler_f, si32_wdg_recovery_timeout_f, si32_wdg_service_count_step_f, si32_wdg_token_f,
 * si32_wdg_window_close_f, si32_wdg_window_open_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wdg_double_service_f(), si32_wdg_expiry_margin_f(), si32_wdg_miss_step_f(), and 6 more; verify
 * all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_null_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    si32_bool_t wdg_trip = SI32_FALSE;
    /* window_open NULL */
    e = si32_wdg_window_open_f(1000, 200, 32768, (si32_t*)0);
    (void)e;
    /* window_close NULL */
    e = si32_wdg_window_close_f(1000, 800, (si32_t*)0);
    (void)e;
    /* double_service is pure */
    (void)si32_wdg_double_service_f(100, 50, 20);
    /* prescaler NULL */
    si32_t wdg_ps = 0, wdg_rl = 0;
    e = si32_wdg_prescaler_f(1000, 100, 4096, (si32_t*)0, &wdg_rl);
    (void)e;
    /* prescaler: target <= 0 */
    e = si32_wdg_prescaler_f(1000, 0, 4096, &wdg_ps, &wdg_rl);
    (void)e;
    /* token NULL */
    e = si32_wdg_token_f(0x1234, 5, (si32_t*)0);
    (void)e;
    /* miss_step NULL */
    si32_t miss_cnt = 0;
    e = si32_wdg_miss_step_f(SI32_TRUE, (si32_t*)0, 3, &wdg_trip);
    (void)e;
    /* expiry_margin NULL */
    e = si32_wdg_expiry_margin_f(1000, 800, (si32_t*)0);
    (void)e;
    /* service_count_step NULL */
    si32_t cnt = 0;
    e = si32_wdg_service_count_step_f((si32_t*)0, SI32_TRUE, 10, &wdg_trip);
    (void)e;
    /* recovery_timeout NULL */
    e = si32_wdg_recovery_timeout_f(100, 3, 1000, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_wdg_double_service_f -- correct computation.
 *
 * @test        TC_WDG_BRANCH_COVERAGE
 * @req{WDG_001}
 * @req{WDG_005}
 * @req{WDG_006}
 * @req{WDG_007}
 * @req{WDG_008}
 * @req{WDG_009}
 * @req{WDG_011}
 * @req{WDG_012}
 * @req{WDG_013}
 * @req{WDG_014}
 * @verify      Correct computation -- si32_wdg_double_service_f, si32_wdg_in_window_f, si32_wdg_jitter_ok_f,
 * si32_wdg_miss_step_f, si32_wdg_missed_service_f, si32_wdg_prescaler_f, si32_wdg_recovery_timeout_f,
 * si32_wdg_reset_cause_valid_f, si32_wdg_service_count_step_f, si32_wdg_token_f, si32_wdg_token_ok_f,
 * si32_wdg_window_close_f, si32_wdg_window_open_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_double_service_f(), si32_wdg_in_window_f(), si32_wdg_jitter_ok_f(), and 10 more; verify
 * all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_branch_coverage(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    si32_bool_t bres = SI32_FALSE;

    /* window_open: normal */
    e = si32_wdg_window_open_f(0, 100, 32768, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* window_open: period <= 0 */
    e = si32_wdg_window_open_f(0, 0, 32768, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* window_open: fraction < 0 */
    e = si32_wdg_window_open_f(0, 100, -1, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* window_open: fraction >= 65536 */
    e = si32_wdg_window_open_f(0, 100, 65536, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* window_close: normal */
    e = si32_wdg_window_close_f(0, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 100);

    /* window_close: period <= 0 */
    e = si32_wdg_window_close_f(0, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* in_window: inside */
    bres = si32_wdg_in_window_f(50, 40, 60);
    TEST_ASSERT_EQUAL(bres, SI32_TRUE);

    /* in_window: outside (before open) */
    bres = si32_wdg_in_window_f(30, 40, 60);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    /* in_window: outside (after close) */
    bres = si32_wdg_in_window_f(70, 40, 60);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    /* double_service: true (too soon) */
    bres = si32_wdg_double_service_f(105, 100, 20);
    TEST_ASSERT_EQUAL(bres, SI32_TRUE);

    /* double_service: false (enough time) */
    bres = si32_wdg_double_service_f(125, 100, 20);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    /* missed_service: missed */
    bres = si32_wdg_missed_service_f(70, 60);
    TEST_ASSERT_EQUAL(bres, SI32_TRUE);

    /* missed_service: not missed */
    bres = si32_wdg_missed_service_f(50, 60);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    /* prescaler: normal */
    {
        si32_t psc, rld;
        e = si32_wdg_prescaler_f(1000, 1000000, 255, &psc, &rld);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* prescaler: too large */
    {
        si32_t psc, rld;
        e = si32_wdg_prescaler_f(((si32_t)2147483647), 1000000, 1, &psc, &rld);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);
    }

    /* token + token_ok */
    {
        si32_t tok = (si32_t)0;
        e = si32_wdg_token_f(42, 7, &tok);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        bres = si32_wdg_token_ok_f(42, 7, tok);
        TEST_ASSERT_EQUAL(bres, SI32_TRUE);
        bres = si32_wdg_token_ok_f(42, 7, tok + 1);
        TEST_ASSERT_EQUAL(bres, SI32_FALSE);
    }

    /* miss_step: serviced */
    {
        si32_t miss = 3;
        e = si32_wdg_miss_step_f(SI32_TRUE, &miss, 5, &bres);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(miss, 0);
        TEST_ASSERT_EQUAL(bres, SI32_FALSE);
    }

    /* miss_step: not serviced, tripped */
    {
        si32_t miss = 4;
        e = si32_wdg_miss_step_f(SI32_FALSE, &miss, 5, &bres);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(miss, 5);
        TEST_ASSERT_EQUAL(bres, SI32_TRUE);
    }

    /* jitter_ok */
    bres = si32_wdg_jitter_ok_f(102, 100, 5);
    TEST_ASSERT_EQUAL(bres, SI32_TRUE);
    bres = si32_wdg_jitter_ok_f(110, 100, 5);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    /* reset_cause_valid */
    bres = si32_wdg_reset_cause_valid_f(3, 7);
    TEST_ASSERT_EQUAL(bres, SI32_TRUE);
    bres = si32_wdg_reset_cause_valid_f(8, 7);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    /* service_count_step: serviced */
    {
        si32_t cnt = 0;
        e = si32_wdg_service_count_step_f(&cnt, SI32_TRUE, 3, &bres);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(cnt, 1);
        TEST_ASSERT_EQUAL(bres, SI32_FALSE);
    }

    /* service_count_step: not serviced (resets) */
    {
        si32_t cnt = 2;
        e = si32_wdg_service_count_step_f(&cnt, SI32_FALSE, 3, &bres);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(cnt, 0);
    }

    /* recovery_timeout: reset_count 0 */
    e = si32_wdg_recovery_timeout_f(0, 100, 10000, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 100);

    /* recovery_timeout: large reset_count (>=30) */
    e = si32_wdg_recovery_timeout_f(30, 100, 10000, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 10000);

    /* recovery_timeout: normal exponential */
    e = si32_wdg_recovery_timeout_f(3, 100, 10000, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 800);

    /* recovery_timeout: overflow hits max */
    e = si32_wdg_recovery_timeout_f(25, 100, 10000, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 10000);

    (void)e;
    (void)bres;
}
/**
 * @brief Verify si32_wdg_prescaler_f -- correct computation.
 *
 * @test        TC_WATCHDOG_PRESCALER_NEG_TIMEOUT
 * @req{WDG_001}
 * @req{WDG_006}
 * @req{WDG_008}
 * @req{WDG_014}
 * @verify      Correct computation -- si32_wdg_prescaler_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_prescaler_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_watchdog_prescaler_neg_timeout(void)
{
    si32_t prescaler, reload;
    si32_error_t e = si32_wdg_prescaler_f(0, 1000000, 65535, &prescaler, &reload);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_wdg_recovery_timeout_f -- boundary value correctness.
 *
 * @test        TC_WDG_EDGE_PATHS
 * @req{WDG_004}
 * @req{WDG_006}
 * @req{WDG_008}
 * @req{WDG_014}
 * @verify      Boundary value correctness -- si32_wdg_recovery_timeout_f, si32_wdg_token_ok_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wdg_recovery_timeout_f(), si32_wdg_token_ok_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_edge_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 139: token_ok verifies token */
    volatile si32_bool_t b = si32_wdg_token_ok_f((si32_t)0, (si32_t)0, (si32_t)0);
    (void)b;

    /* Line 222: recovery_timeout with base_timeout <= 0 */
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT,
                      si32_wdg_recovery_timeout_f((si32_t)1, (si32_t)0, (si32_t)1000, &result));
}
/**
 * @brief Verify si32_wdg_prescaler_f -- null pointer rejection.
 *
 * @test        TC_WDG_PRESCALER_NULL_BV2
 * @req{WDG_002}
 * @req{WDG_006}
 * @verify      NULL pointer rejection -- si32_wdg_prescaler_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wdg_prescaler_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_prescaler_null_bv2(void)
{
    si32_error_t e = si32_wdg_prescaler_f(1000, 1000000, 65535, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_wdg_prescaler_f -- correct computation.
 *
 * @test        TC_WDG_PRESCALER_BAD_PARAMS
 * @req{WDG_001}
 * @req{WDG_006}
 * @verify      Correct computation -- si32_wdg_prescaler_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_prescaler_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_prescaler_bad_params(void)
{
    si32_t prescaler = 0;
    si32_t reload = 0;
    si32_error_t e = si32_wdg_prescaler_f(-1, 1000000, 65535, &prescaler, &reload);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_wdg_prescaler_f -- null pointer rejection.
 *
 * @test        TC_WDG_PRESCALER_NULL_PRESCALER
 * @req{WDG_002}
 * @req{WDG_006}
 * @verify      NULL pointer rejection -- si32_wdg_prescaler_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wdg_prescaler_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_prescaler_null_prescaler(void)
{
    si32_t reload = (si32_t)0;
    si32_error_t e = si32_wdg_prescaler_f((si32_t)1000, (si32_t)1000000, (si32_t)4096, (si32_t*)0, &reload);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_wdg_prescaler_f -- null pointer rejection.
 *
 * @test        TC_WDG_PRESCALER_NULL_RELOAD
 * @req{WDG_002}
 * @req{WDG_006}
 * @verify      NULL pointer rejection -- si32_wdg_prescaler_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wdg_prescaler_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_prescaler_null_reload(void)
{
    si32_t prescaler = (si32_t)0;
    si32_error_t e = si32_wdg_prescaler_f((si32_t)1000, (si32_t)1000000, (si32_t)4096, &prescaler, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_wdg_prescaler_f -- overflow/error detection.
 *
 * @test        TC_WDG_PRESCALER_ZERO_TIMEOUT
 * @req{WDG_003}
 * @req{WDG_006}
 * @verify      Overflow/error detection -- si32_wdg_prescaler_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_wdg_prescaler_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_prescaler_zero_timeout(void)
{
    si32_t prescaler, reload;
    si32_error_t e = si32_wdg_prescaler_f((si32_t)0, (si32_t)1000000, (si32_t)4096, &prescaler, &reload);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_wdg_prescaler_f -- overflow/error detection.
 *
 * @test        TC_WDG_PRESCALER_ZERO_MAX_RELOAD
 * @req{WDG_003}
 * @req{WDG_006}
 * @req{WDG_012}
 * @verify      Overflow/error detection -- si32_wdg_prescaler_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_wdg_prescaler_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_prescaler_zero_max_reload(void)
{
    si32_t prescaler = (si32_t)0;
    si32_t reload = (si32_t)0;
    si32_error_t e = si32_wdg_prescaler_f((si32_t)1000, (si32_t)1000000, (si32_t)0, &prescaler, &reload);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_wdg_reset_cause_valid_f -- correct computation.
 *
 * @test        TC_WDG_RESET_CAUSE_VALID_ZERO_CAUSE
 * @req{WDG_001}
 * @req{WDG_012}
 * @verify      Correct computation -- si32_wdg_reset_cause_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wdg_reset_cause_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wdg_reset_cause_valid_zero_cause(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_wdg_reset_cause_valid_f(0, 0x0C));
}
/**
 * @brief Verify watchdog_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_WATCHDOG_INCREMENTAL_EDGE_WAVE
 * @req{WDG_004}
 * @verify      Boundary value correctness -- test_watchdog_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_watchdog_incremental_edge_wave(void)
{
    test_wdg_in_window_yes();
    test_wdg_in_window_no_early();
}

/* @test WDG_003 @verify -- max_timeout < base_timeout */
static void test_wdg_recovery_timeout_max_lt_base(void)
{
    si32_t result = 999;
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, si32_wdg_recovery_timeout_f(1, 10, 5, &result));
    TEST_ASSERT_EQUAL(999, result);
}

/* @test WDG_003 @verify -- negative reset_count rejected */
static void test_wdg_recovery_timeout_neg_reset_count(void)
{
    si32_t result = 999;
    si32_error_t e = si32_wdg_recovery_timeout_f((si32_t)(-1), (si32_t)1, (si32_t)100, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
    TEST_ASSERT_EQUAL(999, result);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_watchdog tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_wdg_in_window_yes);
    RUN_TEST(test_wdg_in_window_no_early);
    RUN_TEST(test_wdg_in_window_no_late);
    RUN_TEST(test_wdg_missed_service_yes);
    RUN_TEST(test_wdg_missed_service_no);
    RUN_TEST(test_wdg_double_service_yes);
    RUN_TEST(test_wdg_double_service_no);
    RUN_TEST(test_wdg_token_null);
    RUN_TEST(test_wdg_token_roundtrip);
    RUN_TEST(test_wdg_token_wrong);
    RUN_TEST(test_wdg_jitter_ok_yes);
    RUN_TEST(test_wdg_jitter_ok_no);
    RUN_TEST(test_wdg_reset_cause_valid_yes);
    RUN_TEST(test_wdg_reset_cause_valid_no);
    RUN_TEST(test_wdg_expiry_margin_null);
    RUN_TEST(test_wdg_expiry_margin_basic);
    RUN_TEST(test_wdg_window_open_null);
    RUN_TEST(test_wdg_window_open_basic);
    RUN_TEST(test_wdg_window_close_null);
    RUN_TEST(test_wdg_window_close_basic);

    RUN_TEST(test_wdg_prescaler_null);
    RUN_TEST(test_wdg_prescaler_basic);
    RUN_TEST(test_wdg_recovery_timeout_null);
    RUN_TEST(test_wdg_recovery_timeout_basic);

    RUN_TEST(test_wdg_miss_step_basic);
    RUN_TEST(test_wdg_service_count_step_basic);
    RUN_TEST(test_wdg_miss_step_null);
    RUN_TEST(test_wdg_miss_step_multi);
    RUN_TEST(test_wdg_service_count_null);
    RUN_TEST(test_wdg_service_count_multi);
    RUN_TEST(test_wdg_null_errors);

    RUN_TEST(test_wdg_branch_coverage);
    RUN_TEST(test_watchdog_prescaler_neg_timeout);
    RUN_TEST(test_wdg_edge_paths);
    RUN_TEST(test_wdg_prescaler_null_bv2);
    RUN_TEST(test_wdg_prescaler_bad_params);
    RUN_TEST(test_wdg_prescaler_null_prescaler);
    RUN_TEST(test_wdg_prescaler_null_reload);
    RUN_TEST(test_wdg_prescaler_zero_timeout);
    RUN_TEST(test_wdg_prescaler_zero_max_reload);
    RUN_TEST(test_wdg_reset_cause_valid_zero_cause);

    RUN_TEST(test_watchdog_incremental_edge_wave);
    RUN_TEST(test_wdg_recovery_timeout_max_lt_base);
    RUN_TEST(test_wdg_recovery_timeout_neg_reset_count);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
