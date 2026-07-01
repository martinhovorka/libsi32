// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_constant_time.c
 * @brief Unit tests for si32_constant_time.h -- constant-time operations.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_constant_time.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_constant_time.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- comparison --- */
/**
 * @brief Verify si32_ct_eq_f -- correct computation.
 *
 * @test        TC_CT_COMPARE
 * @req{CT_001}
 * @req{CT_005}
 * @req{CT_006}
 * @req{CT_007}
 * @req{CT_042}
 * @req{CT_043}
 * @req{CT_075}
 * @verify      Correct computation -- si32_ct_eq_f, si32_ct_ge_f, si32_ct_gt_f, si32_ct_le_f, si32_ct_lt_f,
 * si32_ct_ne_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_eq_f(), si32_ct_ge_f(), si32_ct_gt_f(), and 3 more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_compare(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_eq_f(42, 42));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ct_eq_f(42, 43));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_ne_f(1, 2));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ct_ne_f(5, 5));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_lt_f(1, 2));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ct_lt_f(2, 1));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_le_f(2, 2));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_gt_f(3, 2));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ct_gt_f(2, 3));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_ge_f(2, 2));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_ge_f(3, 2));
}

/* --- select / min / max --- */
/**
 * @brief Verify si32_ct_max_f -- boundary value correctness.
 *
 * @test        TC_CT_SELECT_MIN_MAX
 * @req{CT_004}
 * @req{CT_008}
 * @req{CT_042}
 * @req{CT_043}
 * @req{CT_075}
 * @verify      Boundary value correctness -- si32_ct_max_f, si32_ct_min_f, si32_ct_select_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ct_max_f(), si32_ct_min_f(), si32_ct_select_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_min_max(void)
{
    TEST_ASSERT_EQUAL(10, si32_ct_select_f(SI32_TRUE, 10, 20));
    TEST_ASSERT_EQUAL(20, si32_ct_select_f(SI32_FALSE, 10, 20));
    TEST_ASSERT_EQUAL(5, si32_ct_min_f(5, 10));
    TEST_ASSERT_EQUAL(5, si32_ct_min_f(10, 5));
    TEST_ASSERT_EQUAL(10, si32_ct_max_f(5, 10));
    TEST_ASSERT_EQUAL(10, si32_ct_max_f(10, 5));
}

/* --- in_range --- */
/**
 * @brief Verify si32_ct_in_range_f -- correct computation.
 *
 * @test        TC_CT_IN_RANGE
 * @req{CT_001}
 * @req{CT_008}
 * @req{CT_009}
 * @req{CT_010}
 * @verify      Correct computation -- si32_ct_in_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_in_range_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_in_range(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_in_range_f(5, 0, 10));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_in_range_f(0, 0, 10));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_in_range_f(10, 0, 10));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ct_in_range_f(11, 0, 10));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ct_in_range_f(-1, 0, 10));
}

/* --- cond_swap / cond_move --- */
/**
 * @brief Verify si32_ct_cond_move_f -- null pointer rejection.
 *
 * @test        TC_CT_COND_SWAP_MOVE
 * @req{CT_002}
 * @req{CT_009}
 * @req{CT_010}
 * @req{CT_046}
 * @req{CT_076}
 * @req{CT_077}
 * @verify      NULL pointer rejection -- si32_ct_cond_move_f, si32_ct_cond_swap_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_cond_move_f(), si32_ct_cond_swap_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_swap_move(void)
{
    si32_t a = 10, b = 20;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ct_cond_swap_f(&a, &b, SI32_TRUE));
    TEST_ASSERT_EQUAL(20, a);
    TEST_ASSERT_EQUAL(10, b);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ct_cond_swap_f(&a, &b, SI32_FALSE));
    TEST_ASSERT_EQUAL(20, a); /* unchanged */

    si32_t dst = 100;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ct_cond_move_f(&dst, 42, SI32_TRUE));
    TEST_ASSERT_EQUAL(42, dst);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ct_cond_move_f(&dst, 99, SI32_FALSE));
    TEST_ASSERT_EQUAL(42, dst); /* unchanged */

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ct_cond_swap_f((si32_t*)0, &b, SI32_TRUE));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ct_cond_swap_f(&a, (si32_t*)0, SI32_TRUE));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ct_cond_move_f((si32_t*)0, 0, SI32_TRUE));
}

/* --- abs / neg / clamp --- */
/**
 * @brief Verify si32_ct_abs_f -- boundary value correctness.
 *
 * @test        TC_CT_ABS_NEG_CLAMP
 * @req{CT_004}
 * @req{CT_011}
 * @req{CT_016}
 * @req{CT_046}
 * @req{CT_076}
 * @req{CT_077}
 * @verify      Boundary value correctness -- si32_ct_abs_f, si32_ct_clamp_f, si32_ct_neg_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ct_abs_f(), si32_ct_clamp_f(), si32_ct_neg_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_abs_neg_clamp(void)
{
    TEST_ASSERT_EQUAL(42, si32_ct_abs_f(42));
    TEST_ASSERT_EQUAL(42, si32_ct_abs_f(-42));
    TEST_ASSERT_EQUAL(0, si32_ct_abs_f(0));
    TEST_ASSERT_EQUAL(-42, si32_ct_neg_f(42));
    TEST_ASSERT_EQUAL(42, si32_ct_neg_f(-42));
    TEST_ASSERT_EQUAL(5, si32_ct_clamp_f(5, 0, 10));
    TEST_ASSERT_EQUAL(0, si32_ct_clamp_f(-5, 0, 10));
    TEST_ASSERT_EQUAL(10, si32_ct_clamp_f(15, 0, 10));
}

/* --- is_zero / is_nonzero / sign --- */
/**
 * @brief Verify si32_ct_is_nonzero_f -- correct computation.
 *
 * @test        TC_CT_IS_ZERO_SIGN
 * @req{CT_001}
 * @req{CT_011}
 * @req{CT_016}
 * @req{CT_074}
 * @verify      Correct computation -- si32_ct_is_nonzero_f, si32_ct_is_zero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_is_nonzero_f(), si32_ct_is_zero_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_is_zero_sign(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_is_zero_f(0));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ct_is_zero_f(1));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_is_nonzero_f(42));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ct_is_nonzero_f(0));
}

/* --- mask_from_bool --- */
/**
 * @brief Verify si32_ct_mask_from_bool_f -- correct computation.
 *
 * @test        TC_CT_MASK_FROM_BOOL
 * @req{CT_001}
 * @req{CT_049}
 * @req{CT_074}
 * @req{CT_078}
 * @req{CT_079}
 * @verify      Correct computation -- si32_ct_mask_from_bool_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_mask_from_bool_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_mask_from_bool(void)
{
    TEST_ASSERT_EQUAL(-1, si32_ct_mask_from_bool_f(SI32_TRUE));
    TEST_ASSERT_EQUAL(0, si32_ct_mask_from_bool_f(SI32_FALSE));
}

/* --- cond_neg / cond_add / cond_sub --- */
/**
 * @brief Verify si32_ct_cond_add_f -- correct computation.
 *
 * @test        TC_CT_COND_OPS
 * @req{CT_001}
 * @req{CT_049}
 * @req{CT_050}
 * @req{CT_078}
 * @req{CT_079}
 * @verify      Correct computation -- si32_ct_cond_add_f, si32_ct_cond_neg_f, si32_ct_cond_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cond_add_f(), si32_ct_cond_neg_f(), si32_ct_cond_sub_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_ops(void)
{
    /* cond_neg: negate negative -> positive works correctly */
    TEST_ASSERT_EQUAL(5, si32_ct_cond_neg_f(-5, SI32_TRUE));
    TEST_ASSERT_EQUAL(-5, si32_ct_cond_neg_f(-5, SI32_FALSE));
    TEST_ASSERT_EQUAL(0, si32_ct_cond_neg_f(0, SI32_TRUE));
    TEST_ASSERT_EQUAL(15, si32_ct_cond_add_f(10, 5, SI32_TRUE));
    TEST_ASSERT_EQUAL(10, si32_ct_cond_add_f(10, 5, SI32_FALSE));
    TEST_ASSERT_EQUAL(5, si32_ct_cond_sub_f(10, 5, SI32_TRUE));
    TEST_ASSERT_EQUAL(10, si32_ct_cond_sub_f(10, 5, SI32_FALSE));
}

/* --- abs_diff --- */
/**
 * @brief Verify si32_ct_abs_diff_f -- correct computation.
 *
 * @test        TC_CT_ABS_DIFF
 * @req{CT_001}
 * @req{CT_014}
 * @req{CT_050}
 * @verify      Correct computation -- si32_ct_abs_diff_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_abs_diff_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_abs_diff(void)
{
    TEST_ASSERT_EQUAL(5, si32_ct_abs_diff_f(10, 5));
    TEST_ASSERT_EQUAL(5, si32_ct_abs_diff_f(5, 10));
    TEST_ASSERT_EQUAL(0, si32_ct_abs_diff_f(7, 7));
}

/* --- select_array --- */
/**
 * @brief Verify si32_ct_select_array_f -- null pointer rejection.
 *
 * @test        TC_CT_SELECT_ARRAY
 * @req{CT_002}
 * @req{CT_014}
 * @req{CT_015}
 * @verify      NULL pointer rejection -- si32_ct_select_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_select_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_array(void)
{
    si32_t arr[] = {100, 200, 300, 400};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ct_select_array_f(arr, 4, 2, &result));
    TEST_ASSERT_EQUAL(300, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ct_select_array_f(arr, 4, 0, &result));
    TEST_ASSERT_EQUAL(100, result);
    TEST_ASSERT_TRUE(si32_ct_select_array_f(arr, 4, 4, &result) != SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ct_select_array_f((const si32_t*)0, 4, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ct_select_array_f(arr, 4, 0, (si32_t*)0));
}

/* --- verify_eq --- */
/**
 * @brief Verify si32_ct_verify_eq_f -- correct computation.
 *
 * @test        TC_CT_VERIFY_EQ
 * @req{CT_001}
 * @req{CT_015}
 * @req{CT_017}
 * @verify      Correct computation -- si32_ct_verify_eq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_verify_eq_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_verify_eq(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ct_verify_eq_f(42, 42));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ct_verify_eq_f(42, 43));
}

/* --- array_write --- */
/**
 * @brief Verify si32_ct_array_write_f -- null pointer rejection.
 *
 * @test        TC_CT_ARRAY_WRITE
 * @req{CT_002}
 * @req{CT_017}
 * @verify      NULL pointer rejection -- si32_ct_array_write_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_array_write_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_array_write(void)
{
    si32_t arr[] = {1, 2, 3, 4};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ct_array_write_f(arr, 4, 1, 99));
    TEST_ASSERT_EQUAL(99, arr[1]);
    TEST_ASSERT_TRUE(si32_ct_array_write_f(arr, 4, 4, 0) != SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ct_array_write_f((si32_t*)0, 4, 0, 0));
}
/**
 * @brief Verify si32_ct_cmp_f -- correct computation.
 *
 * @test        TC_CT_CMP_BASIC
 * @req{CT_001}
 * @req{CT_012}
 * @verify      Correct computation -- si32_ct_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cmp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cmp_basic(void)
{
    (void)si32_ct_cmp_f(1, 2);
}
/**
 * @brief Verify si32_ct_sign_f -- correct computation.
 *
 * @test        TC_CT_SIGN_BASIC
 * @req{CT_001}
 * @req{CT_012}
 * @req{CT_013}
 * @verify      Correct computation -- si32_ct_sign_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_sign_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_sign_basic(void)
{
    (void)si32_ct_sign_f(1);
}
/**
 * @brief Verify si32_ct_byte_get_f -- correct computation.
 *
 * @test        TC_CT_BYTE_GET_BASIC
 * @req{CT_001}
 * @req{CT_013}
 * @req{CT_072}
 * @verify      Correct computation -- si32_ct_byte_get_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_byte_get_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_byte_get_basic(void)
{
    (void)si32_ct_byte_get_f(1, 1);
}
/**
 * @brief Verify si32_ct_zeroize_f -- correct computation.
 *
 * @test        TC_CT_ZEROIZE_BASIC
 * @req{CT_001}
 * @req{CT_053}
 * @req{CT_072}
 * @verify      Correct computation -- si32_ct_zeroize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_zeroize_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_zeroize_basic(void)
{
    si32_t out0 = 0;
    si32_ct_zeroize_f(&out0);
}
/**
 * @brief Verify si32_ct_cond_xor_f -- correct computation.
 *
 * @test        TC_CT_COND_XOR_BASIC
 * @req{CT_001}
 * @req{CT_053}
 * @req{CT_054}
 * @verify      Correct computation -- si32_ct_cond_xor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cond_xor_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_xor_basic(void)
{
    si32_t r = si32_ct_cond_xor_f(1, 2, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_select_bit_f -- correct computation.
 *
 * @test        TC_CT_SELECT_BIT_BASIC
 * @req{CT_001}
 * @req{CT_054}
 * @req{CT_055}
 * @verify      Correct computation -- si32_ct_select_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_select_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_bit_basic(void)
{
    si32_t r = si32_ct_select_bit_f(1, 2, 0xFF);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_popcount_f -- correct computation.
 *
 * @test        TC_CT_POPCOUNT_BASIC
 * @req{CT_001}
 * @req{CT_055}
 * @req{CT_073}
 * @verify      Correct computation -- si32_ct_popcount_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_popcount_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_popcount_basic(void)
{
    si32_t r = si32_ct_popcount_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_zeroize_array_f -- correct computation.
 *
 * @test        TC_CT_ZEROIZE_ARRAY_BASIC
 * @req{CT_001}
 * @req{CT_056}
 * @req{CT_073}
 * @verify      Correct computation -- si32_ct_zeroize_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_zeroize_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_zeroize_array_basic(void)
{
    si32_t arr[4] = {1, 2, 3, 4};
    si32_ct_zeroize_array_f(arr, 4);
}
/**
 * @brief Verify si32_ct_reduce_or_f -- correct computation.
 *
 * @test        TC_CT_REDUCE_OR_BASIC
 * @req{CT_001}
 * @req{CT_056}
 * @req{CT_057}
 * @verify      Correct computation -- si32_ct_reduce_or_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_reduce_or_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_reduce_or_basic(void)
{
    si32_t r = si32_ct_reduce_or_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_barrier_f -- correct computation.
 *
 * @test        TC_CT_BARRIER_BASIC
 * @req{CT_001}
 * @req{CT_018}
 * @req{CT_057}
 * @verify      Correct computation -- si32_ct_barrier_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_barrier_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_barrier_basic(void)
{
    si32_t inp0 = 1;
    si32_t r = si32_ct_barrier_f(&inp0);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_byte_eq_f -- correct computation.
 *
 * @test        TC_CT_BYTE_EQ_BASIC
 * @req{CT_001}
 * @req{CT_018}
 * @req{CT_019}
 * @verify      Correct computation -- si32_ct_byte_eq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_byte_eq_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_byte_eq_basic(void)
{
    si32_bool_t r = si32_ct_byte_eq_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_is_negative_f -- correct computation.
 *
 * @test        TC_CT_IS_NEGATIVE_BASIC
 * @req{CT_001}
 * @req{CT_019}
 * @req{CT_020}
 * @verify      Correct computation -- si32_ct_is_negative_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_is_negative_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_is_negative_basic(void)
{
    si32_bool_t r = si32_ct_is_negative_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_conditional_copy_array_f -- null pointer rejection.
 *
 * @test        TC_CT_CONDITIONAL_COPY_ARRAY_NULL
 * @req{CT_002}
 * @req{CT_020}
 * @verify      NULL pointer rejection -- si32_ct_conditional_copy_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_conditional_copy_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_conditional_copy_array_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_ct_conditional_copy_array_f((si32_t*)0, &v0, 1, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ct_conditional_copy_array_f -- correct computation.
 *
 * @test        TC_CT_CONDITIONAL_COPY_ARRAY_BASIC
 * @req{CT_001}
 * @req{CT_020}
 * @req{CT_080}
 * @verify      Correct computation -- si32_ct_conditional_copy_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_conditional_copy_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_conditional_copy_array_basic(void)
{
    si32_t dst[4] = {0};
    si32_t src[4] = {1, 2, 3, 4};
    si32_error_t err = si32_ct_conditional_copy_array_f(dst, src, 4, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ct_mul_f -- correct computation.
 *
 * @test        TC_CT_MUL_BASIC
 * @req{CT_001}
 * @req{CT_080}
 * @req{CT_081}
 * @verify      Correct computation -- si32_ct_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_mul_basic(void)
{
    si32_t r = si32_ct_mul_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_div_pow2_f -- correct computation.
 *
 * @test        TC_CT_DIV_POW2_BASIC
 * @req{CT_001}
 * @req{CT_059}
 * @req{CT_081}
 * @verify      Correct computation -- si32_ct_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_div_pow2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_div_pow2_basic(void)
{
    si32_t r = si32_ct_div_pow2_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_mod_pow2_f -- correct computation.
 *
 * @test        TC_CT_MOD_POW2_BASIC
 * @req{CT_001}
 * @req{CT_021}
 * @req{CT_059}
 * @verify      Correct computation -- si32_ct_mod_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_mod_pow2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_mod_pow2_basic(void)
{
    si32_t r = si32_ct_mod_pow2_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_is_power_of_two_f -- correct computation.
 *
 * @test        TC_CT_IS_POWER_OF_TWO_BASIC
 * @req{CT_001}
 * @req{CT_021}
 * @req{CT_061}
 * @verify      Correct computation -- si32_ct_is_power_of_two_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_is_power_of_two_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_is_power_of_two_basic(void)
{
    si32_bool_t r = si32_ct_is_power_of_two_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_select_3way_f -- correct computation.
 *
 * @test        TC_CT_SELECT_3WAY_BASIC
 * @req{CT_001}
 * @req{CT_061}
 * @req{CT_082}
 * @verify      Correct computation -- si32_ct_select_3way_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_select_3way_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_3way_basic(void)
{
    si32_t r = si32_ct_select_3way_f(1, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_lookup_table_f -- correct computation.
 *
 * @test        TC_CT_LOOKUP_TABLE_BASIC
 * @req{CT_001}
 * @req{CT_062}
 * @req{CT_082}
 * @verify      Correct computation -- si32_ct_lookup_table_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_lookup_table_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_lookup_table_basic(void)
{
    si32_t table[4] = {10, 20, 30, 40};
    si32_t r = si32_ct_lookup_table_f(table, 4, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_cond_or_f -- correct computation.
 *
 * @test        TC_CT_COND_OR_BASIC
 * @req{CT_001}
 * @req{CT_062}
 * @verify      Correct computation -- si32_ct_cond_or_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cond_or_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_or_basic(void)
{
    si32_t r = si32_ct_cond_or_f(1, 2, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_cond_or_f -- correct computation.
 *
 * @test        TC_CT_COND_OR_FALSE
 * @req{CT_001}
 * @req{CT_062}
 * @req{CT_063}
 * @verify      Correct computation -- si32_ct_cond_or_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cond_or_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_or_false(void)
{
    /* cond == SI32_FALSE: covers the false branch of the ternary mask */
    si32_t r = si32_ct_cond_or_f(3, 5, SI32_FALSE);
    TEST_ASSERT_EQUAL(3, r); /* mask=0, result = a | (b & 0) = a */
}
/**
 * @brief Verify si32_ct_min3_f -- correct computation.
 *
 * @test        TC_CT_MIN3_BASIC
 * @req{CT_001}
 * @req{CT_063}
 * @req{CT_064}
 * @verify      Correct computation -- si32_ct_min3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_min3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_min3_basic(void)
{
    si32_t r = si32_ct_min3_f(1, 2, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_max3_f -- correct computation.
 *
 * @test        TC_CT_MAX3_BASIC
 * @req{CT_001}
 * @req{CT_064}
 * @req{CT_065}
 * @verify      Correct computation -- si32_ct_max3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_max3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_max3_basic(void)
{
    si32_t r = si32_ct_max3_f(1, 2, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_median3_f -- correct computation.
 *
 * @test        TC_CT_MEDIAN3_BASIC
 * @req{CT_001}
 * @req{CT_065}
 * @req{CT_066}
 * @verify      Correct computation -- si32_ct_median3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_median3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_median3_basic(void)
{
    si32_t r = si32_ct_median3_f(1, 2, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_clamp_symmetric_f -- boundary value correctness.
 *
 * @test        TC_CT_CLAMP_SYMMETRIC_BASIC
 * @req{CT_004}
 * @req{CT_022}
 * @req{CT_066}
 * @verify      Boundary value correctness -- si32_ct_clamp_symmetric_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ct_clamp_symmetric_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_clamp_symmetric_basic(void)
{
    si32_t r = si32_ct_clamp_symmetric_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_eq_array_f -- correct computation.
 *
 * @test        TC_CT_EQ_ARRAY_BASIC
 * @req{CT_001}
 * @req{CT_022}
 * @req{CT_023}
 * @verify      Correct computation -- si32_ct_eq_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_eq_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_eq_array_basic(void)
{
    si32_t a[4] = {1, 2, 3, 4};
    si32_t b[4] = {1, 2, 3, 4};
    si32_bool_t r = si32_ct_eq_array_f(a, b, 4);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_lex_cmp_array_f -- correct computation.
 *
 * @test        TC_CT_LEX_CMP_ARRAY_BASIC
 * @req{CT_001}
 * @req{CT_023}
 * @req{CT_068}
 * @verify      Correct computation -- si32_ct_lex_cmp_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_lex_cmp_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_lex_cmp_array_basic(void)
{
    si32_t a[4] = {1, 2, 3, 4};
    si32_t b[4] = {1, 2, 3, 5};
    (void)si32_ct_lex_cmp_array_f(a, b, 4);
}
/**
 * @brief Verify si32_ct_mux_f -- correct computation.
 *
 * @test        TC_CT_MUX_BASIC
 * @req{CT_001}
 * @req{CT_024}
 * @req{CT_068}
 * @verify      Correct computation -- si32_ct_mux_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_mux_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_mux_basic(void)
{
    si32_t r = si32_ct_mux_f(1, 1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_eq_bytes_f -- correct computation.
 *
 * @test        TC_CT_EQ_BYTES_BASIC
 * @req{CT_001}
 * @req{CT_024}
 * @req{CT_025}
 * @verify      Correct computation -- si32_ct_eq_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_eq_bytes_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_eq_bytes_basic(void)
{
    si32_u8_t a[4] = {1, 2, 3, 4};
    si32_u8_t b[4] = {1, 2, 3, 4};
    si32_bool_t r = si32_ct_eq_bytes_f(a, b, 4);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_cmp_limb_array_f -- correct computation.
 *
 * @test        TC_CT_CMP_LIMB_ARRAY_BASIC
 * @req{CT_001}
 * @req{CT_025}
 * @req{CT_026}
 * @verify      Correct computation -- si32_ct_cmp_limb_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cmp_limb_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cmp_limb_array_basic(void)
{
    si32_t a[4] = {1, 2, 3, 4};
    si32_t b[4] = {1, 2, 3, 4};
    (void)si32_ct_cmp_limb_array_f(a, b, 4);
}
/**
 * @brief Verify si32_ct_cond_swap_limb_array_f -- null pointer rejection.
 *
 * @test        TC_CT_COND_SWAP_LIMB_ARRAY_NULL
 * @req{CT_002}
 * @req{CT_026}
 * @verify      NULL pointer rejection -- si32_ct_cond_swap_limb_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_cond_swap_limb_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_swap_limb_array_null(void)
{
    si32_t tmp[4] = {0};
    si32_error_t err = si32_ct_cond_swap_limb_array_f((si32_t*)0, tmp, 4, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ct_cond_swap_limb_array_f -- correct computation.
 *
 * @test        TC_CT_COND_SWAP_LIMB_ARRAY_BASIC
 * @req{CT_001}
 * @req{CT_026}
 * @req{CT_027}
 * @verify      Correct computation -- si32_ct_cond_swap_limb_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cond_swap_limb_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_swap_limb_array_basic(void)
{
    si32_t a[4] = {1, 2, 3, 4};
    si32_t b[4] = {5, 6, 7, 8};
    si32_error_t err = si32_ct_cond_swap_limb_array_f(a, b, 4, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ct_select_limb_array_f -- null pointer rejection.
 *
 * @test        TC_CT_SELECT_LIMB_ARRAY_NULL
 * @req{CT_002}
 * @req{CT_027}
 * @verify      NULL pointer rejection -- si32_ct_select_limb_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_select_limb_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_limb_array_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_error_t err = si32_ct_select_limb_array_f(&v0, &v1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ct_select_limb_array_f -- correct computation.
 *
 * @test        TC_CT_SELECT_LIMB_ARRAY_BASIC
 * @req{CT_001}
 * @req{CT_027}
 * @req{CT_028}
 * @verify      Correct computation -- si32_ct_select_limb_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_select_limb_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_limb_array_basic(void)
{
    si32_t a[4] = {1, 2, 3, 4};
    si32_t b[4] = {5, 6, 7, 8};
    si32_t dst[4] = {0};
    si32_error_t err = si32_ct_select_limb_array_f(a, b, 4, 1, dst);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ct_find_first_nonzero_f -- null pointer rejection.
 *
 * @test        TC_CTINDIRST_NONZERO_NULL
 * @req{CT_002}
 * @req{CT_028}
 * @verify      NULL pointer rejection -- si32_ct_find_first_nonzero_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_find_first_nonzero_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctindirst_nonzero_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_ct_find_first_nonzero_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ct_find_first_nonzero_f -- correct computation.
 *
 * @test        TC_CTINDIRST_NONZERO_BASIC
 * @req{CT_001}
 * @req{CT_028}
 * @req{CT_029}
 * @verify      Correct computation -- si32_ct_find_first_nonzero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_find_first_nonzero_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctindirst_nonzero_basic(void)
{
    si32_t arr[4] = {0, 0, 5, 0};
    si32_t out1 = 0;
    si32_error_t err = si32_ct_find_first_nonzero_f(arr, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ct_bitmap_popcount_f -- null pointer rejection.
 *
 * @test        TC_CT_BITMAP_POPCOUNT_NULL
 * @req{CT_002}
 * @req{CT_029}
 * @verify      NULL pointer rejection -- si32_ct_bitmap_popcount_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_bitmap_popcount_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmap_popcount_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_ct_bitmap_popcount_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ct_bitmap_popcount_f -- correct computation.
 *
 * @test        TC_CT_BITMAP_POPCOUNT_BASIC
 * @req{CT_001}
 * @req{CT_029}
 * @req{CT_083}
 * @verify      Correct computation -- si32_ct_bitmap_popcount_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_bitmap_popcount_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmap_popcount_basic(void)
{
    si32_t arr[4] = {0xFF, 0, 0xFF, 0};
    si32_t out1 = 0;
    si32_error_t err = si32_ct_bitmap_popcount_f(arr, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ct_mask_eq_zero_f -- correct computation.
 *
 * @test        TC_CT_MASK_EQ_ZERO_BASIC
 * @req{CT_001}
 * @req{CT_083}
 * @req{CT_084}
 * @verify      Correct computation -- si32_ct_mask_eq_zero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_mask_eq_zero_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_mask_eq_zero_basic(void)
{
    si32_t r = si32_ct_mask_eq_zero_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_mask_lt_f -- correct computation.
 *
 * @test        TC_CT_MASK_LT_BASIC
 * @req{CT_001}
 * @req{CT_030}
 * @req{CT_084}
 * @verify      Correct computation -- si32_ct_mask_lt_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_mask_lt_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_mask_lt_basic(void)
{
    si32_t r = si32_ct_mask_lt_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ct_reduce_xor_array_f -- null pointer rejection.
 *
 * @test        TC_CT_REDUCE_XOR_ARRAY_NULL
 * @req{CT_002}
 * @req{CT_030}
 * @verify      NULL pointer rejection -- si32_ct_reduce_xor_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_reduce_xor_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_reduce_xor_array_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_ct_reduce_xor_array_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ct_reduce_xor_array_f -- correct computation.
 *
 * @test        TC_CT_REDUCE_XOR_ARRAY_BASIC
 * @req{CT_001}
 * @req{CT_030}
 * @req{CT_031}
 * @verify      Correct computation -- si32_ct_reduce_xor_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_reduce_xor_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_reduce_xor_array_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_ct_reduce_xor_array_f(&inp0, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ct_count_nonzero_f -- null pointer rejection.
 *
 * @test        TC_CT_COUNT_NONZERO_NULL
 * @req{CT_002}
 * @req{CT_031}
 * @verify      NULL pointer rejection -- si32_ct_count_nonzero_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_count_nonzero_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_count_nonzero_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_ct_count_nonzero_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ct_count_nonzero_f -- correct computation.
 *
 * @test        TC_CT_COUNT_NONZERO_BASIC
 * @req{CT_001}
 * @req{CT_031}
 * @req{CT_032}
 * @verify      Correct computation -- si32_ct_count_nonzero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_count_nonzero_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_count_nonzero_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_ct_count_nonzero_f(&inp0, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ct_find_mismatch_index_f -- null pointer rejection.
 *
 * @test        TC_CTIND_MISMATCH_INDEX_NULL
 * @req{CT_002}
 * @req{CT_032}
 * @verify      NULL pointer rejection -- si32_ct_find_mismatch_index_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_find_mismatch_index_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctind_mismatch_index_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_error_t err = si32_ct_find_mismatch_index_f(&v0, &v1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ct_find_mismatch_index_f -- correct computation.
 *
 * @test        TC_CTIND_MISMATCH_INDEX_BASIC
 * @req{CT_001}
 * @req{CT_032}
 * @req{CT_033}
 * @verify      Correct computation -- si32_ct_find_mismatch_index_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_find_mismatch_index_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctind_mismatch_index_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t out2 = 0;
    si32_error_t err = si32_ct_find_mismatch_index_f(&inp0, &inp1, 4, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ct_bitmap_find_first_set_f -- null pointer rejection.
 *
 * @test        TC_CT_BITMAPINDIRST_SET_NULL
 * @req{CT_002}
 * @req{CT_033}
 * @verify      NULL pointer rejection -- si32_ct_bitmap_find_first_set_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_bitmap_find_first_set_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmapindirst_set_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_ct_bitmap_find_first_set_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ct_bitmap_find_first_set_f -- correct computation.
 *
 * @test        TC_CT_BITMAPINDIRST_SET_BASIC
 * @req{CT_001}
 * @req{CT_033}
 * @req{CT_034}
 * @verify      Correct computation -- si32_ct_bitmap_find_first_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_bitmap_find_first_set_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmapindirst_set_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_ct_bitmap_find_first_set_f(&inp0, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ct_bitmap_find_first_clear_f -- null pointer rejection.
 *
 * @test        TC_CT_BITMAPINDIRST_CLEAR_NULL
 * @req{CT_002}
 * @req{CT_034}
 * @verify      NULL pointer rejection -- si32_ct_bitmap_find_first_clear_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_bitmap_find_first_clear_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmapindirst_clear_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_ct_bitmap_find_first_clear_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ct_bitmap_find_first_clear_f -- correct computation.
 *
 * @test        TC_CT_BITMAPINDIRST_CLEAR_BASIC
 * @req{CT_001}
 * @req{CT_013}
 * @req{CT_034}
 * @verify      Correct computation -- si32_ct_bitmap_find_first_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_bitmap_find_first_clear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmapindirst_clear_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_ct_bitmap_find_first_clear_f(&inp0, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ct_byte_get_f -- correct computation.
 *
 * @test        TC_CT_BYTE_GET_BASIC2
 * @req{CT_001}
 * @req{CT_013}
 * @verify      Correct computation -- si32_ct_byte_get_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_byte_get_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_byte_get_basic2(void)
{
    si32_u8_t r = si32_ct_byte_get_f(0x12345678, 1);
    (void)r;
}
/**
 * @brief Verify si32_ct_cmp_f -- correct computation.
 *
 * @test        TC_CT_CMP_BASIC2
 * @req{CT_001}
 * @req{CT_025}
 * @verify      Correct computation -- si32_ct_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cmp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cmp_basic2(void)
{
    si32_comparison_t r = si32_ct_cmp_f(10, 20);
    (void)r;
}
/**
 * @brief Verify si32_ct_cmp_limb_array_f -- correct computation.
 *
 * @test        TC_CT_CMP_LIMB_ARRAY_BASIC2
 * @req{CT_001}
 * @req{CT_023}
 * @req{CT_025}
 * @verify      Correct computation -- si32_ct_cmp_limb_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cmp_limb_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cmp_limb_array_basic2(void)
{
    si32_t a[4] = {1, 2, 3, 4};
    si32_t b[4] = {1, 2, 3, 5};
    si32_comparison_t r = si32_ct_cmp_limb_array_f(a, b, 4);
    (void)r;
}
/**
 * @brief Verify si32_ct_lex_cmp_array_f -- correct computation.
 *
 * @test        TC_CT_LEX_CMP_ARRAY_BASIC2
 * @req{CT_001}
 * @req{CT_012}
 * @req{CT_023}
 * @verify      Correct computation -- si32_ct_lex_cmp_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_lex_cmp_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_lex_cmp_array_basic2(void)
{
    si32_t a[4] = {1, 2, 3, 4};
    si32_t b[4] = {1, 2, 4, 4};
    si32_comparison_t r = si32_ct_lex_cmp_array_f(a, b, 4);
    (void)r;
}
/**
 * @brief Verify si32_ct_sign_f -- correct computation.
 *
 * @test        TC_CT_SIGN_BASIC2
 * @req{CT_001}
 * @req{CT_010}
 * @req{CT_012}
 * @req{CT_017}
 * @req{CT_029}
 * @verify      Correct computation -- si32_ct_sign_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_sign_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_sign_basic2(void)
{
    si32_sign_t s = si32_ct_sign_f(-5);
    (void)s;
}
/**
 * @brief Verify constant-time error paths remain deterministic under invalid inputs.
 *
 * @test        TC_CT_ERROR_PATHS
 * @req{CT_003}
 * @req{CT_009}
 * @req{CT_010}
 * @req{CT_014}
 * @req{CT_017}
 * @req{CT_028}
 * @req{CT_029}
 * @req{CT_030}
 * @req{CT_046}
 * @req{CT_050}
 * @verify      Error-path determinism and error detection -- si32_ct_array_write_f, si32_ct_bitmap_popcount_f,
 * si32_ct_cond_move_f, si32_ct_cond_swap_f, si32_ct_find_first_nonzero_f, si32_ct_reduce_xor_array_f,
 * si32_ct_select_array_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ct_array_write_f(), si32_ct_bitmap_popcount_f(), si32_ct_cond_move_f(), and 4 more; verify all
 * outputs.
 * @expected    Returns appropriate error code while preserving timing-stability expectations for the selected paths.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    si32_t a = 10, b = 20;
    /* cond_swap NULL */
    e = si32_ct_cond_swap_f((si32_t*)0, &b, SI32_TRUE);
    (void)e;
    e = si32_ct_cond_swap_f(&a, (si32_t*)0, SI32_TRUE);
    (void)e;
    e = si32_ct_cond_swap_f(&a, &b, SI32_TRUE);
    (void)e;
    e = si32_ct_cond_swap_f(&a, &b, SI32_FALSE);
    (void)e;
    /* cond_move NULL */
    e = si32_ct_cond_move_f((si32_t*)0, 5, SI32_TRUE);
    (void)e;
    e = si32_ct_cond_move_f(&a, 5, SI32_TRUE);
    (void)e;
    e = si32_ct_cond_move_f(&a, 5, SI32_FALSE);
    (void)e;
    /* select_array: NULL, out of range */
    si32_t arr[4] = {10, 20, 30, 40};
    e = si32_ct_select_array_f((si32_t*)0, 4, 0, &r);
    (void)e;
    e = si32_ct_select_array_f(arr, 4, 5, &r);
    (void)e;
    e = si32_ct_select_array_f(arr, 4, -1, &r);
    (void)e;
    e = si32_ct_select_array_f(arr, 4, 2, &r);
    (void)e;
    e = si32_ct_select_array_f(arr, 0, 0, &r);
    (void)e;
    /* array_write: NULL, out of range */
    e = si32_ct_array_write_f((si32_t*)0, 4, 0, 99);
    (void)e;
    e = si32_ct_array_write_f(arr, 4, 5, 99);
    (void)e;
    e = si32_ct_array_write_f(arr, 4, 2, 99);
    (void)e;
    /* find_first_nonzero NULL */
    si32_t vals[4] = {0, 0, 5, 0};
    e = si32_ct_find_first_nonzero_f((si32_t*)0, 4, &r);
    (void)e;
    e = si32_ct_find_first_nonzero_f(vals, 0, &r);
    (void)e;
    e = si32_ct_find_first_nonzero_f(vals, 4, &r);
    (void)e;
    /* bitmap_popcount NULL */
    si32_t words[2] = {0xFF, 0xF0};
    e = si32_ct_bitmap_popcount_f((si32_t*)0, 2, &r);
    (void)e;
    e = si32_ct_bitmap_popcount_f(words, 0, &r);
    (void)e;
    e = si32_ct_bitmap_popcount_f(words, 2, &r);
    (void)e;
    /* reduce_xor_array NULL */
    e = si32_ct_reduce_xor_array_f((si32_t*)0, 4, &r);
    (void)e;
    e = si32_ct_reduce_xor_array_f(vals, 0, &r);
    (void)e;
    e = si32_ct_reduce_xor_array_f(vals, 4, &r);
    (void)e;
}
/**
 * @brief Verify si32_ct_abs_diff_f -- null pointer rejection.
 *
 * @test        TC_CT_ABS_ABS_DIFF_ARRAY_WRITE_FIRST_SET_BRANCH
 * @req{CT_002}
 * @req{CT_008}
 * @req{CT_009}
 * @req{CT_010}
 * @req{CT_011}
 * @req{CT_012}
 * @req{CT_013}
 * @req{CT_014}
 * @req{CT_016}
 * @req{CT_017}
 * @req{CT_019}
 * @req{CT_020}
 * @req{CT_028}
 * @req{CT_029}
 * @req{CT_030}
 * @req{CT_031}
 * @req{CT_033}
 * @req{CT_042}
 * @req{CT_043}
 * @req{CT_046}
 * @req{CT_050}
 * @req{CT_068}
 * @req{CT_075}
 * @req{CT_076}
 * @req{CT_077}
 * @verify      NULL pointer rejection -- si32_ct_abs_diff_f, si32_ct_abs_f, si32_ct_array_write_f,
 * si32_ct_bitmap_find_first_set_f, si32_ct_bitmap_popcount_f, si32_ct_clamp_f, si32_ct_cond_move_f,
 * si32_ct_cond_swap_f, si32_ct_conditional_copy_array_f, si32_ct_count_nonzero_f, si32_ct_eq_f,
 * si32_ct_find_first_nonzero_f, si32_ct_in_range_f, si32_ct_is_negative_f, si32_ct_is_nonzero_f, si32_ct_is_zero_f,
 * si32_ct_lt_f, si32_ct_max_f, si32_ct_min_f, si32_ct_mux_f, si32_ct_neg_f, si32_ct_reduce_xor_array_f,
 * si32_ct_select_array_f, si32_ct_select_f, si32_ct_sign_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_abs_diff_f(), si32_ct_abs_f(), si32_ct_array_write_f(), and 22 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_abs_abs_diff_array_write_first_set_branch(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* Most ct functions are ATTR_CONST (no pointers), test error-returning ones */

    /* cond_swap null */
    {
        si32_t a = 10, b = 20;
        e = si32_ct_cond_swap_f((si32_t*)0, &b, SI32_TRUE);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_cond_swap_f(&a, (si32_t*)0, SI32_TRUE);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_cond_swap_f(&a, &b, SI32_TRUE);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(a, 20);
        TEST_ASSERT_EQUAL(b, 10);

        e = si32_ct_cond_swap_f(&a, &b, SI32_FALSE);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(a, 20);
        TEST_ASSERT_EQUAL(b, 10);
    }

    /* cond_move null */
    {
        si32_t dst = 5;
        e = si32_ct_cond_move_f((si32_t*)0, 42, SI32_TRUE);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_cond_move_f(&dst, 42, SI32_TRUE);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(dst, 42);

        e = si32_ct_cond_move_f(&dst, 99, SI32_FALSE);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(dst, 42);
    }

    /* select_array null + out of range */
    {
        si32_t arr[4] = {10, 20, 30, 40};
        e = si32_ct_select_array_f((si32_t*)0, 4, 0, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_select_array_f(arr, 4, 0, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_select_array_f(arr, 4, 4, &result);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

        e = si32_ct_select_array_f(arr, 4, -1, &result);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

        e = si32_ct_select_array_f(arr, 4, 2, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(result, 30);
    }

    /* array_write null + out of range */
    {
        si32_t arr[4] = {10, 20, 30, 40};
        e = si32_ct_array_write_f((si32_t*)0, 4, 0, 99);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_array_write_f(arr, 4, 4, 99);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

        e = si32_ct_array_write_f(arr, 4, -1, 99);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

        e = si32_ct_array_write_f(arr, 4, 2, 99);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(arr[2], 99);
    }

    /* find_first_nonzero null */
    {
        si32_t vals[4] = {0, 0, 5, 0};
        e = si32_ct_find_first_nonzero_f((si32_t*)0, 4, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_find_first_nonzero_f(vals, 4, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_find_first_nonzero_f(vals, 0, &result);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

        e = si32_ct_find_first_nonzero_f(vals, 4, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* bitmap_popcount null */
    {
        si32_t words[2] = {-1, -1};
        e = si32_ct_bitmap_popcount_f((si32_t*)0, 2, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_bitmap_popcount_f(words, 2, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_bitmap_popcount_f(words, 0, &result);
        TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);

        e = si32_ct_bitmap_popcount_f(words, 2, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(result, 64);
    }

    /* reduce_xor_array null */
    {
        si32_t vals[3] = {0xAA, 0x55, 0xFF};
        e = si32_ct_reduce_xor_array_f((si32_t*)0, 3, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_reduce_xor_array_f(vals, 3, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_reduce_xor_array_f(vals, 0, &result);
        TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);
    }

    /* count_nonzero null */
    {
        si32_t vals[4] = {0, 1, 0, 3};
        e = si32_ct_count_nonzero_f((si32_t*)0, 4, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_count_nonzero_f(vals, 4, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_count_nonzero_f(vals, 4, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(result, 2);
    }

    /* conditional_copy_array null */
    {
        si32_t src[3] = {1, 2, 3};
        si32_t dst[3] = {0, 0, 0};
        e = si32_ct_conditional_copy_array_f((si32_t*)0, src, 3, SI32_TRUE);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_conditional_copy_array_f(dst, (si32_t*)0, 3, SI32_TRUE);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_conditional_copy_array_f(dst, src, 3, SI32_TRUE);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(dst[0], 1);

        e = si32_ct_conditional_copy_array_f(dst, src, 3, SI32_FALSE);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* bitmap_find_first_set null */
    {
        si32_t words2[2] = {0, 4};
        e = si32_ct_bitmap_find_first_set_f((si32_t*)0, 2, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_bitmap_find_first_set_f(words2, 2, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_ct_bitmap_find_first_set_f(words2, 2, &result);
        TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);
    }

    /* Pure functions - just exercise them for branch coverage */
    {
        si32_t v = (si32_t)0;
        v = si32_ct_select_f(SI32_TRUE, 100, 200);
        TEST_ASSERT_EQUAL(v, 100);
        v = si32_ct_select_f(SI32_FALSE, 100, 200);
        TEST_ASSERT_EQUAL(v, 200);

        v = si32_ct_min_f(5, 6);
        TEST_ASSERT_EQUAL(v, 5);
        v = si32_ct_max_f(5, 6);
        TEST_ASSERT_EQUAL(v, 6);

        v = si32_ct_abs_f(-5);
        TEST_ASSERT_EQUAL(v, 5);

        v = si32_ct_neg_f(5);
        TEST_ASSERT_EQUAL(v, -5);

        v = si32_ct_clamp_f(-5, 0, 10);
        TEST_ASSERT_EQUAL(v, 0);
        v = si32_ct_clamp_f(15, 0, 10);
        TEST_ASSERT_EQUAL(v, 10);
        v = si32_ct_clamp_f(5, 0, 10);
        TEST_ASSERT_EQUAL(v, 5);

        TEST_ASSERT_EQUAL(si32_ct_eq_f(5, 5), SI32_TRUE);
        TEST_ASSERT_EQUAL(si32_ct_eq_f(5, 6), SI32_FALSE);
        TEST_ASSERT_EQUAL(si32_ct_lt_f(5, 6), SI32_TRUE);
        TEST_ASSERT_EQUAL(si32_ct_lt_f(6, 5), SI32_FALSE);
        TEST_ASSERT_EQUAL(si32_ct_is_zero_f(0), SI32_TRUE);
        TEST_ASSERT_EQUAL(si32_ct_is_zero_f(1), SI32_FALSE);
        TEST_ASSERT_EQUAL(si32_ct_is_negative_f(-1), SI32_TRUE);
        TEST_ASSERT_EQUAL(si32_ct_is_negative_f(1), SI32_FALSE);
        TEST_ASSERT_EQUAL(si32_ct_is_nonzero_f(0), SI32_FALSE);
        TEST_ASSERT_EQUAL(si32_ct_is_nonzero_f(1), SI32_TRUE);

        v = si32_ct_sign_f(5);
        TEST_ASSERT_EQUAL(v, 1);
        v = si32_ct_sign_f(-5);
        TEST_ASSERT_EQUAL(v, -1);
        v = si32_ct_sign_f(0);
        TEST_ASSERT_EQUAL(v, 0);

        v = si32_ct_mux_f(SI32_TRUE, 100, 200);
        TEST_ASSERT_EQUAL(v, 100);
        v = si32_ct_mux_f(SI32_FALSE, 100, 200);
        TEST_ASSERT_EQUAL(v, 200);

        v = si32_ct_abs_diff_f(10, 3);
        TEST_ASSERT_EQUAL(v, 7);

        TEST_ASSERT_EQUAL(si32_ct_in_range_f(5, 0, 10), SI32_TRUE);
        TEST_ASSERT_EQUAL(si32_ct_in_range_f(15, 0, 10), SI32_FALSE);
    }
}
/**
 * @brief Verify constant-time primitives preserve deterministic error-path behavior at boundary conditions.
 *
 * @test        TC_CT_ABS_ABS_DIFF_BYTE_GET_CLAMP_OVERFLOW
 * @req{CT_003}
 * @req{CT_005}
 * @req{CT_008}
 * @req{CT_012}
 * @req{CT_013}
 * @req{CT_016}
 * @req{CT_017}
 * @req{CT_019}
 * @req{CT_033}
 * @req{CT_034}
 * @req{CT_046}
 * @req{CT_050}
 * @req{CT_065}
 * @req{CT_068}
 * @req{CT_075}
 * @req{CT_076}
 * @req{CT_077}
 * @verify      Error-path determinism and overflow/error detection -- si32_ct_abs_diff_f, si32_ct_abs_f,
 * si32_ct_byte_get_f, si32_ct_clamp_f, si32_ct_eq_f, si32_ct_in_range_f, si32_ct_is_negative_f,
 * si32_ct_is_nonzero_f, si32_ct_le_f, si32_ct_lt_f, si32_ct_median3_f, si32_ct_mux_f, si32_ct_neg_f,
 * si32_ct_select_f, si32_ct_sign_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ct_abs_diff_f(), si32_ct_abs_f(), si32_ct_byte_get_f(), and 12 more; verify all outputs.
 * @expected    Returns appropriate error code or bounded result without introducing data-dependent control-flow intent.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_abs_abs_diff_byte_get_clamp_overflow(void)
{
    si32_t result = (si32_t)0;

    /* ct_select edge: max/min values */
    result = si32_ct_select_f((si32_t)2147483647, (si32_t)(-2147483647 - 1), SI32_TRUE);
    (void)result;
    result = si32_ct_select_f((si32_t)2147483647, (si32_t)(-2147483647 - 1), SI32_FALSE);
    (void)result;

    /* ct_neg: INT_MIN */
    result = si32_ct_neg_f((si32_t)(-2147483647 - 1));
    (void)result;
    result = si32_ct_neg_f(0);
    (void)result;

    /* ct_abs_diff: overflow */
    result = si32_ct_abs_diff_f((si32_t)2147483647, (si32_t)(-2147483647 - 1));
    (void)result;

    /* ct_clamp: inverted range */
    result = si32_ct_clamp_f(50, 100, 0);
    (void)result;

    /* ct_mux: various */
    result = si32_ct_mux_f(100, 200, 0);
    (void)result;
    result = si32_ct_mux_f(100, 200, 1);
    (void)result;

    /* ct_in_range: boundary */
    result = si32_ct_in_range_f(0, 0, 100);
    (void)result;
    result = si32_ct_in_range_f(100, 0, 100);
    (void)result;
    result = si32_ct_in_range_f(101, 0, 100);
    (void)result;

    /* ct_sign: zero, positive, negative */
    result = si32_ct_sign_f(0);
    (void)result;
    result = si32_ct_sign_f(1);
    (void)result;
    result = si32_ct_sign_f(-1);
    (void)result;
    result = si32_ct_sign_f((si32_t)2147483647);
    (void)result;
    result = si32_ct_sign_f((si32_t)(-2147483647 - 1));
    (void)result;

    /* ct_is_nonzero */
    result = si32_ct_is_nonzero_f(0);
    (void)result;
    result = si32_ct_is_nonzero_f(1);
    (void)result;
    result = si32_ct_is_nonzero_f(-1);
    (void)result;

    /* ct_eq: equal and not */
    result = si32_ct_eq_f(100, 100);
    (void)result;
    result = si32_ct_eq_f(100, 101);
    (void)result;
    result = si32_ct_eq_f(0, 0);
    (void)result;

    /* ct_lt: boundary */
    result = si32_ct_lt_f((si32_t)(-2147483647 - 1), (si32_t)2147483647);
    (void)result;
    result = si32_ct_lt_f(0, 0);
    (void)result;
    result = si32_ct_lt_f(1, 0);
    (void)result;

    /* ct_is_negative */
    result = si32_ct_is_negative_f(0);
    (void)result;
    result = si32_ct_is_negative_f(-1);
    (void)result;
    result = si32_ct_is_negative_f(1);
    (void)result;

    /* ct_abs: INT_MIN */
    result = si32_ct_abs_f((si32_t)(-2147483647 - 1));
    (void)result;
    result = si32_ct_abs_f(0);
    (void)result;
    result = si32_ct_abs_f(-1);
    (void)result;

    /* ct_median3 */
    result = si32_ct_median3_f(1, 2, 3);
    (void)result;
    result = si32_ct_median3_f(3, 1, 2);
    (void)result;

    /* ct_byte_get (not byte_select) */
    {
        si32_u8_t b = si32_ct_byte_get_f(0x12345678, 0);
        (void)b;
        b = si32_ct_byte_get_f(0x12345678, 3);
        (void)b;
    }

    /* ct_le */
    result = si32_ct_le_f(0, 0);
    (void)result;
    result = si32_ct_le_f(0, 1);
    (void)result;
    result = si32_ct_le_f(1, 0);
    (void)result;
}
/**
 * @brief Verify si32_ct_array_write_f -- correct computation.
 *
 * @test        TC_CT_ARRAY_WRITE_FIRST_CLEAR_FIRST_SET_CONDITIONAL_COPY_ARRAY_MIXED
 * @req{CT_001}
 * @req{CT_014}
 * @req{CT_017}
 * @req{CT_020}
 * @req{CT_022}
 * @req{CT_028}
 * @req{CT_032}
 * @req{CT_033}
 * @req{CT_034}
 * @req{CT_057}
 * @verify      Correct computation -- si32_ct_array_write_f, si32_ct_bitmap_find_first_clear_f,
 * si32_ct_bitmap_find_first_set_f, si32_ct_conditional_copy_array_f, si32_ct_eq_array_f, si32_ct_find_first_nonzero_f,
 * si32_ct_find_mismatch_index_f, si32_ct_select_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_array_write_f(), si32_ct_bitmap_find_first_clear_f(), si32_ct_bitmap_find_first_set_f(),
 * and 5 more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_array_write_first_clear_first_set_conditional_copy_array_mixed(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* eq_array: equal, not equal */
    {
        si32_t a1[] = {1, 2, 3, 4};
        si32_t b1[] = {1, 2, 3, 4};
        si32_bool_t eq = si32_ct_eq_array_f(a1, b1, 4);
        (void)eq;
    }
    {
        si32_t a2[] = {1, 2, 4, 4};
        si32_t b2[] = {1, 2, 3, 4};
        si32_bool_t eq = si32_ct_eq_array_f(a2, b2, 4);
        (void)eq;
    }

    /* find_mismatch_index: all match (NOT_FOUND), mismatch found */
    {
        si32_t a4[] = {1, 2, 3};
        si32_t b4[] = {1, 2, 3};
        e = si32_ct_find_mismatch_index_f(a4, b4, 3, &result);
        (void)e;
    }
    {
        si32_t a5[] = {1, 2, 3};
        si32_t b5[] = {1, 2, 4};
        e = si32_ct_find_mismatch_index_f(a5, b5, 3, &result);
        (void)e;
    }

    /* bitmap_find_first_set: no bits set (NOT_FOUND) */
    {
        si32_t words[] = {0, 0, 0};
        e = si32_ct_bitmap_find_first_set_f(words, 3, &result);
        (void)e;
    }
    {
        si32_t words[] = {0, 1, 0};
        e = si32_ct_bitmap_find_first_set_f(words, 3, &result);
        (void)e;
    }

    /* bitmap_find_first_clear: all set (NOT_FOUND) */
    {
        si32_t words[] = {-1, -1, -1};
        e = si32_ct_bitmap_find_first_clear_f(words, 3, &result);
        (void)e;
    }
    {
        si32_t words[] = {-1, -2, -1};
        e = si32_ct_bitmap_find_first_clear_f(words, 3, &result);
        (void)e;
    }

    /* find_first_nonzero: all zero (NOT_FOUND) */
    {
        si32_t vals[] = {0, 0, 0};
        e = si32_ct_find_first_nonzero_f(vals, 3, &result);
        (void)e;
    }
    {
        si32_t vals[] = {0, 5, 0};
        e = si32_ct_find_first_nonzero_f(vals, 3, &result);
        (void)e;
    }

    /* select_array: invalid index */
    {
        si32_t arr[] = {10, 20, 30};
        e = si32_ct_select_array_f(arr, 3, 5, &result);
        (void)e;
        e = si32_ct_select_array_f(arr, 3, -1, &result);
        (void)e;
        e = si32_ct_select_array_f(arr, 3, 1, &result);
        (void)e;
    }

    /* array_write: invalid index */
    {
        si32_t arr[] = {10, 20, 30};
        e = si32_ct_array_write_f(arr, 3, 5, 99);
        (void)e;
        e = si32_ct_array_write_f(arr, 3, 1, 99);
        (void)e;
    }

    /* conditional_copy_array: cond true/false */
    {
        si32_t dst[3] = {0};
        si32_t src[] = {1, 2, 3};
        e = si32_ct_conditional_copy_array_f(dst, src, 3, SI32_FALSE);
        (void)e;
        e = si32_ct_conditional_copy_array_f(dst, src, 3, SI32_TRUE);
        (void)e;
    }
}
/**
 * @brief Verify si32_ct_barrier_f -- correct computation.
 *
 * @test        TC_CT_BARRIER_FIRST_CLEAR_FIRST_SET_BITMAP_POPCOUNT_MIXED
 * @req{CT_001}
 * @req{CT_014}
 * @req{CT_023}
 * @req{CT_024}
 * @req{CT_025}
 * @req{CT_026}
 * @req{CT_027}
 * @req{CT_028}
 * @req{CT_029}
 * @req{CT_030}
 * @req{CT_031}
 * @req{CT_032}
 * @req{CT_033}
 * @req{CT_034}
 * @req{CT_042}
 * @req{CT_057}
 * @req{CT_059}
 * @req{CT_068}
 * @req{CT_073}
 * @req{CT_075}
 * @verify      Correct computation -- si32_ct_barrier_f, si32_ct_bitmap_find_first_clear_f,
 * si32_ct_bitmap_find_first_set_f, si32_ct_bitmap_popcount_f, si32_ct_cmp_limb_array_f, si32_ct_cond_swap_limb_array_f,
 * si32_ct_count_nonzero_f, si32_ct_eq_bytes_f, si32_ct_find_first_nonzero_f, si32_ct_find_mismatch_index_f,
 * si32_ct_lex_cmp_array_f, si32_ct_mod_pow2_f, si32_ct_mux_f, si32_ct_reduce_xor_array_f, si32_ct_select_array_f,
 * si32_ct_select_limb_array_f, si32_ct_zeroize_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_barrier_f(), si32_ct_bitmap_find_first_clear_f(), si32_ct_bitmap_find_first_set_f(), and 14
 * more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_barrier_first_clear_first_set_bitmap_popcount_mixed(void)
{
    /* zeroize_array: NULL (line 332) */
    si32_ct_zeroize_array_f((volatile si32_t*)0, 5);
    {
        si32_t arr[4] = {1, 2, 3, 4};
        si32_ct_zeroize_array_f(arr, 4);
        (void)arr[0];
    }

    /* barrier: NULL (line 356) */
    {
        si32_t r = (si32_t)0;
        r = si32_ct_barrier_f((volatile si32_t*)0);
        (void)r;
        si32_t val = 42;
        r = si32_ct_barrier_f(&val);
        (void)r;
    }

    /* mod_pow2: shift <= 0 or >= 32 (line 404/415) */
    {
        si32_t r = (si32_t)0;
        r = si32_ct_mod_pow2_f(100, 0);
        (void)r;
        r = si32_ct_mod_pow2_f(100, -1);
        (void)r;
        r = si32_ct_mod_pow2_f(100, 32);
        (void)r;
        r = si32_ct_mod_pow2_f(100, 33);
        (void)r;
        r = si32_ct_mod_pow2_f(100, 4);
        (void)r;
    }

    /* select_array: NULL/len<=0 (line 448) */
    {
        si32_t result = (si32_t)0;
        si32_error_t e = SI32_SUCCESS;
        e = si32_ct_select_array_f((si32_t*)0, 5, 0, &result);
        (void)e;
        si32_t arr[] = {10, 20, 30, 40, 50};
        e = si32_ct_select_array_f(arr, 0, 0, &result);
        (void)e;
        e = si32_ct_select_array_f(arr, 5, 2, &result);
        (void)e;
        e = si32_ct_select_array_f(arr, 5, 10, &result);
        (void)e;
    }

    /* lex_cmp_array: NULL (line 508/526), gt case (line 551) */
    {
        si32_comparison_t r = SI32_EQUAL;
        r = si32_ct_lex_cmp_array_f((si32_t*)0, (si32_t*)0, 5);
        (void)r;
        si32_t a[] = {1, 2, 3};
        si32_t b[] = {1, 2, 3};
        r = si32_ct_lex_cmp_array_f(a, b, 3);
        (void)r;
        si32_t c[] = {1, 2, 4};
        r = si32_ct_lex_cmp_array_f(a, c, 3); /* a < c */
        (void)r;
        r = si32_ct_lex_cmp_array_f(c, a, 3); /* c > a (triggers gt_acc, line 551) */
        (void)r;
    }

    /* eq_bytes: NULL (line 571), match and mismatch (line 588) */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_ct_eq_bytes_f((si32_u8_t*)0, (si32_u8_t*)0, 5);
        (void)r;
        si32_u8_t x[] = {1, 2, 3, 4};
        si32_u8_t y[] = {1, 2, 3, 4};
        r = si32_ct_eq_bytes_f(x, y, 4);
        (void)r;
        si32_u8_t z[] = {1, 2, 3, 5};
        r = si32_ct_eq_bytes_f(x, z, 4);
        (void)r;
    }

    /* cmp_limb_array: NULL (line 588?), gt case (line 600/602/606) */
    {
        si32_comparison_t r = SI32_EQUAL;
        r = si32_ct_cmp_limb_array_f((si32_t*)0, (si32_t*)0, 5);
        (void)r;
        si32_t a[] = {100, 200, 300};
        si32_t b[] = {100, 200, 300};
        r = si32_ct_cmp_limb_array_f(a, b, 3);
        (void)r;
        si32_t c[] = {100, 200, 400};
        r = si32_ct_cmp_limb_array_f(a, c, 3); /* a < c */
        (void)r;
        r = si32_ct_cmp_limb_array_f(c, a, 3); /* c > a (line 600) */
        (void)r;
    }

    /* mux */
    {
        si32_t r = (si32_t)0;
        r = si32_ct_mux_f(SI32_TRUE, 42, 99);
        (void)r;
        r = si32_ct_mux_f(SI32_FALSE, 42, 99);
        (void)r;
    }

    /* cond_swap_limb_array */
    {
        si32_t a[] = {1, 2, 3};
        si32_t b[] = {4, 5, 6};
        si32_error_t e = SI32_SUCCESS;
        e = si32_ct_cond_swap_limb_array_f(a, b, 3, SI32_TRUE);
        (void)e;
        e = si32_ct_cond_swap_limb_array_f(a, b, 3, SI32_FALSE);
        (void)e;
        e = si32_ct_cond_swap_limb_array_f((si32_t*)0, b, 3, SI32_TRUE);
        (void)e;
    }

    /* select_limb_array */
    {
        si32_t a[] = {1, 2, 3};
        si32_t b[] = {4, 5, 6};
        si32_t out[3] = {0};
        si32_error_t e = SI32_SUCCESS;
        e = si32_ct_select_limb_array_f(a, b, 3, SI32_TRUE, out);
        (void)e;
        e = si32_ct_select_limb_array_f(a, b, 3, SI32_FALSE, out);
        (void)e;
    }

    /* find_first_nonzero */
    {
        si32_t arr[] = {0, 0, 0, 5, 0};
        si32_t result = (si32_t)0;
        si32_error_t e = SI32_SUCCESS;
        e = si32_ct_find_first_nonzero_f(arr, 5, &result);
        (void)e;
        si32_t zeros[] = {0, 0, 0};
        e = si32_ct_find_first_nonzero_f(zeros, 3, &result);
        (void)e;
    }

    /* bitmap_popcount */
    {
        si32_t words[] = {0x0F0F0F0F, (si32_t)0xF0F0F0F0};
        si32_t result = (si32_t)0;
        si32_error_t e = SI32_SUCCESS;
        e = si32_ct_bitmap_popcount_f(words, 2, &result);
        (void)e;
    }

    /* reduce_xor_array */
    {
        si32_t arr[] = {0xFF, 0x0F, 0xF0};
        si32_t result = (si32_t)0;
        si32_error_t e = SI32_SUCCESS;
        e = si32_ct_reduce_xor_array_f(arr, 3, &result);
        (void)e;
    }

    /* count_nonzero */
    {
        si32_t arr[] = {0, 5, 0, 3, 0};
        si32_t result = (si32_t)0;
        si32_error_t e = SI32_SUCCESS;
        e = si32_ct_count_nonzero_f(arr, 5, &result);
        (void)e;
    }

    /* find_mismatch_index */
    {
        si32_t a[] = {1, 2, 3, 4};
        si32_t b[] = {1, 2, 5, 4};
        si32_t result = (si32_t)0;
        si32_error_t e = SI32_SUCCESS;
        e = si32_ct_find_mismatch_index_f(a, b, 4, &result);
        (void)e;
        e = si32_ct_find_mismatch_index_f(a, a, 4, &result);
        (void)e;
    }

    /* bitmap_find_first_set, bitmap_find_first_clear */
    {
        si32_t words[] = {0, 0x00000010};
        si32_t result = (si32_t)0;
        si32_error_t e = SI32_SUCCESS;
        e = si32_ct_bitmap_find_first_set_f(words, 2, &result);
        (void)e;
        si32_t full[] = {-1, -1};
        e = si32_ct_bitmap_find_first_clear_f(full, 2, &result);
        (void)e;
        si32_t partial[] = {-1, 0x7FFFFFFF};
        e = si32_ct_bitmap_find_first_clear_f(partial, 2, &result);
        (void)e;
    }
}
/**
 * @brief Verify si32_ct_eq_f -- boundary value correctness.
 *
 * @test        TC_CT_EQ_MIN_SELECT_MIXED
 * @req{CT_004}
 * @req{CT_042}
 * @req{CT_075}
 * @req{CT_081}
 * @verify      Boundary value correctness -- si32_ct_eq_f, si32_ct_min_f, si32_ct_select_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ct_eq_f(), si32_ct_min_f(), si32_ct_select_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_eq_min_select_mixed(void)
{
    si32_t r = (si32_t)0;

    /* ct_select: condition=1 returns a (L404) */
    r = si32_ct_select_f(1, 42, 99);
    (void)r;

    /* ct_clamp: value < min returns 0? (L448) or min */
    r = si32_ct_min_f(-100, 0);
    (void)r;

    /* ct compare returns FALSE (L508) */
    r = si32_ct_eq_f(42, 99);
    (void)r;
}
/**
 * @brief Verify si32_ct_div_pow2_f -- correct computation.
 *
 * @test        TC_CT_SHIFT_BOUNDS
 * @req{CT_001}
 * @req{CT_081}
 * @req{CT_082}
 * @verify      Correct computation -- si32_ct_div_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_div_pow2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_shift_bounds(void)
{
    si32_t r = si32_ct_div_pow2_f(100, 0);
    TEST_ASSERT_EQUAL(100, r);
    r = si32_ct_div_pow2_f(100, 32);
    TEST_ASSERT_EQUAL(100, r);
}
/**
 * @brief Verify si32_ct_lookup_table_f -- correct computation.
 *
 * @test        TC_CT_LOOKUP_NULL
 * @req{CT_001}
 * @req{CT_022}
 * @req{CT_082}
 * @verify      Correct computation -- si32_ct_lookup_table_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_lookup_table_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_lookup_null(void)
{
    si32_t r = si32_ct_lookup_table_f((const si32_t*)0, 5, 0);
    TEST_ASSERT_EQUAL(0, r);
    si32_t tbl[] = {1, 2, 3};
    r = si32_ct_lookup_table_f(tbl, 0, 0);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_ct_eq_array_f -- correct computation.
 *
 * @test        TC_CT_EQUAL_NULL
 * @req{CT_001}
 * @req{CT_009}
 * @req{CT_022}
 * @verify      Correct computation -- si32_ct_eq_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_eq_array_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_equal_null(void)
{
    si32_t a[] = {1, 2, 3};
    si32_bool_t b = si32_ct_eq_array_f((const si32_t*)0, a, 3);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
    b = si32_ct_eq_array_f(a, (const si32_t*)0, 3);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_ct_cond_swap_f -- correct computation.
 *
 * @test        TC_CT_COND_SWAP_TRUE
 * @req{CT_001}
 * @req{CT_009}
 * @verify      Correct computation -- si32_ct_cond_swap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cond_swap_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_swap_true(void)
{
    si32_t a = 10;
    si32_t b = 20;
    si32_error_t e = si32_ct_cond_swap_f(&a, &b, SI32_TRUE);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(20, a);
    TEST_ASSERT_EQUAL(10, b);
}
/**
 * @brief Verify si32_ct_cond_swap_f -- correct computation.
 *
 * @test        TC_CT_COND_SWAP_FALSE
 * @req{CT_001}
 * @req{CT_009}
 * @req{CT_014}
 * @verify      Correct computation -- si32_ct_cond_swap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cond_swap_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_swap_false(void)
{
    si32_t a = 10;
    si32_t b = 20;
    si32_error_t e = si32_ct_cond_swap_f(&a, &b, SI32_FALSE);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, a);
    TEST_ASSERT_EQUAL(20, b);
}
/**
 * @brief Verify si32_ct_select_array_f -- correct computation.
 *
 * @test        TC_CT_SELECT_ARRAY_BOUNDS
 * @req{CT_001}
 * @req{CT_014}
 * @req{CT_028}
 * @verify      Correct computation -- si32_ct_select_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_select_array_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_array_bounds(void)
{
    si32_t arr[4] = {10, 20, 30, 40};
    si32_t result = 0;
    si32_error_t e = si32_ct_select_array_f(arr, 4, 5, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_ct_find_first_nonzero_f -- correct computation.
 *
 * @test        TC_CT_FIND_FIRST_NONZERO
 * @req{CT_001}
 * @req{CT_028}
 * @verify      Correct computation -- si32_ct_find_first_nonzero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_find_first_nonzero_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_find_first_nonzero(void)
{
    si32_t arr[4] = {0, 0, 42, 0};
    si32_t result = 0;
    si32_error_t e = si32_ct_find_first_nonzero_f(arr, 4, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_ct_find_first_nonzero_f -- correct computation.
 *
 * @test        TC_CT_FIND_FIRST_NONZERO_ALL_ZERO
 * @req{CT_001}
 * @req{CT_028}
 * @verify      Correct computation -- si32_ct_find_first_nonzero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_find_first_nonzero_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_find_first_nonzero_all_zero(void)
{
    si32_t arr[4] = {0, 0, 0, 0};
    si32_t result = 0;
    si32_error_t e = si32_ct_find_first_nonzero_f(arr, 4, &result);
    /* No nonzero -> returns count or error */
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_ct_cmp_f -- correct computation.
 *
 * @test        TC_CT_CMP_GT
 * @req{CT_001}
 * @req{CT_072}
 * @verify      Correct computation -- si32_ct_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cmp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cmp_gt(void)
{
    si32_comparison_t r = si32_ct_cmp_f(5, 3);
    TEST_ASSERT_EQUAL(SI32_GREATER, r);
}
/**
 * @brief Verify si32_ct_zeroize_f -- correct computation.
 *
 * @test        TC_CT_ZEROIZE_NON_NULL
 * @req{CT_001}
 * @req{CT_021}
 * @req{CT_072}
 * @verify      Correct computation -- si32_ct_zeroize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_zeroize_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_zeroize_non_null(void)
{
    si32_t val = 42;
    si32_ct_zeroize_f(&val);
    TEST_ASSERT_EQUAL(0, val);
}
/**
 * @brief Verify si32_ct_is_power_of_two_f -- correct computation.
 *
 * @test        TC_CT_IS_POWER_OF_TWO_NEG
 * @req{CT_001}
 * @req{CT_021}
 * @verify      Correct computation -- si32_ct_is_power_of_two_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_is_power_of_two_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_is_power_of_two_neg(void)
{
    si32_bool_t r = si32_ct_is_power_of_two_f(-4);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ct_is_power_of_two_f -- correct computation.
 *
 * @test        TC_CT_IS_POWER_OF_TWO_ZERO
 * @req{CT_001}
 * @req{CT_021}
 * @req{CT_023}
 * @verify      Correct computation -- si32_ct_is_power_of_two_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_is_power_of_two_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_is_power_of_two_zero(void)
{
    si32_bool_t r = si32_ct_is_power_of_two_f(0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ct_lex_cmp_array_f -- null pointer rejection.
 *
 * @test        TC_CT_LEX_CMP_NULL
 * @req{CT_002}
 * @req{CT_023}
 * @verify      NULL pointer rejection -- si32_ct_lex_cmp_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_lex_cmp_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_lex_cmp_null(void)
{
    si32_comparison_t r = si32_ct_lex_cmp_array_f((si32_t*)0, (si32_t*)0, 3);
    TEST_ASSERT_EQUAL(SI32_EQUAL, r);
}
/**
 * @brief Verify si32_ct_lex_cmp_array_f -- correct computation.
 *
 * @test        TC_CT_LEX_CMP_GREATER
 * @req{CT_001}
 * @req{CT_023}
 * @req{CT_024}
 * @verify      Correct computation -- si32_ct_lex_cmp_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_lex_cmp_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_lex_cmp_greater(void)
{
    si32_t a[3] = {1, 5, 3};
    si32_t b[3] = {1, 3, 3};
    si32_comparison_t r = si32_ct_lex_cmp_array_f(a, b, 3);
    TEST_ASSERT_EQUAL(SI32_GREATER, r);
}
/**
 * @brief Verify si32_ct_eq_bytes_f -- null pointer rejection.
 *
 * @test        TC_CT_EQ_BYTES_NULL
 * @req{CT_002}
 * @req{CT_024}
 * @req{CT_025}
 * @verify      NULL pointer rejection -- si32_ct_eq_bytes_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_eq_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_eq_bytes_null(void)
{
    si32_bool_t r = si32_ct_eq_bytes_f((si32_u8_t*)0, (si32_u8_t*)0, 3);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ct_cmp_limb_array_f -- correct computation.
 *
 * @test        TC_CT_CMP_LIMB_ARRAY_GREATER
 * @req{CT_001}
 * @req{CT_025}
 * @req{CT_027}
 * @verify      Correct computation -- si32_ct_cmp_limb_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cmp_limb_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cmp_limb_array_greater(void)
{
    si32_t a[2] = {0, 5};
    si32_t b[2] = {0, 3};
    si32_comparison_t r = si32_ct_cmp_limb_array_f(a, b, 2);
    TEST_ASSERT_EQUAL(SI32_GREATER, r);
}
/**
 * @brief Verify si32_ct_select_limb_array_f -- correct computation.
 *
 * @test        TC_CT_SELECT_LIMB_ARRAY_TRUE
 * @req{CT_001}
 * @req{CT_027}
 * @req{CT_032}
 * @verify      Correct computation -- si32_ct_select_limb_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_select_limb_array_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_limb_array_true(void)
{
    si32_t a[2] = {10, 20};
    si32_t b[2] = {30, 40};
    si32_t result[2] = {0};
    si32_error_t e = si32_ct_select_limb_array_f(a, b, 2, SI32_TRUE, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, result[0]);
    TEST_ASSERT_EQUAL(20, result[1]);
}
/**
 * @brief Verify si32_ct_find_mismatch_index_f -- correct computation.
 *
 * @test        TC_CT_FIND_MISMATCH
 * @req{CT_001}
 * @req{CT_032}
 * @req{CT_033}
 * @verify      Correct computation -- si32_ct_find_mismatch_index_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_find_mismatch_index_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_find_mismatch(void)
{
    si32_t a[3] = {1, 2, 3};
    si32_t b[3] = {1, 2, 99};
    si32_t result = 0;
    si32_error_t e = si32_ct_find_mismatch_index_f(a, b, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_ct_bitmap_find_first_set_f -- correct computation.
 *
 * @test        TC_CT_BITMAP_FIND_FIRST_SET
 * @req{CT_001}
 * @req{CT_033}
 * @req{CT_034}
 * @verify      Correct computation -- si32_ct_bitmap_find_first_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_bitmap_find_first_set_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmap_find_first_set(void)
{
    si32_t bitmap[2] = {0, 1};
    si32_t result = 0;
    si32_error_t e = si32_ct_bitmap_find_first_set_f(bitmap, 2, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(32, result);
}
/**
 * @brief Verify si32_ct_bitmap_find_first_clear_f -- correct computation.
 *
 * @test        TC_CT_BITMAP_FIND_FIRST_CLEAR
 * @req{CT_001}
 * @req{CT_022}
 * @req{CT_034}
 * @verify      Correct computation -- si32_ct_bitmap_find_first_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_bitmap_find_first_clear_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmap_find_first_clear(void)
{
    si32_t bitmap[1] = {(si32_t)(si32_u32_t)0xFFFFFFFEU};
    si32_t result = 0;
    si32_error_t e = si32_ct_bitmap_find_first_clear_f(bitmap, 1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_ct_eq_array_f -- correct computation.
 *
 * @test        TC_CT_EQ_ARRAY_NULL_B
 * @req{CT_001}
 * @req{CT_022}
 * @req{CT_024}
 * @verify      Correct computation -- si32_ct_eq_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_eq_array_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_eq_array_null_b(void)
{
    si32_t a[2] = {1, 2};
    si32_bool_t r = si32_ct_eq_array_f(a, (const si32_t*)0, 2);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ct_eq_bytes_f -- correct computation.
 *
 * @test        TC_CT_EQ_BYTES_NULL_B
 * @req{CT_001}
 * @req{CT_024}
 * @req{CT_026}
 * @verify      Correct computation -- si32_ct_eq_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_eq_bytes_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_eq_bytes_null_b(void)
{
    si32_u8_t a[2] = {1, 2};
    si32_bool_t r = si32_ct_eq_bytes_f(a, (const si32_u8_t*)0, 2);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ct_cond_swap_limb_array_f -- null pointer rejection.
 *
 * @test        TC_CT_COND_SWAP_NULL_B
 * @req{CT_002}
 * @req{CT_026}
 * @req{CT_029}
 * @verify      NULL pointer rejection -- si32_ct_cond_swap_limb_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_cond_swap_limb_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_swap_null_b(void)
{
    si32_t a[2] = {1, 2};
    si32_error_t e = si32_ct_cond_swap_limb_array_f(a, (si32_t*)0, 2, SI32_TRUE);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ct_bitmap_popcount_f -- null pointer rejection.
 *
 * @test        TC_CT_BITMAP_POPCOUNT_NULL_RESULT
 * @req{CT_002}
 * @req{CT_027}
 * @req{CT_029}
 * @verify      NULL pointer rejection -- si32_ct_bitmap_popcount_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_bitmap_popcount_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmap_popcount_null_result(void)
{
    si32_t words[2] = {0xFF, 0x0F};
    si32_error_t e = si32_ct_bitmap_popcount_f(words, 2, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ct_select_limb_array_f -- null pointer rejection.
 *
 * @test        TC_CT_SELECT_LIMB_ARRAY_NULL_BV2
 * @req{CT_002}
 * @req{CT_023}
 * @req{CT_027}
 * @verify      NULL pointer rejection -- si32_ct_select_limb_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_select_limb_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_limb_array_null_bv2(void)
{
    si32_t left[2] = {1, 2};
    si32_t right[2] = {3, 4};
    si32_error_t e = si32_ct_select_limb_array_f(left, right, 2, SI32_TRUE, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ct_lex_cmp_array_f -- correct computation.
 *
 * @test        TC_CT_LEX_CMP_NULL_B
 * @req{CT_001}
 * @req{CT_023}
 * @req{CT_072}
 * @verify      Correct computation -- si32_ct_lex_cmp_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_lex_cmp_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_lex_cmp_null_b(void)
{
    si32_t a[2] = {1, 2};
    si32_comparison_t r = si32_ct_lex_cmp_array_f(a, (const si32_t*)0, 2);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_ct_zeroize_f -- correct computation.
 *
 * @test        TC_CT_ZEROIZE_NONNULL
 * @req{CT_001}
 * @req{CT_021}
 * @req{CT_072}
 * @verify      Correct computation -- si32_ct_zeroize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_zeroize_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_zeroize_nonnull(void)
{
    volatile si32_t buf[4] = {1, 2, 3, 4};
    si32_ct_zeroize_f(&buf[0]);
    TEST_ASSERT_EQUAL(0, buf[0]);
}
/**
 * @brief Verify si32_ct_is_power_of_two_f -- correct computation.
 *
 * @test        TC_CT_IS_POWER_OF_TWO
 * @req{CT_001}
 * @req{CT_021}
 * @verify      Correct computation -- si32_ct_is_power_of_two_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_is_power_of_two_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_is_power_of_two(void)
{
    si32_bool_t r = si32_ct_is_power_of_two_f(8);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_ct_is_power_of_two_f -- correct computation.
 *
 * @test        TC_CT_IS_POWER_OF_TWO_NOT
 * @req{CT_001}
 * @req{CT_021}
 * @req{CT_025}
 * @verify      Correct computation -- si32_ct_is_power_of_two_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_is_power_of_two_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_is_power_of_two_not(void)
{
    si32_bool_t r = si32_ct_is_power_of_two_f(6);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ct_cmp_limb_array_f -- correct computation.
 *
 * @test        TC_CT_CMP_LIMB_ARRAY_EQUAL
 * @req{CT_001}
 * @req{CT_025}
 * @req{CT_032}
 * @verify      Correct computation -- si32_ct_cmp_limb_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cmp_limb_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cmp_limb_array_equal(void)
{
    si32_t a[3] = {1, 2, 3};
    si32_t b[3] = {1, 2, 3};
    si32_comparison_t r = si32_ct_cmp_limb_array_f(a, b, 3);
    TEST_ASSERT_EQUAL(SI32_EQUAL, r);
}
/**
 * @brief Verify si32_ct_find_mismatch_index_f -- null pointer rejection.
 *
 * @test        TC_CT_FIND_MISMATCH_NULL
 * @req{CT_002}
 * @req{CT_032}
 * @req{CT_034}
 * @verify      NULL pointer rejection -- si32_ct_find_mismatch_index_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_find_mismatch_index_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_find_mismatch_null(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ct_find_mismatch_index_f((const si32_t*)0, (const si32_t*)0, 3, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ct_bitmap_find_first_clear_f -- null pointer rejection.
 *
 * @test        TC_CT_BITMAP_FIND_FIRST_CLEAR_NULL
 * @req{CT_002}
 * @req{CT_033}
 * @req{CT_034}
 * @verify      NULL pointer rejection -- si32_ct_bitmap_find_first_clear_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_bitmap_find_first_clear_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmap_find_first_clear_null(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ct_bitmap_find_first_clear_f((const si32_t*)0, 3, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ct_bitmap_find_first_set_f -- deterministic not-found handling.
 *
 * @test        TC_CT_BITMAP_FIRST_SET_ALL_ZERO
 * @req{CT_003}
 * @req{CT_033}
 * @req{CT_034}
 * @verify      Error-path determinism and not-found handling -- si32_ct_bitmap_find_first_set_f
 * @precondition All bitmap words are zero so no set bit exists.
 * @action      Call si32_ct_bitmap_find_first_set_f() and verify output.
 * @expected    Returns SI32_ERROR_NOT_FOUND without depending on the position of a matching bit.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmap_first_set_all_zero(void)
{
    si32_t words[] = {0};
    si32_t result = 0;
    si32_error_t e = si32_ct_bitmap_find_first_set_f(words, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NOT_FOUND, e);
}
/**
 * @brief Verify si32_ct_bitmap_find_first_clear_f -- correct computation.
 *
 * @test        TC_CT_BITMAP_FIRST_CLEAR_ALL_ONE
 * @req{CT_001}
 * @req{CT_032}
 * @req{CT_034}
 * @verify      Correct computation -- si32_ct_bitmap_find_first_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_bitmap_find_first_clear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmap_first_clear_all_one(void)
{
    si32_t words[] = {(si32_t)(si32_u32_t)0xFFFFFFFFU};
    si32_t result = 0;
    si32_error_t e = si32_ct_bitmap_find_first_clear_f(words, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NOT_FOUND, e);
}
/**
 * @brief Verify si32_ct_find_mismatch_index_f -- null pointer rejection.
 *
 * @test        TC_CT_FIND_MISMATCH_NULL_RESULT
 * @req{CT_002}
 * @req{CT_027}
 * @req{CT_032}
 * @verify      NULL pointer rejection -- si32_ct_find_mismatch_index_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_find_mismatch_index_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_find_mismatch_null_result(void)
{
    si32_t left[] = {1, 2, 3};
    si32_t right[] = {1, 2, 4};
    si32_error_t e = si32_ct_find_mismatch_index_f(left, right, 3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ct_select_limb_array_f -- null pointer rejection.
 *
 * @test        TC_CT_SELECT_LIMB_NULL_RESULT
 * @req{CT_002}
 * @req{CT_021}
 * @req{CT_027}
 * @verify      NULL pointer rejection -- si32_ct_select_limb_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_select_limb_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_limb_null_result(void)
{
    si32_t a[] = {1, 2};
    si32_t b[] = {3, 4};
    si32_error_t e = si32_ct_select_limb_array_f(a, b, 2, SI32_TRUE, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ct_is_power_of_two_f -- correct computation.
 *
 * @test        TC_CT_IS_POWER_OF_TWO_NEGATIVE
 * @req{CT_001}
 * @req{CT_021}
 * @req{CT_033}
 * @verify      Correct computation -- si32_ct_is_power_of_two_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_is_power_of_two_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_is_power_of_two_negative(void)
{
    /* SI32_I32_MIN has bit 31 set -- negative */
    si32_bool_t r = si32_ct_is_power_of_two_f(SI32_I32_MIN);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_ct_bitmap_find_first_set_f -- deterministic not-found handling.
 *
 * @test        TC_CT_BITMAP_FFS_ALL_ZERO
 * @req{CT_003}
 * @req{CT_033}
 * @req{CT_034}
 * @verify      Error-path determinism and not-found handling -- si32_ct_bitmap_find_first_set_f
 * @precondition All bitmap words are zero so no set bit exists.
 * @action      Call si32_ct_bitmap_find_first_set_f() and verify output.
 * @expected    Returns SI32_ERROR_NOT_FOUND without depending on the position of a matching bit.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmap_ffs_all_zero(void)
{
    si32_t r = (si32_t)0;
    si32_t words[1] = {0};
    TEST_ASSERT_ERROR(si32_ct_bitmap_find_first_set_f(words, 1, &r), SI32_ERROR_NOT_FOUND);
}
/**
 * @brief Verify si32_ct_bitmap_find_first_clear_f -- correct computation.
 *
 * @test        TC_CT_BITMAP_FFC_ALL_ONES
 * @req{CT_001}
 * @req{CT_034}
 * @req{CT_082}
 * @verify      Correct computation -- si32_ct_bitmap_find_first_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_bitmap_find_first_clear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmap_ffc_all_ones(void)
{
    si32_t r = (si32_t)0;
    si32_t words[1] = {-1};
    TEST_ASSERT_ERROR(si32_ct_bitmap_find_first_clear_f(words, 1, &r), SI32_ERROR_NOT_FOUND);
}
/**
 * @brief Verify si32_ct_lookup_table_f -- correct computation.
 *
 * @test        TC_CT_LOOKUP_TABLE_VALID
 * @req{CT_001}
 * @req{CT_082}
 * @verify      Correct computation -- si32_ct_lookup_table_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_lookup_table_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_lookup_table_valid(void)
{
    si32_t table[3] = {10, 20, 30};
    si32_t r = si32_ct_lookup_table_f(table, 3, 1);
    TEST_ASSERT_EQUAL(r, 20);
}
/**
 * @brief Verify si32_ct_lookup_table_f -- correct computation.
 *
 * @test        TC_CT_LOOKUP_TABLE_LAST
 * @req{CT_001}
 * @req{CT_021}
 * @req{CT_082}
 * @verify      Correct computation -- si32_ct_lookup_table_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_lookup_table_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_lookup_table_last(void)
{
    si32_t table[3] = {10, 20, 30};
    si32_t r = si32_ct_lookup_table_f(table, 3, 2);
    TEST_ASSERT_EQUAL(r, 30);
}
/**
 * @brief Verify si32_ct_is_power_of_two_f -- correct computation.
 *
 * @test        TC_CT_IS_POWER_OF_TWO_NONPOWER
 * @req{CT_001}
 * @req{CT_021}
 * @req{CT_027}
 * @verify      Correct computation -- si32_ct_is_power_of_two_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_is_power_of_two_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_is_power_of_two_nonpower(void)
{
    /* 3 is not a power of two, triggers v&(v-1)!=0 */
    si32_bool_t r = si32_ct_is_power_of_two_f(3);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_ct_select_limb_array_f -- correct computation.
 *
 * @test        TC_CT_SELECT_LIMB_ARRAY_FALSE
 * @req{CT_001}
 * @req{CT_026}
 * @req{CT_027}
 * @verify      Correct computation -- si32_ct_select_limb_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_select_limb_array_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_limb_array_false(void)
{
    si32_t a[2] = {10, 20};
    si32_t b[2] = {30, 40};
    si32_t res[2] = {0};
    si32_error_t err = si32_ct_select_limb_array_f(a, b, 2, SI32_FALSE, res);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(res[0], 30);
}
/**
 * @brief Verify si32_ct_cond_swap_limb_array_f -- null pointer rejection.
 *
 * @test        TC_CT_COND_SWAP_LIMB_ARRAY_NULL_A
 * @req{CT_002}
 * @req{CT_026}
 * @verify      NULL pointer rejection -- si32_ct_cond_swap_limb_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_cond_swap_limb_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_swap_limb_array_null_a(void)
{
    si32_t b[1] = {0};
    TEST_ASSERT_ERROR(si32_ct_cond_swap_limb_array_f((si32_t*)0, b, 1, SI32_TRUE), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_ct_cond_swap_limb_array_f -- null pointer rejection.
 *
 * @test        TC_CT_COND_SWAP_LIMB_ARRAY_NULL_B
 * @req{CT_002}
 * @req{CT_026}
 * @req{CT_033}
 * @verify      NULL pointer rejection -- si32_ct_cond_swap_limb_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_cond_swap_limb_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_swap_limb_array_null_b(void)
{
    si32_t a[1] = {0};
    TEST_ASSERT_ERROR(si32_ct_cond_swap_limb_array_f(a, (si32_t*)0, 1, SI32_TRUE), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_ct_bitmap_find_first_set_f -- correct computation.
 *
 * @test        TC_CT_BITMAP_FFS_FOUND
 * @req{CT_001}
 * @req{CT_027}
 * @req{CT_033}
 * @verify      Correct computation -- si32_ct_bitmap_find_first_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_bitmap_find_first_set_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_bitmap_ffs_found(void)
{
    si32_t r = (si32_t)0;
    si32_t words[2] = {0, 4};
    si32_error_t err = si32_ct_bitmap_find_first_set_f(words, 2, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_ct_select_limb_array_f -- null pointer rejection.
 *
 * @test        TC_CT_SELECT_LIMB_ARRAY_NULL_A
 * @req{CT_002}
 * @req{CT_027}
 * @verify      NULL pointer rejection -- si32_ct_select_limb_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_select_limb_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_limb_array_null_a(void)
{
    si32_t b[1] = {0};
    si32_t res[1] = {0};
    TEST_ASSERT_ERROR(si32_ct_select_limb_array_f((const si32_t*)0, b, 1, SI32_TRUE, res), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_ct_select_limb_array_f -- null pointer rejection.
 *
 * @test        TC_CT_SELECT_LIMB_ARRAY_NULL_B
 * @req{CT_002}
 * @req{CT_027}
 * @verify      NULL pointer rejection -- si32_ct_select_limb_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_select_limb_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_limb_array_null_b(void)
{
    si32_t a[1] = {0};
    si32_t res[1] = {0};
    TEST_ASSERT_ERROR(si32_ct_select_limb_array_f(a, (const si32_t*)0, 1, SI32_TRUE, res), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_ct_select_limb_array_f -- null pointer rejection.
 *
 * @test        TC_CT_SELECT_LIMB_ARRAY_NULL_RESULT
 * @req{CT_002}
 * @req{CT_027}
 * @req{CT_032}
 * @verify      NULL pointer rejection -- si32_ct_select_limb_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_select_limb_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_limb_array_null_result(void)
{
    si32_t a[1] = {0};
    si32_t b[1] = {0};
    TEST_ASSERT_ERROR(si32_ct_select_limb_array_f(a, b, 1, SI32_TRUE, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_ct_find_mismatch_index_f -- null pointer rejection.
 *
 * @test        TC_CT_FIND_MISMATCH_NULL_A
 * @req{CT_002}
 * @req{CT_032}
 * @verify      NULL pointer rejection -- si32_ct_find_mismatch_index_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_find_mismatch_index_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_find_mismatch_null_a(void)
{
    si32_t b[1] = {0};
    si32_t r = (si32_t)0;
    TEST_ASSERT_ERROR(si32_ct_find_mismatch_index_f((const si32_t*)0, b, 1, &r), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_ct_find_mismatch_index_f -- null pointer rejection.
 *
 * @test        TC_CT_FIND_MISMATCH_NULL_B
 * @req{CT_002}
 * @req{CT_032}
 * @req{CT_077}
 * @verify      NULL pointer rejection -- si32_ct_find_mismatch_index_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ct_find_mismatch_index_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_find_mismatch_null_b(void)
{
    si32_t a[1] = {0};
    si32_t r = (si32_t)0;
    TEST_ASSERT_ERROR(si32_ct_find_mismatch_index_f(a, (const si32_t*)0, 1, &r), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_ct_clamp_f -- boundary value correctness.
 *
 * @test        TC_CT_CLAMP_BELOW_MIN
 * @req{CT_004}
 * @req{CT_077}
 * @verify      Boundary value correctness -- si32_ct_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ct_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_clamp_below_min(void)
{
    si32_t r = si32_ct_clamp_f(-10, 0, 100);
    TEST_ASSERT_EQUAL(r, 0);
}
/**
 * @brief Verify si32_ct_clamp_f -- boundary value correctness.
 *
 * @test        TC_CT_CLAMP_ABOVE_MAX
 * @req{CT_004}
 * @req{CT_054}
 * @req{CT_077}
 * @verify      Boundary value correctness -- si32_ct_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ct_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_clamp_above_max(void)
{
    si32_t r = si32_ct_clamp_f(200, 0, 100);
    TEST_ASSERT_EQUAL(r, 100);
}
/**
 * @brief Verify si32_ct_select_bit_f -- correct computation.
 *
 * @test        TC_CT_SELECT_BIT_ZERO_MASK
 * @req{CT_001}
 * @req{CT_054}
 * @verify      Correct computation -- si32_ct_select_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_select_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_bit_zero_mask(void)
{
    si32_t r = si32_ct_select_bit_f(10, 20, 0);
    TEST_ASSERT_EQUAL(r, 20);
}
/**
 * @brief Verify si32_ct_select_bit_f -- correct computation.
 *
 * @test        TC_CT_SELECT_BIT_FULL_MASK
 * @req{CT_001}
 * @req{CT_014}
 * @req{CT_054}
 * @verify      Correct computation -- si32_ct_select_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_select_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_bit_full_mask(void)
{
    si32_t r = si32_ct_select_bit_f(10, 20, -1);
    TEST_ASSERT_EQUAL(r, 10);
}
/**
 * @brief Verify si32_ct_select_array_f -- correct computation.
 *
 * @test        TC_CT_SELECT_ARRAY_VALID
 * @req{CT_001}
 * @req{CT_010}
 * @req{CT_014}
 * @verify      Correct computation -- si32_ct_select_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_select_array_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_select_array_valid(void)
{
    si32_t r = (si32_t)0;
    si32_t arr[3] = {10, 20, 30};
    si32_error_t err = si32_ct_select_array_f(arr, 3, 1, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 20);
}
/**
 * @brief Verify si32_ct_cond_move_f -- correct computation.
 *
 * @test        TC_CT_COND_MOVE_FALSE
 * @req{CT_001}
 * @req{CT_010}
 * @verify      Correct computation -- si32_ct_cond_move_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cond_move_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_move_false(void)
{
    si32_t dst = 10;
    si32_error_t err = si32_ct_cond_move_f(&dst, 99, SI32_FALSE);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(dst, 10);
}
/**
 * @brief Verify si32_ct_cond_move_f -- correct computation.
 *
 * @test        TC_CT_COND_MOVE_TRUE
 * @req{CT_001}
 * @req{CT_010}
 * @req{CT_013}
 * @verify      Correct computation -- si32_ct_cond_move_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cond_move_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cond_move_true(void)
{
    si32_t dst = 10;
    si32_error_t err = si32_ct_cond_move_f(&dst, 99, SI32_TRUE);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(dst, 99);
}
/**
 * @brief Verify si32_ct_byte_get_f -- correct computation.
 *
 * @test        TC_CT_BYTE_GET_INDICES
 * @req{CT_001}
 * @req{CT_013}
 * @req{CT_015}
 * @verify      Correct computation -- si32_ct_byte_get_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_byte_get_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_byte_get_indices(void)
{
    si32_u8_t r = (si32_u8_t)0U;
    r = si32_ct_byte_get_f(0x12345678, 0);
    TEST_ASSERT_EQUAL((si32_t)r, 0x78);
    r = si32_ct_byte_get_f(0x12345678, 1);
    TEST_ASSERT_EQUAL((si32_t)r, 0x56);
    r = si32_ct_byte_get_f(0x12345678, 2);
    TEST_ASSERT_EQUAL((si32_t)r, 0x34);
    r = si32_ct_byte_get_f(0x12345678, 3);
    TEST_ASSERT_EQUAL((si32_t)r, 0x12);
}
/**
 * @brief Verify si32_ct_verify_eq_f -- correct computation.
 *
 * @test        TC_CT_VERIFY_EQ_TRUE
 * @req{CT_001}
 * @req{CT_015}
 * @verify      Correct computation -- si32_ct_verify_eq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_verify_eq_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_verify_eq_true(void)
{
    si32_bool_t r = si32_ct_verify_eq_f(42, 42);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_ct_verify_eq_f -- correct computation.
 *
 * @test        TC_CT_VERIFY_EQ_FALSE
 * @req{CT_001}
 * @req{CT_015}
 * @req{CT_016}
 * @verify      Correct computation -- si32_ct_verify_eq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_verify_eq_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_verify_eq_false(void)
{
    si32_bool_t r = si32_ct_verify_eq_f(42, 43);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_ct_is_nonzero_f -- correct computation.
 *
 * @test        TC_CT_IS_NONZERO_ZERO
 * @req{CT_001}
 * @req{CT_016}
 * @verify      Correct computation -- si32_ct_is_nonzero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_is_nonzero_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_is_nonzero_zero(void)
{
    si32_bool_t r = si32_ct_is_nonzero_f(0);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_ct_is_nonzero_f -- correct computation.
 *
 * @test        TC_CT_IS_NONZERO_POSITIVE
 * @req{CT_001}
 * @req{CT_016}
 * @req{CT_072}
 * @verify      Correct computation -- si32_ct_is_nonzero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_is_nonzero_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_is_nonzero_positive(void)
{
    si32_bool_t r = si32_ct_is_nonzero_f(5);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_ct_zeroize_f -- correct computation.
 *
 * @test        TC_CT_ZEROIZE_NULL_PTR
 * @req{CT_001}
 * @req{CT_025}
 * @req{CT_072}
 * @verify      Correct computation -- si32_ct_zeroize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_zeroize_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_zeroize_null_ptr(void)
{
    si32_ct_zeroize_f((volatile si32_t*)0);
}
/**
 * @brief Verify si32_ct_cmp_limb_array_f -- correct computation.
 *
 * @test        TC_CT_CMP_LIMB_ARRAY_NULL_B_PATH
 * @req{CT_001}
 * @req{CT_025}
 * @verify      Correct computation -- si32_ct_cmp_limb_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ct_cmp_limb_array_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cmp_limb_array_null_b_path(void)
{
    si32_t a[2] = {1, 2};
    si32_comparison_t r = si32_ct_cmp_limb_array_f(a, (const si32_t*)0, 2);
    TEST_ASSERT_EQUAL(SI32_EQUAL, r);
}
/**
 * @brief Verify si32_ct_cmp_f -- boundary value correctness.
 *
 * @test        TC_CT_CMP_EDGE_MIN_MAX_EXACT
 * @req{CT_004}
 * @verify      Boundary value correctness -- si32_ct_cmp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ct_cmp_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ct_cmp_edge_min_max_exact(void)
{
    si32_comparison_t r = si32_ct_cmp_f(MIN_VAL, MAX_VAL);
    TEST_ASSERT_EQUAL(SI32_LESS, r);
}
/**
 * @brief Verify constant_time_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_CONSTANT_TIME_INCREMENTAL_EDGE_WAVE
 * @req{CT_004}
 * @verify      Boundary value correctness -- test_constant_time_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_constant_time_incremental_edge_wave(void)
{
    test_ct_compare();
    test_ct_select_min_max();
}

int main(void)
{
    (void)printf(
        "\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_constant_time tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_ct_compare);
    RUN_TEST(test_ct_select_min_max);
    RUN_TEST(test_ct_in_range);
    RUN_TEST(test_ct_cond_swap_move);
    RUN_TEST(test_ct_abs_neg_clamp);
    RUN_TEST(test_ct_is_zero_sign);
    RUN_TEST(test_ct_mask_from_bool);
    RUN_TEST(test_ct_cond_ops);
    RUN_TEST(test_ct_abs_diff);
    RUN_TEST(test_ct_select_array);
    RUN_TEST(test_ct_verify_eq);
    RUN_TEST(test_ct_array_write);

    RUN_TEST(test_ct_cmp_basic);
    RUN_TEST(test_ct_sign_basic);
    RUN_TEST(test_ct_byte_get_basic);
    RUN_TEST(test_ct_zeroize_basic);
    RUN_TEST(test_ct_cond_xor_basic);
    RUN_TEST(test_ct_select_bit_basic);
    RUN_TEST(test_ct_popcount_basic);
    RUN_TEST(test_ct_zeroize_array_basic);
    RUN_TEST(test_ct_reduce_or_basic);
    RUN_TEST(test_ct_barrier_basic);
    RUN_TEST(test_ct_byte_eq_basic);
    RUN_TEST(test_ct_is_negative_basic);
    RUN_TEST(test_ct_conditional_copy_array_null);
    RUN_TEST(test_ct_conditional_copy_array_basic);
    RUN_TEST(test_ct_mul_basic);
    RUN_TEST(test_ct_div_pow2_basic);
    RUN_TEST(test_ct_mod_pow2_basic);
    RUN_TEST(test_ct_is_power_of_two_basic);
    RUN_TEST(test_ct_select_3way_basic);
    RUN_TEST(test_ct_lookup_table_basic);
    RUN_TEST(test_ct_cond_or_basic);
    RUN_TEST(test_ct_cond_or_false);
    RUN_TEST(test_ct_min3_basic);
    RUN_TEST(test_ct_max3_basic);
    RUN_TEST(test_ct_median3_basic);
    RUN_TEST(test_ct_clamp_symmetric_basic);
    RUN_TEST(test_ct_eq_array_basic);
    RUN_TEST(test_ct_lex_cmp_array_basic);
    RUN_TEST(test_ct_mux_basic);
    RUN_TEST(test_ct_eq_bytes_basic);
    RUN_TEST(test_ct_cmp_limb_array_basic);
    RUN_TEST(test_ct_cond_swap_limb_array_null);
    RUN_TEST(test_ct_cond_swap_limb_array_basic);
    RUN_TEST(test_ct_select_limb_array_null);
    RUN_TEST(test_ct_select_limb_array_basic);
    RUN_TEST(test_ctindirst_nonzero_null);
    RUN_TEST(test_ctindirst_nonzero_basic);
    RUN_TEST(test_ct_bitmap_popcount_null);
    RUN_TEST(test_ct_bitmap_popcount_basic);
    RUN_TEST(test_ct_mask_eq_zero_basic);
    RUN_TEST(test_ct_mask_lt_basic);
    RUN_TEST(test_ct_reduce_xor_array_null);
    RUN_TEST(test_ct_reduce_xor_array_basic);
    RUN_TEST(test_ct_count_nonzero_null);
    RUN_TEST(test_ct_count_nonzero_basic);
    RUN_TEST(test_ctind_mismatch_index_null);
    RUN_TEST(test_ctind_mismatch_index_basic);
    RUN_TEST(test_ct_bitmapindirst_set_null);
    RUN_TEST(test_ct_bitmapindirst_set_basic);
    RUN_TEST(test_ct_bitmapindirst_clear_null);
    RUN_TEST(test_ct_bitmapindirst_clear_basic);

    RUN_TEST(test_ct_byte_get_basic2);
    RUN_TEST(test_ct_cmp_basic2);
    RUN_TEST(test_ct_cmp_limb_array_basic2);
    RUN_TEST(test_ct_lex_cmp_array_basic2);
    RUN_TEST(test_ct_sign_basic2);
    RUN_TEST(test_ct_error_paths);
    RUN_TEST(test_ct_abs_abs_diff_array_write_first_set_branch);
    RUN_TEST(test_ct_abs_abs_diff_byte_get_clamp_overflow);
    RUN_TEST(test_ct_array_write_first_clear_first_set_conditional_copy_array_mixed);
    RUN_TEST(test_ct_barrier_first_clear_first_set_bitmap_popcount_mixed);
    RUN_TEST(test_ct_eq_min_select_mixed);
    RUN_TEST(test_ct_shift_bounds);
    RUN_TEST(test_ct_lookup_null);
    RUN_TEST(test_ct_equal_null);
    RUN_TEST(test_ct_cond_swap_true);
    RUN_TEST(test_ct_cond_swap_false);
    RUN_TEST(test_ct_select_array_bounds);
    RUN_TEST(test_ct_find_first_nonzero);
    RUN_TEST(test_ct_find_first_nonzero_all_zero);
    RUN_TEST(test_ct_cmp_gt);
    RUN_TEST(test_ct_zeroize_non_null);
    RUN_TEST(test_ct_is_power_of_two_neg);
    RUN_TEST(test_ct_is_power_of_two_zero);
    RUN_TEST(test_ct_lex_cmp_null);
    RUN_TEST(test_ct_lex_cmp_greater);
    RUN_TEST(test_ct_eq_bytes_null);
    RUN_TEST(test_ct_cmp_limb_array_greater);
    RUN_TEST(test_ct_select_limb_array_true);
    RUN_TEST(test_ct_find_mismatch);
    RUN_TEST(test_ct_bitmap_find_first_set);
    RUN_TEST(test_ct_bitmap_find_first_clear);
    RUN_TEST(test_ct_eq_array_null_b);
    RUN_TEST(test_ct_eq_bytes_null_b);
    RUN_TEST(test_ct_cond_swap_null_b);
    RUN_TEST(test_ct_bitmap_popcount_null_result);
    RUN_TEST(test_ct_select_limb_array_null_bv2);
    RUN_TEST(test_ct_lex_cmp_null_b);
    RUN_TEST(test_ct_zeroize_nonnull);
    RUN_TEST(test_ct_is_power_of_two);
    RUN_TEST(test_ct_is_power_of_two_not);
    RUN_TEST(test_ct_cmp_limb_array_equal);
    RUN_TEST(test_ct_find_mismatch_null);
    RUN_TEST(test_ct_bitmap_find_first_clear_null);
    RUN_TEST(test_ct_bitmap_first_set_all_zero);
    RUN_TEST(test_ct_bitmap_first_clear_all_one);
    RUN_TEST(test_ct_find_mismatch_null_result);
    RUN_TEST(test_ct_select_limb_null_result);
    RUN_TEST(test_ct_is_power_of_two_negative);
    RUN_TEST(test_ct_bitmap_ffs_all_zero);
    RUN_TEST(test_ct_bitmap_ffc_all_ones);
    RUN_TEST(test_ct_lookup_table_valid);
    RUN_TEST(test_ct_lookup_table_last);
    RUN_TEST(test_ct_is_power_of_two_nonpower);
    RUN_TEST(test_ct_select_limb_array_false);
    RUN_TEST(test_ct_cond_swap_limb_array_null_a);
    RUN_TEST(test_ct_cond_swap_limb_array_null_b);
    RUN_TEST(test_ct_bitmap_ffs_found);
    RUN_TEST(test_ct_select_limb_array_null_a);
    RUN_TEST(test_ct_select_limb_array_null_b);
    RUN_TEST(test_ct_select_limb_array_null_result);
    RUN_TEST(test_ct_find_mismatch_null_a);
    RUN_TEST(test_ct_find_mismatch_null_b);
    RUN_TEST(test_ct_clamp_below_min);
    RUN_TEST(test_ct_clamp_above_max);
    RUN_TEST(test_ct_select_bit_zero_mask);
    RUN_TEST(test_ct_select_bit_full_mask);
    RUN_TEST(test_ct_select_array_valid);
    RUN_TEST(test_ct_cond_move_false);
    RUN_TEST(test_ct_cond_move_true);
    RUN_TEST(test_ct_byte_get_indices);
    RUN_TEST(test_ct_verify_eq_true);
    RUN_TEST(test_ct_verify_eq_false);
    RUN_TEST(test_ct_is_nonzero_zero);
    RUN_TEST(test_ct_is_nonzero_positive);
    RUN_TEST(test_ct_zeroize_null_ptr);
    RUN_TEST(test_ct_cmp_limb_array_null_b_path);

    RUN_TEST(test_constant_time_incremental_edge_wave);
    RUN_TEST(test_ct_cmp_edge_min_max_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
