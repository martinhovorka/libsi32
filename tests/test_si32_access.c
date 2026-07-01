// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_access.c
 * @brief Unit tests for si32_access.h -- access control primitives.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_access.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>

/* --- capable --- */
/**
 * @brief Verify si32_acc_capable_f -- correct computation.
 *
 * @test        TC_ACC_CAPABLE
 * @req{ACC_001}
 * @verify      Correct computation -- si32_acc_capable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_acc_capable_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_capable(void)
{
    /* Granted has all required bits */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_capable_f(0x0F, 0x03));
    /* Missing required bits */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_acc_capable_f(0x01, 0x03));
    /* All zero -> capable */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_capable_f(0x00, 0x00));
    /* Exact match */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_capable_f(0xFF, 0xFF));
}

/* --- mode_allowed --- */
/**
 * @brief Verify si32_acc_mode_allowed_f -- correct computation.
 *
 * @test        TC_ACC_MODE_ALLOWED
 * @req{ACC_001}
 * @verify      Correct computation -- si32_acc_mode_allowed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_acc_mode_allowed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_mode_allowed(void)
{
    /* Current mode bit is set in allowed mask */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_mode_allowed_f(2, 0x04));
    /* Mode 0 -> bit 0 = 0x01 */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_mode_allowed_f(0, 0x01));
    /* Mode not allowed */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_acc_mode_allowed_f(3, 0x01));
}
/**
 * @brief Verify si32_acc_mode_allowed_f -- boundary value correctness.
 *
 * @test        TC_ACC_MODE_ALLOWED_EDGE_WRAPPED_INDICES
 * @req{ACC_004}
 * @verify      Boundary value correctness -- si32_acc_mode_allowed_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_acc_mode_allowed_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_mode_allowed_edge_wrapped_indices(void)
{
    const si32_t bit31 = (si32_t)((si32_u32_t)1U << 31U);
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_mode_allowed_f(33, 0x02));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_mode_allowed_f(-1, bit31));
}

/* --- privilege_ok --- */
/**
 * @brief Verify si32_acc_privilege_ok_f -- correct computation.
 *
 * @test        TC_ACC_PRIVILEGE_OK
 * @req{ACC_001}
 * @verify      Correct computation -- si32_acc_privilege_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_acc_privilege_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_privilege_ok(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_privilege_ok_f(5, 3));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_privilege_ok_f(3, 3));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_acc_privilege_ok_f(2, 3));
}

/* --- escalation_allowed --- */
/**
 * @brief Verify si32_acc_escalation_allowed_f -- correct computation.
 *
 * @test        TC_ACC_ESCALATION_ALLOWED
 * @req{ACC_001}
 * @verify      Correct computation -- si32_acc_escalation_allowed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_acc_escalation_allowed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_escalation_allowed(void)
{
    /* from_level bit set in mask -> allowed */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_escalation_allowed_f(2, 0x04));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_acc_escalation_allowed_f(3, 0x04));
}
/**
 * @brief Verify si32_acc_escalation_allowed_f -- boundary value correctness.
 *
 * @test        TC_ACC_ESCALATION_ALLOWED_EDGE_WRAPPED_INDEX
 * @req{ACC_004}
 * @verify      Boundary value correctness -- si32_acc_escalation_allowed_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_acc_escalation_allowed_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_escalation_allowed_edge_wrapped_index(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_escalation_allowed_f(32, 0x01));
}

/* --- lockstep_check --- */
/**
 * @brief Verify si32_acc_lockstep_check_f -- correct computation.
 *
 * @test        TC_ACC_LOCKSTEP_CHECK
 * @req{ACC_001}
 * @verify      Correct computation -- si32_acc_lockstep_check_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_acc_lockstep_check_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_lockstep_check(void)
{
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_acc_lockstep_check_f(42, 42));
    TEST_ASSERT_TRUE(si32_acc_lockstep_check_f(42, 43) != SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_acc_lockstep_check_f(0, 0));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_acc_lockstep_check_f(-1, -1));
}

/* --- token_consume --- */
/**
 * @brief Verify si32_acc_token_consume_f -- null pointer rejection.
 *
 * @test        TC_ACC_TOKEN_CONSUME
 * @req{ACC_002}
 * @verify      NULL pointer rejection -- si32_acc_token_consume_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_acc_token_consume_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_token_consume(void)
{
    si32_t tokens = 3;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_acc_token_consume_f(&tokens));
    TEST_ASSERT_EQUAL(2, tokens);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_acc_token_consume_f(&tokens));
    TEST_ASSERT_EQUAL(1, tokens);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_acc_token_consume_f(&tokens));
    TEST_ASSERT_EQUAL(0, tokens);
    /* No tokens left */
    TEST_ASSERT_TRUE(si32_acc_token_consume_f(&tokens) != SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_acc_token_consume_f((si32_t*)0));
}
/**
 * @brief Verify si32_acc_token_consume_f -- boundary value correctness.
 *
 * @test        TC_ACC_TOKEN_CONSUME_EDGE_NEGATIVE_COUNT_REJECTED
 * @req{ACC_004}
 * @verify      Boundary value correctness -- si32_acc_token_consume_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_acc_token_consume_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_token_consume_edge_negative_count_rejected(void)
{
    si32_t tokens = -2;
    TEST_ASSERT_TRUE(si32_acc_token_consume_f(&tokens) != SI32_SUCCESS);
    TEST_ASSERT_EQUAL(-2, tokens);
}

/* --- token_replenish --- */
/**
 * @brief Verify si32_acc_token_replenish_f -- null pointer rejection.
 *
 * @test        TC_ACC_TOKEN_REPLENISH
 * @req{ACC_002}
 * @verify      NULL pointer rejection -- si32_acc_token_replenish_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_acc_token_replenish_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_token_replenish(void)
{
    si32_t tokens = 5;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_acc_token_replenish_f(&tokens, 3, 10));
    TEST_ASSERT_EQUAL(8, tokens);
    /* Capped at max */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_acc_token_replenish_f(&tokens, 5, 10));
    TEST_ASSERT_EQUAL(10, tokens);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_acc_token_replenish_f((si32_t*)0, 1, 10));
}
/**
 * @brief Verify si32_acc_token_replenish_f -- boundary value correctness.
 *
 * @test        TC_ACC_TOKEN_REPLENISH_EDGE_REFILL_EXCEEDS_CAPACITY
 * @req{ACC_004}
 * @verify      Boundary value correctness -- si32_acc_token_replenish_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_acc_token_replenish_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_token_replenish_edge_refill_exceeds_capacity(void)
{
    si32_t tokens = 1;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_acc_token_replenish_f(&tokens, 12, 10));
    TEST_ASSERT_EQUAL(10, tokens);
}
/**
 * @brief Verify si32_acc_token_replenish_f -- boundary value correctness.
 *
 * @test        TC_ACC_TOKEN_REPLENISH_EDGE_EXACT_LIMIT_REACHED
 * @req{ACC_004}
 * @verify      Boundary value correctness -- si32_acc_token_replenish_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_acc_token_replenish_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_token_replenish_edge_exact_limit_reached(void)
{
    si32_t tokens = 7;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_acc_token_replenish_f(&tokens, 3, 10));
    TEST_ASSERT_EQUAL(10, tokens);
}

/* --- session_valid --- */
/**
 * @brief Verify si32_acc_session_valid_f -- correct computation.
 *
 * @test        TC_ACC_SESSION_VALID
 * @req{ACC_001}
 * @verify      Correct computation -- si32_acc_session_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_acc_session_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_session_valid(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_session_valid_f(42, 42));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_acc_session_valid_f(42, 43));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_acc_session_valid_f(0, 0));
}
/**
 * @brief Verify si32_acc_token_replenish_f -- correct computation.
 *
 * @test        TC_ACCESS_NEG_PARAMS
 * @req{ACC_001}
 * @req{ACC_003}
 * @verify      Correct computation -- si32_acc_token_replenish_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_acc_token_replenish_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_access_neg_params(void)
{
    si32_t tokens = 5;
    si32_error_t e = SI32_SUCCESS;
    e = si32_acc_token_replenish_f(&tokens, -1, 10);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
    e = si32_acc_token_replenish_f(&tokens, 1, -1);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}

/**
 * @brief Verify si32_acc_token_consume_f -- NULL pointer rejection.
 *
 * @test        TC_ACC_TOKEN_CONSUME_NULL
 * @req{ACC_002}
 * @verify      NULL pointer rejection -- si32_acc_token_consume_f
 * @precondition token_count parameter set to NULL.
 * @action      Call si32_acc_token_consume_f() with NULL pointer and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_token_consume_null(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_acc_token_consume_f((si32_t*)0));
}

/**
 * @brief Verify si32_acc_token_replenish_f -- NULL pointer rejection.
 *
 * @test        TC_ACC_TOKEN_REPLENISH_NULL
 * @req{ACC_002}
 * @verify      NULL pointer rejection -- si32_acc_token_replenish_f
 * @precondition token_count parameter set to NULL.
 * @action      Call si32_acc_token_replenish_f() with NULL pointer and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_acc_token_replenish_null(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_acc_token_replenish_f((si32_t*)0, 3, 10));
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_access tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_acc_capable);
    RUN_TEST(test_acc_mode_allowed);
    RUN_TEST(test_acc_mode_allowed_edge_wrapped_indices);
    RUN_TEST(test_acc_privilege_ok);
    RUN_TEST(test_acc_escalation_allowed);
    RUN_TEST(test_acc_escalation_allowed_edge_wrapped_index);
    RUN_TEST(test_acc_lockstep_check);
    RUN_TEST(test_acc_token_consume);
    RUN_TEST(test_acc_token_consume_edge_negative_count_rejected);
    RUN_TEST(test_acc_token_replenish);
    RUN_TEST(test_acc_token_replenish_edge_refill_exceeds_capacity);
    RUN_TEST(test_acc_token_replenish_edge_exact_limit_reached);
    RUN_TEST(test_acc_session_valid);
    RUN_TEST(test_access_neg_params);
    RUN_TEST(test_acc_token_consume_null);
    RUN_TEST(test_acc_token_replenish_null);


    TEST_REPORT();
    return TEST_EXIT_CODE();
}
