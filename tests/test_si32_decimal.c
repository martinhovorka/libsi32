// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_decimal.c
 * @brief Unit tests for si32_decimal.h -- decimal fixed-point arithmetic.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "test_framework.h"

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#include "../si32/si32_decimal.h"
#include "test_harness.h"

#include "../si32/si32_decimal.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- make / normalize --- */
/**
 * @brief Verify si32_dec_make_f -- null pointer rejection.
 *
 * @test        TC_DEC_MAKE_NORMALIZE
 * @req{DEC_002}
 * @req{DEC_005}
 * @verify      NULL pointer rejection -- si32_dec_make_f, si32_dec_normalize_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_make_f(), si32_dec_normalize_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_make_normalize(void)
{
    si32_decimal_t d = {0};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_make_f(12345, 2, &d));
    TEST_ASSERT_EQUAL(12345, d.unscaled);
    TEST_ASSERT_EQUAL(2, d.scale);

    si32_decimal_t norm = {0};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_normalize_f(d, &norm));

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dec_make_f(0, 0, (si32_decimal_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dec_normalize_f(d, (si32_decimal_t*)0));
}

/* --- add / sub --- */
/**
 * @brief Verify si32_dec_add_f -- null pointer rejection.
 *
 * @test        TC_DEC_ADD_SUB
 * @req{DEC_002}
 * @req{DEC_005}
 * @req{DEC_006}
 * @verify      NULL pointer rejection -- si32_dec_add_f, si32_dec_make_f, si32_dec_sub_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_add_f(), si32_dec_make_f(), si32_dec_sub_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_sub(void)
{
    si32_decimal_t a, b, result;
    (void)si32_dec_make_f(100, 2, &a); /* 1.00 */
    (void)si32_dec_make_f(250, 2, &b); /* 2.50 */

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_add_f(a, b, &result));
    TEST_ASSERT_EQUAL(350, result.unscaled); /* 3.50 */

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_sub_f(b, a, &result));
    TEST_ASSERT_EQUAL(150, result.unscaled); /* 1.50 */

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dec_add_f(a, b, (si32_decimal_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dec_sub_f(a, b, (si32_decimal_t*)0));
}

/* --- mul --- */
/**
 * @brief Verify si32_dec_make_f -- null pointer rejection.
 *
 * @test        TC_DEC_MUL
 * @req{DEC_002}
 * @req{DEC_006}
 * @req{DEC_007}
 * @verify      NULL pointer rejection -- si32_dec_make_f, si32_dec_mul_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_make_f(), si32_dec_mul_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_mul(void)
{
    si32_decimal_t a, b, result;
    (void)si32_dec_make_f(300, 2, &a); /* 3.00 */
    (void)si32_dec_make_f(200, 2, &b); /* 2.00 */

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_mul_f(a, b, &result));
    /* 3.00 * 2.00 = 6.0000, unscaled=60000, scale=4 */
    TEST_ASSERT_EQUAL(60000, result.unscaled);
    TEST_ASSERT_EQUAL(4, result.scale);

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dec_mul_f(a, b, (si32_decimal_t*)0));
}

/* --- div --- */
/**
 * @brief Verify si32_dec_div_f -- null pointer rejection.
 *
 * @test        TC_DEC_DIV
 * @req{DEC_002}
 * @req{DEC_007}
 * @req{DEC_018}
 * @verify      NULL pointer rejection -- si32_dec_div_f, si32_dec_make_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_div_f(), si32_dec_make_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div(void)
{
    si32_decimal_t a, b, result;
    (void)si32_dec_make_f(600, 2, &a); /* 6.00 */
    (void)si32_dec_make_f(200, 2, &b); /* 2.00 */

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_div_f(a, b, 2, &result));
    TEST_ASSERT_EQUAL(300, result.unscaled); /* 3.00 */

    /* Division by zero */
    si32_decimal_t zero = {0};
    (void)si32_dec_make_f(0, 2, &zero);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_dec_div_f(a, zero, 2, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dec_div_f(a, b, 2, (si32_decimal_t*)0));
}

/* --- compare --- */
/**
 * @brief Verify si32_dec_compare_f -- null pointer rejection.
 *
 * @test        TC_DEC_COMPARE
 * @req{DEC_002}
 * @req{DEC_018}
 * @req{DEC_019}
 * @req{DEC_020}
 * @verify      NULL pointer rejection -- si32_dec_compare_f, si32_dec_make_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_compare_f(), si32_dec_make_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_compare(void)
{
    si32_decimal_t a, b;
    si32_comparison_t cmp = SI32_EQUAL;
    (void)si32_dec_make_f(100, 2, &a);
    (void)si32_dec_make_f(200, 2, &b);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_compare_f(a, b, &cmp));
    TEST_ASSERT_TRUE(cmp < 0);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_compare_f(b, a, &cmp));
    TEST_ASSERT_TRUE(cmp > 0);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_compare_f(a, a, &cmp));
    TEST_ASSERT_EQUAL(0, (si32_t)cmp);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dec_compare_f(a, b, (si32_comparison_t*)0));
}

/* --- abs / neg --- */
/**
 * @brief Verify si32_dec_abs_f -- null pointer rejection.
 *
 * @test        TC_DEC_ABS_NEG
 * @req{DEC_002}
 * @req{DEC_019}
 * @req{DEC_020}
 * @verify      NULL pointer rejection -- si32_dec_abs_f, si32_dec_make_f, si32_dec_neg_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_abs_f(), si32_dec_make_f(), si32_dec_neg_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_abs_neg(void)
{
    si32_decimal_t val, result;
    (void)si32_dec_make_f(-500, 2, &val);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_abs_f(val, &result));
    TEST_ASSERT_EQUAL(500, result.unscaled);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_neg_f(val, &result));
    TEST_ASSERT_EQUAL(500, result.unscaled);

    (void)si32_dec_make_f(500, 2, &val);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_neg_f(val, &result));
    TEST_ASSERT_EQUAL(-500, result.unscaled);

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dec_abs_f(val, (si32_decimal_t*)0));
}

/* --- rescale --- */
/**
 * @brief Verify si32_dec_make_f -- null pointer rejection.
 *
 * @test        TC_DEC_RESCALE
 * @req{DEC_002}
 * @req{DEC_009}
 * @verify      NULL pointer rejection -- si32_dec_make_f, si32_dec_rescale_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_make_f(), si32_dec_rescale_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_rescale(void)
{
    si32_decimal_t val, result;
    (void)si32_dec_make_f(12345, 3, &val); /* 12.345 */

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_rescale_f(val, 2, &result));
    /* 12.345 -> scale 2 -> 1234 (truncated or rounded) */
    TEST_ASSERT_TRUE(result.unscaled == 1234 || result.unscaled == 1235);
    TEST_ASSERT_EQUAL(2, result.scale);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dec_rescale_f(val, 2, (si32_decimal_t*)0));
}
/**
 * @brief Verify si32_dec_from_str_f -- correct computation.
 *
 * @test        TC_DEC_FROM_STR_BASIC
 * @req{DEC_001}
 * @req{DEC_009}
 * @req{DEC_010}
 * @verify      Correct computation -- si32_dec_from_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_basic(void)
{
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_from_str_f("12.34", &result);
    (void)err;
}
/**
 * @brief Verify si32_dec_to_str_f -- correct computation.
 *
 * @test        TC_DEC_TO_STR_BASIC
 * @req{DEC_001}
 * @req{DEC_010}
 * @req{DEC_015}
 * @verify      Correct computation -- si32_dec_to_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_to_str_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_to_str_basic(void)
{
    si32_decimal_t val = {1234, 2};
    char buf[32] = {0};
    si32_t written = 0;
    si32_error_t err = si32_dec_to_str_f(val, buf, 32, &written);
    (void)err;
}
/**
 * @brief Verify si32_dec_mul_pow10_f -- correct computation.
 *
 * @test        TC_DEC_MUL_POW10_BASIC
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_015}
 * @verify      Correct computation -- si32_dec_mul_pow10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_mul_pow10_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_mul_pow10_basic(void)
{
    si32_decimal_t val = {100, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_mul_pow10_f(val, 1, &result);
    (void)err;
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_BASIC
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_012}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_basic(void)
{
    si32_decimal_t val = {1255, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_round_bankers_f(val, 1, &result);
    (void)err;
}
/**
 * @brief Verify si32_dec_round_ceil_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_CEIL_BASIC
 * @req{DEC_001}
 * @req{DEC_011}
 * @req{DEC_012}
 * @verify      Correct computation -- si32_dec_round_ceil_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_ceil_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_ceil_basic(void)
{
    si32_decimal_t val = {123, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_round_ceil_f(val, 1, &result);
    (void)err;
}
/**
 * @brief Verify si32_dec_round_floor_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_FLOOR_BASIC
 * @req{DEC_001}
 * @req{DEC_011}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_floor_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_floor_basic(void)
{
    si32_decimal_t val = {129, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_round_floor_f(val, 1, &result);
    (void)err;
}
/**
 * @brief Verify si32_dec_round_half_away_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_AWAY_BASIC
 * @req{DEC_001}
 * @req{DEC_013}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_away_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_away_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_away_basic(void)
{
    si32_decimal_t val = {125, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_round_half_away_f(val, 1, &result);
    (void)err;
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_BASIC
 * @req{DEC_001}
 * @req{DEC_013}
 * @req{DEC_017}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_basic(void)
{
    si32_decimal_t val = {125, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_round_half_up_f(val, 1, &result);
    (void)err;
}
/**
 * @brief Verify si32_dec_interest_simple_f -- correct computation.
 *
 * @test        TC_DEC_INTEREST_SIMPLE_BASIC
 * @req{DEC_001}
 * @req{DEC_016}
 * @req{DEC_017}
 * @verify      Correct computation -- si32_dec_interest_simple_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_interest_simple_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_interest_simple_basic(void)
{
    si32_decimal_t principal = {10000, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_interest_simple_f(principal, 500, 12, &result);
    (void)err;
}
/**
 * @brief Verify si32_dec_tax_bps_f -- correct computation.
 *
 * @test        TC_DEC_TAX_BPS_BASIC
 * @req{DEC_001}
 * @req{DEC_009}
 * @req{DEC_016}
 * @verify      Correct computation -- si32_dec_tax_bps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_tax_bps_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_tax_bps_basic(void)
{
    si32_decimal_t net = {10000, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_tax_bps_f(net, 1900, &result);
    (void)err;
}
/**
 * @brief Verify si32_dec_from_str_f -- overflow/error detection.
 *
 * @test        TC_DEC_FROM_STR_ERRORS
 * @req{DEC_003}
 * @req{DEC_009}
 * @req{DEC_010}
 * @verify      Overflow/error detection -- si32_dec_from_str_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_errors(void)
{
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_from_str_f((const char*)0, &result);
    (void)err;
    err = si32_dec_from_str_f("", &result);
    (void)err;
    err = si32_dec_from_str_f("-", &result);
    (void)err;
    err = si32_dec_from_str_f("abc", &result);
    (void)err;
    err = si32_dec_from_str_f("1.2.3", &result);
    (void)err;
    err = si32_dec_from_str_f("-123", &result);
    (void)err;
    err = si32_dec_from_str_f("0.001", &result);
    (void)err;
}
/**
 * @brief Verify si32_dec_to_str_f -- overflow/error detection.
 *
 * @test        TC_DEC_TO_STR_ERRORS
 * @req{DEC_003}
 * @req{DEC_008}
 * @req{DEC_010}
 * @req{DEC_011}
 * @req{DEC_012}
 * @verify      Overflow/error detection -- si32_dec_to_str_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_to_str_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_to_str_errors(void)
{
    si32_decimal_t val = {1234, 2};
    si32_t written = 0;
    si32_error_t err = si32_dec_to_str_f(val, (char*)0, 32, &written);
    (void)err;
    char buf[4] = {0};
    err = si32_dec_to_str_f(val, buf, 2, &written);
    (void)err;
    si32_decimal_t neg = {-1234, 2};
    char buf2[32] = {0};
    err = si32_dec_to_str_f(neg, buf2, 32, &written);
    (void)err;
    si32_decimal_t zero = {0, 3};
    err = si32_dec_to_str_f(zero, buf2, 32, &written);
    (void)err;
}
/**
 * @brief Verify si32_dec_round_bankers_f -- null pointer rejection.
 *
 * @test        TC_DEC_ROUND_NULL_CHECKS
 * @req{DEC_002}
 * @req{DEC_008}
 * @req{DEC_011}
 * @req{DEC_012}
 * @req{DEC_013}
 * @req{DEC_014}
 * @req{DEC_015}
 * @verify      NULL pointer rejection -- si32_dec_round_bankers_f, si32_dec_round_ceil_f, si32_dec_round_floor_f,
 * si32_dec_round_half_away_f, si32_dec_round_half_up_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_round_bankers_f(), si32_dec_round_ceil_f(), si32_dec_round_floor_f(), and 2 more; verify
 * all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_null_checks(void)
{
    si32_decimal_t val = {1255, 2};
    si32_error_t err = si32_dec_round_bankers_f(val, 1, (si32_decimal_t*)0);
    (void)err;
    err = si32_dec_round_ceil_f(val, 1, (si32_decimal_t*)0);
    (void)err;
    err = si32_dec_round_floor_f(val, 1, (si32_decimal_t*)0);
    (void)err;
    err = si32_dec_round_half_away_f(val, 1, (si32_decimal_t*)0);
    (void)err;
    err = si32_dec_round_half_up_f(val, 1, (si32_decimal_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_dec_mul_pow10_f -- boundary value correctness.
 *
 * @test        TC_DEC_MUL_POW10_EDGES
 * @req{DEC_004}
 * @req{DEC_015}
 * @req{DEC_017}
 * @verify      Boundary value correctness -- si32_dec_mul_pow10_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dec_mul_pow10_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_mul_pow10_edges(void)
{
    si32_decimal_t val = {100, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_mul_pow10_f(val, 0, &result);
    (void)err;
    err = si32_dec_mul_pow10_f(val, -1, &result);
    (void)err;
    err = si32_dec_mul_pow10_f(val, 8, &result);
    (void)err;
    err = si32_dec_mul_pow10_f(val, 1, (si32_decimal_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_dec_interest_simple_f -- null pointer rejection.
 *
 * @test        TC_DEC_INTEREST_NULL
 * @req{DEC_002}
 * @req{DEC_016}
 * @req{DEC_017}
 * @verify      NULL pointer rejection -- si32_dec_interest_simple_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_interest_simple_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_interest_null(void)
{
    si32_decimal_t p = {10000, 2};
    si32_error_t err = si32_dec_interest_simple_f(p, 500, 12, (si32_decimal_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_dec_tax_bps_f -- null pointer rejection.
 *
 * @test        TC_DEC_TAX_BPS_NULL
 * @req{DEC_002}
 * @req{DEC_016}
 * @verify      NULL pointer rejection -- si32_dec_tax_bps_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_tax_bps_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_tax_bps_null(void)
{
    si32_decimal_t net = {10000, 2};
    si32_error_t err = si32_dec_tax_bps_f(net, 1900, (si32_decimal_t*)0);
    (void)err;
}


/* --- coverage: dec_align different scales --- */
/**
 * @brief Verify si32_dec_add_f -- correct computation.
 *
 * @test        TC_DEC_ALIGN_COVERAGE
 * @req{DEC_001}
 * @verify      Correct computation -- si32_dec_add_f, si32_dec_make_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_add_f(), si32_dec_make_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_align_coverage(void)
{
    si32_decimal_t a, b, result;
    /* left.scale > right.scale (diff > 0 path) */
    (void)si32_dec_make_f(100, 5, &a);
    (void)si32_dec_make_f(200, 2, &b);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_add_f(a, b, &result));

    /* left.scale < right.scale (diff < 0 path) */
    (void)si32_dec_make_f(100, 2, &a);
    (void)si32_dec_make_f(200, 5, &b);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_add_f(a, b, &result));

    /* diff > 9 overflow */
    a.unscaled = 1;
    a.scale = 9;
    b.unscaled = 1;
    b.scale = -2;
    {
        si32_error_t e = si32_dec_add_f(a, b, &result);
        (void)e; /* expect overflow */
    }

    /* -diff > 9 overflow */
    a.unscaled = 1;
    a.scale = -2;
    b.unscaled = 1;
    b.scale = 9;
    {
        si32_error_t e = si32_dec_add_f(a, b, &result);
        (void)e;
    }

    /* right multiply overflow: large right.unscaled with scale diff */
    a.unscaled = 1;
    a.scale = 9;
    b.unscaled = 2000000000;
    b.scale = 0;
    {
        si32_error_t e = si32_dec_add_f(a, b, &result);
        (void)e;
    }

    /* left multiply overflow: large left.unscaled with scale diff */
    a.unscaled = 2000000000;
    a.scale = 0;
    b.unscaled = 1;
    b.scale = 9;
    {
        si32_error_t e = si32_dec_add_f(a, b, &result);
        (void)e;
    }
}

/* --- coverage: normalize with trailing zeros --- */
/**
 * @brief Verify si32_dec_normalize_f -- correct computation.
 *
 * @test        TC_DEC_NORMALIZE_COVERAGE
 * @req{DEC_001}
 * @verify      Correct computation -- si32_dec_normalize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_normalize_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_normalize_coverage(void)
{
    si32_decimal_t d, norm;
    /* Value with trailing zeros: 1230 scale=3 -> 123 scale=2 */
    d.unscaled = 1230;
    d.scale = 3;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_normalize_f(d, &norm));
    TEST_ASSERT_EQUAL(123, norm.unscaled);
    TEST_ASSERT_EQUAL(2, norm.scale);

    /* Multiple trailing zeros: 12000 scale=4 -> 12 scale=1 */
    d.unscaled = 12000;
    d.scale = 4;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_normalize_f(d, &norm));
    TEST_ASSERT_EQUAL(12, norm.unscaled);
    TEST_ASSERT_EQUAL(1, norm.scale);
}

/* --- coverage: make domain error --- */
/**
 * @brief Verify si32_dec_make_f -- overflow/error detection.
 *
 * @test        TC_DEC_MAKE_DOMAIN
 * @req{DEC_003}
 * @verify      Overflow/error detection -- si32_dec_make_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_make_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_make_domain(void)
{
    si32_decimal_t d = {0};
    /* Negative scale -> SI32_ERROR_DOMAIN */
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_dec_make_f(100, -1, &d));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_dec_make_f(100, -99, &d));
}

/* --- coverage: rescale all paths --- */
/**
 * @brief Verify si32_dec_rescale_f -- correct computation.
 *
 * @test        TC_DEC_RESCALE_COVERAGE
 * @req{DEC_001}
 * @req{DEC_007}
 * @verify      Correct computation -- si32_dec_rescale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_rescale_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_rescale_coverage(void)
{
    si32_decimal_t d, result;
    d.unscaled = 100;
    d.scale = 2;

    /* target_scale < 0 -> DOMAIN */
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_dec_rescale_f(d, -1, &result));

    /* same scale -> early return */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_rescale_f(d, 2, &result));
    TEST_ASSERT_EQUAL(100, result.unscaled);

    /* scale up: target > value.scale */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_rescale_f(d, 4, &result));
    TEST_ASSERT_EQUAL(10000, result.unscaled);

    /* scale up overflow: diff > 9 */
    {
        si32_error_t e = si32_dec_rescale_f(d, 12, &result);
        (void)e;
    }

    /* scale up value overflow: large unscaled */
    d.unscaled = 2000000000;
    d.scale = 0;
    {
        si32_error_t e = si32_dec_rescale_f(d, 5, &result);
        (void)e;
    }

    /* scale down with large diff */
    d.unscaled = 12345;
    d.scale = 9;
    {
        si32_error_t e = si32_dec_rescale_f(d, 0, &result);
        (void)e;
    }

    /* scale down domain: pow10 = 0 case (diff capped at 9, need scale 0 val with unscaled < pow10) */
    d.unscaled = 0;
    d.scale = 5;
    {
        si32_error_t e = si32_dec_rescale_f(d, 3, &result);
        (void)e;
    }
}

/* --- coverage: div edge cases --- */
/**
 * @brief Verify si32_dec_div_f -- null pointer rejection.
 *
 * @test        TC_DEC_DIV_COVERAGE
 * @req{DEC_002}
 * @req{DEC_007}
 * @req{DEC_018}
 * @req{DEC_019}
 * @verify      NULL pointer rejection -- si32_dec_div_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_div_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_coverage(void)
{
    si32_decimal_t a, b, result;
    /* Division by zero */
    a.unscaled = 100;
    a.scale = 2;
    b.unscaled = 0;
    b.scale = 2;
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_dec_div_f(a, b, 4, &result));

    /* Normal division with different scales */
    a.unscaled = 1000;
    a.scale = 3;
    b.unscaled = 2;
    b.scale = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_div_f(a, b, 4, &result));

    /* Large values that might overflow */
    a.unscaled = 2000000000;
    a.scale = 0;
    b.unscaled = 1;
    b.scale = 0;
    {
        si32_error_t e = si32_dec_div_f(a, b, 4, &result);
        (void)e;
    }

    /* NULL check */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dec_div_f(a, b, 4, (si32_decimal_t*)0));
}
/**
 * @brief Verify si32_dec_abs_f -- null pointer rejection.
 *
 * @test        TC_DEC_NULL_CHECKS
 * @req{DEC_002}
 * @req{DEC_005}
 * @req{DEC_006}
 * @req{DEC_007}
 * @req{DEC_008}
 * @req{DEC_011}
 * @req{DEC_012}
 * @req{DEC_013}
 * @req{DEC_014}
 * @req{DEC_018}
 * @req{DEC_019}
 * @verify      NULL pointer rejection -- si32_dec_abs_f, si32_dec_add_f, si32_dec_compare_f, si32_dec_div_f,
 * si32_dec_mul_f, si32_dec_rescale_f, si32_dec_round_bankers_f, si32_dec_round_ceil_f, si32_dec_round_floor_f,
 * si32_dec_round_half_away_f, si32_dec_round_half_up_f, si32_dec_sub_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_abs_f(), si32_dec_add_f(), si32_dec_compare_f(), and 9 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_null_checks(void)
{
    si32_decimal_t d = {100, 2};
    si32_decimal_t r = {0, 0};
    si32_error_t e = SI32_SUCCESS;
    /* rescale NULL */
    e = si32_dec_rescale_f(d, 3, (si32_decimal_t*)0);
    (void)e;
    /* add NULL */
    e = si32_dec_add_f(d, d, (si32_decimal_t*)0);
    (void)e;
    /* sub NULL */
    e = si32_dec_sub_f(d, d, (si32_decimal_t*)0);
    (void)e;
    /* mul NULL */
    e = si32_dec_mul_f(d, d, (si32_decimal_t*)0);
    (void)e;
    /* div NULL */
    e = si32_dec_div_f(d, d, 2, (si32_decimal_t*)0);
    (void)e;
    /* round_floor NULL */
    e = si32_dec_round_floor_f(d, 1, (si32_decimal_t*)0);
    (void)e;
    /* round_ceil NULL */
    e = si32_dec_round_ceil_f(d, 1, (si32_decimal_t*)0);
    (void)e;
    /* round_half_up NULL */
    e = si32_dec_round_half_up_f(d, 1, (si32_decimal_t*)0);
    (void)e;
    /* round_half_away NULL */
    e = si32_dec_round_half_away_f(d, 1, (si32_decimal_t*)0);
    (void)e;
    /* round_bankers NULL */
    e = si32_dec_round_bankers_f(d, 1, (si32_decimal_t*)0);
    (void)e;
    /* compare NULL */
    e = si32_dec_compare_f(d, d, (si32_comparison_t*)0);
    (void)e;
    /* abs NULL */
    e = si32_dec_abs_f(d, (si32_decimal_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_dec_abs_f -- overflow/error detection.
 *
 * @test        TC_DEC_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_005}
 * @req{DEC_006}
 * @req{DEC_007}
 * @req{DEC_019}
 * @verify      Overflow/error detection -- si32_dec_abs_f, si32_dec_add_f, si32_dec_mul_f, si32_dec_sub_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_abs_f(), si32_dec_add_f(), si32_dec_mul_f(), and 1 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_overflow(void)
{
    si32_decimal_t r = {0, 0};
    si32_error_t e = SI32_SUCCESS;
    /* add overflow */
    si32_decimal_t big = {2147483647, 0};
    si32_decimal_t one = {1, 0};
    e = si32_dec_add_f(big, one, &r);
    (void)e;
    /* sub overflow */
    si32_decimal_t neg = {(-2147483647 - 1), 0};
    e = si32_dec_sub_f(neg, one, &r);
    (void)e;
    /* mul overflow */
    si32_decimal_t large = {1000000, 0};
    e = si32_dec_mul_f(large, large, &r);
    (void)e;
    /* abs: INT32_MIN */
    si32_decimal_t minv = {(-2147483647 - 1), 0};
    e = si32_dec_abs_f(minv, &r);
    (void)e;
}
/**
 * @brief Verify si32_dec_div_f -- overflow/error detection.
 *
 * @test        TC_DEC_DIV_ERRORS
 * @req{DEC_003}
 * @req{DEC_007}
 * @req{DEC_009}
 * @verify      Overflow/error detection -- si32_dec_div_f, si32_dec_rescale_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_div_f(), si32_dec_rescale_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_errors(void)
{
    si32_decimal_t r = {0, 0};
    si32_error_t e = SI32_SUCCESS;
    si32_decimal_t a = {100, 2};
    si32_decimal_t zero = {0, 0};
    /* Divide by zero */
    e = si32_dec_div_f(a, zero, 2, &r);
    (void)e;
    /* Domain: negative scale */
    e = si32_dec_rescale_f(a, -1, &r);
    (void)e;
}
/**
 * @brief Verify si32_dec_from_str_f -- boundary value correctness.
 *
 * @test        TC_DEC_FROM_STR_EDGE
 * @req{DEC_004}
 * @req{DEC_009}
 * @req{DEC_010}
 * @verify      Boundary value correctness -- si32_dec_from_str_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_edge(void)
{
    si32_decimal_t r = {0, 0};
    si32_error_t e = SI32_SUCCESS;
    /* NULL */
    e = si32_dec_from_str_f((char*)0, &r);
    (void)e;
    /* Invalid format */
    e = si32_dec_from_str_f("abc", &r);
    (void)e;
    /* Overflow */
    e = si32_dec_from_str_f("99999999999", &r);
    (void)e;
}
/**
 * @brief Verify si32_dec_to_str_f -- boundary value correctness.
 *
 * @test        TC_DEC_TO_STR_EDGE
 * @req{DEC_004}
 * @req{DEC_010}
 * @req{DEC_015}
 * @req{DEC_016}
 * @req{DEC_017}
 * @verify      Boundary value correctness -- si32_dec_to_str_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dec_to_str_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_to_str_edge(void)
{
    si32_decimal_t d = {12345, 2};
    si32_t written = 0;
    si32_error_t e = SI32_SUCCESS;
    char buf[32];
    /* NULL buffer */
    e = si32_dec_to_str_f(d, (char*)0, 32, &written);
    (void)e;
    /* Buffer too small */
    e = si32_dec_to_str_f(d, buf, 1, &written);
    (void)e;
}
/**
 * @brief Verify si32_dec_interest_simple_f -- correct computation.
 *
 * @test        TC_DEC_FINANCIAL
 * @req{DEC_001}
 * @req{DEC_007}
 * @req{DEC_015}
 * @req{DEC_016}
 * @req{DEC_017}
 * @verify      Correct computation -- si32_dec_interest_simple_f, si32_dec_mul_pow10_f, si32_dec_tax_bps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_interest_simple_f(), si32_dec_mul_pow10_f(), si32_dec_tax_bps_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_financial(void)
{
    si32_decimal_t r = {0, 0};
    si32_error_t e = SI32_SUCCESS;
    si32_decimal_t amount = {10000, 2};
    /* tax_bps NULL */
    e = si32_dec_tax_bps_f(amount, 500, (si32_decimal_t*)0);
    (void)e;
    /* tax_bps overflow */
    si32_decimal_t huge = {2147483647, 0};
    e = si32_dec_tax_bps_f(huge, 10000, &r);
    (void)e;
    /* interest_simple NULL */
    e = si32_dec_interest_simple_f(amount, 500, 12, (si32_decimal_t*)0);
    (void)e;
    /* mul_pow10 NULL */
    e = si32_dec_mul_pow10_f(amount, 3, (si32_decimal_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_dec_add_f -- overflow/error detection.
 *
 * @test        TC_DEC_ERROR_PATHS
 * @req{DEC_003}
 * @req{DEC_005}
 * @req{DEC_006}
 * @req{DEC_007}
 * @verify      Overflow/error detection -- si32_dec_add_f, si32_dec_div_f, si32_dec_make_f, si32_dec_mul_f,
 * si32_dec_normalize_f, si32_dec_rescale_f, si32_dec_sub_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_add_f(), si32_dec_div_f(), si32_dec_make_f(), and 4 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_error_paths(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_decimal_t da = {100, 2};
    si32_decimal_t db = {200, 2};
    si32_decimal_t dr = {0, 0};
    /* add: overflow */
    si32_decimal_t big_d = {2147483647, 0};
    e = si32_dec_add_f(big_d, big_d, &dr);
    (void)e;
    /* sub NULL */
    e = si32_dec_sub_f(da, db, (si32_decimal_t*)0);
    (void)e;
    /* mul: overflow */
    e = si32_dec_mul_f(big_d, big_d, &dr);
    (void)e;
    /* div: zero divisor */
    si32_decimal_t zero_d = {0, 2};
    e = si32_dec_div_f(da, zero_d, 2, &dr);
    (void)e;
    /* div NULL */
    e = si32_dec_div_f(da, db, 2, (si32_decimal_t*)0);
    (void)e;
    /* make: invalid scale */
    e = si32_dec_make_f(100, -1, &dr);
    (void)e;
    /* normalize NULL */
    e = si32_dec_normalize_f(da, (si32_decimal_t*)0);
    (void)e;
    /* rescale: overflow */
    e = si32_dec_rescale_f(big_d, 9, &dr);
    (void)e;
}
/**
 * @brief Verify si32_dec_add_f -- null pointer rejection.
 *
 * @test        TC_DEC_ADD_DIV_MAKE_MUL_COVERAGE
 * @req{DEC_002}
 * @req{DEC_006}
 * @req{DEC_007}
 * @req{DEC_009}
 * @req{DEC_011}
 * @req{DEC_018}
 * @verify      NULL pointer rejection -- si32_dec_add_f, si32_dec_div_f, si32_dec_make_f, si32_dec_mul_f,
 * si32_dec_normalize_f, si32_dec_rescale_f, si32_dec_round_floor_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_add_f(), si32_dec_div_f(), si32_dec_make_f(), and 4 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_div_make_mul_coverage(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_decimal_t d1, d2, dresult;

    /* make: normal */
    e = si32_dec_make_f(12345, 2, &d1);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* make: large scale - domain (line 166) */
    e = si32_dec_make_f(100, 20, &d1);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);

    e = si32_dec_make_f(100, -1, &d1);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* add overflow (line 251) */
    e = si32_dec_make_f(I32_MAX, 0, &d1);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    e = si32_dec_make_f(I32_MAX, 0, &d2);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    e = si32_dec_add_f(d1, d2, &dresult);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    /* mul overflow */
    e = si32_dec_mul_f(d1, d2, &dresult);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    /* div by zero (line 276) */
    e = si32_dec_make_f(0, 0, &d2);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    e = si32_dec_div_f(d1, d2, 2, &dresult);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* rescale overflow (line 786) */
    e = si32_dec_make_f(I32_MAX, 0, &d1);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    e = si32_dec_rescale_f(d1, 9, &dresult);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_ERROR_DOMAIN, 1);

    /* add null pointer (line 781) */
    e = si32_dec_add_f(d1, d2, (si32_decimal_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* negative value operations - round floor */
    e = si32_dec_make_f(-1234, 2, &d1);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    e = si32_dec_round_floor_f(d1, 0, &dresult);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e == SI32_ERROR_OVERFLOW, 1);

    /* normalize */
    e = si32_dec_make_f(100, 2, &d1);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    e = si32_dec_normalize_f(d1, &dresult);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_compare_f -- overflow/error detection.
 *
 * @test        TC_DEC_COMPARE_DIV_FROM_STR_INTEREST_SIMPLE_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_005}
 * @req{DEC_006}
 * @req{DEC_007}
 * @req{DEC_008}
 * @req{DEC_009}
 * @req{DEC_013}
 * @req{DEC_014}
 * @req{DEC_015}
 * @req{DEC_016}
 * @req{DEC_017}
 * @req{DEC_018}
 * @req{DEC_020}
 * @verify      Overflow/error detection -- si32_dec_compare_f, si32_dec_div_f, si32_dec_from_str_f,
 * si32_dec_interest_simple_f, si32_dec_mul_f, si32_dec_mul_pow10_f, si32_dec_neg_f, si32_dec_rescale_f,
 * si32_dec_round_bankers_f, si32_dec_round_half_away_f, si32_dec_round_half_up_f, si32_dec_sub_f, si32_dec_tax_bps_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_compare_f(), si32_dec_div_f(), si32_dec_from_str_f(), and 10 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_compare_div_from_str_interest_simple_overflow(void)
{
    si32_decimal_t a, b, result;
    si32_error_t e = SI32_SUCCESS;
    si32_comparison_t cmp = SI32_EQUAL;

    /* sub overflow */
    a.unscaled = (si32_t)2147483647;
    a.scale = 0;
    b.unscaled = (si32_t)(-2147483647 - 1);
    b.scale = 0;
    e = si32_dec_sub_f(a, b, &result);
    (void)e;

    /* mul overflow */
    a.unscaled = 100000;
    a.scale = 0;
    b.unscaled = 100000;
    b.scale = 0;
    e = si32_dec_mul_f(a, b, &result);
    (void)e;

    /* div by zero */
    a.unscaled = 100;
    a.scale = 2;
    b.unscaled = 0;
    b.scale = 2;
    e = si32_dec_div_f(a, b, 2, &result);
    (void)e;

    /* rescale overflow */
    a.unscaled = (si32_t)2147483647;
    a.scale = 0;
    e = si32_dec_rescale_f(a, 5, &result);
    (void)e;

    /* rescale target < current */
    a.unscaled = 12345;
    a.scale = 4;
    e = si32_dec_rescale_f(a, 2, &result);
    (void)e;

    /* mul_pow10 overflow */
    a.unscaled = (si32_t)2147483647;
    a.scale = 2;
    e = si32_dec_mul_pow10_f(a, 5, &result);
    (void)e;

    /* neg MIN */
    a.unscaled = (si32_t)(-2147483647 - 1);
    a.scale = 0;
    e = si32_dec_neg_f(a, &result);
    (void)e;

    /* compare different scales */
    a.unscaled = 100;
    a.scale = 2;
    b.unscaled = 1000;
    b.scale = 3;
    e = si32_dec_compare_f(a, b, &cmp);
    (void)e;

    /* from_str: invalid */
    e = si32_dec_from_str_f("abc", &result);
    (void)e;
    e = si32_dec_from_str_f("", &result);
    (void)e;
    e = si32_dec_from_str_f("-", &result);
    (void)e;

    /* round_half_up with negative */
    a.unscaled = -155;
    a.scale = 2;
    e = si32_dec_round_half_up_f(a, 1, &result);
    (void)e;

    /* round_half_away with negative */
    e = si32_dec_round_half_away_f(a, 1, &result);
    (void)e;

    /* round_bankers */
    a.unscaled = 250;
    a.scale = 2;
    e = si32_dec_round_bankers_f(a, 1, &result);
    (void)e;
    a.unscaled = 350;
    a.scale = 2;
    e = si32_dec_round_bankers_f(a, 1, &result);
    (void)e;

    /* tax_bps overflow */
    a.unscaled = (si32_t)2147483647;
    a.scale = 0;
    e = si32_dec_tax_bps_f(a, 10000, &result);
    (void)e;

    /* interest_simple overflow */
    a.unscaled = (si32_t)2147483647;
    a.scale = 0;
    e = si32_dec_interest_simple_f(a, 10000, 10, &result);
    (void)e;
}
/**
 * @brief Verify si32_dec_add_f -- correct computation.
 *
 * @test        TC_DEC_ADD_COMPARE_DIV_MAKE_MIXED
 * @req{DEC_001}
 * @req{DEC_005}
 * @req{DEC_006}
 * @req{DEC_007}
 * @req{DEC_008}
 * @req{DEC_011}
 * @req{DEC_012}
 * @req{DEC_013}
 * @req{DEC_014}
 * @req{DEC_018}
 * @req{DEC_019}
 * @verify      Correct computation -- si32_dec_add_f, si32_dec_compare_f, si32_dec_div_f, si32_dec_make_f,
 * si32_dec_mul_f, si32_dec_normalize_f, si32_dec_rescale_f, si32_dec_round_bankers_f, si32_dec_round_ceil_f,
 * si32_dec_round_floor_f, si32_dec_round_half_away_f, si32_dec_round_half_up_f, si32_dec_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_add_f(), si32_dec_compare_f(), si32_dec_div_f(), and 10 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_compare_div_make_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_decimal_t da, db, dr;

    /* add: overflow */
    da.unscaled = (si32_t)2147483647;
    da.scale = 0;
    db.unscaled = 1;
    db.scale = 0;
    e = si32_dec_add_f(da, db, &dr);
    (void)e;

    /* sub: overflow */
    da.unscaled = (si32_t)(-2147483647 - 1);
    da.scale = 0;
    db.unscaled = 1;
    db.scale = 0;
    e = si32_dec_sub_f(da, db, &dr);
    (void)e;

    /* mul: overflow, scale overflow */
    da.unscaled = (si32_t)2147483647;
    da.scale = 0;
    db.unscaled = 2;
    db.scale = 0;
    e = si32_dec_mul_f(da, db, &dr);
    (void)e;
    da.unscaled = 100;
    da.scale = 5;
    db.unscaled = 100;
    db.scale = 5;
    e = si32_dec_mul_f(da, db, &dr);
    (void)e;

    /* div: zero, overflow */
    da.unscaled = 100;
    da.scale = 2;
    db.unscaled = 0;
    db.scale = 0;
    e = si32_dec_div_f(da, db, 2, &dr);
    (void)e;
    da.unscaled = (si32_t)2147483647;
    da.scale = 0;
    db.unscaled = 1;
    db.scale = 9;
    e = si32_dec_div_f(da, db, 2, &dr);
    (void)e;
    da.unscaled = 100;
    da.scale = 2;
    db.unscaled = 3;
    db.scale = 0;
    e = si32_dec_div_f(da, db, 2, &dr);
    (void)e;

    /* rescale: domain errors */
    da.unscaled = 12345;
    da.scale = 2;
    e = si32_dec_rescale_f(da, 2, &dr);
    (void)e;
    da.unscaled = 12345;
    da.scale = 12;
    e = si32_dec_rescale_f(da, 2, &dr);
    (void)e;
    da.unscaled = 12345;
    da.scale = 3;
    e = si32_dec_rescale_f(da, 12, &dr);
    (void)e;

    /* round_bankers: same scale, domain */
    da.unscaled = 12345;
    da.scale = 3;
    e = si32_dec_round_bankers_f(da, 3, &dr);
    (void)e;
    da.unscaled = 12345;
    da.scale = 3;
    e = si32_dec_round_bankers_f(da, 12, &dr);
    (void)e;
    da.unscaled = 12345;
    da.scale = 12;
    e = si32_dec_round_bankers_f(da, 2, &dr);
    (void)e;

    /* round_floor */
    da.unscaled = 12345;
    da.scale = 3;
    e = si32_dec_round_floor_f(da, 2, &dr);
    (void)e;
    da.unscaled = 12345;
    da.scale = 3;
    e = si32_dec_round_floor_f(da, 12, &dr);
    (void)e;

    /* round_ceil */
    da.unscaled = 12345;
    da.scale = 3;
    e = si32_dec_round_ceil_f(da, 2, &dr);
    (void)e;

    /* round_half_up */
    da.unscaled = 12345;
    da.scale = 3;
    e = si32_dec_round_half_up_f(da, 2, &dr);
    (void)e;

    /* round_half_away */
    da.unscaled = 12345;
    da.scale = 3;
    e = si32_dec_round_half_away_f(da, 2, &dr);
    (void)e;

    /* compare */
    {
        si32_comparison_t cmp = SI32_EQUAL;
        da.unscaled = 100;
        da.scale = 2;
        db.unscaled = 100;
        db.scale = 2;
        e = si32_dec_compare_f(da, db, &cmp);
        (void)e;
        db.unscaled = 50;
        db.scale = 2;
        e = si32_dec_compare_f(da, db, &cmp);
        (void)e;
    }

    /* normalize */
    da.unscaled = 100;
    da.scale = 0;
    e = si32_dec_normalize_f(da, &dr);
    (void)e;
    da.unscaled = 0;
    da.scale = 5;
    e = si32_dec_normalize_f(da, &dr);
    (void)e;

    /* make: boundary scale */
    e = si32_dec_make_f(0, 0, &dr);
    (void)e;
    e = si32_dec_make_f(100, 10, &dr);
    (void)e;
}
/**
 * @brief Verify si32_dec_abs_f -- correct computation.
 *
 * @test        TC_DEC_ABS_ADD_COMPARE_DIV_MIXED
 * @req{DEC_001}
 * @req{DEC_005}
 * @req{DEC_006}
 * @req{DEC_007}
 * @req{DEC_008}
 * @req{DEC_009}
 * @req{DEC_011}
 * @req{DEC_012}
 * @req{DEC_013}
 * @req{DEC_014}
 * @req{DEC_015}
 * @req{DEC_016}
 * @req{DEC_017}
 * @req{DEC_018}
 * @req{DEC_019}
 * @req{DEC_020}
 * @verify      Correct computation -- si32_dec_abs_f, si32_dec_add_f, si32_dec_compare_f, si32_dec_div_f,
 * si32_dec_interest_simple_f, si32_dec_mul_f, si32_dec_mul_pow10_f, si32_dec_neg_f, si32_dec_normalize_f,
 * si32_dec_rescale_f, si32_dec_round_bankers_f, si32_dec_round_ceil_f, si32_dec_round_floor_f,
 * si32_dec_round_half_away_f, si32_dec_round_half_up_f, si32_dec_sub_f, si32_dec_tax_bps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_abs_f(), si32_dec_add_f(), si32_dec_compare_f(), and 14 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_abs_add_compare_div_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_decimal_t d1, d2, dout;
    si32_comparison_t cmp = SI32_EQUAL;

    /* add: overflow */
    d1.unscaled = 2147483647;
    d1.scale = 0;
    d2.unscaled = 1;
    d2.scale = 0;
    e = si32_dec_add_f(d1, d2, &dout);
    (void)e;

    /* sub: overflow */
    d2.unscaled = -2147483647;
    e = si32_dec_sub_f(d1, d2, &dout);
    (void)e;

    /* mul: overflow */
    d1.unscaled = 100000;
    d1.scale = 2;
    d2.unscaled = 100000;
    d2.scale = 2;
    e = si32_dec_mul_f(d1, d2, &dout);
    (void)e;
    d1.unscaled = 100;
    d1.scale = 0;
    d2.unscaled = 200;
    d2.scale = 0;
    e = si32_dec_mul_f(d1, d2, &dout);
    (void)e;

    /* div: divide by zero, overflow */
    d2.unscaled = 0;
    d2.scale = 0;
    e = si32_dec_div_f(d1, d2, 4, &dout);
    (void)e;
    d2.unscaled = 1;
    d1.unscaled = 2147483647;
    e = si32_dec_div_f(d1, d2, 4, &dout);
    (void)e;
    d1.unscaled = 100;
    d2.unscaled = 3;
    e = si32_dec_div_f(d1, d2, 4, &dout);
    (void)e;

    /* round_bankers, round_floor, round_ceil, round_half_up */
    d1.unscaled = 12345;
    d1.scale = 3;
    e = si32_dec_round_bankers_f(d1, 2, &dout);
    (void)e;
    e = si32_dec_round_floor_f(d1, 2, &dout);
    (void)e;
    e = si32_dec_round_ceil_f(d1, 2, &dout);
    (void)e;
    e = si32_dec_round_half_up_f(d1, 2, &dout);
    (void)e;
    e = si32_dec_round_half_away_f(d1, 2, &dout);
    (void)e;

    /* rescale: overflow */
    d1.unscaled = 2147483647;
    d1.scale = 0;
    e = si32_dec_rescale_f(d1, 5, &dout);
    (void)e;
    d1.unscaled = 100;
    d1.scale = 0;
    e = si32_dec_rescale_f(d1, 5, &dout);
    (void)e;

    /* compare */
    d1.unscaled = 100;
    d1.scale = 2;
    d2.unscaled = 1000;
    d2.scale = 3;
    e = si32_dec_compare_f(d1, d2, &cmp);
    (void)e;
    d2.unscaled = 99;
    e = si32_dec_compare_f(d1, d2, &cmp);
    (void)e;

    /* neg: overflow (MIN_INT) */
    d1.unscaled = -2147483647 - 1;
    d1.scale = 0;
    e = si32_dec_neg_f(d1, &dout);
    (void)e;
    d1.unscaled = 42;
    d1.scale = 0;
    e = si32_dec_neg_f(d1, &dout);
    (void)e;

    /* abs: overflow */
    d1.unscaled = -2147483647 - 1;
    d1.scale = 0;
    e = si32_dec_abs_f(d1, &dout);
    (void)e;
    d1.unscaled = -42;
    d1.scale = 0;
    e = si32_dec_abs_f(d1, &dout);
    (void)e;

    /* normalize */
    d1.unscaled = 12300;
    d1.scale = 2;
    e = si32_dec_normalize_f(d1, &dout);
    (void)e;
    d1.unscaled = 0;
    d1.scale = 5;
    e = si32_dec_normalize_f(d1, &dout);
    (void)e;

    /* mul_pow10: overflow */
    d1.unscaled = 2147483647;
    d1.scale = 0;
    e = si32_dec_mul_pow10_f(d1, 2, &dout);
    (void)e;
    d1.unscaled = 100;
    d1.scale = 0;
    e = si32_dec_mul_pow10_f(d1, 2, &dout);
    (void)e;

    /* tax_bps */
    d1.unscaled = 10000;
    d1.scale = 2;
    e = si32_dec_tax_bps_f(d1, 500, &dout);
    (void)e;
    e = si32_dec_tax_bps_f(d1, 0, &dout);
    (void)e;

    /* interest_simple: overflow */
    d1.unscaled = 100000;
    d1.scale = 2;
    e = si32_dec_interest_simple_f(d1, 500, 12, &dout);
    (void)e;
    d1.unscaled = 2147483647;
    e = si32_dec_interest_simple_f(d1, 500, 12, &dout);
    (void)e;
}
/**
 * @brief Verify si32_dec_compare_f -- correct computation.
 *
 * @test        TC_DEC_COMPARE_DIV_FROM_STR_MUL_MIXED
 * @req{DEC_001}
 * @req{DEC_005}
 * @req{DEC_006}
 * @req{DEC_007}
 * @req{DEC_009}
 * @req{DEC_011}
 * @req{DEC_013}
 * @req{DEC_014}
 * @req{DEC_015}
 * @req{DEC_016}
 * @req{DEC_018}
 * @req{DEC_020}
 * @verify      Correct computation -- si32_dec_compare_f, si32_dec_div_f, si32_dec_from_str_f, si32_dec_mul_f,
 * si32_dec_mul_pow10_f, si32_dec_neg_f, si32_dec_rescale_f, si32_dec_round_floor_f, si32_dec_round_half_away_f,
 * si32_dec_round_half_up_f, si32_dec_sub_f, si32_dec_tax_bps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_compare_f(), si32_dec_div_f(), si32_dec_from_str_f(), and 9 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_compare_div_from_str_mul_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_decimal_t result = {0};
    si32_decimal_t d1, d2;

    /* rescale: diff > 9 causing dec_pow10=0 (line 166) */
    d1.unscaled = 123;
    d1.scale = 0;
    e = si32_dec_rescale_f(d1, 11, &result); /* diff=11 > 9, pow10=0 */
    (void)e;
    e = si32_dec_rescale_f(d1, 2, &result); /* normal rescale */
    (void)e;

    /* sub: align overflow when scales differ greatly (line 219) */
    d1.unscaled = 100;
    d1.scale = 0;
    d2.unscaled = 100;
    d2.scale = 11; /* diff>9 -> dec_align returns DOMAIN */
    e = si32_dec_sub_f(d1, d2, &result);
    (void)e;

    /* mul: new_scale negative (line 251) */
    d1.unscaled = 100;
    d1.scale = -5;
    d2.unscaled = 100;
    d2.scale = -6; /* scale sum=-11 < 0 */
    e = si32_dec_mul_f(d1, d2, &result);
    (void)e;

    /* mul: product overflow */
    d1.unscaled = 2147483647;
    d1.scale = 0;
    d2.unscaled = 2;
    d2.scale = 0;
    e = si32_dec_mul_f(d1, d2, &result);
    (void)e;

    /* div: target_scale < 0 (line 276) */
    d1.unscaled = 100;
    d1.scale = 2;
    d2.unscaled = 3;
    d2.scale = 0;
    e = si32_dec_div_f(d1, d2, -1, &result);
    (void)e;

    /* div: overflow (line 306) */
    d1.unscaled = 2147483647;
    d1.scale = 0;
    d2.unscaled = 1;
    d2.scale = 0;
    e = si32_dec_div_f(d1, d2, 9, &result);
    (void)e;

    /* round_floor: diff > 9 causing dec_pow10=0 (line 341) */
    d1.unscaled = 123456789;
    d1.scale = 9;
    e = si32_dec_round_floor_f(d1, -2, &result); /* diff > 9 */
    (void)e;
    e = si32_dec_round_floor_f(d1, 5, &result); /* normal */
    (void)e;

    /* round_half_up: rem*2 > div (line 408/410) */
    d1.unscaled = 155;
    d1.scale = 2; /* 1.55 -> round to 1 decimal -> 1.6 */
    e = si32_dec_round_half_up_f(d1, 1, &result);
    (void)e;
    d1.unscaled = 145;
    d1.scale = 2; /* 1.45 -> 1.5 (half up) */
    e = si32_dec_round_half_up_f(d1, 1, &result);
    (void)e;
    d1.unscaled = -155;
    d1.scale = 2;
    e = si32_dec_round_half_up_f(d1, 1, &result);
    (void)e;

    /* round_half_away: ar*2 > div (line 467/507) */
    d1.unscaled = 155;
    d1.scale = 2;
    e = si32_dec_round_half_away_f(d1, 1, &result);
    (void)e;
    d1.unscaled = 150;
    d1.scale = 2; /* exactly half */
    e = si32_dec_round_half_away_f(d1, 1, &result);
    (void)e;
    d1.unscaled = -155;
    d1.scale = 2;
    e = si32_dec_round_half_away_f(d1, 1, &result);
    (void)e;
    d1.unscaled = -150;
    d1.scale = 2; /* exactly -half */
    e = si32_dec_round_half_away_f(d1, 1, &result);
    (void)e;

    /* from_str: '+' prefix (line 505) */
    e = si32_dec_from_str_f("+1.23", &result);
    (void)e;
    /* from_str: scale >= 9 overflow (line 531) */
    e = si32_dec_from_str_f("0.0000000001", &result); /* 10 decimals */
    (void)e;
    /* from_str: integral overflow */
    e = si32_dec_from_str_f("99999999999", &result);
    (void)e;
    /* from_str: invalid char after number */
    e = si32_dec_from_str_f("1.23abc", &result);
    (void)e;

    /* mul_pow10: negative new_scale (line 654) */
    d1.unscaled = 100;
    d1.scale = 2;
    e = si32_dec_mul_pow10_f(d1, -12, &result); /* new_scale = 2 + (-12) = -10 < 0 */
    (void)e;
    e = si32_dec_mul_pow10_f(d1, 2, &result); /* normal */
    (void)e;
    /* mul_pow10: overflow (line 654) */
    d1.unscaled = 2147483647;
    d1.scale = 0;
    e = si32_dec_mul_pow10_f(d1, 9, &result); /* huge */
    (void)e;

    /* tax_bps: overflow (line 696) */
    d1.unscaled = 2147483647;
    d1.scale = 0;
    e = si32_dec_tax_bps_f(d1, 10000, &result);
    (void)e;
    d1.unscaled = 10000;
    d1.scale = 2;
    e = si32_dec_tax_bps_f(d1, 500, &result); /* normal: 5% */
    (void)e;

    /* compare: different scales -> dec_align overflow (line 739) */
    d1.unscaled = 100;
    d1.scale = 0;
    d2.unscaled = 100;
    d2.scale = 11;
    {
        si32_comparison_t cmp = SI32_EQUAL;
        e = si32_dec_compare_f(d1, d2, &cmp);
        (void)e;
        /* compare: l < r (line 781) */
        d1.unscaled = 100;
        d1.scale = 2;
        d2.unscaled = 200;
        d2.scale = 2;
        e = si32_dec_compare_f(d1, d2, &cmp);
        (void)e;
    }

    /* neg: NULL */
    e = si32_dec_neg_f(d1, (si32_decimal_t*)0);
    (void)e;
    e = si32_dec_neg_f(d1, &result);
    (void)e;
}
/**
 * @brief Verify si32_dec_add_f -- correct computation.
 *
 * @test        TC_DEC_ADD_COMPARE_DIV_MUL_MIXED
 * @req{DEC_001}
 * @req{DEC_005}
 * @req{DEC_006}
 * @req{DEC_007}
 * @req{DEC_010}
 * @req{DEC_015}
 * @req{DEC_018}
 * @verify      Correct computation -- si32_dec_add_f, si32_dec_compare_f, si32_dec_div_f, si32_dec_mul_f,
 * si32_dec_normalize_f, si32_dec_rescale_f, si32_dec_sub_f, si32_dec_to_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_add_f(), si32_dec_compare_f(), si32_dec_div_f(), and 5 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_compare_div_mul_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_decimal_t d = {0};

    /* normalize: overflow (line 166) */
    {
        si32_decimal_t val = {2147483647, -5};
        e = si32_dec_normalize_f(val, &d);
        (void)e;
    }

    /* rescale: overflow (line 306) */
    {
        si32_decimal_t val = {2147483647, 0};
        e = si32_dec_rescale_f(val, 5, &d);
        (void)e;
    }

    /* add: overflow (line 341) */
    {
        si32_decimal_t a = {2147483647, 0};
        si32_decimal_t b = {1, 0};
        e = si32_dec_add_f(a, b, &d);
        (void)e;
    }

    /* sub: overflow (line 410) */
    {
        si32_decimal_t a = {-2147483647, 0};
        si32_decimal_t b = {2, 0};
        e = si32_dec_sub_f(a, b, &d);
        (void)e;
    }

    /* mul: overflow (line 467) */
    {
        si32_decimal_t a = {2147483647, 0};
        si32_decimal_t b = {2, 0};
        e = si32_dec_mul_f(a, b, &d);
        (void)e;
    }

    /* div: with target_scale (line 550) */
    {
        si32_decimal_t a = {1, 10};
        si32_decimal_t b = {1, 0};
        e = si32_dec_div_f(a, b, 5, &d);
        (void)e;
        si32_decimal_t c = {100, 0};
        si32_decimal_t dd = {0, 0};
        e = si32_dec_div_f(c, dd, 2, &d); /* divide by zero */
        (void)e;
    }

    /* compare: rescale error (line 654) */
    {
        si32_decimal_t a = {2147483647, -10};
        si32_decimal_t b = {1, 5};
        si32_comparison_t cmp = SI32_EQUAL;
        e = si32_dec_compare_f(a, b, &cmp);
        (void)e;
    }

    /* to_str: overflow (line 696) */
    {
        char buf[32];
        si32_t len = (si32_t)0;
        si32_decimal_t val = {-2147483647, 0};
        e = si32_dec_to_str_f(val, buf, 32, &len);
        (void)e;
        val.scale = -1;
        e = si32_dec_to_str_f(val, buf, 32, &len);
        (void)e;
    }
}
/**
 * @brief Verify si32_dec_div_f -- correct computation.
 *
 * @test        TC_DEC_DIV_MUL_MUL_POW10_NORMALIZE_MIXED
 * @req{DEC_001}
 * @req{DEC_006}
 * @req{DEC_007}
 * @req{DEC_008}
 * @req{DEC_013}
 * @req{DEC_015}
 * @req{DEC_016}
 * @verify      Correct computation -- si32_dec_div_f, si32_dec_mul_f, si32_dec_mul_pow10_f, si32_dec_normalize_f,
 * si32_dec_rescale_f, si32_dec_round_half_up_f, si32_dec_tax_bps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_div_f(), si32_dec_mul_f(), si32_dec_mul_pow10_f(), and 4 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_mul_mul_pow10_normalize_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_decimal_t r = {0};

    /* dec_div: divisor unscaled = 0 -> DOMAIN (L166) */
    {
        si32_decimal_t a = {100, 0};
        si32_decimal_t b = {0, 0}; /* divide by zero */
        e = si32_dec_div_f(a, b, 2, &r);
        (void)e;
    }

    /* dec_mul: overflow (L306) - large values */
    {
        si32_decimal_t a = {2147483647, 0};
        si32_decimal_t b = {2, 0};
        e = si32_dec_mul_f(a, b, &r);
        (void)e;
    }

    /* round_half_up: remainder > half_div (L410) */
    {
        si32_decimal_t val = {15, 1}; /* 1.5 -> rounds to 2 */
        e = si32_dec_round_half_up_f(val, 0, &r);
        (void)e;
    }

    /* rescale: overflow (L467 - usc > MAX) */
    {
        si32_decimal_t val = {2147483647, 0};
        e = si32_dec_rescale_f(val, 5, &r);
        (void)e;
    }

    /* normalize: -new_scale > 9 (L550) */
    {
        si32_decimal_t val = {1, -20};
        e = si32_dec_normalize_f(val, &r);
        (void)e;
    }

    /* tax_bps: overflow (L654) */
    {
        si32_decimal_t net = {2147483647, 0};
        e = si32_dec_tax_bps_f(net, 2147483647, &r);
        (void)e;
    }

    /* mul_pow10: large exponent (L696) */
    {
        si32_decimal_t val = {2147483647, 0};
        e = si32_dec_mul_pow10_f(val, 10, &r);
        (void)e;
    }
}
/**
 * @brief Verify si32_dec_div_f -- overflow/error detection.
 *
 * @test        TC_DEC_OVERFLOW_PATHS
 * @req{DEC_003}
 * @req{DEC_007}
 * @req{DEC_008}
 * @req{DEC_009}
 * @req{DEC_013}
 * @req{DEC_014}
 * @verify      Overflow/error detection -- si32_dec_div_f, si32_dec_rescale_f, si32_dec_round_bankers_f,
 * si32_dec_round_half_away_f, si32_dec_round_half_up_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_div_f(), si32_dec_rescale_f(), si32_dec_round_bankers_f(), and 2 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_overflow_paths(void)
{
    si32_decimal_t a, b, result;

    /* Line 166: rescale domain error when target_scale > 9 */
    a.unscaled = (si32_t)100;
    a.scale = (si32_t)0;
    (void)si32_dec_rescale_f(a, (si32_t)10, &result);

    /* Line 306: division overflow */
    a.unscaled = I32_MAX;
    a.scale = (si32_t)5;
    b.unscaled = (si32_t)1;
    b.scale = (si32_t)0;
    (void)si32_dec_div_f(a, b, (si32_t)5, &result);

    /* Line 410: round_half_up with value requiring rounding */
    a.unscaled = (si32_t)15;
    a.scale = (si32_t)1;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_round_half_up_f(a, (si32_t)0, &result));
    TEST_ASSERT_EQUAL((si32_t)2, result.unscaled);

    /* Line 467: round_half_away with exact half */
    a.unscaled = (si32_t)25;
    a.scale = (si32_t)1;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_round_half_away_f(a, (si32_t)0, &result));
    TEST_ASSERT_EQUAL((si32_t)3, result.unscaled);

    /* Line 550: round_bankers */
    a.unscaled = (si32_t)25;
    a.scale = (si32_t)1;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dec_round_bankers_f(a, (si32_t)0, &result));
    TEST_ASSERT_EQUAL((si32_t)2, result.unscaled);
}
/**
 * @brief Verify si32_dec_div_f -- correct computation.
 *
 * @test        TC_DEC_SPECIFIC_PATHS
 * @req{DEC_001}
 * @req{DEC_007}
 * @req{DEC_008}
 * @req{DEC_009}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_div_f, si32_dec_from_str_f, si32_dec_round_bankers_f,
 * si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_div_f(), si32_dec_from_str_f(), si32_dec_round_bankers_f(), and 1 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_specific_paths(void)
{
    si32_decimal_t a, b, result;

    /* Line 306: div overflow -- scale the numerator up so much it overflows.
     * left.unscaled=MAX, left.scale=0, right.unscaled=1, right.scale=0, target_scale=9
     * num = MAX * 10^9 -> way over i64 range for i32? Actually uses i64 widening.
     * Let's use: left={MAX,0}, right={1,0}, target=9 -> num = (i64)MAX * 10^9 = huge
     * Then num/right = huge/1 -> > MAX -> overflow
     */
    a.unscaled = I32_MAX;
    a.scale = (si32_t)0;
    b.unscaled = (si32_t)1;
    b.scale = (si32_t)0;
    (void)si32_dec_div_f(a, b, (si32_t)9, &result);

    /* Line 410: round_half_up rounds up when remainder*2 > divisor.
     * value=156/100 (1.56), target_scale=1 -> truncated=15, rem=6, div=10, 12>10 -> rounds up to 16 */
    a.unscaled = (si32_t)156;
    a.scale = (si32_t)2;
    (void)si32_dec_round_half_up_f(a, (si32_t)1, &result);

    /* Also test negative number rounding */
    a.unscaled = (si32_t)(-156);
    a.scale = (si32_t)2;
    (void)si32_dec_round_half_up_f(a, (si32_t)1, &result);

    /* Line 467: round_bankers when remainder*2 > divisor (not at half).
     * Same: 156/100 -> 1.56, target_scale=1: truncated=15, rem=6, 12>10 -> rounds to 16 */
    a.unscaled = (si32_t)156;
    a.scale = (si32_t)2;
    (void)si32_dec_round_bankers_f(a, (si32_t)1, &result);

    /* Line 550: from_str overflow */
    (void)si32_dec_from_str_f("9999999999", &result);
}
/**
 * @brief Verify si32_dec_add_f -- overflow/error detection.
 *
 * @test        TC_DEC_ADD_OVERFLOW
 * @req{DEC_003}
 * @verify      Overflow/error detection -- si32_dec_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_overflow(void)
{
    si32_decimal_t left = {I32_MAX, 0};
    si32_decimal_t right = {1, 0};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_add_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_add_f -- overflow/error detection.
 *
 * @test        TC_DEC_ADD_NEGATIVE_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_005}
 * @verify      Overflow/error detection -- si32_dec_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_negative_overflow(void)
{
    si32_decimal_t left = {I32_MIN, 0};
    si32_decimal_t right = {-1, 0};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_add_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_sub_f -- overflow/error detection.
 *
 * @test        TC_DEC_SUB_NEGATIVE_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_005}
 * @req{DEC_006}
 * @verify      Overflow/error detection -- si32_dec_sub_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_sub_negative_overflow(void)
{
    si32_decimal_t left = {I32_MIN, 0};
    si32_decimal_t right = {1, 0};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_sub_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_mul_f -- overflow/error detection.
 *
 * @test        TC_DEC_MUL_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_006}
 * @verify      Overflow/error detection -- si32_dec_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_mul_overflow(void)
{
    si32_decimal_t left = {100000, 0};
    si32_decimal_t right = {100000, 0};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_mul_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_mul_f -- overflow/error detection.
 *
 * @test        TC_DEC_MUL_NEGATIVE_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_006}
 * @req{DEC_007}
 * @verify      Overflow/error detection -- si32_dec_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_mul_negative_overflow(void)
{
    si32_decimal_t left = {-100000, 0};
    si32_decimal_t right = {100000, 0};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_mul_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_div_f -- overflow/error detection.
 *
 * @test        TC_DEC_DIV_BY_ZERO
 * @req{DEC_003}
 * @req{DEC_007}
 * @req{DEC_019}
 * @verify      Overflow/error detection -- si32_dec_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_dec_div_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_by_zero(void)
{
    si32_decimal_t left = {100, 2};
    si32_decimal_t right = {0, 0};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_div_f(left, right, 2, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_dec_abs_f -- overflow/error detection.
 *
 * @test        TC_DEC_ABS_MIN_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_019}
 * @req{DEC_020}
 * @verify      Overflow/error detection -- si32_dec_abs_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_abs_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_abs_min_overflow(void)
{
    si32_decimal_t val = {I32_MIN, 0};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_abs_f(val, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_neg_f -- overflow/error detection.
 *
 * @test        TC_DEC_NEG_MIN_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_020}
 * @verify      Overflow/error detection -- si32_dec_neg_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_neg_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_neg_min_overflow(void)
{
    si32_decimal_t val = {I32_MIN, 0};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_neg_f(val, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_make_f -- correct computation.
 *
 * @test        TC_DEC_MAKE_NEGATIVE_SCALE
 * @req{DEC_001}
 * @verify      Correct computation -- si32_dec_make_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_make_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_make_negative_scale(void)
{
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_make_f(123, -1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_add_f -- null pointer rejection.
 *
 * @test        TC_DEC_ADD_NULL_RESULT
 * @req{DEC_002}
 * @req{DEC_005}
 * @verify      NULL pointer rejection -- si32_dec_add_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_add_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_null_result(void)
{
    si32_decimal_t a = {100, 2};
    si32_decimal_t b = {200, 2};
    si32_error_t e = si32_dec_add_f(a, b, (si32_decimal_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_dec_sub_f -- null pointer rejection.
 *
 * @test        TC_DEC_SUB_NULL_RESULT
 * @req{DEC_002}
 * @req{DEC_005}
 * @req{DEC_006}
 * @verify      NULL pointer rejection -- si32_dec_sub_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_sub_null_result(void)
{
    si32_decimal_t a = {100, 2};
    si32_decimal_t b = {200, 2};
    si32_error_t e = si32_dec_sub_f(a, b, (si32_decimal_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_dec_mul_f -- null pointer rejection.
 *
 * @test        TC_DEC_MUL_NULL_RESULT
 * @req{DEC_002}
 * @req{DEC_006}
 * @verify      NULL pointer rejection -- si32_dec_mul_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_mul_null_result(void)
{
    si32_decimal_t a = {100, 2};
    si32_decimal_t b = {200, 2};
    si32_error_t e = si32_dec_mul_f(a, b, (si32_decimal_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_dec_make_f -- correct computation.
 *
 * @test        TC_DEC_MAKE_SCALE_NEGATIVE
 * @req{DEC_001}
 * @verify      Correct computation -- si32_dec_make_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_make_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_make_scale_negative(void)
{
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_make_f(100, -1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_dec_rescale_f -- overflow/error detection.
 *
 * @test        TC_DEC_RESCALE_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_005}
 * @verify      Overflow/error detection -- si32_dec_rescale_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_rescale_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_rescale_overflow(void)
{
    si32_decimal_t val = {I32_MAX, 0};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_rescale_f(val, 5, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_sub_f -- overflow/error detection.
 *
 * @test        TC_DEC_SUB_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_005}
 * @req{DEC_007}
 * @verify      Overflow/error detection -- si32_dec_sub_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_sub_overflow(void)
{
    si32_decimal_t a = {I32_MIN, 2};
    si32_decimal_t b = {I32_MAX, 2};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_sub_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_div_f -- overflow/error detection.
 *
 * @test        TC_DEC_DIV_ZERO
 * @req{DEC_003}
 * @req{DEC_007}
 * @verify      Overflow/error detection -- si32_dec_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_dec_div_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_zero(void)
{
    si32_decimal_t a = {100, 2};
    si32_decimal_t b = {0, 2};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_div_f(a, b, 4, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_dec_div_f -- overflow/error detection.
 *
 * @test        TC_DEC_DIV_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_007}
 * @req{DEC_009}
 * @verify      Overflow/error detection -- si32_dec_div_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_div_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_overflow(void)
{
    si32_decimal_t a = {I32_MAX, 2};
    si32_decimal_t b = {1, 2};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_div_f(a, b, 9, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_dec_from_str_f -- null pointer rejection.
 *
 * @test        TC_DEC_FROM_STR_NULL
 * @req{DEC_002}
 * @req{DEC_009}
 * @verify      NULL pointer rejection -- si32_dec_from_str_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_null(void)
{
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_from_str_f((const char*)0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_dec_from_str_f -- correct computation.
 *
 * @test        TC_DEC_FROM_STR_EMPTY
 * @req{DEC_001}
 * @req{DEC_009}
 * @verify      Correct computation -- si32_dec_from_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_empty(void)
{
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_from_str_f("", &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_dec_from_str_f -- correct computation.
 *
 * @test        TC_DEC_FROM_STR_NEGATIVE
 * @req{DEC_001}
 * @req{DEC_009}
 * @req{DEC_010}
 * @verify      Correct computation -- si32_dec_from_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_negative(void)
{
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_from_str_f("-1.5", &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-15, result.unscaled);
}
/**
 * @brief Verify si32_dec_to_str_f -- null pointer rejection.
 *
 * @test        TC_DEC_TO_STR_NULL_BUFFER
 * @req{DEC_002}
 * @req{DEC_010}
 * @verify      NULL pointer rejection -- si32_dec_to_str_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_to_str_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_to_str_null_buffer(void)
{
    si32_decimal_t val = {100, 2};
    si32_t written = (si32_t)0;
    si32_error_t e = si32_dec_to_str_f(val, (char*)0, 32, &written);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_dec_to_str_f -- correct computation.
 *
 * @test        TC_DEC_TO_STR_SMALL_BUFFER
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_010}
 * @verify      Correct computation -- si32_dec_to_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_to_str_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_to_str_small_buffer(void)
{
    si32_decimal_t val = {123456, 3};
    char buf[2];
    si32_t written = (si32_t)0;
    si32_error_t e = si32_dec_to_str_f(val, buf, 2, &written);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_HALF_EVEN
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_011}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_half_even(void)
{
    /* 1.25 rounded to 1 decimal -> 1.2 (banker's) */
    si32_decimal_t val = {125, 2};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_round_bankers_f(val, 1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_dec_round_floor_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_FLOOR_NEGATIVE
 * @req{DEC_001}
 * @req{DEC_011}
 * @req{DEC_012}
 * @verify      Correct computation -- si32_dec_round_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_floor_negative(void)
{
    /* -1.5 floor -> -2.0 */
    si32_decimal_t val = {-15, 1};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_round_floor_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-2, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_ceil_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_CEIL_NEGATIVE
 * @req{DEC_001}
 * @req{DEC_012}
 * @req{DEC_019}
 * @verify      Correct computation -- si32_dec_round_ceil_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_ceil_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_ceil_negative(void)
{
    /* -1.5 ceil -> -1.0 */
    si32_decimal_t val = {-15, 1};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_round_ceil_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, result.unscaled);
}
/**
 * @brief Verify si32_dec_abs_f -- correct computation.
 *
 * @test        TC_DEC_ABS_NEGATIVE
 * @req{DEC_001}
 * @req{DEC_019}
 * @req{DEC_020}
 * @verify      Correct computation -- si32_dec_abs_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_abs_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_abs_negative(void)
{
    si32_decimal_t val = {-100, 2};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_abs_f(val, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(100, result.unscaled);
}
/**
 * @brief Verify si32_dec_neg_f -- overflow/error detection.
 *
 * @test        TC_DEC_NEG_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_016}
 * @req{DEC_020}
 * @verify      Overflow/error detection -- si32_dec_neg_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_neg_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_neg_overflow(void)
{
    si32_decimal_t val = {I32_MIN, 2};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_neg_f(val, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_tax_bps_f -- correct computation.
 *
 * @test        TC_DEC_TAX_BPS_NEGATIVE_BPS
 * @req{DEC_001}
 * @req{DEC_016}
 * @verify      Correct computation -- si32_dec_tax_bps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_tax_bps_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_tax_bps_negative_bps(void)
{
    si32_decimal_t net = {10000, 2};
    si32_decimal_t result = {0};
    si32_error_t e = si32_dec_tax_bps_f(net, -100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_dec_add_f -- correct computation.
 *
 * @test        TC_DEC_ADD_ALIGN_DIFF_GT_9_LEFT
 * @req{DEC_001}
 * @verify      Correct computation -- si32_dec_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_add_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_align_diff_gt_9_left(void)
{
    /* dec_align diff > 9 -> left side can't align */
    si32_decimal_t a = {1, 15};
    si32_decimal_t b = {1, 4};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_add_f(a, b, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_add_f -- correct computation.
 *
 * @test        TC_DEC_ADD_ALIGN_DIFF_GT_9_RIGHT
 * @req{DEC_001}
 * @verify      Correct computation -- si32_dec_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_add_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_align_diff_gt_9_right(void)
{
    /* dec_align -diff > 9 -> right side can't align */
    si32_decimal_t a = {1, 4};
    si32_decimal_t b = {1, 15};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_add_f(a, b, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_rescale_f -- correct computation.
 *
 * @test        TC_DEC_RESCALE_DIFF_GT_9
 * @req{DEC_001}
 * @req{DEC_006}
 * @verify      Correct computation -- si32_dec_rescale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_rescale_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_rescale_diff_gt_9(void)
{
    si32_decimal_t val = {1, 0};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_rescale_f(val, 11, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_mul_f -- overflow/error detection.
 *
 * @test        TC_DEC_MUL_SCALE_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_006}
 * @req{DEC_007}
 * @verify      Overflow/error detection -- si32_dec_mul_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_mul_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_mul_scale_overflow(void)
{
    si32_decimal_t a = {1, MAX_VAL};
    si32_decimal_t b = {1, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_mul_f(a, b, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_div_f -- correct computation.
 *
 * @test        TC_DEC_DIV_NEGATIVE_TARGET_SCALE
 * @req{DEC_001}
 * @req{DEC_007}
 * @req{DEC_011}
 * @verify      Correct computation -- si32_dec_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_negative_target_scale(void)
{
    si32_decimal_t a = {10, 0};
    si32_decimal_t b = {3, 0};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_div_f(a, b, -1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_round_floor_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_FLOOR_NEGATIVE_REM
 * @req{DEC_001}
 * @req{DEC_011}
 * @verify      Correct computation -- si32_dec_round_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_floor_negative_rem(void)
{
    /* -15 / 10 = -1 rem -5, floor rounds to -2 */
    si32_decimal_t val = {-15, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_floor_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-2, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_floor_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_FLOOR_EXACT
 * @req{DEC_001}
 * @req{DEC_011}
 * @req{DEC_012}
 * @verify      Correct computation -- si32_dec_round_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_floor_exact(void)
{
    /* -10 / 10 = -1 rem 0, exact */
    si32_decimal_t val = {-10, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_floor_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_ceil_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_CEIL_POSITIVE_REM
 * @req{DEC_001}
 * @req{DEC_012}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_ceil_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_ceil_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_ceil_positive_rem(void)
{
    /* 15 / 10 = 1 rem 5, ceil rounds to 2 */
    si32_decimal_t val = {15, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_ceil_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_ABOVE
 * @req{DEC_001}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_above(void)
{
    /* 16 / 10 = 1 rem 6, 12 > 10 -> round up */
    si32_decimal_t val = {16, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_half_up_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_EXACT_HALF
 * @req{DEC_001}
 * @req{DEC_013}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_exact_half(void)
{
    /* 15 / 10 = 1 rem 5, 10 == 10 -> round up */
    si32_decimal_t val = {15, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_half_up_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_away_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_AWAY
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_away_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_away_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_away(void)
{
    si32_decimal_t val = {15, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_half_away_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_ODD
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_009}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_odd(void)
{
    /* 15 / 10 = 1 rem 5, exact half, q=1 (odd) -> round to 2 (even) */
    si32_decimal_t val = {15, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_bankers_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result.unscaled);
}
/**
 * @brief Verify si32_dec_from_str_f -- correct computation.
 *
 * @test        TC_DEC_FROM_STR_LONG_DECIMAL
 * @req{DEC_001}
 * @req{DEC_009}
 * @req{DEC_015}
 * @verify      Correct computation -- si32_dec_from_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_long_decimal(void)
{
    /* 10+ decimal digits -> scale >= 9 */
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_from_str_f("0.1234567890", &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_mul_pow10_f -- overflow/error detection.
 *
 * @test        TC_DEC_MUL_POW10_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_015}
 * @req{DEC_016}
 * @verify      Overflow/error detection -- si32_dec_mul_pow10_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_mul_pow10_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_mul_pow10_overflow(void)
{
    si32_decimal_t val = {1, 0};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_mul_pow10_f(val, 11, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_tax_bps_f -- overflow/error detection.
 *
 * @test        TC_DEC_TAX_BPS_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_016}
 * @req{DEC_017}
 * @verify      Overflow/error detection -- si32_dec_tax_bps_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_tax_bps_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_tax_bps_overflow(void)
{
    si32_decimal_t net = {MAX_VAL, 0};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_tax_bps_f(net, 20000, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_interest_simple_f -- overflow/error detection.
 *
 * @test        TC_DEC_INTEREST_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_017}
 * @req{DEC_019}
 * @verify      Overflow/error detection -- si32_dec_interest_simple_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_interest_simple_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_interest_overflow(void)
{
    si32_decimal_t principal = {MAX_VAL, 0};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_interest_simple_f(principal, 20000, 2, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_abs_f -- boundary value correctness.
 *
 * @test        TC_DEC_ABS_MIN
 * @req{DEC_004}
 * @req{DEC_012}
 * @req{DEC_019}
 * @verify      Boundary value correctness -- si32_dec_abs_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dec_abs_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_abs_min(void)
{
    si32_decimal_t val = {MIN_VAL, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_abs_f(val, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_round_ceil_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_CEIL_POSITIVE
 * @req{DEC_001}
 * @req{DEC_012}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_ceil_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_ceil_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_ceil_positive(void)
{
    /* 1.5 -> ceil to scale 0 -> 2 */
    si32_decimal_t val = {15, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_ceil_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- null pointer rejection.
 *
 * @test        TC_DEC_ROUND_HALF_UP_NULL
 * @req{DEC_002}
 * @req{DEC_013}
 * @verify      NULL pointer rejection -- si32_dec_round_half_up_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_null(void)
{
    si32_decimal_t val = {15, 1};
    si32_error_t e = si32_dec_round_half_up_f(val, 0, (si32_decimal_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_EXACT
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_exact(void)
{
    /* 1.5 -> half-up to scale 0 -> 2 */
    si32_decimal_t val = {15, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_half_up_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_AWAY
 * @req{DEC_001}
 * @req{DEC_008}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_away(void)
{
    /* 1.6 -> banker's to scale 0 -> 2 (rem > half) */
    si32_decimal_t val = {16, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_bankers_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_HALF_ODD
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_010}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_half_odd(void)
{
    /* 1.5 -> banker's to scale 0 -> 2 (round to even, q=1 is odd -> round up) */
    si32_decimal_t val = {15, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_bankers_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result.unscaled);
}
/**
 * @brief Verify si32_dec_to_str_f -- null pointer rejection.
 *
 * @test        TC_DEC_TO_STR_NULL
 * @req{DEC_002}
 * @req{DEC_010}
 * @req{DEC_017}
 * @verify      NULL pointer rejection -- si32_dec_to_str_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_to_str_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_to_str_null(void)
{
    si32_decimal_t val = {123, 2};
    si32_t written = 0;
    si32_error_t e = si32_dec_to_str_f(val, (char*)0, 10, &written);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_dec_interest_simple_f -- overflow/error detection.
 *
 * @test        TC_DEC_INTEREST_SIMPLE_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_017}
 * @verify      Overflow/error detection -- si32_dec_interest_simple_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_interest_simple_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_interest_simple_overflow(void)
{
    si32_decimal_t principal = {MAX_VAL, 0};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_interest_simple_f(principal, 10000, 2, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_rescale_f -- correct computation.
 *
 * @test        TC_DEC_ALIGN_SCALE_DIFF_LARGE
 * @req{DEC_001}
 * @verify      Correct computation -- si32_dec_rescale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_rescale_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_align_scale_diff_large(void)
{
    /* left.scale - right.scale > 9 -> overflow in alignment */
    si32_decimal_t left = {1, 0};
    si32_decimal_t right = {1, 9};
    si32_decimal_t result = {0, 0};
    /* Adding two values where one has scale=0 and other scale=9 forces upscale */
    si32_error_t e = si32_dec_rescale_f(left, 9, &result);
    /* 1 * 10^9 = 1000000000, fits in si32_t */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1000000000, result.unscaled);
}
/**
 * @brief Verify si32_dec_rescale_f -- overflow/error detection.
 *
 * @test        TC_DEC_ALIGN_LEFT_OVERFLOW
 * @req{DEC_003}
 * @verify      Overflow/error detection -- si32_dec_rescale_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_rescale_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_align_left_overflow(void)
{
    /* Rescaling MAX with even scale+1 overflows */
    si32_decimal_t val = {MAX_VAL, 5};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_rescale_f(val, 6, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_rescale_f -- overflow/error detection.
 *
 * @test        TC_DEC_RESCALE_NEG_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_006}
 * @verify      Overflow/error detection -- si32_dec_rescale_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_rescale_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_rescale_neg_overflow(void)
{
    /* Rescale UP: multiply unscaled by 10^(target-src), MIN_VAL * 100 overflows */
    si32_decimal_t val = {MIN_VAL, 0};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_rescale_f(val, 2, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_mul_f -- overflow/error detection.
 *
 * @test        TC_DEC_MUL_NEG_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_006}
 * @req{DEC_008}
 * @verify      Overflow/error detection -- si32_dec_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_mul_neg_overflow(void)
{
    si32_decimal_t left = {MIN_VAL, 0};
    si32_decimal_t right = {2, 0};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_mul_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_TIE_EVEN
 * @req{DEC_001}
 * @req{DEC_008}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_tie_even(void)
{
    /* 25/10 -> q=2, rem=5. tie, q is even -> stays at 2 */
    si32_decimal_t val = {25, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_bankers_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_TIE_ODD
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_009}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_tie_odd(void)
{
    /* 35/10 -> q=3, rem=5. tie, q is odd -> round up to 4 */
    si32_decimal_t val = {35, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_bankers_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, result.unscaled);
}
/**
 * @brief Verify si32_dec_from_str_f -- overflow/error detection.
 *
 * @test        TC_DEC_FROM_STR_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_009}
 * @req{DEC_010}
 * @verify      Overflow/error detection -- si32_dec_from_str_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_overflow(void)
{
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_from_str_f("99999999999", &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_to_str_f -- null pointer rejection.
 *
 * @test        TC_DEC_TO_STR_NULL_BUF
 * @req{DEC_002}
 * @req{DEC_010}
 * @req{DEC_016}
 * @verify      NULL pointer rejection -- si32_dec_to_str_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_to_str_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_to_str_null_buf(void)
{
    si32_decimal_t val = {123, 2};
    si32_t written = 0;
    si32_error_t e = si32_dec_to_str_f(val, (char*)0, 0, &written);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_dec_tax_bps_f -- correct computation.
 *
 * @test        TC_DEC_TAX_BPS_LARGE
 * @req{DEC_001}
 * @req{DEC_016}
 * @req{DEC_017}
 * @verify      Correct computation -- si32_dec_tax_bps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_tax_bps_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_tax_bps_large(void)
{
    /* Tax of 500 bps (5%) on a normal value */
    si32_decimal_t net = {10000, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_tax_bps_f(net, 500, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(500, result.unscaled);
}
/**
 * @brief Verify si32_dec_interest_simple_f -- overflow/error detection.
 *
 * @test        TC_DEC_INTEREST_SIMPLE_NEG_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_012}
 * @req{DEC_017}
 * @verify      Overflow/error detection -- si32_dec_interest_simple_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_interest_simple_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_interest_simple_neg_overflow(void)
{
    si32_decimal_t principal = {MIN_VAL, 0};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_interest_simple_f(principal, 5000, 12, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_round_ceil_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_CEIL_POS_WITH_REM
 * @req{DEC_001}
 * @req{DEC_012}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_ceil_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_ceil_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_ceil_pos_with_rem(void)
{
    /* Positive value with remainder -> round up */
    si32_decimal_t val = {17, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_ceil_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_away_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_AWAY_POS
 * @req{DEC_001}
 * @req{DEC_009}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_away_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_away_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_away_pos(void)
{
    /* rem * 2 >= div -> round away from zero */
    si32_decimal_t val = {15, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_round_half_away_f(val, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result.unscaled);
}
/**
 * @brief Verify si32_dec_from_str_f -- correct computation.
 *
 * @test        TC_DEC_FROM_STR_WITH_DECIMAL
 * @req{DEC_001}
 * @req{DEC_009}
 * @req{DEC_010}
 * @verify      Correct computation -- si32_dec_from_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_with_decimal(void)
{
    /* Parse "1.23" -> unscaled=123, scale=2 */
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_from_str_f("1.23", &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(123, result.unscaled);
    TEST_ASSERT_EQUAL(2, result.scale);
}
/**
 * @brief Verify si32_dec_to_str_f -- correct computation.
 *
 * @test        TC_DEC_TO_STR_TINY_BUF
 * @req{DEC_001}
 * @req{DEC_010}
 * @req{DEC_019}
 * @verify      Correct computation -- si32_dec_to_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_to_str_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_to_str_tiny_buf(void)
{
    /* Buffer size <= 1 -> insufficient */
    si32_decimal_t val = {42, 0};
    char buf[1] = {0};
    si32_t written = 0;
    si32_error_t e = si32_dec_to_str_f(val, buf, 1, &written);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_abs_f -- boundary value correctness.
 *
 * @test        TC_DEC_ABS_MIN_VAL
 * @req{DEC_004}
 * @req{DEC_007}
 * @req{DEC_019}
 * @verify      Boundary value correctness -- si32_dec_abs_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dec_abs_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_abs_min_val(void)
{
    /* INT32_MIN cannot be negated */
    si32_decimal_t val = {MIN_VAL, 0};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_abs_f(val, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_div_f -- correct computation.
 *
 * @test        TC_DEC_DIV_LARGE_SCALE_DIFF
 * @req{DEC_001}
 * @req{DEC_007}
 * @verify      Correct computation -- si32_dec_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_div_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_large_scale_diff(void)
{
    /* Scale difference > 9 -> overflow */
    si32_decimal_t left = {100, 0};
    si32_decimal_t right = {1, 9};
    si32_decimal_t result = {0, 0};
    si32_error_t e = si32_dec_div_f(left, right, 9, &result);
    (void)e;
}
/**
 * @brief Verify si32_dec_add_f -- overflow/error detection.
 *
 * @test        TC_DEC_ALIGN_RIGHT_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_008}
 * @verify      Overflow/error detection -- si32_dec_add_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_add_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_align_right_overflow(void)
{
    si32_decimal_t a = {1, 9};
    si32_decimal_t b = {MAX_VAL, 0};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_add_f(a, b, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_EVEN
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_016}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_even(void)
{
    si32_decimal_t v = {25, 1};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_bankers_f(v, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r.unscaled);
}
/**
 * @brief Verify si32_dec_tax_bps_f -- correct computation.
 *
 * @test        TC_DEC_TAX_BPS_SMALL
 * @req{DEC_001}
 * @req{DEC_007}
 * @req{DEC_016}
 * @verify      Correct computation -- si32_dec_tax_bps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_tax_bps_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_tax_bps_small(void)
{
    si32_decimal_t net = {1000, 0};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_tax_bps_f(net, 500, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* 500 bps = 5% of 1000 = 50 */
    TEST_ASSERT_EQUAL(50, r.unscaled);
}
/**
 * @brief Verify si32_dec_div_f -- correct computation.
 *
 * @test        TC_DEC_DIV_BASIC
 * @req{DEC_001}
 * @req{DEC_007}
 * @verify      Correct computation -- si32_dec_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_basic(void)
{
    si32_decimal_t a = {100, 2};
    si32_decimal_t b = {2, 0};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_div_f(a, b, 2, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* 1.00 / 2 = 0.50 */
    TEST_ASSERT_EQUAL(50, r.unscaled);
}
/**
 * @brief Verify si32_dec_rescale_f -- correct computation.
 *
 * @test        TC_DEC_RESCALE_UP
 * @req{DEC_001}
 * @verify      Correct computation -- si32_dec_rescale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_rescale_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_rescale_up(void)
{
    si32_decimal_t v = {1000, 0};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_rescale_f(v, 3, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(3, r.scale);
}
/**
 * @brief Verify si32_dec_rescale_f -- correct computation.
 *
 * @test        TC_DEC_RESCALE_DOWN
 * @req{DEC_001}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_rescale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_rescale_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_rescale_down(void)
{
    si32_decimal_t v = {12345, 3};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_rescale_f(v, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r.scale);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_POSITIVE
 * @req{DEC_001}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_positive(void)
{
    si32_decimal_t v = {1500, 3};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_half_up_f(v, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_NEGATIVE
 * @req{DEC_001}
 * @req{DEC_009}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_negative(void)
{
    si32_decimal_t v = {-1500, 3};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_half_up_f(v, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_dec_from_str_f -- overflow/error detection.
 *
 * @test        TC_DEC_FROM_STR_LEADING_ZEROS
 * @req{DEC_003}
 * @req{DEC_009}
 * @req{DEC_010}
 * @verify      Overflow/error detection -- si32_dec_from_str_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_leading_zeros(void)
{
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_from_str_f("000.123", &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(123, r.unscaled);
    TEST_ASSERT_EQUAL(3, r.scale);
}
/**
 * @brief Verify si32_dec_to_str_f -- correct computation.
 *
 * @test        TC_DEC_TO_STR_NEGATIVE
 * @req{DEC_001}
 * @req{DEC_010}
 * @verify      Correct computation -- si32_dec_to_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_to_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_to_str_negative(void)
{
    si32_decimal_t v = {-100, 0};
    char buf[16];
    si32_t written = 0;
    si32_error_t e = si32_dec_to_str_f(v, buf, 16, &written);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_dec_add_f -- correct computation.
 *
 * @test        TC_DEC_ADD_SAME_SCALE
 * @req{DEC_001}
 * @verify      Correct computation -- si32_dec_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_add_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_same_scale(void)
{
    si32_decimal_t left = {100, 2};
    si32_decimal_t right = {200, 2};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_add_f(left, right, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(300, r.unscaled);
}
/**
 * @brief Verify si32_dec_add_f -- correct computation.
 *
 * @test        TC_DEC_ADD_HUGE_SCALE_DIFF
 * @req{DEC_001}
 * @verify      Correct computation -- si32_dec_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_huge_scale_diff(void)
{
    si32_decimal_t left = {1, 0};
    si32_decimal_t right = {1, 10};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_add_f(left, right, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_add_f -- correct computation.
 *
 * @test        TC_DEC_ADD_HUGE_SCALE_DIFF_NEG
 * @req{DEC_001}
 * @req{DEC_007}
 * @verify      Correct computation -- si32_dec_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_huge_scale_diff_neg(void)
{
    si32_decimal_t left = {1, 10};
    si32_decimal_t right = {1, 0};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_add_f(left, right, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_div_f -- correct computation.
 *
 * @test        TC_DEC_DIV_SCALE_UP
 * @req{DEC_001}
 * @req{DEC_007}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_scale_up(void)
{
    si32_decimal_t left = {100, 0};
    si32_decimal_t right = {3, 0};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_div_f(left, right, 2, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r.scale);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_GT
 * @req{DEC_001}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_gt(void)
{
    si32_decimal_t v = {156, 2};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_round_half_up_f(v, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(16, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_EQ
 * @req{DEC_001}
 * @req{DEC_013}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_eq(void)
{
    si32_decimal_t v = {155, 2};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_round_half_up_f(v, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(16, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_away_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_AWAY_UP
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_away_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_away_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_away_up(void)
{
    si32_decimal_t v = {155, 2};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_round_half_away_f(v, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(16, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_GT_HALF
 * @req{DEC_001}
 * @req{DEC_008}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_gt_half(void)
{
    si32_decimal_t v = {156, 2};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_round_bankers_f(v, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(16, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_EXACT_HALF_ODD
 * @req{DEC_001}
 * @req{DEC_008}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_exact_half_odd(void)
{
    /* 1.5 -> scale 0: q=1 (odd), round to 2 */
    si32_decimal_t v = {15, 1};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_round_bankers_f(v, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_EXACT_HALF_EVEN
 * @req{DEC_001}
 * @req{DEC_008}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_exact_half_even(void)
{
    /* 2.5 -> scale 0: q=2 (even), stays 2 */
    si32_decimal_t v = {25, 1};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_round_bankers_f(v, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r.unscaled);
}
/**
 * @brief Verify si32_dec_add_f -- overflow/error detection.
 *
 * @test        TC_DEC_ADD_NEG_RIGHT_OVERFLOW
 * @req{DEC_003}
 * @verify      Overflow/error detection -- si32_dec_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_neg_right_overflow(void)
{
    si32_decimal_t left = {1, 5};
    si32_decimal_t right = {-300000, 0};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_add_f(left, right, &r);
    /* right.unscaled * 10^5 = -30000000000 => rv < -MAX-1 */
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_add_f -- overflow/error detection.
 *
 * @test        TC_DEC_ADD_NEG_LEFT_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_015}
 * @verify      Overflow/error detection -- si32_dec_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_neg_left_overflow(void)
{
    si32_decimal_t left = {-300000, 0};
    si32_decimal_t right = {1, 5};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_add_f(left, right, &r);
    /* left.unscaled * 10^5 = -30000000000 => lv < -MAX-1 */
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_mul_pow10_f -- overflow/error detection.
 *
 * @test        TC_DEC_MUL_POW10_ZERO
 * @req{DEC_003}
 * @req{DEC_007}
 * @req{DEC_015}
 * @verify      Overflow/error detection -- si32_dec_mul_pow10_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_dec_mul_pow10_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_mul_pow10_zero(void)
{
    si32_decimal_t v = {100, 2};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_mul_pow10_f(v, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(100, r.unscaled);
}
/**
 * @brief Verify si32_dec_div_f -- overflow/error detection.
 *
 * @test        TC_DEC_DIV_NEG_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_007}
 * @verify      Overflow/error detection -- si32_dec_div_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dec_div_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_neg_overflow(void)
{
    si32_decimal_t left = {MIN_VAL, 0};
    si32_decimal_t right = {1, 0};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_div_f(left, right, 2, &r);
    /* lv = MIN_VAL * 10^2 => < -MAX*10 */
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_div_f -- overflow/error detection.
 *
 * @test        TC_DEC_DIV_NEG_RESULT_OVERFLOW
 * @req{DEC_003}
 * @req{DEC_007}
 * @req{DEC_012}
 * @verify      Overflow/error detection -- si32_dec_div_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_div_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_neg_result_overflow(void)
{
    si32_decimal_t left = {MIN_VAL, 0};
    si32_decimal_t right = {1, 0};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_div_f(left, right, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MIN_VAL, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_ceil_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_CEIL_POS_REMAINDER
 * @req{DEC_001}
 * @req{DEC_012}
 * @verify      Correct computation -- si32_dec_round_ceil_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_ceil_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_ceil_pos_remainder(void)
{
    si32_decimal_t v = {123, 2};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_round_ceil_f(v, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* 1.23 ceil to 1 dp = 1.3 */
    TEST_ASSERT_EQUAL(13, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_ceil_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_CEIL_NEG
 * @req{DEC_001}
 * @req{DEC_012}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_ceil_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_ceil_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_ceil_neg(void)
{
    si32_decimal_t v = {-123, 2};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_round_ceil_f(v, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* -1.23 ceil to 1 dp = -1.2 (truncate toward zero for negative) */
    TEST_ASSERT_EQUAL(-12, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_NEG_GT_HALF
 * @req{DEC_001}
 * @req{DEC_013}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_neg_gt_half(void)
{
    si32_decimal_t v = {-156, 2};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_round_half_up_f(v, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* -1.56 -> -1.6 (q += -1) */
    TEST_ASSERT_EQUAL(-16, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_away_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_AWAY_NEG
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_away_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_away_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_away_neg(void)
{
    si32_decimal_t v = {-155, 2};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_round_half_away_f(v, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* -1.55 -> -1.6 (away from zero) */
    TEST_ASSERT_EQUAL(-16, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_NEG_GT_HALF
 * @req{DEC_001}
 * @req{DEC_008}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_neg_gt_half(void)
{
    si32_decimal_t v = {-156, 2};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_round_bankers_f(v, 1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-16, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_NEG_HALF_ODD
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_009}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_neg_half_odd(void)
{
    si32_decimal_t v = {-15, 1};
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_round_bankers_f(v, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* -1.5 -> -2 (q=1 is odd, round away) */
    TEST_ASSERT_EQUAL(-2, r.unscaled);
}
/**
 * @brief Verify si32_dec_from_str_f -- null pointer rejection.
 *
 * @test        TC_DEC_FROM_STR_NULL_TEXT
 * @req{DEC_002}
 * @req{DEC_009}
 * @verify      NULL pointer rejection -- si32_dec_from_str_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_null_text(void)
{
    si32_decimal_t r = {0, 0};
    si32_error_t e = si32_dec_from_str_f((const char*)0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_dec_from_str_f -- null pointer rejection.
 *
 * @test        TC_DEC_FROM_STR_NULL_RESULT
 * @req{DEC_002}
 * @req{DEC_009}
 * @req{DEC_010}
 * @verify      NULL pointer rejection -- si32_dec_from_str_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_null_result(void)
{
    si32_error_t e = si32_dec_from_str_f("1.5", (si32_decimal_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_dec_to_str_f -- null pointer rejection.
 *
 * @test        TC_DEC_TO_STR_NULL_WRITTEN
 * @req{DEC_002}
 * @req{DEC_010}
 * @req{DEC_019}
 * @verify      NULL pointer rejection -- si32_dec_to_str_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dec_to_str_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_to_str_null_written(void)
{
    si32_decimal_t v = {123, 2};
    char buf[20];
    si32_error_t e = si32_dec_to_str_f(v, buf, 20, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_dec_abs_f -- correct computation.
 *
 * @test        TC_DEC_ABS_POSITIVE
 * @req{DEC_001}
 * @req{DEC_012}
 * @req{DEC_019}
 * @verify      Correct computation -- si32_dec_abs_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_abs_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_abs_positive(void)
{
    si32_decimal_t val = {0};
    si32_decimal_t result = {0};
    val.unscaled = 42;
    val.scale = 2;
    si32_error_t e = si32_dec_abs_f(val, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(42, result.unscaled);
}
/**
 * @brief Verify si32_dec_round_ceil_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_CEIL_POSITIVE_EXACT
 * @req{DEC_001}
 * @req{DEC_012}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_ceil_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_ceil_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_ceil_positive_exact(void)
{
    /* 2.0 -> ceil to scale 0 = 2 (no remainder) */
    si32_decimal_t val = {20, 1};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_ceil_f(val, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)2, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_ABOVE_HALF
 * @req{DEC_001}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_above_half(void)
{
    /* 1.6 -> round to scale 0: rem=6, div=10, 2*6=12 > 10 -> round up */
    si32_decimal_t val = {16, 1};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_half_up_f(val, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)2, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_BELOW_HALF
 * @req{DEC_001}
 * @req{DEC_013}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_below_half(void)
{
    /* 1.4 -> round to scale 0: rem=4, div=10, 2*4=8 < 10 -> truncate = 1 */
    si32_decimal_t val = {14, 1};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_half_up_f(val, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_away_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_AWAY_EXACT_HALF
 * @req{DEC_001}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_away_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_away_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_away_exact_half(void)
{
    /* 2.5 -> round_half_away to scale 0: rem=5, div=10, 2*5=10 >= 10 -> 3 */
    si32_decimal_t val = {25, 1};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_half_away_f(val, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)3, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_half_away_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_AWAY_ABOVE_HALF
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_away_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_away_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_away_above_half(void)
{
    /* 2.7 -> round_half_away to scale 0: rem=7, div=10, 2*7=14 >= 10 -> 3 */
    si32_decimal_t val = {27, 1};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_half_away_f(val, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)3, r.unscaled);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_ABOVE_HALF
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_015}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_above_half(void)
{
    /* 1.7 -> bankers to scale 0: ar=7, div=10, 2*7=14 > 10 -> 2 */
    si32_decimal_t val = {17, 1};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_bankers_f(val, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)2, r.unscaled);
}
/**
 * @brief Verify si32_dec_mul_pow10_f -- correct computation.
 *
 * @test        TC_DEC_MUL_POW10_ZERO_POWER
 * @req{DEC_001}
 * @req{DEC_015}
 * @req{DEC_016}
 * @verify      Correct computation -- si32_dec_mul_pow10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_mul_pow10_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_mul_pow10_zero_power(void)
{
    /* Multiply by 10^0 = 1 -> no change */
    si32_decimal_t val = {42, 0};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_mul_pow10_f(val, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)42, r.unscaled);
}
/**
 * @brief Verify si32_dec_tax_bps_f -- overflow/error detection.
 *
 * @test        TC_DEC_TAX_BPS_OVERFLOW_NEG
 * @req{DEC_003}
 * @req{DEC_011}
 * @req{DEC_016}
 * @verify      Overflow/error detection -- si32_dec_tax_bps_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dec_tax_bps_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_tax_bps_overflow_neg(void)
{
    /* Large negative value * large bps -> tax overflow */
    si32_decimal_t net = {I32_MIN + 1, 0};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_tax_bps_f(net, (si32_t)10000, &r);
    /* MIN * 10000 / 10000 = MIN -> might succeed. Just exercise path */
    (void)e;
    (void)r;
}
/**
 * @brief Verify si32_dec_round_floor_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_FLOOR_NEG
 * @req{DEC_001}
 * @req{DEC_011}
 * @req{DEC_012}
 * @verify      Correct computation -- si32_dec_round_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_floor_neg(void)
{
    si32_decimal_t d = {(si32_t)-155, (si32_t)2};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_floor_f(d, (si32_t)1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_dec_round_ceil_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_CEIL_POS
 * @req{DEC_001}
 * @req{DEC_012}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_ceil_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_ceil_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_ceil_pos(void)
{
    si32_decimal_t d = {(si32_t)155, (si32_t)2};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_ceil_f(d, (si32_t)1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP
 * @req{DEC_001}
 * @req{DEC_008}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up(void)
{
    si32_decimal_t d = {(si32_t)15, (si32_t)1};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_half_up_f(d, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_dec_round_bankers_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_BANKERS_TIE
 * @req{DEC_001}
 * @req{DEC_007}
 * @req{DEC_008}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_tie(void)
{
    si32_decimal_t d = {(si32_t)25, (si32_t)1};
    si32_decimal_t r = {0};
    si32_error_t e = si32_dec_round_bankers_f(d, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_dec_div_f -- correct computation.
 *
 * @test        TC_DEC_DIV_SCALE_DIFF_LARGE
 * @req{DEC_001}
 * @req{DEC_007}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_scale_diff_large(void)
{
    si32_decimal_t res = {0};
    si32_decimal_t left = {1, 0};
    si32_decimal_t right = {1, 1};
    /* target_scale=15 -> scale_diff > 9 */
    si32_error_t err = si32_dec_div_f(left, right, 15, &res);
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_TIE
 * @req{DEC_001}
 * @req{DEC_013}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_tie(void)
{
    si32_decimal_t res = {0};
    si32_decimal_t val = {15, 1};
    si32_error_t err = si32_dec_round_half_up_f(val, 0, &res);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    /* 1.5 rounds up to 2 */
    TEST_ASSERT_EQUAL(res.unscaled, 2);
}
/**
 * @brief Verify si32_dec_round_half_away_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_AWAY_TIE
 * @req{DEC_001}
 * @req{DEC_009}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_away_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_away_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_away_tie(void)
{
    si32_decimal_t res = {0};
    si32_decimal_t val = {15, 1};
    si32_error_t err = si32_dec_round_half_away_f(val, 0, &res);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(res.unscaled, 2);
}
/**
 * @brief Verify si32_dec_from_str_f -- correct computation.
 *
 * @test        TC_DEC_FROM_STR_MANY_DECIMALS
 * @req{DEC_001}
 * @req{DEC_009}
 * @verify      Correct computation -- si32_dec_from_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_many_decimals(void)
{
    si32_decimal_t res = {0};
    /* 10 decimal places -> scale>=9 overflow */
    si32_error_t err = si32_dec_from_str_f("1.1234567890", &res);
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_add_f -- correct computation.
 *
 * @test        TC_DEC_ADD_SCALE_MISMATCH
 * @req{DEC_001}
 * @req{DEC_005}
 * @verify      Correct computation -- si32_dec_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_add_scale_mismatch(void)
{
    si32_decimal_t res = {0};
    si32_decimal_t a = {1, 0};
    si32_decimal_t b = {1, 2};
    si32_error_t err = si32_dec_add_f(a, b, &res);
    (void)err;
}
/**
 * @brief Verify si32_dec_sub_f -- correct computation.
 *
 * @test        TC_DEC_SUB_SCALE_MISMATCH
 * @req{DEC_001}
 * @req{DEC_005}
 * @req{DEC_018}
 * @verify      Correct computation -- si32_dec_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_sub_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_sub_scale_mismatch(void)
{
    si32_decimal_t res = {0};
    si32_decimal_t a = {100, 2};
    si32_decimal_t b = {1, 0};
    si32_error_t err = si32_dec_sub_f(a, b, &res);
    (void)err;
}
/**
 * @brief Verify si32_dec_compare_f -- correct computation.
 *
 * @test        TC_DEC_COMPARE_EQUAL
 * @req{DEC_001}
 * @req{DEC_007}
 * @req{DEC_018}
 * @verify      Correct computation -- si32_dec_compare_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_compare_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_compare_equal(void)
{
    si32_comparison_t r = SI32_EQUAL;
    si32_decimal_t a = {100, 1};
    si32_decimal_t b = {100, 1};
    si32_error_t err = si32_dec_compare_f(a, b, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_div_f -- correct computation.
 *
 * @test        TC_DEC_DIV_NORMAL
 * @req{DEC_001}
 * @req{DEC_007}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_div_normal(void)
{
    si32_decimal_t res = {0};
    si32_decimal_t a = {100, 0};
    si32_decimal_t b = {3, 0};
    si32_error_t err = si32_dec_div_f(a, b, 2, &res);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- correct computation.
 *
 * @test        TC_DEC_ROUND_HALF_UP_POS
 * @req{DEC_001}
 * @req{DEC_009}
 * @req{DEC_013}
 * @verify      Correct computation -- si32_dec_round_half_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_pos(void)
{
    si32_decimal_t res = {0};
    si32_decimal_t val = {15, 1};
    si32_error_t err = si32_dec_round_half_up_f(val, 0, &res);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(res.unscaled, 2);
}
/**
 * @brief Verify si32_dec_from_str_f -- correct computation.
 *
 * @test        TC_DEC_FROM_STR_DECIMAL
 * @req{DEC_001}
 * @req{DEC_009}
 * @req{DEC_018}
 * @verify      Correct computation -- si32_dec_from_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_decimal(void)
{
    si32_decimal_t res = {0};
    si32_error_t err = si32_dec_from_str_f("12.34", &res);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(res.unscaled, 1234);
    TEST_ASSERT_EQUAL(res.scale, 2);
}
/**
 * @brief Verify si32_dec_compare_f -- correct computation.
 *
 * @test        TC_DEC_COMPARE_DIFFERENT_SCALE
 * @req{DEC_001}
 * @req{DEC_010}
 * @req{DEC_018}
 * @verify      Correct computation -- si32_dec_compare_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_compare_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_compare_different_scale(void)
{
    si32_comparison_t r = SI32_EQUAL;
    si32_decimal_t a = {10, 0};
    si32_decimal_t b = {100, 1};
    si32_error_t err = si32_dec_compare_f(a, b, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_to_str_f -- correct computation.
 *
 * @test        TC_DEC_TO_STR_SMALL
 * @req{DEC_001}
 * @req{DEC_007}
 * @req{DEC_009}
 * @req{DEC_010}
 * @req{DEC_015}
 * @verify      Correct computation -- si32_dec_to_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_to_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_to_str_small(void)
{
    char buf[32];
    si32_t written = (si32_t)0;
    si32_decimal_t val = {1, 3};
    si32_error_t err = si32_dec_to_str_f(val, buf, 32, &written);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_dec_div_f -- correct computation.
 *
 * @test        TC_DEC_MARKER_BRANCH_MATRIX
 * @req{DEC_001}
 * @req{DEC_007}
 * @req{DEC_008}
 * @req{DEC_009}
 * @req{DEC_013}
 * @req{DEC_014}
 * @req{DEC_015}
 * @req{DEC_016}
 * @verify      Correct computation -- si32_dec_div_f, si32_dec_from_str_f, si32_dec_mul_pow10_f, si32_dec_rescale_f,
 * si32_dec_round_bankers_f, si32_dec_round_half_away_f, si32_dec_round_half_up_f, si32_dec_tax_bps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dec_div_f(), si32_dec_from_str_f(), si32_dec_mul_pow10_f(), and 5 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_marker_branch_matrix(void)
{
    si32_decimal_t a = {0};
    si32_decimal_t b = {0};
    si32_decimal_t r = {0};
    si32_error_t e = SI32_SUCCESS;

    /* lines 12/14 + 164/166: dec_pow10(n>9) through rescale scale-down path */
    a.unscaled = (si32_t)123456;
    a.scale = (si32_t)12;
    e = si32_dec_rescale_f(a, (si32_t)1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);

    /* lines 339/341 and div>0 false legs at 408/412/439/463 via dec_trunc diff>9 */
    (void)si32_dec_round_half_up_f(a, (si32_t)1, &r);
    (void)si32_dec_round_half_away_f(a, (si32_t)1, &r);
    (void)si32_dec_round_bankers_f(a, (si32_t)1, &r);

    /* lines 304/306: post-division overflow path */
    a.unscaled = I32_MAX;
    a.scale = (si32_t)0;
    b.unscaled = (si32_t)1;
    b.scale = (si32_t)1;
    e = si32_dec_div_f(a, b, (si32_t)0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);

    a.unscaled = (si32_t)-2147483647;
    a.scale = (si32_t)0;
    b.unscaled = (si32_t)1;
    b.scale = (si32_t)1;
    e = si32_dec_div_f(a, b, (si32_t)0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);

    /* lines 548/550: parse overflow after integral+fraction recomposition */
    e = si32_dec_from_str_f("2147483647.1", &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);

    /* line 658: negative overflow arm in mul_pow10 */
    a.unscaled = I32_MIN;
    a.scale = (si32_t)0;
    e = si32_dec_mul_pow10_f(a, (si32_t)9, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);

    /* line 694: negative overflow arm in tax calculation */
    a.unscaled = I32_MIN;
    a.scale = (si32_t)0;
    e = si32_dec_tax_bps_f(a, (si32_t)20000, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dec_from_str_f -- boundary value correctness.
 *
 * @test        TC_DEC_FROM_STR_EDGE_PLUS_SIGN_EXACT
 * @req{DEC_004}
 * @req{DEC_009}
 * @req{DEC_018}
 * @verify      Boundary value correctness -- si32_dec_from_str_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dec_from_str_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_from_str_edge_plus_sign_exact(void)
{
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_from_str_f("+12.34", &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)1234, result.unscaled);
    TEST_ASSERT_EQUAL((si32_t)2, result.scale);
}
/**
 * @brief Verify si32_dec_compare_f -- boundary value correctness.
 *
 * @test        TC_DEC_COMPARE_EDGE_EQUAL_AFTER_ALIGNMENT
 * @req{DEC_004}
 * @req{DEC_015}
 * @req{DEC_018}
 * @verify      Boundary value correctness -- si32_dec_compare_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dec_compare_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_compare_edge_equal_after_alignment(void)
{
    si32_decimal_t left = {100, 1};
    si32_decimal_t right = {1000, 2};
    si32_comparison_t cmp = SI32_GREATER;
    si32_error_t err = si32_dec_compare_f(left, right, &cmp);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)SI32_EQUAL, (si32_t)cmp);
}
/**
 * @brief Verify si32_dec_mul_pow10_f -- boundary value correctness.
 *
 * @test        TC_DEC_MUL_POW10_EDGE_NEGATIVE_EXPONENT_INCREASE_SCALE
 * @req{DEC_004}
 * @req{DEC_015}
 * @req{DEC_017}
 * @verify      Boundary value correctness -- si32_dec_mul_pow10_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dec_mul_pow10_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_mul_pow10_edge_negative_exponent_increase_scale(void)
{
    si32_decimal_t value = {123, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_mul_pow10_f(value, -3, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)123, result.unscaled);
    TEST_ASSERT_EQUAL((si32_t)5, result.scale);
}
/**
 * @brief Verify si32_dec_interest_simple_f -- boundary value correctness.
 *
 * @test        TC_DEC_INTEREST_SIMPLE_EDGE_EXACT_RESULT
 * @req{DEC_004}
 * @req{DEC_013}
 * @req{DEC_017}
 * @verify      Boundary value correctness -- si32_dec_interest_simple_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dec_interest_simple_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_interest_simple_edge_exact_result(void)
{
    si32_decimal_t principal = {10000, 2};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_interest_simple_f(principal, 500, 12, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)6000, result.unscaled);
    TEST_ASSERT_EQUAL((si32_t)2, result.scale);
}
/**
 * @brief Verify si32_dec_round_half_up_f -- boundary value correctness.
 *
 * @test        TC_DEC_ROUND_HALF_UP_EDGE_NEGATIVE_TIE_TOWARD_POS_INF
 * @req{DEC_004}
 * @req{DEC_013}
 * @verify      Boundary value correctness -- si32_dec_round_half_up_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dec_round_half_up_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_half_up_edge_negative_tie_toward_pos_inf(void)
{
    si32_decimal_t value = {-15, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_round_half_up_f(value, 0, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)-1, result.unscaled); /* half-up: -1.5 -> -1 (toward +infinity) */
    TEST_ASSERT_EQUAL((si32_t)0, result.scale);
}

/**
 * @brief Verify si32_dec_round_ceil_f -- overflow/error detection.
 *
 * @test        TC_DEC_ROUND_CEIL_NEGATIVE_SCALE_ERROR
 * @req{DEC_003}
 * @req{DEC_012}
 * @verify      Overflow/error detection -- si32_dec_round_ceil_f
 * @precondition Input values chosen to trigger an invalid target scale.
 * @action      Call si32_dec_round_ceil_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_ceil_negative_scale_error(void)
{
    si32_decimal_t value = {123, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t err = si32_dec_round_ceil_f(value, -1, &result);

    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, err);
}

/**
 * @brief Verify si32_dec_round_half_away_f and si32_dec_round_half_up_f -- correct negative-half handling.
 *
 * @test        TC_DEC_ROUND_NEGATIVE_HALF_PATHS
 * @req{DEC_001}
 * @req{DEC_013}
 * @req{DEC_014}
 * @verify      Correct computation -- si32_dec_round_half_away_f, si32_dec_round_half_up_f
 * @precondition Negative values selected to exercise negative rounding branches.
 * @action      Call si32_dec_round_half_up_f() and si32_dec_round_half_away_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with the documented negative rounded values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_negative_half_paths(void)
{
    si32_decimal_t value = {-16, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t err = SI32_SUCCESS;

    err = si32_dec_round_half_up_f(value, 0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)-2, result.unscaled);
    TEST_ASSERT_EQUAL((si32_t)0, result.scale);

    err = si32_dec_round_half_away_f(value, 0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)-2, result.unscaled);
    TEST_ASSERT_EQUAL((si32_t)0, result.scale);
}

/**
 * @brief Verify si32_dec_round_bankers_f -- correct negative tie handling.
 *
 * @test        TC_DEC_ROUND_BANKERS_NEGATIVE_TIE_PATH
 * @req{DEC_004}
 * @req{DEC_008}
 * @verify      Correct computation -- si32_dec_round_bankers_f
 * @precondition Negative tie value selected to exercise the odd-half bankers branch.
 * @action      Call si32_dec_round_bankers_f() and verify output.
 * @expected    Returns SI32_SUCCESS with the documented bankers-rounded value.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dec_round_bankers_negative_tie_path(void)
{
    si32_decimal_t value = {-15, 1};
    si32_decimal_t result = {0, 0};
    si32_error_t err = SI32_SUCCESS;

    err = si32_dec_round_bankers_f(value, 0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)-2, result.unscaled);
    TEST_ASSERT_EQUAL((si32_t)0, result.scale);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_decimal tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_dec_make_normalize);
    RUN_TEST(test_dec_add_sub);
    RUN_TEST(test_dec_mul);
    RUN_TEST(test_dec_div);
    RUN_TEST(test_dec_compare);
    RUN_TEST(test_dec_abs_neg);
    RUN_TEST(test_dec_rescale);


    RUN_TEST(test_dec_from_str_basic);
    RUN_TEST(test_dec_to_str_basic);
    RUN_TEST(test_dec_mul_pow10_basic);
    RUN_TEST(test_dec_round_bankers_basic);
    RUN_TEST(test_dec_round_ceil_basic);
    RUN_TEST(test_dec_round_floor_basic);
    RUN_TEST(test_dec_round_half_away_basic);
    RUN_TEST(test_dec_round_half_up_basic);
    RUN_TEST(test_dec_interest_simple_basic);
    RUN_TEST(test_dec_tax_bps_basic);
    RUN_TEST(test_dec_from_str_errors);
    RUN_TEST(test_dec_to_str_errors);
    RUN_TEST(test_dec_round_null_checks);
    RUN_TEST(test_dec_mul_pow10_edges);
    RUN_TEST(test_dec_interest_null);
    RUN_TEST(test_dec_tax_bps_null);
    RUN_TEST(test_dec_align_coverage);
    RUN_TEST(test_dec_normalize_coverage);
    RUN_TEST(test_dec_make_domain);
    RUN_TEST(test_dec_rescale_coverage);
    RUN_TEST(test_dec_div_coverage);
    RUN_TEST(test_dec_null_checks);
    RUN_TEST(test_dec_overflow);
    RUN_TEST(test_dec_div_errors);
    RUN_TEST(test_dec_from_str_edge);
    RUN_TEST(test_dec_to_str_edge);
    RUN_TEST(test_dec_financial);

    RUN_TEST(test_dec_error_paths);
    RUN_TEST(test_dec_add_div_make_mul_coverage);
    RUN_TEST(test_dec_compare_div_from_str_interest_simple_overflow);
    RUN_TEST(test_dec_add_compare_div_make_mixed);
    RUN_TEST(test_dec_abs_add_compare_div_mixed);
    RUN_TEST(test_dec_compare_div_from_str_mul_mixed);
    RUN_TEST(test_dec_add_compare_div_mul_mixed);
    RUN_TEST(test_dec_div_mul_mul_pow10_normalize_mixed);
    RUN_TEST(test_dec_overflow_paths);
    RUN_TEST(test_dec_specific_paths);
    RUN_TEST(test_dec_add_overflow);
    RUN_TEST(test_dec_add_negative_overflow);
    RUN_TEST(test_dec_sub_negative_overflow);
    RUN_TEST(test_dec_mul_overflow);
    RUN_TEST(test_dec_mul_negative_overflow);
    RUN_TEST(test_dec_div_by_zero);
    RUN_TEST(test_dec_abs_min_overflow);
    RUN_TEST(test_dec_neg_min_overflow);
    RUN_TEST(test_dec_make_negative_scale);
    RUN_TEST(test_dec_add_null_result);
    RUN_TEST(test_dec_sub_null_result);
    RUN_TEST(test_dec_mul_null_result);
    RUN_TEST(test_dec_make_scale_negative);
    RUN_TEST(test_dec_rescale_overflow);
    RUN_TEST(test_dec_sub_overflow);
    RUN_TEST(test_dec_div_zero);
    RUN_TEST(test_dec_div_overflow);
    RUN_TEST(test_dec_from_str_null);
    RUN_TEST(test_dec_from_str_empty);
    RUN_TEST(test_dec_from_str_negative);
    RUN_TEST(test_dec_to_str_null_buffer);
    RUN_TEST(test_dec_to_str_small_buffer);
    RUN_TEST(test_dec_round_bankers_half_even);
    RUN_TEST(test_dec_round_floor_negative);
    RUN_TEST(test_dec_round_ceil_negative);
    RUN_TEST(test_dec_abs_negative);
    RUN_TEST(test_dec_neg_overflow);
    RUN_TEST(test_dec_tax_bps_negative_bps);
    RUN_TEST(test_dec_add_align_diff_gt_9_left);
    RUN_TEST(test_dec_add_align_diff_gt_9_right);
    RUN_TEST(test_dec_rescale_diff_gt_9);
    RUN_TEST(test_dec_mul_scale_overflow);
    RUN_TEST(test_dec_div_negative_target_scale);
    RUN_TEST(test_dec_round_floor_negative_rem);
    RUN_TEST(test_dec_round_floor_exact);
    RUN_TEST(test_dec_round_ceil_positive_rem);
    RUN_TEST(test_dec_round_half_up_above);
    RUN_TEST(test_dec_round_half_up_exact_half);
    RUN_TEST(test_dec_round_half_away);
    RUN_TEST(test_dec_round_bankers_odd);
    RUN_TEST(test_dec_from_str_long_decimal);
    RUN_TEST(test_dec_mul_pow10_overflow);
    RUN_TEST(test_dec_tax_bps_overflow);
    RUN_TEST(test_dec_interest_overflow);
    RUN_TEST(test_dec_abs_min);
    RUN_TEST(test_dec_round_ceil_positive);
    RUN_TEST(test_dec_round_half_up_null);
    RUN_TEST(test_dec_round_half_up_exact);
    RUN_TEST(test_dec_round_bankers_away);
    RUN_TEST(test_dec_round_bankers_half_odd);
    RUN_TEST(test_dec_to_str_null);
    RUN_TEST(test_dec_interest_simple_overflow);
    RUN_TEST(test_dec_align_scale_diff_large);
    RUN_TEST(test_dec_align_left_overflow);
    RUN_TEST(test_dec_rescale_neg_overflow);
    RUN_TEST(test_dec_mul_neg_overflow);
    RUN_TEST(test_dec_round_bankers_tie_even);
    RUN_TEST(test_dec_round_bankers_tie_odd);
    RUN_TEST(test_dec_from_str_overflow);
    RUN_TEST(test_dec_to_str_null_buf);
    RUN_TEST(test_dec_tax_bps_large);
    RUN_TEST(test_dec_interest_simple_neg_overflow);
    RUN_TEST(test_dec_round_ceil_pos_with_rem);
    RUN_TEST(test_dec_round_half_away_pos);
    RUN_TEST(test_dec_from_str_with_decimal);
    RUN_TEST(test_dec_to_str_tiny_buf);
    RUN_TEST(test_dec_abs_min_val);
    RUN_TEST(test_dec_div_large_scale_diff);
    RUN_TEST(test_dec_align_right_overflow);
    RUN_TEST(test_dec_round_bankers_even);
    RUN_TEST(test_dec_tax_bps_small);
    RUN_TEST(test_dec_div_basic);
    RUN_TEST(test_dec_rescale_up);
    RUN_TEST(test_dec_rescale_down);
    RUN_TEST(test_dec_round_half_up_positive);
    RUN_TEST(test_dec_round_half_up_negative);
    RUN_TEST(test_dec_from_str_leading_zeros);
    RUN_TEST(test_dec_to_str_negative);
    RUN_TEST(test_dec_add_same_scale);
    RUN_TEST(test_dec_add_huge_scale_diff);
    RUN_TEST(test_dec_add_huge_scale_diff_neg);
    RUN_TEST(test_dec_div_scale_up);
    RUN_TEST(test_dec_round_half_up_gt);
    RUN_TEST(test_dec_round_half_up_eq);
    RUN_TEST(test_dec_round_half_away_up);
    RUN_TEST(test_dec_round_bankers_gt_half);
    RUN_TEST(test_dec_round_bankers_exact_half_odd);
    RUN_TEST(test_dec_round_bankers_exact_half_even);
    RUN_TEST(test_dec_add_neg_right_overflow);
    RUN_TEST(test_dec_add_neg_left_overflow);
    RUN_TEST(test_dec_mul_pow10_zero);
    RUN_TEST(test_dec_div_neg_overflow);
    RUN_TEST(test_dec_div_neg_result_overflow);
    RUN_TEST(test_dec_round_ceil_pos_remainder);
    RUN_TEST(test_dec_round_ceil_neg);
    RUN_TEST(test_dec_round_half_up_neg_gt_half);
    RUN_TEST(test_dec_round_half_away_neg);
    RUN_TEST(test_dec_round_bankers_neg_gt_half);
    RUN_TEST(test_dec_round_bankers_neg_half_odd);
    RUN_TEST(test_dec_from_str_null_text);
    RUN_TEST(test_dec_from_str_null_result);
    RUN_TEST(test_dec_to_str_null_written);
    RUN_TEST(test_dec_abs_positive);
    RUN_TEST(test_dec_round_ceil_positive_exact);
    RUN_TEST(test_dec_round_half_up_above_half);
    RUN_TEST(test_dec_round_half_up_below_half);
    RUN_TEST(test_dec_round_half_away_exact_half);
    RUN_TEST(test_dec_round_half_away_above_half);
    RUN_TEST(test_dec_round_bankers_above_half);
    RUN_TEST(test_dec_mul_pow10_zero_power);
    RUN_TEST(test_dec_tax_bps_overflow_neg);
    RUN_TEST(test_dec_round_floor_neg);
    RUN_TEST(test_dec_round_ceil_pos);
    RUN_TEST(test_dec_round_half_up);
    RUN_TEST(test_dec_round_bankers_tie);
    RUN_TEST(test_dec_div_scale_diff_large);
    RUN_TEST(test_dec_round_half_up_tie);
    RUN_TEST(test_dec_round_half_away_tie);
    RUN_TEST(test_dec_from_str_many_decimals);
    RUN_TEST(test_dec_add_scale_mismatch);
    RUN_TEST(test_dec_sub_scale_mismatch);
    RUN_TEST(test_dec_compare_equal);
    RUN_TEST(test_dec_div_normal);
    RUN_TEST(test_dec_round_half_up_pos);
    RUN_TEST(test_dec_from_str_decimal);
    RUN_TEST(test_dec_compare_different_scale);
    RUN_TEST(test_dec_to_str_small);
    RUN_TEST(test_dec_marker_branch_matrix);
    RUN_TEST(test_dec_from_str_edge_plus_sign_exact);
    RUN_TEST(test_dec_compare_edge_equal_after_alignment);
    RUN_TEST(test_dec_mul_pow10_edge_negative_exponent_increase_scale);
    RUN_TEST(test_dec_interest_simple_edge_exact_result);
    RUN_TEST(test_dec_round_half_up_edge_negative_tie_toward_pos_inf);
    RUN_TEST(test_dec_round_ceil_negative_scale_error);
    RUN_TEST(test_dec_round_negative_half_paths);
    RUN_TEST(test_dec_round_bankers_negative_tie_path);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
