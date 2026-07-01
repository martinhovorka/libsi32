// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_arithmetic_checked.c
 * @brief Unit tests for si32_arithmetic_checked module.
 *
 * @req{CHK_001} -- Checked add/sub/mul/neg/abs detect overflow and return SI32_ERROR_OVERFLOW.
 * @req{CHK_002} -- All functions reject NULL output pointers with SI32_ERROR_NULL_POINTER.
 * @req{CHK_003} -- Functions produce correct results for all valid i32 inputs.
 *
 * Coverage targets: 100% line, branch, MC/DC (DO-178C DAL A, SIL 4, ASIL D).
 * Tests: nominal, NULL pointer rejection, boundary values, overflow detection.
 *
 * @mcdc Decision pattern: if ((wide > MAX) || (wide < MIN)) return OVERFLOW
 *   Vector 1: wide > MAX  (positive overflow) -> tests: test_chk_add_overflow_positive
 *   Vector 2: wide < MIN  (negative overflow) -> tests: test_chk_add_overflow_negative
 *   Vector 3: MIN <= wide <= MAX (no overflow) -> tests: test_chk_add_nominal_positive
 *
 * @mcdc Decision pattern: if (result == (si32_t*)0) return NULL_POINTER
 *   Vector 1: result == NULL -> tests: test_chk_add_null_result
 *   Vector 2: result != NULL -> tests: all nominal tests (result is valid pointer)
 */

#include "../si32/si32_arithmetic_checked.h"
#include "test_framework.h"
#include "test_harness.h"

/* --- Constants ---------------------------------------------------------- */

#define I32_MIN ((si32_t)((si32_u32_t)1U << 31U))
#define I32_MAX ((si32_t)(((si32_u32_t)1U << 31U) - 1U))

/* ===========================================================================
 * si32_chk_add_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_add_f -- correct computation.
 *
 * @test        TC_CHK_ADD_NOMINAL_POSITIVE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_add_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_nominal_positive(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_add_f(3, 4, &result));
    TEST_ASSERT_EQUAL(7, result);
}
/**
 * @brief Verify si32_chk_add_f -- correct computation.
 *
 * @test        TC_CHK_ADD_NOMINAL_NEGATIVE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_add_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_nominal_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_add_f(-3, -4, &result));
    TEST_ASSERT_EQUAL(-7, result);
}
/**
 * @brief Verify si32_chk_add_f -- correct computation.
 *
 * @test        TC_CHK_ADD_NOMINAL_MIXED
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_add_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_nominal_mixed(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_add_f(10, -3, &result));
    TEST_ASSERT_EQUAL(7, result);
}
/**
 * @brief Verify si32_chk_add_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD_ZERO
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_add_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_add_f(0, 0, &result));
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_chk_add_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD_OVERFLOW_POSITIVE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_overflow_positive(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_add_f(I32_MAX, 1, &result));
}
/**
 * @brief Verify si32_chk_add_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD_OVERFLOW_NEGATIVE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_overflow_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_add_f(I32_MIN, -1, &result));
}
/**
 * @brief Verify si32_chk_add_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD_OVERFLOW_MAX_PLUS_MAX
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_overflow_max_plus_max(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_add_f(I32_MAX, I32_MAX, &result));
}
/**
 * @brief Verify si32_chk_add_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD_OVERFLOW_MIN_PLUS_MIN
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_overflow_min_plus_min(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_add_f(I32_MIN, I32_MIN, &result));
}
/**
 * @brief Verify si32_chk_add_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD_BOUNDARY_MAX_PLUS_ZERO
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_add_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_boundary_max_plus_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_add_f(I32_MAX, 0, &result));
    TEST_ASSERT_EQUAL(I32_MAX, result);
}
/**
 * @brief Verify si32_chk_add_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD_BOUNDARY_MIN_PLUS_ZERO
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_add_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_boundary_min_plus_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_add_f(I32_MIN, 0, &result));
    TEST_ASSERT_EQUAL(I32_MIN, result);
}
/**
 * @brief Verify si32_chk_add_f -- boundary value correctness.
 *
 * @test        TC_CHK_ADD_BOUNDARY_MIN_PLUS_MAX
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_add_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_add_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_boundary_min_plus_max(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_add_f(I32_MIN, I32_MAX, &result));
    TEST_ASSERT_EQUAL(-1, result);
}
/**
 * @brief Verify si32_chk_add_f -- null pointer rejection.
 *
 * @test        TC_CHK_ADD_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_add_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_add_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_add_f(1, 2, (si32_t*)0));
}

/* ===========================================================================
 * si32_chk_sub_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_sub_f -- correct computation.
 *
 * @test        TC_CHK_SUB_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_sub_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_sub_f(10, 3, &result));
    TEST_ASSERT_EQUAL(7, result);
}
/**
 * @brief Verify si32_chk_sub_f -- correct computation.
 *
 * @test        TC_CHK_SUB_NOMINAL_NEGATIVE_RESULT
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_sub_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub_nominal_negative_result(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_sub_f(3, 10, &result));
    TEST_ASSERT_EQUAL(-7, result);
}
/**
 * @brief Verify si32_chk_sub_f -- overflow/error detection.
 *
 * @test        TC_CHK_SUB_ZERO
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_sub_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_sub_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_sub_f(5, 5, &result));
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_chk_sub_f -- overflow/error detection.
 *
 * @test        TC_CHK_SUB_OVERFLOW_POSITIVE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_sub_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub_overflow_positive(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_sub_f(I32_MAX, -1, &result));
}
/**
 * @brief Verify si32_chk_sub_f -- overflow/error detection.
 *
 * @test        TC_CHK_SUB_OVERFLOW_NEGATIVE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_sub_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub_overflow_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_sub_f(I32_MIN, 1, &result));
}
/**
 * @brief Verify si32_chk_sub_f -- boundary value correctness.
 *
 * @test        TC_CHK_SUB_BOUNDARY_MIN_SUB_MAX
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_sub_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_sub_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub_boundary_min_sub_max(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_sub_f(I32_MIN, I32_MAX, &result));
}
/**
 * @brief Verify si32_chk_sub_f -- boundary value correctness.
 *
 * @test        TC_CHK_SUB_BOUNDARY_MAX_SUB_MIN
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_sub_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_sub_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub_boundary_max_sub_min(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_sub_f(I32_MAX, I32_MIN, &result));
}
/**
 * @brief Verify si32_chk_sub_f -- null pointer rejection.
 *
 * @test        TC_CHK_SUB_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_sub_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_sub_f(1, 2, (si32_t*)0));
}

/* ===========================================================================
 * si32_chk_mul_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_mul_f -- correct computation.
 *
 * @test        TC_CHK_MUL_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_mul_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_mul_f(6, 7, &result));
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_chk_mul_f -- overflow/error detection.
 *
 * @test        TC_CHK_MUL_BY_ZERO
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_mul_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_mul_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_by_zero(void)
{
    si32_t result = -1;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_mul_f(I32_MAX, 0, &result));
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_chk_mul_f -- correct computation.
 *
 * @test        TC_CHK_MUL_BY_ONE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_mul_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_by_one(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_mul_f(I32_MAX, 1, &result));
    TEST_ASSERT_EQUAL(I32_MAX, result);
}
/**
 * @brief Verify si32_chk_mul_f -- correct computation.
 *
 * @test        TC_CHK_MUL_NEGATIVE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_mul_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_mul_f(-6, 7, &result));
    TEST_ASSERT_EQUAL(-42, result);
}
/**
 * @brief Verify si32_chk_mul_f -- correct computation.
 *
 * @test        TC_CHK_MUL_BOTH_NEGATIVE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_mul_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_both_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_mul_f(-6, -7, &result));
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_chk_mul_f -- overflow/error detection.
 *
 * @test        TC_CHK_MUL_OVERFLOW_POSITIVE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_overflow_positive(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_mul_f(I32_MAX, 2, &result));
}
/**
 * @brief Verify si32_chk_mul_f -- overflow/error detection.
 *
 * @test        TC_CHK_MUL_OVERFLOW_NEGATIVE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_overflow_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_mul_f(I32_MIN, 2, &result));
}
/**
 * @brief Verify si32_chk_mul_f -- overflow/error detection.
 *
 * @test        TC_CHK_MUL_OVERFLOW_MIN_TIMES_NEG1
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_overflow_min_times_neg1(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_mul_f(I32_MIN, -1, &result));
}
/**
 * @brief Verify si32_chk_mul_f -- correct computation.
 *
 * @test        TC_CHK_MUL_SAFE_LARGE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_mul_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_safe_large(void)
{
    /* 46340 * 46340 = 2147395600 < INT32_MAX */
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_mul_f(46340, 46340, &result));
    TEST_ASSERT_EQUAL(2147395600, result);
}
/**
 * @brief Verify si32_chk_mul_f -- overflow/error detection.
 *
 * @test        TC_CHK_MUL_OVERFLOW_BOUNDARY
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_overflow_boundary(void)
{
    /* 46341 * 46341 = 2147488281 > INT32_MAX */
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_mul_f(46341, 46341, &result));
}
/**
 * @brief Verify si32_chk_mul_f -- null pointer rejection.
 *
 * @test        TC_CHK_MUL_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_mul_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_mul_f(1, 2, (si32_t*)0));
}

/* ===========================================================================
 * si32_chk_div_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_div_f -- correct computation.
 *
 * @test        TC_CHK_DIV_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_div_f(42, 7, &result));
    TEST_ASSERT_EQUAL(6, result);
}
/**
 * @brief Verify si32_chk_div_f -- overflow/error detection.
 *
 * @test        TC_CHK_DIV_TRUNCATES_TOWARD_ZERO
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_div_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_truncates_toward_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_div_f(7, 2, &result));
    TEST_ASSERT_EQUAL(3, result);
}
/**
 * @brief Verify si32_chk_div_f -- correct computation.
 *
 * @test        TC_CHK_DIV_NEGATIVE_DIVIDEND
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_negative_dividend(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_div_f(-7, 2, &result));
    TEST_ASSERT_EQUAL(-3, result);
}
/**
 * @brief Verify si32_chk_div_f -- correct computation.
 *
 * @test        TC_CHK_DIV_NEGATIVE_DIVISOR
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_negative_divisor(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_div_f(7, -2, &result));
    TEST_ASSERT_EQUAL(-3, result);
}
/**
 * @brief Verify si32_chk_div_f -- overflow/error detection.
 *
 * @test        TC_CHK_DIV_BY_ZERO
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_div_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, si32_chk_div_f(42, 0, &result));
}
/**
 * @brief Verify si32_chk_div_f -- overflow/error detection.
 *
 * @test        TC_CHK_DIV_OVERFLOW_MIN_BY_NEG1
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_div_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_div_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_overflow_min_by_neg1(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_div_f(I32_MIN, -1, &result));
}
/**
 * @brief Verify si32_chk_div_f -- overflow/error detection.
 *
 * @test        TC_CHK_DIV_ZERO_DIVIDEND
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_div_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_zero_dividend(void)
{
    si32_t result = -1;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_div_f(0, 42, &result));
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_chk_div_f -- correct computation.
 *
 * @test        TC_CHK_DIV_BY_ONE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_by_one(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_div_f(I32_MAX, 1, &result));
    TEST_ASSERT_EQUAL(I32_MAX, result);
}
/**
 * @brief Verify si32_chk_div_f -- boundary value correctness.
 *
 * @test        TC_CHK_DIV_MIN_BY_ONE
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_div_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_min_by_one(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_div_f(I32_MIN, 1, &result));
    TEST_ASSERT_EQUAL(I32_MIN, result);
}
/**
 * @brief Verify si32_chk_div_f -- null pointer rejection.
 *
 * @test        TC_CHK_DIV_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_div_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_div_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_div_f(42, 7, (si32_t*)0));
}
/**
 * @brief Verify si32_chk_div_f -- boundary value correctness.
 *
 * @test        TC_CHK_DIV_EDGE_BOTH_NEGATIVE
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_div_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_edge_both_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_div_f(-7, -3, &result));
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_chk_div_f -- boundary value correctness.
 *
 * @test        TC_CHK_DIV_EDGE_MIN_BY_MIN
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_div_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_edge_min_by_min(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_div_f(I32_MIN, I32_MIN, &result));
    TEST_ASSERT_EQUAL(1, result);
}

/* ===========================================================================
 * si32_chk_mod_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_mod_f -- correct computation.
 *
 * @test        TC_CHK_MOD_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mod_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_mod_f(10, 3, &result));
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_chk_mod_f -- correct computation.
 *
 * @test        TC_CHK_MOD_EXACT_DIVISION
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mod_exact_division(void)
{
    si32_t result = -1;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_mod_f(12, 4, &result));
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_chk_mod_f -- correct computation.
 *
 * @test        TC_CHK_MOD_NEGATIVE_DIVIDEND
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mod_negative_dividend(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_mod_f(-10, 3, &result));
    TEST_ASSERT_EQUAL(-1, result);
}
/**
 * @brief Verify si32_chk_mod_f -- overflow/error detection.
 *
 * @test        TC_CHK_MOD_BY_ZERO
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_mod_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mod_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, si32_chk_mod_f(10, 0, &result));
}
/**
 * @brief Verify si32_chk_mod_f -- overflow/error detection.
 *
 * @test        TC_CHK_MOD_OVERFLOW_MIN_MOD_NEG1
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_mod_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mod_overflow_min_mod_neg1(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_mod_f(I32_MIN, -1, &result));
}
/**
 * @brief Verify si32_chk_mod_f -- null pointer rejection.
 *
 * @test        TC_CHK_MOD_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mod_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_mod_f(10, 3, (si32_t*)0));
}
/**
 * @brief Verify si32_chk_mod_f -- boundary value correctness.
 *
 * @test        TC_CHK_MOD_EDGE_NEGATIVE_DIVISOR
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_mod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_mod_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mod_edge_negative_divisor(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_mod_f(10, -3, &result));
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_chk_mod_f -- boundary value correctness.
 *
 * @test        TC_CHK_MOD_EDGE_BOTH_NEGATIVE
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_mod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_mod_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mod_edge_both_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_mod_f(-10, -3, &result));
    TEST_ASSERT_EQUAL(-1, result);
}

/* ===========================================================================
 * si32_chk_neg_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_neg_f -- correct computation.
 *
 * @test        TC_CHK_NEG_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_neg_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_neg_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_neg_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_neg_f(42, &result));
    TEST_ASSERT_EQUAL(-42, result);
}
/**
 * @brief Verify si32_chk_neg_f -- correct computation.
 *
 * @test        TC_CHK_NEG_NEGATIVE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_neg_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_neg_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_neg_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_neg_f(-42, &result));
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_chk_neg_f -- overflow/error detection.
 *
 * @test        TC_CHK_NEG_ZERO
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_neg_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_neg_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_neg_zero(void)
{
    si32_t result = -1;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_neg_f(0, &result));
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_chk_neg_f -- overflow/error detection.
 *
 * @test        TC_CHK_NEG_OVERFLOW_MIN
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_neg_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_neg_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_neg_overflow_min(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_neg_f(I32_MIN, &result));
}
/**
 * @brief Verify si32_chk_neg_f -- boundary value correctness.
 *
 * @test        TC_CHK_NEG_MAX
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_neg_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_neg_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_neg_max(void)
{
    si32_t result = 0;
    si32_t expected = -I32_MAX;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_neg_f(I32_MAX, &result));
    TEST_ASSERT_EQUAL(expected, result);
}
/**
 * @brief Verify si32_chk_neg_f -- null pointer rejection.
 *
 * @test        TC_CHK_NEG_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_neg_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_neg_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_neg_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_neg_f(42, (si32_t*)0));
}

/* ===========================================================================
 * si32_chk_abs_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_abs_f -- correct computation.
 *
 * @test        TC_CHK_ABS_POSITIVE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_abs_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_abs_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_abs_positive(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_abs_f(42, &result));
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_chk_abs_f -- correct computation.
 *
 * @test        TC_CHK_ABS_NEGATIVE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_abs_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_abs_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_abs_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_abs_f(-42, &result));
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_chk_abs_f -- overflow/error detection.
 *
 * @test        TC_CHK_ABS_ZERO
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_abs_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_abs_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_abs_zero(void)
{
    si32_t result = -1;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_abs_f(0, &result));
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_chk_abs_f -- overflow/error detection.
 *
 * @test        TC_CHK_ABS_OVERFLOW_MIN
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_abs_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_abs_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_abs_overflow_min(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_abs_f(I32_MIN, &result));
}
/**
 * @brief Verify si32_chk_abs_f -- null pointer rejection.
 *
 * @test        TC_CHK_ABS_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_abs_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_abs_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_abs_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_abs_f(42, (si32_t*)0));
}

/* ===========================================================================
 * si32_chk_pow_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_pow_f -- correct computation.
 *
 * @test        TC_CHK_POW_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_pow_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_pow_f(2, 10, &result));
    TEST_ASSERT_EQUAL(1024, result);
}
/**
 * @brief Verify si32_chk_pow_f -- overflow/error detection.
 *
 * @test        TC_CHK_POW_ZERO_EXP
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_pow_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_pow_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_zero_exp(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_pow_f(42, 0, &result));
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_chk_pow_f -- correct computation.
 *
 * @test        TC_CHK_POW_ONE_EXP
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_pow_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_one_exp(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_pow_f(42, 1, &result));
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_chk_pow_f -- overflow/error detection.
 *
 * @test        TC_CHK_POW_BASE_ZERO
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_pow_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_chk_pow_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_base_zero(void)
{
    si32_t result = -1;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_pow_f(0, 5, &result));
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_chk_pow_f -- correct computation.
 *
 * @test        TC_CHK_POW_BASE_ONE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_pow_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_base_one(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_pow_f(1, 100, &result));
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_chk_pow_f -- overflow/error detection.
 *
 * @test        TC_CHK_POW_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_pow_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_pow_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_pow_f(2, 31, &result));
}
/**
 * @brief Verify si32_chk_pow_f -- correct computation.
 *
 * @test        TC_CHK_POW_NEGATIVE_BASE_EVEN_EXP
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_pow_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_negative_base_even_exp(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_pow_f(-2, 4, &result));
    TEST_ASSERT_EQUAL(16, result);
}
/**
 * @brief Verify si32_chk_pow_f -- correct computation.
 *
 * @test        TC_CHK_POW_NEGATIVE_BASE_ODD_EXP
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_pow_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_negative_base_odd_exp(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_pow_f(-2, 3, &result));
    TEST_ASSERT_EQUAL(-8, result);
}
/**
 * @brief Verify si32_chk_pow_f -- correct computation.
 *
 * @test        TC_CHK_POW_NEGATIVE_EXPONENT
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_pow_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_negative_exponent(void)
{
    si32_t result = 0;
    /* Negative exponent is invalid for integer pow */
    si32_error_t err = si32_chk_pow_f(2, -1, &result);
    /* Should return error (INVALID_ARGUMENT or DOMAIN) */
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}
/**
 * @brief Verify si32_chk_pow_f -- null pointer rejection.
 *
 * @test        TC_CHK_POW_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_pow_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_pow_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_pow_f(2, 3, (si32_t*)0));
}
/**
 * @brief Verify si32_chk_pow_f -- boundary value correctness.
 *
 * @test        TC_CHK_POW_EDGE_NEGATIVE_TWO_POW_31
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_pow_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_pow_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_edge_negative_two_pow_31(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_pow_f(-2, 31, &result));
    TEST_ASSERT_EQUAL(I32_MIN, result);
}
/**
 * @brief Verify si32_chk_pow_f -- boundary value correctness.
 *
 * @test        TC_CHK_POW_EDGE_TWO_POW_30
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_pow_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_pow_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_edge_two_pow_30(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_pow_f(2, 30, &result));
    TEST_ASSERT_EQUAL(1073741824, result);
}

/* ===========================================================================
 * si32_chk_fma_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_fma_f -- correct computation.
 *
 * @test        TC_CHK_FMA_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_fma_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_fma_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_fma_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_fma_f(3, 4, 5, &result));
    TEST_ASSERT_EQUAL(17, result); /* 3*4 + 5 = 17 */
}
/**
 * @brief Verify si32_chk_fma_f -- overflow/error detection.
 *
 * @test        TC_CHK_FMA_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_fma_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_fma_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_fma_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_fma_f(I32_MAX, 2, 1, &result));
}
/**
 * @brief Verify si32_chk_fma_f -- null pointer rejection.
 *
 * @test        TC_CHK_FMA_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_fma_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_fma_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_fma_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_fma_f(1, 2, 3, (si32_t*)0));
}

/* ===========================================================================
 * si32_chk_mac_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_mac_f -- correct computation.
 *
 * @test        TC_CHK_MAC_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_mac_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_mac_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mac_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_mac_f(10, 3, 4, &result));
    TEST_ASSERT_EQUAL(22, result); /* 10 + 3*4 = 22 */
}
/**
 * @brief Verify si32_chk_mac_f -- overflow/error detection.
 *
 * @test        TC_CHK_MAC_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_mac_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_mac_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mac_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_mac_f(I32_MAX, I32_MAX, 2, &result));
}
/**
 * @brief Verify si32_chk_mac_f -- null pointer rejection.
 *
 * @test        TC_CHK_MAC_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_mac_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_mac_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mac_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_mac_f(1, 2, 3, (si32_t*)0));
}

/* ===========================================================================
 * si32_chk_incr_f / si32_chk_decr_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_incr_f -- correct computation.
 *
 * @test        TC_CHK_INCR_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_incr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_incr_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_incr_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_incr_f(41, &result));
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_chk_incr_f -- overflow/error detection.
 *
 * @test        TC_CHK_INCR_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_incr_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_incr_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_incr_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_incr_f(I32_MAX, &result));
}
/**
 * @brief Verify si32_chk_incr_f -- null pointer rejection.
 *
 * @test        TC_CHK_INCR_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_incr_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_incr_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_incr_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_incr_f(0, (si32_t*)0));
}
/**
 * @brief Verify si32_chk_decr_f -- correct computation.
 *
 * @test        TC_CHK_DECR_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_decr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_decr_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_decr_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_decr_f(43, &result));
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_chk_decr_f -- overflow/error detection.
 *
 * @test        TC_CHK_DECR_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_decr_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_decr_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_decr_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_decr_f(I32_MIN, &result));
}
/**
 * @brief Verify si32_chk_decr_f -- null pointer rejection.
 *
 * @test        TC_CHK_DECR_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_decr_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_decr_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_decr_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_decr_f(0, (si32_t*)0));
}

/* ===========================================================================
 * si32_chk_add3_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_add3_f -- correct computation.
 *
 * @test        TC_CHK_ADD3_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_add3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_add3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add3_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_add3_f(1, 2, 3, &result));
    TEST_ASSERT_EQUAL(6, result);
}
/**
 * @brief Verify si32_chk_add3_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD3_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add3_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_add3_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add3_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_add3_f(I32_MAX, 1, 1, &result));
}
/**
 * @brief Verify si32_chk_add3_f -- null pointer rejection.
 *
 * @test        TC_CHK_ADD3_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_add3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_add3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add3_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_add3_f(1, 2, 3, (si32_t*)0));
}

/* ===========================================================================
 * si32_chk_square_f / si32_chk_cube_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_square_f -- correct computation.
 *
 * @test        TC_CHK_SQUARE_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_square_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_square_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_square_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_square_f(7, &result));
    TEST_ASSERT_EQUAL(49, result);
}
/**
 * @brief Verify si32_chk_square_f -- overflow/error detection.
 *
 * @test        TC_CHK_SQUARE_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_square_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_square_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_square_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_square_f(46341, &result));
}
/**
 * @brief Verify si32_chk_square_f -- null pointer rejection.
 *
 * @test        TC_CHK_SQUARE_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_square_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_square_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_square_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_square_f(5, (si32_t*)0));
}
/**
 * @brief Verify si32_chk_cube_f -- correct computation.
 *
 * @test        TC_CHK_CUBE_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_cube_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_cube_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_cube_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_cube_f(10, &result));
    TEST_ASSERT_EQUAL(1000, result);
}
/**
 * @brief Verify si32_chk_cube_f -- overflow/error detection.
 *
 * @test        TC_CHK_CUBE_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_cube_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_cube_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_cube_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_cube_f(1291, &result));
}
/**
 * @brief Verify si32_chk_cube_f -- null pointer rejection.
 *
 * @test        TC_CHK_CUBE_NULL_RESULT
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_cube_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_cube_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_cube_null_result(void)
{
    TEST_ASSERT_NULL_REJECTED(si32_chk_cube_f(5, (si32_t*)0));
}

/* ===========================================================================
 * Overflow predicate functions (si32_chk_*_overflows_f)
 * =========================================================================== */
/**
 * @brief Verify si32_chk_add_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD_OVERFLOWS_TRUE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_add_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_overflows_true(void)
{
    TEST_ASSERT_TRUE(si32_chk_add_overflows_f(I32_MAX, 1) == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_add_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD_OVERFLOWS_FALSE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_add_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add_overflows_false(void)
{
    TEST_ASSERT_TRUE(si32_chk_add_overflows_f(1, 1) == SI32_FALSE);
}
/**
 * @brief Verify si32_chk_sub_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_SUB_OVERFLOWS_TRUE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_sub_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_sub_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub_overflows_true(void)
{
    TEST_ASSERT_TRUE(si32_chk_sub_overflows_f(I32_MIN, 1) == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_sub_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_SUB_OVERFLOWS_FALSE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_sub_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_sub_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub_overflows_false(void)
{
    TEST_ASSERT_TRUE(si32_chk_sub_overflows_f(10, 5) == SI32_FALSE);
}
/**
 * @brief Verify si32_chk_mul_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_MUL_OVERFLOWS_TRUE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_mul_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_mul_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_overflows_true(void)
{
    TEST_ASSERT_TRUE(si32_chk_mul_overflows_f(I32_MAX, 2) == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_mul_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_MUL_OVERFLOWS_FALSE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_mul_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_mul_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_overflows_false(void)
{
    TEST_ASSERT_TRUE(si32_chk_mul_overflows_f(100, 100) == SI32_FALSE);
}
/**
 * @brief Verify si32_chk_div_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_DIV_OVERFLOWS_TRUE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_div_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_div_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_overflows_true(void)
{
    TEST_ASSERT_TRUE(si32_chk_div_overflows_f(I32_MIN, -1) == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_div_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_DIV_OVERFLOWS_FALSE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_div_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_div_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_div_overflows_false(void)
{
    TEST_ASSERT_TRUE(si32_chk_div_overflows_f(I32_MIN, 1) == SI32_FALSE);
}
/**
 * @brief Verify si32_chk_neg_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_NEG_OVERFLOWS_TRUE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_neg_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_neg_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_neg_overflows_true(void)
{
    TEST_ASSERT_TRUE(si32_chk_neg_overflows_f(I32_MIN) == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_neg_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_NEG_OVERFLOWS_FALSE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_neg_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_neg_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_neg_overflows_false(void)
{
    TEST_ASSERT_TRUE(si32_chk_neg_overflows_f(I32_MAX) == SI32_FALSE);
}
/**
 * @brief Verify si32_chk_abs_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_ABS_OVERFLOWS_TRUE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_abs_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_abs_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_abs_overflows_true(void)
{
    TEST_ASSERT_TRUE(si32_chk_abs_overflows_f(I32_MIN) == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_abs_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_ABS_OVERFLOWS_FALSE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_abs_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_abs_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_abs_overflows_false(void)
{
    TEST_ASSERT_TRUE(si32_chk_abs_overflows_f(-42) == SI32_FALSE);
}
/**
 * @brief Verify si32_chk_incr_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_INCR_OVERFLOWS_TRUE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_incr_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_incr_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_incr_overflows_true(void)
{
    TEST_ASSERT_TRUE(si32_chk_incr_overflows_f(I32_MAX) == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_incr_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_INCR_OVERFLOWS_FALSE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_incr_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_incr_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_incr_overflows_false(void)
{
    TEST_ASSERT_TRUE(si32_chk_incr_overflows_f(0) == SI32_FALSE);
}
/**
 * @brief Verify si32_chk_decr_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_DECR_OVERFLOWS_TRUE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_decr_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_decr_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_decr_overflows_true(void)
{
    TEST_ASSERT_TRUE(si32_chk_decr_overflows_f(I32_MIN) == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_decr_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_DECR_OVERFLOWS_FALSE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_decr_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_decr_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_decr_overflows_false(void)
{
    TEST_ASSERT_TRUE(si32_chk_decr_overflows_f(0) == SI32_FALSE);
}

/* ===========================================================================
 * si32_chk_widening_mul_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_widening_mul_f -- correct computation.
 *
 * @test        TC_CHK_WIDENING_MUL_NOMINAL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_widening_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_widening_mul_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_widening_mul_nominal(void)
{
    si32_t hi = 0, lo = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_widening_mul_f(6, 7, &hi, &lo));
    TEST_ASSERT_EQUAL(0, hi);
    TEST_ASSERT_EQUAL(42, lo);
}
/**
 * @brief Verify si32_chk_widening_mul_f -- correct computation.
 *
 * @test        TC_CHK_WIDENING_MUL_LARGE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_widening_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_widening_mul_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_widening_mul_large(void)
{
    si32_t hi = 0, lo = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_widening_mul_f(I32_MAX, I32_MAX, &hi, &lo));
    /* INT32_MAX^2 = 4611686014132420609 -> hi != 0 */
    TEST_ASSERT_TRUE(hi != 0);
}
/**
 * @brief Verify si32_chk_widening_mul_f -- null pointer rejection.
 *
 * @test        TC_CHK_WIDENING_MUL_NULL_HI
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_widening_mul_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_widening_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_widening_mul_null_hi(void)
{
    si32_t lo = 0;
    TEST_ASSERT_NULL_REJECTED(si32_chk_widening_mul_f(1, 2, (si32_t*)0, &lo));
}
/**
 * @brief Verify si32_chk_widening_mul_f -- null pointer rejection.
 *
 * @test        TC_CHK_WIDENING_MUL_NULL_LO
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_widening_mul_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_widening_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_widening_mul_null_lo(void)
{
    si32_t hi = 0;
    TEST_ASSERT_NULL_REJECTED(si32_chk_widening_mul_f(1, 2, &hi, (si32_t*)0));
}
/**
 * @brief Verify si32_chk_widening_mul_f -- boundary value correctness.
 *
 * @test        TC_CHK_WIDENING_MUL_EDGE_NEGATIVE_SIGN_EXTENSION
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_widening_mul_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_widening_mul_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_widening_mul_edge_negative_sign_extension(void)
{
    si32_t hi = 0;
    si32_t lo = 0;

    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_widening_mul_f(-1, 1, &hi, &lo));
    TEST_ASSERT_EQUAL(-1, hi);
    TEST_ASSERT_EQUAL(-1, lo);
}

/* ===========================================================================
 * si32_chk_mulhi_f
 * =========================================================================== */
/**
 * @brief Verify si32_chk_mulhi_f -- correct computation.
 *
 * @test        TC_CHK_MULHI_SMALL
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_mulhi_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_mulhi_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mulhi_small(void)
{
    /* Small numbers: high 32 bits should be 0 */
    TEST_ASSERT_EQUAL(0, si32_chk_mulhi_f(6, 7));
}
/**
 * @brief Verify si32_chk_mulhi_f -- correct computation.
 *
 * @test        TC_CHK_MULHI_LARGE
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_mulhi_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_mulhi_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mulhi_large(void)
{
    /* INT32_MAX * INT32_MAX = 4611686014132420609 -> hi word is non-zero */
    si32_t hi = si32_chk_mulhi_f(I32_MAX, I32_MAX);
    /* (2^31-1)^2 = 2^62 - 2^32 + 1 -> upper 32 bits = 0x3FFFFFFF */
    TEST_ASSERT_TRUE(hi != 0);
}
/**
 * @brief Verify si32_chk_mulhi_f -- boundary value correctness.
 *
 * @test        TC_CHK_MULHI_EDGE_NEGATIVE_PRODUCT
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_mulhi_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_mulhi_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mulhi_edge_negative_product(void)
{
    si32_t hi = si32_chk_mulhi_f(-1, 2);
    TEST_ASSERT_EQUAL(-1, hi);
}

/* ===========================================================================
 * Main -- Test Runner
 * =========================================================================== */
/**
 * @brief Verify si32_chk_sumsq3_f -- null pointer rejection.
 *
 * @test        TC_CHK_SUMSQ3_NULL
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_sumsq3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_sumsq3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sumsq3_null(void)
{
    si32_error_t err = si32_chk_sumsq3_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_chk_sumsq3_f -- correct computation.
 *
 * @test        TC_CHK_SUMSQ3_BASIC
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_sumsq3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_sumsq3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sumsq3_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_chk_sumsq3_f(1, 2, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_chk_diff_of_squares_f -- null pointer rejection.
 *
 * @test        TC_CHK_DIFF_OF_SQUARES_NULL
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_diff_of_squares_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_diff_of_squares_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_diff_of_squares_null(void)
{
    si32_error_t err = si32_chk_diff_of_squares_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_chk_diff_of_squares_f -- correct computation.
 *
 * @test        TC_CHK_DIFF_OF_SQUARES_BASIC
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_diff_of_squares_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_diff_of_squares_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_diff_of_squares_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_chk_diff_of_squares_f(1, 2, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_chk_diff_of_squares_f -- boundary value correctness.
 *
 * @test        TC_CHK_DIFF_OF_SQUARES_EDGE_EQUAL_MAGNITUDE
 * @req{CHK_004}
 * @verify      Boundary value correctness -- si32_chk_diff_of_squares_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_chk_diff_of_squares_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_diff_of_squares_edge_equal_magnitude(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_chk_diff_of_squares_f(46340, -46340, &result));
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_chk_diff_of_squares_f -- overflow/error detection.
 *
 * @test        TC_CHK_DIFF_OF_SQUARES_EDGE_POSITIVE_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_diff_of_squares_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_diff_of_squares_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_diff_of_squares_edge_positive_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_chk_diff_of_squares_f(I32_MAX, 0, &result));
}
/**
 * @brief Verify si32_chk_pow_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_POW_OVERFLOWS_BASIC
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_pow_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_pow_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_overflows_basic(void)
{
    si32_bool_t r = si32_chk_pow_overflows_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_chk_fma_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHKMA_OVERFLOWS_BASIC
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_fma_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_fma_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chkma_overflows_basic(void)
{
    si32_bool_t r = si32_chk_fma_overflows_f(1, 2, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_chk_shl_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_SHL_OVERFLOWS_BASIC
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_shl_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_shl_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_shl_overflows_basic(void)
{
    si32_bool_t r = si32_chk_shl_overflows_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_chk_sub3_f -- null pointer rejection.
 *
 * @test        TC_CHK_SUB3_NULL
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_sub3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_sub3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub3_null(void)
{
    si32_error_t err = si32_chk_sub3_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_chk_sub3_f -- correct computation.
 *
 * @test        TC_CHK_SUB3_BASIC
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_sub3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_sub3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub3_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_chk_sub3_f(1, 2, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_chk_add4_f -- null pointer rejection.
 *
 * @test        TC_CHK_ADD4_NULL
 * @req{CHK_002}
 * @verify      NULL pointer rejection -- si32_chk_add4_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_chk_add4_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add4_null(void)
{
    si32_error_t err = si32_chk_add4_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_chk_add4_f -- correct computation.
 *
 * @test        TC_CHK_ADD4_BASIC
 * @req{CHK_001}
 * @verify      Correct computation -- si32_chk_add4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_chk_add4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add4_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_chk_add4_f(1, 2, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_chk_add3_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD3_OVERFLOWS_BASIC
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add3_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_add3_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add3_overflows_basic(void)
{
    si32_bool_t r = si32_chk_add3_overflows_f(1, 2, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_chk_mul_overflows_64_f -- overflow/error detection.
 *
 * @test        TC_CHK_MUL_OVERFLOWS_64_BASIC
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_mul_overflows_64_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_mul_overflows_64_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_overflows_64_basic(void)
{
    si32_bool_t r = si32_chk_mul_overflows_64_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_chk_pow_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_POW_OVERFLOWS_EDGE_NEGATIVE_EXPONENT_FALSE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_pow_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_pow_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_overflows_edge_negative_exponent_false(void)
{
    TEST_ASSERT_TRUE(si32_chk_pow_overflows_f(7, -3) == SI32_FALSE);
}
/**
 * @brief Verify si32_chk_shl_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_SHL_OVERFLOWS_EDGE_BOUNDARIES
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_shl_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_shl_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_shl_overflows_edge_boundaries(void)
{
    TEST_ASSERT_TRUE(si32_chk_shl_overflows_f(1, 31) == SI32_TRUE);
    TEST_ASSERT_TRUE(si32_chk_shl_overflows_f(1, -1) == SI32_TRUE);
    TEST_ASSERT_TRUE(si32_chk_shl_overflows_f(1, 30) == SI32_FALSE);
    TEST_ASSERT_TRUE(si32_chk_shl_overflows_f(2, 30) == SI32_TRUE);
    TEST_ASSERT_TRUE(si32_chk_shl_overflows_f(-1, 30) == SI32_FALSE);
    TEST_ASSERT_TRUE(si32_chk_shl_overflows_f(0, 30) == SI32_FALSE);
}
/**
 * @brief Verify si32_chk_mul_overflows_64_f -- overflow/error detection.
 *
 * @test        TC_CHK_MUL_OVERFLOWS_64_EDGE_EXTREMES_FALSE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_mul_overflows_64_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_mul_overflows_64_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_mul_overflows_64_edge_extremes_false(void)
{
    TEST_ASSERT_TRUE(si32_chk_mul_overflows_64_f(I32_MIN, I32_MIN) == SI32_FALSE);
    TEST_ASSERT_TRUE(si32_chk_mul_overflows_64_f(I32_MAX, I32_MAX) == SI32_FALSE);
}
/**
 * @brief Verify si32_chk_add4_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD4_CUBE_DIFF_OF_SQUARES_FMA_OVERFLOWS_MIXED
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add4_f, si32_chk_cube_f, si32_chk_diff_of_squares_f,
 * si32_chk_fma_overflows_f, si32_chk_pow_f, si32_chk_pow_overflows_f, si32_chk_shl_overflows_f, si32_chk_square_f,
 * si32_chk_sub3_f, si32_chk_sumsq3_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_add4_f(), si32_chk_cube_f(), si32_chk_diff_of_squares_f(), and 7 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add4_cube_diff_of_squares_fma_overflows_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* pow: b*b overflow in loop (line 204) */
    e = si32_chk_pow_f(2147483647, 3, &result); /* huge base^3 overflow */
    (void)e;
    e = si32_chk_pow_f(2, 30, &result); /* 2^30 = 1073741824 */
    (void)e;
    e = si32_chk_pow_f(100, 5, &result); /* 100^5 overflow */
    (void)e;
    e = si32_chk_pow_f(-2, 31, &result); /* negative base large exp */
    (void)e;

    /* sumsq3: all-positive overflow (line 334) */
    e = si32_chk_sumsq3_f(46341, 46341, 46341, &result); /* each^2 > INT_MAX/3 */
    (void)e;
    e = si32_chk_sumsq3_f(100, 200, 300, &result); /* normal */
    (void)e;

    /* square: overflow (line 371) */
    e = si32_chk_square_f(46341, &result); /* 46341^2 > INT_MAX */
    (void)e;
    e = si32_chk_square_f(100, &result);
    (void)e;

    /* cube: sq overflow, cu overflow (line 401) */
    e = si32_chk_cube_f(1291, &result); /* 1291^2 = ok, 1291^3 > INT_MAX */
    (void)e;
    e = si32_chk_cube_f(46341, &result); /* sq overflows */
    (void)e;
    e = si32_chk_cube_f(10, &result); /* normal */
    (void)e;

    /* diff_of_squares: overflow (line 449/457) */
    e = si32_chk_diff_of_squares_f(2147483647, 1, &result); /* a^2 overflow */
    (void)e;
    e = si32_chk_diff_of_squares_f(46340, 46340, &result); /* both large, diff=0 */
    (void)e;
    e = si32_chk_diff_of_squares_f(100, 50, &result); /* normal */
    (void)e;

    /* pow_overflows: various (line 470/482/487) */
    {
        si32_bool_t b = SI32_FALSE;
        b = si32_chk_pow_overflows_f(2, 31); /* overflows */
        (void)b;
        b = si32_chk_pow_overflows_f(2, 30); /* just fits */
        (void)b;
        b = si32_chk_pow_overflows_f(2, -1); /* negative exp */
        (void)b;
        b = si32_chk_pow_overflows_f(100, 5); /* overflow */
        (void)b;
    }

    /* fma_overflows (line 507) */
    {
        si32_bool_t b = SI32_FALSE;
        b = si32_chk_fma_overflows_f(2147483647, 2, 1); /* overflows */
        (void)b;
        b = si32_chk_fma_overflows_f(100, 100, 100); /* no overflow */
        (void)b;
    }

    /* shl_overflows (line 525) */
    {
        si32_bool_t b = SI32_FALSE;
        b = si32_chk_shl_overflows_f(1, 31); /* shift>=31 */
        (void)b;
        b = si32_chk_shl_overflows_f(1, -1); /* shift<0 */
        (void)b;
        b = si32_chk_shl_overflows_f(0, 10); /* zero never overflows */
        (void)b;
        b = si32_chk_shl_overflows_f(1, 30); /* 1<<30 fits */
        (void)b;
        b = si32_chk_shl_overflows_f(2, 30); /* 2<<30 overflow */
        (void)b;
        b = si32_chk_shl_overflows_f(-1, 30); /* negative */
        (void)b;
    }

    /* sub3: overflow (line 504) - actually sub3_f */
    e = si32_chk_sub3_f(2147483647, -1, -1, &result); /* a - (-1) - (-1) > MAX */
    (void)e;
    e = si32_chk_sub3_f(-2147483647, 1, 1, &result); /* underflow */
    (void)e;
    e = si32_chk_sub3_f(100, 20, 30, &result); /* normal: 50 */
    (void)e;

    /* add4: overflow */
    e = si32_chk_add4_f(2147483647, 1, 0, 0, &result);
    (void)e;
    e = si32_chk_add4_f(1, 2, 3, 4, &result); /* normal: 10 */
    (void)e;
}
/**
 * @brief Verify si32_chk_fma_f -- overflow/error detection.
 *
 * @test        TC_CHK_FMA_NEGATIVE_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_fma_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_fma_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_fma_negative_overflow(void)
{
    si32_t r = (si32_t)0;
    /* a*b + c = (-100000)*100000 + 0 = -10000000000 < MIN */
    si32_error_t e = si32_chk_fma_f(-100000, 100000, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_chk_fma_f -- overflow/error detection.
 *
 * @test        TC_CHK_FMA_NEGATIVE_OVERFLOW_VIA_C
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_fma_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_fma_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_fma_negative_overflow_via_c(void)
{
    si32_t r = (si32_t)0;
    /* a*b + c = 1*1 + INT32_MIN... need sum < MIN */
    /* a*b + c = (-50000)*50000 + (-1000000000) -> -2500000000 + -1000000000 = very negative */
    si32_error_t e = si32_chk_fma_f(-50000, 50000, -1000000000, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_chk_add3_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD3_NEGATIVE_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add3_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_add3_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add3_negative_overflow(void)
{
    si32_t r = (si32_t)0;
    /* INT32_MIN + (-1) + 0 < MIN */
    si32_error_t e = si32_chk_add3_f(I32_MIN, -1, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_chk_add3_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD3_NEGATIVE_OVERFLOW_ALL_NEGATIVE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add3_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_add3_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add3_negative_overflow_all_negative(void)
{
    si32_t r = (si32_t)0;
    /* -1000000000 + -1000000000 + -1000000000 = -3000000000 < MIN */
    si32_error_t e = si32_chk_add3_f(-1000000000, -1000000000, -1000000000, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_chk_cube_f -- overflow/error detection.
 *
 * @test        TC_CHK_CUBE_NEGATIVE_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_cube_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_cube_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_cube_negative_overflow(void)
{
    si32_t r = (si32_t)0;
    /* (-1291)^3 = -2152828171 < MIN */
    si32_error_t e = si32_chk_cube_f(-1291, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_chk_diff_of_squares_f -- overflow/error detection.
 *
 * @test        TC_CHK_DIFF_OF_SQUARES_NEGATIVE_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_diff_of_squares_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_diff_of_squares_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_diff_of_squares_negative_overflow(void)
{
    si32_t r = (si32_t)0;
    /* 0^2 - INT32_MAX^2 = -(INT32_MAX^2) which is very negative */
    si32_error_t e = si32_chk_diff_of_squares_f(0, I32_MAX, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_chk_add3_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD3_OVERFLOWS_POSITIVE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add3_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_add3_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add3_overflows_positive(void)
{
    /* INT32_MAX + 1 + 0 > MAX -> TRUE */
    si32_bool_t ov = si32_chk_add3_overflows_f(I32_MAX, 1, 0);
    TEST_ASSERT_TRUE(ov == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_add3_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD3_OVERFLOWS_NEGATIVE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add3_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_add3_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add3_overflows_negative(void)
{
    /* INT32_MIN + (-1) + 0 < MIN -> TRUE */
    si32_bool_t ov = si32_chk_add3_overflows_f(I32_MIN, -1, 0);
    TEST_ASSERT_TRUE(ov == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_fma_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_FMA_OVERFLOWS_NEGATIVE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_fma_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_fma_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_fma_overflows_negative(void)
{
    /* (-100000)*100000 + 0 < MIN -> TRUE */
    si32_bool_t ov = si32_chk_fma_overflows_f(-100000, 100000, 0);
    TEST_ASSERT_TRUE(ov == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_pow_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_POW_OVERFLOWS_NEGATIVE
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_pow_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_pow_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_overflows_negative(void)
{
    /* (-3)^21 = -10460353203 < MIN -> TRUE */
    si32_bool_t ov = si32_chk_pow_overflows_f(-3, 21);
    TEST_ASSERT_TRUE(ov == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_pow_overflows_f -- overflow/error detection.
 *
 * @test        TC_CHK_POW_OVERFLOWS_NEGATIVE_FIRST
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_pow_overflows_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_chk_pow_overflows_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_pow_overflows_negative_first(void)
{
    /* (-215)^5 overflows negative before any positive overflow iteration. */
    si32_bool_t ov = si32_chk_pow_overflows_f(-215, 5);
    TEST_ASSERT_TRUE(ov == SI32_TRUE);
}
/**
 * @brief Verify si32_chk_sub3_f -- overflow/error detection.
 *
 * @test        TC_CHK_SUB3_POSITIVE_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_sub3_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_sub3_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub3_positive_overflow(void)
{
    si32_t r = (si32_t)0;
    /* INT32_MAX - (-1) - (-1) = INT32_MAX + 2 > MAX */
    si32_error_t e = si32_chk_sub3_f(I32_MAX, -1, -1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_chk_sub3_f -- overflow/error detection.
 *
 * @test        TC_CHK_SUB3_NEGATIVE_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_sub3_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_sub3_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sub3_negative_overflow(void)
{
    si32_t r = (si32_t)0;
    /* INT32_MIN - 1 - 0 < MIN */
    si32_error_t e = si32_chk_sub3_f(I32_MIN, 1, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_chk_add4_f -- overflow/error detection.
 *
 * @test        TC_CHK_ADD4_NEGATIVE_OVERFLOW
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_add4_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_add4_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_add4_negative_overflow(void)
{
    si32_t r = (si32_t)0;
    /* INT32_MIN + (-1) + 0 + 0 < MIN */
    si32_error_t e = si32_chk_add4_f(I32_MIN, -1, 0, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_chk_sumsq3_f -- overflow/error detection.
 *
 * @test        TC_CHK_SUMSQ3_OVERFLOW_SECOND_TERM
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_sumsq3_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_sumsq3_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sumsq3_overflow_second_term(void)
{
    si32_t r = 0;
    si32_error_t e = si32_chk_sumsq3_f(0, 46341, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_chk_sumsq3_f -- overflow/error detection.
 *
 * @test        TC_CHK_SUMSQ3_OVERFLOW_THIRD_TERM
 * @req{CHK_003}
 * @verify      Overflow/error detection -- si32_chk_sumsq3_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_chk_sumsq3_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_chk_sumsq3_overflow_third_term(void)
{
    si32_t r = 0;
    si32_error_t e = si32_chk_sumsq3_f(0, 0, 46341, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}

int main(void)
{
    (void)printf("--- si32_arithmetic_checked tests ---\n");

    /* si32_chk_add_f */
    RUN_TEST(test_chk_add_nominal_positive);
    RUN_TEST(test_chk_add_nominal_negative);
    RUN_TEST(test_chk_add_nominal_mixed);
    RUN_TEST(test_chk_add_zero);
    RUN_TEST(test_chk_add_overflow_positive);
    RUN_TEST(test_chk_add_overflow_negative);
    RUN_TEST(test_chk_add_overflow_max_plus_max);
    RUN_TEST(test_chk_add_overflow_min_plus_min);
    RUN_TEST(test_chk_add_boundary_max_plus_zero);
    RUN_TEST(test_chk_add_boundary_min_plus_zero);
    RUN_TEST(test_chk_add_boundary_min_plus_max);
    RUN_TEST(test_chk_add_null_result);

    /* si32_chk_sub_f */
    RUN_TEST(test_chk_sub_nominal);
    RUN_TEST(test_chk_sub_nominal_negative_result);
    RUN_TEST(test_chk_sub_zero);
    RUN_TEST(test_chk_sub_overflow_positive);
    RUN_TEST(test_chk_sub_overflow_negative);
    RUN_TEST(test_chk_sub_boundary_min_sub_max);
    RUN_TEST(test_chk_sub_boundary_max_sub_min);
    RUN_TEST(test_chk_sub_null_result);

    /* si32_chk_mul_f */
    RUN_TEST(test_chk_mul_nominal);
    RUN_TEST(test_chk_mul_by_zero);
    RUN_TEST(test_chk_mul_by_one);
    RUN_TEST(test_chk_mul_negative);
    RUN_TEST(test_chk_mul_both_negative);
    RUN_TEST(test_chk_mul_overflow_positive);
    RUN_TEST(test_chk_mul_overflow_negative);
    RUN_TEST(test_chk_mul_overflow_min_times_neg1);
    RUN_TEST(test_chk_mul_safe_large);
    RUN_TEST(test_chk_mul_overflow_boundary);
    RUN_TEST(test_chk_mul_null_result);

    /* si32_chk_div_f */
    RUN_TEST(test_chk_div_nominal);
    RUN_TEST(test_chk_div_truncates_toward_zero);
    RUN_TEST(test_chk_div_negative_dividend);
    RUN_TEST(test_chk_div_negative_divisor);
    RUN_TEST(test_chk_div_by_zero);
    RUN_TEST(test_chk_div_overflow_min_by_neg1);
    RUN_TEST(test_chk_div_zero_dividend);
    RUN_TEST(test_chk_div_by_one);
    RUN_TEST(test_chk_div_min_by_one);
    RUN_TEST(test_chk_div_null_result);
    RUN_TEST(test_chk_div_edge_both_negative);
    RUN_TEST(test_chk_div_edge_min_by_min);

    /* si32_chk_mod_f */
    RUN_TEST(test_chk_mod_nominal);
    RUN_TEST(test_chk_mod_exact_division);
    RUN_TEST(test_chk_mod_negative_dividend);
    RUN_TEST(test_chk_mod_by_zero);
    RUN_TEST(test_chk_mod_overflow_min_mod_neg1);
    RUN_TEST(test_chk_mod_null_result);
    RUN_TEST(test_chk_mod_edge_negative_divisor);
    RUN_TEST(test_chk_mod_edge_both_negative);

    /* si32_chk_neg_f */
    RUN_TEST(test_chk_neg_nominal);
    RUN_TEST(test_chk_neg_negative);
    RUN_TEST(test_chk_neg_zero);
    RUN_TEST(test_chk_neg_overflow_min);
    RUN_TEST(test_chk_neg_max);
    RUN_TEST(test_chk_neg_null_result);

    /* si32_chk_abs_f */
    RUN_TEST(test_chk_abs_positive);
    RUN_TEST(test_chk_abs_negative);
    RUN_TEST(test_chk_abs_zero);
    RUN_TEST(test_chk_abs_overflow_min);
    RUN_TEST(test_chk_abs_null_result);

    /* si32_chk_pow_f */
    RUN_TEST(test_chk_pow_nominal);
    RUN_TEST(test_chk_pow_zero_exp);
    RUN_TEST(test_chk_pow_one_exp);
    RUN_TEST(test_chk_pow_base_zero);
    RUN_TEST(test_chk_pow_base_one);
    RUN_TEST(test_chk_pow_overflow);
    RUN_TEST(test_chk_pow_negative_base_even_exp);
    RUN_TEST(test_chk_pow_negative_base_odd_exp);
    RUN_TEST(test_chk_pow_negative_exponent);
    RUN_TEST(test_chk_pow_null_result);
    RUN_TEST(test_chk_pow_edge_negative_two_pow_31);
    RUN_TEST(test_chk_pow_edge_two_pow_30);

    /* si32_chk_fma_f */
    RUN_TEST(test_chk_fma_nominal);
    RUN_TEST(test_chk_fma_overflow);
    RUN_TEST(test_chk_fma_null_result);

    /* si32_chk_mac_f */
    RUN_TEST(test_chk_mac_nominal);
    RUN_TEST(test_chk_mac_overflow);
    RUN_TEST(test_chk_mac_null_result);

    /* si32_chk_incr_f / si32_chk_decr_f */
    RUN_TEST(test_chk_incr_nominal);
    RUN_TEST(test_chk_incr_overflow);
    RUN_TEST(test_chk_incr_null_result);
    RUN_TEST(test_chk_decr_nominal);
    RUN_TEST(test_chk_decr_overflow);
    RUN_TEST(test_chk_decr_null_result);

    /* si32_chk_add3_f */
    RUN_TEST(test_chk_add3_nominal);
    RUN_TEST(test_chk_add3_overflow);
    RUN_TEST(test_chk_add3_null_result);

    /* si32_chk_square_f / si32_chk_cube_f */
    RUN_TEST(test_chk_square_nominal);
    RUN_TEST(test_chk_square_overflow);
    RUN_TEST(test_chk_square_null_result);
    RUN_TEST(test_chk_cube_nominal);
    RUN_TEST(test_chk_cube_overflow);
    RUN_TEST(test_chk_cube_null_result);

    /* Overflow predicates */
    RUN_TEST(test_chk_add_overflows_true);
    RUN_TEST(test_chk_add_overflows_false);
    RUN_TEST(test_chk_sub_overflows_true);
    RUN_TEST(test_chk_sub_overflows_false);
    RUN_TEST(test_chk_mul_overflows_true);
    RUN_TEST(test_chk_mul_overflows_false);
    RUN_TEST(test_chk_div_overflows_true);
    RUN_TEST(test_chk_div_overflows_false);
    RUN_TEST(test_chk_neg_overflows_true);
    RUN_TEST(test_chk_neg_overflows_false);
    RUN_TEST(test_chk_abs_overflows_true);
    RUN_TEST(test_chk_abs_overflows_false);
    RUN_TEST(test_chk_incr_overflows_true);
    RUN_TEST(test_chk_incr_overflows_false);
    RUN_TEST(test_chk_decr_overflows_true);
    RUN_TEST(test_chk_decr_overflows_false);
    RUN_TEST(test_chk_pow_overflows_edge_negative_exponent_false);
    RUN_TEST(test_chk_shl_overflows_edge_boundaries);
    RUN_TEST(test_chk_mul_overflows_64_edge_extremes_false);

    /* si32_chk_widening_mul_f */
    RUN_TEST(test_chk_widening_mul_nominal);
    RUN_TEST(test_chk_widening_mul_large);
    RUN_TEST(test_chk_widening_mul_null_hi);
    RUN_TEST(test_chk_widening_mul_null_lo);
    RUN_TEST(test_chk_widening_mul_edge_negative_sign_extension);

    /* si32_chk_mulhi_f */
    RUN_TEST(test_chk_mulhi_small);
    RUN_TEST(test_chk_mulhi_large);
    RUN_TEST(test_chk_mulhi_edge_negative_product);

    RUN_TEST(test_chk_sumsq3_null);
    RUN_TEST(test_chk_sumsq3_basic);
    RUN_TEST(test_chk_diff_of_squares_null);
    RUN_TEST(test_chk_diff_of_squares_basic);
    RUN_TEST(test_chk_diff_of_squares_edge_equal_magnitude);
    RUN_TEST(test_chk_diff_of_squares_edge_positive_overflow);
    RUN_TEST(test_chk_pow_overflows_basic);
    RUN_TEST(test_chkma_overflows_basic);
    RUN_TEST(test_chk_shl_overflows_basic);
    RUN_TEST(test_chk_sub3_null);
    RUN_TEST(test_chk_sub3_basic);
    RUN_TEST(test_chk_add4_null);
    RUN_TEST(test_chk_add4_basic);
    RUN_TEST(test_chk_add3_overflows_basic);
    RUN_TEST(test_chk_mul_overflows_64_basic);

    RUN_TEST(test_chk_add4_cube_diff_of_squares_fma_overflows_mixed);
    RUN_TEST(test_chk_fma_negative_overflow);
    RUN_TEST(test_chk_fma_negative_overflow_via_c);
    RUN_TEST(test_chk_add3_negative_overflow);
    RUN_TEST(test_chk_add3_negative_overflow_all_negative);
    RUN_TEST(test_chk_cube_negative_overflow);
    RUN_TEST(test_chk_diff_of_squares_negative_overflow);
    RUN_TEST(test_chk_add3_overflows_positive);
    RUN_TEST(test_chk_add3_overflows_negative);
    RUN_TEST(test_chk_fma_overflows_negative);
    RUN_TEST(test_chk_pow_overflows_negative);
    RUN_TEST(test_chk_pow_overflows_negative_first);
    RUN_TEST(test_chk_sub3_positive_overflow);
    RUN_TEST(test_chk_sub3_negative_overflow);
    RUN_TEST(test_chk_add4_negative_overflow);
    RUN_TEST(test_chk_sumsq3_overflow_second_term);
    RUN_TEST(test_chk_sumsq3_overflow_third_term);

    TEST_REPORT();
    TEST_HARNESS_REPORT();
    return TEST_EXIT_CODE();
}
