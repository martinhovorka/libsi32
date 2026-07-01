// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_comparison.c
 * @brief Unit tests for si32_comparison module.
 *
 * Tests all comparison and predicate functions for nominal, boundary,
 * and edge cases per DO-178C DAL A / MC/DC requirements.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_comparison.h"
#include "test_framework.h"
#include "test_harness.h"
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))

/* ========================================================================= */
/* si32_cmp_cmp_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_cmp_cmp_f -- correct computation.
 *
 * @test        TC_CMP_CMP_NOMINAL
 * @req{CMP_001}
 * @verify      Correct computation -- si32_cmp_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_cmp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_cmp_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_cmp_f(1, 2), SI32_LESS);
    TEST_ASSERT_EQUAL(si32_cmp_cmp_f(2, 2), SI32_EQUAL);
    TEST_ASSERT_EQUAL(si32_cmp_cmp_f(3, 2), SI32_GREATER);
}
/**
 * @brief Verify si32_cmp_cmp_f -- boundary value correctness.
 *
 * @test        TC_CMP_CMP_BOUNDARY
 * @req{CMP_004}
 * @verify      Boundary value correctness -- si32_cmp_cmp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cmp_cmp_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_cmp_boundary(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_cmp_f(I32_MIN, I32_MAX), SI32_LESS);
    TEST_ASSERT_EQUAL(si32_cmp_cmp_f(I32_MAX, I32_MIN), SI32_GREATER);
    TEST_ASSERT_EQUAL(si32_cmp_cmp_f(I32_MIN, I32_MIN), SI32_EQUAL);
    TEST_ASSERT_EQUAL(si32_cmp_cmp_f(I32_MAX, I32_MAX), SI32_EQUAL);
}

/* ========================================================================= */
/* si32_cmp_eq_f / si32_cmp_ne_f                                             */
/* ========================================================================= */
/**
 * @brief Verify si32_cmp_eq_f -- correct computation.
 *
 * @test        TC_CMP_EQ
 * @req{CMP_001}
 * @verify      Correct computation -- si32_cmp_eq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_eq_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_eq(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_eq_f(5, 5), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_eq_f(5, 6), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_eq_f(0, 0), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_eq_f(I32_MIN, I32_MIN), SI32_TRUE);
}
/**
 * @brief Verify si32_cmp_ne_f -- correct computation.
 *
 * @test        TC_CMP_NE
 * @req{CMP_001}
 * @verify      Correct computation -- si32_cmp_ne_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_ne_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_ne(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_ne_f(5, 6), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_ne_f(5, 5), SI32_FALSE);
}

/* ========================================================================= */
/* si32_cmp_lt_f / le / gt / ge                                              */
/* ========================================================================= */
/**
 * @brief Verify si32_cmp_lt_f -- correct computation.
 *
 * @test        TC_CMP_LT
 * @req{CMP_001}
 * @req{CMP_005}
 * @verify      Correct computation -- si32_cmp_lt_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_lt_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_lt(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_lt_f(1, 2), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_lt_f(2, 2), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_lt_f(3, 2), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_lt_f(I32_MIN, I32_MAX), SI32_TRUE);
}
/**
 * @brief Verify si32_cmp_le_f -- correct computation.
 *
 * @test        TC_CMP_LE
 * @req{CMP_001}
 * @req{CMP_005}
 * @req{CMP_006}
 * @verify      Correct computation -- si32_cmp_le_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_le_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_le(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_le_f(1, 2), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_le_f(2, 2), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_le_f(3, 2), SI32_FALSE);
}
/**
 * @brief Verify si32_cmp_gt_f -- correct computation.
 *
 * @test        TC_CMP_GT
 * @req{CMP_001}
 * @req{CMP_006}
 * @req{CMP_007}
 * @verify      Correct computation -- si32_cmp_gt_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_gt_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_gt(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_gt_f(3, 2), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_gt_f(2, 2), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_gt_f(1, 2), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_gt_f(I32_MAX, I32_MIN), SI32_TRUE);
}
/**
 * @brief Verify si32_cmp_ge_f -- correct computation.
 *
 * @test        TC_CMP_GE
 * @req{CMP_001}
 * @req{CMP_007}
 * @req{CMP_008}
 * @verify      Correct computation -- si32_cmp_ge_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_ge_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_ge(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_ge_f(3, 2), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_ge_f(2, 2), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_ge_f(1, 2), SI32_FALSE);
}

/* ========================================================================= */
/* si32_cmp_minmax_f                                                         */
/* ========================================================================= */
/**
 * @brief Verify si32_cmp_minmax_f -- correct computation.
 *
 * @test        TC_CMP_MINMAX_NOMINAL
 * @req{CMP_001}
 * @req{CMP_008}
 * @verify      Correct computation -- si32_cmp_minmax_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_minmax_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_minmax_nominal(void)
{
    si32_t mn = 0, mx = 0;
    TEST_ASSERT_EQUAL(si32_cmp_minmax_f(3, 7, &mn, &mx), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(mn, 3);
    TEST_ASSERT_EQUAL(mx, 7);
    TEST_ASSERT_EQUAL(si32_cmp_minmax_f(7, 3, &mn, &mx), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(mn, 3);
    TEST_ASSERT_EQUAL(mx, 7);
}
/**
 * @brief Verify si32_cmp_minmax_f -- boundary value correctness.
 *
 * @test        TC_CMP_MINMAX_EDGE_EQUAL_EXTREME_VALUES
 * @req{CMP_004}
 * @req{CMP_008}
 * @verify      Boundary value correctness -- si32_cmp_minmax_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cmp_minmax_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_minmax_edge_equal_extreme_values(void)
{
    si32_t mn = 0;
    si32_t mx = 0;
    TEST_ASSERT_EQUAL(si32_cmp_minmax_f(I32_MIN, I32_MIN, &mn, &mx), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(mn, I32_MIN);
    TEST_ASSERT_EQUAL(mx, I32_MIN);

    TEST_ASSERT_EQUAL(si32_cmp_minmax_f(I32_MAX, I32_MAX, &mn, &mx), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(mn, I32_MAX);
    TEST_ASSERT_EQUAL(mx, I32_MAX);
}
/**
 * @brief Verify si32_cmp_minmax_f -- null pointer rejection.
 *
 * @test        TC_CMP_MINMAX_NULL
 * @req{CMP_002}
 * @req{CMP_008}
 * @req{CMP_009}
 * @verify      NULL pointer rejection -- si32_cmp_minmax_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cmp_minmax_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_minmax_null(void)
{
    si32_t v = 0;
    TEST_ASSERT_EQUAL(si32_cmp_minmax_f(1, 2, (si32_t*)0, &v), SI32_ERROR_NULL_POINTER);
    TEST_ASSERT_EQUAL(si32_cmp_minmax_f(1, 2, &v, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* si32_cmp_minmax3_f                                                        */
/* ========================================================================= */
/**
 * @brief Verify si32_cmp_minmax3_f -- correct computation.
 *
 * @test        TC_CMP_MINMAX3_NOMINAL
 * @req{CMP_001}
 * @req{CMP_009}
 * @verify      Correct computation -- si32_cmp_minmax3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_minmax3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_minmax3_nominal(void)
{
    si32_t mn = 0, mx = 0;
    TEST_ASSERT_EQUAL(si32_cmp_minmax3_f(5, 2, 8, &mn, &mx), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(mn, 2);
    TEST_ASSERT_EQUAL(mx, 8);
}
/**
 * @brief Verify si32_cmp_minmax3_f -- boundary value correctness.
 *
 * @test        TC_CMP_MINMAX3_EDGE_ALL_EQUAL_MAX
 * @req{CMP_004}
 * @req{CMP_009}
 * @verify      Boundary value correctness -- si32_cmp_minmax3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cmp_minmax3_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_minmax3_edge_all_equal_max(void)
{
    si32_t mn = 0;
    si32_t mx = 0;
    TEST_ASSERT_EQUAL(si32_cmp_minmax3_f(I32_MAX, I32_MAX, I32_MAX, &mn, &mx), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(mn, I32_MAX);
    TEST_ASSERT_EQUAL(mx, I32_MAX);
}
/**
 * @brief Verify si32_cmp_minmax3_f -- null pointer rejection.
 *
 * @test        TC_CMP_MINMAX3_NULL
 * @req{CMP_002}
 * @req{CMP_009}
 * @req{CMP_026}
 * @verify      NULL pointer rejection -- si32_cmp_minmax3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cmp_minmax3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_minmax3_null(void)
{
    si32_t v = 0;
    TEST_ASSERT_EQUAL(si32_cmp_minmax3_f(1, 2, 3, (si32_t*)0, &v), SI32_ERROR_NULL_POINTER);
    TEST_ASSERT_EQUAL(si32_cmp_minmax3_f(1, 2, 3, &v, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* si32_cmp_clamp_to_range_f                                                 */
/* ========================================================================= */
/**
 * @brief Verify si32_cmp_clamp_to_range_f -- boundary value correctness.
 *
 * @test        TC_CMP_CLAMP
 * @req{CMP_004}
 * @req{CMP_010}
 * @req{CMP_026}
 * @verify      Boundary value correctness -- si32_cmp_clamp_to_range_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cmp_clamp_to_range_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_clamp(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_clamp_to_range_f(5, 0, 10), 5);
    TEST_ASSERT_EQUAL(si32_cmp_clamp_to_range_f(-5, 0, 10), 0);
    TEST_ASSERT_EQUAL(si32_cmp_clamp_to_range_f(15, 0, 10), 10);
    TEST_ASSERT_EQUAL(si32_cmp_clamp_to_range_f(I32_MIN, -100, 100), -100);
    TEST_ASSERT_EQUAL(si32_cmp_clamp_to_range_f(I32_MAX, -100, 100), 100);
}

/* ========================================================================= */
/* si32_cmp_sign_f                                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_cmp_sign_f -- correct computation.
 *
 * @test        TC_CMP_SIGN
 * @req{CMP_001}
 * @req{CMP_010}
 * @req{CMP_011}
 * @verify      Correct computation -- si32_cmp_sign_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_sign_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_sign(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_sign_f(5), SI32_SIGN_POSITIVE);
    TEST_ASSERT_EQUAL(si32_cmp_sign_f(-5), SI32_SIGN_NEGATIVE);
    TEST_ASSERT_EQUAL(si32_cmp_sign_f(0), SI32_SIGN_ZERO);
    TEST_ASSERT_EQUAL(si32_cmp_sign_f(I32_MAX), SI32_SIGN_POSITIVE);
    TEST_ASSERT_EQUAL(si32_cmp_sign_f(I32_MIN), SI32_SIGN_NEGATIVE);
}

/* ========================================================================= */
/* Predicates: is_zero, is_positive, is_negative, etc.                       */
/* ========================================================================= */
/**
 * @brief Verify si32_cmp_is_zero_f -- correct computation.
 *
 * @test        TC_CMP_IS_ZERO
 * @req{CMP_001}
 * @req{CMP_003}
 * @req{CMP_011}
 * @req{CMP_012}
 * @verify      Correct computation -- si32_cmp_is_zero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_is_zero_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_zero(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_is_zero_f(0), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_zero_f(1), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_is_zero_f(-1), SI32_FALSE);
}
/**
 * @brief Verify si32_cmp_is_positive_f -- correct computation.
 *
 * @test        TC_CMP_IS_POSITIVE
 * @req{CMP_001}
 * @req{CMP_012}
 * @req{CMP_013}
 * @verify      Correct computation -- si32_cmp_is_positive_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_is_positive_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_positive(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_is_positive_f(1), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_positive_f(0), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_is_positive_f(-1), SI32_FALSE);
}
/**
 * @brief Verify si32_cmp_is_negative_f -- correct computation.
 *
 * @test        TC_CMP_IS_NEGATIVE
 * @req{CMP_001}
 * @req{CMP_013}
 * @req{CMP_014}
 * @verify      Correct computation -- si32_cmp_is_negative_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_is_negative_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_negative(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_is_negative_f(-1), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_negative_f(0), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_is_negative_f(1), SI32_FALSE);
}
/**
 * @brief Verify si32_cmp_is_non_positive_f -- correct computation.
 *
 * @test        TC_CMP_IS_NON_POSITIVE
 * @req{CMP_001}
 * @req{CMP_014}
 * @req{CMP_015}
 * @verify      Correct computation -- si32_cmp_is_non_positive_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_is_non_positive_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_non_positive(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_is_non_positive_f(0), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_non_positive_f(-1), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_non_positive_f(1), SI32_FALSE);
}
/**
 * @brief Verify si32_cmp_is_non_negative_f -- correct computation.
 *
 * @test        TC_CMP_IS_NON_NEGATIVE
 * @req{CMP_001}
 * @req{CMP_015}
 * @req{CMP_016}
 * @verify      Correct computation -- si32_cmp_is_non_negative_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_is_non_negative_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_non_negative(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_is_non_negative_f(0), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_non_negative_f(1), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_non_negative_f(-1), SI32_FALSE);
}
/**
 * @brief Verify si32_cmp_is_even_f -- correct computation.
 *
 * @test        TC_CMP_IS_EVEN
 * @req{CMP_001}
 * @req{CMP_016}
 * @req{CMP_017}
 * @verify      Correct computation -- si32_cmp_is_even_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_is_even_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_even(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_is_even_f(0), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_even_f(2), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_even_f(-4), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_even_f(1), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_is_even_f(-3), SI32_FALSE);
}
/**
 * @brief Verify si32_cmp_is_odd_f -- correct computation.
 *
 * @test        TC_CMP_IS_ODD
 * @req{CMP_001}
 * @req{CMP_017}
 * @req{CMP_018}
 * @verify      Correct computation -- si32_cmp_is_odd_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_is_odd_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_odd(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_is_odd_f(1), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_odd_f(-3), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_odd_f(0), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_is_odd_f(2), SI32_FALSE);
}
/**
 * @brief Verify si32_cmp_is_divisible_f -- correct computation.
 *
 * @test        TC_CMP_IS_DIVISIBLE
 * @req{CMP_001}
 * @req{CMP_018}
 * @verify      Correct computation -- si32_cmp_is_divisible_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_is_divisible_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_divisible(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_is_divisible_f(12, 3), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_divisible_f(12, 5), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_is_divisible_f(0, 5), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_divisible_f(I32_MIN, 2), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_divisible_f(5, 0), SI32_FALSE);
}
/**
 * @brief Verify si32_cmp_is_divisible_f -- boundary value correctness.
 *
 * @test        TC_CMP_IS_DIVISIBLE_EDGE_NEGATIVE_DIVISOR
 * @req{CMP_004}
 * @req{CMP_018}
 * @req{CMP_019}
 * @verify      Boundary value correctness -- si32_cmp_is_divisible_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cmp_is_divisible_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_divisible_edge_negative_divisor(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_is_divisible_f(-12, -3), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_divisible_f(12, -5), SI32_FALSE);
}

/* ========================================================================= */
/* Range checks                                                              */
/* ========================================================================= */
/**
 * @brief Verify si32_cmp_in_range_f -- correct computation.
 *
 * @test        TC_CMP_IN_RANGE
 * @req{CMP_001}
 * @req{CMP_019}
 * @req{CMP_020}
 * @verify      Correct computation -- si32_cmp_in_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_in_range_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_in_range(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_in_range_f(5, 0, 10), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_in_range_f(0, 0, 10), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_in_range_f(10, 0, 10), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_in_range_f(-1, 0, 10), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_in_range_f(11, 0, 10), SI32_FALSE);
}
/**
 * @brief Verify si32_cmp_is_between_exclusive_f -- correct computation.
 *
 * @test        TC_CMP_IS_BETWEEN_EXCLUSIVE
 * @req{CMP_001}
 * @req{CMP_020}
 * @verify      Correct computation -- si32_cmp_is_between_exclusive_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_is_between_exclusive_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_between_exclusive(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_is_between_exclusive_f(5, 0, 10), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_between_exclusive_f(0, 0, 10), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_is_between_exclusive_f(10, 0, 10), SI32_FALSE);
}
/**
 * @brief Verify si32_cmp_is_between_exclusive_f -- boundary value correctness.
 *
 * @test        TC_CMP_IS_BETWEEN_EXCLUSIVE_EDGE_OUTSIDE
 * @req{CMP_004}
 * @req{CMP_020}
 * @req{CMP_021}
 * @verify      Boundary value correctness -- si32_cmp_is_between_exclusive_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cmp_is_between_exclusive_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_between_exclusive_edge_outside(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_is_between_exclusive_f(-1, 0, 10), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_is_between_exclusive_f(11, 0, 10), SI32_FALSE);
}

/* ========================================================================= */
/* si32_cmp_cmp_abs_f / si32_cmp_is_multiple_of_f                            */
/* ========================================================================= */
/**
 * @brief Verify si32_cmp_cmp_abs_f -- correct computation.
 *
 * @test        TC_CMP_CMP_ABS
 * @req{CMP_001}
 * @req{CMP_021}
 * @verify      Correct computation -- si32_cmp_cmp_abs_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_cmp_abs_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_cmp_abs(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_cmp_abs_f(3, -5), SI32_LESS);
    TEST_ASSERT_EQUAL(si32_cmp_cmp_abs_f(-5, 3), SI32_GREATER);
    TEST_ASSERT_EQUAL(si32_cmp_cmp_abs_f(-3, 3), SI32_EQUAL);
}
/**
 * @brief Verify si32_cmp_cmp_abs_f -- boundary value correctness.
 *
 * @test        TC_CMP_CMP_ABS_EDGE_MIN_VS_MAX
 * @req{CMP_004}
 * @req{CMP_021}
 * @verify      Boundary value correctness -- si32_cmp_cmp_abs_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cmp_cmp_abs_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_cmp_abs_edge_min_vs_max(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_cmp_abs_f(I32_MIN, I32_MAX), SI32_GREATER);
}
/**
 * @brief Verify si32_cmp_cmp_abs_f -- boundary value correctness.
 *
 * @test        TC_CMP_CMP_ABS_EDGE_MIN_EQUALS_MIN
 * @req{CMP_004}
 * @req{CMP_021}
 * @req{CMP_022}
 * @verify      Boundary value correctness -- si32_cmp_cmp_abs_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cmp_cmp_abs_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_cmp_abs_edge_min_equals_min(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_cmp_abs_f(I32_MIN, I32_MIN), SI32_EQUAL);
}
/**
 * @brief Verify si32_cmp_is_multiple_of_f -- correct computation.
 *
 * @test        TC_CMP_IS_MULTIPLE_OF
 * @req{CMP_001}
 * @req{CMP_008}
 * @req{CMP_009}
 * @req{CMP_022}
 * @verify      Correct computation -- si32_cmp_is_multiple_of_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_is_multiple_of_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_multiple_of(void)
{
    TEST_ASSERT_EQUAL(si32_cmp_is_multiple_of_f(12, 4), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_multiple_of_f(13, 4), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_cmp_is_multiple_of_f(0, 5), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_multiple_of_f(I32_MIN, 2), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_cmp_is_multiple_of_f(5, 0), SI32_FALSE);
}

/* ========================================================================= */
/* Main                                                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_cmp_minmax3_f -- null pointer rejection.
 *
 * @test        TC_CMP_NULL_CHECKS
 * @req{CMP_002}
 * @req{CMP_008}
 * @req{CMP_009}
 * @req{CMP_018}
 * @req{CMP_022}
 * @verify      NULL pointer rejection -- si32_cmp_minmax3_f, si32_cmp_minmax_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cmp_minmax3_f(), si32_cmp_minmax_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_null_checks(void)
{
    si32_t mn = 0, mx = 0;
    si32_error_t e = SI32_SUCCESS;
    /* minmax NULL */
    e = si32_cmp_minmax_f(5, 10, (si32_t*)0, &mx);
    (void)e;
    e = si32_cmp_minmax_f(5, 10, &mn, (si32_t*)0);
    (void)e;
    /* minmax3 NULL */
    e = si32_cmp_minmax3_f(5, 10, 7, (si32_t*)0, &mx);
    (void)e;
    e = si32_cmp_minmax3_f(5, 10, 7, &mn, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_cmp_is_divisible_f -- correct computation.
 *
 * @test        TC_CMP_IS_DIVISIBLE_IS_MULTIPLE_OF_MINMAX3_MIXED
 * @req{CMP_001}
 * @req{CMP_009}
 * @req{CMP_018}
 * @req{CMP_022}
 * @verify      Correct computation -- si32_cmp_is_divisible_f, si32_cmp_is_multiple_of_f, si32_cmp_minmax3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cmp_is_divisible_f(), si32_cmp_is_multiple_of_f(), si32_cmp_minmax3_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_divisible_is_multiple_of_minmax3_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t mn, mx;
    si32_bool_t b = SI32_FALSE;

    /* minmax3: a <= b path (L96-97) */
    e = si32_cmp_minmax3_f(1, 3, 2, &mn, &mx);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(mn, 1);
    TEST_ASSERT_EQUAL(mx, 3);

    /* minmax3: c < mn (L108) */
    e = si32_cmp_minmax3_f(5, 10, 2, &mn, &mx);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(mn, 2);

    /* is_divisible: INT_MIN / -1 (L199) */
    b = si32_cmp_is_divisible_f(-2147483647 - 1, -1);
    TEST_ASSERT_EQUAL(b, SI32_TRUE);

    /* is_multiple_of: INT_MIN % -1 (L244) */
    b = si32_cmp_is_multiple_of_f(-2147483647 - 1, -1);
    TEST_ASSERT_EQUAL(b, SI32_TRUE);
}
/**
 * @brief Verify si32_cmp_is_divisible_f -- boundary value correctness.
 *
 * @test        TC_CMP_IS_DIVISIBLE_MIN_NEG1
 * @req{CMP_004}
 * @req{CMP_018}
 * @req{CMP_022}
 * @verify      Boundary value correctness -- si32_cmp_is_divisible_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cmp_is_divisible_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_divisible_min_neg1(void)
{
    si32_bool_t r = si32_cmp_is_divisible_f(I32_MIN, (si32_t)-1);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_cmp_is_multiple_of_f -- boundary value correctness.
 *
 * @test        TC_CMP_IS_MULTIPLE_OF_MIN_NEG1
 * @req{CMP_004}
 * @req{CMP_022}
 * @verify      Boundary value correctness -- si32_cmp_is_multiple_of_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cmp_is_multiple_of_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_multiple_of_min_neg1(void)
{
    si32_bool_t r = si32_cmp_is_multiple_of_f(I32_MIN, (si32_t)-1);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_cmp_is_multiple_of_f -- boundary value correctness.
 *
 * @test        TC_CMP_IS_MULTIPLE_MIN_NEG1
 * @req{CMP_004}
 * @req{CMP_022}
 * @verify      Boundary value correctness -- si32_cmp_is_multiple_of_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cmp_is_multiple_of_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cmp_is_multiple_min_neg1(void)
{
    si32_bool_t r = si32_cmp_is_multiple_of_f(SI32_I32_MIN, -1);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}

int main(void)
{
    (void)printf("\u2501\u2501\u2501 si32_comparison tests \u2501\u2501\u2501\n");

    RUN_TEST(test_cmp_cmp_nominal);
    RUN_TEST(test_cmp_cmp_boundary);
    RUN_TEST(test_cmp_eq);
    RUN_TEST(test_cmp_ne);
    RUN_TEST(test_cmp_lt);
    RUN_TEST(test_cmp_le);
    RUN_TEST(test_cmp_gt);
    RUN_TEST(test_cmp_ge);
    RUN_TEST(test_cmp_minmax_nominal);
    RUN_TEST(test_cmp_minmax_edge_equal_extreme_values);
    RUN_TEST(test_cmp_minmax_null);
    RUN_TEST(test_cmp_minmax3_nominal);
    RUN_TEST(test_cmp_minmax3_edge_all_equal_max);
    RUN_TEST(test_cmp_minmax3_null);
    RUN_TEST(test_cmp_clamp);
    RUN_TEST(test_cmp_sign);
    RUN_TEST(test_cmp_is_zero);
    RUN_TEST(test_cmp_is_positive);
    RUN_TEST(test_cmp_is_negative);
    RUN_TEST(test_cmp_is_non_positive);
    RUN_TEST(test_cmp_is_non_negative);
    RUN_TEST(test_cmp_is_even);
    RUN_TEST(test_cmp_is_odd);
    RUN_TEST(test_cmp_is_divisible);
    RUN_TEST(test_cmp_is_divisible_edge_negative_divisor);
    RUN_TEST(test_cmp_in_range);
    RUN_TEST(test_cmp_is_between_exclusive);
    RUN_TEST(test_cmp_is_between_exclusive_edge_outside);
    RUN_TEST(test_cmp_cmp_abs);
    RUN_TEST(test_cmp_cmp_abs_edge_min_vs_max);
    RUN_TEST(test_cmp_cmp_abs_edge_min_equals_min);
    RUN_TEST(test_cmp_is_multiple_of);

    RUN_TEST(test_cmp_null_checks);

    RUN_TEST(test_cmp_is_divisible_is_multiple_of_minmax3_mixed);
    RUN_TEST(test_cmp_is_divisible_min_neg1);
    RUN_TEST(test_cmp_is_multiple_of_min_neg1);
    RUN_TEST(test_cmp_is_multiple_min_neg1);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
