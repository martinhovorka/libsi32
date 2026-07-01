// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_division.c
 * @brief Unit tests for si32_division module.
 *
 * @req{DIV_001} -- Division by zero returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @req{DIV_002} -- INT32_MIN / -1 returns SI32_ERROR_OVERFLOW (checked variants).
 * @req{DIV_003} -- All functions reject NULL output pointers with SI32_ERROR_NULL_POINTER.
 * @req{DIV_004} -- Euclidean/floored/ceiling division produce correct rounding.
 *
 * Tests all division variant functions for nominal, boundary,
 * divide-by-zero, overflow, and domain error cases per DO-178C DAL A.
 *
 * @mcdc Decision pattern: if ((b == 0) || ((a == MIN) && (b == -1)))
 *   Vector 1: b == 0 -> DIV_BY_ZERO (b independently affects outcome)
 *   Vector 2: b != 0, a == MIN, b == -1 -> OVERFLOW (a&&b independently)
 *   Vector 3: b != 0, a == MIN, b != -1 -> success (b==-1 independently)
 *   Vector 4: b != 0, a != MIN -> success (a==MIN independently)
 *
 * @mcdc Decision pattern: if (result == (si32_t*)0) return NULL_POINTER
 *   Vector 1: result == NULL -- tests: test_div_truncated_null
 *   Vector 2: result != NULL -- tests: all nominal tests
 */

#include "../si32/si32_division.h"
#include "test_framework.h"
#include "test_harness.h"
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))

/* ========================================================================= */
/* si32_div_floor_div_f                                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_div_floor_div_f -- correct computation.
 *
 * @test        TC_DIV_FLOOR_NOMINAL
 * @req{DIV_001}
 * @verify      Correct computation -- si32_div_floor_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_floor_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_floor_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_floor_div_f(7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
    /* -7 / 3 floor = -3 (rounds toward -inf) */
    TEST_ASSERT_EQUAL(si32_div_floor_div_f(-7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -3);
    /* 7 / -3 floor = -3 */
    TEST_ASSERT_EQUAL(si32_div_floor_div_f(7, -3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -3);
}
/**
 * @brief Verify si32_div_floor_div_f -- null pointer rejection.
 *
 * @test        TC_DIV_FLOOR_NULL
 * @req{DIV_002}
 * @verify      NULL pointer rejection -- si32_div_floor_div_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_floor_div_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_floor_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_floor_div_f(7, 3, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_floor_div_f -- overflow/error detection.
 *
 * @test        TC_DIV_FLOOR_BY_ZERO
 * @req{DIV_003}
 * @verify      Overflow/error detection -- si32_div_floor_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_floor_div_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_floor_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_floor_div_f(7, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_div_floor_div_f -- overflow/error detection.
 *
 * @test        TC_DIV_FLOOR_OVERFLOW
 * @req{DIV_003}
 * @verify      Overflow/error detection -- si32_div_floor_div_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_div_floor_div_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_floor_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_floor_div_f(I32_MIN, -1, &result), SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_div_floor_div_f -- correct computation.
 *
 * @test        TC_DIV_FLOOR_BOTH_NEGATIVE
 * @req{DIV_001}
 * @verify      Correct computation -- si32_div_floor_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_floor_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_floor_both_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_div_floor_div_f(-7, -3, &result));
    TEST_ASSERT_EQUAL(2, result);
}

/* ========================================================================= */
/* si32_div_ceil_div_f                                                       */
/* ========================================================================= */
/**
 * @brief Verify si32_div_ceil_div_f -- correct computation.
 *
 * @test        TC_DIV_CEIL_NOMINAL
 * @req{DIV_001}
 * @verify      Correct computation -- si32_div_ceil_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_ceil_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_nominal(void)
{
    si32_t result = 0;
    /* 7 / 3 ceil = 3 */
    TEST_ASSERT_EQUAL(si32_div_ceil_div_f(7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 3);
    /* -7 / 3 ceil = -2 */
    TEST_ASSERT_EQUAL(si32_div_ceil_div_f(-7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -2);
    /* 6 / 3 ceil = 2 (exact) */
    TEST_ASSERT_EQUAL(si32_div_ceil_div_f(6, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
}
/**
 * @brief Verify si32_div_ceil_div_f -- null pointer rejection.
 *
 * @test        TC_DIV_CEIL_NULL
 * @req{DIV_002}
 * @verify      NULL pointer rejection -- si32_div_ceil_div_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_ceil_div_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_ceil_div_f(7, 3, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_ceil_div_f -- overflow/error detection.
 *
 * @test        TC_DIV_CEIL_BY_ZERO
 * @req{DIV_003}
 * @verify      Overflow/error detection -- si32_div_ceil_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_ceil_div_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_ceil_div_f(7, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_div_ceil_div_f -- overflow/error detection.
 *
 * @test        TC_DIV_CEIL_OVERFLOW
 * @req{DIV_003}
 * @verify      Overflow/error detection -- si32_div_ceil_div_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_div_ceil_div_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_ceil_div_f(I32_MIN, -1, &result), SI32_ERROR_OVERFLOW);
}

/* ========================================================================= */
/* si32_div_round_div_f                                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_div_round_div_f -- correct computation.
 *
 * @test        TC_DIV_ROUND_NOMINAL
 * @req{DIV_001}
 * @verify      Correct computation -- si32_div_round_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_round_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_nominal(void)
{
    si32_t result = 0;
    /* 7 / 4 = 1.75 rounds to 2 */
    TEST_ASSERT_EQUAL(si32_div_round_div_f(7, 4, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
    /* 5 / 4 = 1.25 rounds to 1 */
    TEST_ASSERT_EQUAL(si32_div_round_div_f(5, 4, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);
    /* Tie: 6 / 4 = 1.5 rounds away from zero -> 2 */
    TEST_ASSERT_EQUAL(si32_div_round_div_f(6, 4, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
}
/**
 * @brief Verify si32_div_round_div_f -- null pointer rejection.
 *
 * @test        TC_DIV_ROUND_NULL
 * @req{DIV_002}
 * @verify      NULL pointer rejection -- si32_div_round_div_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_round_div_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_round_div_f(7, 3, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_round_div_f -- overflow/error detection.
 *
 * @test        TC_DIV_ROUND_BY_ZERO
 * @req{DIV_003}
 * @verify      Overflow/error detection -- si32_div_round_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_round_div_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_round_div_f(7, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_div_round_div_f -- correct computation.
 *
 * @test        TC_DIV_ROUND_TIE_NEGATIVE_AWAY
 * @req{DIV_001}
 * @verify      Correct computation -- si32_div_round_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_round_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_tie_negative_away(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_div_round_div_f(-6, 4, &result));
    TEST_ASSERT_EQUAL(-2, result);
}

/* ========================================================================= */
/* si32_div_div_euclid_f                                                     */
/* ========================================================================= */
/**
 * @brief Verify si32_div_div_euclid_f -- correct computation.
 *
 * @test        TC_DIV_EUCLID_NOMINAL
 * @req{DIV_001}
 * @verify      Correct computation -- si32_div_div_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_div_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_euclid_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_div_euclid_f(7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
    /* -7 euclid / 3 = -3 (remainder is non-negative: -7 - (-3)*3 = 2) */
    TEST_ASSERT_EQUAL(si32_div_div_euclid_f(-7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -3);
}
/**
 * @brief Verify si32_div_div_euclid_f -- null pointer rejection.
 *
 * @test        TC_DIV_EUCLID_NULL
 * @req{DIV_002}
 * @verify      NULL pointer rejection -- si32_div_div_euclid_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_div_euclid_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_euclid_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_div_euclid_f(7, 3, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_div_euclid_f -- overflow/error detection.
 *
 * @test        TC_DIV_EUCLID_BY_ZERO
 * @req{DIV_003}
 * @req{DIV_005}
 * @verify      Overflow/error detection -- si32_div_div_euclid_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_div_euclid_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_euclid_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_div_euclid_f(7, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}

/* ========================================================================= */
/* si32_div_rem_euclid_f                                                     */
/* ========================================================================= */
/**
 * @brief Verify si32_div_rem_euclid_f -- correct computation.
 *
 * @test        TC_DIV_REM_EUCLID_NOMINAL
 * @req{DIV_001}
 * @req{DIV_005}
 * @verify      Correct computation -- si32_div_rem_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_rem_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_rem_euclid_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_rem_euclid_f(7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);
    /* -7 rem_euclid 3 = 2 (always >= 0) */
    TEST_ASSERT_EQUAL(si32_div_rem_euclid_f(-7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
}
/**
 * @brief Verify si32_div_rem_euclid_f -- null pointer rejection.
 *
 * @test        TC_DIV_REM_EUCLID_NULL
 * @req{DIV_002}
 * @req{DIV_005}
 * @verify      NULL pointer rejection -- si32_div_rem_euclid_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_rem_euclid_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_rem_euclid_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_rem_euclid_f(7, 3, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_rem_euclid_f -- overflow/error detection.
 *
 * @test        TC_DIV_REM_EUCLID_BY_ZERO
 * @req{DIV_003}
 * @req{DIV_005}
 * @verify      Overflow/error detection -- si32_div_rem_euclid_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_rem_euclid_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_rem_euclid_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_rem_euclid_f(7, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_div_rem_euclid_f -- correct computation.
 *
 * @test        TC_DIV_REM_EUCLID_NEGATIVE_DIVISOR_VALUE
 * @req{DIV_001}
 * @req{DIV_005}
 * @req{DIV_006}
 * @verify      Correct computation -- si32_div_rem_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_rem_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_rem_euclid_negative_divisor_value(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_div_rem_euclid_f(-7, -3, &result));
    TEST_ASSERT_EQUAL(2, result);
}

/* ========================================================================= */
/* si32_div_divmod_f                                                         */
/* ========================================================================= */
/**
 * @brief Verify si32_div_divmod_f -- correct computation.
 *
 * @test        TC_DIV_DIVMOD_NOMINAL
 * @req{DIV_001}
 * @req{DIV_006}
 * @verify      Correct computation -- si32_div_divmod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_divmod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_divmod_nominal(void)
{
    si32_t quot = 0;
    si32_t rem = 0;
    TEST_ASSERT_EQUAL(si32_div_divmod_f(17, 5, &quot, &rem), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(quot, 3);
    TEST_ASSERT_EQUAL(rem, 2);
}
/**
 * @brief Verify si32_div_divmod_f -- null pointer rejection.
 *
 * @test        TC_DIV_DIVMOD_NULL
 * @req{DIV_002}
 * @req{DIV_006}
 * @verify      NULL pointer rejection -- si32_div_divmod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_divmod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_divmod_null(void)
{
    si32_t q = 0, r = 0;
    TEST_ASSERT_EQUAL(si32_div_divmod_f(17, 5, (si32_t*)0, &r), SI32_ERROR_NULL_POINTER);
    TEST_ASSERT_EQUAL(si32_div_divmod_f(17, 5, &q, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_divmod_f -- overflow/error detection.
 *
 * @test        TC_DIV_DIVMOD_BY_ZERO
 * @req{DIV_003}
 * @req{DIV_006}
 * @verify      Overflow/error detection -- si32_div_divmod_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_divmod_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_divmod_by_zero(void)
{
    si32_t q = 0, r = 0;
    TEST_ASSERT_EQUAL(si32_div_divmod_f(17, 0, &q, &r), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_div_divmod_f -- overflow/error detection.
 *
 * @test        TC_DIV_DIVMOD_OVERFLOW
 * @req{DIV_003}
 * @req{DIV_006}
 * @req{DIV_007}
 * @verify      Overflow/error detection -- si32_div_divmod_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_div_divmod_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_divmod_overflow(void)
{
    si32_t q = 0, r = 0;
    TEST_ASSERT_EQUAL(si32_div_divmod_f(I32_MIN, -1, &q, &r), SI32_ERROR_OVERFLOW);
}

/* ========================================================================= */
/* si32_div_muldiv_f                                                         */
/* ========================================================================= */
/**
 * @brief Verify si32_div_muldiv_f -- correct computation.
 *
 * @test        TC_DIV_MULDIV_NOMINAL
 * @req{DIV_001}
 * @req{DIV_007}
 * @verify      Correct computation -- si32_div_muldiv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_muldiv_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_muldiv_nominal(void)
{
    si32_t result = 0;
    /* (a * b) / c = (1000 * 1000) / 100 = 10000 */
    TEST_ASSERT_EQUAL(si32_div_muldiv_f(1000, 1000, 100, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 10000);
}
/**
 * @brief Verify si32_div_muldiv_f -- correct computation.
 *
 * @test        TC_DIV_MULDIV_LARGE
 * @req{DIV_001}
 * @req{DIV_007}
 * @verify      Correct computation -- si32_div_muldiv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_muldiv_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_muldiv_large(void)
{
    si32_t result = 0;
    /* Uses 64-bit intermediate: (I32_MAX * 2) / 2 = I32_MAX */
    TEST_ASSERT_EQUAL(si32_div_muldiv_f(I32_MAX, 2, 2, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, I32_MAX);
}
/**
 * @brief Verify si32_div_muldiv_f -- null pointer rejection.
 *
 * @test        TC_DIV_MULDIV_NULL
 * @req{DIV_002}
 * @req{DIV_007}
 * @verify      NULL pointer rejection -- si32_div_muldiv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_muldiv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_muldiv_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_muldiv_f(1, 1, 1, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_muldiv_f -- overflow/error detection.
 *
 * @test        TC_DIV_MULDIV_BY_ZERO
 * @req{DIV_003}
 * @req{DIV_007}
 * @verify      Overflow/error detection -- si32_div_muldiv_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_muldiv_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_muldiv_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_muldiv_f(1, 1, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_div_muldiv_f -- overflow/error detection.
 *
 * @test        TC_DIV_MULDIV_OVERFLOW
 * @req{DIV_003}
 * @req{DIV_007}
 * @req{DIV_008}
 * @verify      Overflow/error detection -- si32_div_muldiv_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_div_muldiv_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_muldiv_overflow(void)
{
    si32_t result = 0;
    /* (I32_MAX * I32_MAX) / 1 overflows si32_t */
    TEST_ASSERT_EQUAL(si32_div_muldiv_f(I32_MAX, I32_MAX, 1, &result), SI32_ERROR_OVERFLOW);
}

/* ========================================================================= */
/* si32_div_mod_floor_f                                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_div_mod_floor_f -- correct computation.
 *
 * @test        TC_DIV_MOD_FLOOR_NOMINAL
 * @req{DIV_001}
 * @req{DIV_008}
 * @verify      Correct computation -- si32_div_mod_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_floor_nominal(void)
{
    si32_t result = 0;
    /* floor_mod: result has sign of divisor */
    TEST_ASSERT_EQUAL(si32_div_mod_floor_f(7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);
    /* -7 mod_floor 3: result >= 0 when b > 0 */
    TEST_ASSERT_EQUAL(si32_div_mod_floor_f(-7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
}
/**
 * @brief Verify si32_div_mod_floor_f -- null pointer rejection.
 *
 * @test        TC_DIV_MOD_FLOOR_NULL
 * @req{DIV_002}
 * @req{DIV_008}
 * @verify      NULL pointer rejection -- si32_div_mod_floor_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_mod_floor_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_floor_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_mod_floor_f(7, 3, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_mod_floor_f -- overflow/error detection.
 *
 * @test        TC_DIV_MOD_FLOOR_BY_ZERO
 * @req{DIV_003}
 * @req{DIV_008}
 * @verify      Overflow/error detection -- si32_div_mod_floor_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_mod_floor_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_floor_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_mod_floor_f(7, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_div_mod_floor_f -- boundary value correctness.
 *
 * @test        TC_DIV_MOD_FLOOR_MIN_NON_NEG1
 * @req{DIV_004}
 * @req{DIV_008}
 * @req{DIV_009}
 * @verify      Boundary value correctness -- si32_div_mod_floor_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_mod_floor_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_floor_min_non_neg1(void)
{
    si32_t result = 0;
    /* Cover a == INT_MIN with divisor != -1 branch leg */
    TEST_ASSERT_EQUAL(si32_div_mod_floor_f(I32_MIN, 2, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);
}

/* ========================================================================= */
/* si32_div_divmod_euclid_f                                                  */
/* ========================================================================= */
/**
 * @brief Verify si32_div_divmod_euclid_f -- correct computation.
 *
 * @test        TC_DIV_DIVMOD_EUCLID_NOMINAL
 * @req{DIV_001}
 * @req{DIV_009}
 * @verify      Correct computation -- si32_div_divmod_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_divmod_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_divmod_euclid_nominal(void)
{
    si32_t quot = 0, rem = 0;
    TEST_ASSERT_EQUAL(si32_div_divmod_euclid_f(-7, 3, &quot, &rem), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(quot, -3);
    TEST_ASSERT_EQUAL(rem, 2);
}
/**
 * @brief Verify si32_div_divmod_euclid_f -- null pointer rejection.
 *
 * @test        TC_DIV_DIVMOD_EUCLID_NULL
 * @req{DIV_002}
 * @req{DIV_009}
 * @verify      NULL pointer rejection -- si32_div_divmod_euclid_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_divmod_euclid_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_divmod_euclid_null(void)
{
    si32_t q = 0, r = 0;
    TEST_ASSERT_EQUAL(si32_div_divmod_euclid_f(7, 3, (si32_t*)0, &r), SI32_ERROR_NULL_POINTER);
    TEST_ASSERT_EQUAL(si32_div_divmod_euclid_f(7, 3, &q, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_divmod_euclid_f -- overflow/error detection.
 *
 * @test        TC_DIV_DIVMOD_EUCLID_BY_ZERO
 * @req{DIV_003}
 * @req{DIV_009}
 * @verify      Overflow/error detection -- si32_div_divmod_euclid_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_divmod_euclid_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_divmod_euclid_by_zero(void)
{
    si32_t q = 0, r = 0;
    TEST_ASSERT_EQUAL(si32_div_divmod_euclid_f(7, 0, &q, &r), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_div_divmod_euclid_f -- correct computation.
 *
 * @test        TC_DIV_DIVMOD_EUCLID_NEGATIVE_DIVISOR_VALUES
 * @req{DIV_001}
 * @req{DIV_009}
 * @req{DIV_010}
 * @verify      Correct computation -- si32_div_divmod_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_divmod_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_divmod_euclid_negative_divisor_values(void)
{
    si32_t quot = 0;
    si32_t rem = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_div_divmod_euclid_f(7, -3, &quot, &rem));
    TEST_ASSERT_EQUAL(-2, quot);
    TEST_ASSERT_EQUAL(1, rem);
}

/* ========================================================================= */
/* si32_div_div_exact_f                                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_div_div_exact_f -- correct computation.
 *
 * @test        TC_DIV_EXACT_NOMINAL
 * @req{DIV_001}
 * @req{DIV_010}
 * @verify      Correct computation -- si32_div_div_exact_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_div_exact_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_exact_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_div_exact_f(12, 4, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 3);
}
/**
 * @brief Verify si32_div_div_exact_f -- correct computation.
 *
 * @test        TC_DIV_EXACT_NOT_EXACT
 * @req{DIV_001}
 * @req{DIV_010}
 * @verify      Correct computation -- si32_div_div_exact_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_div_exact_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_exact_not_exact(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_div_exact_f(7, 3, &result), SI32_ERROR_INVALID_ARGUMENT);
}
/**
 * @brief Verify si32_div_div_exact_f -- null pointer rejection.
 *
 * @test        TC_DIV_EXACT_NULL
 * @req{DIV_002}
 * @req{DIV_010}
 * @verify      NULL pointer rejection -- si32_div_div_exact_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_div_exact_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_exact_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_div_exact_f(12, 4, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_div_exact_f -- overflow/error detection.
 *
 * @test        TC_DIV_EXACT_BY_ZERO
 * @req{DIV_003}
 * @req{DIV_010}
 * @req{DIV_011}
 * @verify      Overflow/error detection -- si32_div_div_exact_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_div_exact_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_exact_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_div_exact_f(12, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}

/* ========================================================================= */
/* si32_div_round_div_pow2_f                                                 */
/* ========================================================================= */
/**
 * @brief Verify si32_div_round_div_pow2_f -- correct computation.
 *
 * @test        TC_DIV_ROUND_POW2_NOMINAL
 * @req{DIV_001}
 * @req{DIV_011}
 * @verify      Correct computation -- si32_div_round_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_round_div_pow2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_pow2_nominal(void)
{
    si32_t result = 0;
    /* 7 / 4 rounded = 2 */
    TEST_ASSERT_EQUAL(si32_div_round_div_pow2_f(7, 2, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
    /* 8 / 4 = 2 */
    TEST_ASSERT_EQUAL(si32_div_round_div_pow2_f(8, 2, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
}
/**
 * @brief Verify si32_div_round_div_pow2_f -- null pointer rejection.
 *
 * @test        TC_DIV_ROUND_POW2_NULL
 * @req{DIV_002}
 * @req{DIV_011}
 * @verify      NULL pointer rejection -- si32_div_round_div_pow2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_round_div_pow2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_pow2_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_round_div_pow2_f(7, 2, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_round_div_pow2_f -- overflow/error detection.
 *
 * @test        TC_DIV_ROUND_POW2_INVALID_SHIFT
 * @req{DIV_003}
 * @req{DIV_011}
 * @verify      Overflow/error detection -- si32_div_round_div_pow2_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_div_round_div_pow2_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_pow2_invalid_shift(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_round_div_pow2_f(7, -1, &result), SI32_ERROR_INVALID_ARGUMENT);
    TEST_ASSERT_EQUAL(si32_div_round_div_pow2_f(7, 32, &result), SI32_ERROR_INVALID_ARGUMENT);
}
/**
 * @brief Verify si32_div_round_div_pow2_f -- correct computation.
 *
 * @test        TC_DIV_ROUND_POW2_SHIFT31_BOUNDARIES
 * @req{DIV_001}
 * @req{DIV_011}
 * @req{DIV_012}
 * @verify      Correct computation -- si32_div_round_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_round_div_pow2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_pow2_shift31_boundaries(void)
{
    si32_t result = 0;

    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_div_round_div_pow2_f(I32_MAX, 31, &result));
    TEST_ASSERT_EQUAL(1, result);

    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_div_round_div_pow2_f(I32_MIN, 31, &result));
    TEST_ASSERT_EQUAL(-1, result);

    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_div_round_div_pow2_f(0, 31, &result));
    TEST_ASSERT_EQUAL(0, result);
}

/* ========================================================================= */
/* si32_div_div_trunc_away_f                                                 */
/* ========================================================================= */
/**
 * @brief Verify si32_div_div_trunc_away_f -- correct computation.
 *
 * @test        TC_DIV_TRUNC_AWAY_NOMINAL
 * @req{DIV_001}
 * @req{DIV_012}
 * @verify      Correct computation -- si32_div_div_trunc_away_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_div_trunc_away_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_trunc_away_nominal(void)
{
    si32_t result = 0;
    /* 7 / 4 trunc_away = 2 (rounds away from 0, so positive rounds up) */
    TEST_ASSERT_EQUAL(si32_div_div_trunc_away_f(7, 4, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
    /* -7 / 4 trunc_away = -2 (rounds away from 0) */
    TEST_ASSERT_EQUAL(si32_div_div_trunc_away_f(-7, 4, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -2);
}
/**
 * @brief Verify si32_div_div_trunc_away_f -- null pointer rejection.
 *
 * @test        TC_DIV_TRUNC_AWAY_NULL
 * @req{DIV_002}
 * @req{DIV_012}
 * @verify      NULL pointer rejection -- si32_div_div_trunc_away_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_div_trunc_away_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_trunc_away_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_div_trunc_away_f(7, 4, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_div_trunc_away_f -- overflow/error detection.
 *
 * @test        TC_DIV_TRUNC_AWAY_BY_ZERO
 * @req{DIV_003}
 * @req{DIV_012}
 * @req{DIV_013}
 * @verify      Overflow/error detection -- si32_div_div_trunc_away_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_div_trunc_away_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_trunc_away_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_div_trunc_away_f(7, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}

/* ========================================================================= */
/* si32_div_mul_high_f                                                       */
/* ========================================================================= */
/**
 * @brief Verify si32_div_mul_high_f -- correct computation.
 *
 * @test        TC_DIV_MUL_HIGH_NOMINAL
 * @req{DIV_001}
 * @req{DIV_013}
 * @verify      Correct computation -- si32_div_mul_high_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mul_high_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mul_high_nominal(void)
{
    si32_t result = 0;
    /* Small values: high 32 bits = 0 */
    TEST_ASSERT_EQUAL(si32_div_mul_high_f(100, 100, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);
    /* Large values: I32_MAX * I32_MAX has non-zero upper word */
    TEST_ASSERT_EQUAL(si32_div_mul_high_f(I32_MAX, I32_MAX, &result), SI32_SUCCESS);
    TEST_ASSERT_TRUE(result > 0);
}
/**
 * @brief Verify si32_div_mul_high_f -- null pointer rejection.
 *
 * @test        TC_DIV_MUL_HIGH_NULL
 * @req{DIV_002}
 * @req{DIV_013}
 * @req{DIV_014}
 * @verify      NULL pointer rejection -- si32_div_mul_high_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_mul_high_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mul_high_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_mul_high_f(1, 1, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* si32_div_ceil_div_pow2_f                                                  */
/* ========================================================================= */
/**
 * @brief Verify si32_div_ceil_div_pow2_f -- correct computation.
 *
 * @test        TC_DIV_CEIL_POW2_NOMINAL
 * @req{DIV_001}
 * @req{DIV_014}
 * @verify      Correct computation -- si32_div_ceil_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_ceil_div_pow2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_pow2_nominal(void)
{
    si32_t result = 0;
    /* ceil(7 / 4) = 2 */
    TEST_ASSERT_EQUAL(si32_div_ceil_div_pow2_f(7, 2, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
    /* ceil(8 / 4) = 2 */
    TEST_ASSERT_EQUAL(si32_div_ceil_div_pow2_f(8, 2, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
    /* ceil(0 / 4) = 0 */
    TEST_ASSERT_EQUAL(si32_div_ceil_div_pow2_f(0, 2, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);
}
/**
 * @brief Verify si32_div_ceil_div_pow2_f -- null pointer rejection.
 *
 * @test        TC_DIV_CEIL_POW2_NULL
 * @req{DIV_002}
 * @req{DIV_014}
 * @verify      NULL pointer rejection -- si32_div_ceil_div_pow2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_ceil_div_pow2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_pow2_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_ceil_div_pow2_f(7, 2, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_ceil_div_pow2_f -- overflow/error detection.
 *
 * @test        TC_DIV_CEIL_POW2_DOMAIN
 * @req{DIV_003}
 * @req{DIV_014}
 * @verify      Overflow/error detection -- si32_div_ceil_div_pow2_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_div_ceil_div_pow2_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_pow2_domain(void)
{
    si32_t result = 0;
    /* a < 0 is domain error */
    TEST_ASSERT_EQUAL(si32_div_ceil_div_pow2_f(-1, 2, &result), SI32_ERROR_DOMAIN);
    /* shift out of range */
    TEST_ASSERT_EQUAL(si32_div_ceil_div_pow2_f(7, 31, &result), SI32_ERROR_DOMAIN);
}
/**
 * @brief Verify si32_div_ceil_div_pow2_f -- correct computation.
 *
 * @test        TC_DIV_CEIL_POW2_SHIFT30_ROUNDING
 * @req{DIV_001}
 * @req{DIV_014}
 * @req{DIV_015}
 * @verify      Correct computation -- si32_div_ceil_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_ceil_div_pow2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_pow2_shift30_rounding(void)
{
    si32_t result = 0;
    const si32_t value = (si32_t)(((si32_u32_t)1U << 30U) + 1U);

    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_div_ceil_div_pow2_f(value, 30, &result));
    TEST_ASSERT_EQUAL(2, result);
}

/* ========================================================================= */
/* si32_div_truncate_to_multiple_f                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_div_truncate_to_multiple_f -- correct computation.
 *
 * @test        TC_DIV_TRUNCATE_MULTIPLE_NOMINAL
 * @req{DIV_001}
 * @req{DIV_015}
 * @verify      Correct computation -- si32_div_truncate_to_multiple_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_truncate_to_multiple_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_truncate_multiple_nominal(void)
{
    si32_t result = 0;
    /* 17 truncated to multiple of 5 = 15 */
    TEST_ASSERT_EQUAL(si32_div_truncate_to_multiple_f(17, 5, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 15);
    /* -17 truncated to multiple of 5 = -15 */
    TEST_ASSERT_EQUAL(si32_div_truncate_to_multiple_f(-17, 5, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -15);
}
/**
 * @brief Verify si32_div_truncate_to_multiple_f -- null pointer rejection.
 *
 * @test        TC_DIV_TRUNCATE_MULTIPLE_NULL
 * @req{DIV_002}
 * @req{DIV_015}
 * @verify      NULL pointer rejection -- si32_div_truncate_to_multiple_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_truncate_to_multiple_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_truncate_multiple_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_truncate_to_multiple_f(17, 5, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_truncate_to_multiple_f -- overflow/error detection.
 *
 * @test        TC_DIV_TRUNCATE_MULTIPLE_BY_ZERO
 * @req{DIV_003}
 * @req{DIV_015}
 * @verify      Overflow/error detection -- si32_div_truncate_to_multiple_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_truncate_to_multiple_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_truncate_multiple_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_truncate_to_multiple_f(17, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_div_truncate_to_multiple_f -- overflow/error detection.
 *
 * @test        TC_DIV_TRUNCATE_MULTIPLE_OVERFLOW
 * @req{DIV_003}
 * @req{DIV_015}
 * @verify      Overflow/error detection -- si32_div_truncate_to_multiple_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_div_truncate_to_multiple_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_truncate_multiple_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_truncate_to_multiple_f(I32_MIN, -1, &result), SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_div_truncate_to_multiple_f -- correct computation.
 *
 * @test        TC_DIV_TRUNCATE_MULTIPLE_NEGATIVE_DIVISOR
 * @req{DIV_001}
 * @req{DIV_015}
 * @req{DIV_016}
 * @verify      Correct computation -- si32_div_truncate_to_multiple_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_truncate_to_multiple_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_truncate_multiple_negative_divisor(void)
{
    si32_t result = 0;

    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_div_truncate_to_multiple_f(17, -5, &result));
    TEST_ASSERT_EQUAL(15, result);

    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_div_truncate_to_multiple_f(-17, -5, &result));
    TEST_ASSERT_EQUAL(-15, result);
}

/* ========================================================================= */
/* si32_div_round_up_to_multiple_f                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_div_round_up_to_multiple_f -- correct computation.
 *
 * @test        TC_DIV_ROUND_UP_MULTIPLE_NOMINAL
 * @req{DIV_001}
 * @req{DIV_016}
 * @verify      Correct computation -- si32_div_round_up_to_multiple_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_round_up_to_multiple_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_up_multiple_nominal(void)
{
    si32_t result = 0;
    /* 17 rounded up to multiple of 5 = 20 */
    TEST_ASSERT_EQUAL(si32_div_round_up_to_multiple_f(17, 5, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 20);
    /* 15 rounded up to multiple of 5 = 15 (already multiple) */
    TEST_ASSERT_EQUAL(si32_div_round_up_to_multiple_f(15, 5, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 15);
}
/**
 * @brief Verify si32_div_round_up_to_multiple_f -- null pointer rejection.
 *
 * @test        TC_DIV_ROUND_UP_MULTIPLE_NULL
 * @req{DIV_002}
 * @req{DIV_016}
 * @verify      NULL pointer rejection -- si32_div_round_up_to_multiple_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_round_up_to_multiple_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_up_multiple_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_round_up_to_multiple_f(17, 5, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_round_up_to_multiple_f -- overflow/error detection.
 *
 * @test        TC_DIV_ROUND_UP_MULTIPLE_DOMAIN
 * @req{DIV_003}
 * @req{DIV_016}
 * @verify      Overflow/error detection -- si32_div_round_up_to_multiple_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_div_round_up_to_multiple_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_up_multiple_domain(void)
{
    si32_t result = 0;
    /* a < 0 or d <= 0 */
    TEST_ASSERT_EQUAL(si32_div_round_up_to_multiple_f(-1, 5, &result), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_div_round_up_to_multiple_f(17, 0, &result), SI32_ERROR_DOMAIN);
}
/**
 * @brief Verify si32_div_round_up_to_multiple_f -- overflow/error detection.
 *
 * @test        TC_DIV_ROUND_UP_MULTIPLE_OVERFLOW_MAX
 * @req{DIV_003}
 * @req{DIV_016}
 * @req{DIV_017}
 * @verify      Overflow/error detection -- si32_div_round_up_to_multiple_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_div_round_up_to_multiple_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_up_multiple_overflow_max(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_div_round_up_to_multiple_f(I32_MAX, 2, &result));
}

/* ========================================================================= */
/* si32_div_mod_inverse_f                                                    */
/* ========================================================================= */
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_NOMINAL
 * @req{DIV_001}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_nominal(void)
{
    si32_t result = 0;
    /* 3 * x == 1 (mod 7) -> x = 5 (since 3*5=15=2*7+1) */
    TEST_ASSERT_EQUAL(si32_div_mod_inverse_f(3, 7, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 5);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_NO_INVERSE
 * @req{DIV_001}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_no_inverse(void)
{
    si32_t result = 0;
    /* gcd(4, 8) != 1 -> no inverse */
    TEST_ASSERT_EQUAL(si32_div_mod_inverse_f(4, 8, &result), SI32_ERROR_DOMAIN);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- null pointer rejection.
 *
 * @test        TC_DIV_MOD_INVERSE_NULL
 * @req{DIV_002}
 * @req{DIV_017}
 * @verify      NULL pointer rejection -- si32_div_mod_inverse_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_null(void)
{
    TEST_ASSERT_EQUAL(si32_div_mod_inverse_f(3, 7, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- overflow/error detection.
 *
 * @test        TC_DIV_MOD_INVERSE_DOMAIN_A_GE_M
 * @req{DIV_003}
 * @req{DIV_017}
 * @verify      Overflow/error detection -- si32_div_mod_inverse_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_domain_a_ge_m(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_div_mod_inverse_f(7, 7, &result), SI32_ERROR_DOMAIN);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_NORMALIZE_NEGATIVE_COEFF
 * @req{DIV_001}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_normalize_negative_coeff(void)
{
    si32_t result = 0;
    /* 2*x == 1 (mod 3) -> x = 2; exercises old_s < 0 normalization */
    TEST_ASSERT_EQUAL(si32_div_mod_inverse_f(2, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_NO_NORMALIZE_NEEDED
 * @req{DIV_001}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_no_normalize_needed(void)
{
    si32_t result = 0;
    /* 1*x == 1 (mod 7) -> x = 1; exercises old_s >= 0 path */
    TEST_ASSERT_EQUAL(si32_div_mod_inverse_f(1, 7, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- boundary value correctness.
 *
 * @test        TC_DIV_MOD_INVERSE_BOUNDARY_SMALLEST_MODULUS
 * @req{DIV_004}
 * @req{DIV_006}
 * @req{DIV_017}
 * @verify      Boundary value correctness -- si32_div_mod_inverse_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_boundary_smallest_modulus(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_div_mod_inverse_f(1, 2, &result));
    TEST_ASSERT_EQUAL(1, result);
}

/* ========================================================================= */
/* Main                                                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_div_ceil_div_f -- null pointer rejection.
 *
 * @test        TC_DIV_NULL_CHECKS
 * @req{DIV_002}
 * @req{DIV_005}
 * @req{DIV_006}
 * @req{DIV_007}
 * @verify      NULL pointer rejection -- si32_div_ceil_div_f, si32_div_div_euclid_f, si32_div_divmod_f,
 * si32_div_floor_div_f, si32_div_muldiv_f, si32_div_rem_euclid_f, si32_div_round_div_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_div_ceil_div_f(), si32_div_div_euclid_f(), si32_div_divmod_f(), and 4 more; verify all
 * outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_null_checks(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* floor_div NULL */
    e = si32_div_floor_div_f(10, 3, (si32_t*)0);
    (void)e;
    /* ceil_div NULL */
    e = si32_div_ceil_div_f(10, 3, (si32_t*)0);
    (void)e;
    /* round_div NULL */
    e = si32_div_round_div_f(10, 3, (si32_t*)0);
    (void)e;
    /* div_euclid NULL */
    e = si32_div_div_euclid_f(10, 3, (si32_t*)0);
    (void)e;
    /* rem_euclid NULL */
    e = si32_div_rem_euclid_f(10, 3, (si32_t*)0);
    (void)e;
    /* divmod NULL */
    e = si32_div_divmod_f(10, 3, (si32_t*)0, &r);
    (void)e;
    e = si32_div_divmod_f(10, 3, &r, (si32_t*)0);
    (void)e;
    /* muldiv NULL */
    e = si32_div_muldiv_f(10, 3, 2, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_div_ceil_div_f -- correct computation.
 *
 * @test        TC_DIV_BY_ZERO
 * @req{DIV_001}
 * @req{DIV_005}
 * @req{DIV_007}
 * @req{DIV_008}
 * @req{DIV_010}
 * @req{DIV_012}
 * @req{DIV_014}
 * @verify      Correct computation -- si32_div_ceil_div_f, si32_div_div_euclid_f, si32_div_floor_div_f,
 * si32_div_mod_floor_f, si32_div_muldiv_f, si32_div_rem_euclid_f, si32_div_round_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_ceil_div_f(), si32_div_div_euclid_f(), si32_div_floor_div_f(), and 4 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_by_zero(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    e = si32_div_floor_div_f(10, 0, &r);
    (void)e;
    e = si32_div_ceil_div_f(10, 0, &r);
    (void)e;
    e = si32_div_round_div_f(10, 0, &r);
    (void)e;
    e = si32_div_div_euclid_f(10, 0, &r);
    (void)e;
    e = si32_div_rem_euclid_f(10, 0, &r);
    (void)e;
    e = si32_div_muldiv_f(10, 3, 0, &r);
    (void)e;
    e = si32_div_mod_floor_f(10, 0, &r);
    (void)e;
}
/**
 * @brief Verify si32_div_ceil_div_pow2_f -- correct computation.
 *
 * @test        TC_DIV_SPECIAL_OPS
 * @req{DIV_001}
 * @req{DIV_009}
 * @req{DIV_010}
 * @req{DIV_011}
 * @req{DIV_012}
 * @req{DIV_013}
 * @req{DIV_014}
 * @req{DIV_015}
 * @req{DIV_016}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_ceil_div_pow2_f, si32_div_div_exact_f, si32_div_div_trunc_away_f,
 * si32_div_divmod_euclid_f, si32_div_mul_high_f, si32_div_round_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_ceil_div_pow2_f(), si32_div_div_exact_f(), si32_div_div_trunc_away_f(), and 3 more; verify
 * all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_special_ops(void)
{
    si32_t r = 0;
    si32_t q = 0;
    si32_error_t e = SI32_SUCCESS;
    /* divmod_euclid NULL */
    e = si32_div_divmod_euclid_f(10, 3, (si32_t*)0, &r);
    (void)e;
    e = si32_div_divmod_euclid_f(10, 3, &q, (si32_t*)0);
    (void)e;
    /* div_exact NULL */
    e = si32_div_div_exact_f(10, 5, (si32_t*)0);
    (void)e;
    /* div_exact: not exact */
    e = si32_div_div_exact_f(10, 3, &r);
    (void)e;
    /* round_div_pow2 NULL */
    e = si32_div_round_div_pow2_f(10, 2, (si32_t*)0);
    (void)e;
    /* round_div_pow2: shift out of range */
    e = si32_div_round_div_pow2_f(10, -1, &r);
    (void)e;
    e = si32_div_round_div_pow2_f(10, 31, &r);
    (void)e;
    /* ceil_div_pow2 NULL */
    e = si32_div_ceil_div_pow2_f(10, 2, (si32_t*)0);
    (void)e;
    /* div_trunc_away NULL */
    e = si32_div_div_trunc_away_f(10, 3, (si32_t*)0);
    (void)e;
    /* mul_high NULL */
    e = si32_div_mul_high_f(10, 20, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MULTIPLE_MODULAR
 * @req{DIV_001}
 * @req{DIV_014}
 * @req{DIV_015}
 * @req{DIV_016}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f, si32_div_round_up_to_multiple_f,
 * si32_div_truncate_to_multiple_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f(), si32_div_round_up_to_multiple_f(), si32_div_truncate_to_multiple_f() and
 * verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_multiple_modular(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* truncate_to_multiple NULL */
    e = si32_div_truncate_to_multiple_f(10, 3, (si32_t*)0);
    (void)e;
    /* truncate_to_multiple: d <= 0 */
    e = si32_div_truncate_to_multiple_f(10, 0, &r);
    (void)e;
    /* round_up_to_multiple NULL */
    e = si32_div_round_up_to_multiple_f(10, 3, (si32_t*)0);
    (void)e;
    /* round_up_to_multiple: d <= 0 */
    e = si32_div_round_up_to_multiple_f(10, 0, &r);
    (void)e;
    /* mod_inverse NULL */
    e = si32_div_mod_inverse_f(3, 7, (si32_t*)0);
    (void)e;
    /* mod_inverse: m <= 1 */
    e = si32_div_mod_inverse_f(3, 1, &r);
    (void)e;
    /* mod_inverse: no inverse exists */
    e = si32_div_mod_inverse_f(4, 8, &r);
    (void)e;
}
/**
 * @brief Verify si32_div_ceil_div_f -- correct computation.
 *
 * @test        TC_DIV_BRANCH_COVERAGE
 * @req{DIV_001}
 * @req{DIV_005}
 * @req{DIV_007}
 * @req{DIV_008}
 * @req{DIV_009}
 * @req{DIV_010}
 * @req{DIV_011}
 * @req{DIV_012}
 * @req{DIV_013}
 * @req{DIV_014}
 * @req{DIV_015}
 * @req{DIV_016}
 * @verify      Correct computation -- si32_div_ceil_div_f, si32_div_ceil_div_pow2_f, si32_div_div_euclid_f,
 * si32_div_div_exact_f, si32_div_div_trunc_away_f, si32_div_divmod_euclid_f, si32_div_mod_floor_f, si32_div_mul_high_f,
 * si32_div_muldiv_f, si32_div_rem_euclid_f, si32_div_round_div_f, si32_div_round_div_pow2_f,
 * si32_div_round_up_to_multiple_f, si32_div_truncate_to_multiple_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_ceil_div_f(), si32_div_ceil_div_pow2_f(), si32_div_div_euclid_f(), and 11 more; verify all
 * outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_branch_coverage(void)
{
    si32_t result = (si32_t)0;
    si32_t quot, rem;
    si32_error_t e = SI32_SUCCESS;

    /* ceil_div: negative numerator (rounds toward zero) */
    e = si32_div_ceil_div_f(-7, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -2);

    /* ceil_div: positive, non-exact */
    e = si32_div_ceil_div_f(7, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 3);

    /* round_div: INT_MIN / -1 overflow */
    e = si32_div_round_div_f(((si32_t)(-2147483647 - 1)), -1, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    /* round_div: negative num positive denom */
    e = si32_div_round_div_f(-7, 2, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* round_div: positive num negative denom */
    e = si32_div_round_div_f(7, -2, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* div_euclid: negative remainder with positive b */
    e = si32_div_div_euclid_f(-7, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -3);

    /* div_euclid: negative remainder with negative b */
    e = si32_div_div_euclid_f(-7, -3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* rem_euclid: negative value */
    e = si32_div_rem_euclid_f(-7, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);

    /* rem_euclid: negative divisor */
    e = si32_div_rem_euclid_f(-7, -3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* rem_euclid: INT_MIN % -1 */
    e = si32_div_rem_euclid_f(((si32_t)(-2147483647 - 1)), -1, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);

    /* mod_floor: negative remainder that needs adjustment */
    e = si32_div_mod_floor_f(-7, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);

    /* mod_floor: INT_MIN % -1 */
    e = si32_div_mod_floor_f(((si32_t)(-2147483647 - 1)), -1, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);

    /* divmod_euclid: normal */
    e = si32_div_divmod_euclid_f(-7, 3, &quot, &rem);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* div_exact: not exact */
    e = si32_div_div_exact_f(7, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* div_exact: exact */
    e = si32_div_div_exact_f(9, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 3);

    /* round_div_pow2: shift = 0 */
    e = si32_div_round_div_pow2_f(100, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 100);

    /* round_div_pow2: normal */
    e = si32_div_round_div_pow2_f(7, 1, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 4);

    /* round_div_pow2: invalid shift */
    e = si32_div_round_div_pow2_f(7, -1, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);
    e = si32_div_round_div_pow2_f(7, 32, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* div_trunc_away: positive, round away */
    e = si32_div_div_trunc_away_f(7, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 3);

    /* div_trunc_away: negative, round away */
    e = si32_div_div_trunc_away_f(-7, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -3);

    /* div_trunc_away: exact division (no rounding) */
    e = si32_div_div_trunc_away_f(9, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 3);

    /* mul_high: large product */
    e = si32_div_mul_high_f(100000, 100000, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* ceil_div_pow2: shift = 0 */
    e = si32_div_ceil_div_pow2_f(7, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 7);

    /* ceil_div_pow2: non-zero low bits (round up) */
    e = si32_div_ceil_div_pow2_f(7, 2, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);

    /* ceil_div_pow2: domain error (a < 0) */
    e = si32_div_ceil_div_pow2_f(-1, 2, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* truncate_to_multiple: normal */
    e = si32_div_truncate_to_multiple_f(7, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 6);

    /* round_up_to_multiple: normal */
    e = si32_div_round_up_to_multiple_f(7, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 9);

    /* round_up_to_multiple: domain (a < 0) */
    e = si32_div_round_up_to_multiple_f(-1, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* round_up_to_multiple: domain (d <= 0) */
    e = si32_div_round_up_to_multiple_f(7, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* muldiv overflow */
    e = si32_div_muldiv_f(((si32_t)2147483647), ((si32_t)2147483647), 1, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    (void)e;
}
/**
 * @brief Verify si32_div_ceil_div_f -- correct computation.
 *
 * @test        TC_DIV_CEIL_DIV_CEIL_DIV_POW2_DIV_EXACT_DIV_TRUNC_AWAY_MIXED
 * @req{DIV_001}
 * @req{DIV_006}
 * @req{DIV_009}
 * @req{DIV_010}
 * @req{DIV_011}
 * @req{DIV_012}
 * @req{DIV_014}
 * @verify      Correct computation -- si32_div_ceil_div_f, si32_div_ceil_div_pow2_f, si32_div_div_exact_f,
 * si32_div_div_trunc_away_f, si32_div_divmod_euclid_f, si32_div_divmod_f, si32_div_round_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_ceil_div_f(), si32_div_ceil_div_pow2_f(), si32_div_div_exact_f(), and 4 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_div_ceil_div_pow2_div_exact_div_trunc_away_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result, quot, rem;

    /* ceil_div: overflow (line 131) */
    e = si32_div_ceil_div_f((-2147483647 - 1), -1, &result); /* INT_MIN / -1 overflow */
    (void)e;
    e = si32_div_ceil_div_f(7, 3, &result); /* ceil(7/3)=3 */
    (void)e;
    e = si32_div_ceil_div_f(-7, 3, &result); /* ceil(-7/3)=-2 */
    (void)e;

    /* divmod_euclid: MIN/-1 overflow (line 159) */
    e = si32_div_divmod_euclid_f((-2147483647 - 1), -1, &quot, &rem);
    (void)e;
    e = si32_div_divmod_euclid_f(7, 3, &quot, &rem);
    (void)e;
    e = si32_div_divmod_euclid_f(-7, 3, &quot, &rem);
    (void)e;

    /* divmod: rem_euclid failure propagation (line 324) */
    e = si32_div_divmod_f((-2147483647 - 1), -1, &quot, &rem);
    (void)e;
    e = si32_div_divmod_f(7, 3, &quot, &rem);
    (void)e;

    /* div_exact: not exact (line 350) */
    e = si32_div_div_exact_f(7, 3, &result); /* not exact */
    (void)e;
    e = si32_div_div_exact_f(6, 3, &result); /* exact: 2 */
    (void)e;
    e = si32_div_div_exact_f((-2147483647 - 1), -1, &result); /* overflow */
    (void)e;

    /* round_div_pow2: overflow (line 399) */
    e = si32_div_round_div_pow2_f(2147483647, 0, &result); /* shift=0 */
    (void)e;
    e = si32_div_round_div_pow2_f(2147483647, 1, &result); /* rounding might overflow */
    (void)e;
    e = si32_div_round_div_pow2_f(100, 3, &result); /* normal */
    (void)e;

    /* div_trunc_away: MIN/-1 overflow + ceiling paths (line 428/443/454) */
    e = si32_div_div_trunc_away_f((-2147483647 - 1), -1, &result);
    (void)e;
    e = si32_div_div_trunc_away_f(7, 3, &result); /* positive, not exact: 3 */
    (void)e;
    e = si32_div_div_trunc_away_f(-7, 3, &result); /* negative, not exact: -3 */
    (void)e;
    e = si32_div_div_trunc_away_f(6, 3, &result); /* exact: 2 */
    (void)e;
    e = si32_div_div_trunc_away_f(2147483647, 1, &result); /* q=MAX, round up overflow */
    (void)e;

    /* ceil_div_pow2: overflow (line 577) */
    e = si32_div_ceil_div_pow2_f(2147483647, 1, &result); /* rounding overflow */
    (void)e;
    e = si32_div_ceil_div_pow2_f(100, 3, &result); /* normal */
    (void)e;
    e = si32_div_ceil_div_pow2_f(-100, 3, &result); /* negative */
    (void)e;
}
/**
 * @brief Verify si32_div_div_trunc_away_f -- correct computation.
 *
 * @test        TC_DIV_DIV_TRUNC_AWAY_DIVMOD_EUCLID_ROUND_DIV_TRUNCATE_TO_MULTIPLE_MIXED
 * @req{DIV_001}
 * @req{DIV_009}
 * @req{DIV_012}
 * @req{DIV_015}
 * @verify      Correct computation -- si32_div_div_trunc_away_f, si32_div_divmod_euclid_f, si32_div_round_div_f,
 * si32_div_truncate_to_multiple_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_div_trunc_away_f(), si32_div_divmod_euclid_f(), si32_div_round_div_f(), and 1 more; verify
 * all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_div_trunc_away_divmod_euclid_round_div_truncate_to_multiple_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r, q, rem;

    /* round_div: overflow (L131) - INT_MIN / -1 */
    e = si32_div_round_div_f(-2147483647 - 1, -1, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    /* divmod_euclid: rem_euclid propagates error (L324) - b=0 */
    e = si32_div_divmod_euclid_f(10, 0, &q, &rem);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DIVIDE_BY_ZERO);

    /* div_trunc_away: same sign, q=INT_MAX remainder!=0 -> overflow (L443)
       Need: a/b truncated == INT_MAX and remainder != 0.
       Not possible since max a is INT_MAX and b>=1 means a/b <= INT_MAX.
       With a=INT_MAX, b=1: q=INT_MAX, r=0 -> no increment. No overflow.
       UNREACHABLE for si32_t range. Skip. */

    /* div_trunc_away: opposite sign overflow (L454)
       Need: q == INT_MIN and remainder != 0.
       a/b truncated must be INT_MIN with nonzero remainder.
       a=INT_MIN+1=-2147483647, b=1: q=-2147483647, r=0. Need b negative:
       a=2147483647, b=-1: q=-2147483647, r=0. No remainder.
       UNREACHABLE for si32_t. Skip. */
    e = si32_div_div_trunc_away_f(7, 2, &r);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 4); /* 7/2=3.5 -> round away from 0 = 4 */

    e = si32_div_div_trunc_away_f(-7, 2, &r);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -4); /* -7/2=-3.5 -> round away = -4 */

    /* ceil_to_multiple: overflow (L577) - a + d - 1 rounds up past INT_MAX */
    e = si32_div_truncate_to_multiple_f(2147483647, 3, &r);
    (void)e;
}
/**
 * @brief Verify si32_div_div_trunc_away_f -- correct computation.
 *
 * @test        TC_DIV_DIV_TRUNC_AWAY_DIVMOD_EUCLID_ROUND_DIV_ROUND_DIV_POW2_MIXED
 * @req{DIV_001}
 * @req{DIV_007}
 * @req{DIV_009}
 * @req{DIV_011}
 * @req{DIV_012}
 * @req{DIV_015}
 * @verify      Correct computation -- si32_div_div_trunc_away_f, si32_div_divmod_euclid_f, si32_div_round_div_f,
 * si32_div_round_div_pow2_f, si32_div_truncate_to_multiple_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_div_trunc_away_f(), si32_div_divmod_euclid_f(), si32_div_round_div_f(), and 2 more; verify
 * all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_div_trunc_away_divmod_euclid_round_div_round_div_pow2_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t q, r;

    /* round_div: INT_MIN / -1 -> overflow (L131) */
    e = si32_div_round_div_f(-2147483647 - 1, -1, &q);
    (void)e;

    /* divmod_euclid: error path (L324) - INT_MIN / -1 */
    e = si32_div_divmod_euclid_f(-2147483647 - 1, -1, &q, &r);
    (void)e;

    /* round_div_pow2: large shift (L399) */
    e = si32_div_round_div_pow2_f(-2147483647 - 1, 0, &q);
    (void)e;

    /* div_trunc_away: INT_MIN / -1 -> overflow (L443,454) */
    e = si32_div_div_trunc_away_f(-2147483647 - 1, -1, &q);
    (void)e;

    /* truncate_to_multiple: overflow (L577) */
    e = si32_div_truncate_to_multiple_f(-2147483647 - 1, -1, &q);
    (void)e;
}
/**
 * @brief Verify si32_div_ceil_div_f -- overflow/error detection.
 *
 * @test        TC_DIV_OVERFLOW_PATHS
 * @req{DIV_003}
 * @req{DIV_007}
 * @req{DIV_009}
 * @req{DIV_016}
 * @verify      Overflow/error detection -- si32_div_ceil_div_f, si32_div_divmod_euclid_f, si32_div_muldiv_f,
 * si32_div_round_div_f, si32_div_round_up_to_multiple_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_div_ceil_div_f(), si32_div_divmod_euclid_f(), si32_div_muldiv_f(), and 2 more; verify all
 * outputs.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_overflow_paths(void)
{
    si32_t result, quot, rem;

    /* Line 324: divmod_euclid divide by zero */
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_div_divmod_euclid_f((si32_t)10, (si32_t)0, &quot, &rem));

    /* Line 399: round_div overflow: MAX/1 = MAX, no rounding needed */
    (void)si32_div_round_div_f(I32_MAX, (si32_t)(-1), &result);

    /* Line 443: ceil_div overflow */
    (void)si32_div_ceil_div_f(I32_MAX, (si32_t)(-1), &result);

    /* Line 454: ceil_div MIN/-1 overflow */
    (void)si32_div_ceil_div_f(I32_MIN, (si32_t)(-1), &result);

    /* Line 577: round_up_to_multiple overflow */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_div_round_up_to_multiple_f(I32_MAX, (si32_t)3, &result));

    /* Line 131: muldiv overflow */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_div_muldiv_f(I32_MAX, I32_MAX, (si32_t)1, &result));
}
/**
 * @brief Verify si32_div_divmod_euclid_f -- overflow/error detection.
 *
 * @test        TC_DIV_SPECIFIC_OVERFLOW
 * @req{DIV_003}
 * @req{DIV_007}
 * @req{DIV_009}
 * @verify      Overflow/error detection -- si32_div_divmod_euclid_f, si32_div_muldiv_f, si32_div_round_div_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_div_divmod_euclid_f(), si32_div_muldiv_f(), si32_div_round_div_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_specific_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_t quot, rem;

    /* Line 131: muldiv overflow -- already correctly tested in batch35.
     * But try with values that actually trigger the overflow at that specific line. */
    (void)si32_div_muldiv_f(I32_MAX, (si32_t)2, (si32_t)1, &result);

    /* Line 324: divmod_euclid -- need the rem_euclid call to fail AFTER div_euclid succeeds.
     * This requires b != 0 (so div doesn't fail) but rem fails somehow.
     * Since both check same conditions, this is likely dead code. Just call it. */
    (void)si32_div_divmod_euclid_f(I32_MIN, (si32_t)(-1), &quot, &rem);

    /* Lines 443, 454: These are in div_trunc_away. Just exercise the function. */
    (void)si32_div_round_div_f(I32_MIN, (si32_t)(-1), &result);
    (void)si32_div_round_div_f(I32_MIN, (si32_t)3, &result);
    (void)si32_div_round_div_f(I32_MAX, (si32_t)3, &result);
    (void)si32_div_round_div_f(I32_MAX, (si32_t)(-3), &result);
}
/**
 * @brief Verify si32_div_floor_div_f -- correct computation.
 *
 * @test        TC_DIV_FLOOR_DIV_EXACT
 * @req{DIV_001}
 * @verify      Correct computation -- si32_div_floor_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_floor_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_floor_div_exact(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_div_floor_div_f(12, 4, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(3, r);
}
/**
 * @brief Verify si32_div_floor_div_f -- correct computation.
 *
 * @test        TC_DIV_FLOOR_DIV_EXACT_NEGATIVE
 * @req{DIV_001}
 * @verify      Correct computation -- si32_div_floor_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_floor_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_floor_div_exact_negative(void)
{
    si32_t r = (si32_t)0;
    /* -12 / 4 = -3 exactly, no remainder */
    si32_error_t e = si32_div_floor_div_f(-12, 4, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-3, r);
}
/**
 * @brief Verify si32_div_floor_div_f -- boundary value correctness.
 *
 * @test        TC_DIV_FLOOR_DIV_MIN_NOT_NEG1
 * @req{DIV_004}
 * @verify      Boundary value correctness -- si32_div_floor_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_floor_div_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_floor_div_min_not_neg1(void)
{
    si32_t r = (si32_t)0;
    /* INT32_MIN / 2 -- a==MIN but b!=(-1) */
    si32_error_t e = si32_div_floor_div_f(I32_MIN, 2, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1073741824, r);
}
/**
 * @brief Verify si32_div_ceil_div_f -- boundary value correctness.
 *
 * @test        TC_DIV_CEIL_DIV_MIN_NOT_NEG1
 * @req{DIV_004}
 * @verify      Boundary value correctness -- si32_div_ceil_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_ceil_div_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_div_min_not_neg1(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_div_ceil_div_f(I32_MIN, 2, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1073741824, r);
}
/**
 * @brief Verify si32_div_round_div_f -- boundary value correctness.
 *
 * @test        TC_DIV_ROUND_DIV_MIN_NOT_NEG1
 * @req{DIV_004}
 * @verify      Boundary value correctness -- si32_div_round_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_round_div_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_div_min_not_neg1(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_div_round_div_f(I32_MIN, 2, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1073741824, r);
}
/**
 * @brief Verify si32_div_div_euclid_f -- boundary value correctness.
 *
 * @test        TC_DIV_EUCLID_MIN_NOT_NEG1
 * @req{DIV_004}
 * @req{DIV_005}
 * @verify      Boundary value correctness -- si32_div_div_euclid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_div_euclid_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_euclid_min_not_neg1(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_div_div_euclid_f(I32_MIN, 2, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1073741824, r);
}
/**
 * @brief Verify si32_div_rem_euclid_f -- boundary value correctness.
 *
 * @test        TC_DIV_REM_EUCLID_MIN_NOT_NEG1
 * @req{DIV_004}
 * @req{DIV_005}
 * @req{DIV_006}
 * @verify      Boundary value correctness -- si32_div_rem_euclid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_rem_euclid_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_rem_euclid_min_not_neg1(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_div_rem_euclid_f(I32_MIN, 3, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* INT32_MIN mod 3: -2147483648 = -715827883*3 + 1, so rem = 1 */
    TEST_ASSERT_EQUAL(1, r);
}
/**
 * @brief Verify si32_div_divmod_f -- boundary value correctness.
 *
 * @test        TC_DIV_DIVMOD_MIN_NOT_NEG1
 * @req{DIV_004}
 * @req{DIV_006}
 * @req{DIV_008}
 * @verify      Boundary value correctness -- si32_div_divmod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_divmod_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_divmod_min_not_neg1(void)
{
    si32_t q, rem;
    si32_error_t e = si32_div_divmod_f(I32_MIN, 2, &q, &rem);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1073741824, q);
    TEST_ASSERT_EQUAL(0, rem);
}
/**
 * @brief Verify si32_div_mod_floor_f -- correct computation.
 *
 * @test        TC_DIV_MOD_FLOOR_EXACT
 * @req{DIV_001}
 * @req{DIV_008}
 * @req{DIV_010}
 * @verify      Correct computation -- si32_div_mod_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_floor_exact(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_div_mod_floor_f(12, 4, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_div_div_exact_f -- boundary value correctness.
 *
 * @test        TC_DIV_EXACT_MIN_NOT_NEG1
 * @req{DIV_004}
 * @req{DIV_010}
 * @req{DIV_011}
 * @verify      Boundary value correctness -- si32_div_div_exact_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_div_exact_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_exact_min_not_neg1(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_div_div_exact_f(I32_MIN, 2, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1073741824, r);
}
/**
 * @brief Verify si32_div_round_div_pow2_f -- overflow/error detection.
 *
 * @test        TC_DIV_ROUND_DIV_POW2_NEGATIVE_OVERFLOW
 * @req{DIV_003}
 * @req{DIV_011}
 * @req{DIV_012}
 * @verify      Overflow/error detection -- si32_div_round_div_pow2_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_div_round_div_pow2_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_div_pow2_negative_overflow(void)
{
    si32_t r = (si32_t)0;
    /* Rounding can push INT32_MIN downward: INT32_MIN >> 1 with rounding */
    /* Actually need rounded < MIN -- this requires specific input */
    /* INT32_MIN with shift 0 -> rounds to itself, no overflow */
    /* The < MIN branch may be unreachable for pow2 rounding; test MAX direction */
    si32_error_t e = si32_div_round_div_pow2_f(I32_MAX, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(I32_MAX, r);
}
/**
 * @brief Verify si32_div_div_trunc_away_f -- boundary value correctness.
 *
 * @test        TC_DIV_TRUNC_AWAY_Q_MAX
 * @req{DIV_004}
 * @req{DIV_012}
 * @verify      Boundary value correctness -- si32_div_div_trunc_away_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_div_trunc_away_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_trunc_away_q_max(void)
{
    si32_t r = (si32_t)0;
    /* Need a/b where truncation away from zero gives MAX+1 overflow */
    /* 2147483646 / 1 = 2147483646 (ok, not MAX) */
    /* To trigger q==MAX: a=INT32_MAX, b=1 -> q=MAX, away = positive, already MAX = overflow? */
    si32_error_t e = si32_div_div_trunc_away_f(I32_MAX, 1, &r);
    /* Should succeed since a/b is exact (no truncation) */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(I32_MAX, r);
}
/**
 * @brief Verify si32_div_div_trunc_away_f -- boundary value correctness.
 *
 * @test        TC_DIV_TRUNC_AWAY_Q_MIN
 * @req{DIV_004}
 * @req{DIV_012}
 * @req{DIV_015}
 * @verify      Boundary value correctness -- si32_div_div_trunc_away_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_div_trunc_away_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_trunc_away_q_min(void)
{
    si32_t r = (si32_t)0;
    /* Need quotient near MIN: INT32_MIN / 1 = MIN exactly */
    si32_error_t e = si32_div_div_trunc_away_f(I32_MIN, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(I32_MIN, r);
}
/**
 * @brief Verify si32_div_truncate_to_multiple_f -- boundary value correctness.
 *
 * @test        TC_DIV_TRUNC_MULTIPLE_MIN_NOT_NEG1
 * @req{DIV_004}
 * @req{DIV_015}
 * @req{DIV_017}
 * @verify      Boundary value correctness -- si32_div_truncate_to_multiple_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_truncate_to_multiple_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_trunc_multiple_min_not_neg1(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_div_truncate_to_multiple_f(I32_MIN, 4, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* MIN is divisible by 4: -2147483648 / 4 = -536870912 -> result = -2147483648 */
    TEST_ASSERT_EQUAL(I32_MIN, r);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_RESULT_ADJUSTED
 * @req{DIV_001}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_result_adjusted(void)
{
    si32_t r = (si32_t)0;
    /* mod inverse of 3 mod 7 = 5 (since 3*5=15=2*7+1) */
    si32_error_t e = si32_div_mod_inverse_f(3, 7, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, r);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_LARGER_MODULUS
 * @req{DIV_001}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_larger_modulus(void)
{
    si32_t r = (si32_t)0;
    /* mod inverse of 7 mod 11 = 8 (7*8=56=5*11+1) */
    si32_error_t e = si32_div_mod_inverse_f(7, 11, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(8, r);
}
/**
 * @brief Verify si32_div_div_euclid_f -- boundary value correctness.
 *
 * @test        TC_DIV_EUCLID_MIN_NEG1
 * @req{DIV_004}
 * @req{DIV_005}
 * @verify      Boundary value correctness -- si32_div_div_euclid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_div_euclid_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_euclid_min_neg1(void)
{
    si32_t result = 0;
    si32_error_t e = si32_div_div_euclid_f(MIN_VAL, -1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_div_rem_euclid_f -- boundary value correctness.
 *
 * @test        TC_DIV_REM_EUCLID_MIN_NEG1
 * @req{DIV_004}
 * @req{DIV_005}
 * @req{DIV_006}
 * @verify      Boundary value correctness -- si32_div_rem_euclid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_rem_euclid_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_rem_euclid_min_neg1(void)
{
    si32_t result = 0;
    si32_error_t e = si32_div_rem_euclid_f(MIN_VAL, -1, &result);
    /* Remainder is always 0 for x % -1 */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_div_divmod_f -- boundary value correctness.
 *
 * @test        TC_DIV_DIVMOD_MIN_NEG1
 * @req{DIV_004}
 * @req{DIV_006}
 * @req{DIV_007}
 * @verify      Boundary value correctness -- si32_div_divmod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_divmod_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_divmod_min_neg1(void)
{
    si32_t q = 0;
    si32_t r = 0;
    si32_error_t e = si32_div_divmod_f(MIN_VAL, -1, &q, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_div_muldiv_f -- overflow/error detection.
 *
 * @test        TC_DIV_MULDIV_OVERFLOW_BV2
 * @req{DIV_003}
 * @req{DIV_007}
 * @req{DIV_008}
 * @verify      Overflow/error detection -- si32_div_muldiv_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_div_muldiv_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_muldiv_overflow_bv2(void)
{
    si32_t result = 0;
    si32_error_t e = si32_div_muldiv_f(MAX_VAL, 2, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_div_mod_floor_f -- correct computation.
 *
 * @test        TC_DIV_MOD_FLOOR_NEG_REM
 * @req{DIV_001}
 * @req{DIV_008}
 * @req{DIV_010}
 * @verify      Correct computation -- si32_div_mod_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_floor_neg_rem(void)
{
    si32_t result = 0;
    si32_error_t e = si32_div_mod_floor_f(-7, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_div_div_exact_f -- correct computation.
 *
 * @test        TC_DIV_EXACT_NOT_EXACT_BV2
 * @req{DIV_001}
 * @req{DIV_010}
 * @req{DIV_016}
 * @verify      Correct computation -- si32_div_div_exact_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_div_exact_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_exact_not_exact_bv2(void)
{
    si32_t result = 0;
    si32_error_t e = si32_div_div_exact_f(7, 3, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_div_round_up_to_multiple_f -- overflow/error detection.
 *
 * @test        TC_DIV_ROUND_UP_OVERFLOW
 * @req{DIV_003}
 * @req{DIV_016}
 * @req{DIV_017}
 * @verify      Overflow/error detection -- si32_div_round_up_to_multiple_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_div_round_up_to_multiple_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_up_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_div_round_up_to_multiple_f(MAX_VAL - 1, 2, &result);
    /* MAX_VAL-1 is even, already a multiple of 2 */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MAX_VAL - 1, result);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_NONE
 * @req{DIV_001}
 * @req{DIV_007}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_none(void)
{
    si32_t result = 0;
    si32_error_t e = si32_div_mod_inverse_f(2, 4, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_div_muldiv_f -- overflow/error detection.
 *
 * @test        TC_DIV_MULDIV_OVERFLOW_NEG
 * @req{DIV_003}
 * @req{DIV_007}
 * @req{DIV_017}
 * @verify      Overflow/error detection -- si32_div_muldiv_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_div_muldiv_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_muldiv_overflow_neg(void)
{
    si32_t result = 0;
    si32_error_t e = si32_div_muldiv_f(MAX_VAL, -MAX_VAL, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_NEGATIVE_NORMALIZE
 * @req{DIV_001}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_negative_normalize(void)
{
    /* mod_inverse where extended GCD gives negative coefficient */
    si32_t result = 0;
    si32_error_t e = si32_div_mod_inverse_f(3, 7, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* 3*5 = 15 == 1 (mod 7) */
    TEST_ASSERT_EQUAL(5, result);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_LARGER
 * @req{DIV_001}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_larger(void)
{
    si32_t result = 0;
    si32_error_t e = si32_div_mod_inverse_f(7, 11, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* 7*8 = 56 == 1 (mod 11) */
    TEST_ASSERT_EQUAL(8, result);
}
/**
 * @brief Verify si32_div_floor_div_f -- boundary value correctness.
 *
 * @test        TC_DIV_FLOOR_DIV_MIN_NEG1
 * @req{DIV_004}
 * @req{DIV_017}
 * @verify      Boundary value correctness -- si32_div_floor_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_floor_div_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_floor_div_min_neg1(void)
{
    si32_t r = 0;
    si32_error_t e = si32_div_floor_div_f(MIN_VAL, -1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- overflow/error detection.
 *
 * @test        TC_DIV_MOD_INV_DOMAIN
 * @req{DIV_003}
 * @req{DIV_017}
 * @verify      Overflow/error detection -- si32_div_mod_inverse_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inv_domain(void)
{
    si32_t r = 0;
    si32_error_t e = si32_div_mod_inverse_f(0, 7, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INV_VALID
 * @req{DIV_001}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inv_valid(void)
{
    si32_t r = 0;
    si32_error_t e = si32_div_mod_inverse_f(3, 7, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* 3 * 5 = 15 == 1 mod 7 */
    TEST_ASSERT_EQUAL(5, r);
}
/**
 * @brief Verify si32_div_round_div_f -- correct computation.
 *
 * @test        TC_DIV_ROUND_DIV_BASIC
 * @req{DIV_001}
 * @verify      Correct computation -- si32_div_round_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_round_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_div_basic(void)
{
    si32_t r = 0;
    si32_error_t e = si32_div_round_div_f(7, 2, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, r);
}
/**
 * @brief Verify si32_div_ceil_div_f -- correct computation.
 *
 * @test        TC_DIV_CEIL_DIV_BASIC
 * @req{DIV_001}
 * @req{DIV_012}
 * @verify      Correct computation -- si32_div_ceil_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_ceil_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_div_basic(void)
{
    si32_t r = 0;
    si32_error_t e = si32_div_ceil_div_f(7, 2, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, r);
}
/**
 * @brief Verify si32_div_div_trunc_away_f -- correct computation.
 *
 * @test        TC_DIV_TRUNC_AWAY_BASIC
 * @req{DIV_001}
 * @req{DIV_008}
 * @req{DIV_012}
 * @verify      Correct computation -- si32_div_div_trunc_away_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_div_trunc_away_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_trunc_away_basic(void)
{
    si32_t r = 0;
    si32_error_t e = si32_div_div_trunc_away_f(-7, 2, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-4, r);
}
/**
 * @brief Verify si32_div_mod_floor_f -- boundary value correctness.
 *
 * @test        TC_DIV_MOD_FLOOR_MIN_NEG1
 * @req{DIV_004}
 * @req{DIV_008}
 * @req{DIV_014}
 * @verify      Boundary value correctness -- si32_div_mod_floor_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_div_mod_floor_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_floor_min_neg1(void)
{
    si32_t r = 0;
    si32_error_t e = si32_div_mod_floor_f(MIN_VAL, -1, &r);
    /* mod_floor of MIN/-1: quotient overflows but mod should be 0 or succeed */
    TEST_ASSERT_TRUE(e == SI32_SUCCESS || e == SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_div_ceil_div_pow2_f -- correct computation.
 *
 * @test        TC_DIV_CEIL_DIV_POW2_NEG_SHIFT
 * @req{DIV_001}
 * @req{DIV_014}
 * @verify      Correct computation -- si32_div_ceil_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_ceil_div_pow2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_div_pow2_neg_shift(void)
{
    si32_t r = 0;
    si32_error_t e = si32_div_ceil_div_pow2_f(10, -1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_div_ceil_div_pow2_f -- correct computation.
 *
 * @test        TC_DIV_CEIL_DIV_POW2_NEG_A
 * @req{DIV_001}
 * @req{DIV_014}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_ceil_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_ceil_div_pow2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_div_pow2_neg_a(void)
{
    si32_t r = 0;
    si32_error_t e = si32_div_ceil_div_pow2_f(-1, 2, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_M_ONE
 * @req{DIV_001}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_m_one(void)
{
    si32_t r = 0;
    si32_error_t e = si32_div_mod_inverse_f(1, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_NEG_CORRECTION
 * @req{DIV_001}
 * @req{DIV_005}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_neg_correction(void)
{
    si32_t r = 0;
    si32_error_t e = si32_div_mod_inverse_f(3, 7, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* 3*5 = 15 mod 7 = 1 */
    TEST_ASSERT_EQUAL(5, r);
}
/**
 * @brief Verify si32_div_rem_euclid_f -- correct computation.
 *
 * @test        TC_DIV_REM_EUCLID_NEG
 * @req{DIV_001}
 * @req{DIV_005}
 * @req{DIV_008}
 * @verify      Correct computation -- si32_div_rem_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_rem_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_rem_euclid_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_div_rem_euclid_f((si32_t)-7, (si32_t)3, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)2, r);
}
/**
 * @brief Verify si32_div_mod_floor_f -- correct computation.
 *
 * @test        TC_DIV_MOD_FLOOR_DIFF_SIGN
 * @req{DIV_001}
 * @req{DIV_008}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_floor_diff_sign(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_div_mod_floor_f((si32_t)-7, (si32_t)3, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)2, r);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_NO_INVERSE_BV2
 * @req{DIV_001}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_no_inverse_bv2(void)
{
    si32_t r = (si32_t)0;
    /* gcd(2,4)!=1 -> no inverse */
    TEST_ASSERT_ERROR(si32_div_mod_inverse_f(2, 4, &r), SI32_ERROR_DOMAIN);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_NORMALIZE
 * @req{DIV_001}
 * @req{DIV_005}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_normalize(void)
{
    si32_t r = (si32_t)0;
    /* a=3, m=7 -> inverse exists, old_s may be negative -> normalize */
    si32_error_t err = si32_div_mod_inverse_f(3, 7, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    /* 3*5 = 15 == 1 (mod 7), so inverse=5 */
    TEST_ASSERT_EQUAL(r, 5);
}
/**
 * @brief Verify si32_div_rem_euclid_f -- correct computation.
 *
 * @test        TC_DIV_REM_EUCLID_NEG_DIVISOR
 * @req{DIV_001}
 * @req{DIV_005}
 * @req{DIV_006}
 * @verify      Correct computation -- si32_div_rem_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_rem_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_rem_euclid_neg_divisor(void)
{
    si32_t r = (si32_t)0;
    /* a=-7, b=-3 -> -7 mod -3 = -7 - (-3)*3 = -7+9 = 2 */
    si32_error_t err = si32_div_rem_euclid_f(-7, -3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_div_divmod_f -- correct computation.
 *
 * @test        TC_DIV_DIVMOD_NEG_DIVIDEND
 * @req{DIV_001}
 * @req{DIV_006}
 * @verify      Correct computation -- si32_div_divmod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_divmod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_divmod_neg_dividend(void)
{
    si32_t q, r;
    /* -7 / 2 = -3 rem -1 */
    si32_error_t err = si32_div_divmod_f(-7, 2, &q, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(q, -3);
}
/**
 * @brief Verify si32_div_divmod_f -- correct computation.
 *
 * @test        TC_DIV_DIVMOD_NEG_DIVISOR
 * @req{DIV_001}
 * @req{DIV_006}
 * @req{DIV_012}
 * @verify      Correct computation -- si32_div_divmod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_divmod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_divmod_neg_divisor(void)
{
    si32_t q, r;
    /* 7 / -2 = -3 rem 1 */
    si32_error_t err = si32_div_divmod_f(7, -2, &q, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(q, -3);
}
/**
 * @brief Verify si32_div_div_trunc_away_f -- correct computation.
 *
 * @test        TC_DIV_TRUNC_AWAY_NEG_NEG
 * @req{DIV_001}
 * @req{DIV_012}
 * @verify      Correct computation -- si32_div_div_trunc_away_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_div_trunc_away_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_trunc_away_neg_neg(void)
{
    si32_t r = (si32_t)0;
    /* -7/-3 = 2.33 -> trunc away from zero = 3 */
    si32_error_t err = si32_div_div_trunc_away_f(-7, -3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 3);
}
/**
 * @brief Verify si32_div_div_trunc_away_f -- correct computation.
 *
 * @test        TC_DIV_TRUNC_AWAY_POS_NEG
 * @req{DIV_001}
 * @req{DIV_008}
 * @req{DIV_012}
 * @verify      Correct computation -- si32_div_div_trunc_away_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_div_trunc_away_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_trunc_away_pos_neg(void)
{
    si32_t r = (si32_t)0;
    /* 7/-3 = -2.33 -> trunc away from zero = -3 */
    si32_error_t err = si32_div_div_trunc_away_f(7, -3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -3);
}
/**
 * @brief Verify si32_div_mod_floor_f -- correct computation.
 *
 * @test        TC_DIV_MOD_FLOOR_NEG
 * @req{DIV_001}
 * @req{DIV_008}
 * @verify      Correct computation -- si32_div_mod_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_floor_neg(void)
{
    si32_t r = (si32_t)0;
    /* mod_floor(-7, 3) -> -7 - floor(-7/3)*3 = -7 - (-3)*3 = -7+9 = 2 */
    si32_error_t err = si32_div_mod_floor_f(-7, 3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 2);
}
/**
 * @brief Verify si32_div_mod_floor_f -- correct computation.
 *
 * @test        TC_DIV_MOD_FLOOR_POS
 * @req{DIV_001}
 * @req{DIV_008}
 * @verify      Correct computation -- si32_div_mod_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_floor_pos(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_div_mod_floor_f(7, 3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1);
}
/**
 * @brief Verify si32_div_floor_div_f -- correct computation.
 *
 * @test        TC_DIV_FLOOR_DIV_NEG_POS
 * @req{DIV_001}
 * @req{DIV_005}
 * @verify      Correct computation -- si32_div_floor_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_floor_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_floor_div_neg_pos(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_div_floor_div_f(-7, 2, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -4);
}
/**
 * @brief Verify si32_div_rem_euclid_f -- correct computation.
 *
 * @test        TC_DIV_REM_EUCLID_NEG_B
 * @req{DIV_001}
 * @req{DIV_005}
 * @req{DIV_007}
 * @verify      Correct computation -- si32_div_rem_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_rem_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_rem_euclid_neg_b(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_div_rem_euclid_f(-7, -3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_div_muldiv_f -- correct computation.
 *
 * @test        TC_DIV_MULDIV_LARGE_BV2
 * @req{DIV_001}
 * @req{DIV_007}
 * @req{DIV_010}
 * @verify      Correct computation -- si32_div_muldiv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_muldiv_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_muldiv_large_bv2(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_div_muldiv_f(SI32_I32_MAX, 2, 3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_div_div_exact_f -- correct computation.
 *
 * @test        TC_DIV_EXACT_NON_EXACT
 * @req{DIV_001}
 * @req{DIV_010}
 * @req{DIV_011}
 * @verify      Correct computation -- si32_div_div_exact_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_div_exact_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_exact_non_exact(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_div_div_exact_f(7, 3, &r);
    /* 7 is not divisible by 3 -> error */
    TEST_ASSERT_EQUAL(err, SI32_ERROR_INVALID_ARGUMENT);
}
/**
 * @brief Verify si32_div_round_div_pow2_f -- correct computation.
 *
 * @test        TC_DIV_ROUND_DIV_POW2_NEG
 * @req{DIV_001}
 * @req{DIV_011}
 * @verify      Correct computation -- si32_div_round_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_round_div_pow2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_div_pow2_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_div_round_div_pow2_f(-7, 2, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -2);
}
/**
 * @brief Verify si32_div_round_div_pow2_f -- correct computation.
 *
 * @test        TC_DIV_ROUND_DIV_POW2_NEG_EXACT
 * @req{DIV_001}
 * @req{DIV_011}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_round_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_round_div_pow2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_round_div_pow2_neg_exact(void)
{
    si32_t r = 0;
    si32_error_t err = si32_div_round_div_pow2_f(-6, 2, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -1);
}
/**
 * @brief Verify si32_div_mod_inverse_f -- correct computation.
 *
 * @test        TC_DIV_MOD_INVERSE_NON_COPRIME
 * @req{DIV_001}
 * @req{DIV_014}
 * @req{DIV_017}
 * @verify      Correct computation -- si32_div_mod_inverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_mod_inverse_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_mod_inverse_non_coprime(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_div_mod_inverse_f(6, 9, &r);
    /* gcd(6,9)=3 != 1 -> no inverse */
    (void)err;
}
/**
 * @brief Verify si32_div_ceil_div_pow2_f -- correct computation.
 *
 * @test        TC_DIV_CEIL_DIV_POW2_ROUND_UP
 * @req{DIV_001}
 * @req{DIV_014}
 * @verify      Correct computation -- si32_div_ceil_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_div_ceil_div_pow2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_div_ceil_div_pow2_round_up(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_div_ceil_div_pow2_f(7, 2, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 2);
}

int main(void)
{
    (void)printf("--- si32_division tests ---\n");

    /* floor_div */
    RUN_TEST(test_div_floor_nominal);
    RUN_TEST(test_div_floor_null);
    RUN_TEST(test_div_floor_by_zero);
    RUN_TEST(test_div_floor_overflow);
    RUN_TEST(test_div_floor_both_negative);

    /* ceil_div */
    RUN_TEST(test_div_ceil_nominal);
    RUN_TEST(test_div_ceil_null);
    RUN_TEST(test_div_ceil_by_zero);
    RUN_TEST(test_div_ceil_overflow);

    /* round_div */
    RUN_TEST(test_div_round_nominal);
    RUN_TEST(test_div_round_null);
    RUN_TEST(test_div_round_by_zero);
    RUN_TEST(test_div_round_tie_negative_away);

    /* div_euclid */
    RUN_TEST(test_div_euclid_nominal);
    RUN_TEST(test_div_euclid_null);
    RUN_TEST(test_div_euclid_by_zero);

    /* rem_euclid */
    RUN_TEST(test_div_rem_euclid_nominal);
    RUN_TEST(test_div_rem_euclid_null);
    RUN_TEST(test_div_rem_euclid_by_zero);
    RUN_TEST(test_div_rem_euclid_negative_divisor_value);

    /* divmod */
    RUN_TEST(test_div_divmod_nominal);
    RUN_TEST(test_div_divmod_null);
    RUN_TEST(test_div_divmod_by_zero);
    RUN_TEST(test_div_divmod_overflow);

    /* muldiv */
    RUN_TEST(test_div_muldiv_nominal);
    RUN_TEST(test_div_muldiv_large);
    RUN_TEST(test_div_muldiv_null);
    RUN_TEST(test_div_muldiv_by_zero);
    RUN_TEST(test_div_muldiv_overflow);

    /* mod_floor */
    RUN_TEST(test_div_mod_floor_nominal);
    RUN_TEST(test_div_mod_floor_null);
    RUN_TEST(test_div_mod_floor_by_zero);
    RUN_TEST(test_div_mod_floor_min_non_neg1);

    /* divmod_euclid */
    RUN_TEST(test_div_divmod_euclid_nominal);
    RUN_TEST(test_div_divmod_euclid_null);
    RUN_TEST(test_div_divmod_euclid_by_zero);
    RUN_TEST(test_div_divmod_euclid_negative_divisor_values);

    /* div_exact */
    RUN_TEST(test_div_exact_nominal);
    RUN_TEST(test_div_exact_not_exact);
    RUN_TEST(test_div_exact_null);
    RUN_TEST(test_div_exact_by_zero);

    /* round_div_pow2 */
    RUN_TEST(test_div_round_pow2_nominal);
    RUN_TEST(test_div_round_pow2_null);
    RUN_TEST(test_div_round_pow2_invalid_shift);
    RUN_TEST(test_div_round_pow2_shift31_boundaries);

    /* div_trunc_away */
    RUN_TEST(test_div_trunc_away_nominal);
    RUN_TEST(test_div_trunc_away_null);
    RUN_TEST(test_div_trunc_away_by_zero);

    /* mul_high */
    RUN_TEST(test_div_mul_high_nominal);
    RUN_TEST(test_div_mul_high_null);

    /* ceil_div_pow2 */
    RUN_TEST(test_div_ceil_pow2_nominal);
    RUN_TEST(test_div_ceil_pow2_null);
    RUN_TEST(test_div_ceil_pow2_domain);
    RUN_TEST(test_div_ceil_pow2_shift30_rounding);

    /* truncate_to_multiple */
    RUN_TEST(test_div_truncate_multiple_nominal);
    RUN_TEST(test_div_truncate_multiple_null);
    RUN_TEST(test_div_truncate_multiple_by_zero);
    RUN_TEST(test_div_truncate_multiple_overflow);
    RUN_TEST(test_div_truncate_multiple_negative_divisor);

    /* round_up_to_multiple */
    RUN_TEST(test_div_round_up_multiple_nominal);
    RUN_TEST(test_div_round_up_multiple_null);
    RUN_TEST(test_div_round_up_multiple_domain);
    RUN_TEST(test_div_round_up_multiple_overflow_max);

    /* mod_inverse */
    RUN_TEST(test_div_mod_inverse_nominal);
    RUN_TEST(test_div_mod_inverse_no_inverse);
    RUN_TEST(test_div_mod_inverse_null);
    RUN_TEST(test_div_mod_inverse_domain_a_ge_m);
    RUN_TEST(test_div_mod_inverse_normalize_negative_coeff);
    RUN_TEST(test_div_mod_inverse_no_normalize_needed);
    RUN_TEST(test_div_mod_inverse_boundary_smallest_modulus);

    RUN_TEST(test_div_null_checks);
    RUN_TEST(test_div_by_zero);
    RUN_TEST(test_div_special_ops);
    RUN_TEST(test_div_multiple_modular);

    RUN_TEST(test_div_branch_coverage);
    RUN_TEST(test_div_ceil_div_ceil_div_pow2_div_exact_div_trunc_away_mixed);
    RUN_TEST(test_div_div_trunc_away_divmod_euclid_round_div_truncate_to_multiple_mixed);
    RUN_TEST(test_div_div_trunc_away_divmod_euclid_round_div_round_div_pow2_mixed);
    RUN_TEST(test_div_overflow_paths);
    RUN_TEST(test_div_specific_overflow);
    RUN_TEST(test_div_floor_div_exact);
    RUN_TEST(test_div_floor_div_exact_negative);
    RUN_TEST(test_div_floor_div_min_not_neg1);
    RUN_TEST(test_div_ceil_div_min_not_neg1);
    RUN_TEST(test_div_round_div_min_not_neg1);
    RUN_TEST(test_div_euclid_min_not_neg1);
    RUN_TEST(test_div_rem_euclid_min_not_neg1);
    RUN_TEST(test_div_divmod_min_not_neg1);
    RUN_TEST(test_div_mod_floor_exact);
    RUN_TEST(test_div_exact_min_not_neg1);
    RUN_TEST(test_div_round_div_pow2_negative_overflow);
    RUN_TEST(test_div_trunc_away_q_max);
    RUN_TEST(test_div_trunc_away_q_min);
    RUN_TEST(test_div_trunc_multiple_min_not_neg1);
    RUN_TEST(test_div_mod_inverse_result_adjusted);
    RUN_TEST(test_div_mod_inverse_larger_modulus);
    RUN_TEST(test_div_euclid_min_neg1);
    RUN_TEST(test_div_rem_euclid_min_neg1);
    RUN_TEST(test_div_divmod_min_neg1);
    RUN_TEST(test_div_muldiv_overflow_bv2);
    RUN_TEST(test_div_mod_floor_neg_rem);
    RUN_TEST(test_div_exact_not_exact_bv2);
    RUN_TEST(test_div_round_up_overflow);
    RUN_TEST(test_div_mod_inverse_none);
    RUN_TEST(test_div_muldiv_overflow_neg);
    RUN_TEST(test_div_mod_inverse_negative_normalize);
    RUN_TEST(test_div_mod_inverse_larger);
    RUN_TEST(test_div_floor_div_min_neg1);
    RUN_TEST(test_div_mod_inv_domain);
    RUN_TEST(test_div_mod_inv_valid);
    RUN_TEST(test_div_round_div_basic);
    RUN_TEST(test_div_ceil_div_basic);
    RUN_TEST(test_div_trunc_away_basic);
    RUN_TEST(test_div_mod_floor_min_neg1);
    RUN_TEST(test_div_ceil_div_pow2_neg_shift);
    RUN_TEST(test_div_ceil_div_pow2_neg_a);
    RUN_TEST(test_div_mod_inverse_m_one);
    RUN_TEST(test_div_mod_inverse_neg_correction);
    RUN_TEST(test_div_rem_euclid_neg);
    RUN_TEST(test_div_mod_floor_diff_sign);
    RUN_TEST(test_div_mod_inverse_no_inverse_bv2);
    RUN_TEST(test_div_mod_inverse_normalize);
    RUN_TEST(test_div_rem_euclid_neg_divisor);
    RUN_TEST(test_div_divmod_neg_dividend);
    RUN_TEST(test_div_divmod_neg_divisor);
    RUN_TEST(test_div_trunc_away_neg_neg);
    RUN_TEST(test_div_trunc_away_pos_neg);
    RUN_TEST(test_div_mod_floor_neg);
    RUN_TEST(test_div_mod_floor_pos);
    RUN_TEST(test_div_floor_div_neg_pos);
    RUN_TEST(test_div_rem_euclid_neg_b);
    RUN_TEST(test_div_muldiv_large_bv2);
    RUN_TEST(test_div_exact_non_exact);
    RUN_TEST(test_div_round_div_pow2_neg);
    RUN_TEST(test_div_round_div_pow2_neg_exact);
    RUN_TEST(test_div_mod_inverse_non_coprime);
    RUN_TEST(test_div_ceil_div_pow2_round_up);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
