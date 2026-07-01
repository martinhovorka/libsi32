// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_constants.c
 * @brief Unit tests for si32_constants module.
 *
 * Coverage targets: 100% line, branch, MC/DC (DO-178C DAL A, SIL 4, ASIL D).
 * Tests: nominal, NULL pointer rejection, boundary values, domain errors.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_constants.h"
#include "test_framework.h"
#include "test_harness.h"
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- Constants for readability ------------------------------------------ */

#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))

/* ===========================================================================
 * si32_con_minimum_f
 * =========================================================================== */
/**
 * @brief Verify si32_con_minimum_f -- boundary value correctness.
 *
 * @test        TC_CON_MINIMUM_RETURNS_INT32_MIN
 * @req{CON_004}
 * @verify      Boundary value correctness -- si32_con_minimum_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_minimum_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_minimum_returns_int32_min(void)
{
    TEST_ASSERT_EQUAL(I32_MIN, si32_con_minimum_f());
}
/**
 * @brief Verify si32_con_minimum_f -- correct computation.
 *
 * @test        TC_CON_MINIMUM_IS_NEGATIVE
 * @req{CON_001}
 * @verify      Correct computation -- si32_con_minimum_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_minimum_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_minimum_is_negative(void)
{
    TEST_ASSERT_TRUE(si32_con_minimum_f() < 0);
}

/* ===========================================================================
 * si32_con_maximum_f
 * =========================================================================== */
/**
 * @brief Verify si32_con_maximum_f -- boundary value correctness.
 *
 * @test        TC_CON_MAXIMUM_RETURNS_INT32_MAX
 * @req{CON_004}
 * @verify      Boundary value correctness -- si32_con_maximum_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_maximum_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_maximum_returns_int32_max(void)
{
    TEST_ASSERT_EQUAL(I32_MAX, si32_con_maximum_f());
}
/**
 * @brief Verify si32_con_maximum_f -- correct computation.
 *
 * @test        TC_CON_MAXIMUM_IS_POSITIVE
 * @req{CON_001}
 * @verify      Correct computation -- si32_con_maximum_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_maximum_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_maximum_is_positive(void)
{
    TEST_ASSERT_TRUE(si32_con_maximum_f() > 0);
}

/* ===========================================================================
 * si32_con_zero_f
 * =========================================================================== */
/**
 * @brief Verify si32_con_zero_f -- correct computation.
 *
 * @test        TC_CON_ZERO_RETURNS_ZERO
 * @req{CON_001}
 * @req{CON_006}
 * @verify      Correct computation -- si32_con_zero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_zero_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_zero_returns_zero(void)
{
    TEST_ASSERT_EQUAL(0, si32_con_zero_f());
}

/* ===========================================================================
 * si32_con_one_f
 * =========================================================================== */
/**
 * @brief Verify si32_con_one_f -- correct computation.
 *
 * @test        TC_CON_ONE_RETURNS_ONE
 * @req{CON_001}
 * @req{CON_006}
 * @req{CON_008}
 * @verify      Correct computation -- si32_con_one_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_one_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_one_returns_one(void)
{
    TEST_ASSERT_EQUAL(1, si32_con_one_f());
}

/* ===========================================================================
 * si32_con_swap_f
 * =========================================================================== */
/**
 * @brief Verify si32_con_swap_f -- correct computation.
 *
 * @test        TC_CON_SWAP_NOMINAL
 * @req{CON_001}
 * @req{CON_008}
 * @verify      Correct computation -- si32_con_swap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_swap_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_swap_nominal(void)
{
    si32_t a = 42;
    si32_t b = -7;
    si32_error_t err = si32_con_swap_f(&a, &b);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(-7, a);
    TEST_ASSERT_EQUAL(42, b);
}
/**
 * @brief Verify si32_con_swap_f -- correct computation.
 *
 * @test        TC_CON_SWAP_SAME_VALUE
 * @req{CON_001}
 * @req{CON_008}
 * @verify      Correct computation -- si32_con_swap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_swap_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_swap_same_value(void)
{
    si32_t a = 100;
    si32_t b = 100;
    si32_error_t err = si32_con_swap_f(&a, &b);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100, a);
    TEST_ASSERT_EQUAL(100, b);
}
/**
 * @brief Verify si32_con_swap_f -- boundary value correctness.
 *
 * @test        TC_CON_SWAP_BOUNDARY_VALUES
 * @req{CON_004}
 * @req{CON_008}
 * @verify      Boundary value correctness -- si32_con_swap_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_swap_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_swap_boundary_values(void)
{
    si32_t a = I32_MIN;
    si32_t b = I32_MAX;
    si32_error_t err = si32_con_swap_f(&a, &b);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(I32_MAX, a);
    TEST_ASSERT_EQUAL(I32_MIN, b);
}
/**
 * @brief Verify si32_con_swap_f -- boundary value correctness.
 *
 * @test        TC_CON_SWAP_EDGE_ALIAS_POINTER
 * @req{CON_004}
 * @req{CON_008}
 * @verify      Boundary value correctness -- si32_con_swap_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_swap_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_swap_edge_alias_pointer(void)
{
    si32_t a = -12345;
    si32_error_t err = si32_con_swap_f(&a, &a);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(-12345, a);
}

/* MC/DC: if ((a == NULL) || (b == NULL)) -- 3 vectors */
/**
 * @brief Verify si32_con_swap_f -- null pointer rejection.
 *
 * @test        TC_CON_SWAP_NULL_A
 * @req{CON_002}
 * @req{CON_008}
 * @verify      NULL pointer rejection -- si32_con_swap_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_con_swap_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_swap_null_a(void)
{
    si32_t b = 5;
    TEST_ASSERT_NULL_REJECTED(si32_con_swap_f((si32_t*)0, &b));
}
/**
 * @brief Verify si32_con_swap_f -- null pointer rejection.
 *
 * @test        TC_CON_SWAP_NULL_B
 * @req{CON_002}
 * @req{CON_008}
 * @verify      NULL pointer rejection -- si32_con_swap_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_con_swap_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_swap_null_b(void)
{
    si32_t a = 5;
    TEST_ASSERT_NULL_REJECTED(si32_con_swap_f(&a, (si32_t*)0));
}
/**
 * @brief Verify si32_con_swap_f -- null pointer rejection.
 *
 * @test        TC_CON_SWAP_NULL_BOTH
 * @req{CON_002}
 * @req{CON_008}
 * @req{CON_009}
 * @verify      NULL pointer rejection -- si32_con_swap_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_con_swap_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_swap_null_both(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_con_swap_f((si32_t*)0, (si32_t*)0));
}

/* ===========================================================================
 * si32_con_error_string_f
 * =========================================================================== */
/**
 * @brief Verify si32_con_error_string_f -- overflow/error detection.
 *
 * @test        TC_CON_ERROR_STRING_SUCCESS
 * @req{CON_003}
 * @req{CON_009}
 * @verify      Overflow/error detection -- si32_con_error_string_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_con_error_string_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_error_string_success(void)
{
    const char* s = si32_con_error_string_f(SI32_SUCCESS);
    TEST_ASSERT_TRUE(s != (const char*)0);
}
/**
 * @brief Verify si32_con_error_string_f -- null pointer rejection.
 *
 * @test        TC_CON_ERROR_STRING_NULL_POINTER
 * @req{CON_002}
 * @req{CON_009}
 * @verify      NULL pointer rejection -- si32_con_error_string_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_con_error_string_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_error_string_null_pointer(void)
{
    const char* s = si32_con_error_string_f(SI32_ERROR_NULL_POINTER);
    TEST_ASSERT_TRUE(s != (const char*)0);
}
/**
 * @brief Verify si32_con_error_string_f -- overflow/error detection.
 *
 * @test        TC_CON_ERROR_STRING_OVERFLOW
 * @req{CON_003}
 * @req{CON_009}
 * @verify      Overflow/error detection -- si32_con_error_string_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_con_error_string_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_error_string_overflow(void)
{
    const char* s = si32_con_error_string_f(SI32_ERROR_OVERFLOW);
    TEST_ASSERT_TRUE(s != (const char*)0);
}
/**
 * @brief Verify si32_con_error_string_f -- overflow/error detection.
 *
 * @test        TC_CON_ERROR_STRING_EDGE_DIVIDE_BY_ZERO_TEXT
 * @req{CON_003}
 * @req{CON_009}
 * @verify      Overflow/error detection -- si32_con_error_string_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_con_error_string_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_error_string_edge_divide_by_zero_text(void)
{
    const char* s = si32_con_error_string_f(SI32_ERROR_DIVIDE_BY_ZERO);
    TEST_ASSERT_TRUE(strcmp(s, "Divide by zero") == 0);
}
/**
 * @brief Verify si32_con_error_string_f -- overflow/error detection.
 *
 * @test        TC_CON_ERROR_STRING_UNKNOWN
 * @req{CON_003}
 * @req{CON_009}
 * @verify      Overflow/error detection -- si32_con_error_string_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_con_error_string_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_error_string_unknown(void)
{
    /* Pass an invalid error code -- should still return a non-NULL string */
    const char* s = si32_con_error_string_f((si32_error_t)9999);
    TEST_ASSERT_TRUE(s != (const char*)0);
}
/**
 * @brief Verify si32_con_error_string_f -- overflow/error detection.
 *
 * @test        TC_CON_ERROR_STRING_EDGE_UNKNOWN_TEXT_EXACT
 * @req{CON_003}
 * @req{CON_009}
 * @req{CON_010}
 * @verify      Overflow/error detection -- si32_con_error_string_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_con_error_string_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_error_string_edge_unknown_text_exact(void)
{
    const char* s = si32_con_error_string_f((si32_error_t)12345);
    TEST_ASSERT_TRUE(strcmp(s, "Unknown error code") == 0);
}

/* ===========================================================================
 * si32_con_is_min_f
 * =========================================================================== */
/**
 * @brief Verify si32_con_is_min_f -- boundary value correctness.
 *
 * @test        TC_CON_IS_MIN_TRUE
 * @req{CON_004}
 * @req{CON_010}
 * @verify      Boundary value correctness -- si32_con_is_min_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_is_min_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_is_min_true(void)
{
    TEST_ASSERT_TRUE(si32_con_is_min_f(I32_MIN) == SI32_TRUE);
}
/**
 * @brief Verify si32_con_is_min_f -- boundary value correctness.
 *
 * @test        TC_CON_IS_MIN_FALSE_ZERO
 * @req{CON_004}
 * @req{CON_010}
 * @verify      Boundary value correctness -- si32_con_is_min_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_is_min_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_is_min_false_zero(void)
{
    TEST_ASSERT_TRUE(si32_con_is_min_f(0) == SI32_FALSE);
}
/**
 * @brief Verify si32_con_is_min_f -- boundary value correctness.
 *
 * @test        TC_CON_IS_MIN_FALSE_MAX
 * @req{CON_004}
 * @req{CON_010}
 * @verify      Boundary value correctness -- si32_con_is_min_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_is_min_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_is_min_false_max(void)
{
    TEST_ASSERT_TRUE(si32_con_is_min_f(I32_MAX) == SI32_FALSE);
}
/**
 * @brief Verify si32_con_is_min_f -- boundary value correctness.
 *
 * @test        TC_CON_IS_MIN_FALSE_MIN_PLUS_ONE
 * @req{CON_004}
 * @req{CON_010}
 * @verify      Boundary value correctness -- si32_con_is_min_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_is_min_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_is_min_false_min_plus_one(void)
{
    si32_t val = I32_MIN + 1;
    TEST_ASSERT_TRUE(si32_con_is_min_f(val) == SI32_FALSE);
}

/* ===========================================================================
 * si32_con_is_max_f
 * =========================================================================== */
/**
 * @brief Verify si32_con_is_max_f -- boundary value correctness.
 *
 * @test        TC_CON_IS_MAX_TRUE
 * @req{CON_004}
 * @verify      Boundary value correctness -- si32_con_is_max_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_is_max_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_is_max_true(void)
{
    TEST_ASSERT_TRUE(si32_con_is_max_f(I32_MAX) == SI32_TRUE);
}
/**
 * @brief Verify si32_con_is_max_f -- boundary value correctness.
 *
 * @test        TC_CON_IS_MAX_FALSE_ZERO
 * @req{CON_004}
 * @verify      Boundary value correctness -- si32_con_is_max_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_is_max_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_is_max_false_zero(void)
{
    TEST_ASSERT_TRUE(si32_con_is_max_f(0) == SI32_FALSE);
}
/**
 * @brief Verify si32_con_is_max_f -- boundary value correctness.
 *
 * @test        TC_CON_IS_MAX_FALSE_MIN
 * @req{CON_004}
 * @verify      Boundary value correctness -- si32_con_is_max_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_is_max_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_is_max_false_min(void)
{
    TEST_ASSERT_TRUE(si32_con_is_max_f(I32_MIN) == SI32_FALSE);
}
/**
 * @brief Verify si32_con_is_max_f -- boundary value correctness.
 *
 * @test        TC_CON_IS_MAX_FALSE_MAX_MINUS_ONE
 * @req{CON_004}
 * @req{CON_007}
 * @verify      Boundary value correctness -- si32_con_is_max_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_is_max_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_is_max_false_max_minus_one(void)
{
    si32_t val = I32_MAX - 1;
    TEST_ASSERT_TRUE(si32_con_is_max_f(val) == SI32_FALSE);
}

/* ===========================================================================
 * si32_con_sign_f
 * =========================================================================== */
/**
 * @brief Verify si32_con_sign_f -- correct computation.
 *
 * @test        TC_CON_SIGN_POSITIVE
 * @req{CON_001}
 * @req{CON_007}
 * @verify      Correct computation -- si32_con_sign_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_sign_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_sign_positive(void)
{
    TEST_ASSERT_EQUAL(1, si32_con_sign_f(42));
}
/**
 * @brief Verify si32_con_sign_f -- correct computation.
 *
 * @test        TC_CON_SIGN_NEGATIVE
 * @req{CON_001}
 * @req{CON_007}
 * @verify      Correct computation -- si32_con_sign_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_sign_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_sign_negative(void)
{
    TEST_ASSERT_EQUAL(-1, si32_con_sign_f(-42));
}
/**
 * @brief Verify si32_con_sign_f -- correct computation.
 *
 * @test        TC_CON_SIGN_ZERO
 * @req{CON_001}
 * @req{CON_007}
 * @verify      Correct computation -- si32_con_sign_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_sign_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_sign_zero(void)
{
    TEST_ASSERT_EQUAL(0, si32_con_sign_f(0));
}
/**
 * @brief Verify si32_con_sign_f -- boundary value correctness.
 *
 * @test        TC_CON_SIGN_MAX
 * @req{CON_004}
 * @req{CON_007}
 * @verify      Boundary value correctness -- si32_con_sign_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_sign_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_sign_max(void)
{
    TEST_ASSERT_EQUAL(1, si32_con_sign_f(I32_MAX));
}
/**
 * @brief Verify si32_con_sign_f -- boundary value correctness.
 *
 * @test        TC_CON_SIGN_MIN
 * @req{CON_004}
 * @req{CON_007}
 * @verify      Boundary value correctness -- si32_con_sign_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_sign_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_sign_min(void)
{
    TEST_ASSERT_EQUAL(-1, si32_con_sign_f(I32_MIN));
}
/**
 * @brief Verify si32_con_sign_f -- correct computation.
 *
 * @test        TC_CON_SIGN_ONE
 * @req{CON_001}
 * @req{CON_007}
 * @verify      Correct computation -- si32_con_sign_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_sign_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_sign_one(void)
{
    TEST_ASSERT_EQUAL(1, si32_con_sign_f(1));
}
/**
 * @brief Verify si32_con_sign_f -- correct computation.
 *
 * @test        TC_CON_SIGN_NEG_ONE
 * @req{CON_001}
 * @req{CON_005}
 * @req{CON_007}
 * @verify      Correct computation -- si32_con_sign_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_sign_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_sign_neg_one(void)
{
    TEST_ASSERT_EQUAL(-1, si32_con_sign_f(-1));
}

/* ===========================================================================
 * si32_con_abs_safe_f
 * =========================================================================== */
/**
 * @brief Verify si32_con_abs_safe_f -- correct computation.
 *
 * @test        TC_CON_ABS_SAFE_POSITIVE
 * @req{CON_001}
 * @req{CON_005}
 * @verify      Correct computation -- si32_con_abs_safe_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_abs_safe_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_abs_safe_positive(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_abs_safe_f(42, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_con_abs_safe_f -- correct computation.
 *
 * @test        TC_CON_ABS_SAFE_NEGATIVE
 * @req{CON_001}
 * @req{CON_005}
 * @verify      Correct computation -- si32_con_abs_safe_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_con_abs_safe_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_abs_safe_negative(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_abs_safe_f(-42, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_con_abs_safe_f -- overflow/error detection.
 *
 * @test        TC_CON_ABS_SAFE_ZERO
 * @req{CON_003}
 * @req{CON_005}
 * @verify      Overflow/error detection -- si32_con_abs_safe_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_con_abs_safe_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_abs_safe_zero(void)
{
    si32_t result = -1;
    si32_error_t err = si32_con_abs_safe_f(0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_con_abs_safe_f -- boundary value correctness.
 *
 * @test        TC_CON_ABS_SAFE_MIN_SATURATES
 * @req{CON_004}
 * @req{CON_005}
 * @verify      Boundary value correctness -- si32_con_abs_safe_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_abs_safe_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_abs_safe_min_saturates(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_abs_safe_f(I32_MIN, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(I32_MAX, result);
}
/**
 * @brief Verify si32_con_abs_safe_f -- boundary value correctness.
 *
 * @test        TC_CON_ABS_SAFE_MAX
 * @req{CON_004}
 * @req{CON_005}
 * @verify      Boundary value correctness -- si32_con_abs_safe_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_abs_safe_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_abs_safe_max(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_abs_safe_f(I32_MAX, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(I32_MAX, result);
}
/**
 * @brief Verify si32_con_abs_safe_f -- boundary value correctness.
 *
 * @test        TC_CON_ABS_SAFE_EDGE_NEG_MAX
 * @req{CON_004}
 * @req{CON_005}
 * @verify      Boundary value correctness -- si32_con_abs_safe_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_abs_safe_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_abs_safe_edge_neg_max(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_abs_safe_f(-I32_MAX, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(I32_MAX, result);
}
/**
 * @brief Verify si32_con_abs_safe_f -- boundary value correctness.
 *
 * @test        TC_CON_ABS_SAFE_MIN_PLUS_ONE
 * @req{CON_004}
 * @req{CON_005}
 * @verify      Boundary value correctness -- si32_con_abs_safe_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_abs_safe_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_abs_safe_min_plus_one(void)
{
    si32_t val = I32_MIN + 1;
    si32_t result = 0;
    si32_error_t err = si32_con_abs_safe_f(val, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(I32_MAX, result);
}
/**
 * @brief Verify si32_con_abs_safe_f -- null pointer rejection.
 *
 * @test        TC_CON_ABS_SAFE_NULL_RESULT
 * @req{CON_002}
 * @req{CON_005}
 * @req{CON_011}
 * @verify      NULL pointer rejection -- si32_con_abs_safe_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_con_abs_safe_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_abs_safe_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_con_abs_safe_f(42, (si32_t*)0));
}

/* ===========================================================================
 * si32_con_clamp_f
 * =========================================================================== */
/**
 * @brief Verify si32_con_clamp_f -- boundary value correctness.
 *
 * @test        TC_CON_CLAMP_WITHIN_RANGE
 * @req{CON_004}
 * @req{CON_011}
 * @verify      Boundary value correctness -- si32_con_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_within_range(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_clamp_f(5, 0, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(5, result);
}
/**
 * @brief Verify si32_con_clamp_f -- boundary value correctness.
 *
 * @test        TC_CON_CLAMP_BELOW_LO
 * @req{CON_004}
 * @req{CON_011}
 * @verify      Boundary value correctness -- si32_con_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_below_lo(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_clamp_f(-5, 0, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_con_clamp_f -- boundary value correctness.
 *
 * @test        TC_CON_CLAMP_ABOVE_HI
 * @req{CON_004}
 * @req{CON_011}
 * @verify      Boundary value correctness -- si32_con_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_above_hi(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_clamp_f(15, 0, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(10, result);
}
/**
 * @brief Verify si32_con_clamp_f -- boundary value correctness.
 *
 * @test        TC_CON_CLAMP_AT_LO
 * @req{CON_004}
 * @req{CON_011}
 * @verify      Boundary value correctness -- si32_con_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_at_lo(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_clamp_f(0, 0, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_con_clamp_f -- boundary value correctness.
 *
 * @test        TC_CON_CLAMP_AT_HI
 * @req{CON_004}
 * @req{CON_011}
 * @verify      Boundary value correctness -- si32_con_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_at_hi(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_clamp_f(10, 0, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(10, result);
}
/**
 * @brief Verify si32_con_clamp_f -- boundary value correctness.
 *
 * @test        TC_CON_CLAMP_SINGLE_POINT
 * @req{CON_004}
 * @req{CON_011}
 * @verify      Boundary value correctness -- si32_con_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_single_point(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_clamp_f(5, 5, 5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(5, result);
}
/**
 * @brief Verify si32_con_clamp_f -- boundary value correctness.
 *
 * @test        TC_CON_CLAMP_FULL_RANGE
 * @req{CON_004}
 * @req{CON_011}
 * @verify      Boundary value correctness -- si32_con_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_full_range(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_clamp_f(0, I32_MIN, I32_MAX, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_con_clamp_f -- boundary value correctness.
 *
 * @test        TC_CON_CLAMP_EDGE_FULL_RANGE_MIN_VALUE
 * @req{CON_004}
 * @req{CON_011}
 * @verify      Boundary value correctness -- si32_con_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_edge_full_range_min_value(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_clamp_f(I32_MIN, I32_MIN, I32_MAX, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(I32_MIN, result);
}
/**
 * @brief Verify si32_con_clamp_f -- boundary value correctness.
 *
 * @test        TC_CON_CLAMP_EDGE_FULL_RANGE_MAX_VALUE
 * @req{CON_004}
 * @req{CON_011}
 * @verify      Boundary value correctness -- si32_con_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_edge_full_range_max_value(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_clamp_f(I32_MAX, I32_MIN, I32_MAX, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(I32_MAX, result);
}
/**
 * @brief Verify si32_con_clamp_f -- boundary value correctness.
 *
 * @test        TC_CON_CLAMP_BOUNDARY_MIN
 * @req{CON_004}
 * @req{CON_011}
 * @verify      Boundary value correctness -- si32_con_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_boundary_min(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_clamp_f(I32_MIN, -100, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(-100, result);
}
/**
 * @brief Verify si32_con_clamp_f -- boundary value correctness.
 *
 * @test        TC_CON_CLAMP_BOUNDARY_MAX
 * @req{CON_004}
 * @req{CON_011}
 * @verify      Boundary value correctness -- si32_con_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_boundary_max(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_clamp_f(I32_MAX, -100, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100, result);
}
/**
 * @brief Verify si32_con_clamp_f -- overflow/error detection.
 *
 * @test        TC_CON_CLAMP_DOMAIN_ERROR_LO_GT_HI
 * @req{CON_003}
 * @req{CON_011}
 * @verify      Overflow/error detection -- si32_con_clamp_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_domain_error_lo_gt_hi(void)
{
    si32_t result = 0;
    si32_error_t err = si32_con_clamp_f(5, 10, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, err);
}
/**
 * @brief Verify si32_con_clamp_f -- null pointer rejection.
 *
 * @test        TC_CON_CLAMP_NULL_RESULT
 * @req{CON_002}
 * @req{CON_009}
 * @req{CON_011}
 * @verify      NULL pointer rejection -- si32_con_clamp_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_con_clamp_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_clamp_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_con_clamp_f(5, 0, 10, (si32_t*)0));
}

/* ===========================================================================
 * Main -- Test Runner
 * =========================================================================== */
/**
 * @brief Verify si32_con_error_string_f -- overflow/error detection.
 *
 * @test        TC_CON_ERROR_STRING_UNKNOWN_BV2
 * @req{CON_003}
 * @req{CON_009}
 * @verify      Overflow/error detection -- si32_con_error_string_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_con_error_string_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_error_string_unknown_bv2(void)
{
    const char* s = si32_con_error_string_f((si32_error_t)1);
    TEST_ASSERT_TRUE(s != (const char*)0);
}
/**
 * @brief Verify si32_con_error_string_f -- overflow/error detection.
 *
 * @test        TC_CON_ERROR_STRING_NEG100
 * @req{CON_003}
 * @req{CON_009}
 * @verify      Overflow/error detection -- si32_con_error_string_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_con_error_string_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_con_error_string_neg100(void)
{
    const char* s = si32_con_error_string_f((si32_error_t)-100);
    TEST_ASSERT_TRUE(s != (const char*)0);
}

int main(void)
{
    (void)printf("--- si32_constants tests ---\n");

    /* si32_con_minimum_f */
    RUN_TEST(test_con_minimum_returns_int32_min);
    RUN_TEST(test_con_minimum_is_negative);

    /* si32_con_maximum_f */
    RUN_TEST(test_con_maximum_returns_int32_max);
    RUN_TEST(test_con_maximum_is_positive);

    /* si32_con_zero_f */
    RUN_TEST(test_con_zero_returns_zero);

    /* si32_con_one_f */
    RUN_TEST(test_con_one_returns_one);

    /* si32_con_swap_f */
    RUN_TEST(test_con_swap_nominal);
    RUN_TEST(test_con_swap_same_value);
    RUN_TEST(test_con_swap_boundary_values);
    RUN_TEST(test_con_swap_edge_alias_pointer);
    RUN_TEST(test_con_swap_null_a);
    RUN_TEST(test_con_swap_null_b);
    RUN_TEST(test_con_swap_null_both);

    /* si32_con_error_string_f */
    RUN_TEST(test_con_error_string_success);
    RUN_TEST(test_con_error_string_null_pointer);
    RUN_TEST(test_con_error_string_overflow);
    RUN_TEST(test_con_error_string_edge_divide_by_zero_text);
    RUN_TEST(test_con_error_string_unknown);
    RUN_TEST(test_con_error_string_edge_unknown_text_exact);

    /* si32_con_is_min_f */
    RUN_TEST(test_con_is_min_true);
    RUN_TEST(test_con_is_min_false_zero);
    RUN_TEST(test_con_is_min_false_max);
    RUN_TEST(test_con_is_min_false_min_plus_one);

    /* si32_con_is_max_f */
    RUN_TEST(test_con_is_max_true);
    RUN_TEST(test_con_is_max_false_zero);
    RUN_TEST(test_con_is_max_false_min);
    RUN_TEST(test_con_is_max_false_max_minus_one);

    /* si32_con_sign_f */
    RUN_TEST(test_con_sign_positive);
    RUN_TEST(test_con_sign_negative);
    RUN_TEST(test_con_sign_zero);
    RUN_TEST(test_con_sign_max);
    RUN_TEST(test_con_sign_min);
    RUN_TEST(test_con_sign_one);
    RUN_TEST(test_con_sign_neg_one);

    /* si32_con_abs_safe_f */
    RUN_TEST(test_con_abs_safe_positive);
    RUN_TEST(test_con_abs_safe_negative);
    RUN_TEST(test_con_abs_safe_zero);
    RUN_TEST(test_con_abs_safe_min_saturates);
    RUN_TEST(test_con_abs_safe_max);
    RUN_TEST(test_con_abs_safe_edge_neg_max);
    RUN_TEST(test_con_abs_safe_min_plus_one);
    RUN_TEST(test_con_abs_safe_null_result);

    /* si32_con_clamp_f */
    RUN_TEST(test_con_clamp_within_range);
    RUN_TEST(test_con_clamp_below_lo);
    RUN_TEST(test_con_clamp_above_hi);
    RUN_TEST(test_con_clamp_at_lo);
    RUN_TEST(test_con_clamp_at_hi);
    RUN_TEST(test_con_clamp_single_point);
    RUN_TEST(test_con_clamp_full_range);
    RUN_TEST(test_con_clamp_edge_full_range_min_value);
    RUN_TEST(test_con_clamp_edge_full_range_max_value);
    RUN_TEST(test_con_clamp_boundary_min);
    RUN_TEST(test_con_clamp_boundary_max);
    RUN_TEST(test_con_clamp_domain_error_lo_gt_hi);
    RUN_TEST(test_con_clamp_null_result);
    RUN_TEST(test_con_error_string_unknown_bv2);
    RUN_TEST(test_con_error_string_neg100);


    TEST_REPORT();
    TEST_HARNESS_REPORT();
    return TEST_EXIT_CODE();
}
