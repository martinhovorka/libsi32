// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_integrity.c
 * @brief Unit tests for si32_integrity module. Runtime integrity: checkpoints, sequence verification, WCET, assertions.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_integrity.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>

/* ---- checkpoint_step ---- */
/**
 * @brief Verify si32_int_checkpoint_step_f -- null pointer rejection.
 *
 * @test        TC_INT_CHECKPOINT_STEP_NULL
 * @req{INT_002}
 * @verify      NULL pointer rejection -- si32_int_checkpoint_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_int_checkpoint_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_checkpoint_step_null(void)
{
    si32_error_t err = si32_int_checkpoint_step_f((si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_int_checkpoint_step_f -- correct computation.
 *
 * @test        TC_INT_CHECKPOINT_STEP_BASIC
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_checkpoint_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_checkpoint_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_checkpoint_step_basic(void)
{
    si32_t sig = 0;
    si32_error_t err = si32_int_checkpoint_step_f(&sig, 1);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(sig != 0);
}
/**
 * @brief Verify si32_int_checkpoint_step_f -- correct computation.
 *
 * @test        TC_INT_CHECKPOINT_STEP_DETERMINISTIC
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_checkpoint_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_checkpoint_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_checkpoint_step_deterministic(void)
{
    si32_t sig1 = 0;
    si32_t sig2 = 0;
    (void)si32_int_checkpoint_step_f(&sig1, 42);
    (void)si32_int_checkpoint_step_f(&sig2, 42);
    TEST_ASSERT_EQUAL(sig1, sig2);
}
/**
 * @brief Verify si32_int_checkpoint_step_f -- correct computation.
 *
 * @test        TC_INT_CHECKPOINT_STEP_SEQUENCE
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_checkpoint_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_checkpoint_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_checkpoint_step_sequence(void)
{
    si32_t sig = 0;
    si32_error_t e1 = si32_int_checkpoint_step_f(&sig, 1);
    si32_error_t e2 = si32_int_checkpoint_step_f(&sig, 2);
    si32_error_t e3 = si32_int_checkpoint_step_f(&sig, 3);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e1);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e2);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e3);
    /* XOR-based: 0^1^2^3 = 0 is valid */
    TEST_ASSERT_EQUAL(0, sig);
}

/* ---- signature_ok ---- */
/**
 * @brief Verify si32_int_checkpoint_step_f -- correct computation.
 *
 * @test        TC_INT_SIGNATURE_OK_MATCH
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_checkpoint_step_f, si32_int_signature_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_checkpoint_step_f(), si32_int_signature_ok_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_signature_ok_match(void)
{
    si32_t sig = 0;
    (void)si32_int_checkpoint_step_f(&sig, 1);
    (void)si32_int_checkpoint_step_f(&sig, 2);
    si32_t golden = sig;
    si32_bool_t ok = si32_int_signature_ok_f(&sig, golden);
    TEST_ASSERT_EQUAL(SI32_TRUE, ok);
}
/**
 * @brief Verify si32_int_checkpoint_step_f -- correct computation.
 *
 * @test        TC_INT_SIGNATURE_OK_MISMATCH
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_checkpoint_step_f, si32_int_signature_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_checkpoint_step_f(), si32_int_signature_ok_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_signature_ok_mismatch(void)
{
    si32_t sig = 0;
    (void)si32_int_checkpoint_step_f(&sig, 1);
    si32_bool_t ok = si32_int_signature_ok_f(&sig, 0x12345678);
    TEST_ASSERT_EQUAL(SI32_FALSE, ok);
}

/* ---- signature_reset ---- */
/**
 * @brief Verify si32_int_signature_reset_f -- null pointer rejection.
 *
 * @test        TC_INT_SIGNATURE_RESET_NULL
 * @req{INT_002}
 * @verify      NULL pointer rejection -- si32_int_signature_reset_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_int_signature_reset_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_signature_reset_null(void)
{
    si32_error_t err = si32_int_signature_reset_f((si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_int_signature_reset_f -- correct computation.
 *
 * @test        TC_INT_SIGNATURE_RESET_BASIC
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_signature_reset_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_signature_reset_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_signature_reset_basic(void)
{
    si32_t sig = 12345;
    si32_error_t err = si32_int_signature_reset_f(&sig);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, sig);
}

/* ---- sequence_step ---- */
/**
 * @brief Verify si32_int_sequence_step_f -- null pointer rejection.
 *
 * @test        TC_INT_SEQUENCE_STEP_NULL
 * @req{INT_002}
 * @verify      NULL pointer rejection -- si32_int_sequence_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_int_sequence_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_sequence_step_null(void)
{
    si32_error_t err = si32_int_sequence_step_f((si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_int_sequence_step_f -- correct computation.
 *
 * @test        TC_INT_SEQUENCE_STEP_CORRECT
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_sequence_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_sequence_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_sequence_step_correct(void)
{
    si32_t expected = 1;
    si32_error_t err = si32_int_sequence_step_f(&expected, 1);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* expected should advance */
    TEST_ASSERT_EQUAL(2, expected);
}
/**
 * @brief Verify si32_int_sequence_step_f -- correct computation.
 *
 * @test        TC_INT_SEQUENCE_STEP_WRONG
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_sequence_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_sequence_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_sequence_step_wrong(void)
{
    si32_t expected = 1;
    si32_error_t err = si32_int_sequence_step_f(&expected, 5);
    /* Wrong sequence: error */
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}

/* ---- wcet_consume ---- */
/**
 * @brief Verify si32_int_wcet_consume_f -- null pointer rejection.
 *
 * @test        TC_INT_WCET_CONSUME_NULL_BUDGET
 * @req{INT_002}
 * @verify      NULL pointer rejection -- si32_int_wcet_consume_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_int_wcet_consume_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_wcet_consume_null_budget(void)
{
    si32_bool_t overrun = SI32_FALSE;
    si32_error_t err = si32_int_wcet_consume_f((si32_t*)0, 10, &overrun);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_int_wcet_consume_f -- null pointer rejection.
 *
 * @test        TC_INT_WCET_CONSUME_NULL_OVERRUN
 * @req{INT_002}
 * @verify      NULL pointer rejection -- si32_int_wcet_consume_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_int_wcet_consume_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_wcet_consume_null_overrun(void)
{
    si32_t budget = 100;
    si32_error_t err = si32_int_wcet_consume_f(&budget, 10, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_int_wcet_consume_f -- correct computation.
 *
 * @test        TC_INT_WCET_CONSUME_OK
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_wcet_consume_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_wcet_consume_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_wcet_consume_ok(void)
{
    si32_t budget = 100;
    si32_bool_t overrun = SI32_TRUE;
    si32_error_t err = si32_int_wcet_consume_f(&budget, 30, &overrun);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(70, budget);
    TEST_ASSERT_EQUAL(SI32_FALSE, overrun);
}
/**
 * @brief Verify si32_int_wcet_consume_f -- correct computation.
 *
 * @test        TC_INT_WCET_CONSUME_OVERRUN
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_wcet_consume_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_wcet_consume_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_wcet_consume_overrun(void)
{
    si32_t budget = 10;
    si32_bool_t overrun = SI32_FALSE;
    si32_error_t err = si32_int_wcet_consume_f(&budget, 30, &overrun);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, overrun);
}

/* ---- wcet_replenish ---- */
/**
 * @brief Verify si32_int_wcet_replenish_f -- null pointer rejection.
 *
 * @test        TC_INT_WCET_REPLENISH_NULL
 * @req{INT_002}
 * @verify      NULL pointer rejection -- si32_int_wcet_replenish_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_int_wcet_replenish_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_wcet_replenish_null(void)
{
    si32_error_t err = si32_int_wcet_replenish_f((si32_t*)0, 100);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_int_wcet_replenish_f -- correct computation.
 *
 * @test        TC_INT_WCET_REPLENISH_BASIC
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_wcet_replenish_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_wcet_replenish_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_wcet_replenish_basic(void)
{
    si32_t budget = 30;
    si32_error_t err = si32_int_wcet_replenish_f(&budget, 100);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100, budget);
}

/* ---- assert_f ---- */
/**
 * @brief Verify si32_int_assert_f -- correct computation.
 *
 * @test        TC_INT_ASSERT_TRUE
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_assert_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_assert_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_assert_true(void)
{
    si32_error_t err = si32_int_assert_f(SI32_TRUE, 1);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
}
/**
 * @brief Verify si32_int_assert_f -- correct computation.
 *
 * @test        TC_INT_ASSERT_FALSE
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_assert_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_assert_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_assert_false(void)
{
    si32_error_t err = si32_int_assert_f(SI32_FALSE, 1);
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}

/* ---- unreachable ---- */
/**
 * @brief Verify si32_int_unreachable_f -- correct computation.
 *
 * @test        TC_INT_UNREACHABLE
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_unreachable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_unreachable_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_unreachable(void)
{
    si32_error_t err = si32_int_unreachable_f();
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}

/* ---- golden_compute ---- */
/**
 * @brief Verify si32_int_golden_compute_f -- null pointer rejection.
 *
 * @test        TC_INT_GOLDEN_COMPUTE_NULL_IDS
 * @req{INT_002}
 * @verify      NULL pointer rejection -- si32_int_golden_compute_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_int_golden_compute_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_golden_compute_null_ids(void)
{
    si32_t golden = 0;
    si32_error_t err = si32_int_golden_compute_f((const si32_t*)0, 3, &golden);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_int_golden_compute_f -- null pointer rejection.
 *
 * @test        TC_INT_GOLDEN_COMPUTE_NULL_GOLDEN
 * @req{INT_002}
 * @verify      NULL pointer rejection -- si32_int_golden_compute_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_int_golden_compute_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_golden_compute_null_golden(void)
{
    si32_t ids[3] = {1, 2, 3};
    si32_error_t err = si32_int_golden_compute_f(ids, 3, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_int_golden_compute_f -- correct computation.
 *
 * @test        TC_INT_GOLDEN_COMPUTE_BASIC
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_golden_compute_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_golden_compute_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_golden_compute_basic(void)
{
    si32_t ids[3] = {1, 2, 3};
    si32_t golden = -1;
    si32_error_t err = si32_int_golden_compute_f(ids, 3, &golden);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* XOR-based: 1^2^3 = 0 is valid */
    TEST_ASSERT_EQUAL(0, golden);
}
/**
 * @brief Verify si32_int_golden_compute_f -- correct computation.
 *
 * @test        TC_INT_GOLDEN_COMPUTE_DETERMINISTIC
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_golden_compute_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_golden_compute_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_golden_compute_deterministic(void)
{
    si32_t ids[3] = {10, 20, 30};
    si32_t g1 = 0;
    si32_t g2 = 0;
    (void)si32_int_golden_compute_f(ids, 3, &g1);
    (void)si32_int_golden_compute_f(ids, 3, &g2);
    TEST_ASSERT_EQUAL(g1, g2);
}
/**
 * @brief Verify si32_int_checkpoint_step_f -- correct computation.
 *
 * @test        TC_INT_GOLDEN_MATCHES_CHECKPOINT
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_checkpoint_step_f, si32_int_golden_compute_f, si32_int_signature_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_checkpoint_step_f(), si32_int_golden_compute_f(), si32_int_signature_ok_f() and verify
 * outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_golden_matches_checkpoint(void)
{
    /* Golden from ids should match running signature through same checkpoints */
    si32_t ids[3] = {1, 2, 3};
    si32_t golden = 0;
    (void)si32_int_golden_compute_f(ids, 3, &golden);

    si32_t sig = 0;
    (void)si32_int_checkpoint_step_f(&sig, 1);
    (void)si32_int_checkpoint_step_f(&sig, 2);
    (void)si32_int_checkpoint_step_f(&sig, 3);

    si32_bool_t ok = si32_int_signature_ok_f(&sig, golden);
    TEST_ASSERT_EQUAL(SI32_TRUE, ok);
}
/**
 * @brief Verify si32_int_checkpoint_step_f -- null pointer rejection.
 *
 * @test        TC_INT_CHECKPOINT_NULL
 * @req{INT_002}
 * @verify      NULL pointer rejection -- si32_int_checkpoint_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_int_checkpoint_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_checkpoint_null(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_int_checkpoint_step_f((si32_t*)0, 1));
}
/**
 * @brief Verify si32_int_signature_ok_f -- correct computation.
 *
 * @test        TC_INT_SIGNATURE_OK_NULL
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_signature_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_signature_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_signature_ok_null(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_int_signature_ok_f((const si32_t*)0, 0));
}
/**
 * @brief Verify si32_int_sequence_step_f -- overflow/error detection.
 *
 * @test        TC_INT_SEQUENCE_DOMAIN
 * @req{INT_003}
 * @verify      Overflow/error detection -- si32_int_sequence_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_int_sequence_step_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_sequence_domain(void)
{
    si32_t expected = 5;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_int_sequence_step_f(&expected, 3));
}
/**
 * @brief Verify si32_int_sequence_step_f -- overflow/error detection.
 *
 * @test        TC_INT_SEQUENCE_OVERFLOW
 * @req{INT_003}
 * @verify      Overflow/error detection -- si32_int_sequence_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_int_sequence_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_sequence_overflow(void)
{
    si32_t expected = 2147483647;
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_int_sequence_step_f(&expected, 2147483647));
}
/**
 * @brief Verify si32_int_wcet_consume_f -- correct computation.
 *
 * @test        TC_INT_WCET_NEGATIVE_COST
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_wcet_consume_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_wcet_consume_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_wcet_negative_cost(void)
{
    si32_t budget = 100;
    si32_bool_t overrun = SI32_FALSE;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_int_wcet_consume_f(&budget, -5, &overrun));
    TEST_ASSERT_EQUAL(100, budget);
    TEST_ASSERT_EQUAL(SI32_FALSE, overrun);
}
/**
 * @brief Verify si32_int_wcet_replenish_f -- null pointer rejection.
 *
 * @test        TC_INT_WCET_REPLENISH_NULL2
 * @req{INT_002}
 * @verify      NULL pointer rejection -- si32_int_wcet_replenish_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_int_wcet_replenish_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_wcet_replenish_null2(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_int_wcet_replenish_f((si32_t*)0, 100));
}
/**
 * @brief Verify si32_int_wcet_replenish_f -- overflow/error detection.
 *
 * @test        TC_INT_WCET_REPLENISH_DOMAIN
 * @req{INT_003}
 * @verify      Overflow/error detection -- si32_int_wcet_replenish_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_int_wcet_replenish_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_wcet_replenish_domain(void)
{
    si32_t budget = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_int_wcet_replenish_f(&budget, 0));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_int_wcet_replenish_f(&budget, -1));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_int_wcet_replenish_f(&budget, 50));
    TEST_ASSERT_EQUAL(50, budget);
}
/**
 * @brief Verify si32_int_assert_f -- correct computation.
 *
 * @test        TC_INT_ASSERT_LEVELS
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_assert_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_assert_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_assert_levels(void)
{
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_int_assert_f(SI32_TRUE, 0));
    si32_error_t r0 = si32_int_assert_f(SI32_FALSE, 0);
    si32_error_t r1 = si32_int_assert_f(SI32_FALSE, 1);
    si32_error_t r2 = si32_int_assert_f(SI32_FALSE, 2);
    si32_error_t rd = si32_int_assert_f(SI32_FALSE, 99);
    (void)r0;
    (void)r1;
    (void)r2;
    (void)rd;
}
/**
 * @brief Verify si32_int_unreachable_f -- correct computation.
 *
 * @test        TC_INT_UNREACHABLE2
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_unreachable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_unreachable_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_unreachable2(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_int_unreachable_f());
}
/**
 * @brief Verify si32_int_checkpoint_step_f -- overflow/error detection.
 *
 * @test        TC_INTEGRITY_ZERO_CHECKPOINT
 * @req{INT_003}
 * @verify      Overflow/error detection -- si32_int_checkpoint_step_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_int_checkpoint_step_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_integrity_zero_checkpoint(void)
{
    si32_t sig = 0;
    si32_error_t e = si32_int_checkpoint_step_f(&sig, 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_int_golden_compute_f -- correct computation.
 *
 * @test        TC_INTEGRITY_GOLDEN_NEG_COUNT
 * @req{INT_001}
 * @verify      Correct computation -- si32_int_golden_compute_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_int_golden_compute_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_integrity_golden_neg_count(void)
{
    si32_t ids[] = {1, 2, 3};
    si32_t golden = (si32_t)0;
    si32_error_t e = si32_int_golden_compute_f(ids, 0, &golden);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_int_golden_compute_f -- overflow/error detection.
 *
 * @test        TC_INTEGRITY_GOLDEN_ZERO_ID
 * @req{INT_003}
 * @verify      Overflow/error detection -- si32_int_golden_compute_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_int_golden_compute_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_integrity_golden_zero_id(void)
{
    si32_t ids[] = {1, 0, 3};
    si32_t golden = (si32_t)0;
    si32_error_t e = si32_int_golden_compute_f(ids, 3, &golden);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_int_assert_f -- boundary value correctness.
 *
 * @test        TC_INT_ASSERT_EDGE_SEVERITY_MAPPING_EXACT
 * @req{INT_004}
 * @verify      Boundary value correctness -- si32_int_assert_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_int_assert_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_assert_edge_severity_mapping_exact(void)
{
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_int_assert_f(SI32_TRUE, 2));
    TEST_ASSERT_EQUAL(SI32_ERROR_NOT_FOUND, si32_int_assert_f(SI32_FALSE, 0));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_int_assert_f(SI32_FALSE, 1));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_int_assert_f(SI32_FALSE, 2));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_int_assert_f(SI32_FALSE, 3));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_int_assert_f(SI32_FALSE, 99));
}
/**
 * @brief Verify si32_int_wcet_consume_f -- boundary value correctness.
 *
 * @test        TC_INT_WCET_CONSUME_EDGE_EQUAL_BUDGET_TRIPS_EXACT
 * @req{INT_004}
 * @verify      Boundary value correctness -- si32_int_wcet_consume_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_int_wcet_consume_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_wcet_consume_edge_equal_budget_trips_exact(void)
{
    si32_t budget = 25;
    si32_bool_t overrun = SI32_FALSE;
    si32_error_t err = si32_int_wcet_consume_f(&budget, 25, &overrun);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, budget);
    TEST_ASSERT_EQUAL(SI32_TRUE, overrun);
}
/**
 * @brief Verify si32_int_sequence_step_f -- boundary value correctness.
 *
 * @test        TC_INT_SEQUENCE_STEP_EDGE_MISMATCH_KEEPS_EXPECTED
 * @req{INT_004}
 * @verify      Boundary value correctness -- si32_int_sequence_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_int_sequence_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_sequence_step_edge_mismatch_keeps_expected(void)
{
    si32_t expected = 7;
    si32_error_t err = si32_int_sequence_step_f(&expected, 6);

    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, err);
    TEST_ASSERT_EQUAL(7, expected);
}
/**
 * @brief Verify si32_int_sequence_step_f -- overflow/error detection.
 *
 * @test        TC_INT_SEQUENCE_STEP_EDGE_OVERFLOW_KEEPS_EXPECTED_MAX
 * @req{INT_003}
 * @verify      Overflow/error detection -- si32_int_sequence_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_int_sequence_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_sequence_step_edge_overflow_keeps_expected_max(void)
{
    si32_t expected = 2147483647;
    si32_error_t err = si32_int_sequence_step_f(&expected, 2147483647);

    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);
    TEST_ASSERT_EQUAL(2147483647, expected);
}
/**
 * @brief Verify si32_int_checkpoint_step_f -- boundary value correctness.
 *
 * @test        TC_INT_CHECKPOINT_STEP_EDGE_REPEATED_ID_TOGGLES_ZERO
 * @req{INT_004}
 * @verify      Boundary value correctness -- si32_int_checkpoint_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_int_checkpoint_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_checkpoint_step_edge_repeated_id_toggles_zero(void)
{
    si32_t signature = 0;
    si32_error_t err = si32_int_checkpoint_step_f(&signature, 5);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(5, signature);

    err = si32_int_checkpoint_step_f(&signature, 5);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, signature);
}
/**
 * @brief Verify si32_int_golden_compute_f -- boundary value correctness.
 *
 * @test        TC_INT_GOLDEN_COMPUTE_EDGE_NEGATIVE_ID_XOR_EXACT
 * @req{INT_004}
 * @verify      Boundary value correctness -- si32_int_golden_compute_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_int_golden_compute_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_golden_compute_edge_negative_id_xor_exact(void)
{
    si32_t ids[2] = {-1, 1};
    si32_t golden = 0;
    si32_error_t err = si32_int_golden_compute_f(ids, 2, &golden);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(-2, golden);
}
/**
 * @brief Verify si32_int_wcet_replenish_f -- boundary value correctness.
 *
 * @test        TC_INT_WCET_REPLENISH_EDGE_REPLACES_EXISTING_BUDGET
 * @req{INT_004}
 * @verify      Boundary value correctness -- si32_int_wcet_replenish_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_int_wcet_replenish_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_int_wcet_replenish_edge_replaces_existing_budget(void)
{
    si32_t budget = 7;
    si32_error_t err = si32_int_wcet_replenish_f(&budget, 123);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(123, budget);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_integrity tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_int_checkpoint_step_null);
    RUN_TEST(test_int_checkpoint_step_basic);
    RUN_TEST(test_int_checkpoint_step_deterministic);
    RUN_TEST(test_int_checkpoint_step_sequence);
    RUN_TEST(test_int_signature_ok_match);
    RUN_TEST(test_int_signature_ok_mismatch);
    RUN_TEST(test_int_signature_reset_null);
    RUN_TEST(test_int_signature_reset_basic);
    RUN_TEST(test_int_sequence_step_null);
    RUN_TEST(test_int_sequence_step_correct);
    RUN_TEST(test_int_sequence_step_wrong);
    RUN_TEST(test_int_wcet_consume_null_budget);
    RUN_TEST(test_int_wcet_consume_null_overrun);
    RUN_TEST(test_int_wcet_consume_ok);
    RUN_TEST(test_int_wcet_consume_overrun);
    RUN_TEST(test_int_wcet_replenish_null2);
    RUN_TEST(test_int_wcet_replenish_basic);
    RUN_TEST(test_int_assert_true);
    RUN_TEST(test_int_assert_false);
    RUN_TEST(test_int_unreachable2);
    RUN_TEST(test_int_golden_compute_null_ids);
    RUN_TEST(test_int_golden_compute_null_golden);
    RUN_TEST(test_int_golden_compute_basic);
    RUN_TEST(test_int_golden_compute_deterministic);
    RUN_TEST(test_int_golden_matches_checkpoint);

    RUN_TEST(test_int_checkpoint_null);
    RUN_TEST(test_int_signature_ok_null);
    RUN_TEST(test_int_sequence_domain);
    RUN_TEST(test_int_sequence_overflow);
    RUN_TEST(test_int_wcet_negative_cost);
    RUN_TEST(test_int_wcet_replenish_domain);
    RUN_TEST(test_int_assert_levels);
    RUN_TEST(test_integrity_zero_checkpoint);
    RUN_TEST(test_integrity_golden_neg_count);
    RUN_TEST(test_integrity_golden_zero_id);
    RUN_TEST(test_int_assert_edge_severity_mapping_exact);
    RUN_TEST(test_int_wcet_consume_edge_equal_budget_trips_exact);
    RUN_TEST(test_int_sequence_step_edge_mismatch_keeps_expected);
    RUN_TEST(test_int_sequence_step_edge_overflow_keeps_expected_max);
    RUN_TEST(test_int_checkpoint_step_edge_repeated_id_toggles_zero);
    RUN_TEST(test_int_golden_compute_edge_negative_id_xor_exact);
    RUN_TEST(test_int_wcet_replenish_edge_replaces_existing_budget);
    RUN_TEST(test_int_unreachable);
    RUN_TEST(test_int_wcet_replenish_null);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
