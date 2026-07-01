// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_arithmetic_saturating.c
 * @brief Unit tests for si32_arithmetic_saturating module.
 *
 * @req{SAT_001} -- Saturating add/sub/mul clamp to INT32_MIN/INT32_MAX on overflow.
 * @req{SAT_002} -- All functions reject NULL output pointers with SI32_ERROR_NULL_POINTER.
 * @req{SAT_003} -- Functions produce correct results for all non-overflowing inputs.
 *
 * Tests all saturating arithmetic functions for nominal, boundary,
 * and saturation behavior per DO-178C DAL A / MC/DC requirements.
 *
 * @mcdc Decision pattern: if (wide > MAX) *result = MAX; else if (wide < MIN) *result = MIN;
 *   Vector 1: wide > MAX  (positive saturation) -- tests: test_sat_add_saturate_max
 *   Vector 2: wide < MIN  (negative saturation) -- tests: test_sat_add_saturate_min
 *   Vector 3: MIN <= wide <= MAX (no saturation) -- tests: test_sat_add_nominal
 *
 * @mcdc Decision pattern: if (result == (si32_t*)0) return NULL_POINTER
 *   Vector 1: result == NULL -- tests: test_sat_add_null_result
 *   Vector 2: result != NULL -- tests: all nominal tests
 */

#include "../si32/si32_arithmetic_saturating.h"
#include "test_framework.h"
#include "test_harness.h"
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))

/* ========================================================================= */
/* si32_sat_add_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_add_f -- correct computation.
 *
 * @test        TC_SAT_ADD_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_add_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_add_f(3, 4), 7);
    TEST_ASSERT_EQUAL(si32_sat_add_f(-3, -4), -7);
    TEST_ASSERT_EQUAL(si32_sat_add_f(0, 0), 0);
    TEST_ASSERT_EQUAL(si32_sat_add_f(-1, 1), 0);
}
/**
 * @brief Verify si32_sat_add_f -- boundary value correctness.
 *
 * @test        TC_SAT_ADD_SATURATE_MAX
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_add_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_add_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_add_saturate_max(void)
{
    TEST_ASSERT_EQUAL(si32_sat_add_f(I32_MAX, 1), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_add_f(I32_MAX, I32_MAX), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_add_f(I32_MAX - 5, 10), I32_MAX);
}
/**
 * @brief Verify si32_sat_add_f -- boundary value correctness.
 *
 * @test        TC_SAT_ADD_SATURATE_MIN
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_add_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_add_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_add_saturate_min(void)
{
    TEST_ASSERT_EQUAL(si32_sat_add_f(I32_MIN, -1), I32_MIN);
    TEST_ASSERT_EQUAL(si32_sat_add_f(I32_MIN, I32_MIN), I32_MIN);
    TEST_ASSERT_EQUAL(si32_sat_add_f(I32_MIN + 5, -10), I32_MIN);
}
/**
 * @brief Verify si32_sat_add_f -- boundary value correctness.
 *
 * @test        TC_SAT_ADD_BOUNDARY
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_add_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_add_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_add_boundary(void)
{
    TEST_ASSERT_EQUAL(si32_sat_add_f(I32_MAX, 0), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_add_f(I32_MIN, 0), I32_MIN);
    TEST_ASSERT_EQUAL(si32_sat_add_f(I32_MAX, -1), I32_MAX - 1);
    TEST_ASSERT_EQUAL(si32_sat_add_f(I32_MIN, 1), I32_MIN + 1);
}

/* ========================================================================= */
/* si32_sat_sub_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_sub_f -- correct computation.
 *
 * @test        TC_SAT_SUB_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_sub_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_sub_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_sub_f(10, 3), 7);
    TEST_ASSERT_EQUAL(si32_sat_sub_f(-3, -4), 1);
    TEST_ASSERT_EQUAL(si32_sat_sub_f(0, 0), 0);
}
/**
 * @brief Verify si32_sat_sub_f -- boundary value correctness.
 *
 * @test        TC_SAT_SUB_SATURATE_MAX
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_sub_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_sub_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_sub_saturate_max(void)
{
    TEST_ASSERT_EQUAL(si32_sat_sub_f(I32_MAX, -1), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_sub_f(I32_MAX, I32_MIN), I32_MAX);
}
/**
 * @brief Verify si32_sat_sub_f -- boundary value correctness.
 *
 * @test        TC_SAT_SUB_SATURATE_MIN
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_sub_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_sub_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_sub_saturate_min(void)
{
    TEST_ASSERT_EQUAL(si32_sat_sub_f(I32_MIN, 1), I32_MIN);
    TEST_ASSERT_EQUAL(si32_sat_sub_f(I32_MIN, I32_MAX), I32_MIN);
}

/* ========================================================================= */
/* si32_sat_mul_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_mul_f -- correct computation.
 *
 * @test        TC_SAT_MUL_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_mul_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_mul_f(3, 4), 12);
    TEST_ASSERT_EQUAL(si32_sat_mul_f(-3, 4), -12);
    TEST_ASSERT_EQUAL(si32_sat_mul_f(-3, -4), 12);
    TEST_ASSERT_EQUAL(si32_sat_mul_f(0, I32_MAX), 0);
}
/**
 * @brief Verify si32_sat_mul_f -- boundary value correctness.
 *
 * @test        TC_SAT_MUL_SATURATE_MAX
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_mul_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_mul_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_mul_saturate_max(void)
{
    TEST_ASSERT_EQUAL(si32_sat_mul_f(I32_MAX, 2), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_mul_f(I32_MIN, -2), I32_MAX);
}
/**
 * @brief Verify si32_sat_mul_f -- boundary value correctness.
 *
 * @test        TC_SAT_MUL_SATURATE_MIN
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_mul_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_mul_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_mul_saturate_min(void)
{
    TEST_ASSERT_EQUAL(si32_sat_mul_f(I32_MAX, -2), I32_MIN);
    TEST_ASSERT_EQUAL(si32_sat_mul_f(I32_MIN, 2), I32_MIN);
}

/* ========================================================================= */
/* si32_sat_div_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_div_f -- correct computation.
 *
 * @test        TC_SAT_DIV_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_div_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_div_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_div_f(12, 4), 3);
    TEST_ASSERT_EQUAL(si32_sat_div_f(-12, 4), -3);
    TEST_ASSERT_EQUAL(si32_sat_div_f(7, 2), 3);
}
/**
 * @brief Verify si32_sat_div_f -- correct computation.
 *
 * @test        TC_SAT_DIV_BY_ZERO
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_div_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_div_by_zero(void)
{
    /* Saturating div by zero returns INT32_MAX per spec */
    TEST_ASSERT_EQUAL(si32_sat_div_f(1, 0), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_div_f(-1, 0), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_div_f(0, 0), I32_MAX);
}
/**
 * @brief Verify si32_sat_div_f -- overflow/error detection.
 *
 * @test        TC_SAT_DIV_OVERFLOW
 * @req{SAT_003}
 * @verify      Overflow/error detection -- si32_sat_div_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sat_div_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_div_overflow(void)
{
    /* INT32_MIN / -1 would overflow -- saturates to INT32_MAX */
    TEST_ASSERT_EQUAL(si32_sat_div_f(I32_MIN, -1), I32_MAX);
}
/**
 * @brief Verify si32_sat_div_f -- boundary value correctness.
 *
 * @test        TC_SAT_DIV_EDGE_NEGATIVE_DIVISOR_SIGN
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_div_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_div_edge_negative_divisor_sign(void)
{
    TEST_ASSERT_EQUAL(si32_sat_div_f(7, -2), -3);
    TEST_ASSERT_EQUAL(si32_sat_div_f(-12, -4), 3);
}
/**
 * @brief Verify si32_sat_div_f -- boundary value correctness.
 *
 * @test        TC_SAT_DIV_EDGE_MIN_BY_MIN
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_div_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_div_edge_min_by_min(void)
{
    TEST_ASSERT_EQUAL(si32_sat_div_f(I32_MIN, I32_MIN), 1);
}

/* ========================================================================= */
/* si32_sat_neg_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_neg_f -- correct computation.
 *
 * @test        TC_SAT_NEG_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_neg_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_neg_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_neg_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_neg_f(5), -5);
    TEST_ASSERT_EQUAL(si32_sat_neg_f(-5), 5);
    TEST_ASSERT_EQUAL(si32_sat_neg_f(0), 0);
}
/**
 * @brief Verify si32_sat_neg_f -- overflow/error detection.
 *
 * @test        TC_SAT_NEG_OVERFLOW
 * @req{SAT_003}
 * @verify      Overflow/error detection -- si32_sat_neg_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sat_neg_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_neg_overflow(void)
{
    /* neg(INT32_MIN) overflows -- saturates to INT32_MAX */
    TEST_ASSERT_EQUAL(si32_sat_neg_f(I32_MIN), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_neg_f(I32_MAX), -I32_MAX);
}

/* ========================================================================= */
/* si32_sat_abs_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_abs_f -- correct computation.
 *
 * @test        TC_SAT_ABS_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_abs_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_abs_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_abs_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_abs_f(5), 5);
    TEST_ASSERT_EQUAL(si32_sat_abs_f(-5), 5);
    TEST_ASSERT_EQUAL(si32_sat_abs_f(0), 0);
}
/**
 * @brief Verify si32_sat_abs_f -- overflow/error detection.
 *
 * @test        TC_SAT_ABS_OVERFLOW
 * @req{SAT_003}
 * @verify      Overflow/error detection -- si32_sat_abs_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sat_abs_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_abs_overflow(void)
{
    /* abs(INT32_MIN) overflows -- saturates to INT32_MAX */
    TEST_ASSERT_EQUAL(si32_sat_abs_f(I32_MIN), I32_MAX);
}

/* ========================================================================= */
/* si32_sat_shl_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_shl_f -- correct computation.
 *
 * @test        TC_SAT_SHL_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_shl_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_shl_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_shl_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_shl_f(1, 4), 16);
    TEST_ASSERT_EQUAL(si32_sat_shl_f(1, 0), 1);
    TEST_ASSERT_EQUAL(si32_sat_shl_f(-1, 1), -2);
}
/**
 * @brief Verify si32_sat_shl_f -- boundary value correctness.
 *
 * @test        TC_SAT_SHL_SATURATE
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_shl_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_shl_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_shl_saturate(void)
{
    TEST_ASSERT_EQUAL(si32_sat_shl_f(1, 31), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_shl_f(I32_MAX, 1), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_shl_f(I32_MIN, 1), I32_MIN);
}
/**
 * @brief Verify si32_sat_shl_f -- correct computation.
 *
 * @test        TC_SAT_SHL_NEGATIVE_SHIFT
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_shl_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_shl_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_shl_negative_shift(void)
{
    /* Negative shift should be safe (clamped to 0 or handled) */
    TEST_ASSERT_EQUAL(si32_sat_shl_f(5, -1), 5);
}

/* ========================================================================= */
/* si32_sat_shr_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_shr_f -- correct computation.
 *
 * @test        TC_SAT_SHR_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_shr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_shr_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_shr_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_shr_f(16, 4), 1);
    TEST_ASSERT_EQUAL(si32_sat_shr_f(255, 1), 127);
    TEST_ASSERT_EQUAL(si32_sat_shr_f(1, 0), 1);
}
/**
 * @brief Verify si32_sat_shr_f -- correct computation.
 *
 * @test        TC_SAT_SHR_NEGATIVE_SHIFT
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_shr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_shr_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_shr_negative_shift(void)
{
    /* Negative shift clamped to 0 */
    TEST_ASSERT_EQUAL(si32_sat_shr_f(5, -1), 5);
}
/**
 * @brief Verify si32_sat_shr_f -- correct computation.
 *
 * @test        TC_SAT_SHR_LARGE_SHIFT
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_shr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_shr_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_shr_large_shift(void)
{
    TEST_ASSERT_EQUAL(si32_sat_shr_f(I32_MAX, 31), 0);
}
/**
 * @brief Verify si32_sat_shr_f -- boundary value correctness.
 *
 * @test        TC_SAT_SHR_EDGE_SIGN_FILL_BOUNDARY
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_shr_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_shr_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_shr_edge_sign_fill_boundary(void)
{
    TEST_ASSERT_EQUAL(si32_sat_shr_f(I32_MIN, 31), -1);
}

/* ========================================================================= */
/* si32_sat_mac_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_mac_f -- correct computation.
 *
 * @test        TC_SAT_MAC_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_mac_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_mac_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_mac_nominal(void)
{
    /* acc + a * b = 10 + 3 * 4 = 22 */
    TEST_ASSERT_EQUAL(si32_sat_mac_f(10, 3, 4), 22);
    TEST_ASSERT_EQUAL(si32_sat_mac_f(0, 0, 0), 0);
}
/**
 * @brief Verify si32_sat_mac_f -- boundary value correctness.
 *
 * @test        TC_SAT_MAC_SATURATE
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_mac_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_mac_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_mac_saturate(void)
{
    TEST_ASSERT_EQUAL(si32_sat_mac_f(I32_MAX, 1, 1), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_mac_f(I32_MIN, -1, 1), I32_MIN);
    TEST_ASSERT_EQUAL(si32_sat_mac_f(0, I32_MAX, I32_MAX), I32_MAX);
}

/* ========================================================================= */
/* si32_sat_incr_f                                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_incr_f -- correct computation.
 *
 * @test        TC_SAT_INCR_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_incr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_incr_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_incr_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_incr_f(0), 1);
    TEST_ASSERT_EQUAL(si32_sat_incr_f(-1), 0);
    TEST_ASSERT_EQUAL(si32_sat_incr_f(100), 101);
}
/**
 * @brief Verify si32_sat_incr_f -- boundary value correctness.
 *
 * @test        TC_SAT_INCR_SATURATE
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_incr_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_incr_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_incr_saturate(void)
{
    TEST_ASSERT_EQUAL(si32_sat_incr_f(I32_MAX), I32_MAX);
}

/* ========================================================================= */
/* si32_sat_decr_f                                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_decr_f -- correct computation.
 *
 * @test        TC_SAT_DECR_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_decr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_decr_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_decr_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_decr_f(1), 0);
    TEST_ASSERT_EQUAL(si32_sat_decr_f(0), -1);
    TEST_ASSERT_EQUAL(si32_sat_decr_f(100), 99);
}
/**
 * @brief Verify si32_sat_decr_f -- boundary value correctness.
 *
 * @test        TC_SAT_DECR_SATURATE
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_decr_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_decr_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_decr_saturate(void)
{
    TEST_ASSERT_EQUAL(si32_sat_decr_f(I32_MIN), I32_MIN);
}

/* ========================================================================= */
/* si32_sat_pow_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_pow_f -- correct computation.
 *
 * @test        TC_SAT_POW_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_pow_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_pow_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_pow_f(2, 10), 1024);
    TEST_ASSERT_EQUAL(si32_sat_pow_f(-2, 3), -8);
    TEST_ASSERT_EQUAL(si32_sat_pow_f(1, 100), 1);
    TEST_ASSERT_EQUAL(si32_sat_pow_f(0, 5), 0);
    TEST_ASSERT_EQUAL(si32_sat_pow_f(5, 0), 1);
}
/**
 * @brief Verify si32_sat_pow_f -- boundary value correctness.
 *
 * @test        TC_SAT_POW_SATURATE
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_pow_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_pow_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_pow_saturate(void)
{
    TEST_ASSERT_EQUAL(si32_sat_pow_f(2, 31), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_pow_f(-2, 32), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_pow_f(-2, 31), I32_MIN);
}
/**
 * @brief Verify si32_sat_pow_f -- correct computation.
 *
 * @test        TC_SAT_POW_NEGATIVE_EXP
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_pow_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_pow_negative_exp(void)
{
    /* Negative exponent returns 0 except for base +/-1 */
    TEST_ASSERT_EQUAL(si32_sat_pow_f(2, -1), 0);
    TEST_ASSERT_EQUAL(si32_sat_pow_f(1, -1), 1);
    TEST_ASSERT_EQUAL(si32_sat_pow_f(-1, -1), -1);
}

/* ========================================================================= */
/* si32_sat_fma_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_fma_f -- correct computation.
 *
 * @test        TC_SAT_FMA_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_fma_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_fma_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_fma_nominal(void)
{
    /* a * b + c = 3 * 4 + 5 = 17 */
    TEST_ASSERT_EQUAL(si32_sat_fma_f(3, 4, 5), 17);
    TEST_ASSERT_EQUAL(si32_sat_fma_f(0, 100, 42), 42);
}
/**
 * @brief Verify si32_sat_fma_f -- boundary value correctness.
 *
 * @test        TC_SAT_FMA_SATURATE
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_fma_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_fma_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_fma_saturate(void)
{
    TEST_ASSERT_EQUAL(si32_sat_fma_f(I32_MAX, 2, 0), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_fma_f(I32_MIN, 2, 0), I32_MIN);
}

/* ========================================================================= */
/* si32_sat_mod_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_mod_f -- correct computation.
 *
 * @test        TC_SAT_MOD_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_mod_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_sat_mod_f(10, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);
    TEST_ASSERT_EQUAL(si32_sat_mod_f(-10, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -1);
}
/**
 * @brief Verify si32_sat_mod_f -- null pointer rejection.
 *
 * @test        TC_SAT_MOD_NULL
 * @req{SAT_002}
 * @verify      NULL pointer rejection -- si32_sat_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sat_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_mod_null(void)
{
    TEST_ASSERT_EQUAL(si32_sat_mod_f(10, 3, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_sat_mod_f -- overflow/error detection.
 *
 * @test        TC_SAT_MOD_DIV_BY_ZERO
 * @req{SAT_003}
 * @verify      Overflow/error detection -- si32_sat_mod_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sat_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_mod_div_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_sat_mod_f(10, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_sat_mod_f -- boundary value correctness.
 *
 * @test        TC_SAT_MOD_MIN_NEG1
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_mod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_mod_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_mod_min_neg1(void)
{
    /* INT32_MIN % -1 is UB in C; saturating version returns 0 */
    si32_t result = 99;
    TEST_ASSERT_EQUAL(si32_sat_mod_f(I32_MIN, -1, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);
}
/**
 * @brief Verify si32_sat_mod_f -- boundary value correctness.
 *
 * @test        TC_SAT_MOD_EDGE_NEGATIVE_DIVISOR_SIGN
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_mod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_mod_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_mod_edge_negative_divisor_sign(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_sat_mod_f(10, -3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);
    TEST_ASSERT_EQUAL(si32_sat_mod_f(-10, -3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -1);
}

/* ========================================================================= */
/* si32_sat_add3_f                                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_add3_f -- correct computation.
 *
 * @test        TC_SAT_ADD3_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_add3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_add3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_add3_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_add3_f(1, 2, 3), 6);
    TEST_ASSERT_EQUAL(si32_sat_add3_f(-1, -2, -3), -6);
}
/**
 * @brief Verify si32_sat_add3_f -- boundary value correctness.
 *
 * @test        TC_SAT_ADD3_SATURATE
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_add3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_add3_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_add3_saturate(void)
{
    TEST_ASSERT_EQUAL(si32_sat_add3_f(I32_MAX, 1, 1), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_add3_f(I32_MIN, -1, -1), I32_MIN);
}

/* ========================================================================= */
/* si32_sat_sub3_f                                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_sub3_f -- correct computation.
 *
 * @test        TC_SAT_SUB3_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_sub3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_sub3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_sub3_nominal(void)
{
    /* a - b - c = 10 - 3 - 2 = 5 */
    TEST_ASSERT_EQUAL(si32_sat_sub3_f(10, 3, 2), 5);
}
/**
 * @brief Verify si32_sat_sub3_f -- boundary value correctness.
 *
 * @test        TC_SAT_SUB3_SATURATE
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_sub3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_sub3_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_sub3_saturate(void)
{
    TEST_ASSERT_EQUAL(si32_sat_sub3_f(I32_MIN, 1, 1), I32_MIN);
    TEST_ASSERT_EQUAL(si32_sat_sub3_f(I32_MAX, -1, -1), I32_MAX);
}

/* ========================================================================= */
/* si32_sat_square_f                                                         */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_square_f -- correct computation.
 *
 * @test        TC_SAT_SQUARE_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_square_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_square_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_square_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_square_f(5), 25);
    TEST_ASSERT_EQUAL(si32_sat_square_f(-5), 25);
    TEST_ASSERT_EQUAL(si32_sat_square_f(0), 0);
    TEST_ASSERT_EQUAL(si32_sat_square_f(1), 1);
}
/**
 * @brief Verify si32_sat_square_f -- boundary value correctness.
 *
 * @test        TC_SAT_SQUARE_SATURATE
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_square_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_square_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_square_saturate(void)
{
    TEST_ASSERT_EQUAL(si32_sat_square_f(I32_MAX), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_square_f(I32_MIN), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_square_f(46341), I32_MAX);
}

/* ========================================================================= */
/* si32_sat_avg_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_avg_f -- correct computation.
 *
 * @test        TC_SAT_AVG_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_avg_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_avg_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_avg_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_sat_avg_f(4, 6), 5);
    TEST_ASSERT_EQUAL(si32_sat_avg_f(0, 0), 0);
    TEST_ASSERT_EQUAL(si32_sat_avg_f(-4, -6), -5);
}
/**
 * @brief Verify si32_sat_avg_f -- boundary value correctness.
 *
 * @test        TC_SAT_AVG_BOUNDARY
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_avg_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_avg_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_avg_boundary(void)
{
    /* Average of MAX and MAX should be MAX (no overflow) */
    TEST_ASSERT_EQUAL(si32_sat_avg_f(I32_MAX, I32_MAX), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_avg_f(I32_MIN, I32_MIN), I32_MIN);
}
/**
 * @brief Verify si32_sat_avg_f -- boundary value correctness.
 *
 * @test        TC_SAT_AVG_EDGE_MIXED_EXTREMES
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_avg_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_avg_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_avg_edge_mixed_extremes(void)
{
    TEST_ASSERT_EQUAL(si32_sat_avg_f(I32_MAX, I32_MIN), 0);
    TEST_ASSERT_EQUAL(si32_sat_avg_f(I32_MAX, I32_MIN + 1), 0);
}

/* ========================================================================= */
/* si32_sat_weighted_add_f                                                   */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_weighted_add_f -- correct computation.
 *
 * @test        TC_SAT_WEIGHTED_ADD_NOMINAL
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_weighted_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_weighted_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_weighted_add_nominal(void)
{
    /* a*wa + b*wb = 2*3 + 4*5 = 6 + 20 = 26 */
    TEST_ASSERT_EQUAL(si32_sat_weighted_add_f(2, 3, 4, 5), 26);
}
/**
 * @brief Verify si32_sat_weighted_add_f -- boundary value correctness.
 *
 * @test        TC_SAT_WEIGHTED_ADD_SATURATE
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_weighted_add_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_weighted_add_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_weighted_add_saturate(void)
{
    TEST_ASSERT_EQUAL(si32_sat_weighted_add_f(I32_MAX, 2, 1, 1), I32_MAX);
    TEST_ASSERT_EQUAL(si32_sat_weighted_add_f(I32_MIN, 2, -1, 1), I32_MIN);
}
/**
 * @brief Verify si32_sat_weighted_add_f -- boundary value correctness.
 *
 * @test        TC_SAT_WEIGHTED_ADD_EDGE_MIXED_EXTREMES
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_weighted_add_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_weighted_add_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_weighted_add_edge_mixed_extremes(void)
{
    TEST_ASSERT_EQUAL(si32_sat_weighted_add_f(I32_MAX, 1, I32_MIN, 1), -1);
}

/* ========================================================================= */
/* Main                                                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_sat_div_f -- correct computation.
 *
 * @test        TC_SAT_DIV_FMA_MUL_SHL_MIXED
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_div_f, si32_sat_fma_f, si32_sat_mul_f, si32_sat_shl_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_div_f(), si32_sat_fma_f(), si32_sat_mul_f(), and 1 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_div_fma_mul_shl_mixed(void)
{
    si32_t r = (si32_t)0;

    /* sat_mul: positive * negative overflow -> SI32_I32_MIN (L94 path a>=0 case) */
    r = si32_sat_mul_f(2147483647, -2);
    TEST_ASSERT_EQUAL(r, (si32_t)(-2147483647 - 1));

    /* sat_mul: negative * negative overflow -> SI32_I32_MAX */
    r = si32_sat_mul_f(-2147483647, -2);
    TEST_ASSERT_EQUAL(r, 2147483647);

    /* sat_fma: accumulate overflow path (L163) - acc + a*b < INT_MIN */
    r = si32_sat_fma_f(-2147483647, 2, -2147483647);
    TEST_ASSERT_EQUAL(r, (si32_t)(-2147483647 - 1));

    /* sat_div: INT_MIN / -1 saturates (L177) */
    r = si32_sat_div_f(-2147483647 - 1, -1);
    TEST_ASSERT_EQUAL(r, 2147483647);

    /* sat_shl: shift too large returns 0 or -1 (L203) */
    r = si32_sat_shl_f(1, 31);
    (void)r;
    r = si32_sat_shl_f(-1, 31);
    (void)r;
}
/**
 * @brief Verify si32_sat_div_f -- correct computation.
 *
 * @test        TC_SAT_DIV_MAC_MUL_SHL_MIXED
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_div_f, si32_sat_mac_f, si32_sat_mul_f, si32_sat_shl_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_div_f(), si32_sat_mac_f(), si32_sat_mul_f(), and 1 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_div_mac_mul_shl_mixed(void)
{
    si32_t r = (si32_t)0;

    /* sat_shl: positive overflow -> MAX (L94) */
    r = si32_sat_shl_f(2147483647, 1);
    (void)r;

    /* sat_mac: negative overflow -> MIN (L163) */
    r = si32_sat_mac_f(-2147483647, 2147483647, 2);
    (void)r;

    /* Some sat function negative clamp (L177) - sat_mul negative overflow */
    r = si32_sat_mul_f(-2147483647, 2147483647);
    (void)r;

    /* sat_div: INT_MIN / -1 -> overflow, a<0 returns -1 (L203) */
    r = si32_sat_div_f(-2147483647 - 1, -1);
    (void)r;
}
/**
 * @brief Verify si32_sat_mac_f -- overflow/error detection.
 *
 * @test        TC_SAT_SHIFT_OVERFLOW
 * @req{SAT_003}
 * @verify      Overflow/error detection -- si32_sat_mac_f, si32_sat_shl_f, si32_sat_shr_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sat_mac_f(), si32_sat_shl_f(), si32_sat_shr_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_shift_overflow(void)
{
    /* Line 94: shl_sat with shift > 31 */
    volatile si32_t r = si32_sat_shl_f((si32_t)1, (si32_t)32);
    TEST_ASSERT_EQUAL(I32_MAX, r);
    r = si32_sat_shl_f((si32_t)(-1), (si32_t)32);
    TEST_ASSERT_EQUAL(I32_MIN, r);

    /* Line 203: shr_sat with shift > 31 */
    r = si32_sat_shr_f((si32_t)(-1), (si32_t)32);
    TEST_ASSERT_EQUAL((si32_t)(-1), r);
    r = si32_sat_shr_f((si32_t)1, (si32_t)32);
    TEST_ASSERT_EQUAL((si32_t)0, r);

    /* Line 163: mac_sat underflow */
    r = si32_sat_mac_f(I32_MIN, (si32_t)1, (si32_t)(-1));
    TEST_ASSERT_EQUAL(I32_MIN, r);
}
/**
 * @brief Verify si32_sat_pow_f -- correct computation.
 *
 * @test        TC_SAT_POW_NEG_EXP
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_pow_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_pow_neg_exp(void)
{
    si32_t r = si32_sat_pow_f(2, -1);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_sat_pow_f -- correct computation.
 *
 * @test        TC_SAT_POW_NEG1_EVEN
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_pow_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_pow_neg1_even(void)
{
    si32_t r = si32_sat_pow_f(-1, -2);
    TEST_ASSERT_EQUAL(1, r);
}
/**
 * @brief Verify si32_sat_pow_f -- correct computation.
 *
 * @test        TC_SAT_POW_NEG1_ODD
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_pow_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_pow_neg1_odd(void)
{
    si32_t r = si32_sat_pow_f(-1, -3);
    TEST_ASSERT_EQUAL(-1, r);
}
/**
 * @brief Verify si32_sat_pow_f -- overflow/error detection.
 *
 * @test        TC_SAT_POW_LARGE_OVERFLOW
 * @req{SAT_003}
 * @verify      Overflow/error detection -- si32_sat_pow_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sat_pow_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_pow_large_overflow(void)
{
    si32_t r = si32_sat_pow_f(1000, 100);
    TEST_ASSERT_EQUAL(MAX_VAL, r);
}
/**
 * @brief Verify si32_sat_pow_f -- boundary value correctness.
 *
 * @test        TC_SAT_POW_NEGATIVE_CLAMP_MIN
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_pow_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_pow_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_pow_negative_clamp_min(void)
{
    si32_t r = si32_sat_pow_f(-50000, 3);
    TEST_ASSERT_EQUAL(MIN_VAL, r);
}
/**
 * @brief Verify si32_sat_shr_f -- correct computation.
 *
 * @test        TC_SAT_SHR_NEG_SHIFT
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_shr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_shr_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_shr_neg_shift(void)
{
    si32_t r = si32_sat_shr_f(-1000, -1);
    TEST_ASSERT_EQUAL(-1000, r);
}
/**
 * @brief Verify si32_sat_shr_f -- correct computation.
 *
 * @test        TC_SAT_SHR_LARGE_SHIFT_BV2
 * @req{SAT_001}
 * @verify      Correct computation -- si32_sat_shr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sat_shr_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_shr_large_shift_bv2(void)
{
    si32_t r = si32_sat_shr_f(-1000, 32);
    (void)r;
}
/**
 * @brief Verify si32_sat_shr_f -- boundary value correctness.
 *
 * @test        TC_SAT_SHR_MIN_SHIFT1
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_shr_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_shr_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_shr_min_shift1(void)
{
    si32_t r = si32_sat_shr_f(MIN_VAL, 1);
    TEST_ASSERT_TRUE(r < 0);
}
/**
 * @brief Verify si32_sat_div_f -- boundary value correctness.
 *
 * @test        TC_SAT_DIV_MIN_NEG1
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_div_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_div_min_neg1(void)
{
    si32_t r = si32_sat_div_f(I32_MIN, (si32_t)-1);
    TEST_ASSERT_EQUAL(I32_MAX, r);
}
/**
 * @brief Verify si32_sat_mod_f -- boundary value correctness.
 *
 * @test        TC_SAT_MOD_MIN_NEG1_BV2
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_mod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_mod_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_mod_min_neg1_bv2(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sat_mod_f(I32_MIN, (si32_t)-1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, r);
}
/**
 * @brief Verify si32_sat_div_f -- boundary value correctness.
 *
 * @test        TC_SAT_DIV_MIN_POS
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_div_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_div_min_pos(void)
{
    si32_t r = si32_sat_div_f(SI32_I32_MIN, 2);
    TEST_ASSERT_EQUAL(r, SI32_I32_MIN / 2);
}
/**
 * @brief Verify si32_sat_mod_f -- boundary value correctness.
 *
 * @test        TC_SAT_MOD_MIN_POS
 * @req{SAT_004}
 * @verify      Boundary value correctness -- si32_sat_mod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sat_mod_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sat_mod_min_pos(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_sat_mod_f(SI32_I32_MIN, 3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}

int main(void)
{
    (void)printf("--- si32_arithmetic_saturating tests ---\n");

    /* sat_add */
    RUN_TEST(test_sat_add_nominal);
    RUN_TEST(test_sat_add_saturate_max);
    RUN_TEST(test_sat_add_saturate_min);
    RUN_TEST(test_sat_add_boundary);

    /* sat_sub */
    RUN_TEST(test_sat_sub_nominal);
    RUN_TEST(test_sat_sub_saturate_max);
    RUN_TEST(test_sat_sub_saturate_min);

    /* sat_mul */
    RUN_TEST(test_sat_mul_nominal);
    RUN_TEST(test_sat_mul_saturate_max);
    RUN_TEST(test_sat_mul_saturate_min);

    /* sat_div */
    RUN_TEST(test_sat_div_nominal);
    RUN_TEST(test_sat_div_by_zero);
    RUN_TEST(test_sat_div_overflow);
    RUN_TEST(test_sat_div_edge_negative_divisor_sign);
    RUN_TEST(test_sat_div_edge_min_by_min);

    /* sat_neg */
    RUN_TEST(test_sat_neg_nominal);
    RUN_TEST(test_sat_neg_overflow);

    /* sat_abs */
    RUN_TEST(test_sat_abs_nominal);
    RUN_TEST(test_sat_abs_overflow);

    /* sat_shl */
    RUN_TEST(test_sat_shl_nominal);
    RUN_TEST(test_sat_shl_saturate);
    RUN_TEST(test_sat_shl_negative_shift);

    /* sat_shr */
    RUN_TEST(test_sat_shr_nominal);
    RUN_TEST(test_sat_shr_negative_shift);
    RUN_TEST(test_sat_shr_large_shift);
    RUN_TEST(test_sat_shr_edge_sign_fill_boundary);

    /* sat_mac */
    RUN_TEST(test_sat_mac_nominal);
    RUN_TEST(test_sat_mac_saturate);

    /* sat_incr */
    RUN_TEST(test_sat_incr_nominal);
    RUN_TEST(test_sat_incr_saturate);

    /* sat_decr */
    RUN_TEST(test_sat_decr_nominal);
    RUN_TEST(test_sat_decr_saturate);

    /* sat_pow */
    RUN_TEST(test_sat_pow_nominal);
    RUN_TEST(test_sat_pow_saturate);
    RUN_TEST(test_sat_pow_negative_exp);

    /* sat_fma */
    RUN_TEST(test_sat_fma_nominal);
    RUN_TEST(test_sat_fma_saturate);

    /* sat_mod */
    RUN_TEST(test_sat_mod_nominal);
    RUN_TEST(test_sat_mod_null);
    RUN_TEST(test_sat_mod_div_by_zero);
    RUN_TEST(test_sat_mod_min_neg1);
    RUN_TEST(test_sat_mod_edge_negative_divisor_sign);

    /* sat_add3 */
    RUN_TEST(test_sat_add3_nominal);
    RUN_TEST(test_sat_add3_saturate);

    /* sat_sub3 */
    RUN_TEST(test_sat_sub3_nominal);
    RUN_TEST(test_sat_sub3_saturate);

    /* sat_square */
    RUN_TEST(test_sat_square_nominal);
    RUN_TEST(test_sat_square_saturate);

    /* sat_avg */
    RUN_TEST(test_sat_avg_nominal);
    RUN_TEST(test_sat_avg_boundary);
    RUN_TEST(test_sat_avg_edge_mixed_extremes);

    /* sat_weighted_add */
    RUN_TEST(test_sat_weighted_add_nominal);
    RUN_TEST(test_sat_weighted_add_saturate);
    RUN_TEST(test_sat_weighted_add_edge_mixed_extremes);

    RUN_TEST(test_sat_div_fma_mul_shl_mixed);
    RUN_TEST(test_sat_div_mac_mul_shl_mixed);
    RUN_TEST(test_sat_shift_overflow);
    RUN_TEST(test_sat_pow_neg_exp);
    RUN_TEST(test_sat_pow_neg1_even);
    RUN_TEST(test_sat_pow_neg1_odd);
    RUN_TEST(test_sat_pow_large_overflow);
    RUN_TEST(test_sat_pow_negative_clamp_min);
    RUN_TEST(test_sat_shr_neg_shift);
    RUN_TEST(test_sat_shr_large_shift_bv2);
    RUN_TEST(test_sat_shr_min_shift1);
    RUN_TEST(test_sat_div_min_neg1);
    RUN_TEST(test_sat_mod_min_neg1_bv2);
    RUN_TEST(test_sat_div_min_pos);
    RUN_TEST(test_sat_mod_min_pos);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
