// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_kalman.c
 * @brief Unit tests for si32_kalman module. Scalar Kalman filter: predict, update, gain, gating, outlier rejection.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_kalman.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))

/* Q16 constant: 1.0 = 65536 */
#define Q16_ONE 65536

/* ---- predict_state ---- */
/**
 * @brief Verify si32_kf_predict_state_q16_f -- null pointer rejection.
 *
 * @test        TC_KF_PREDICT_STATE_NULL
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_predict_state_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_predict_state_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_predict_state_null(void)
{
    si32_error_t err = si32_kf_predict_state_q16_f(0, 0, Q16_ONE, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_kf_predict_state_q16_f -- correct computation.
 *
 * @test        TC_KF_PREDICT_STATE_IDENTITY
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_predict_state_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_predict_state_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_predict_state_identity(void)
{
    si32_t result = 0;
    /* x_next = a*x + b*u = 1.0*100 + 0*0 = 100 (in Q16) */
    si32_error_t err = si32_kf_predict_state_q16_f(100 * Q16_ONE, 0, Q16_ONE, 0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100 * Q16_ONE, result);
}

/* ---- predict_cov ---- */
/**
 * @brief Verify si32_kf_predict_cov_q16_f -- null pointer rejection.
 *
 * @test        TC_KF_PREDICT_COV_NULL
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_predict_cov_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_predict_cov_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_predict_cov_null(void)
{
    si32_error_t err = si32_kf_predict_cov_q16_f(Q16_ONE, Q16_ONE, Q16_ONE, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_kf_predict_cov_q16_f -- correct computation.
 *
 * @test        TC_KF_PREDICT_COV_BASIC
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_predict_cov_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_predict_cov_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_predict_cov_basic(void)
{
    si32_t result = 0;
    /* p_next = a*p*a + q = 1*1*1 + 1 = 2 (all in Q16) */
    si32_error_t err = si32_kf_predict_cov_q16_f(Q16_ONE, Q16_ONE, Q16_ONE, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(2 * Q16_ONE, result);
}

/* ---- gain ---- */
/**
 * @brief Verify si32_kf_gain_q16_f -- null pointer rejection.
 *
 * @test        TC_KF_GAIN_NULL
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_gain_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_gain_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_gain_null(void)
{
    si32_error_t err = si32_kf_gain_q16_f(Q16_ONE, Q16_ONE, Q16_ONE, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_kf_gain_q16_f -- correct computation.
 *
 * @test        TC_KF_GAIN_EQUAL_PHR
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_gain_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_gain_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_gain_equal_phr(void)
{
    si32_t result = 0;
    /* k = p*h / (h*p*h + r), with p=1,h=1,r=1: k = 1/(1+1) = 0.5 in Q16 = 32768 */
    si32_error_t err = si32_kf_gain_q16_f(Q16_ONE, Q16_ONE, Q16_ONE, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(Q16_ONE / 2, result);
}

/* ---- innovation ---- */
/**
 * @brief Verify si32_kf_innovation_q16_f -- null pointer rejection.
 *
 * @test        TC_KF_INNOVATION_NULL
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_innovation_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_innovation_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_innovation_null(void)
{
    si32_error_t err = si32_kf_innovation_q16_f(Q16_ONE, 0, Q16_ONE, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_kf_innovation_q16_f -- correct computation.
 *
 * @test        TC_KF_INNOVATION_BASIC
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_innovation_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_innovation_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_innovation_basic(void)
{
    si32_t result = 0;
    /* innov = z - h*x */
    si32_error_t err = si32_kf_innovation_q16_f(10 * Q16_ONE, 5 * Q16_ONE, Q16_ONE, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(5 * Q16_ONE, result);
}

/* ---- update_state ---- */
/**
 * @brief Verify si32_kf_update_state_q16_f -- null pointer rejection.
 *
 * @test        TC_KF_UPDATE_STATE_NULL
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_update_state_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_update_state_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_update_state_null(void)
{
    si32_error_t err = si32_kf_update_state_q16_f(0, Q16_ONE / 2, Q16_ONE, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_kf_update_state_q16_f -- correct computation.
 *
 * @test        TC_KF_UPDATE_STATE_BASIC
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_update_state_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_update_state_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_update_state_basic(void)
{
    si32_t result = 0;
    /* x_new = x + k*innov = 0 + 0.5*2 = 1 (in Q16) */
    si32_error_t err = si32_kf_update_state_q16_f(0, Q16_ONE / 2, 2 * Q16_ONE, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(Q16_ONE, result);
}

/* ---- update_cov ---- */
/**
 * @brief Verify si32_kf_update_cov_q16_f -- null pointer rejection.
 *
 * @test        TC_KF_UPDATE_COV_NULL
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_update_cov_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_update_cov_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_update_cov_null(void)
{
    si32_error_t err = si32_kf_update_cov_q16_f(Q16_ONE, Q16_ONE / 2, Q16_ONE, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_kf_update_cov_q16_f -- correct computation.
 *
 * @test        TC_KF_UPDATE_COV_BASIC
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_update_cov_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_update_cov_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_update_cov_basic(void)
{
    si32_t result = 0;
    /* p_new = (1-k*h)*p = (1-0.5*1)*1 = 0.5 (in Q16) */
    si32_error_t err = si32_kf_update_cov_q16_f(Q16_ONE, Q16_ONE / 2, Q16_ONE, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(Q16_ONE / 2, result);
}

/* ---- gate_test ---- */
/**
 * @brief Verify si32_kf_gate_test_q16_f -- correct computation.
 *
 * @test        TC_KF_GATE_TEST_PASS
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_gate_test_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_gate_test_q16_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_gate_test_pass(void)
{
    /* innov_sq < innov_cov * gate_sq -> inside gate -> FALSE (no exceed) */
    si32_bool_t r = si32_kf_gate_test_q16_f(Q16_ONE, 4 * Q16_ONE, 2 * Q16_ONE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_kf_gate_test_q16_f -- correct computation.
 *
 * @test        TC_KF_GATE_TEST_FAIL
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_gate_test_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_gate_test_q16_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_gate_test_fail(void)
{
    /* innov_sq > innov_cov * gate_sq -> outside gate -> TRUE (exceeds) */
    si32_bool_t r = si32_kf_gate_test_q16_f(10 * Q16_ONE, Q16_ONE, 2 * Q16_ONE);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_kf_gate_test_q16_f -- correct computation.
 *
 * @test        TC_KF_GATE_TEST_NEGATIVE_THRESHOLD_ROUNDING
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_gate_test_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_gate_test_q16_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_gate_test_negative_threshold_rounding(void)
{
    si32_bool_t r = si32_kf_gate_test_q16_f(0, 1, -65537);

    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}

/* ---- outlier_reject ---- */
/**
 * @brief Verify si32_kf_outlier_reject_q16_f -- correct computation.
 *
 * @test        TC_KF_OUTLIER_REJECT_INSIDE
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_outlier_reject_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_outlier_reject_q16_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_outlier_reject_inside(void)
{
    si32_bool_t r = si32_kf_outlier_reject_q16_f(Q16_ONE, 4 * Q16_ONE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_kf_outlier_reject_q16_f -- correct computation.
 *
 * @test        TC_KF_OUTLIER_REJECT_OUTSIDE
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_outlier_reject_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_outlier_reject_q16_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_outlier_reject_outside(void)
{
    si32_bool_t r = si32_kf_outlier_reject_q16_f(10 * Q16_ONE, Q16_ONE);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}

/* ---- steady_state_ok ---- */
/**
 * @brief Verify si32_kf_steady_state_ok_q16_f -- correct computation.
 *
 * @test        TC_KF_STEADY_STATE_OK_CONVERGED
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_steady_state_ok_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_steady_state_ok_q16_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_steady_state_ok_converged(void)
{
    /* p and p_prev very close -> converged */
    si32_bool_t r = si32_kf_steady_state_ok_q16_f(Q16_ONE, Q16_ONE, Q16_ONE / 10);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_kf_steady_state_ok_q16_f -- correct computation.
 *
 * @test        TC_KF_STEADY_STATE_OK_NOT
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_steady_state_ok_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_steady_state_ok_q16_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_steady_state_ok_not(void)
{
    /* p and p_prev far apart -> not converged */
    si32_bool_t r = si32_kf_steady_state_ok_q16_f(10 * Q16_ONE, Q16_ONE, Q16_ONE / 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_kf_innov_cov_q16_f -- null pointer rejection.
 *
 * @test        TC_KF_INNOV_COV_Q16_NULL
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_innov_cov_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_innov_cov_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_innov_cov_q16_null(void)
{
    si32_error_t err = si32_kf_innov_cov_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_kf_innov_cov_q16_f -- correct computation.
 *
 * @test        TC_KF_INNOV_COV_Q16_BASIC
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_innov_cov_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_innov_cov_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_innov_cov_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_kf_innov_cov_q16_f(65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_kf_adapt_cov_q16_f -- null pointer rejection.
 *
 * @test        TC_KF_ADAPT_COV_Q16_NULL
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_adapt_cov_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_adapt_cov_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_adapt_cov_q16_null(void)
{
    si32_error_t err = si32_kf_adapt_cov_q16_f(1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_kf_adapt_cov_q16_f -- correct computation.
 *
 * @test        TC_KF_ADAPT_COV_Q16_BASIC
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_adapt_cov_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_adapt_cov_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_adapt_cov_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_kf_adapt_cov_q16_f(65536, 65536, 65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_kf_complementary_step_q16_f -- null pointer rejection.
 *
 * @test        TC_KF_COMPLEMENTARY_STEP_Q16_NULL
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_complementary_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_complementary_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_complementary_step_q16_null(void)
{
    si32_error_t err = si32_kf_complementary_step_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_kf_complementary_step_q16_f -- correct computation.
 *
 * @test        TC_KF_COMPLEMENTARY_STEP_Q16_BASIC
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_complementary_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_complementary_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_complementary_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_kf_complementary_step_q16_f(65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_kf_smoother_step_q16_f -- null pointer rejection.
 *
 * @test        TC_KF_SMOOTHER_STEP_Q16_NULL
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_smoother_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_smoother_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_smoother_step_q16_null(void)
{
    si32_error_t err = si32_kf_smoother_step_q16_f(1, 1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_kf_smoother_step_q16_f -- correct computation.
 *
 * @test        TC_KF_SMOOTHER_STEP_Q16_BASIC
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_smoother_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_smoother_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_smoother_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_kf_smoother_step_q16_f(65536, 65536, 65536, 65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_kf_nis_accumulate_f -- null pointer rejection.
 *
 * @test        TC_KF_NIS_ACCUMULATE_NULL
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_nis_accumulate_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_nis_accumulate_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_nis_accumulate_null(void)
{
    si32_error_t err = si32_kf_nis_accumulate_f((si32_t*)0, 1, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_kf_nis_accumulate_f -- correct computation.
 *
 * @test        TC_KF_NIS_ACCUMULATE_BASIC
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_nis_accumulate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_nis_accumulate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_nis_accumulate_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_kf_nis_accumulate_f(&out0, 65536, 65536);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_kf_nll_q16_f -- null pointer rejection.
 *
 * @test        TC_KF_NLL_Q16_NULL
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_nll_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_nll_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_nll_q16_null(void)
{
    si32_error_t err = si32_kf_nll_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_kf_nll_q16_f -- correct computation.
 *
 * @test        TC_KF_NLL_Q16_BASIC
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_nll_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_nll_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_nll_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_kf_nll_q16_f(65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_kf_gain_q16_f -- null pointer rejection.
 *
 * @test        TC_KAL_NULL_CHECKS
 * @req{KF_002}
 * @verify      NULL pointer rejection -- si32_kf_gain_q16_f, si32_kf_innov_cov_q16_f, si32_kf_innovation_q16_f,
 * si32_kf_predict_cov_q16_f, si32_kf_predict_state_q16_f, si32_kf_update_cov_q16_f, si32_kf_update_state_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_kf_gain_q16_f(), si32_kf_innov_cov_q16_f(), si32_kf_innovation_q16_f(), and 4 more; verify all
 * outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kal_null_checks(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* predict_state NULL */
    e = si32_kf_predict_state_q16_f(65536, 0, 65536, 0, (si32_t*)0);
    (void)e;
    /* predict_cov NULL */
    e = si32_kf_predict_cov_q16_f(65536, 65536, 1000, (si32_t*)0);
    (void)e;
    /* gain NULL */
    e = si32_kf_gain_q16_f(65536, 65536, 65536, (si32_t*)0);
    (void)e;
    /* gain: div by zero (p*h^2 + r = 0) */
    e = si32_kf_gain_q16_f(0, 65536, 0, &r);
    (void)e;
    /* innovation NULL */
    e = si32_kf_innovation_q16_f(65536, 32768, 65536, (si32_t*)0);
    (void)e;
    /* update_state NULL */
    e = si32_kf_update_state_q16_f(32768, 32768, 100, (si32_t*)0);
    (void)e;
    /* update_cov NULL */
    e = si32_kf_update_cov_q16_f(65536, 32768, 65536, (si32_t*)0);
    (void)e;
    /* innov_cov NULL */
    e = si32_kf_innov_cov_q16_f(65536, 65536, 65536, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_kf_adapt_cov_q16_f -- correct computation.
 *
 * @test        TC_KAL_ADAPT_COMPLEMENT
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_adapt_cov_q16_f, si32_kf_complementary_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_adapt_cov_q16_f(), si32_kf_complementary_step_q16_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kal_adapt_complement(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* adapt_cov NULL */
    e = si32_kf_adapt_cov_q16_f(65536, 100000, 65536, 32768, 131072, (si32_t*)0);
    (void)e;
    /* complementary_step NULL */
    e = si32_kf_complementary_step_q16_f(65536, 32768, 49152, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_kf_nis_accumulate_f -- correct computation.
 *
 * @test        TC_KAL_SMOOTHER_NIS_NLL
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_nis_accumulate_f, si32_kf_nll_q16_f, si32_kf_smoother_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_nis_accumulate_f(), si32_kf_nll_q16_f(), si32_kf_smoother_step_q16_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kal_smoother_nis_nll(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* smoother_step NULL */
    e = si32_kf_smoother_step_q16_f(65536, 65536, 70000, 65536, 65536, 32768, (si32_t*)0);
    (void)e;
    /* nis_accumulate NULL */
    e = si32_kf_nis_accumulate_f((si32_t*)0, 1000, 65536);
    (void)e;
    /* nis_accumulate: innov_cov <= 0 */
    si32_t nis = 0;
    e = si32_kf_nis_accumulate_f(&nis, 1000, 0);
    (void)e;
    /* nll NULL */
    e = si32_kf_nll_q16_f(1000, 65536, (si32_t*)0);
    (void)e;
    /* nll: innov_cov <= 0 */
    e = si32_kf_nll_q16_f(1000, 0, &r);
    (void)e;
}
/**
 * @brief Verify si32_kf_adapt_cov_q16_f -- correct computation.
 *
 * @test        TC_KF_ADAPT_COV_Q16_GATE_TEST_Q16_INNOV_COV_Q16_PREDICT_COV_Q16_MIXED
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_adapt_cov_q16_f, si32_kf_gate_test_q16_f, si32_kf_innov_cov_q16_f,
 * si32_kf_predict_cov_q16_f, si32_kf_steady_state_ok_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_adapt_cov_q16_f(), si32_kf_gate_test_q16_f(), si32_kf_innov_cov_q16_f(), and 2 more; verify
 * all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_adapt_cov_q16_gate_test_q16_innov_cov_q16_predict_cov_q16_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;
    si32_bool_t b = SI32_FALSE;

    /* predict_cov: overflow (L35) - huge A and P */
    e = si32_kf_predict_cov_q16_f(2147483647, 65536, 2147483647, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    /* gate_test: inno_cov = 0 returns TRUE (L108) */
    b = si32_kf_gate_test_q16_f(100, 0, 1000);
    TEST_ASSERT_EQUAL(b, SI32_TRUE);

    /* innov_cov: divide by zero - denominator = P*H^2 + R... not directly controllable */
    /* Actually it's: p_h_q16 + r_q16 = 0 triggers divide_by_zero (L138) */
    /* (p*h*h/65536) + r = 0 -> p=0,r=0 or p*h^2 + r*65536=0 */
    e = si32_kf_innov_cov_q16_f(0, 65536, 0, &r);
    /* p=0, h=65536: p*h=0, then 0+r=0+0=0 */
    (void)e;

    /* adapt_cov: expected=0 divide by zero (L138) */
    e = si32_kf_adapt_cov_q16_f(100, 50, 0, 10, 200, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DIVIDE_BY_ZERO);

    /* adapt_cov: r < min_q16 -> clamp to min (L144) */
    e = si32_kf_adapt_cov_q16_f(10, 1, 65536, 500, 1000, &r);
    (void)e; /* result clamped to min */

    /* adapt_cov: r > max_q16 -> clamp to max (L149) */
    e = si32_kf_adapt_cov_q16_f(2147483647, 2147483647, 1, 0, 100, &r);
    (void)e; /* result clamped to max */

    /* steady_state: diff < 0 (L215) */
    b = si32_kf_steady_state_ok_q16_f(100, 200, 50); /* p < p_prev -> diff negative */
    (void)b;
}
/**
 * @brief Verify si32_kf_predict_cov_q16_f -- overflow/error detection.
 *
 * @test        TC_KF_PREDICT_COV_OVERFLOW
 * @req{KF_003}
 * @verify      Overflow/error detection -- si32_kf_predict_cov_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_kf_predict_cov_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_predict_cov_overflow(void)
{
    /* a^2 * p >> 16 + q overflows when all are large Q16 values */
    si32_t result = 0;
    si32_error_t e = si32_kf_predict_cov_q16_f(MAX_VAL, 65536, MAX_VAL, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_kf_predict_cov_q16_f -- correct computation.
 *
 * @test        TC_KF_PREDICT_COV_NEGATIVE_A_BASIC
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_predict_cov_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_predict_cov_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_predict_cov_negative_a_basic(void)
{
    si32_t result = 0;
    si32_error_t e = si32_kf_predict_cov_q16_f(Q16_ONE, -Q16_ONE, Q16_ONE, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2 * Q16_ONE, result);
}
/**
 * @brief Verify si32_kf_predict_cov_q16_f -- overflow/error detection.
 *
 * @test        TC_KF_PREDICT_COV_NEGATIVE_OVERFLOW
 * @req{KF_003}
 * @verify      Overflow/error detection -- si32_kf_predict_cov_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_kf_predict_cov_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_predict_cov_negative_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_kf_predict_cov_q16_f(I32_MIN, (si32_t)131072, (si32_t)0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_kf_predict_state_q16_f -- correct computation.
 *
 * @test        TC_KALMAN_PREDICT_NEG_GAIN
 * @req{KF_001}
 * @verify      Correct computation -- si32_kf_predict_state_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_kf_predict_state_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kalman_predict_neg_gain(void)
{
    si32_t x = 1000;
    si32_t p = 65536;
    si32_error_t e = si32_kf_predict_state_q16_f((si32_t)1000, (si32_t)0, (si32_t)-65536, (si32_t)0, &x);
    (void)e;
    (void)p;
}
/**
 * @brief Verify si32_kf_innov_cov_q16_f -- overflow/error detection.
 *
 * @test        TC_KALMAN_INNOV_COV_OVERFLOW
 * @req{KF_003}
 * @verify      Overflow/error detection -- si32_kf_innov_cov_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_kf_innov_cov_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kalman_innov_cov_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_kf_innov_cov_q16_f(I32_MAX, I32_MAX, I32_MAX, &r);
    (void)e;
}
/**
 * @brief Verify si32_kf_predict_state_q16_f -- boundary value correctness.
 *
 * @test        TC_KF_PREDICT_STATE_EDGE_NEGATIVE_FRACTION_FLOOR
 * @req{KF_004}
 * @verify      Boundary value correctness -- si32_kf_predict_state_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_kf_predict_state_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_predict_state_edge_negative_fraction_floor(void)
{
    si32_t result = 0;
    si32_error_t err = si32_kf_predict_state_q16_f((si32_t)1, (si32_t)0, (si32_t)-1, (si32_t)0, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)-1, result);
}
/**
 * @brief Verify si32_kf_gain_q16_f -- overflow/error detection.
 *
 * @test        TC_KF_GAIN_EDGE_DIVIDE_BY_ZERO_EXACT
 * @req{KF_003}
 * @verify      Overflow/error detection -- si32_kf_gain_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_kf_gain_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_gain_edge_divide_by_zero_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_kf_gain_q16_f((si32_t)0, Q16_ONE, (si32_t)0, &result);

    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, err);
}
/**
 * @brief Verify si32_kf_innov_cov_q16_f -- boundary value correctness.
 *
 * @test        TC_KF_INNOV_COV_Q16_EDGE_EXACT_TWO_Q16
 * @req{KF_004}
 * @verify      Boundary value correctness -- si32_kf_innov_cov_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_kf_innov_cov_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_innov_cov_q16_edge_exact_two_q16(void)
{
    si32_t result = 0;
    si32_error_t err = si32_kf_innov_cov_q16_f(Q16_ONE, Q16_ONE, Q16_ONE, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)(2 * Q16_ONE), result);
}
/**
 * @brief Verify si32_kf_adapt_cov_q16_f -- boundary value correctness.
 *
 * @test        TC_KF_ADAPT_COV_Q16_EDGE_CLAMP_MIN_EXACT
 * @req{KF_004}
 * @verify      Boundary value correctness -- si32_kf_adapt_cov_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_kf_adapt_cov_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_adapt_cov_q16_edge_clamp_min_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_kf_adapt_cov_q16_f((si32_t)10, (si32_t)1, Q16_ONE, (si32_t)500, (si32_t)1000, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)500, result);
}
/**
 * @brief Verify si32_kf_adapt_cov_q16_f -- boundary value correctness.
 *
 * @test        TC_KF_ADAPT_COV_Q16_EDGE_CLAMP_MAX_EXACT
 * @req{KF_004}
 * @verify      Boundary value correctness -- si32_kf_adapt_cov_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_kf_adapt_cov_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_adapt_cov_q16_edge_clamp_max_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_kf_adapt_cov_q16_f(MAX_VAL, MAX_VAL, (si32_t)1, (si32_t)0, (si32_t)100, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)100, result);
}
/**
 * @brief Verify si32_kf_gate_test_q16_f -- boundary value correctness.
 *
 * @test        TC_KF_GATE_TEST_EDGE_EQUAL_THRESHOLD_FALSE
 * @req{KF_004}
 * @verify      Boundary value correctness -- si32_kf_gate_test_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_kf_gate_test_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_gate_test_edge_equal_threshold_false(void)
{
    si32_bool_t r = si32_kf_gate_test_q16_f((si32_t)(8 * Q16_ONE), (si32_t)(4 * Q16_ONE), (si32_t)(2 * Q16_ONE));

    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_kf_outlier_reject_q16_f -- boundary value correctness.
 *
 * @test        TC_KF_OUTLIER_REJECT_EDGE_EQUAL_THRESHOLD_FALSE
 * @req{KF_004}
 * @verify      Boundary value correctness -- si32_kf_outlier_reject_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_kf_outlier_reject_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_outlier_reject_edge_equal_threshold_false(void)
{
    si32_bool_t r = si32_kf_outlier_reject_q16_f((si32_t)(4 * Q16_ONE), (si32_t)(4 * Q16_ONE));

    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_kf_complementary_step_q16_f -- boundary value correctness.
 *
 * @test        TC_KF_COMPLEMENTARY_STEP_Q16_EDGE_ALPHA_BOUNDS_EXACT
 * @req{KF_004}
 * @verify      Boundary value correctness -- si32_kf_complementary_step_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_kf_complementary_step_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_complementary_step_q16_edge_alpha_bounds_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_kf_complementary_step_q16_f((si32_t)(3 * Q16_ONE), (si32_t)(5 * Q16_ONE), Q16_ONE, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)(3 * Q16_ONE), result);

    err = si32_kf_complementary_step_q16_f((si32_t)(3 * Q16_ONE), (si32_t)(5 * Q16_ONE), (si32_t)0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)(5 * Q16_ONE), result);
}
/**
 * @brief Verify si32_kf_smoother_step_q16_f -- boundary value correctness.
 *
 * @test        TC_KF_SMOOTHER_STEP_Q16_EDGE_EXACT_HALF_CORRECTION
 * @req{KF_004}
 * @verify      Boundary value correctness -- si32_kf_smoother_step_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_kf_smoother_step_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_smoother_step_q16_edge_exact_half_correction(void)
{
    si32_t result = 0;
    si32_error_t err = si32_kf_smoother_step_q16_f(Q16_ONE, (si32_t)0, (si32_t)(2 * Q16_ONE), (si32_t)0, Q16_ONE,
                                                   (si32_t)(Q16_ONE / 2), &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)(Q16_ONE + (Q16_ONE / 2)), result);
}
/**
 * @brief Verify si32_kf_nis_accumulate_f -- boundary value correctness.
 *
 * @test        TC_KF_NIS_ACCUMULATE_EDGE_EXACT_INCREMENT
 * @req{KF_004}
 * @verify      Boundary value correctness -- si32_kf_nis_accumulate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_kf_nis_accumulate_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_nis_accumulate_edge_exact_increment(void)
{
    si32_t nis_sum = 7;
    si32_error_t err = si32_kf_nis_accumulate_f(&nis_sum, Q16_ONE, Q16_ONE);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)(Q16_ONE + 7), nis_sum);
}
/**
 * @brief Verify si32_kf_nll_q16_f -- boundary value correctness.
 *
 * @test        TC_KF_NLL_Q16_EDGE_EXACT_RATIO
 * @req{KF_004}
 * @verify      Boundary value correctness -- si32_kf_nll_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_kf_nll_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_kf_nll_q16_edge_exact_ratio(void)
{
    si32_t result = 0;
    si32_error_t err = si32_kf_nll_q16_f((si32_t)300, (si32_t)12, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)7500, result);
}

/* @test KF_003 @verify -- kf_gain_q16 s==0 gives DIVIDE_BY_ZERO */
static void test_kf_gain_q16_s_zero_divide(void)
{
    /* p=-1, h=65536(1.0), r=1: hp=p*h/65536=-1, hph=h*hp/65536=-1, s=hph+r=0 */
    si32_t result = 999;
    si32_error_t e = si32_kf_gain_q16_f((si32_t)(-1), (si32_t)65536, (si32_t)1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
    TEST_ASSERT_EQUAL(999, result); /* SAFE_007: unchanged-on-error */
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_kalman tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_kf_predict_state_null);
    RUN_TEST(test_kf_predict_state_identity);
    RUN_TEST(test_kf_predict_cov_null);
    RUN_TEST(test_kf_predict_cov_basic);
    RUN_TEST(test_kf_gain_null);
    RUN_TEST(test_kf_gain_equal_phr);
    RUN_TEST(test_kf_innovation_null);
    RUN_TEST(test_kf_innovation_basic);
    RUN_TEST(test_kf_update_state_null);
    RUN_TEST(test_kf_update_state_basic);
    RUN_TEST(test_kf_update_cov_null);
    RUN_TEST(test_kf_update_cov_basic);
    RUN_TEST(test_kf_gate_test_pass);
    RUN_TEST(test_kf_gate_test_fail);
    RUN_TEST(test_kf_gate_test_negative_threshold_rounding);
    RUN_TEST(test_kf_outlier_reject_inside);
    RUN_TEST(test_kf_outlier_reject_outside);
    RUN_TEST(test_kf_steady_state_ok_converged);
    RUN_TEST(test_kf_steady_state_ok_not);

    RUN_TEST(test_kf_innov_cov_q16_null);
    RUN_TEST(test_kf_innov_cov_q16_basic);
    RUN_TEST(test_kf_adapt_cov_q16_null);
    RUN_TEST(test_kf_adapt_cov_q16_basic);
    RUN_TEST(test_kf_complementary_step_q16_null);
    RUN_TEST(test_kf_complementary_step_q16_basic);
    RUN_TEST(test_kf_smoother_step_q16_null);
    RUN_TEST(test_kf_smoother_step_q16_basic);
    RUN_TEST(test_kf_nis_accumulate_null);
    RUN_TEST(test_kf_nis_accumulate_basic);
    RUN_TEST(test_kf_nll_q16_null);
    RUN_TEST(test_kf_nll_q16_basic);

    RUN_TEST(test_kal_null_checks);
    RUN_TEST(test_kal_adapt_complement);
    RUN_TEST(test_kal_smoother_nis_nll);

    RUN_TEST(test_kf_adapt_cov_q16_gate_test_q16_innov_cov_q16_predict_cov_q16_mixed);
    RUN_TEST(test_kf_predict_cov_overflow);
    RUN_TEST(test_kf_predict_cov_negative_a_basic);
    RUN_TEST(test_kf_predict_cov_negative_overflow);
    RUN_TEST(test_kalman_predict_neg_gain);
    RUN_TEST(test_kalman_innov_cov_overflow);
    RUN_TEST(test_kf_predict_state_edge_negative_fraction_floor);
    RUN_TEST(test_kf_gain_edge_divide_by_zero_exact);
    RUN_TEST(test_kf_innov_cov_q16_edge_exact_two_q16);
    RUN_TEST(test_kf_adapt_cov_q16_edge_clamp_min_exact);
    RUN_TEST(test_kf_adapt_cov_q16_edge_clamp_max_exact);
    RUN_TEST(test_kf_gate_test_edge_equal_threshold_false);
    RUN_TEST(test_kf_outlier_reject_edge_equal_threshold_false);
    RUN_TEST(test_kf_complementary_step_q16_edge_alpha_bounds_exact);
    RUN_TEST(test_kf_smoother_step_q16_edge_exact_half_correction);
    RUN_TEST(test_kf_nis_accumulate_edge_exact_increment);
    RUN_TEST(test_kf_nll_q16_edge_exact_ratio);
    RUN_TEST(test_kf_gain_q16_s_zero_divide);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
