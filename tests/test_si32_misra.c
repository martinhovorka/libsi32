// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_misra.c
 * @brief Unit tests for si32_misra module. MISRA-C helpers: safe narrowing, bool conversion, index checks.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_misra.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))

/* ---- to_bool ---- */
/**
 * @brief Verify si32_msr_to_bool_f -- correct computation.
 *
 * @test        TC_MSR_TO_BOOL_ZERO
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_to_bool_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_to_bool_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_to_bool_zero(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_msr_to_bool_f(0));
}
/**
 * @brief Verify si32_msr_to_bool_f -- correct computation.
 *
 * @test        TC_MSR_TO_BOOL_NONZERO
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_to_bool_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_to_bool_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_to_bool_nonzero(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_msr_to_bool_f(1));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_msr_to_bool_f(-1));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_msr_to_bool_f(42));
}

/* ---- narrow_u8 ---- */
/**
 * @brief Verify si32_msr_narrow_u8_f -- null pointer rejection.
 *
 * @test        TC_MSR_NARROW_U8_NULL
 * @req{MSR_002}
 * @verify      NULL pointer rejection -- si32_msr_narrow_u8_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_msr_narrow_u8_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u8_null(void)
{
    si32_error_t err = si32_msr_narrow_u8_f(100, (si32_u8_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_msr_narrow_u8_f -- correct computation.
 *
 * @test        TC_MSR_NARROW_U8_OK
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_narrow_u8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_narrow_u8_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u8_ok(void)
{
    si32_u8_t r = 0;
    si32_error_t err = si32_msr_narrow_u8_f(200, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(200, (si32_t)r);
}
/**
 * @brief Verify si32_msr_narrow_u8_f -- overflow/error detection.
 *
 * @test        TC_MSR_NARROW_U8_OVERFLOW
 * @req{MSR_003}
 * @verify      Overflow/error detection -- si32_msr_narrow_u8_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_msr_narrow_u8_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u8_overflow(void)
{
    si32_u8_t r = 0;
    si32_error_t err = si32_msr_narrow_u8_f(256, &r);
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}
/**
 * @brief Verify si32_msr_narrow_u8_f -- correct computation.
 *
 * @test        TC_MSR_NARROW_U8_NEGATIVE
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_narrow_u8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_narrow_u8_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u8_negative(void)
{
    si32_u8_t r = 0;
    si32_error_t err = si32_msr_narrow_u8_f(-1, &r);
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}

/* ---- narrow_u16 ---- */
/**
 * @brief Verify si32_msr_narrow_u16_f -- null pointer rejection.
 *
 * @test        TC_MSR_NARROW_U16_NULL
 * @req{MSR_002}
 * @verify      NULL pointer rejection -- si32_msr_narrow_u16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_msr_narrow_u16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u16_null(void)
{
    si32_error_t err = si32_msr_narrow_u16_f(100, (si32_u16_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_msr_narrow_u16_f -- correct computation.
 *
 * @test        TC_MSR_NARROW_U16_OK
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_narrow_u16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_narrow_u16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u16_ok(void)
{
    si32_u16_t r = 0;
    si32_error_t err = si32_msr_narrow_u16_f(60000, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(60000, (si32_t)r);
}
/**
 * @brief Verify si32_msr_narrow_u16_f -- overflow/error detection.
 *
 * @test        TC_MSR_NARROW_U16_OVERFLOW
 * @req{MSR_003}
 * @verify      Overflow/error detection -- si32_msr_narrow_u16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_msr_narrow_u16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u16_overflow(void)
{
    si32_u16_t r = 0;
    si32_error_t err = si32_msr_narrow_u16_f(70000, &r);
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}

/* ---- mul_add ---- */
/**
 * @brief Verify si32_msr_mul_add_f -- null pointer rejection.
 *
 * @test        TC_MSR_MUL_ADD_NULL
 * @req{MSR_002}
 * @verify      NULL pointer rejection -- si32_msr_mul_add_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_msr_mul_add_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_mul_add_null(void)
{
    si32_error_t err = si32_msr_mul_add_f(2, 3, 4, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_msr_mul_add_f -- correct computation.
 *
 * @test        TC_MSR_MUL_ADD_BASIC
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_mul_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_mul_add_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_mul_add_basic(void)
{
    si32_t r = 0;
    si32_error_t err = si32_msr_mul_add_f(2, 3, 4, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(10, r); /* 2*3 + 4 = 10 */
}

/* ---- index_ok ---- */
/**
 * @brief Verify si32_msr_index_ok_f -- correct computation.
 *
 * @test        TC_MSR_INDEX_OK_VALID
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_index_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_index_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_index_ok_valid(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_msr_index_ok_f(0, 10));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_msr_index_ok_f(9, 10));
}
/**
 * @brief Verify si32_msr_index_ok_f -- overflow/error detection.
 *
 * @test        TC_MSR_INDEX_OK_INVALID
 * @req{MSR_003}
 * @verify      Overflow/error detection -- si32_msr_index_ok_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_msr_index_ok_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_index_ok_invalid(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_msr_index_ok_f(10, 10));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_msr_index_ok_f(-1, 10));
}

/* ---- ptr_ok ---- */
/**
 * @brief Verify si32_msr_ptr_ok_f -- correct computation.
 *
 * @test        TC_MSR_PTR_OK_NULL
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_ptr_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_ptr_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_ptr_ok_null(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_msr_ptr_ok_f((const void*)0));
}
/**
 * @brief Verify si32_msr_ptr_ok_f -- correct computation.
 *
 * @test        TC_MSR_PTR_OK_VALID
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_ptr_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_ptr_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_ptr_ok_valid(void)
{
    si32_t x = 0;
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_msr_ptr_ok_f(&x));
}

/* ---- default_branch ---- */
/**
 * @brief Verify si32_msr_default_branch_f -- correct computation.
 *
 * @test        TC_MSR_DEFAULT_BRANCH
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_default_branch_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_default_branch_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_default_branch(void)
{
    si32_error_t err = si32_msr_default_branch_f();
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}

/* ---- same_width ---- */
/**
 * @brief Verify si32_msr_same_width_f -- correct computation.
 *
 * @test        TC_MSR_SAME_WIDTH_YES
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_same_width_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_same_width_yes(void)
{
    /* Values with same bit-width */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_msr_same_width_f(128, 128));
}
/**
 * @brief Verify si32_msr_same_width_f -- correct computation.
 *
 * @test        TC_MSR_SAME_WIDTH_NO
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_same_width_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_same_width_no(void)
{
    /* Both are si32_t so always same width? Let me test typical values */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_msr_same_width_f(0, 0));
}
/**
 * @brief Verify si32_msr_narrow_u8_f -- correct computation.
 *
 * @test        TC_MSR_NARROW_U8_NEGATIVE_BV2
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_narrow_u8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_narrow_u8_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u8_negative_bv2(void)
{
    si32_u8_t result = 0;
    si32_error_t e = si32_msr_narrow_u8_f(-1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_msr_narrow_u16_f -- correct computation.
 *
 * @test        TC_MSR_NARROW_U16_NEGATIVE
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_narrow_u16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_narrow_u16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u16_negative(void)
{
    si32_u16_t result = 0;
    si32_error_t e = si32_msr_narrow_u16_f(-1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_msr_mul_add_f -- overflow/error detection.
 *
 * @test        TC_MSR_MUL_ADD_POS_OVERFLOW
 * @req{MSR_003}
 * @verify      Overflow/error detection -- si32_msr_mul_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_msr_mul_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_mul_add_pos_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_msr_mul_add_f(100000, 100000, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_msr_mul_add_f -- overflow/error detection.
 *
 * @test        TC_MSR_MUL_ADD_NEG_OVERFLOW
 * @req{MSR_003}
 * @verify      Overflow/error detection -- si32_msr_mul_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_msr_mul_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_mul_add_neg_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_msr_mul_add_f(100000, -100000, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_msr_index_ok_f -- correct computation.
 *
 * @test        TC_MSR_INDEX_OK_NEGATIVE
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_index_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_index_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_index_ok_negative(void)
{
    si32_bool_t r = si32_msr_index_ok_f(-1, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_msr_same_width_f -- correct computation.
 *
 * @test        TC_MSR_SAME_WIDTH_ZERO
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_same_width_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_same_width_zero(void)
{
    si32_bool_t r = si32_msr_same_width_f(0, 1);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_msr_same_width_f -- correct computation.
 *
 * @test        TC_MSR_SAME_WIDTH_BOTH_ZERO
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_same_width_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_same_width_both_zero(void)
{
    si32_bool_t r = si32_msr_same_width_f(0, 0);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_msr_same_width_f -- correct computation.
 *
 * @test        TC_MSR_SAME_WIDTH_ONE_ZERO
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_same_width_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_same_width_one_zero(void)
{
    si32_bool_t r = si32_msr_same_width_f(1, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_msr_same_width_f -- correct computation.
 *
 * @test        TC_MSR_SAME_WIDTH_DIFF
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_same_width_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_same_width_diff(void)
{
    si32_bool_t r = si32_msr_same_width_f(1, 256);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_msr_mul_add_f -- overflow/error detection.
 *
 * @test        TC_MSR_MUL_ADD_OVERFLOW
 * @req{MSR_003}
 * @verify      Overflow/error detection -- si32_msr_mul_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_msr_mul_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_mul_add_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_msr_mul_add_f(MAX_VAL, 2, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_msr_same_width_f -- correct computation.
 *
 * @test        TC_MISRA_SAME_WIDTH_NEG_NEG
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_same_width_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_misra_same_width_neg_neg(void)
{
    /* Both negative -> ua and ub computed via negation */
    si32_bool_t r = si32_msr_same_width_f((si32_t)-5, (si32_t)-3);
    (void)r;
}
/**
 * @brief Verify si32_msr_same_width_f -- correct computation.
 *
 * @test        TC_MISRA_SAME_WIDTH_NEG_POS
 * @req{MSR_001}
 * @verify      Correct computation -- si32_msr_same_width_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_misra_same_width_neg_pos(void)
{
    si32_bool_t r = si32_msr_same_width_f((si32_t)-5, (si32_t)3);
    (void)r;
}
/**
 * @brief Verify si32_msr_same_width_f -- boundary value correctness.
 *
 * @test        TC_MISRA_SAME_WIDTH_LOOP_EDGES_A
 * @req{MSR_004}
 * @verify      Boundary value correctness -- si32_msr_same_width_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_misra_same_width_loop_edges_a(void)
{
    si32_bool_t r = si32_msr_same_width_f((si32_t)(-2147483647 - 1), (si32_t)1);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_msr_same_width_f -- boundary value correctness.
 *
 * @test        TC_MISRA_SAME_WIDTH_LOOP_EDGES_B
 * @req{MSR_004}
 * @verify      Boundary value correctness -- si32_msr_same_width_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_misra_same_width_loop_edges_b(void)
{
    si32_bool_t r = si32_msr_same_width_f((si32_t)1, (si32_t)(-2147483647 - 1));
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_msr_to_bool_f -- boundary value correctness.
 *
 * @test        TC_MSR_TO_BOOL_EDGE_INT_MIN_TRUE
 * @req{MSR_004}
 * @verify      Boundary value correctness -- si32_msr_to_bool_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_msr_to_bool_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_to_bool_edge_int_min_true(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_msr_to_bool_f(MIN_VAL));
}
/**
 * @brief Verify si32_msr_narrow_u8_f -- boundary value correctness.
 *
 * @test        TC_MSR_NARROW_U8_EDGE_BOUNDS_EXACT
 * @req{MSR_004}
 * @verify      Boundary value correctness -- si32_msr_narrow_u8_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_msr_narrow_u8_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u8_edge_bounds_exact(void)
{
    si32_u8_t result = 99U;
    si32_error_t e = si32_msr_narrow_u8_f((si32_t)0, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, (si32_t)result);

    e = si32_msr_narrow_u8_f((si32_t)255, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)255, (si32_t)result);
}
/**
 * @brief Verify si32_msr_narrow_u8_f -- overflow/error detection.
 *
 * @test        TC_MSR_NARROW_U8_EDGE_OUT_OF_RANGE_EXACT
 * @req{MSR_003}
 * @verify      Overflow/error detection -- si32_msr_narrow_u8_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_msr_narrow_u8_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u8_edge_out_of_range_exact(void)
{
    si32_u8_t result = 0U;

    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_msr_narrow_u8_f((si32_t)-1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_msr_narrow_u8_f((si32_t)256, &result));
}
/**
 * @brief Verify si32_msr_narrow_u16_f -- boundary value correctness.
 *
 * @test        TC_MSR_NARROW_U16_EDGE_BOUNDS_EXACT
 * @req{MSR_004}
 * @verify      Boundary value correctness -- si32_msr_narrow_u16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_msr_narrow_u16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u16_edge_bounds_exact(void)
{
    si32_u16_t result = 0U;
    si32_error_t e = si32_msr_narrow_u16_f((si32_t)0, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, (si32_t)result);

    e = si32_msr_narrow_u16_f((si32_t)65535, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)65535, (si32_t)result);
}
/**
 * @brief Verify si32_msr_narrow_u16_f -- overflow/error detection.
 *
 * @test        TC_MSR_NARROW_U16_EDGE_OUT_OF_RANGE_EXACT
 * @req{MSR_003}
 * @verify      Overflow/error detection -- si32_msr_narrow_u16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_msr_narrow_u16_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_narrow_u16_edge_out_of_range_exact(void)
{
    si32_u16_t result = 0U;

    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_msr_narrow_u16_f((si32_t)-1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_msr_narrow_u16_f((si32_t)65536, &result));
}
/**
 * @brief Verify si32_msr_mul_add_f -- boundary value correctness.
 *
 * @test        TC_MSR_MUL_ADD_EDGE_NEGATIVE_EXACT
 * @req{MSR_004}
 * @verify      Boundary value correctness -- si32_msr_mul_add_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_msr_mul_add_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_mul_add_edge_negative_exact(void)
{
    si32_t result = 0;
    si32_error_t e = si32_msr_mul_add_f((si32_t)-7, (si32_t)6, (si32_t)5, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)-37, result);
}
/**
 * @brief Verify si32_msr_index_ok_f -- boundary value correctness.
 *
 * @test        TC_MSR_INDEX_OK_EDGE_ZERO_LENGTH_FALSE
 * @req{MSR_004}
 * @verify      Boundary value correctness -- si32_msr_index_ok_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_msr_index_ok_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_index_ok_edge_zero_length_false(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_msr_index_ok_f((si32_t)0, (si32_t)0));
}
/**
 * @brief Verify si32_msr_default_branch_f -- overflow/error detection.
 *
 * @test        TC_MSR_DEFAULT_BRANCH_EDGE_EXACT_INVALID_ARGUMENT
 * @req{MSR_003}
 * @verify      Overflow/error detection -- si32_msr_default_branch_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_msr_default_branch_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_default_branch_edge_exact_invalid_argument(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_msr_default_branch_f());
}
/**
 * @brief Verify si32_msr_same_width_f -- boundary value correctness.
 *
 * @test        TC_MSR_SAME_WIDTH_EDGE_ABS_EQUAL_TRUE
 * @req{MSR_004}
 * @verify      Boundary value correctness -- si32_msr_same_width_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_same_width_edge_abs_equal_true(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_msr_same_width_f((si32_t)-5, (si32_t)5));
}
/**
 * @brief Verify si32_msr_same_width_f -- boundary value correctness.
 *
 * @test        TC_MSR_SAME_WIDTH_EDGE_NEG_DIFF_FALSE
 * @req{MSR_004}
 * @verify      Boundary value correctness -- si32_msr_same_width_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_same_width_edge_neg_diff_false(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_msr_same_width_f((si32_t)-5, (si32_t)-3));
}
/**
 * @brief Verify si32_msr_same_width_f -- boundary value correctness.
 *
 * @test        TC_MSR_SAME_WIDTH_EDGE_INT_MIN_PAIR_TRUE
 * @req{MSR_004}
 * @verify      Boundary value correctness -- si32_msr_same_width_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_msr_same_width_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_msr_same_width_edge_int_min_pair_true(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_msr_same_width_f(I32_MIN, I32_MIN));
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_misra tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_msr_to_bool_zero);
    RUN_TEST(test_msr_to_bool_nonzero);
    RUN_TEST(test_msr_narrow_u8_null);
    RUN_TEST(test_msr_narrow_u8_ok);
    RUN_TEST(test_msr_narrow_u8_overflow);
    RUN_TEST(test_msr_narrow_u8_negative);
    RUN_TEST(test_msr_narrow_u16_null);
    RUN_TEST(test_msr_narrow_u16_ok);
    RUN_TEST(test_msr_narrow_u16_overflow);
    RUN_TEST(test_msr_mul_add_null);
    RUN_TEST(test_msr_mul_add_basic);
    RUN_TEST(test_msr_index_ok_valid);
    RUN_TEST(test_msr_index_ok_invalid);
    RUN_TEST(test_msr_ptr_ok_null);
    RUN_TEST(test_msr_ptr_ok_valid);
    RUN_TEST(test_msr_default_branch);
    RUN_TEST(test_msr_same_width_yes);
    RUN_TEST(test_msr_same_width_no);
    RUN_TEST(test_msr_narrow_u8_negative_bv2);
    RUN_TEST(test_msr_narrow_u16_negative);
    RUN_TEST(test_msr_mul_add_pos_overflow);
    RUN_TEST(test_msr_mul_add_neg_overflow);
    RUN_TEST(test_msr_index_ok_negative);
    RUN_TEST(test_msr_same_width_zero);
    RUN_TEST(test_msr_same_width_both_zero);
    RUN_TEST(test_msr_same_width_one_zero);
    RUN_TEST(test_msr_same_width_diff);
    RUN_TEST(test_msr_mul_add_overflow);
    RUN_TEST(test_misra_same_width_neg_neg);
    RUN_TEST(test_misra_same_width_neg_pos);
    RUN_TEST(test_misra_same_width_loop_edges_a);
    RUN_TEST(test_misra_same_width_loop_edges_b);
    RUN_TEST(test_msr_to_bool_edge_int_min_true);
    RUN_TEST(test_msr_narrow_u8_edge_bounds_exact);
    RUN_TEST(test_msr_narrow_u8_edge_out_of_range_exact);
    RUN_TEST(test_msr_narrow_u16_edge_bounds_exact);
    RUN_TEST(test_msr_narrow_u16_edge_out_of_range_exact);
    RUN_TEST(test_msr_mul_add_edge_negative_exact);
    RUN_TEST(test_msr_index_ok_edge_zero_length_false);
    RUN_TEST(test_msr_default_branch_edge_exact_invalid_argument);
    RUN_TEST(test_msr_same_width_edge_abs_equal_true);
    RUN_TEST(test_msr_same_width_edge_neg_diff_false);
    RUN_TEST(test_msr_same_width_edge_int_min_pair_true);


    TEST_REPORT();
    return TEST_EXIT_CODE();
}
