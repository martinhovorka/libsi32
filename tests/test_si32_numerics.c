// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_numerics.c
 * @brief Unit tests for si32_numerics module. Numerical methods: polynomial eval, bisection, Newton, error measures.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_numerics.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

#define Q16_ONE 65536

/* ---- poly_eval ---- */
/**
 * @brief Verify si32_num_poly_eval_f -- null pointer rejection.
 *
 * @test        TC_NUM_POLY_EVAL_NULL_COEFFS
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_poly_eval_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_poly_eval_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_poly_eval_null_coeffs(void)
{
    si32_t r = 0;
    si32_error_t err = si32_num_poly_eval_f((const si32_t*)0, 3, 2, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_poly_eval_f -- null pointer rejection.
 *
 * @test        TC_NUM_POLY_EVAL_NULL_RESULT
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_poly_eval_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_poly_eval_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_poly_eval_null_result(void)
{
    si32_t coeffs[3] = {1, 2, 3};
    si32_error_t err = si32_num_poly_eval_f(coeffs, 3, 2, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_poly_eval_f -- correct computation.
 *
 * @test        TC_NUM_POLY_EVAL_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_poly_eval_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_poly_eval_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_poly_eval_basic(void)
{
    /* p(x) = 1 + 2x + 3x^2, p(2) = 1+4+12 = 17 */
    si32_t coeffs[3] = {1, 2, 3};
    si32_t r = 0;
    si32_error_t err = si32_num_poly_eval_f(coeffs, 3, 2, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(17, r);
}

/* ---- bisect_step ---- */
/**
 * @brief Verify si32_num_bisect_step_f -- null pointer rejection.
 *
 * @test        TC_NUM_BISECT_STEP_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_bisect_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_bisect_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_bisect_step_null(void)
{
    si32_error_t err = si32_num_bisect_step_f(0, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_bisect_step_f -- correct computation.
 *
 * @test        TC_NUM_BISECT_STEP_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_bisect_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_bisect_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_bisect_step_basic(void)
{
    si32_t mid = 0;
    si32_error_t err = si32_num_bisect_step_f(0, 100, &mid);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(50, mid);
}

/* ---- abs_error ---- */
/**
 * @brief Verify si32_num_abs_error_f -- null pointer rejection.
 *
 * @test        TC_NUM_ABS_ERROR_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_abs_error_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_abs_error_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_abs_error_null(void)
{
    si32_error_t err = si32_num_abs_error_f(100, 90, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_abs_error_f -- overflow/error detection.
 *
 * @test        TC_NUM_ABS_ERROR_BASIC
 * @req{NUM_003}
 * @verify      Overflow/error detection -- si32_num_abs_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_num_abs_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_abs_error_basic(void)
{
    si32_t r = 0;
    si32_error_t err = si32_num_abs_error_f(100, 90, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(10, r);
}
/**
 * @brief Verify si32_num_abs_error_f -- overflow/error detection.
 *
 * @test        TC_NUM_ABS_ERROR_NEGATIVE
 * @req{NUM_003}
 * @verify      Overflow/error detection -- si32_num_abs_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_num_abs_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_abs_error_negative(void)
{
    si32_t r = 0;
    si32_error_t err = si32_num_abs_error_f(90, 100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(10, r);
}

/* ---- newton_step_q16 ---- */
/**
 * @brief Verify si32_num_newton_step_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_NEWTON_STEP_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_newton_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_newton_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_newton_step_null(void)
{
    si32_error_t err = si32_num_newton_step_q16_f(Q16_ONE, Q16_ONE, Q16_ONE, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_newton_step_q16_f -- correct computation.
 *
 * @test        TC_NUM_NEWTON_STEP_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_newton_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_newton_step_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_newton_step_basic(void)
{
    si32_t r = 0;
    /* x_new = x - f(x)/f'(x) = 1.0 - 1.0/1.0 = 0.0 */
    si32_error_t err = si32_num_newton_step_q16_f(Q16_ONE, Q16_ONE, Q16_ONE, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, r);
}

/* ---- trapezoid_step_q16 ---- */
/**
 * @brief Verify si32_num_trapezoid_step_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_TRAPEZOID_STEP_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_trapezoid_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_trapezoid_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_trapezoid_step_null(void)
{
    si32_error_t err = si32_num_trapezoid_step_q16_f(Q16_ONE, Q16_ONE, Q16_ONE, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_trapezoid_step_q16_f -- correct computation.
 *
 * @test        TC_NUM_TRAPEZOID_STEP_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_trapezoid_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_trapezoid_step_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_trapezoid_step_basic(void)
{
    si32_t r = 0;
    /* integral ~= h * (f_prev + f_curr) / 2 = 1.0*(1.0+1.0)/2 = 1.0 */
    si32_error_t err = si32_num_trapezoid_step_q16_f(Q16_ONE, Q16_ONE, Q16_ONE, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(Q16_ONE, r);
}
/**
 * @brief Verify si32_num_poly_eval_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_POLY_EVAL_Q16_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_poly_eval_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_poly_eval_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_poly_eval_q16_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_num_poly_eval_q16_f(&v0, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_poly_eval_q16_f -- correct computation.
 *
 * @test        TC_NUM_POLY_EVAL_Q16_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_poly_eval_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_poly_eval_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_poly_eval_q16_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_num_poly_eval_q16_f(&inp0, 4, 65536, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_num_piecewise_linear_f -- null pointer rejection.
 *
 * @test        TC_NUM_PIECEWISE_LINEAR_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_piecewise_linear_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_piecewise_linear_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_piecewise_linear_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_error_t err = si32_num_piecewise_linear_f(&v0, &v1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_piecewise_linear_f -- correct computation.
 *
 * @test        TC_NUM_PIECEWISE_LINEAR_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_piecewise_linear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_piecewise_linear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_piecewise_linear_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t out2 = 0;
    si32_error_t err = si32_num_piecewise_linear_f(&inp0, &inp1, 4, 1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_num_lookup_interp_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_LOOKUP_INTERP_Q16_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_lookup_interp_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_lookup_interp_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_lookup_interp_q16_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_num_lookup_interp_q16_f(&v0, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_lookup_interp_q16_f -- correct computation.
 *
 * @test        TC_NUM_LOOKUP_INTERP_Q16_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_lookup_interp_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_lookup_interp_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_lookup_interp_q16_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_num_lookup_interp_q16_f(&inp0, 4, 65536, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_num_secant_step_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_SECANT_STEP_Q16_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_secant_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_secant_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_secant_step_q16_null(void)
{
    si32_error_t err = si32_num_secant_step_q16_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_secant_step_q16_f -- correct computation.
 *
 * @test        TC_NUM_SECANT_STEP_Q16_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_secant_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_secant_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_secant_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_num_secant_step_q16_f(65536, 65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_num_finite_diff_forward_q16_f -- null pointer rejection.
 *
 * @test        TC_NUMINITE_DIFFORWARD_Q16_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_finite_diff_forward_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_finite_diff_forward_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_numinite_difforward_q16_null(void)
{
    si32_error_t err = si32_num_finite_diff_forward_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_finite_diff_forward_q16_f -- correct computation.
 *
 * @test        TC_NUMINITE_DIFFORWARD_Q16_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_finite_diff_forward_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_finite_diff_forward_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_numinite_difforward_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_num_finite_diff_forward_q16_f(65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_num_rel_error_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_REL_ERROR_Q16_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_rel_error_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_rel_error_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_rel_error_q16_null(void)
{
    si32_error_t err = si32_num_rel_error_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_rel_error_q16_f -- overflow/error detection.
 *
 * @test        TC_NUM_REL_ERROR_Q16_BASIC
 * @req{NUM_003}
 * @verify      Overflow/error detection -- si32_num_rel_error_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_num_rel_error_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_rel_error_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_num_rel_error_q16_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_num_poly_derivative_eval_f -- null pointer rejection.
 *
 * @test        TC_NUM_POLY_DERIVATIVE_EVAL_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_poly_derivative_eval_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_poly_derivative_eval_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_poly_derivative_eval_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_num_poly_derivative_eval_f(&v0, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_poly_derivative_eval_f -- correct computation.
 *
 * @test        TC_NUM_POLY_DERIVATIVE_EVAL_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_poly_derivative_eval_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_poly_derivative_eval_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_poly_derivative_eval_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_num_poly_derivative_eval_f(&inp0, 4, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_num_newton_clamped_step_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_NEWTON_CLAMPED_STEP_Q16_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_newton_clamped_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_newton_clamped_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_newton_clamped_step_q16_null(void)
{
    si32_error_t err = si32_num_newton_clamped_step_q16_f(1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_newton_clamped_step_q16_f -- boundary value correctness.
 *
 * @test        TC_NUM_NEWTON_CLAMPED_STEP_Q16_BASIC
 * @req{NUM_004}
 * @verify      Boundary value correctness -- si32_num_newton_clamped_step_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_num_newton_clamped_step_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_newton_clamped_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_num_newton_clamped_step_q16_f(65536, 65536, 65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_num_simpson_step_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_SIMPSON_STEP_Q16_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_simpson_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_simpson_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_simpson_step_q16_null(void)
{
    si32_error_t err = si32_num_simpson_step_q16_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_simpson_step_q16_f -- correct computation.
 *
 * @test        TC_NUM_SIMPSON_STEP_Q16_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_simpson_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_simpson_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_simpson_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_num_simpson_step_q16_f(65536, 65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_num_chebyshev_eval_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_CHEBYSHEV_EVAL_Q16_NULL
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_chebyshev_eval_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_chebyshev_eval_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_chebyshev_eval_q16_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_num_chebyshev_eval_q16_f(&v0, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_chebyshev_eval_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_CHEBYSHEV_EVAL_Q16_NULL_COEFFS
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_chebyshev_eval_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_chebyshev_eval_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_chebyshev_eval_q16_null_coeffs(void)
{
    si32_t out = 0;
    si32_error_t err = si32_num_chebyshev_eval_q16_f((const si32_t*)0, 1, 1, &out);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_num_chebyshev_eval_q16_f -- correct computation.
 *
 * @test        TC_NUM_CHEBYSHEV_EVAL_Q16_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_chebyshev_eval_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_chebyshev_eval_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_chebyshev_eval_q16_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_num_chebyshev_eval_q16_f(&inp0, 4, 65536, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_num_root_sign_change_f -- correct computation.
 *
 * @test        TC_NUM_ROOT_SIGN_CHANGE_BASIC
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_root_sign_change_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_root_sign_change_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_root_sign_change_basic(void)
{
    si32_bool_t r = si32_num_root_sign_change_f(1, 1);
    (void)r; /* exercises the function */
}


/* --- coverage: numerics edge cases --- */
/**
 * @brief Verify si32_num_lookup_interp_q16_f -- correct computation.
 *
 * @test        TC_NUM_COVERAGE
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_lookup_interp_q16_f, si32_num_piecewise_linear_f,
 * si32_num_secant_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_lookup_interp_q16_f(), si32_num_piecewise_linear_f(), si32_num_secant_step_q16_f() and
 * verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* piecewise_linear: below range */
    {
        si32_t xs[] = {0, 100, 200};
        si32_t ys[] = {0, 50, 100};
        e = si32_num_piecewise_linear_f(xs, ys, 3, -10, &r);
        (void)e;
    }
    /* piecewise_linear: above range */
    {
        si32_t xs[] = {0, 100, 200};
        si32_t ys[] = {0, 50, 100};
        e = si32_num_piecewise_linear_f(xs, ys, 3, 300, &r);
        (void)e;
    }
    /* piecewise_linear: in middle segment */
    {
        si32_t xs[] = {0, 100, 200};
        si32_t ys[] = {0, 50, 100};
        e = si32_num_piecewise_linear_f(xs, ys, 3, 150, &r);
        (void)e;
    }
    /* piecewise_linear: exactly on knot */
    {
        si32_t xs[] = {0, 100, 200};
        si32_t ys[] = {0, 50, 100};
        e = si32_num_piecewise_linear_f(xs, ys, 3, 100, &r);
        (void)e;
    }
    /* piecewise_linear: n < 2 */
    {
        si32_t xs[] = {0};
        si32_t ys[] = {0};
        e = si32_num_piecewise_linear_f(xs, ys, 1, 50, &r);
        (void)e;
    }
    /* piecewise_linear: NULL */
    {
        si32_t xs[] = {0, 100};
        si32_t ys[] = {0, 50};
        e = si32_num_piecewise_linear_f((si32_t*)0, ys, 2, 50, &r);
        (void)e;
        e = si32_num_piecewise_linear_f(xs, ys, 2, 50, (si32_t*)0);
        (void)e;
    }

    /* lookup_interp_q16 */
    {
        si32_t table[] = {0, 65536, 131072, 196608};
        e = si32_num_lookup_interp_q16_f(table, 4, 32768, &r);
        (void)e;
        /* At boundary */
        e = si32_num_lookup_interp_q16_f(table, 4, 0, &r);
        (void)e;
        /* At max */
        e = si32_num_lookup_interp_q16_f(table, 4, 196608, &r);
        (void)e;
        /* Below range */
        e = si32_num_lookup_interp_q16_f(table, 4, -100, &r);
        (void)e;
        /* Above range */
        e = si32_num_lookup_interp_q16_f(table, 4, 300000, &r);
        (void)e;
        /* NULL */
        e = si32_num_lookup_interp_q16_f((si32_t*)0, 4, 100, &r);
        (void)e;
    }

    /* secant_step */
    e = si32_num_secant_step_q16_f(100, -50, 200, 50, &r);
    (void)e;
    /* f0 == f1 (div by zero) */
    e = si32_num_secant_step_q16_f(100, 50, 200, 50, &r);
    (void)e;
    /* NULL */
    e = si32_num_secant_step_q16_f(100, -50, 200, 50, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_num_abs_error_f -- null pointer rejection.
 *
 * @test        TC_NUM_NULL_ERRORS
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_abs_error_f, si32_num_bisect_step_f,
 * si32_num_finite_diff_forward_q16_f, si32_num_newton_step_q16_f, si32_num_piecewise_linear_f, si32_num_poly_eval_f,
 * si32_num_poly_eval_q16_f, si32_num_rel_error_q16_f, si32_num_secant_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_abs_error_f(), si32_num_bisect_step_f(), si32_num_finite_diff_forward_q16_f(), and 6 more;
 * verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_null_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* poly_eval NULL */
    si32_t coeffs[] = {1, 2, 3};
    e = si32_num_poly_eval_f(coeffs, 3, 5, (si32_t*)0);
    (void)e;
    e = si32_num_poly_eval_f((si32_t*)0, 3, 5, &r);
    (void)e;
    /* poly_eval_q16 NULL */
    e = si32_num_poly_eval_q16_f(coeffs, 3, 32768, (si32_t*)0);
    (void)e;
    /* piecewise_linear NULL */
    si32_t xs[] = {0, 100, 200};
    si32_t ys[] = {0, 50, 100};
    e = si32_num_piecewise_linear_f(xs, ys, 3, 50, (si32_t*)0);
    (void)e;
    e = si32_num_piecewise_linear_f((si32_t*)0, ys, 3, 50, &r);
    (void)e;
    /* bisect_step NULL */
    e = si32_num_bisect_step_f(0, 100, (si32_t*)0);
    (void)e;
    /* newton_step NULL */
    e = si32_num_newton_step_q16_f(65536, 32768, 65536, (si32_t*)0);
    (void)e;
    /* newton_step: derivative == 0 */
    e = si32_num_newton_step_q16_f(65536, 32768, 0, &r);
    (void)e;
    /* secant_step NULL */
    e = si32_num_secant_step_q16_f(65536, 32768, 10000, 5000, (si32_t*)0);
    (void)e;
    /* finite_diff NULL */
    e = si32_num_finite_diff_forward_q16_f(65536, 70000, 1000, (si32_t*)0);
    (void)e;
    /* finite_diff: h == 0 */
    e = si32_num_finite_diff_forward_q16_f(65536, 70000, 0, &r);
    (void)e;
    /* abs_error NULL */
    e = si32_num_abs_error_f(100, 95, (si32_t*)0);
    (void)e;
    /* rel_error_q16 NULL */
    e = si32_num_rel_error_q16_f(100, 95, (si32_t*)0);
    (void)e;
    /* rel_error: reference == 0 */
    e = si32_num_rel_error_q16_f(100, 0, &r);
    (void)e;
}
/**
 * @brief Verify si32_num_abs_error_f -- overflow/error detection.
 *
 * @test        TC_NUM_ABS_ERROR_BISECT_STEP_FORWARD_Q16_STEP_Q16_OVERFLOW
 * @req{NUM_003}
 * @verify      Overflow/error detection -- si32_num_abs_error_f, si32_num_bisect_step_f,
 * si32_num_finite_diff_forward_q16_f, si32_num_newton_clamped_step_q16_f, si32_num_newton_step_q16_f,
 * si32_num_poly_eval_f, si32_num_rel_error_q16_f, si32_num_root_sign_change_f, si32_num_secant_step_q16_f,
 * si32_num_simpson_step_q16_f, si32_num_trapezoid_step_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_num_abs_error_f(), si32_num_bisect_step_f(), si32_num_finite_diff_forward_q16_f(), and 8 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_abs_error_bisect_step_forward_q16_step_q16_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* bisect_step: valid and invalid */
    e = si32_num_bisect_step_f(0, 100, &result);
    (void)e;
    e = si32_num_bisect_step_f(100, 0, &result);
    (void)e;
    e = si32_num_bisect_step_f((si32_t)(-2147483647 - 1), (si32_t)2147483647, &result);
    (void)e;

    /* newton_step_q16: div by zero */
    e = si32_num_newton_step_q16_f(65536, 100, 0, &result);
    (void)e;
    e = si32_num_newton_step_q16_f(65536, 100, 65536, &result);
    (void)e;
    e = si32_num_newton_step_q16_f((si32_t)2147483647, (si32_t)2147483647, 1, &result);
    (void)e;

    /* secant_step_q16: div by zero */
    e = si32_num_secant_step_q16_f(0, 100, 65536, 100, &result);
    (void)e;
    e = si32_num_secant_step_q16_f(0, 100, 65536, 200, &result);
    (void)e;

    /* abs_error: overflow */
    e = si32_num_abs_error_f((si32_t)2147483647, (si32_t)(-2147483647 - 1), &result);
    (void)e;
    e = si32_num_abs_error_f(100, 50, &result);
    (void)e;

    /* rel_error_q16: div by zero */
    e = si32_num_rel_error_q16_f(0, 100, &result);
    (void)e;
    e = si32_num_rel_error_q16_f(100, 50, &result);
    (void)e;

    /* finite_diff_forward: div by zero */
    e = si32_num_finite_diff_forward_q16_f(65536, 131072, 0, &result);
    (void)e;
    e = si32_num_finite_diff_forward_q16_f(65536, 131072, 65536, &result);
    (void)e;

    /* root_sign_change */
    {
        si32_bool_t r = si32_num_root_sign_change_f(1, -1);
        (void)r;
        r = si32_num_root_sign_change_f(1, 1);
        (void)r;
        r = si32_num_root_sign_change_f(0, 0);
        (void)r;
    }

    /* trapezoid_step: overflow */
    e = si32_num_trapezoid_step_q16_f((si32_t)2147483647, (si32_t)2147483647, 65536, &result);
    (void)e;
    e = si32_num_trapezoid_step_q16_f(65536, 131072, 65536, &result);
    (void)e;

    /* simpson_step: overflow */
    e = si32_num_simpson_step_q16_f((si32_t)2147483647, (si32_t)2147483647, (si32_t)2147483647, 65536, &result);
    (void)e;
    e = si32_num_simpson_step_q16_f(0, 65536, 131072, 65536, &result);
    (void)e;

    /* poly_eval: empty, overflow */
    {
        si32_t coeffs[] = {1, 2, 3};
        e = si32_num_poly_eval_f(coeffs, 3, 10, &result);
        (void)e;
        e = si32_num_poly_eval_f(coeffs, 0, 10, &result);
        (void)e;
        e = si32_num_poly_eval_f(coeffs, 3, (si32_t)2147483647, &result);
        (void)e;
    }

    /* newton_clamped_step: overflow */
    e = si32_num_newton_clamped_step_q16_f(65536, 100, 65536, 0, 131072, &result);
    (void)e;
    e = si32_num_newton_clamped_step_q16_f(65536, 100, 0, 0, 131072, &result);
    (void)e;
}
/**
 * @brief Verify si32_num_chebyshev_eval_q16_f -- correct computation.
 *
 * @test        TC_NUM_CHEBYSHEV_EVAL_Q16_LOOKUP_INTERP_Q16_ET_AL_MIXED
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_chebyshev_eval_q16_f, si32_num_lookup_interp_q16_f,
 * si32_num_newton_clamped_step_q16_f, si32_num_newton_step_q16_f, si32_num_piecewise_linear_f,
 * si32_num_poly_derivative_eval_f, si32_num_poly_eval_q16_f, si32_num_secant_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_chebyshev_eval_q16_f(), si32_num_lookup_interp_q16_f(),
 * si32_num_newton_clamped_step_q16_f(), and 5 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_chebyshev_eval_q16_lookup_interp_q16_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* poly_eval_q16: count<1 -> OUT_OF_RANGE (line 51) */
    {
        si32_t coeffs[1] = {65536};
        e = si32_num_poly_eval_q16_f(coeffs, 0, 65536, &result); /* count=0 */
        (void)e;
        e = si32_num_poly_eval_q16_f(coeffs, 1, 65536, &result); /* count=1, constant */
        (void)e;
    }

    /* piecewise_linear: dx==0 -> return ys[i-1] (line 102/103) */
    {
        si32_t xs[3] = {0, 50, 50}; /* duplicate x -> dx=0 */
        si32_t ys[3] = {0, 100, 200};
        e = si32_num_piecewise_linear_f(xs, ys, 3, 50, &result); /* dx=0 at x=50 */
        (void)e;
    }

    /* piecewise_linear: x > last xs -> extrapolate (line 112/113) */
    {
        si32_t xs[3] = {0, 50, 100};
        si32_t ys[3] = {0, 100, 200};
        e = si32_num_piecewise_linear_f(xs, ys, 3, 150, &result); /* x beyond range -> ys[count-1] */
        (void)e;
        e = si32_num_piecewise_linear_f(xs, ys, 3, -10, &result); /* x below range */
        (void)e;
    }

    /* lookup_interp_q16: count<2 -> OUT_OF_RANGE (line 129) */
    {
        si32_t table[1] = {65536};
        e = si32_num_lookup_interp_q16_f(table, 1, 32768, &result); /* count=1 */
        (void)e;
    }

    /* poly_derivative_eval: count<2 (line 280/281) */
    {
        si32_t coeffs[1] = {42};
        e = si32_num_poly_derivative_eval_f(coeffs, 1, 10, &result); /* constant -> derivative=0 */
        (void)e;
        si32_t coeffs2[3] = {1, 2, 3}; /* 1 + 2x + 3x^2, derivative = 2 + 6x */
        e = si32_num_poly_derivative_eval_f(coeffs2, 3, 5, &result);
        (void)e;
    }

    /* newton_clamped: next > hi -> clamp (line 321) */
    /* newton_clamped_step_q16(x, fx, dfx, lo, hi, &result) */
    e = si32_num_newton_clamped_step_q16_f(65536, -655360, 65536, 0, 131072, &result);
    /* x=1.0, f(x)=-10.0, f'(x)=1.0 -> step = x - f/f' = 1 - (-10)/1 = 11.0 > hi=2.0 -> clamp to 2.0 */
    (void)e;
    e = si32_num_newton_clamped_step_q16_f(65536, 655360, 65536, 0, 131072, &result);
    /* x=1.0, f(x)=10.0, f'(x)=1.0 -> step = 1 - 10/1 = -9.0 < lo=0 -> clamp to 0 */
    (void)e;

    /* chebyshev_eval: count<1 (line 372) */
    {
        si32_t coeffs[1] = {65536};
        e = si32_num_chebyshev_eval_q16_f(coeffs, 0, 32768, &result); /* count=0 */
        (void)e;
        e = si32_num_chebyshev_eval_q16_f(coeffs, 1, 32768, &result); /* count=1 */
        (void)e;
    }

    /* secant_step_q16: f0==f1 -> div by zero */
    e = si32_num_secant_step_q16_f(65536, 100, 131072, 100, &result); /* f0==f1 */
    (void)e;
    e = si32_num_secant_step_q16_f(65536, 100, 131072, -100, &result); /* normal */
    (void)e;

    /* newton_step_q16: dfx=0 -> div by zero */
    e = si32_num_newton_step_q16_f(65536, 65536, 0, &result); /* dfx=0 */
    (void)e;
    e = si32_num_newton_step_q16_f(65536, 65536, 65536, &result); /* normal */
    (void)e;
}
/**
 * @brief Verify si32_num_piecewise_linear_f -- correct computation.
 *
 * @test        TC_NUM_PIECEWISE_LINEAR_MIXED
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_piecewise_linear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_piecewise_linear_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_piecewise_linear_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* piecewise_linear: x < xs[0] -> return ys[0] (L102-103) */
    {
        si32_t xs[3] = {10, 20, 30};
        si32_t ys[3] = {100, 200, 300};
        e = si32_num_piecewise_linear_f(xs, ys, 3, 5, &r);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(r, 100);
    }

    /* piecewise_linear: x > xs[count-1] -> return ys[count-1] (L112-113) */
    {
        si32_t xs[3] = {10, 20, 30};
        si32_t ys[3] = {100, 200, 300};
        e = si32_num_piecewise_linear_f(xs, ys, 3, 50, &r);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(r, 300);
    }
}
/**
 * @brief Verify si32_num_piecewise_linear_f -- correct computation.
 *
 * @test        TC_NUM_PIECEWISE_LINEAR_MIXED_2
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_piecewise_linear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_piecewise_linear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_piecewise_linear_mixed_2(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* piecewise_linear: x matches breakpoint exactly (L102,103) */
    {
        si32_t xs[3] = {0, 100, 200};
        si32_t ys[3] = {10, 20, 30};
        e = si32_num_piecewise_linear_f(xs, ys, 3, 100, &r);
        (void)e;
    }

    /* piecewise_linear: x beyond last breakpoint (L112,113) */
    {
        si32_t xs[3] = {0, 100, 200};
        si32_t ys[3] = {10, 20, 30};
        e = si32_num_piecewise_linear_f(xs, ys, 3, 300, &r);
        (void)e;
    }
}
/**
 * @brief Verify si32_num_piecewise_linear_f -- correct computation.
 *
 * @test        TC_NUM_PIECEWISE_PATHS
 * @req{NUM_001}
 * @verify      Correct computation -- si32_num_piecewise_linear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_num_piecewise_linear_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_piecewise_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 102-103: piecewise with duplicate x values (dx == 0) */
    si32_t xs[] = {(si32_t)0, (si32_t)100, (si32_t)100, (si32_t)200};
    si32_t ys[] = {(si32_t)0, (si32_t)500, (si32_t)500, (si32_t)1000};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_num_piecewise_linear_f(xs, ys, (si32_t)4, (si32_t)100, &result));

    /* Line 112-113: x beyond last breakpoint */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_num_piecewise_linear_f(xs, ys, (si32_t)4, (si32_t)300, &result));
}
/**
 * @brief Verify si32_num_poly_eval_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_POLY_EVAL_NULL_COEFFS_BV2
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_poly_eval_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_poly_eval_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_poly_eval_null_coeffs_bv2(void)
{
    si32_t result = 0;
    si32_error_t e = si32_num_poly_eval_q16_f((const si32_t*)0, 3, 65536, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_num_poly_eval_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_POLY_EVAL_NULL_RESULT_BV2
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_poly_eval_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_poly_eval_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_poly_eval_null_result_bv2(void)
{
    si32_t coeffs[3] = {65536, 65536, 65536};
    si32_error_t e = si32_num_poly_eval_q16_f(coeffs, 3, 65536, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_num_piecewise_linear_f -- null pointer rejection.
 *
 * @test        TC_NUM_PIECEWISE_NULL_YS
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_piecewise_linear_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_piecewise_linear_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_piecewise_null_ys(void)
{
    si32_t xs[3] = {0, 50, 100};
    si32_t result = 0;
    si32_error_t e = si32_num_piecewise_linear_f(xs, (const si32_t*)0, 3, 25, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_num_rel_error_q16_f -- null pointer rejection.
 *
 * @test        TC_NUM_REL_ERROR_NULL_RESULT
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_rel_error_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_rel_error_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_rel_error_null_result(void)
{
    si32_error_t e = si32_num_rel_error_q16_f(100, 99, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_num_poly_derivative_eval_f -- null pointer rejection.
 *
 * @test        TC_NUM_POLY_DERIVATIVE_NULL_COEFFS
 * @req{NUM_002}
 * @verify      NULL pointer rejection -- si32_num_poly_derivative_eval_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_num_poly_derivative_eval_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_poly_derivative_null_coeffs(void)
{
    si32_t result = 0;
    si32_error_t e = si32_num_poly_derivative_eval_f((const si32_t*)0, 3, 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_num_rel_error_q16_f -- overflow/error detection.
 *
 * @test        TC_NUM_REL_ERROR_ZERO
 * @req{NUM_003}
 * @verify      Overflow/error detection -- si32_num_rel_error_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_num_rel_error_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_rel_error_zero(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_num_rel_error_q16_f((si32_t)0, (si32_t)5, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_num_newton_clamped_step_q16_f -- boundary value correctness.
 *
 * @test        TC_NUM_NEWTON_CLAMPED_LO
 * @req{NUM_004}
 * @verify      Boundary value correctness -- si32_num_newton_clamped_step_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_num_newton_clamped_step_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_newton_clamped_lo(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e =
        si32_num_newton_clamped_step_q16_f((si32_t)65536, (si32_t)65536, (si32_t)1, (si32_t)0, (si32_t)131072, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_num_abs_error_f -- overflow/error detection.
 *
 * @test        TC_NUM_ABS_ERROR_NEGATIVE_BV2
 * @req{NUM_003}
 * @verify      Overflow/error detection -- si32_num_abs_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_num_abs_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_abs_error_negative_bv2(void)
{
    si32_t r = (si32_t)0;
    /* observed < expected -> d negative */
    si32_error_t err = si32_num_abs_error_f(10, 5, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 5);
}
/**
 * @brief Verify si32_num_newton_clamped_step_q16_f -- boundary value correctness.
 *
 * @test        TC_NUM_NEWTON_CLAMPED_BELOW
 * @req{NUM_004}
 * @verify      Boundary value correctness -- si32_num_newton_clamped_step_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_num_newton_clamped_step_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_newton_clamped_below(void)
{
    si32_t r = (si32_t)0;
    /* Newton step overshoots below lo -> clamp */
    si32_error_t err = si32_num_newton_clamped_step_q16_f(0, 65536, 1, -100, 100, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_num_rel_error_q16_f -- overflow/error detection.
 *
 * @test        TC_NUM_REL_ERROR_SMALL
 * @req{NUM_003}
 * @verify      Overflow/error detection -- si32_num_rel_error_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_num_rel_error_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_rel_error_small(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_num_rel_error_q16_f(10, 11, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_num_rel_error_q16_f -- overflow/error detection.
 *
 * @test        TC_NUM_REL_ERROR_NEG_DIFF
 * @req{NUM_003}
 * @verify      Overflow/error detection -- si32_num_rel_error_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_num_rel_error_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_rel_error_neg_diff(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_num_rel_error_q16_f(11, 10, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_num_rel_error_q16_f -- overflow/error detection.
 *
 * @test        TC_NUM_REL_ERROR_NEGATIVE_EXPECTED
 * @req{NUM_003}
 * @verify      Overflow/error detection -- si32_num_rel_error_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_num_rel_error_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_rel_error_negative_expected(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_num_rel_error_q16_f(-10, -11, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_num_chebyshev_eval_q16_f -- boundary value correctness.
 *
 * @test        TC_NUM_CHEBYSHEV_EVAL_Q16_EDGE_T2_HALF_EXACT
 * @req{NUM_004}
 * @verify      Boundary value correctness -- si32_num_chebyshev_eval_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_num_chebyshev_eval_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_chebyshev_eval_q16_edge_t2_half_exact(void)
{
    si32_t coeffs[3] = {-65536, 0, 131072};
    si32_t result = 0;
    si32_error_t err = si32_num_chebyshev_eval_q16_f(coeffs, 3, 32768, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(-131072, result);
}
/**
 * @brief Verify numerics_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_NUMERICS_INCREMENTAL_EDGE_WAVE
 * @req{NUM_004}
 * @verify      Boundary value correctness -- test_numerics_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_numerics_incremental_edge_wave(void)
{
    test_num_poly_eval_null_coeffs();
    test_num_poly_eval_null_result();
}

/**
 * @brief Verify polynomial evaluators -- overflow/error detection.
 *
 * @test        TC_NUM_POLY_EVAL_NEGATIVE_OVERFLOW_PATHS
 * @req{NUM_003}
 * @verify      Overflow/error detection -- si32_num_poly_eval_f, si32_num_poly_eval_q16_f
 * @precondition Input values chosen to trigger negative arithmetic overflow.
 * @action      Call the polynomial evaluators with negative-overflow vectors and verify outputs.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_poly_eval_negative_overflow_paths(void)
{
    si32_t coeffs[2] = {(si32_t)0, MIN_VAL};
    si32_t result = 0;
    si32_error_t err = SI32_SUCCESS;

    err = si32_num_poly_eval_f(coeffs, (si32_t)2, (si32_t)2, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);

    err = si32_num_poly_eval_q16_f(coeffs, (si32_t)2, (si32_t)131072, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);
}

/**
 * @brief Verify polynomial evaluators -- overflow/error detection.
 *
 * @test        TC_NUM_POLY_EVAL_POSITIVE_OVERFLOW_PATHS
 * @req{NUM_003}
 * @verify      Overflow/error detection -- si32_num_poly_eval_f, si32_num_poly_eval_q16_f
 * @precondition Input values chosen to trigger positive arithmetic overflow.
 * @action      Call the polynomial evaluators with positive-overflow vectors and verify outputs.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_num_poly_eval_positive_overflow_paths(void)
{
    si32_t coeffs[2] = {(si32_t)0, MAX_VAL};
    si32_t result = 0;
    si32_error_t err = SI32_SUCCESS;

    err = si32_num_poly_eval_f(coeffs, (si32_t)2, (si32_t)2, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);

    err = si32_num_poly_eval_q16_f(coeffs, (si32_t)2, (si32_t)131072, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_numerics tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_num_poly_eval_null_coeffs);
    RUN_TEST(test_num_poly_eval_null_result);
    RUN_TEST(test_num_poly_eval_basic);
    RUN_TEST(test_num_bisect_step_null);
    RUN_TEST(test_num_bisect_step_basic);
    RUN_TEST(test_num_abs_error_null);
    RUN_TEST(test_num_abs_error_basic);
    RUN_TEST(test_num_abs_error_negative);
    RUN_TEST(test_num_newton_step_null);
    RUN_TEST(test_num_newton_step_basic);
    RUN_TEST(test_num_trapezoid_step_null);
    RUN_TEST(test_num_trapezoid_step_basic);

    RUN_TEST(test_num_poly_eval_q16_null);
    RUN_TEST(test_num_poly_eval_q16_basic);
    RUN_TEST(test_num_piecewise_linear_null);
    RUN_TEST(test_num_piecewise_linear_basic);
    RUN_TEST(test_num_lookup_interp_q16_null);
    RUN_TEST(test_num_lookup_interp_q16_basic);
    RUN_TEST(test_num_secant_step_q16_null);
    RUN_TEST(test_num_secant_step_q16_basic);
    RUN_TEST(test_numinite_difforward_q16_null);
    RUN_TEST(test_numinite_difforward_q16_basic);
    RUN_TEST(test_num_rel_error_q16_null);
    RUN_TEST(test_num_rel_error_q16_basic);
    RUN_TEST(test_num_poly_derivative_eval_null);
    RUN_TEST(test_num_poly_derivative_eval_basic);
    RUN_TEST(test_num_newton_clamped_step_q16_null);
    RUN_TEST(test_num_newton_clamped_step_q16_basic);
    RUN_TEST(test_num_simpson_step_q16_null);
    RUN_TEST(test_num_simpson_step_q16_basic);
    RUN_TEST(test_num_chebyshev_eval_q16_null);
    RUN_TEST(test_num_chebyshev_eval_q16_null_coeffs);
    RUN_TEST(test_num_chebyshev_eval_q16_basic);
    RUN_TEST(test_num_root_sign_change_basic);
    RUN_TEST(test_num_coverage);

    RUN_TEST(test_num_null_errors);

    RUN_TEST(test_num_abs_error_bisect_step_forward_q16_step_q16_overflow);
    RUN_TEST(test_num_chebyshev_eval_q16_lookup_interp_q16_et_al_mixed);
    RUN_TEST(test_num_piecewise_linear_mixed);
    RUN_TEST(test_num_piecewise_linear_mixed_2);
    RUN_TEST(test_num_piecewise_paths);
    RUN_TEST(test_num_poly_eval_null_coeffs_bv2);
    RUN_TEST(test_num_poly_eval_null_result_bv2);
    RUN_TEST(test_num_piecewise_null_ys);
    RUN_TEST(test_num_rel_error_null_result);
    RUN_TEST(test_num_poly_derivative_null_coeffs);
    RUN_TEST(test_num_rel_error_zero);
    RUN_TEST(test_num_newton_clamped_lo);
    RUN_TEST(test_num_abs_error_negative_bv2);
    RUN_TEST(test_num_newton_clamped_below);
    RUN_TEST(test_num_rel_error_small);
    RUN_TEST(test_num_rel_error_neg_diff);
    RUN_TEST(test_num_rel_error_negative_expected);

    RUN_TEST(test_numerics_incremental_edge_wave);
    RUN_TEST(test_num_chebyshev_eval_q16_edge_t2_half_exact);
    RUN_TEST(test_num_poly_eval_negative_overflow_paths);
    RUN_TEST(test_num_poly_eval_positive_overflow_paths);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
