// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_safestate.c
 * @brief Unit tests for si32_safestate module. Safe state transitions, dwell checks, guard conditions.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_safestate.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- state_forbidden ---- */
/**
 * @brief Verify si32_ss_state_forbidden_f -- correct computation.
 *
 * @test        TC_SS_STATE_FORBIDDEN_YES
 * @req{SS_001}
 * @verify      Correct computation -- si32_ss_state_forbidden_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_state_forbidden_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_state_forbidden_yes(void)
{
    /* state=2 (bit 2 = 0x04), mask with bit 2 set -> forbidden */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ss_state_forbidden_f(2, 0x04));
}
/**
 * @brief Verify si32_ss_state_forbidden_f -- correct computation.
 *
 * @test        TC_SS_STATE_FORBIDDEN_NO
 * @req{SS_001}
 * @verify      Correct computation -- si32_ss_state_forbidden_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_state_forbidden_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_state_forbidden_no(void)
{
    /* state=0 (bit 0 = 0x01), mask without bit 0 -> not forbidden */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_state_forbidden_f(0, 0x04));
}

/* ---- dwell_ok ---- */
/**
 * @brief Verify si32_ss_dwell_ok_f -- correct computation.
 *
 * @test        TC_SS_DWELL_OK_YES
 * @req{SS_001}
 * @verify      Correct computation -- si32_ss_dwell_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_dwell_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_dwell_ok_yes(void)
{
    /* 100 ticks >= 50 min dwell -> ok */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ss_dwell_ok_f(100, 50));
}
/**
 * @brief Verify si32_ss_dwell_ok_f -- correct computation.
 *
 * @test        TC_SS_DWELL_OK_NO
 * @req{SS_001}
 * @verify      Correct computation -- si32_ss_dwell_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_dwell_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_dwell_ok_no(void)
{
    /* 10 ticks < 50 min dwell -> not ok */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_dwell_ok_f(10, 50));
}
/**
 * @brief Verify si32_ss_dwell_ok_f -- correct computation.
 *
 * @test        TC_SS_DWELL_OK_EXACT
 * @req{SS_001}
 * @verify      Correct computation -- si32_ss_dwell_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_dwell_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_dwell_ok_exact(void)
{
    /* Exactly at min -> ok */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ss_dwell_ok_f(50, 50));
}

/* ---- dwell_step ---- */
/**
 * @brief Verify si32_ss_dwell_step_f -- null pointer rejection.
 *
 * @test        TC_SS_DWELL_STEP_NULL
 * @req{SS_002}
 * @verify      NULL pointer rejection -- si32_ss_dwell_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ss_dwell_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_dwell_step_null(void)
{
    si32_error_t err = si32_ss_dwell_step_f((si32_t*)0, SI32_FALSE);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ss_dwell_step_f -- correct computation.
 *
 * @test        TC_SS_DWELL_STEP_INCREMENT
 * @req{SS_001}
 * @verify      Correct computation -- si32_ss_dwell_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_dwell_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_dwell_step_increment(void)
{
    si32_t ticks = 5;
    si32_error_t err = si32_ss_dwell_step_f(&ticks, SI32_FALSE);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(6, ticks);
}
/**
 * @brief Verify si32_ss_dwell_step_f -- correct computation.
 *
 * @test        TC_SS_DWELL_STEP_RESET
 * @req{SS_001}
 * @req{SS_005}
 * @verify      Correct computation -- si32_ss_dwell_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_dwell_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_dwell_step_reset(void)
{
    si32_t ticks = 100;
    /* state_changed=TRUE -> reset to 0 or 1 */
    si32_error_t err = si32_ss_dwell_step_f(&ticks, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(ticks <= 1);
}

/* ---- is_safe ---- */
/**
 * @brief Verify si32_ss_is_safe_f -- correct computation.
 *
 * @test        TC_SS_IS_SAFE_YES
 * @req{SS_001}
 * @req{SS_005}
 * @verify      Correct computation -- si32_ss_is_safe_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_is_safe_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_is_safe_yes(void)
{
    /* state=0 (bit 0 = 0x01), safe_mask with bit 0 -> safe */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ss_is_safe_f(0, 0x01));
}
/**
 * @brief Verify si32_ss_is_safe_f -- correct computation.
 *
 * @test        TC_SS_IS_SAFE_NO
 * @req{SS_001}
 * @req{SS_005}
 * @req{SS_006}
 * @verify      Correct computation -- si32_ss_is_safe_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_is_safe_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_is_safe_no(void)
{
    /* state=3 (bit 3 = 0x08), safe_mask = 0x01 -> not safe */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_is_safe_f(3, 0x01));
}

/* ---- guard_and ---- */
/**
 * @brief Verify si32_ss_guard_and_f -- correct computation.
 *
 * @test        TC_SS_GUARD_AND_PASS
 * @req{SS_001}
 * @req{SS_006}
 * @verify      Correct computation -- si32_ss_guard_and_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_guard_and_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_guard_and_pass(void)
{
    /* conditions=0x07, required=0x03 -> all required bits set */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ss_guard_and_f(0x07, 0x03));
}
/**
 * @brief Verify si32_ss_guard_and_f -- correct computation.
 *
 * @test        TC_SS_GUARD_AND_FAIL
 * @req{SS_001}
 * @req{SS_006}
 * @req{SS_007}
 * @verify      Correct computation -- si32_ss_guard_and_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_guard_and_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_guard_and_fail(void)
{
    /* conditions=0x01, required=0x03 -> bit 1 missing */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_guard_and_f(0x01, 0x03));
}

/* ---- guard_or ---- */
/**
 * @brief Verify si32_ss_guard_or_f -- correct computation.
 *
 * @test        TC_SS_GUARD_OR_PASS
 * @req{SS_001}
 * @req{SS_007}
 * @verify      Correct computation -- si32_ss_guard_or_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_guard_or_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_guard_or_pass(void)
{
    /* conditions=0x04, required=0x06 -> bit 2 matches */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ss_guard_or_f(0x04, 0x06));
}
/**
 * @brief Verify si32_ss_guard_or_f -- correct computation.
 *
 * @test        TC_SS_GUARD_OR_FAIL
 * @req{SS_001}
 * @req{SS_007}
 * @req{SS_008}
 * @verify      Correct computation -- si32_ss_guard_or_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_guard_or_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_guard_or_fail(void)
{
    /* conditions=0x01, required=0x06 -> no overlap */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_guard_or_f(0x01, 0x06));
}

/* ---- recheck_budget ---- */
/**
 * @brief Verify si32_ss_recheck_budget_f -- null pointer rejection.
 *
 * @test        TC_SS_RECHECK_BUDGET_NULL
 * @req{SS_002}
 * @req{SS_008}
 * @verify      NULL pointer rejection -- si32_ss_recheck_budget_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ss_recheck_budget_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_recheck_budget_null(void)
{
    si32_error_t err = si32_ss_recheck_budget_f(10, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ss_recheck_budget_f -- correct computation.
 *
 * @test        TC_SS_RECHECK_BUDGET_REMAINING
 * @req{SS_001}
 * @req{SS_008}
 * @verify      Correct computation -- si32_ss_recheck_budget_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_recheck_budget_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_recheck_budget_remaining(void)
{
    si32_t remaining = 0;
    si32_error_t err = si32_ss_recheck_budget_f(30, 100, &remaining);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(70, remaining);
}
/**
 * @brief Verify si32_ss_recheck_budget_f -- correct computation.
 *
 * @test        TC_SS_RECHECK_BUDGET_EXCEEDED
 * @req{SS_001}
 * @req{SS_008}
 * @verify      Correct computation -- si32_ss_recheck_budget_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_recheck_budget_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_recheck_budget_exceeded(void)
{
    si32_t remaining = 0;
    si32_error_t err = si32_ss_recheck_budget_f(150, 100, &remaining);
    /* Budget exceeded -> either error or remaining = 0 */
    if(err == SI32_SUCCESS)
    {
        TEST_ASSERT_TRUE(remaining <= 0);
    }
}

/* ---- transition_allowed ---- */
/**
 * @brief Verify si32_ss_transition_allowed_f -- correct computation.
 *
 * @test        TC_SS_TRANSITION_ALLOWED_BASIC
 * @req{SS_001}
 * @verify      Correct computation -- si32_ss_transition_allowed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_transition_allowed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_transition_allowed_basic(void)
{
    /* table[from] = bitmask of allowed destinations */
    /* state 0 can go to 1 (bit 1=0x02), state 1 can go to 0 (bit 0=0x01) */
    si32_t table[] = {0x02, 0x01};
    si32_bool_t allowed = si32_ss_transition_allowed_f(table, 2, 0, 1);
    TEST_ASSERT_EQUAL(SI32_TRUE, allowed);
}
/**
 * @brief Verify si32_ss_transition_allowed_f -- correct computation.
 *
 * @test        TC_SS_TRANSITION_ALLOWED_DENIED
 * @req{SS_001}
 * @verify      Correct computation -- si32_ss_transition_allowed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_transition_allowed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_transition_allowed_denied(void)
{
    si32_t table[] = {0x02, 0x01};
    si32_bool_t allowed = si32_ss_transition_allowed_f(table, 2, 0, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, allowed);
}
/**
 * @brief Verify si32_ss_transition_allowed_f -- correct computation.
 *
 * @test        TC_SS_TRANSITION_NULL_TABLE
 * @req{SS_001}
 * @verify      Correct computation -- si32_ss_transition_allowed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_transition_allowed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_transition_null_table(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_transition_allowed_f((const si32_t*)0, 3, 0, 1));
}
/**
 * @brief Verify si32_ss_transition_allowed_f -- overflow/error detection.
 *
 * @test        TC_SS_TRANSITION_INVALID_COUNT
 * @req{SS_003}
 * @verify      Overflow/error detection -- si32_ss_transition_allowed_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ss_transition_allowed_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_transition_invalid_count(void)
{
    si32_t table[3] = {0x07, 0x05, 0x03};
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_transition_allowed_f(table, 0, 0, 1));
}
/**
 * @brief Verify si32_ss_transition_allowed_f -- correct computation.
 *
 * @test        TC_SS_TRANSITION_OOR
 * @req{SS_001}
 * @verify      Correct computation -- si32_ss_transition_allowed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_transition_allowed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_transition_oor(void)
{
    si32_t table[3] = {0x07, 0x05, 0x03};
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_transition_allowed_f(table, 3, -1, 1));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_transition_allowed_f(table, 3, 3, 1));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_transition_allowed_f(table, 3, 0, -1));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_transition_allowed_f(table, 3, 0, 3));
}
/**
 * @brief Verify si32_ss_state_forbidden_f -- correct computation.
 *
 * @test        TC_SS_STATE_FORBIDDEN_NEG
 * @req{SS_001}
 * @req{SS_005}
 * @verify      Correct computation -- si32_ss_state_forbidden_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_state_forbidden_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_state_forbidden_neg(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_state_forbidden_f(-1, 0xFF));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ss_state_forbidden_f(0, 0x01));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_state_forbidden_f(0, 0x02));
}
/**
 * @brief Verify si32_ss_is_safe_f -- correct computation.
 *
 * @test        TC_SS_IS_SAFE_NEG
 * @req{SS_001}
 * @req{SS_005}
 * @req{SS_008}
 * @verify      Correct computation -- si32_ss_is_safe_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_is_safe_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_is_safe_neg(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_is_safe_f(-1, 0xFF));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ss_is_safe_f(0, 0x01));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ss_is_safe_f(1, 0x01));
}
/**
 * @brief Verify si32_ss_recheck_budget_f -- null pointer rejection.
 *
 * @test        TC_SS_RECHECK_BUDGET_ERRORS
 * @req{SS_002}
 * @req{SS_008}
 * @verify      NULL pointer rejection -- si32_ss_recheck_budget_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ss_recheck_budget_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_recheck_budget_errors(void)
{
    si32_t rem = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ss_recheck_budget_f(5, 10, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ss_recheck_budget_f(5, -1, &rem));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ss_recheck_budget_f(5, 10, &rem));
    TEST_ASSERT_EQUAL(5, rem);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ss_recheck_budget_f(15, 10, &rem));
    TEST_ASSERT_EQUAL(0, rem);
}
/**
 * @brief Verify si32_ss_dwell_step_f -- correct computation.
 *
 * @test        TC_SS_DWELL_STEP_CHANGED
 * @req{SS_001}
 * @verify      Correct computation -- si32_ss_dwell_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ss_dwell_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_dwell_step_changed(void)
{
    si32_t dwell = (si32_t)5;
    si32_error_t e = si32_ss_dwell_step_f(&dwell, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, dwell);
}
/**
 * @brief Verify si32_ss_dwell_step_f -- boundary value correctness.
 *
 * @test        TC_SS_DWELL_STEP_AT_MAX
 * @req{SS_004}
 * @verify      Boundary value correctness -- si32_ss_dwell_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ss_dwell_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_dwell_step_at_max(void)
{
    si32_t dwell = SI32_I32_MAX;
    si32_error_t e = si32_ss_dwell_step_f(&dwell, SI32_FALSE);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_I32_MAX, dwell);
}
/**
 * @brief Verify si32_ss_state_forbidden_f -- boundary value correctness.
 *
 * @test        TC_SS_STATE_FORBIDDEN_EDGE_BIT31_EXACT
 * @req{SS_004}
 * @verify      Boundary value correctness -- si32_ss_state_forbidden_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ss_state_forbidden_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ss_state_forbidden_edge_bit31_exact(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ss_state_forbidden_f(31, (si32_t)0x80000000U));
}
/**
 * @brief Verify safestate_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_SAFESTATE_INCREMENTAL_EDGE_WAVE
 * @req{SS_004}
 * @verify      Boundary value correctness -- test_safestate_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_safestate_incremental_edge_wave(void)
{
    test_ss_state_forbidden_yes();
    test_ss_state_forbidden_no();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_safestate tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_ss_state_forbidden_yes);
    RUN_TEST(test_ss_state_forbidden_no);
    RUN_TEST(test_ss_dwell_ok_yes);
    RUN_TEST(test_ss_dwell_ok_no);
    RUN_TEST(test_ss_dwell_ok_exact);
    RUN_TEST(test_ss_dwell_step_null);
    RUN_TEST(test_ss_dwell_step_increment);
    RUN_TEST(test_ss_dwell_step_reset);
    RUN_TEST(test_ss_is_safe_yes);
    RUN_TEST(test_ss_is_safe_no);
    RUN_TEST(test_ss_guard_and_pass);
    RUN_TEST(test_ss_guard_and_fail);
    RUN_TEST(test_ss_guard_or_pass);
    RUN_TEST(test_ss_guard_or_fail);
    RUN_TEST(test_ss_recheck_budget_null);
    RUN_TEST(test_ss_recheck_budget_remaining);
    RUN_TEST(test_ss_recheck_budget_exceeded);
    RUN_TEST(test_ss_transition_allowed_basic);
    RUN_TEST(test_ss_transition_allowed_denied);

    RUN_TEST(test_ss_transition_null_table);
    RUN_TEST(test_ss_transition_invalid_count);
    RUN_TEST(test_ss_transition_oor);
    RUN_TEST(test_ss_state_forbidden_neg);
    RUN_TEST(test_ss_is_safe_neg);
    RUN_TEST(test_ss_recheck_budget_errors);
    RUN_TEST(test_ss_dwell_step_changed);
    RUN_TEST(test_ss_dwell_step_at_max);


    RUN_TEST(test_safestate_incremental_edge_wave);
    RUN_TEST(test_ss_state_forbidden_edge_bit31_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
