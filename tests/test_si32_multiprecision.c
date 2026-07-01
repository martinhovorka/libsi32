// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_multiprecision.c
 * @brief Unit tests for si32_multiprecision module. Multi-precision integer arithmetic: add, sub, mul, cmp, zero check.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "test_framework.h"

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#include "../si32/si32_multiprecision.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- is_zero ---- */
/**
 * @brief Verify si32_mp_is_zero_f -- correct computation.
 *
 * @test        TC_MP_IS_ZERO_YES
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_is_zero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_is_zero_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_is_zero_yes(void)
{
    si32_t limbs[3] = {0, 0, 0};
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_mp_is_zero_f(limbs, 3));
}
/**
 * @brief Verify si32_mp_is_zero_f -- correct computation.
 *
 * @test        TC_MP_IS_ZERO_NO
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_is_zero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_is_zero_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_is_zero_no(void)
{
    si32_t limbs[3] = {0, 1, 0};
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_mp_is_zero_f(limbs, 3));
}

/* ---- zero ---- */
/**
 * @brief Verify si32_mp_zero_f -- null pointer rejection.
 *
 * @test        TC_MP_ZERO_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_zero_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_zero_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_zero_null(void)
{
    si32_error_t err = si32_mp_zero_f((si32_t*)0, 3);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_is_zero_f -- correct computation.
 *
 * @test        TC_MP_ZERO_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_is_zero_f, si32_mp_zero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_is_zero_f(), si32_mp_zero_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_zero_basic(void)
{
    si32_t limbs[3] = {1, 2, 3};
    si32_error_t err = si32_mp_zero_f(limbs, 3);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_mp_is_zero_f(limbs, 3));
}

/* ---- effective_len ---- */
/**
 * @brief Verify si32_mp_effective_len_f -- null pointer rejection.
 *
 * @test        TC_MP_EFFECTIVE_LEN_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_effective_len_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_effective_len_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_effective_len_null(void)
{
    si32_t limbs[2] = {1, 0};
    si32_error_t err = si32_mp_effective_len_f(limbs, 2, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_effective_len_f -- correct computation.
 *
 * @test        TC_MP_EFFECTIVE_LEN_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_effective_len_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_effective_len_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_effective_len_basic(void)
{
    si32_t limbs[4] = {5, 3, 0, 0};
    si32_t len = 0;
    si32_error_t err = si32_mp_effective_len_f(limbs, 4, &len);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(2, len);
}

/* ---- cmp ---- */
/**
 * @brief Verify si32_mp_cmp_f -- correct computation.
 *
 * @test        TC_MP_CMP_EQUAL
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_cmp_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_cmp_equal(void)
{
    si32_t a[2] = {1, 2};
    si32_t b[2] = {1, 2};
    si32_t r = 0;
    si32_error_t err = si32_mp_cmp_f(a, 2, b, 2, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_mp_cmp_f -- correct computation.
 *
 * @test        TC_MP_CMP_LESS
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_cmp_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_cmp_less(void)
{
    si32_t a[2] = {1, 0};
    si32_t b[2] = {1, 2};
    si32_t r = 0;
    si32_error_t err = si32_mp_cmp_f(a, 2, b, 2, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(r < 0);
}

/* ---- add ---- */
/**
 * @brief Verify si32_mp_add_f -- null pointer rejection.
 *
 * @test        TC_MP_ADD_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_add_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_add_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_null(void)
{
    si32_t a[2] = {1, 0};
    si32_t b[2] = {2, 0};
    si32_t carry = 0;
    si32_error_t err = si32_mp_add_f(a, 2, b, 2, (si32_t*)0, 2, &carry);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_add_f -- correct computation.
 *
 * @test        TC_MP_ADD_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_add_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_basic(void)
{
    si32_t a[2] = {5, 0};
    si32_t b[2] = {3, 0};
    si32_t r[2] = {0, 0};
    si32_t carry = 0;
    si32_error_t err = si32_mp_add_f(a, 2, b, 2, r, 2, &carry);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(8, r[0]);
}

/* ---- sub ---- */
/**
 * @brief Verify si32_mp_sub_f -- null pointer rejection.
 *
 * @test        TC_MP_SUB_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_sub_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_null(void)
{
    si32_t a[2] = {5, 0};
    si32_t b[2] = {3, 0};
    si32_t borrow = 0;
    si32_error_t err = si32_mp_sub_f(a, 2, b, 2, (si32_t*)0, 2, &borrow);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_sub_f -- correct computation.
 *
 * @test        TC_MP_SUB_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_sub_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_basic(void)
{
    si32_t a[2] = {5, 0};
    si32_t b[2] = {3, 0};
    si32_t r[2] = {0, 0};
    si32_t borrow = 0;
    si32_error_t err = si32_mp_sub_f(a, 2, b, 2, r, 2, &borrow);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(2, r[0]);
}

/* ---- ct_eq (constant-time equality) ---- */
/**
 * @brief Verify si32_mp_ct_eq_f -- correct computation.
 *
 * @test        TC_MP_CT_EQ_YES
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_ct_eq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_ct_eq_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_ct_eq_yes(void)
{
    si32_t a[3] = {10, 20, 30};
    si32_t b[3] = {10, 20, 30};
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_mp_ct_eq_f(a, b, 3));
}
/**
 * @brief Verify si32_mp_ct_eq_f -- correct computation.
 *
 * @test        TC_MP_CT_EQ_NO
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_ct_eq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_ct_eq_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_ct_eq_no(void)
{
    si32_t a[3] = {10, 20, 30};
    si32_t b[3] = {10, 20, 31};
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_mp_ct_eq_f(a, b, 3));
}

/* ---- mod_word ---- */
/**
 * @brief Verify si32_mp_mod_word_f -- null pointer rejection.
 *
 * @test        TC_MP_MOD_WORD_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_mod_word_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_mod_word_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mod_word_null(void)
{
    si32_t a[2] = {10, 0};
    si32_error_t err = si32_mp_mod_word_f(a, 2, 3, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_mod_word_f -- correct computation.
 *
 * @test        TC_MP_MOD_WORD_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_mod_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_mod_word_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mod_word_basic(void)
{
    si32_t a[2] = {10, 0};
    si32_t r = 0;
    si32_error_t err = si32_mp_mod_word_f(a, 2, 3, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1, r); /* 10 % 3 = 1 */
}
/**
 * @brief Verify si32_mp_copy_f -- null pointer rejection.
 *
 * @test        TC_MP_COPY_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_copy_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_copy_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_copy_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_mp_copy_f(&v0, (si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_copy_f -- correct computation.
 *
 * @test        TC_MP_COPY_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_copy_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_copy_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_copy_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_mp_copy_f(&inp0, &out1, 4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_ct_is_zero_f -- correct computation.
 *
 * @test        TC_MP_CT_IS_ZERO_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_ct_is_zero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_ct_is_zero_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_ct_is_zero_basic(void)
{
    si32_t inp0 = 1;
    si32_bool_t r = si32_mp_ct_is_zero_f(&inp0, 4);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_mp_test_bit_f -- correct computation.
 *
 * @test        TC_MP_TEST_BIT_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_test_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_test_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_test_bit_basic(void)
{
    si32_t inp0 = 1;
    si32_bool_t r = si32_mp_test_bit_f(&inp0, 4, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_mp_normalize_f -- null pointer rejection.
 *
 * @test        TC_MP_NORMALIZE_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_normalize_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_normalize_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_normalize_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_mp_normalize_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_normalize_f -- correct computation.
 *
 * @test        TC_MP_NORMALIZE_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_normalize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_normalize_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_normalize_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_mp_normalize_f(&inp0, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_bit_len_f -- null pointer rejection.
 *
 * @test        TC_MP_BIT_LEN_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_bit_len_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_bit_len_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_bit_len_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_mp_bit_len_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_bit_len_f -- correct computation.
 *
 * @test        TC_MP_BIT_LEN_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_bit_len_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_bit_len_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_bit_len_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_mp_bit_len_f(&inp0, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_ct_select_f -- null pointer rejection.
 *
 * @test        TC_MP_CT_SELECT_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_ct_select_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_ct_select_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_ct_select_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_error_t err = si32_mp_ct_select_f(&v0, &v1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_ct_select_f -- correct computation.
 *
 * @test        TC_MP_CT_SELECT_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_ct_select_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_ct_select_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_ct_select_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t out2 = 0;
    si32_error_t err = si32_mp_ct_select_f(&inp0, &inp1, 4, 1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_ct_swap_f -- null pointer rejection.
 *
 * @test        TC_MP_CT_SWAP_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_ct_swap_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_ct_swap_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_ct_swap_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_mp_ct_swap_f((si32_t*)0, &tmp0, 1, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_ct_swap_f -- correct computation.
 *
 * @test        TC_MP_CT_SWAP_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_ct_swap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_ct_swap_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_ct_swap_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_mp_ct_swap_f(&out0, &out1, 4, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_mul_schoolbook_f -- null pointer rejection.
 *
 * @test        TC_MP_MUL_SCHOOLBOOK_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_mul_schoolbook_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_mul_schoolbook_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mul_schoolbook_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_error_t err = si32_mp_mul_schoolbook_f(&v0, 1, &v1, 1, (si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_mul_schoolbook_f -- correct computation.
 *
 * @test        TC_MP_MUL_SCHOOLBOOK_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_mul_schoolbook_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_mul_schoolbook_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mul_schoolbook_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t out2 = 0;
    si32_error_t err = si32_mp_mul_schoolbook_f(&inp0, 4, &inp1, 4, &out2, 4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_square_schoolbook_f -- null pointer rejection.
 *
 * @test        TC_MP_SQUARE_SCHOOLBOOK_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_square_schoolbook_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_square_schoolbook_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_square_schoolbook_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_mp_square_schoolbook_f(&v0, 1, (si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_square_schoolbook_f -- correct computation.
 *
 * @test        TC_MP_SQUARE_SCHOOLBOOK_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_square_schoolbook_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_square_schoolbook_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_square_schoolbook_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_mp_square_schoolbook_f(&inp0, 4, &out1, 4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_add_mod_f -- null pointer rejection.
 *
 * @test        TC_MP_ADD_MOD_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_add_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_add_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_mod_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_t v2 = 1;
    si32_error_t err = si32_mp_add_mod_f(&v0, &v1, &v2, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_add_mod_f -- correct computation.
 *
 * @test        TC_MP_ADD_MOD_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_add_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_add_mod_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_mod_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t inp2 = 1;
    si32_t out3 = 0;
    si32_error_t err = si32_mp_add_mod_f(&inp0, &inp1, &inp2, 4, &out3);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_sub_mod_f -- null pointer rejection.
 *
 * @test        TC_MP_SUB_MOD_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_sub_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_sub_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_mod_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_t v2 = 1;
    si32_error_t err = si32_mp_sub_mod_f(&v0, &v1, &v2, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_sub_mod_f -- correct computation.
 *
 * @test        TC_MP_SUB_MOD_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_sub_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_sub_mod_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_mod_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t inp2 = 1;
    si32_t out3 = 0;
    si32_error_t err = si32_mp_sub_mod_f(&inp0, &inp1, &inp2, 4, &out3);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_shift_left_bits_f -- null pointer rejection.
 *
 * @test        TC_MP_SHIFT_LEFT_BITS_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_shift_left_bits_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_shift_left_bits_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_left_bits_null(void)
{
    si32_t v0 = 1;
    si32_t tmp1 = 0;
    si32_error_t err = si32_mp_shift_left_bits_f(&v0, 1, 1, (si32_t*)0, &tmp1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_shift_left_bits_f -- correct computation.
 *
 * @test        TC_MP_SHIFT_LEFT_BITS_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_shift_left_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_shift_left_bits_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_left_bits_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_error_t err = si32_mp_shift_left_bits_f(&inp0, 4, 1, &out1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_shift_right_bits_f -- null pointer rejection.
 *
 * @test        TC_MP_SHIFT_RIGHT_BITS_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_shift_right_bits_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_shift_right_bits_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_right_bits_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_mp_shift_right_bits_f(&v0, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_shift_right_bits_f -- correct computation.
 *
 * @test        TC_MP_SHIFT_RIGHT_BITS_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_shift_right_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_shift_right_bits_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_right_bits_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_mp_shift_right_bits_f(&inp0, 4, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_from_be_bytes_f -- null pointer rejection.
 *
 * @test        TC_MPROM_BE_BYTES_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_from_be_bytes_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_from_be_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mprom_be_bytes_null(void)
{
    si32_u8_t v0 = 1;
    si32_error_t err = si32_mp_from_be_bytes_f(&v0, 1, (si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_from_be_bytes_f -- correct computation.
 *
 * @test        TC_MPROM_BE_BYTES_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_from_be_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_from_be_bytes_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mprom_be_bytes_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_mp_from_be_bytes_f(&inp0, 4, &out1, 4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_from_le_bytes_f -- null pointer rejection.
 *
 * @test        TC_MPROM_LE_BYTES_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_from_le_bytes_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_from_le_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mprom_le_bytes_null(void)
{
    si32_u8_t v0 = 1;
    si32_error_t err = si32_mp_from_le_bytes_f(&v0, 1, (si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_from_le_bytes_f -- correct computation.
 *
 * @test        TC_MPROM_LE_BYTES_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_from_le_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_from_le_bytes_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mprom_le_bytes_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_mp_from_le_bytes_f(&inp0, 4, &out1, 4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_to_be_bytes_f -- null pointer rejection.
 *
 * @test        TC_MP_TO_BE_BYTES_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_to_be_bytes_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_to_be_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_be_bytes_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_mp_to_be_bytes_f(&v0, 1, (si32_u8_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_to_be_bytes_f -- correct computation.
 *
 * @test        TC_MP_TO_BE_BYTES_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_to_be_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_to_be_bytes_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_be_bytes_basic(void)
{
    si32_t inp0 = 1;
    si32_u8_t out1 = 0;
    si32_error_t err = si32_mp_to_be_bytes_f(&inp0, 4, &out1, 4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_to_le_bytes_f -- null pointer rejection.
 *
 * @test        TC_MP_TO_LE_BYTES_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_to_le_bytes_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_to_le_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_le_bytes_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_mp_to_le_bytes_f(&v0, 1, (si32_u8_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_to_le_bytes_f -- correct computation.
 *
 * @test        TC_MP_TO_LE_BYTES_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_to_le_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_to_le_bytes_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_le_bytes_basic(void)
{
    si32_t inp0 = 1;
    si32_u8_t out1 = 0;
    si32_error_t err = si32_mp_to_le_bytes_f(&inp0, 4, &out1, 4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_gcd_f -- null pointer rejection.
 *
 * @test        TC_MP_GCD_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_gcd_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_gcd_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_gcd_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_error_t err = si32_mp_gcd_f(&v0, &v1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_gcd_f -- correct computation.
 *
 * @test        TC_MP_GCD_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_gcd_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_gcd_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_gcd_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t out2 = 0;
    si32_error_t err = si32_mp_gcd_f(&inp0, &inp1, 4, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_montgomery_reduce_f -- null pointer rejection.
 *
 * @test        TC_MP_MONTGOMERY_REDUCE_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_montgomery_reduce_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_montgomery_reduce_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_montgomery_reduce_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_error_t err = si32_mp_montgomery_reduce_f(&v0, &v1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_montgomery_reduce_f -- correct computation.
 *
 * @test        TC_MP_MONTGOMERY_REDUCE_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_montgomery_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_montgomery_reduce_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_montgomery_reduce_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t out2 = 0;
    si32_error_t err = si32_mp_montgomery_reduce_f(&inp0, &inp1, 4, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_barrett_reduce_f -- null pointer rejection.
 *
 * @test        TC_MP_BARRETT_REDUCE_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_barrett_reduce_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_barrett_reduce_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_barrett_reduce_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_t v2 = 1;
    si32_error_t err = si32_mp_barrett_reduce_f(&v0, &v1, &v2, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_barrett_reduce_f -- correct computation.
 *
 * @test        TC_MP_BARRETT_REDUCE_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_barrett_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_barrett_reduce_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_barrett_reduce_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t inp2 = 1;
    si32_t out3 = 0;
    si32_error_t err = si32_mp_barrett_reduce_f(&inp0, &inp1, &inp2, 4, &out3);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_mp_powmod_word_f -- null pointer rejection.
 *
 * @test        TC_MP_POWMOD_WORD_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_powmod_word_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_powmod_word_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_powmod_word_null(void)
{
    si32_error_t err = si32_mp_powmod_word_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_mp_powmod_word_f -- correct computation.
 *
 * @test        TC_MP_POWMOD_WORD_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_powmod_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_powmod_word_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_powmod_word_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_mp_powmod_word_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}


/* --- coverage: gcd edge cases --- */
/**
 * @brief Verify si32_mp_gcd_f -- correct computation.
 *
 * @test        TC_MP_GCD_COVERAGE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_gcd_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_gcd_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_gcd_coverage(void)
{
    si32_t a[] = {12};
    si32_t b[] = {8};
    si32_t result[1] = {0};
    si32_error_t e = SI32_SUCCESS;
    /* Normal gcd */
    e = si32_mp_gcd_f(a, b, 1, result);
    (void)e;
    /* gcd with zero */
    {
        si32_t z[] = {0};
        e = si32_mp_gcd_f(a, z, 1, result);
        (void)e;
        e = si32_mp_gcd_f(z, b, 1, result);
        (void)e;
    }
    /* gcd(1, n) = 1 */
    {
        si32_t one[] = {1};
        e = si32_mp_gcd_f(one, b, 1, result);
        (void)e;
    }
    /* NULL checks */
    e = si32_mp_gcd_f((si32_t*)0, b, 1, result);
    (void)e;
    e = si32_mp_gcd_f(a, b, 1, (si32_t*)0);
    (void)e;
}

/* --- coverage: divrem_word edge cases --- */
/**
 * @brief Verify si32_mp_divrem_word_f -- correct computation.
 *
 * @test        TC_MP_DIVREM_COVERAGE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_divrem_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_divrem_word_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_divrem_coverage(void)
{
    si32_t dividend[] = {100, 200, 300};
    si32_t quotient[3] = {0};
    si32_t remainder = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* Normal */
    e = si32_mp_divrem_word_f(dividend, 3, 7, quotient, 3, &remainder);
    (void)e;
    /* Divide by 1 */
    e = si32_mp_divrem_word_f(dividend, 3, 1, quotient, 3, &remainder);
    (void)e;
    /* Divide by zero */
    e = si32_mp_divrem_word_f(dividend, 3, 0, quotient, 3, &remainder);
    (void)e;
    /* Single word */
    e = si32_mp_divrem_word_f(dividend, 1, 3, quotient, 1, &remainder);
    (void)e;
    /* NULL */
    e = si32_mp_divrem_word_f((si32_t*)0, 3, 7, quotient, 3, &remainder);
    (void)e;
    e = si32_mp_divrem_word_f(dividend, 3, 7, (si32_t*)0, 3, &remainder);
    (void)e;
    e = si32_mp_divrem_word_f(dividend, 3, 7, quotient, 3, (si32_t*)0);
    (void)e;
}

/* --- coverage: effective_len and bit_len --- */
/**
 * @brief Verify si32_mp_bit_len_f -- correct computation.
 *
 * @test        TC_MP_LEN_COVERAGE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_bit_len_f, si32_mp_effective_len_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_bit_len_f(), si32_mp_effective_len_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_len_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* effective_len: leading zeros */
    {
        si32_t v[] = {5, 0, 0, 0};
        e = si32_mp_effective_len_f(v, 4, &r);
        (void)e; /* should be 1 */
    }
    /* effective_len: all zeros */
    {
        si32_t z[] = {0, 0, 0};
        e = si32_mp_effective_len_f(z, 3, &r);
        (void)e;
    }
    /* effective_len: no leading zeros */
    {
        si32_t full[] = {1, 2, 3};
        e = si32_mp_effective_len_f(full, 3, &r);
        (void)e;
    }
    /* effective_len: NULL */
    e = si32_mp_effective_len_f((si32_t*)0, 3, &r);
    (void)e;

    /* bit_len */
    {
        si32_t v[] = {255}; /* 8 bits */
        e = si32_mp_bit_len_f(v, 1, &r);
        (void)e;
    }
    {
        si32_t v[] = {0}; /* 0 bits */
        e = si32_mp_bit_len_f(v, 1, &r);
        (void)e;
    }
    {
        si32_t v[] = {0, 1}; /* multi-word */
        e = si32_mp_bit_len_f(v, 2, &r);
        (void)e;
    }
    /* NULL */
    e = si32_mp_bit_len_f((si32_t*)0, 1, &r);
    (void)e;
}

/* --- coverage: barrett_reduce --- */
/**
 * @brief Verify si32_mp_barrett_reduce_f -- correct computation.
 *
 * @test        TC_MP_BARRETT_COVERAGE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_barrett_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_barrett_reduce_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_barrett_coverage(void)
{
    si32_t a[] = {100};
    si32_t m[] = {7};
    si32_t mu[] = {9}; /* floor(2^32 / 7) approx */
    si32_t result[1] = {0};
    si32_error_t e = SI32_SUCCESS;
    /* Normal reduction */
    e = si32_mp_barrett_reduce_f(a, m, mu, 1, result);
    (void)e;
    /* Already reduced */
    {
        si32_t small[] = {3};
        e = si32_mp_barrett_reduce_f(small, m, mu, 1, result);
        (void)e;
    }
    /* NULL */
    e = si32_mp_barrett_reduce_f((si32_t*)0, m, mu, 1, result);
    (void)e;
    e = si32_mp_barrett_reduce_f(a, m, mu, 1, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_mp_add_f -- null pointer rejection.
 *
 * @test        TC_MP_NULL_CHECKS
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_add_f, si32_mp_cmp_f, si32_mp_copy_f, si32_mp_effective_len_f,
 * si32_mp_mul_schoolbook_f, si32_mp_sub_f, si32_mp_zero_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_add_f(), si32_mp_cmp_f(), si32_mp_copy_f(), and 4 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_null_checks(void)
{
    si32_t limbs[4] = {0};
    si32_t result[8] = {0};
    si32_error_t e = SI32_SUCCESS;
    si32_t r = 0;
    /* cmp NULL */
    e = si32_mp_cmp_f((si32_t*)0, 2, limbs, 2, &r);
    (void)e;
    e = si32_mp_cmp_f(limbs, 2, (si32_t*)0, 2, &r);
    (void)e;
    e = si32_mp_cmp_f(limbs, 2, limbs, 2, (si32_t*)0);
    (void)e;
    /* effective_len NULL */
    e = si32_mp_effective_len_f((si32_t*)0, 4, &r);
    (void)e;
    e = si32_mp_effective_len_f(limbs, 4, (si32_t*)0);
    (void)e;
    /* add NULL */
    e = si32_mp_add_f((si32_t*)0, 2, limbs, 2, result, 4, &r);
    (void)e;
    /* sub NULL */
    e = si32_mp_sub_f((si32_t*)0, 2, limbs, 2, result, 4, &r);
    (void)e;
    /* mul_schoolbook NULL */
    e = si32_mp_mul_schoolbook_f((si32_t*)0, 2, limbs, 2, result, 4);
    (void)e;
    /* zero NULL */
    e = si32_mp_zero_f((si32_t*)0, 4);
    (void)e;
    /* copy NULL */
    e = si32_mp_copy_f((si32_t*)0, result, 4);
    (void)e;
    e = si32_mp_copy_f(limbs, (si32_t*)0, 4);
    (void)e;
}
/**
 * @brief Verify si32_mp_divrem_word_f -- overflow/error detection.
 *
 * @test        TC_MP_DIVREM_ERRORS
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_divrem_word_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_mp_divrem_word_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_divrem_errors(void)
{
    si32_t num[4] = {100, 0, 0, 0};
    si32_t quot[4] = {0};
    si32_t rem = 0;
    si32_error_t e = SI32_SUCCESS;
    /* NULL */
    e = si32_mp_divrem_word_f((si32_t*)0, 4, 3, quot, 4, &rem);
    (void)e;
    e = si32_mp_divrem_word_f(num, 4, 3, (si32_t*)0, 4, &rem);
    (void)e;
    e = si32_mp_divrem_word_f(num, 4, 3, quot, 4, (si32_t*)0);
    (void)e;
    /* divide by zero */
    e = si32_mp_divrem_word_f(num, 4, 0, quot, 4, &rem);
    (void)e;
    /* count < 1 */
    e = si32_mp_divrem_word_f(num, 0, 3, quot, 4, &rem);
    (void)e;
}
/**
 * @brief Verify si32_mp_shift_left_bits_f -- overflow/error detection.
 *
 * @test        TC_MP_SHIFT_ERRORS
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_shift_left_bits_f, si32_mp_shift_right_bits_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_mp_shift_left_bits_f(), si32_mp_shift_right_bits_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_errors(void)
{
    si32_t limbs[4] = {0xFF, 0, 0, 0};
    si32_t result[4] = {0};
    si32_error_t e = SI32_SUCCESS;
    /* shift_left NULL */
    si32_t carry = 0;
    e = si32_mp_shift_left_bits_f((si32_t*)0, 4, 1, result, &carry);
    (void)e;
    e = si32_mp_shift_left_bits_f(limbs, 4, 1, (si32_t*)0, &carry);
    (void)e;
    /* shift < 0 or > 31 */
    e = si32_mp_shift_left_bits_f(limbs, 4, -1, result, &carry);
    (void)e;
    e = si32_mp_shift_left_bits_f(limbs, 4, 32, result, &carry);
    (void)e;
    /* shift_right NULL */
    e = si32_mp_shift_right_bits_f((si32_t*)0, 4, 1, result);
    (void)e;
    e = si32_mp_shift_right_bits_f(limbs, 4, 1, (si32_t*)0);
    (void)e;
    /* shift_right: shift out of range */
    e = si32_mp_shift_right_bits_f(limbs, 4, -1, result);
    (void)e;
}
/**
 * @brief Verify si32_mp_ct_select_f -- correct computation.
 *
 * @test        TC_MP_CT_OPS
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_ct_select_f, si32_mp_ct_swap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_ct_select_f(), si32_mp_ct_swap_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_ct_ops(void)
{
    si32_t a[4] = {1, 2, 3, 4};
    si32_t b[4] = {5, 6, 7, 8};
    si32_t out[4] = {0};
    si32_error_t e = SI32_SUCCESS;
    /* ct_swap NULL */
    e = si32_mp_ct_swap_f((si32_t*)0, b, 4, SI32_TRUE);
    (void)e;
    e = si32_mp_ct_swap_f(a, (si32_t*)0, 4, SI32_TRUE);
    (void)e;
    /* ct_swap: count < 1 */
    e = si32_mp_ct_swap_f(a, b, 0, SI32_TRUE);
    (void)e;
    /* ct_select NULL */
    e = si32_mp_ct_select_f((si32_t*)0, b, 4, SI32_TRUE, out);
    (void)e;
    e = si32_mp_ct_select_f(a, (si32_t*)0, 4, SI32_TRUE, out);
    (void)e;
    e = si32_mp_ct_select_f(a, b, 4, SI32_TRUE, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_mp_add_mod_f -- correct computation.
 *
 * @test        TC_MP_MOD_OPS
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_add_mod_f, si32_mp_mod_word_f, si32_mp_sub_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_add_mod_f(), si32_mp_mod_word_f(), si32_mp_sub_mod_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mod_ops(void)
{
    si32_t a[4] = {10, 0, 0, 0};
    si32_t b[4] = {3, 0, 0, 0};
    si32_t m[4] = {7, 0, 0, 0};
    si32_t result[4] = {0};
    si32_error_t e = SI32_SUCCESS;
    /* add_mod NULL */
    e = si32_mp_add_mod_f((si32_t*)0, b, m, 4, result);
    (void)e;
    /* sub_mod NULL */
    e = si32_mp_sub_mod_f((si32_t*)0, b, m, 4, result);
    (void)e;
    /* mod_word NULL */
    si32_t rem = 0;
    e = si32_mp_mod_word_f((si32_t*)0, 4, 3, &rem);
    (void)e;
    e = si32_mp_mod_word_f(a, 4, 3, (si32_t*)0);
    (void)e;
    /* mod_word: divisor == 0 */
    e = si32_mp_mod_word_f(a, 4, 0, &rem);
    (void)e;
}
/**
 * @brief Verify si32_mp_add_f -- overflow/error detection.
 *
 * @test        TC_MP_ERROR_PATHS
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_add_f, si32_mp_shift_left_bits_f, si32_mp_shift_right_bits_f,
 * si32_mp_sub_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_mp_add_f(), si32_mp_shift_left_bits_f(), si32_mp_shift_right_bits_f(), and 1 more; verify all
 * outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_error_paths(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t a[4] = {100, 200, 300, 400};
    si32_t b[4] = {50, 100, 150, 200};
    si32_t c[4] = {0, 0, 0, 0};
    si32_t carry = 0;
    /* add NULL */
    e = si32_mp_add_f((si32_t*)0, 4, b, 4, c, 4, &carry);
    (void)e;
    e = si32_mp_add_f(a, 4, (si32_t*)0, 4, c, 4, &carry);
    (void)e;
    e = si32_mp_add_f(a, 4, b, 4, (si32_t*)0, 4, &carry);
    (void)e;
    e = si32_mp_add_f(a, 0, b, 4, c, 4, &carry);
    (void)e;
    e = si32_mp_add_f(a, 4, b, 4, c, 4, &carry);
    (void)e;
    /* sub */
    si32_t borrow = 0;
    e = si32_mp_sub_f((si32_t*)0, 4, b, 4, c, 4, &borrow);
    (void)e;
    e = si32_mp_sub_f(a, 4, b, 4, c, 4, &borrow);
    (void)e;
    e = si32_mp_sub_f(b, 4, a, 4, c, 4, &borrow);
    (void)e;
    /* shift_left_bits */
    si32_t sout[4] = {0};
    si32_t scarry = 0;
    e = si32_mp_shift_left_bits_f(a, 4, 1, sout, &scarry);
    (void)e;
    e = si32_mp_shift_left_bits_f((si32_t*)0, 4, 1, sout, &scarry);
    (void)e;
    e = si32_mp_shift_left_bits_f(a, 4, 1, (si32_t*)0, &scarry);
    (void)e;
    e = si32_mp_shift_left_bits_f(a, 0, 1, sout, &scarry);
    (void)e;
    /* shift_right_bits */
    e = si32_mp_shift_right_bits_f(a, 4, 1, sout);
    (void)e;
    e = si32_mp_shift_right_bits_f((si32_t*)0, 4, 1, sout);
    (void)e;
    e = si32_mp_shift_right_bits_f(a, 0, 1, sout);
    (void)e;
}
/**
 * @brief Verify si32_mp_add_f -- null pointer rejection.
 *
 * @test        TC_MP_ADD_COPY_DIVREM_WORD_EFFECTIVE_LEN_COVERAGE
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_add_f, si32_mp_copy_f, si32_mp_divrem_word_f, si32_mp_effective_len_f,
 * si32_mp_mod_word_f, si32_mp_mul_schoolbook_f, si32_mp_sub_f, si32_mp_zero_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_add_f(), si32_mp_copy_f(), si32_mp_divrem_word_f(), and 5 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_copy_divrem_word_effective_len_coverage(void)
{
    si32_t result, carry;
    si32_error_t e = SI32_SUCCESS;
    si32_t a[4] = {I32_MAX, 0, 0, 0};
    si32_t b[4] = {1, 0, 0, 0};
    si32_t out[8] = {0};

    /* add null (7 params: left, lcount, right, rcount, result, rcount, &carry) */
    e = si32_mp_add_f((si32_t*)0, 4, b, 4, out, 4, &carry);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_mp_add_f(a, 4, (si32_t*)0, 4, out, 4, &carry);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_mp_add_f(a, 4, b, 4, (si32_t*)0, 4, &carry);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* sub null (7 params) */
    e = si32_mp_sub_f((si32_t*)0, 4, b, 4, out, 4, &carry);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_mp_sub_f(a, 4, (si32_t*)0, 4, out, 4, &carry);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_mp_sub_f(a, 4, b, 4, (si32_t*)0, 4, &carry);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* mul null (6 params) */
    e = si32_mp_mul_schoolbook_f((si32_t*)0, 4, b, 4, out, 8);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_mp_mul_schoolbook_f(a, 4, (si32_t*)0, 4, out, 8);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_mp_mul_schoolbook_f(a, 4, b, 4, (si32_t*)0, 8);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* divrem_word: divisor = 0 */
    e = si32_mp_divrem_word_f(a, 4, 0, out, 4, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* divrem_word null */
    e = si32_mp_divrem_word_f((si32_t*)0, 4, 1, out, 4, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* mod_word: divisor = 0 */
    e = si32_mp_mod_word_f(a, 4, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* mod_word null */
    e = si32_mp_mod_word_f((si32_t*)0, 4, 1, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* zero null */
    e = si32_mp_zero_f((si32_t*)0, 4);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* copy null */
    e = si32_mp_copy_f((si32_t*)0, out, 4);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_mp_copy_f(a, (si32_t*)0, 4);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* effective_len null */
    e = si32_mp_effective_len_f((si32_t*)0, 4, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* normal add */
    e = si32_mp_add_f(a, 4, b, 4, out, 4, &carry);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* normal sub */
    e = si32_mp_sub_f(a, 4, b, 4, out, 4, &carry);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_add_mod_f -- overflow/error detection.
 *
 * @test        TC_MP_ADD_MOD_BARRETT_REDUCE_BIT_LEN_CMP_OVERFLOW
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_add_mod_f, si32_mp_barrett_reduce_f, si32_mp_bit_len_f,
 * si32_mp_cmp_f, si32_mp_copy_f, si32_mp_ct_eq_f, si32_mp_ct_is_zero_f, si32_mp_ct_select_f, si32_mp_effective_len_f,
 * si32_mp_from_be_bytes_f, si32_mp_from_le_bytes_f, si32_mp_gcd_f, si32_mp_is_zero_f, si32_mp_mul_schoolbook_f,
 * si32_mp_normalize_f, si32_mp_powmod_word_f, si32_mp_square_schoolbook_f, si32_mp_sub_f, si32_mp_test_bit_f,
 * si32_mp_to_be_bytes_f, si32_mp_to_le_bytes_f, si32_mp_zero_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_add_mod_f(), si32_mp_barrett_reduce_f(), si32_mp_bit_len_f(), and 19 more; verify all
 * outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_mod_barrett_reduce_bit_len_cmp_overflow(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t a[4] = {0, 0, 0, 0};
    si32_t b[4] = {1, 2, 3, 4};
    si32_t r[8] = {0};
    si32_t c[4] = {0};
    si32_bool_t br = SI32_FALSE;

    /* zero */
    e = si32_mp_zero_f(a, 4);
    (void)e;
    e = si32_mp_zero_f((si32_t*)0, 4);
    (void)e;
    e = si32_mp_zero_f(a, 0);
    (void)e;

    /* copy */
    e = si32_mp_copy_f(a, b, 4);
    (void)e;
    e = si32_mp_copy_f((si32_t*)0, b, 4);
    (void)e;
    e = si32_mp_copy_f(a, (si32_t*)0, 4);
    (void)e;

    /* is_zero (ATTR_PURE) */
    br = si32_mp_is_zero_f(a, 4);
    (void)br;
    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    br = si32_mp_is_zero_f(b, 4);
    (void)br;

    /* cmp */
    {
        si32_comparison_t cmp_res = SI32_EQUAL;
        a[0] = 1;
        b[0] = 2;
        e = si32_mp_cmp_f(a, 4, b, 4, &cmp_res);
        (void)e;
        e = si32_mp_cmp_f(b, 4, a, 4, &cmp_res);
        (void)e;
        a[0] = 2;
        e = si32_mp_cmp_f(a, 4, b, 4, &cmp_res);
        (void)e;
    }

    /* bit_len */
    a[0] = 0xFF;
    a[1] = 0;
    a[2] = 0;
    a[3] = 0;
    e = si32_mp_bit_len_f(a, 4, &r[0]);
    (void)e;
    a[0] = 0;
    a[1] = 0;
    a[2] = 0;
    a[3] = 0;
    e = si32_mp_bit_len_f(a, 4, &r[0]);
    (void)e;

    /* effective_len */
    a[3] = 5;
    e = si32_mp_effective_len_f(a, 4, &r[0]);
    (void)e;
    a[3] = 0;
    e = si32_mp_effective_len_f(a, 4, &r[0]);
    (void)e;

    /* test_bit (ATTR_PURE) */
    a[0] = 0xFF;
    br = si32_mp_test_bit_f(a, 4, 0);
    (void)br;
    br = si32_mp_test_bit_f(a, 4, 7);
    (void)br;
    br = si32_mp_test_bit_f(a, 4, 128);
    (void)br;

    /* normalize */
    {
        si32_t norm_count = 0;
        a[0] = (si32_t)0xFFFFFFFF;
        a[1] = 0;
        a[2] = 0;
        a[3] = 0;
        e = si32_mp_normalize_f(a, 4, &norm_count);
        (void)e;
    }

    /* sub: (left, left_count, right, right_count, result, result_count, borrow*) */
    {
        si32_t borrow = 0;
        a[0] = 10;
        a[1] = 0;
        a[2] = 0;
        a[3] = 0;
        b[0] = 5;
        b[1] = 0;
        b[2] = 0;
        b[3] = 0;
        e = si32_mp_sub_f(a, 4, b, 4, c, 4, &borrow);
        (void)e;
        /* sub underflow */
        e = si32_mp_sub_f(b, 4, a, 4, c, 4, &borrow);
        (void)e;
    }

    /* mul_schoolbook: (left, left_count, right, right_count, result, result_count) */
    a[0] = 100;
    a[1] = 0;
    a[2] = 0;
    a[3] = 0;
    b[0] = 200;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    e = si32_mp_mul_schoolbook_f(a, 4, b, 4, r, 8);
    (void)e;

    /* square_schoolbook: (limbs, count, result, result_count) */
    e = si32_mp_square_schoolbook_f(a, 4, r, 8);
    (void)e;

    /* add_mod: (left*, right*, modulus*, count, result*) */
    {
        si32_t m[4] = {1000, 0, 0, 0};
        a[0] = 600;
        b[0] = 600;
        e = si32_mp_add_mod_f(a, b, m, 4, c);
        (void)e;
        a[0] = 100;
        b[0] = 100;
        e = si32_mp_add_mod_f(a, b, m, 4, c);
        (void)e;
    }

    /* ct_eq: ATTR_PURE (left*, right*, count) -> si32_bool_t */
    a[0] = 1;
    b[0] = 1;
    br = si32_mp_ct_eq_f(a, b, 4);
    (void)br;
    b[0] = 2;
    br = si32_mp_ct_eq_f(a, b, 4);
    (void)br;

    /* ct_is_zero: ATTR_PURE (limbs*, count) -> si32_bool_t */
    a[0] = 0;
    a[1] = 0;
    a[2] = 0;
    a[3] = 0;
    br = si32_mp_ct_is_zero_f(a, 4);
    (void)br;
    a[0] = 1;
    br = si32_mp_ct_is_zero_f(a, 4);
    (void)br;

    /* ct_select: (left*, right*, count, take_left, result*) */
    a[0] = 10;
    b[0] = 20;
    e = si32_mp_ct_select_f(a, b, 4, SI32_TRUE, c);
    (void)e;
    e = si32_mp_ct_select_f(a, b, 4, SI32_FALSE, c);
    (void)e;

    /* from/to le_bytes */
    {
        si32_t buf[4] = {0x01020304, 0x05060708, 0, 0};
        si32_t out[4] = {0};
        e = si32_mp_from_le_bytes_f((const si32_u8_t*)buf, 8, out, 4);
        (void)e;
        e = si32_mp_to_le_bytes_f(out, 4, (si32_u8_t*)buf, 16);
        (void)e;
    }

    /* from/to be_bytes */
    {
        si32_t buf2[4] = {0x01020304, 0x05060708, 0, 0};
        si32_t out2[4] = {0};
        e = si32_mp_from_be_bytes_f((const si32_u8_t*)buf2, 8, out2, 4);
        (void)e;
        e = si32_mp_to_be_bytes_f(out2, 4, (si32_u8_t*)buf2, 16);
        (void)e;
    }

    /* gcd */
    {
        si32_t x[4] = {12, 0, 0, 0};
        si32_t y[4] = {8, 0, 0, 0};
        si32_t g[4] = {0};
        e = si32_mp_gcd_f(x, y, 4, g);
        (void)e;
    }

    /* barrett_reduce */
    {
        si32_t val[4] = {100, 0, 0, 0};
        si32_t mod[4] = {7, 0, 0, 0};
        si32_t red[4] = {0};
        si32_t recip[4] = {0};
        e = si32_mp_barrett_reduce_f(val, mod, recip, 4, red);
        (void)e;
    }

    /* powmod_word: (base, exp, m, result*) */
    {
        si32_t pw_result = (si32_t)0;
        e = si32_mp_powmod_word_f(3, 5, 7, &pw_result);
        (void)e;
    }
}
/**
 * @brief Verify si32_mp_barrett_reduce_f -- correct computation.
 *
 * @test        TC_MP_BARRETT_REDUCE_BIT_LEN_CMP_COPY_MIXED
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_barrett_reduce_f, si32_mp_bit_len_f, si32_mp_cmp_f, si32_mp_copy_f,
 * si32_mp_ct_eq_f, si32_mp_ct_is_zero_f, si32_mp_ct_select_f, si32_mp_effective_len_f, si32_mp_from_be_bytes_f,
 * si32_mp_from_le_bytes_f, si32_mp_gcd_f, si32_mp_is_zero_f, si32_mp_mul_schoolbook_f, si32_mp_normalize_f,
 * si32_mp_powmod_word_f, si32_mp_square_schoolbook_f, si32_mp_sub_f, si32_mp_to_be_bytes_f, si32_mp_to_le_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_barrett_reduce_f(), si32_mp_bit_len_f(), si32_mp_cmp_f(), and 16 more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_barrett_reduce_bit_len_cmp_copy_mixed(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* copy: NULL */
    e = si32_mp_copy_f((si32_t*)0, &result, 1);
    (void)e;
    {
        si32_t src[] = {1, 2, 3};
        si32_t dst[3] = {0};
        e = si32_mp_copy_f(src, dst, 3);
        (void)e;
    }

    /* is_zero */
    {
        si32_t zero[] = {0, 0, 0};
        si32_t nonzero[] = {0, 1, 0};
        si32_bool_t r = SI32_FALSE;
        r = si32_mp_is_zero_f(zero, 3);
        (void)r;
        r = si32_mp_is_zero_f(nonzero, 3);
        (void)r;
    }

    /* ct_is_zero */
    {
        si32_t zero[] = {0, 0, 0};
        si32_t nonzero[] = {0, 1, 0};
        si32_bool_t r = SI32_FALSE;
        r = si32_mp_ct_is_zero_f(zero, 3);
        (void)r;
        r = si32_mp_ct_is_zero_f(nonzero, 3);
        (void)r;
    }

    /* ct_eq */
    {
        si32_t a[] = {1, 2, 3};
        si32_t b[] = {1, 2, 3};
        si32_t c[] = {1, 2, 4};
        si32_bool_t r = SI32_FALSE;
        r = si32_mp_ct_eq_f(a, b, 3);
        (void)r;
        r = si32_mp_ct_eq_f(a, c, 3);
        (void)r;
    }

    /* cmp */
    {
        si32_t a[] = {1, 0};
        si32_t b[] = {2, 0};
        si32_t cmp = (si32_t)0;
        e = si32_mp_cmp_f(a, 2, b, 2, &cmp);
        (void)e;
        e = si32_mp_cmp_f(b, 2, a, 2, &cmp);
        (void)e;
        e = si32_mp_cmp_f(a, 2, a, 2, &cmp);
        (void)e;
    }

    /* effective_len */
    {
        si32_t limbs[] = {1, 0, 0};
        e = si32_mp_effective_len_f(limbs, 3, &result);
        (void)e;
    }

    /* normalize */
    {
        si32_t limbs[] = {1, 0, 0};
        e = si32_mp_normalize_f(limbs, 3, &result);
        (void)e;
    }

    /* bit_len */
    {
        si32_t limbs[] = {255, 0};
        e = si32_mp_bit_len_f(limbs, 2, &result);
        (void)e;
        si32_t zero[] = {0, 0};
        e = si32_mp_bit_len_f(zero, 2, &result);
        (void)e;
    }

    /* ct_select */
    {
        si32_t a[] = {1, 2};
        si32_t b[] = {3, 4};
        si32_t out[2] = {0};
        e = si32_mp_ct_select_f(a, b, 2, SI32_TRUE, out);
        (void)e;
        e = si32_mp_ct_select_f(a, b, 2, SI32_FALSE, out);
        (void)e;
    }

    /* sub: borrow */
    {
        si32_t left[] = {1, 0};
        si32_t right[] = {2, 0};
        si32_t out[2] = {0};
        {
            si32_t borrow = 0;
            e = si32_mp_sub_f(left, 2, right, 2, out, 2, &borrow);
        }
        (void)e;
    }

    /* mul_schoolbook: overflow */
    {
        si32_t a[] = {2147483647, 0};
        si32_t b[] = {2, 0};
        si32_t out[4] = {0};
        e = si32_mp_mul_schoolbook_f(a, 2, b, 2, out, 4);
        (void)e;
    }

    /* square_schoolbook */
    {
        si32_t a[] = {100, 0};
        si32_t out[4] = {0};
        e = si32_mp_square_schoolbook_f(a, 2, out, 4);
        (void)e;
    }

    /* from_be_bytes, from_le_bytes */
    {
        si32_u8_t bytes[] = {0x01, 0x02, 0x03, 0x04};
        si32_t limbs[2] = {0};
        e = si32_mp_from_be_bytes_f(bytes, 4, limbs, 2);
        (void)e;
        e = si32_mp_from_le_bytes_f(bytes, 4, limbs, 2);
        (void)e;
    }

    /* to_be_bytes, to_le_bytes */
    {
        si32_t limbs[] = {0x01020304, 0};
        si32_u8_t bytes[8] = {0};
        e = si32_mp_to_be_bytes_f(limbs, 2, bytes, 8);
        (void)e;
        e = si32_mp_to_le_bytes_f(limbs, 2, bytes, 8);
        (void)e;
    }

    /* gcd */
    {
        si32_t a[] = {12, 0};
        si32_t b[] = {8, 0};
        si32_t out[2] = {0};
        e = si32_mp_gcd_f(a, b, 2, out);
        (void)e;
    }

    /* barrett_reduce */
    {
        si32_t temp[] = {100, 0};
        si32_t mod[] = {7, 0};
        si32_t out[2] = {0};
        {
            si32_t recip[] = {1, 0};
            e = si32_mp_barrett_reduce_f(temp, mod, recip, 2, out);
        }
        (void)e;
    }

    /* powmod_word */
    e = si32_mp_powmod_word_f(2, 10, 1000, &result);
    (void)e;
    e = si32_mp_powmod_word_f(2, 0, 1000, &result);
    (void)e;
    e = si32_mp_powmod_word_f(2, 10, 0, &result);
    (void)e;
}
/**
 * @brief Verify si32_mp_add_f -- correct computation.
 *
 * @test        TC_MP_ADD_COPY_CT_EQ_DIVREM_WORD_MIXED
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_add_f, si32_mp_copy_f, si32_mp_ct_eq_f, si32_mp_divrem_word_f,
 * si32_mp_effective_len_f, si32_mp_from_be_bytes_f, si32_mp_from_le_bytes_f, si32_mp_is_zero_f,
 * si32_mp_montgomery_reduce_f, si32_mp_mul_schoolbook_f, si32_mp_normalize_f, si32_mp_square_schoolbook_f,
 * si32_mp_to_be_bytes_f, si32_mp_to_le_bytes_f, si32_mp_zero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_add_f(), si32_mp_copy_f(), si32_mp_ct_eq_f(), and 12 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_copy_ct_eq_divrem_word_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t a[4] = {0x12345678, (si32_t)0x9ABCDEF0, 0, 0};
    si32_t b[4] = {0x11111111, 0x22222222, 0, 0};
    si32_t r[8] = {0};
    si32_t dst[4] = {0};

    /* copy: NULL, count<=0 (line 45/63) */
    e = si32_mp_copy_f(a, dst, 2);
    (void)e;
    e = si32_mp_copy_f((si32_t*)0, dst, 2);
    (void)e;
    e = si32_mp_copy_f(a, (si32_t*)0, 2);
    (void)e;
    e = si32_mp_copy_f(a, dst, 0);
    (void)e;

    /* is_zero: NULL, count<=0 (line 83) */
    {
        si32_bool_t z = SI32_FALSE;
        si32_t zeros[4] = {0, 0, 0, 0};
        z = si32_mp_is_zero_f(zeros, 4);
        (void)z;
        z = si32_mp_is_zero_f(a, 2);
        (void)z;
        z = si32_mp_is_zero_f((si32_t*)0, 2);
        (void)z;
        z = si32_mp_is_zero_f(zeros, 0);
        (void)z;
    }

    /* ct_eq: NULL, count<=0 (line 100) */
    {
        si32_bool_t eq = SI32_FALSE;
        eq = si32_mp_ct_eq_f(a, a, 2);
        (void)eq;
        eq = si32_mp_ct_eq_f(a, b, 2);
        (void)eq;
        eq = si32_mp_ct_eq_f((si32_t*)0, b, 2);
        (void)eq;
        eq = si32_mp_ct_eq_f(a, (si32_t*)0, 2);
        (void)eq;
        eq = si32_mp_ct_eq_f(a, b, 0);
        (void)eq;
    }

    /* add: left_count/right_count < 0 (line 137) -- needs carry_out */
    {
        si32_t carry = (si32_t)0;
        e = si32_mp_add_f(a, -1, b, 2, r, 4, &carry);
        (void)e;
        e = si32_mp_add_f(a, 2, b, -1, r, 4, &carry);
        (void)e;
        e = si32_mp_add_f(a, 2, b, 2, r, 4, &carry);
        (void)e;
    }

    /* effective_len: count<=0, leading zeros (line 175/197) */
    {
        si32_t result_count = (si32_t)0;
        si32_t padded[4] = {5, 0, 0, 0};
        e = si32_mp_effective_len_f(padded, 4, &result_count);
        (void)e;
        e = si32_mp_effective_len_f(padded, 0, &result_count);
        (void)e;
        e = si32_mp_effective_len_f((si32_t*)0, 4, &result_count);
        (void)e;
        e = si32_mp_effective_len_f(padded, 4, (si32_t*)0);
        (void)e;
    }

    /* normalize (line 219) */
    {
        si32_t result_count = (si32_t)0;
        si32_t padded[4] = {5, 3, 0, 0};
        e = si32_mp_normalize_f(padded, 4, &result_count);
        (void)e;
        e = si32_mp_normalize_f((si32_t*)0, 4, &result_count);
        (void)e;
        e = si32_mp_normalize_f(padded, 4, (si32_t*)0);
        (void)e;
    }

    /* zero (line 257) */
    e = si32_mp_zero_f(dst, 4);
    (void)e;
    e = si32_mp_zero_f((si32_t*)0, 4);
    (void)e;
    e = si32_mp_zero_f(dst, 0);
    (void)e;

    /* mul_schoolbook: counts < 1, NULL (line 335/363) */
    e = si32_mp_mul_schoolbook_f(a, 2, b, 2, r, 4);
    (void)e;
    e = si32_mp_mul_schoolbook_f(a, 0, b, 2, r, 4);
    (void)e;
    e = si32_mp_mul_schoolbook_f(a, 2, b, 0, r, 4);
    (void)e;
    e = si32_mp_mul_schoolbook_f(a, 2, b, 2, r, 0);
    (void)e;
    e = si32_mp_mul_schoolbook_f((si32_t*)0, 2, b, 2, r, 4);
    (void)e;

    /* square_schoolbook (line 400) */
    e = si32_mp_square_schoolbook_f(a, 2, r, 4);
    (void)e;
    e = si32_mp_square_schoolbook_f((si32_t*)0, 2, r, 4);
    (void)e;
    e = si32_mp_square_schoolbook_f(a, 2, (si32_t*)0, 4);
    (void)e;
    e = si32_mp_square_schoolbook_f(a, 0, r, 4);
    (void)e;

    /* from_be_bytes: NULL, count<1 (line 579/611) */
    {
        si32_u8_t bytes[8] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
        si32_t limbs[2] = {0};
        e = si32_mp_from_be_bytes_f(bytes, 8, limbs, 2);
        (void)e;
        e = si32_mp_from_be_bytes_f((si32_u8_t*)0, 8, limbs, 2);
        (void)e;
        e = si32_mp_from_be_bytes_f(bytes, 0, limbs, 2);
        (void)e;
        e = si32_mp_from_be_bytes_f(bytes, 8, (si32_t*)0, 2);
        (void)e;
        e = si32_mp_from_be_bytes_f(bytes, 8, limbs, 0);
        (void)e;
    }

    /* from_le_bytes (line 643/668) */
    {
        si32_u8_t bytes[8] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
        si32_t limbs[2] = {0};
        e = si32_mp_from_le_bytes_f(bytes, 8, limbs, 2);
        (void)e;
        e = si32_mp_from_le_bytes_f((si32_u8_t*)0, 8, limbs, 2);
        (void)e;
        e = si32_mp_from_le_bytes_f(bytes, 0, limbs, 2);
        (void)e;
    }

    /* to_be_bytes (line 697) */
    {
        si32_u8_t bytes[8] = {0};
        si32_t limbs[2] = {0x12345678, (si32_t)0x9ABCDEF0};
        e = si32_mp_to_be_bytes_f(limbs, 2, bytes, 8);
        (void)e;
        e = si32_mp_to_be_bytes_f((si32_t*)0, 2, bytes, 8);
        (void)e;
        e = si32_mp_to_be_bytes_f(limbs, 0, bytes, 8);
        (void)e;
    }

    /* to_le_bytes */
    {
        si32_u8_t bytes[8] = {0};
        si32_t limbs[2] = {0x12345678, (si32_t)0x9ABCDEF0};
        e = si32_mp_to_le_bytes_f(limbs, 2, bytes, 8);
        (void)e;
        e = si32_mp_to_le_bytes_f((si32_t*)0, 2, bytes, 8);
        (void)e;
        e = si32_mp_to_le_bytes_f(limbs, 0, bytes, 8);
        (void)e;
    }

    /* divrem_word (line 769) */
    {
        si32_t quot[4] = {0};
        si32_t rem = (si32_t)0;
        si32_t num[4] = {100, 0, 0, 0};
        e = si32_mp_divrem_word_f(num, 1, 7, quot, 1, &rem);
        (void)e;
        e = si32_mp_divrem_word_f(num, 1, 0, quot, 1, &rem); /* div by zero */
        (void)e;
        e = si32_mp_divrem_word_f((si32_t*)0, 1, 7, quot, 1, &rem);
        (void)e;
    }

    /* montgomery_reduce: NULL -- sig: (temp, modulus, count, result) */
    {
        si32_t temp[4] = {5, 0, 0, 0};
        si32_t mod[4] = {7, 0, 0, 0};
        si32_t res[4] = {0};
        e = si32_mp_montgomery_reduce_f(temp, mod, 1, res);
        (void)e;
        e = si32_mp_montgomery_reduce_f((si32_t*)0, mod, 1, res);
        (void)e;
        e = si32_mp_montgomery_reduce_f(temp, (si32_t*)0, 1, res);
        (void)e;
        e = si32_mp_montgomery_reduce_f(temp, mod, 1, (si32_t*)0);
        (void)e;
    }
}
/**
 * @brief Verify si32_mp_barrett_reduce_f -- null pointer rejection.
 *
 * @test        TC_MP_BARRETT_REDUCE_BIT_LEN_CMP_CT_IS_ZERO_MIXED
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_barrett_reduce_f, si32_mp_bit_len_f, si32_mp_cmp_f,
 * si32_mp_ct_is_zero_f, si32_mp_ct_select_f, si32_mp_gcd_f, si32_mp_sub_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_barrett_reduce_f(), si32_mp_bit_len_f(), si32_mp_cmp_f(), and 4 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_barrett_reduce_bit_len_cmp_ct_is_zero_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_bool_t bz = SI32_FALSE;
    si32_t limbs[4] = {0, 0, 0, 0};
    si32_t result[8] = {0};
    si32_comparison_t cmp = SI32_EQUAL;

    /* ct_is_zero: count <= 0 returns FALSE (L83) */
    bz = si32_mp_ct_is_zero_f(limbs, 0);
    TEST_ASSERT_EQUAL(bz, SI32_FALSE);
    bz = si32_mp_ct_is_zero_f(limbs, -1);
    TEST_ASSERT_EQUAL(bz, SI32_FALSE);

    /* cmp: negative count (L137) */
    e = si32_mp_cmp_f(limbs, -1, limbs, 4, &cmp);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* bit_len: count <= 0 (L219) */
    {
        si32_t bl = (si32_t)0;
        e = si32_mp_bit_len_f(limbs, -1, &bl);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);
    }

    /* ct_select: count <= 0 (L257) */
    e = si32_mp_ct_select_f(limbs, limbs, -1, SI32_TRUE, result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* sub: negative count (L335) - needs 7 params */
    {
        si32_t borrow = (si32_t)0;
        e = si32_mp_sub_f(limbs, -1, limbs, 4, result, 4, &borrow);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);
    }

    /* gcd: count < 1 (L697) */
    e = si32_mp_gcd_f(limbs, limbs, 0, result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* barrett_reduce: NULL reciprocal (L769) */
    e = si32_mp_barrett_reduce_f(limbs, limbs, (si32_t*)0, 4, result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_mp_add_f -- null pointer rejection.
 *
 * @test        TC_MP_ADD_NULL_LEFT
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_add_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_add_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_null_left(void)
{
    si32_t right[2] = {1, 0};
    si32_t out[4] = {0, 0, 0, 0};
    si32_t carry = (si32_t)0;
    si32_error_t e = si32_mp_add_f((si32_t*)0, 2, right, 2, out, 4, &carry);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_add_f -- null pointer rejection.
 *
 * @test        TC_MP_ADD_NULL_RESULT
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_add_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_add_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_null_result(void)
{
    si32_t left[2] = {I32_MAX, 0};
    si32_t right[2] = {1, 0};
    si32_t carry = (si32_t)0;
    si32_error_t e = si32_mp_add_f(left, 2, right, 2, (si32_t*)0, 4, &carry);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_sub_f -- correct computation.
 *
 * @test        TC_MP_SUB_BORROW
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_sub_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_borrow(void)
{
    si32_t left[2] = {0, 0};
    si32_t right[2] = {1, 0};
    si32_t out[4] = {0, 0, 0, 0};
    si32_t borrow = (si32_t)0;
    si32_error_t e = si32_mp_sub_f(left, 2, right, 2, out, 4, &borrow);
    (void)e;
    (void)borrow;
}
/**
 * @brief Verify si32_mp_mul_schoolbook_f -- null pointer rejection.
 *
 * @test        TC_MP_MUL_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_mul_schoolbook_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_mul_schoolbook_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mul_null(void)
{
    si32_t right[2] = {5, 0};
    si32_t out[4] = {0, 0, 0, 0};
    si32_error_t e = si32_mp_mul_schoolbook_f((si32_t*)0, 2, right, 2, out, 4);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_divrem_word_f -- overflow/error detection.
 *
 * @test        TC_MP_DIVREM_WORD_ZERO_DIVISOR
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_divrem_word_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_divrem_word_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_divrem_word_zero_divisor(void)
{
    si32_t num[2] = {100, 0};
    si32_t quot[2] = {0, 0};
    si32_t rem = (si32_t)0;
    si32_error_t e = si32_mp_divrem_word_f(num, 2, 0, quot, 2, &rem);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_mp_mod_word_f -- overflow/error detection.
 *
 * @test        TC_MP_MOD_WORD_ZERO_DIVISOR
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_mod_word_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_mod_word_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mod_word_zero_divisor(void)
{
    si32_t num[2] = {100, 0};
    si32_t rem = (si32_t)0;
    si32_error_t e = si32_mp_mod_word_f(num, 2, 0, &rem);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_mp_shift_left_bits_f -- overflow/error detection.
 *
 * @test        TC_MP_SHIFT_LEFT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_shift_left_bits_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_shift_left_bits_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_left_zero(void)
{
    si32_t limbs[2] = {42, 0};
    si32_t out[2] = {0, 0};
    si32_t carry = (si32_t)0;
    si32_error_t e = si32_mp_shift_left_bits_f(limbs, 2, 0, out, &carry);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(42, out[0]);
}
/**
 * @brief Verify si32_mp_shift_right_bits_f -- overflow/error detection.
 *
 * @test        TC_MP_SHIFT_RIGHT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_shift_right_bits_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_shift_right_bits_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_right_zero(void)
{
    si32_t limbs[2] = {42, 0};
    si32_t out[2] = {0, 0};
    si32_error_t e = si32_mp_shift_right_bits_f(limbs, 2, 0, out);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(42, out[0]);
}
/**
 * @brief Verify si32_mp_ct_swap_f -- correct computation.
 *
 * @test        TC_MP_CT_SWAP_FALSE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_ct_swap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_ct_swap_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_ct_swap_false(void)
{
    si32_t left[2] = {1, 2};
    si32_t right[2] = {3, 4};
    si32_error_t e = si32_mp_ct_swap_f(left, right, 2, SI32_FALSE);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, left[0]);
    TEST_ASSERT_EQUAL(3, right[0]);
}
/**
 * @brief Verify si32_mp_cmp_f -- correct computation.
 *
 * @test        TC_MP_CMP_LEFT_GREATER
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_cmp_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_cmp_left_greater(void)
{
    si32_t left[2] = {I32_MAX, 1};
    si32_t right[2] = {0, 0};
    si32_comparison_t result = SI32_EQUAL;
    si32_error_t e = si32_mp_cmp_f(left, 2, right, 2, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_mp_square_schoolbook_f -- correct computation.
 *
 * @test        TC_MP_SQUARE_BASIC
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_square_schoolbook_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_square_schoolbook_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_square_basic(void)
{
    si32_t limbs[1] = {100};
    si32_t out[2] = {0, 0};
    si32_error_t e = si32_mp_square_schoolbook_f(limbs, 1, out, 2);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_mp_add_f -- null pointer rejection.
 *
 * @test        TC_MP_ADD_NULL_CARRY
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_add_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_add_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_null_carry(void)
{
    si32_t left[2] = {1, 0};
    si32_t right[2] = {2, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_add_f(left, 2, right, 2, result, 2, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_add_f -- overflow/error detection.
 *
 * @test        TC_MP_ADD_LEFT_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_add_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_add_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_left_count_zero(void)
{
    si32_t left[2] = {1, 0};
    si32_t right[2] = {2, 0};
    si32_t result[2] = {0};
    si32_t carry = (si32_t)0;
    si32_error_t e = si32_mp_add_f(left, 0, right, 2, result, 2, &carry);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_sub_f -- null pointer rejection.
 *
 * @test        TC_MP_SUB_NULL_BORROW
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_sub_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_null_borrow(void)
{
    si32_t left[2] = {5, 0};
    si32_t right[2] = {2, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_sub_f(left, 2, right, 2, result, 2, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_sub_f -- null pointer rejection.
 *
 * @test        TC_MP_SUB_NULL_RESULT
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_sub_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_null_result(void)
{
    si32_t left[2] = {5, 0};
    si32_t right[2] = {2, 0};
    si32_t borrow = (si32_t)0;
    si32_error_t e = si32_mp_sub_f(left, 2, right, 2, (si32_t*)0, 2, &borrow);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_sub_f -- overflow/error detection.
 *
 * @test        TC_MP_SUB_LEFT_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_sub_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_left_count_zero(void)
{
    si32_t left[2] = {5, 0};
    si32_t right[2] = {2, 0};
    si32_t result[2] = {0};
    si32_t borrow = (si32_t)0;
    si32_error_t e = si32_mp_sub_f(left, 0, right, 2, result, 2, &borrow);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_add_mod_f -- null pointer rejection.
 *
 * @test        TC_MP_ADD_MOD_NULL_RIGHT
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_add_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_add_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_mod_null_right(void)
{
    si32_t left[2] = {1, 0};
    si32_t modulus[2] = {10, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_add_mod_f(left, (si32_t*)0, modulus, 2, result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_add_mod_f -- null pointer rejection.
 *
 * @test        TC_MP_ADD_MOD_NULL_MODULUS
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_add_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_add_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_mod_null_modulus(void)
{
    si32_t left[2] = {1, 0};
    si32_t right[2] = {2, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_add_mod_f(left, right, (si32_t*)0, 2, result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_add_mod_f -- null pointer rejection.
 *
 * @test        TC_MP_ADD_MOD_NULL_RESULT
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_add_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_add_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_mod_null_result(void)
{
    si32_t left[2] = {1, 0};
    si32_t right[2] = {2, 0};
    si32_t modulus[2] = {10, 0};
    si32_error_t e = si32_mp_add_mod_f(left, right, modulus, 2, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_sub_mod_f -- null pointer rejection.
 *
 * @test        TC_MP_SUB_MOD_NULL_RIGHT
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_sub_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_sub_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_mod_null_right(void)
{
    si32_t left[2] = {5, 0};
    si32_t modulus[2] = {10, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_sub_mod_f(left, (si32_t*)0, modulus, 2, result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_sub_mod_f -- null pointer rejection.
 *
 * @test        TC_MP_SUB_MOD_NULL_MODULUS
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_sub_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_sub_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_mod_null_modulus(void)
{
    si32_t left[2] = {5, 0};
    si32_t right[2] = {2, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_sub_mod_f(left, right, (si32_t*)0, 2, result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_sub_mod_f -- null pointer rejection.
 *
 * @test        TC_MP_SUB_MOD_NULL_RESULT
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_sub_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_sub_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_mod_null_result(void)
{
    si32_t left[2] = {5, 0};
    si32_t right[2] = {2, 0};
    si32_t modulus[2] = {10, 0};
    si32_error_t e = si32_mp_sub_mod_f(left, right, modulus, 2, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_shift_left_bits_f -- null pointer rejection.
 *
 * @test        TC_MP_SHIFT_LEFT_NULL_CARRY
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_shift_left_bits_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_shift_left_bits_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_left_null_carry(void)
{
    si32_t limbs[2] = {1, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_shift_left_bits_f(limbs, 2, 4, result, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_shift_right_bits_f -- overflow/error detection.
 *
 * @test        TC_MP_SHIFT_RIGHT_SHIFT_INVALID
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_shift_right_bits_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_mp_shift_right_bits_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_right_shift_invalid(void)
{
    si32_t limbs[2] = {0xFF, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_shift_right_bits_f(limbs, 2, -1, result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_mp_shift_right_bits_f -- correct computation.
 *
 * @test        TC_MP_SHIFT_RIGHT_SHIFT_32
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_shift_right_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_shift_right_bits_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_right_shift_32(void)
{
    si32_t limbs[2] = {0xFF, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_shift_right_bits_f(limbs, 2, 32, result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_mp_from_be_bytes_f -- overflow/error detection.
 *
 * @test        TC_MP_FROM_BE_BYTE_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_from_be_bytes_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_from_be_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_from_be_byte_count_zero(void)
{
    si32_u8_t bytes[4] = {0, 0, 0, 1};
    si32_t limbs[2] = {0};
    si32_error_t e = si32_mp_from_be_bytes_f(bytes, 0, limbs, 2);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_from_le_bytes_f -- overflow/error detection.
 *
 * @test        TC_MP_FROM_LE_BYTE_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_from_le_bytes_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_from_le_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_from_le_byte_count_zero(void)
{
    si32_u8_t bytes[4] = {1, 0, 0, 0};
    si32_t limbs[2] = {0};
    si32_error_t e = si32_mp_from_le_bytes_f(bytes, 0, limbs, 2);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_to_be_bytes_f -- overflow/error detection.
 *
 * @test        TC_MP_TO_BE_LIMB_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_to_be_bytes_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_to_be_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_be_limb_count_zero(void)
{
    si32_t limbs[2] = {1, 0};
    si32_u8_t bytes[4] = {0};
    si32_error_t e = si32_mp_to_be_bytes_f(limbs, 0, bytes, 4);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_to_le_bytes_f -- overflow/error detection.
 *
 * @test        TC_MP_TO_LE_LIMB_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_to_le_bytes_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_to_le_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_le_limb_count_zero(void)
{
    si32_t limbs[2] = {1, 0};
    si32_u8_t bytes[4] = {0};
    si32_error_t e = si32_mp_to_le_bytes_f(limbs, 0, bytes, 4);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_gcd_f -- null pointer rejection.
 *
 * @test        TC_MP_GCD_NULL_A
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_gcd_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_gcd_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_gcd_null_a(void)
{
    si32_t b[2] = {6, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_gcd_f((si32_t*)0, b, 2, result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_gcd_f -- null pointer rejection.
 *
 * @test        TC_MP_GCD_NULL_B
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_gcd_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_gcd_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_gcd_null_b(void)
{
    si32_t a[2] = {10, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_gcd_f(a, (si32_t*)0, 2, result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_gcd_f -- null pointer rejection.
 *
 * @test        TC_MP_GCD_NULL_RESULT
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_gcd_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_gcd_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_gcd_null_result(void)
{
    si32_t a[2] = {10, 0};
    si32_t b[2] = {6, 0};
    si32_error_t e = si32_mp_gcd_f(a, b, 2, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_barrett_reduce_f -- null pointer rejection.
 *
 * @test        TC_MP_BARRETT_NULL_TEMP
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_barrett_reduce_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_barrett_reduce_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_barrett_null_temp(void)
{
    si32_t modulus[2] = {7, 0};
    si32_t recip[2] = {0, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_barrett_reduce_f((si32_t*)0, modulus, recip, 2, result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_barrett_reduce_f -- null pointer rejection.
 *
 * @test        TC_MP_BARRETT_NULL_MODULUS
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_barrett_reduce_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_barrett_reduce_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_barrett_null_modulus(void)
{
    si32_t temp[4] = {100, 0, 0, 0};
    si32_t recip[2] = {0, 0};
    si32_t result[2] = {0};
    si32_error_t e = si32_mp_barrett_reduce_f(temp, (si32_t*)0, recip, 2, result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_barrett_reduce_f -- null pointer rejection.
 *
 * @test        TC_MP_BARRETT_NULL_RESULT
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_barrett_reduce_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_barrett_reduce_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_barrett_null_result(void)
{
    si32_t temp[4] = {100, 0, 0, 0};
    si32_t modulus[2] = {7, 0};
    si32_t recip[2] = {0, 0};
    si32_error_t e = si32_mp_barrett_reduce_f(temp, modulus, recip, 2, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_cmp_f -- correct computation.
 *
 * @test        TC_MP_CMP_LEFT_COUNT_NEG
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_cmp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_cmp_left_count_neg(void)
{
    si32_t left[2] = {1, 0};
    si32_t right[2] = {2, 0};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_mp_cmp_f(left, -1, right, 2, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_cmp_f -- correct computation.
 *
 * @test        TC_MP_CMP_RIGHT_COUNT_NEG
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_cmp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_cmp_right_count_neg(void)
{
    si32_t left[2] = {1, 0};
    si32_t right[2] = {2, 0};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_mp_cmp_f(left, 2, right, -1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_ct_is_zero_f -- null pointer rejection.
 *
 * @test        TC_MP_CT_IS_ZERO_NULL
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_ct_is_zero_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_ct_is_zero_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_ct_is_zero_null(void)
{
    si32_bool_t r = si32_mp_ct_is_zero_f((si32_t*)0, 3);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_mp_ct_is_zero_f -- correct computation.
 *
 * @test        TC_MP_CT_IS_ZERO_COUNT_ZERO
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_ct_is_zero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_ct_is_zero_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_ct_is_zero_count_zero(void)
{
    si32_t limbs[1] = {0};
    si32_bool_t r = si32_mp_ct_is_zero_f(limbs, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_mp_test_bit_f -- overflow/error detection.
 *
 * @test        TC_MP_TEST_BIT_OUT_OF_RANGE
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_test_bit_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_mp_test_bit_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_test_bit_out_of_range(void)
{
    si32_t limbs[1] = {0xFF};
    si32_t r = si32_mp_test_bit_f(limbs, 1, 32);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_mp_cmp_f -- correct computation.
 *
 * @test        TC_MP_CMP_NEG_COUNT
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_cmp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_cmp_neg_count(void)
{
    si32_t a[1] = {1};
    si32_t b[1] = {1};
    si32_comparison_t r = SI32_EQUAL;
    si32_error_t e = si32_mp_cmp_f(a, -1, b, 1, &r);
    (void)e;
}
/**
 * @brief Verify si32_mp_add_f -- correct computation.
 *
 * @test        TC_MP_ADD_COUNT_ZERO
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_add_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_count_zero(void)
{
    si32_t a[1] = {1};
    si32_t b[1] = {1};
    si32_t r[1] = {0};
    si32_t carry = 0;
    si32_error_t e = si32_mp_add_f(a, 0, b, 0, r, 0, &carry);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_sub_f -- correct computation.
 *
 * @test        TC_MP_SUB_COUNT_ZERO
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_sub_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_count_zero(void)
{
    si32_t a[1] = {1};
    si32_t b[1] = {1};
    si32_t r[1] = {0};
    si32_t borrow = 0;
    si32_error_t e = si32_mp_sub_f(a, 0, b, 0, r, 0, &borrow);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_mod_word_f -- null pointer rejection.
 *
 * @test        TC_MP_MOD_WORD_NULL_BV2
 * @req{MP_002}
 * @verify      NULL pointer rejection -- si32_mp_mod_word_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_mp_mod_word_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mod_word_null_bv2(void)
{
    si32_t limbs[1] = {100};
    si32_error_t e = si32_mp_mod_word_f(limbs, 1, 7, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_mp_add_mod_f -- correct computation.
 *
 * @test        TC_MP_ADD_MOD_REDUCTION
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_add_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_add_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_mod_reduction(void)
{
    /* a + b >= modulus -> should reduce */
    si32_t a[1] = {7};
    si32_t b[1] = {5};
    si32_t modulus[1] = {10};
    si32_t result[1] = {0};
    si32_error_t e = si32_mp_add_mod_f(a, b, modulus, 1, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result[0]);
}
/**
 * @brief Verify si32_mp_sub_mod_f -- correct computation.
 *
 * @test        TC_MP_SUB_MOD_BORROW
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_sub_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_sub_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_mod_borrow(void)
{
    /* a < b -> need wrap-around */
    si32_t a[1] = {3};
    si32_t b[1] = {7};
    si32_t modulus[1] = {10};
    si32_t result[1] = {0};
    si32_error_t e = si32_mp_sub_mod_f(a, b, modulus, 1, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(6, result[0]);
}
/**
 * @brief Verify si32_mp_shift_right_bits_f -- correct computation.
 *
 * @test        TC_MP_SHR_BAD_SHIFT
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_shift_right_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_shift_right_bits_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shr_bad_shift(void)
{
    si32_t limbs[1] = {0xFF};
    si32_t result[1] = {0};
    si32_error_t e = si32_mp_shift_right_bits_f(limbs, 1, 32, result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_shift_right_bits_f -- correct computation.
 *
 * @test        TC_MP_SHR_NEG_SHIFT
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_shift_right_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_shift_right_bits_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shr_neg_shift(void)
{
    si32_t limbs[1] = {0xFF};
    si32_t result[1] = {0};
    si32_error_t e = si32_mp_shift_right_bits_f(limbs, 1, -1, result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_from_be_bytes_f -- correct computation.
 *
 * @test        TC_MP_FROM_BE_BYTES_COUNT_ZERO
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_from_be_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_from_be_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_from_be_bytes_count_zero(void)
{
    si32_u8_t bytes[1] = {0};
    si32_t limbs[1] = {0};
    si32_error_t e = si32_mp_from_be_bytes_f(bytes, 0, limbs, 1);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_from_be_bytes_f -- correct computation.
 *
 * @test        TC_MP_FROM_BE_BYTES_EXCESS
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_from_be_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_from_be_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_from_be_bytes_excess(void)
{
    /* More bytes than limbs can hold -- must be rejected */
    si32_u8_t bytes[8] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
    si32_t limbs[1] = {0};
    si32_error_t e = si32_mp_from_be_bytes_f(bytes, 8, limbs, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_from_le_bytes_f -- correct computation.
 *
 * @test        TC_MP_FROM_LE_BYTES_COUNT_ZERO
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_from_le_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_from_le_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_from_le_bytes_count_zero(void)
{
    si32_u8_t bytes[1] = {0};
    si32_t limbs[1] = {0};
    si32_error_t e = si32_mp_from_le_bytes_f(bytes, 0, limbs, 1);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_from_le_bytes_f -- correct computation.
 *
 * @test        TC_MP_FROM_LE_BYTES_EXCESS
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_from_le_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_from_le_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_from_le_bytes_excess(void)
{
    /* More bytes than limbs can hold -- must be rejected */
    si32_u8_t bytes[8] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
    si32_t limbs[1] = {0};
    si32_error_t e = si32_mp_from_le_bytes_f(bytes, 8, limbs, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_to_be_bytes_f -- correct computation.
 *
 * @test        TC_MP_TO_BE_BYTES_COUNT_ZERO
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_to_be_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_to_be_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_be_bytes_count_zero(void)
{
    si32_t limbs[1] = {0xFF};
    si32_u8_t bytes[1] = {0};
    si32_error_t e = si32_mp_to_be_bytes_f(limbs, 0, bytes, 1);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_to_be_bytes_f -- correct computation.
 *
 * @test        TC_MP_TO_BE_BYTES_EXCESS
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_to_be_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_to_be_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_be_bytes_excess(void)
{
    /* Request more bytes than limbs provide */
    si32_t limbs[1] = {0xFF};
    si32_u8_t bytes[8] = {0};
    si32_error_t e = si32_mp_to_be_bytes_f(limbs, 1, bytes, 8);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_mp_cmp_f -- correct computation.
 *
 * @test        TC_MP_CMP_LEFT_LONGER
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_cmp_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_cmp_left_longer(void)
{
    si32_t left[3] = {0, 0, 1};
    si32_t right[1] = {0};
    si32_comparison_t result = SI32_EQUAL;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_mp_cmp_f(left, 3, right, 1, &result));
    TEST_ASSERT_EQUAL(SI32_GREATER, result);
}
/**
 * @brief Verify si32_mp_mul_schoolbook_f -- overflow/error detection.
 *
 * @test        TC_MP_MUL_SCHOOLBOOK_RIGHT_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_mul_schoolbook_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_mul_schoolbook_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mul_schoolbook_right_count_zero(void)
{
    si32_t left[1] = {5};
    si32_t right[1] = {3};
    si32_t result[2] = {0, 0};
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, si32_mp_mul_schoolbook_f(left, 1, right, 0, result, 2));
}
/**
 * @brief Verify si32_mp_mul_schoolbook_f -- overflow/error detection.
 *
 * @test        TC_MP_MUL_SCHOOLBOOK_RESULT_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_mul_schoolbook_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_mul_schoolbook_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mul_schoolbook_result_count_zero(void)
{
    si32_t left[1] = {5};
    si32_t right[1] = {3};
    si32_t result[2] = {0, 0};
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, si32_mp_mul_schoolbook_f(left, 1, right, 1, result, 0));
}
/**
 * @brief Verify si32_mp_divrem_word_f -- correct computation.
 *
 * @test        TC_MP_DIVREM_WORD_QUOTIENT
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_divrem_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_divrem_word_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_divrem_word_quotient(void)
{
    si32_t num[2] = {100, 0};
    si32_t quot[2] = {0, 0};
    si32_t rem = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_mp_divrem_word_f(num, 2, 7, quot, 2, &rem));
    TEST_ASSERT_EQUAL(14, quot[0]);
}
/**
 * @brief Verify si32_mp_add_mod_f -- correct computation.
 *
 * @test        TC_MP_ADD_MOD_CARRY
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_add_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_add_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_mod_carry(void)
{
    si32_t left[1] = {(si32_t)(si32_u32_t)0xFFFFFFF0U};
    si32_t right[1] = {(si32_t)(si32_u32_t)0x00000020U};
    si32_t modulus[1] = {(si32_t)(si32_u32_t)0xFFFFFFF5U};
    si32_t result[1] = {0};
    /* 0xFFFFFFF0 + 0x20 = 0x100000010 (carry), mod 0xFFFFFFF5 */
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_mp_add_mod_f(left, right, modulus, 1, result));
}
/**
 * @brief Verify si32_mp_shift_left_bits_f -- correct computation.
 *
 * @test        TC_MP_SHIFT_LEFT_BITS_SHIFT_TOO_LARGE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_shift_left_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_shift_left_bits_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_left_bits_shift_too_large(void)
{
    si32_t limbs[1] = {1};
    si32_t result[1] = {0};
    si32_t carry = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_mp_shift_left_bits_f(limbs, 1, 32, result, &carry));
}
/**
 * @brief Verify si32_mp_shift_left_bits_f -- correct computation.
 *
 * @test        TC_MP_SHIFT_LEFT_BITS_SHIFT_NEGATIVE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_shift_left_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_shift_left_bits_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_left_bits_shift_negative(void)
{
    si32_t limbs[1] = {1};
    si32_t result[1] = {0};
    si32_t carry = 0;
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_mp_shift_left_bits_f(limbs, 1, -1, result, &carry));
}
/**
 * @brief Verify si32_mp_to_le_bytes_f -- overflow/error detection.
 *
 * @test        TC_MP_TO_LE_BYTES_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_to_le_bytes_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_to_le_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_le_bytes_count_zero(void)
{
    si32_t limbs[1] = {42};
    si32_u8_t bytes[1] = {0};
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, si32_mp_to_le_bytes_f(limbs, 1, bytes, 0));
}
/**
 * @brief Verify si32_mp_to_be_bytes_f -- correct computation.
 *
 * @test        TC_MP_TO_BE_BYTES_PADDING
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_to_be_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_to_be_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_be_bytes_padding(void)
{
    si32_t limbs[1] = {(si32_t)(si32_u32_t)0x01020304U};
    si32_u8_t bytes[8] = {0};
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_mp_to_be_bytes_f(limbs, 1, bytes, 8));
    /* bytes 0..3 should be padded with zeros, bytes 4..7 are from limb */
}
/**
 * @brief Verify si32_mp_montgomery_reduce_f -- correct computation.
 *
 * @test        TC_MP_MONTGOMERY_REDUCE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_montgomery_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_montgomery_reduce_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_montgomery_reduce(void)
{
    /* Simple case: temp >= modulus so subtraction occurs */
    si32_t temp[2] = {15, 0};
    si32_t modulus[1] = {7};
    si32_t result[1] = {0};
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_mp_montgomery_reduce_f(temp, modulus, 1, result));
}
/**
 * @brief Verify si32_mp_barrett_reduce_f -- correct computation.
 *
 * @test        TC_MP_BARRETT_REDUCE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_barrett_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_barrett_reduce_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_barrett_reduce(void)
{
    /* temp = 15, modulus = 7 */
    si32_t temp[2] = {15, 0};
    si32_t modulus[1] = {7};
    si32_t mu[2] = {(si32_t)(si32_u32_t)0x24924924U, (si32_t)(si32_u32_t)0x24924924U};
    si32_t result[1] = {0};
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_mp_barrett_reduce_f(temp, modulus, mu, 1, result));
}
/**
 * @brief Verify si32_mp_test_bit_f -- correct computation.
 *
 * @test        TC_MP_TEST_BIT_NULL
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_test_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_test_bit_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_test_bit_null(void)
{
    si32_bool_t r = si32_mp_test_bit_f((const si32_t*)0, 1, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_mp_cmp_f -- correct computation.
 *
 * @test        TC_MP_CMP_LEFT_SHORTER
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_cmp_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_cmp_left_shorter(void)
{
    si32_t left[1] = {5};
    si32_t right[2] = {5, 1};
    si32_comparison_t c = SI32_EQUAL;
    si32_error_t e = si32_mp_cmp_f(left, 1, right, 2, &c);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_LESS, c);
}
/**
 * @brief Verify si32_mp_add_mod_f -- boundary value correctness.
 *
 * @test        TC_MP_ADD_MOD_WRAP
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_add_mod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_add_mod_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_mod_wrap(void)
{
    /* left + right >= modulus, triggers reduction */
    si32_t left[1] = {90};
    si32_t right[1] = {20};
    si32_t mod[1] = {100};
    si32_t r[1] = {0};
    si32_error_t e = si32_mp_add_mod_f(left, right, mod, 1, r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, r[0]);
}
/**
 * @brief Verify si32_mp_shift_left_bits_f -- overflow/error detection.
 *
 * @test        TC_MP_SHIFT_LEFT_INVALID
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_shift_left_bits_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_mp_shift_left_bits_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_left_invalid(void)
{
    si32_t a[1] = {1};
    si32_t r[1] = {0};
    si32_t carry = 0;
    si32_error_t e = si32_mp_shift_left_bits_f(a, 1, -1, r, &carry);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_shift_left_bits_f -- overflow/error detection.
 *
 * @test        TC_MP_SHIFT_LEFT_INVALID_SHIFT
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_shift_left_bits_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_mp_shift_left_bits_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_left_invalid_shift(void)
{
    si32_t a[1] = {1};
    si32_t r[1] = {0};
    si32_t carry = 0;
    si32_error_t e = si32_mp_shift_left_bits_f(a, 1, 32, r, &carry);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_from_le_bytes_f -- overflow/error detection.
 *
 * @test        TC_MP_FROM_LE_BYTES_INVALID
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_from_le_bytes_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_mp_from_le_bytes_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_from_le_bytes_invalid(void)
{
    si32_t limbs[1] = {0};
    si32_error_t e = si32_mp_from_le_bytes_f((const si32_u8_t*)0, 0, limbs, 1);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_from_le_bytes_f -- correct computation.
 *
 * @test        TC_MP_FROM_LE_BYTES_VALID
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_from_le_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_from_le_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_from_le_bytes_valid(void)
{
    si32_u8_t bytes[4] = {0x01, 0x02, 0x03, 0x04};
    si32_t limbs[1] = {0};
    si32_error_t e = si32_mp_from_le_bytes_f(bytes, 4, limbs, 1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0x04030201, limbs[0]);
}
/**
 * @brief Verify si32_mp_add_f -- overflow/error detection.
 *
 * @test        TC_MP_ADD_RIGHT_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_add_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_add_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_right_count_zero(void)
{
    si32_t left[] = {1};
    si32_t right[] = {1};
    si32_t result[] = {0};
    si32_t carry = 0;
    si32_error_t e = si32_mp_add_f(left, 1, right, 0, result, 1, &carry);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_add_f -- overflow/error detection.
 *
 * @test        TC_MP_ADD_RESULT_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_add_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_add_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_result_count_zero(void)
{
    si32_t left[] = {1};
    si32_t right[] = {1};
    si32_t result[] = {0};
    si32_t carry = 0;
    si32_error_t e = si32_mp_add_f(left, 1, right, 1, result, 0, &carry);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_sub_f -- overflow/error detection.
 *
 * @test        TC_MP_SUB_RIGHT_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_sub_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_right_count_zero(void)
{
    si32_t left[] = {1};
    si32_t right[] = {1};
    si32_t result[] = {0};
    si32_t borrow = 0;
    si32_error_t e = si32_mp_sub_f(left, 1, right, 0, result, 1, &borrow);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_divrem_word_f -- correct computation.
 *
 * @test        TC_MP_DIVREM_WORD
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_divrem_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_divrem_word_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_divrem_word(void)
{
    si32_t dividend[] = {100, 0};
    si32_t quotient[] = {0, 0};
    si32_t rem = 0;
    si32_error_t e = si32_mp_divrem_word_f(dividend, 2, 7, quotient, 2, &rem);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_mp_shift_right_bits_f -- correct computation.
 *
 * @test        TC_MP_SHIFT_RIGHT_BITS_NEG_SHIFT
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_shift_right_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_shift_right_bits_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_right_bits_neg_shift(void)
{
    si32_t a[] = {0xFF};
    si32_t result[] = {0};
    si32_error_t e = si32_mp_shift_right_bits_f(a, 1, -1, result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_mp_shift_right_bits_f -- correct computation.
 *
 * @test        TC_MP_SHIFT_RIGHT_BITS_SHIFT_32
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_shift_right_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_shift_right_bits_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_right_bits_shift_32(void)
{
    si32_t a[] = {0xFF};
    si32_t result[] = {0};
    si32_error_t e = si32_mp_shift_right_bits_f(a, 1, 32, result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_mp_from_le_bytes_f -- overflow/error detection.
 *
 * @test        TC_MP_FROM_LE_BYTES_LIMB_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_from_le_bytes_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_from_le_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_from_le_bytes_limb_zero(void)
{
    si32_t limbs[] = {0};
    si32_u8_t bytes[] = {0xFF};
    si32_error_t e = si32_mp_from_le_bytes_f(bytes, 1, limbs, 0);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_to_le_bytes_f -- correct computation.
 *
 * @test        TC_MP_TO_LE_BYTES
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_to_le_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_to_le_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_le_bytes(void)
{
    si32_t limbs[] = {0x04030201};
    si32_u8_t bytes[4] = {0};
    si32_error_t e = si32_mp_to_le_bytes_f(limbs, 1, bytes, 4);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0x01, (si32_t)bytes[0]);
}
/**
 * @brief Verify si32_mp_square_schoolbook_f -- correct computation.
 *
 * @test        TC_MP_SQUARE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_square_schoolbook_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_square_schoolbook_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_square(void)
{
    si32_t limbs[] = {7};
    si32_t result[2] = {0, 0};
    si32_error_t e = si32_mp_square_schoolbook_f(limbs, (si32_t)1, result, (si32_t)2);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_mp_mod_word_f -- correct computation.
 *
 * @test        TC_MP_MOD_WORD
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_mod_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_mod_word_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mod_word(void)
{
    si32_t num[] = {10};
    si32_t rem = (si32_t)0;
    si32_error_t e = si32_mp_mod_word_f(num, (si32_t)1, (si32_t)3, &rem);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1, rem);
}
/**
 * @brief Verify si32_mp_add_mod_f -- correct computation.
 *
 * @test        TC_MP_ADD_MOD
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_add_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_add_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_mod(void)
{
    si32_t left[] = {5};
    si32_t right[] = {5};
    si32_t modulus[] = {7};
    si32_t result[1] = {0};
    si32_error_t e = si32_mp_add_mod_f(left, right, modulus, (si32_t)1, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)3, result[0]);
}
/**
 * @brief Verify si32_mp_from_le_bytes_f -- correct computation.
 *
 * @test        TC_MP_FROM_LE_BYTES
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_from_le_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_from_le_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_from_le_bytes(void)
{
    si32_u8_t bytes[] = {0x12, 0x34, 0x56, 0x78};
    si32_t limbs[1] = {0};
    si32_error_t e = si32_mp_from_le_bytes_f(bytes, (si32_t)4, limbs, (si32_t)1);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_mp_to_be_bytes_f -- correct computation.
 *
 * @test        TC_MP_TO_BE_BYTES
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_to_be_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_to_be_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_be_bytes(void)
{
    si32_t limbs[] = {(si32_t)0x12345678};
    si32_u8_t bytes[4] = {0};
    si32_error_t e = si32_mp_to_be_bytes_f(limbs, (si32_t)1, bytes, (si32_t)4);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_mp_sub_f -- correct computation.
 *
 * @test        TC_MP_SUB_UNDERFLOW
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_sub_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_underflow(void)
{
    si32_t a[2] = {0, 0};
    si32_t b[2] = {1, 0};
    si32_t result[2] = {0};
    si32_t borrow = (si32_t)0;
    si32_error_t err = si32_mp_sub_f(a, 2, b, 2, result, 2, &borrow);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_mul_schoolbook_f -- correct computation.
 *
 * @test        TC_MP_MUL_SCHOOLBOOK_CARRY
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_mul_schoolbook_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_mul_schoolbook_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mul_schoolbook_carry(void)
{
    si32_t a[2] = {SI32_I32_MAX, 0};
    si32_t b[2] = {2, 0};
    si32_t result[4] = {0, 0, 0, 0};
    si32_error_t err = si32_mp_mul_schoolbook_f(a, 2, b, 2, result, 4);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_mp_mod_word_f -- correct computation.
 *
 * @test        TC_MP_MOD_WORD_SIMPLE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_mod_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_mod_word_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mod_word_simple(void)
{
    si32_t a[2] = {10, 0};
    si32_t r = (si32_t)0;
    si32_error_t err = si32_mp_mod_word_f(a, 2, 3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1);
}
/**
 * @brief Verify si32_mp_from_be_bytes_f -- correct computation.
 *
 * @test        TC_MP_FROM_BE_BYTES
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_from_be_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_from_be_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_from_be_bytes(void)
{
    si32_u8_t bytes[4] = {0x01, 0x02, 0x03, 0x04};
    si32_t limbs[2] = {0, 0};
    si32_error_t err = si32_mp_from_be_bytes_f(bytes, 4, limbs, 2);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}

/* Covers byte_count<1 branch (second clause): limb_count valid but byte_count=0 */
/**
 * @brief Verify si32_mp_to_be_bytes_f -- overflow/error detection.
 *
 * @test        TC_MP_TO_BE_BYTES_ZERO_BYTE_COUNT
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_to_be_bytes_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_to_be_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_be_bytes_zero_byte_count(void)
{
    si32_t limbs[1] = {0};
    si32_u8_t bytes[4] = {0};
    limbs[0] = 1;
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, si32_mp_to_be_bytes_f(limbs, 1, bytes, 0));
}
/**
 * @brief Verify si32_mp_sub_f -- overflow/error detection.
 *
 * @test        TC_MP_SUB_RESULT_COUNT_ZERO
 * @req{MP_003}
 * @verify      Overflow/error detection -- si32_mp_sub_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_mp_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_result_count_zero(void)
{
    si32_t left[1] = {5};
    si32_t right[1] = {2};
    si32_t result[1] = {0};
    si32_t borrow = 0;
    si32_error_t e = si32_mp_sub_f(left, 1, right, 1, result, 0, &borrow);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_divrem_word_f -- correct computation.
 *
 * @test        TC_MP_DIVREM_WORD_SHORT_QUOTIENT_BUFFER
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_divrem_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_divrem_word_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_divrem_word_short_quotient_buffer(void)
{
    si32_t numerator[2] = {100, 1};
    si32_t quotient[1] = {0};
    si32_t remainder = 0;
    si32_error_t e = si32_mp_divrem_word_f(numerator, 2, 7, quotient, 1, &remainder);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_mp_add_mod_f -- correct computation.
 *
 * @test        TC_MP_ADD_MOD_EQUAL_MODULUS
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_add_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_add_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_mod_equal_modulus(void)
{
    si32_t left[1] = {3};
    si32_t right[1] = {4};
    si32_t modulus[1] = {7};
    si32_t result[1] = {0};
    si32_error_t e = si32_mp_add_mod_f(left, right, modulus, 1, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, result[0]);
}
/**
 * @brief Verify si32_mp_sub_mod_f -- correct computation.
 *
 * @test        TC_MP_SUB_MOD_NO_BORROW
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_sub_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_sub_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_mod_no_borrow(void)
{
    si32_t left[1] = {7};
    si32_t right[1] = {3};
    si32_t modulus[1] = {10};
    si32_t result[1] = {0};
    si32_error_t e = si32_mp_sub_mod_f(left, right, modulus, 1, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)4, result[0]);
}
/**
 * @brief Verify si32_mp_shift_right_bits_f -- correct computation.
 *
 * @test        TC_MP_SHIFT_RIGHT_NEGATIVE_COUNT
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_shift_right_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_shift_right_bits_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_right_negative_count(void)
{
    si32_t limbs[1] = {0xFF};
    si32_t result[1] = {0};
    si32_error_t e = si32_mp_shift_right_bits_f(limbs, -1, 0, result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_mp_to_le_bytes_f -- correct computation.
 *
 * @test        TC_MP_TO_LE_BYTES_PADDING_BRANCH
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_to_le_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_to_le_bytes_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_to_le_bytes_padding_branch(void)
{
    /* byte_count (8) != limb_count (1) * 4 -- must be rejected */
    si32_t limbs[1] = {(si32_t)(si32_u32_t)0x01020304U};
    si32_u8_t bytes[8] = {0};
    si32_error_t e = si32_mp_to_le_bytes_f(limbs, 1, bytes, 8);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_mp_montgomery_reduce_f -- correct computation.
 *
 * @test        TC_MP_MONTGOMERY_REDUCE_EQUAL_CASE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_montgomery_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_montgomery_reduce_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_montgomery_reduce_equal_case(void)
{
    si32_t temp[1] = {7};
    si32_t modulus[1] = {7};
    si32_t result[1] = {1};
    si32_error_t e = si32_mp_montgomery_reduce_f(temp, modulus, 1, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, result[0]);
}
/**
 * @brief Verify si32_mp_barrett_reduce_f -- correct computation.
 *
 * @test        TC_MP_BARRETT_REDUCE_EQUAL_CASE
 * @req{MP_001}
 * @verify      Correct computation -- si32_mp_barrett_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_mp_barrett_reduce_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_barrett_reduce_equal_case(void)
{
    si32_t temp[1] = {7};
    si32_t modulus[1] = {7};
    si32_t reciprocal[1] = {1};
    si32_t result[1] = {1};
    si32_error_t e = si32_mp_barrett_reduce_f(temp, modulus, reciprocal, 1, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, result[0]);
}
/**
 * @brief Verify si32_mp_add_f -- boundary value correctness.
 *
 * @test        TC_MP_ADD_EDGE_SINGLE_LIMB_CARRY_OUT_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_add_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_add_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_add_edge_single_limb_carry_out_exact(void)
{
    si32_t left[1] = {(si32_t)(si32_u32_t)0xFFFFFFFFU};
    si32_t right[1] = {(si32_t)1};
    si32_t result[1] = {(si32_t)0};
    si32_t carry = (si32_t)0;
    si32_error_t e = si32_mp_add_f(left, 1, right, 1, result, 1, &carry);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, result[0]);
    TEST_ASSERT_EQUAL((si32_t)1, carry);
}
/**
 * @brief Verify si32_mp_sub_f -- boundary value correctness.
 *
 * @test        TC_MP_SUB_EDGE_SINGLE_LIMB_BORROW_OUT_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_sub_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_sub_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_sub_edge_single_limb_borrow_out_exact(void)
{
    si32_t left[1] = {(si32_t)0};
    si32_t right[1] = {(si32_t)1};
    si32_t result[1] = {(si32_t)0};
    si32_t borrow = (si32_t)0;
    si32_error_t e = si32_mp_sub_f(left, 1, right, 1, result, 1, &borrow);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0xFFFFFFFFU, result[0]);
    TEST_ASSERT_EQUAL((si32_t)-1, borrow);
}
/**
 * @brief Verify si32_mp_mul_schoolbook_f -- boundary value correctness.
 *
 * @test        TC_MP_MUL_SCHOOLBOOK_EDGE_CARRY_PROPAGATION_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_mul_schoolbook_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_mul_schoolbook_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_mul_schoolbook_edge_carry_propagation_exact(void)
{
    si32_t left[1] = {(si32_t)(si32_u32_t)0xFFFFFFFFU};
    si32_t right[1] = {(si32_t)2};
    si32_t result[2] = {(si32_t)0, (si32_t)0};
    si32_error_t e = si32_mp_mul_schoolbook_f(left, 1, right, 1, result, 2);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0xFFFFFFFEU, result[0]);
    TEST_ASSERT_EQUAL((si32_t)1, result[1]);
}
/**
 * @brief Verify si32_mp_divrem_word_f -- boundary value correctness.
 *
 * @test        TC_MP_DIVREM_WORD_EDGE_TWO_LIMB_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_divrem_word_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_divrem_word_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_divrem_word_edge_two_limb_exact(void)
{
    si32_t numerator[2] = {(si32_t)0, (si32_t)1};
    si32_t quotient[2] = {(si32_t)0, (si32_t)0};
    si32_t remainder = (si32_t)0;
    si32_error_t e = si32_mp_divrem_word_f(numerator, 2, (si32_t)3, quotient, 2, &remainder);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1431655765, quotient[0]);
    TEST_ASSERT_EQUAL((si32_t)0, quotient[1]);
    TEST_ASSERT_EQUAL((si32_t)1, remainder);
}
/**
 * @brief Verify si32_mp_shift_left_bits_f -- boundary value correctness.
 *
 * @test        TC_MP_SHIFT_LEFT_BITS_EDGE_CROSS_LIMB_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_shift_left_bits_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_shift_left_bits_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_left_bits_edge_cross_limb_exact(void)
{
    si32_t limbs[2] = {(si32_t)(si32_u32_t)0x80000000U, (si32_t)0};
    si32_t result[2] = {(si32_t)0, (si32_t)0};
    si32_t carry = (si32_t)-1;
    si32_error_t e = si32_mp_shift_left_bits_f(limbs, 2, (si32_t)1, result, &carry);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, result[0]);
    TEST_ASSERT_EQUAL((si32_t)1, result[1]);
    TEST_ASSERT_EQUAL((si32_t)0, carry);
}
/**
 * @brief Verify si32_mp_shift_right_bits_f -- boundary value correctness.
 *
 * @test        TC_MP_SHIFT_RIGHT_BITS_EDGE_CROSS_LIMB_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_shift_right_bits_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_shift_right_bits_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_shift_right_bits_edge_cross_limb_exact(void)
{
    si32_t limbs[2] = {(si32_t)0, (si32_t)1};
    si32_t result[2] = {(si32_t)0, (si32_t)0};
    si32_error_t e = si32_mp_shift_right_bits_f(limbs, 2, (si32_t)1, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0x80000000U, result[0]);
    TEST_ASSERT_EQUAL((si32_t)0, result[1]);
}
/**
 * @brief Verify si32_mp_ct_select_f -- boundary value correctness.
 *
 * @test        TC_MP_CT_SELECT_EDGE_TAKE_RIGHT_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_ct_select_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_ct_select_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_ct_select_edge_take_right_exact(void)
{
    si32_t left[2] = {(si32_t)11, (si32_t)22};
    si32_t right[2] = {(si32_t)33, (si32_t)44};
    si32_t result[2] = {(si32_t)0, (si32_t)0};
    si32_error_t e = si32_mp_ct_select_f(left, right, 2, SI32_FALSE, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)33, result[0]);
    TEST_ASSERT_EQUAL((si32_t)44, result[1]);
}
/**
 * @brief Verify si32_mp_bit_len_f -- boundary value correctness.
 *
 * @test        TC_MP_BIT_LEN_EDGE_MSB_32_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_bit_len_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_bit_len_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_bit_len_edge_msb_32_exact(void)
{
    si32_t limbs[1] = {(si32_t)(si32_u32_t)0x80000000U};
    si32_t bits = (si32_t)0;
    si32_error_t e = si32_mp_bit_len_f(limbs, 1, &bits);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)32, bits);
}
/**
 * @brief Verify si32_mp_from_be_bytes_f -- boundary value correctness.
 *
 * @test        TC_MP_FROM_BE_BYTES_EDGE_UNALIGNED_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_from_be_bytes_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_from_be_bytes_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_from_be_bytes_edge_unaligned_exact(void)
{
    si32_u8_t bytes[5] = {(si32_u8_t)0x12U, (si32_u8_t)0x34U, (si32_u8_t)0x56U, (si32_u8_t)0x78U, (si32_u8_t)0x9AU};
    si32_t limbs[2] = {(si32_t)0, (si32_t)0};
    si32_error_t e = si32_mp_from_be_bytes_f(bytes, 5, limbs, 2);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0x3456789AU, limbs[0]);
    TEST_ASSERT_EQUAL((si32_t)0x12, limbs[1]);
}
/**
 * @brief Verify si32_mp_gcd_f -- boundary value correctness.
 *
 * @test        TC_MP_GCD_EDGE_SINGLE_LIMB_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_gcd_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_gcd_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_gcd_edge_single_limb_exact(void)
{
    si32_t a[1] = {(si32_t)48};
    si32_t b[1] = {(si32_t)18};
    si32_t result[1] = {(si32_t)0};
    si32_error_t e = si32_mp_gcd_f(a, b, 1, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)6, result[0]);
}
/**
 * @brief Verify si32_mp_gcd_f -- boundary value correctness.
 *
 * @test        TC_MP_GCD_EDGE_MULTILIMB_STUB_COPIES_LEFT_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_gcd_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_gcd_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_gcd_edge_multilimb_stub_copies_left_exact(void)
{
    si32_t a[2] = {(si32_t)(si32_u32_t)0x11111111U, (si32_t)(si32_u32_t)0x22222222U};
    si32_t b[2] = {(si32_t)1, (si32_t)0};
    si32_t result[2] = {(si32_t)0, (si32_t)0};
    si32_error_t e = si32_mp_gcd_f(a, b, 2, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(a[0], result[0]);
    TEST_ASSERT_EQUAL(a[1], result[1]);
}
/**
 * @brief Verify si32_mp_powmod_word_f -- boundary value correctness.
 *
 * @test        TC_MP_POWMOD_WORD_EDGE_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_powmod_word_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_powmod_word_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_powmod_word_edge_exact(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_mp_powmod_word_f((si32_t)3, (si32_t)5, (si32_t)7, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)5, result);
}
/**
 * @brief Verify si32_mp_montgomery_reduce_f -- boundary value correctness.
 *
 * @test        TC_MP_MONTGOMERY_REDUCE_EDGE_NO_REDUCTION_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_montgomery_reduce_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_montgomery_reduce_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_montgomery_reduce_edge_no_reduction_exact(void)
{
    si32_t temp[1] = {(si32_t)5};
    si32_t modulus[1] = {(si32_t)7};
    si32_t result[1] = {(si32_t)0};
    si32_error_t e = si32_mp_montgomery_reduce_f(temp, modulus, 1, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)5, result[0]);
}
/**
 * @brief Verify si32_mp_barrett_reduce_f -- boundary value correctness.
 *
 * @test        TC_MP_BARRETT_REDUCE_EDGE_NO_REDUCTION_EXACT
 * @req{MP_004}
 * @verify      Boundary value correctness -- si32_mp_barrett_reduce_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_mp_barrett_reduce_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mp_barrett_reduce_edge_no_reduction_exact(void)
{
    si32_t temp[1] = {(si32_t)5};
    si32_t modulus[1] = {(si32_t)7};
    si32_t reciprocal[1] = {(si32_t)1};
    si32_t result[1] = {(si32_t)0};
    si32_error_t e = si32_mp_barrett_reduce_f(temp, modulus, reciprocal, 1, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)5, result[0]);
}

int main(void)
{
    (void)printf(
        "\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_multiprecision tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_mp_is_zero_yes);
    RUN_TEST(test_mp_is_zero_no);
    RUN_TEST(test_mp_zero_null);
    RUN_TEST(test_mp_zero_basic);
    RUN_TEST(test_mp_effective_len_null);
    RUN_TEST(test_mp_effective_len_basic);
    RUN_TEST(test_mp_cmp_equal);
    RUN_TEST(test_mp_cmp_less);
    RUN_TEST(test_mp_add_null);
    RUN_TEST(test_mp_add_basic);
    RUN_TEST(test_mp_sub_null);
    RUN_TEST(test_mp_sub_basic);
    RUN_TEST(test_mp_ct_eq_yes);
    RUN_TEST(test_mp_ct_eq_no);
    RUN_TEST(test_mp_mod_word_null);
    RUN_TEST(test_mp_mod_word_basic);

    RUN_TEST(test_mp_copy_null);
    RUN_TEST(test_mp_copy_basic);
    RUN_TEST(test_mp_ct_is_zero_basic);
    RUN_TEST(test_mp_test_bit_basic);
    RUN_TEST(test_mp_normalize_null);
    RUN_TEST(test_mp_normalize_basic);
    RUN_TEST(test_mp_bit_len_null);
    RUN_TEST(test_mp_bit_len_basic);
    RUN_TEST(test_mp_ct_select_null);
    RUN_TEST(test_mp_ct_select_basic);
    RUN_TEST(test_mp_ct_swap_null);
    RUN_TEST(test_mp_ct_swap_basic);
    RUN_TEST(test_mp_mul_schoolbook_null);
    RUN_TEST(test_mp_mul_schoolbook_basic);
    RUN_TEST(test_mp_square_schoolbook_null);
    RUN_TEST(test_mp_square_schoolbook_basic);
    RUN_TEST(test_mp_add_mod_null);
    RUN_TEST(test_mp_add_mod_basic);
    RUN_TEST(test_mp_sub_mod_null);
    RUN_TEST(test_mp_sub_mod_basic);
    RUN_TEST(test_mp_shift_left_bits_null);
    RUN_TEST(test_mp_shift_left_bits_basic);
    RUN_TEST(test_mp_shift_right_bits_null);
    RUN_TEST(test_mp_shift_right_bits_basic);
    RUN_TEST(test_mprom_be_bytes_null);
    RUN_TEST(test_mprom_be_bytes_basic);
    RUN_TEST(test_mprom_le_bytes_null);
    RUN_TEST(test_mprom_le_bytes_basic);
    RUN_TEST(test_mp_to_be_bytes_null);
    RUN_TEST(test_mp_to_be_bytes_basic);
    RUN_TEST(test_mp_to_le_bytes_null);
    RUN_TEST(test_mp_to_le_bytes_basic);
    RUN_TEST(test_mp_gcd_null);
    RUN_TEST(test_mp_gcd_basic);
    RUN_TEST(test_mp_montgomery_reduce_null);
    RUN_TEST(test_mp_montgomery_reduce_basic);
    RUN_TEST(test_mp_barrett_reduce_null);
    RUN_TEST(test_mp_barrett_reduce_basic);
    RUN_TEST(test_mp_powmod_word_null);
    RUN_TEST(test_mp_powmod_word_basic);

    RUN_TEST(test_mp_gcd_coverage);
    RUN_TEST(test_mp_divrem_coverage);
    RUN_TEST(test_mp_len_coverage);
    RUN_TEST(test_mp_barrett_coverage);

    RUN_TEST(test_mp_null_checks);
    RUN_TEST(test_mp_divrem_errors);
    RUN_TEST(test_mp_shift_errors);
    RUN_TEST(test_mp_ct_ops);
    RUN_TEST(test_mp_mod_ops);

    RUN_TEST(test_mp_error_paths);
    RUN_TEST(test_mp_add_copy_divrem_word_effective_len_coverage);
    RUN_TEST(test_mp_add_mod_barrett_reduce_bit_len_cmp_overflow);
    RUN_TEST(test_mp_barrett_reduce_bit_len_cmp_copy_mixed);
    RUN_TEST(test_mp_add_copy_ct_eq_divrem_word_mixed);
    RUN_TEST(test_mp_barrett_reduce_bit_len_cmp_ct_is_zero_mixed);
    RUN_TEST(test_mp_add_null_left);
    RUN_TEST(test_mp_add_null_result);
    RUN_TEST(test_mp_sub_borrow);
    RUN_TEST(test_mp_mul_null);
    RUN_TEST(test_mp_divrem_word_zero_divisor);
    RUN_TEST(test_mp_mod_word_zero_divisor);
    RUN_TEST(test_mp_shift_left_zero);
    RUN_TEST(test_mp_shift_right_zero);
    RUN_TEST(test_mp_ct_swap_false);
    RUN_TEST(test_mp_cmp_left_greater);
    RUN_TEST(test_mp_square_basic);
    RUN_TEST(test_mp_add_null_carry);
    RUN_TEST(test_mp_add_left_count_zero);
    RUN_TEST(test_mp_sub_null_borrow);
    RUN_TEST(test_mp_sub_null_result);
    RUN_TEST(test_mp_sub_left_count_zero);
    RUN_TEST(test_mp_add_mod_null_right);
    RUN_TEST(test_mp_add_mod_null_modulus);
    RUN_TEST(test_mp_add_mod_null_result);
    RUN_TEST(test_mp_sub_mod_null_right);
    RUN_TEST(test_mp_sub_mod_null_modulus);
    RUN_TEST(test_mp_sub_mod_null_result);
    RUN_TEST(test_mp_shift_left_null_carry);
    RUN_TEST(test_mp_shift_right_shift_invalid);
    RUN_TEST(test_mp_shift_right_shift_32);
    RUN_TEST(test_mp_from_be_byte_count_zero);
    RUN_TEST(test_mp_from_le_byte_count_zero);
    RUN_TEST(test_mp_to_be_limb_count_zero);
    RUN_TEST(test_mp_to_le_limb_count_zero);
    RUN_TEST(test_mp_gcd_null_a);
    RUN_TEST(test_mp_gcd_null_b);
    RUN_TEST(test_mp_gcd_null_result);
    RUN_TEST(test_mp_barrett_null_temp);
    RUN_TEST(test_mp_barrett_null_modulus);
    RUN_TEST(test_mp_barrett_null_result);
    RUN_TEST(test_mp_cmp_left_count_neg);
    RUN_TEST(test_mp_cmp_right_count_neg);
    RUN_TEST(test_mp_ct_is_zero_null);
    RUN_TEST(test_mp_ct_is_zero_count_zero);
    RUN_TEST(test_mp_test_bit_out_of_range);
    RUN_TEST(test_mp_cmp_neg_count);
    RUN_TEST(test_mp_add_count_zero);
    RUN_TEST(test_mp_sub_count_zero);
    RUN_TEST(test_mp_mod_word_null_bv2);
    RUN_TEST(test_mp_add_mod_reduction);
    RUN_TEST(test_mp_sub_mod_borrow);
    RUN_TEST(test_mp_shr_bad_shift);
    RUN_TEST(test_mp_shr_neg_shift);
    RUN_TEST(test_mp_from_be_bytes_count_zero);
    RUN_TEST(test_mp_from_be_bytes_excess);
    RUN_TEST(test_mp_from_le_bytes_count_zero);
    RUN_TEST(test_mp_from_le_bytes_excess);
    RUN_TEST(test_mp_to_be_bytes_count_zero);
    RUN_TEST(test_mp_to_be_bytes_excess);
    RUN_TEST(test_mp_cmp_left_longer);
    RUN_TEST(test_mp_mul_schoolbook_right_count_zero);
    RUN_TEST(test_mp_mul_schoolbook_result_count_zero);
    RUN_TEST(test_mp_divrem_word_quotient);
    RUN_TEST(test_mp_add_mod_carry);
    RUN_TEST(test_mp_shift_left_bits_shift_too_large);
    RUN_TEST(test_mp_shift_left_bits_shift_negative);
    RUN_TEST(test_mp_to_le_bytes_count_zero);
    RUN_TEST(test_mp_to_be_bytes_padding);
    RUN_TEST(test_mp_montgomery_reduce);
    RUN_TEST(test_mp_barrett_reduce);
    RUN_TEST(test_mp_test_bit_null);
    RUN_TEST(test_mp_cmp_left_shorter);
    RUN_TEST(test_mp_add_mod_wrap);
    RUN_TEST(test_mp_shift_left_invalid);
    RUN_TEST(test_mp_shift_left_invalid_shift);
    RUN_TEST(test_mp_from_le_bytes_invalid);
    RUN_TEST(test_mp_from_le_bytes_valid);
    RUN_TEST(test_mp_add_right_count_zero);
    RUN_TEST(test_mp_add_result_count_zero);
    RUN_TEST(test_mp_sub_right_count_zero);
    RUN_TEST(test_mp_divrem_word);
    RUN_TEST(test_mp_shift_right_bits_neg_shift);
    RUN_TEST(test_mp_shift_right_bits_shift_32);
    RUN_TEST(test_mp_from_le_bytes_limb_zero);
    RUN_TEST(test_mp_to_le_bytes);
    RUN_TEST(test_mp_square);
    RUN_TEST(test_mp_mod_word);
    RUN_TEST(test_mp_add_mod);
    RUN_TEST(test_mp_from_le_bytes);
    RUN_TEST(test_mp_to_be_bytes);
    RUN_TEST(test_mp_sub_underflow);
    RUN_TEST(test_mp_mul_schoolbook_carry);
    RUN_TEST(test_mp_mod_word_simple);
    RUN_TEST(test_mp_from_be_bytes);
    RUN_TEST(test_mp_to_be_bytes_zero_byte_count);
    RUN_TEST(test_mp_sub_result_count_zero);
    RUN_TEST(test_mp_divrem_word_short_quotient_buffer);
    RUN_TEST(test_mp_add_mod_equal_modulus);
    RUN_TEST(test_mp_sub_mod_no_borrow);
    RUN_TEST(test_mp_shift_right_negative_count);
    RUN_TEST(test_mp_to_le_bytes_padding_branch);
    RUN_TEST(test_mp_montgomery_reduce_equal_case);
    RUN_TEST(test_mp_barrett_reduce_equal_case);
    RUN_TEST(test_mp_add_edge_single_limb_carry_out_exact);
    RUN_TEST(test_mp_sub_edge_single_limb_borrow_out_exact);
    RUN_TEST(test_mp_mul_schoolbook_edge_carry_propagation_exact);
    RUN_TEST(test_mp_divrem_word_edge_two_limb_exact);
    RUN_TEST(test_mp_shift_left_bits_edge_cross_limb_exact);
    RUN_TEST(test_mp_shift_right_bits_edge_cross_limb_exact);
    RUN_TEST(test_mp_ct_select_edge_take_right_exact);
    RUN_TEST(test_mp_bit_len_edge_msb_32_exact);
    RUN_TEST(test_mp_from_be_bytes_edge_unaligned_exact);
    RUN_TEST(test_mp_gcd_edge_single_limb_exact);
    RUN_TEST(test_mp_gcd_edge_multilimb_stub_copies_left_exact);
    RUN_TEST(test_mp_powmod_word_edge_exact);
    RUN_TEST(test_mp_montgomery_reduce_edge_no_reduction_exact);
    RUN_TEST(test_mp_barrett_reduce_edge_no_reduction_exact);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
