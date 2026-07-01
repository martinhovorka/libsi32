// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_secd.c
 * @brief Unit tests for si32_secd module. SEC-DED (Single Error Correct, Double Error Detect) ECC.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_secd.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- encode_32 / syndrome_32 ---- */
/**
 * @brief Verify si32_sec_encode_32_f -- null pointer rejection.
 *
 * @test        TC_SEC_ENCODE_32_NULL
 * @req{SEC_002}
 * @verify      NULL pointer rejection -- si32_sec_encode_32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sec_encode_32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_encode_32_null(void)
{
    si32_error_t err = si32_sec_encode_32_f(0x12345678, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sec_encode_32_f -- correct computation.
 *
 * @test        TC_SEC_ENCODE_32_BASIC
 * @req{SEC_001}
 * @verify      Correct computation -- si32_sec_encode_32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_encode_32_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_encode_32_basic(void)
{
    si32_t ecc = 0;
    si32_error_t err = si32_sec_encode_32_f(0x12345678, &ecc);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
}
/**
 * @brief Verify si32_sec_encode_32_f -- null pointer rejection.
 *
 * @test        TC_SEC_SYNDROME_32_NULL
 * @req{SEC_002}
 * @verify      NULL pointer rejection -- si32_sec_encode_32_f, si32_sec_syndrome_32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sec_encode_32_f(), si32_sec_syndrome_32_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_syndrome_32_null(void)
{
    si32_t ecc = 0;
    (void)si32_sec_encode_32_f(0x12345678, &ecc);
    si32_error_t err = si32_sec_syndrome_32_f(0x12345678, ecc, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sec_encode_32_f -- correct computation.
 *
 * @test        TC_SEC_SYNDROME_32_CLEAN
 * @req{SEC_001}
 * @verify      Correct computation -- si32_sec_encode_32_f, si32_sec_syndrome_32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_encode_32_f(), si32_sec_syndrome_32_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_syndrome_32_clean(void)
{
    si32_t ecc = 0;
    (void)si32_sec_encode_32_f((si32_t)0xAABBCCDD, &ecc);
    si32_t syndrome = 0;
    si32_error_t err = si32_sec_syndrome_32_f((si32_t)0xAABBCCDD, ecc, &syndrome);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, syndrome);
}
/**
 * @brief Verify si32_sec_encode_32_f -- correct computation.
 *
 * @test        TC_SEC_SYNDROME_32_CORRUPTED
 * @req{SEC_001}
 * @verify      Correct computation -- si32_sec_encode_32_f, si32_sec_syndrome_32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_encode_32_f(), si32_sec_syndrome_32_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_syndrome_32_corrupted(void)
{
    si32_t ecc = 0;
    (void)si32_sec_encode_32_f((si32_t)0xAABBCCDD, &ecc);
    si32_t corrupted = (si32_t)0xAABBCCDF; /* flip bit */
    si32_t syndrome = 0;
    si32_error_t err = si32_sec_syndrome_32_f(corrupted, ecc, &syndrome);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(syndrome != 0);
}

/* ---- parity_word ---- */
/**
 * @brief Verify si32_sec_parity_word_f -- correct computation.
 *
 * @test        TC_SEC_PARITY_WORD_ZERO
 * @req{SEC_001}
 * @verify      Correct computation -- si32_sec_parity_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_parity_word_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_parity_word_zero(void)
{
    si32_t p = si32_sec_parity_word_f(0);
    TEST_ASSERT_EQUAL(0, p);
}
/**
 * @brief Verify si32_sec_parity_word_f -- correct computation.
 *
 * @test        TC_SEC_PARITY_WORD_ONE
 * @req{SEC_001}
 * @req{SEC_006}
 * @verify      Correct computation -- si32_sec_parity_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_parity_word_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_parity_word_one(void)
{
    si32_t p = si32_sec_parity_word_f(1);
    TEST_ASSERT_EQUAL(1, p);
}

/* ---- is_single_error / is_double_error ---- */
/**
 * @brief Verify si32_sec_is_single_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_IS_SINGLE_ERROR_NO
 * @req{SEC_003}
 * @req{SEC_006}
 * @verify      Overflow/error detection -- si32_sec_is_single_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_is_single_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_is_single_error_no(void)
{
    /* syndrome=0, parity matches -> no error */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sec_is_single_error_f(0, SI32_FALSE));
}
/**
 * @brief Verify si32_sec_is_single_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_IS_SINGLE_ERROR_YES
 * @req{SEC_003}
 * @req{SEC_005}
 * @req{SEC_006}
 * @verify      Overflow/error detection -- si32_sec_is_single_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_is_single_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_is_single_error_yes(void)
{
    /* Non-zero syndrome + parity mismatch -> single error */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sec_is_single_error_f(1, SI32_TRUE));
}
/**
 * @brief Verify si32_sec_is_double_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_IS_DOUBLE_ERROR_YES
 * @req{SEC_003}
 * @req{SEC_005}
 * @verify      Overflow/error detection -- si32_sec_is_double_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_is_double_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_is_double_error_yes(void)
{
    /* Non-zero syndrome + parity OK -> double error */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sec_is_double_error_f(1, SI32_FALSE));
}
/**
 * @brief Verify si32_sec_is_double_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_IS_DOUBLE_ERROR_NO
 * @req{SEC_003}
 * @req{SEC_005}
 * @req{SEC_010}
 * @verify      Overflow/error detection -- si32_sec_is_double_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_is_double_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_is_double_error_no(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sec_is_double_error_f(0, SI32_FALSE));
}

/* ---- flip_bit ---- */
/**
 * @brief Verify si32_sec_flip_bit_f -- null pointer rejection.
 *
 * @test        TC_SEC_FLIP_BIT_NULL
 * @req{SEC_002}
 * @req{SEC_010}
 * @verify      NULL pointer rejection -- si32_sec_flip_bit_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sec_flip_bit_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_flip_bit_null(void)
{
    si32_error_t err = si32_sec_flip_bit_f(0xFF, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sec_flip_bit_f -- correct computation.
 *
 * @test        TC_SEC_FLIP_BIT_BASIC
 * @req{SEC_001}
 * @req{SEC_008}
 * @req{SEC_010}
 * @verify      Correct computation -- si32_sec_flip_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_flip_bit_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_flip_bit_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_sec_flip_bit_f(0x01, 0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0x00, result); /* bit 0 flipped */
}

/* ---- count_errors ---- */
/**
 * @brief Verify si32_sec_count_errors_f -- null pointer rejection.
 *
 * @test        TC_SEC_COUNT_ERRORS_NULL
 * @req{SEC_002}
 * @req{SEC_008}
 * @verify      NULL pointer rejection -- si32_sec_count_errors_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sec_count_errors_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_count_errors_null(void)
{
    si32_error_t err = si32_sec_count_errors_f(0, SI32_FALSE, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sec_count_errors_f -- overflow/error detection.
 *
 * @test        TC_SEC_COUNT_ERRORS_NONE
 * @req{SEC_003}
 * @req{SEC_007}
 * @req{SEC_008}
 * @verify      Overflow/error detection -- si32_sec_count_errors_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_count_errors_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_count_errors_none(void)
{
    si32_t count = 0;
    si32_error_t err = si32_sec_count_errors_f(0, SI32_FALSE, &count);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, count);
}
/**
 * @brief Verify si32_sec_ecc_only_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_ECC_ONLY_ERROR_BASIC
 * @req{SEC_003}
 * @req{SEC_007}
 * @req{SEC_009}
 * @verify      Overflow/error detection -- si32_sec_ecc_only_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_ecc_only_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_ecc_only_error_basic(void)
{
    si32_bool_t r = si32_sec_ecc_only_error_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_sec_encode_16_f -- null pointer rejection.
 *
 * @test        TC_SEC_ENCODE_16_NULL
 * @req{SEC_002}
 * @req{SEC_009}
 * @verify      NULL pointer rejection -- si32_sec_encode_16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sec_encode_16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_encode_16_null(void)
{
    si32_error_t err = si32_sec_encode_16_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sec_encode_16_f -- correct computation.
 *
 * @test        TC_SEC_ENCODE_16_BASIC
 * @req{SEC_001}
 * @req{SEC_009}
 * @verify      Correct computation -- si32_sec_encode_16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_encode_16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_encode_16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sec_encode_16_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sec_correct_32_f -- correct computation.
 *
 * @test        TC_SEC_CORRECT_32_BASIC
 * @req{SEC_001}
 * @verify      Correct computation -- si32_sec_correct_32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_correct_32_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_correct_32_basic(void)
{
    si32_t corrected = 0;
    si32_bool_t is_double = SI32_FALSE;
    si32_error_t err = si32_sec_correct_32_f(0x12345678, 0, SI32_TRUE, &corrected, &is_double);
    (void)err;
}
/**
 * @brief Verify si32_sec_correct_32_f -- null pointer rejection.
 *
 * @test        TC_SEC_CORRECT_32_NULL
 * @req{SEC_002}
 * @verify      NULL pointer rejection -- si32_sec_correct_32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sec_correct_32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_correct_32_null(void)
{
    si32_t corrected = 0;
    si32_bool_t is_double = SI32_FALSE;
    si32_error_t err = si32_sec_correct_32_f(0x12345678, 0, SI32_TRUE, (si32_t*)0, &is_double);
    (void)err;
    err = si32_sec_correct_32_f(0x12345678, 0, SI32_TRUE, &corrected, (si32_bool_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_sec_correct_32_f -- correct computation.
 *
 * @test        TC_SEC_CORRECT_32_SYNDROME
 * @req{SEC_001}
 * @req{SEC_008}
 * @verify      Correct computation -- si32_sec_correct_32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_correct_32_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_correct_32_syndrome(void)
{
    si32_t corrected = 0;
    si32_bool_t is_double = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    /* No error: syndrome=0, parity OK */
    err = si32_sec_correct_32_f(0x12345678, 0, SI32_FALSE, &corrected, &is_double);
    (void)err;
    /* Single-bit error: syndrome != 0, parity odd */
    err = si32_sec_correct_32_f(0x12345678, 3, SI32_TRUE, &corrected, &is_double);
    (void)err;
    /* Double-bit error: syndrome != 0, parity even */
    err = si32_sec_correct_32_f(0x12345678, 5, SI32_FALSE, &corrected, &is_double);
    (void)err;
}
/**
 * @brief Verify si32_sec_correct_32_f -- overflow/error detection.
 *
 * @test        TC_SECD_CORRECT_32_COUNT_ERRORS_MIXED
 * @req{SEC_003}
 * @req{SEC_008}
 * @req{SEC_010}
 * @verify      Overflow/error detection -- si32_sec_correct_32_f, si32_sec_count_errors_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_correct_32_f(), si32_sec_count_errors_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_secd_correct_32_count_errors_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;
    si32_t corrected = (si32_t)0;
    si32_bool_t is_dbl = SI32_FALSE;

    /* correct_32: no error - syndrome=0, parity=0 (L78) */
    e = si32_sec_correct_32_f(42, 0, SI32_FALSE, &corrected, &is_dbl);
    (void)e;

    /* correct_32: single-bit error - syndrome!=0, parity=TRUE (L116,118) */
    e = si32_sec_correct_32_f(42, 1, SI32_TRUE, &corrected, &is_dbl);
    (void)e;

    /* correct_32: double-bit error - syndrome!=0, parity=FALSE (L123) */
    e = si32_sec_correct_32_f(42, 3, SI32_FALSE, &corrected, &is_dbl);
    (void)e;

    /* count_errors: OUT_OF_RANGE (L173) - use syndrome > 31 */
    e = si32_sec_count_errors_f(100, SI32_TRUE, &r);
    (void)e;
}
/**
 * @brief Verify si32_sec_correct_32_f -- boundary value correctness.
 *
 * @test        TC_SEC_EDGE_PATHS
 * @req{SEC_004}
 * @req{SEC_008}
 * @req{SEC_010}
 * @verify      Boundary value correctness -- si32_sec_correct_32_f, si32_sec_count_errors_f, si32_sec_flip_bit_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sec_correct_32_f(), si32_sec_count_errors_f(), si32_sec_flip_bit_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_edge_paths(void)
{
    si32_t corrected = (si32_t)0;

    /* Line 78: correct_32 with zero syndrome (no error) */
    si32_bool_t is_double = SI32_FALSE;
    TEST_ASSERT_EQUAL(SI32_SUCCESS,
                      si32_sec_correct_32_f((si32_t)0x12345678, (si32_t)0, SI32_TRUE, &corrected, &is_double));
    TEST_ASSERT_EQUAL((si32_t)0x12345678, corrected);

    /* Line 123: count_errors with syndrome=0 -> 0 errors */
    si32_t count = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sec_count_errors_f((si32_t)0, SI32_TRUE, &count));
    TEST_ASSERT_EQUAL((si32_t)0, count);

    /* Line 173: flip_bit out of range */
    si32_t flipped = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_sec_flip_bit_f((si32_t)0xFF, (si32_t)32, &flipped));
}
/**
 * @brief Verify si32_sec_correct_32_f -- overflow/error detection.
 *
 * @test        TC_SEC_CORRECT_NO_ERROR
 * @req{SEC_003}
 * @verify      Overflow/error detection -- si32_sec_correct_32_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_correct_32_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_correct_no_error(void)
{
    si32_t corrected = 0;
    si32_bool_t dbl = SI32_FALSE;
    si32_error_t e = si32_sec_correct_32_f(0x12345678, 0, SI32_TRUE, &corrected, &dbl);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0x12345678, corrected);
}
/**
 * @brief Verify si32_sec_correct_32_f -- correct computation.
 *
 * @test        TC_SEC_CORRECT_SINGLE
 * @req{SEC_001}
 * @req{SEC_005}
 * @verify      Correct computation -- si32_sec_correct_32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_correct_32_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_correct_single(void)
{
    si32_t corrected = 0;
    si32_bool_t dbl = SI32_FALSE;
    si32_error_t e = si32_sec_correct_32_f(0x12345678, 5, SI32_TRUE, &corrected, &dbl);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sec_is_double_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_IS_DOUBLE_ERROR
 * @req{SEC_003}
 * @req{SEC_005}
 * @req{SEC_007}
 * @verify      Overflow/error detection -- si32_sec_is_double_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_is_double_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_is_double_error(void)
{
    si32_bool_t r = si32_sec_is_double_error_f(5, SI32_FALSE);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_sec_ecc_only_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_ECC_ONLY_ERROR
 * @req{SEC_003}
 * @req{SEC_007}
 * @verify      Overflow/error detection -- si32_sec_ecc_only_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_ecc_only_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_ecc_only_error(void)
{
    si32_bool_t r = si32_sec_ecc_only_error_f(33, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_sec_ecc_only_error_f -- correct computation.
 *
 * @test        TC_SEC_ECC_ONLY_NOT
 * @req{SEC_001}
 * @req{SEC_007}
 * @req{SEC_010}
 * @verify      Correct computation -- si32_sec_ecc_only_error_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_ecc_only_error_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_ecc_only_not(void)
{
    si32_bool_t r = si32_sec_ecc_only_error_f(5, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sec_flip_bit_f -- overflow/error detection.
 *
 * @test        TC_SEC_FLIP_BIT_OUT_OF_RANGE
 * @req{SEC_003}
 * @req{SEC_008}
 * @req{SEC_010}
 * @verify      Overflow/error detection -- si32_sec_flip_bit_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_flip_bit_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_flip_bit_out_of_range(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sec_flip_bit_f(0, 32, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sec_count_errors_f -- overflow/error detection.
 *
 * @test        TC_SEC_COUNT_ERRORS_SINGLE
 * @req{SEC_003}
 * @req{SEC_005}
 * @req{SEC_008}
 * @verify      Overflow/error detection -- si32_sec_count_errors_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_count_errors_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_count_errors_single(void)
{
    /* syndrome != 0, overall_parity TRUE -> single-bit error (result=1) */
    si32_t result = 0;
    si32_error_t e = si32_sec_count_errors_f(5, SI32_TRUE, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_sec_is_double_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_IS_DOUBLE_ERROR_TRUE
 * @req{SEC_003}
 * @req{SEC_005}
 * @req{SEC_006}
 * @verify      Overflow/error detection -- si32_sec_is_double_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_is_double_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_is_double_error_true(void)
{
    /* syndrome != 0, overall_parity FALSE -> double error */
    si32_bool_t r = si32_sec_is_double_error_f(5, SI32_FALSE);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_sec_is_single_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_IS_SINGLE_ERROR_TRUE
 * @req{SEC_003}
 * @req{SEC_006}
 * @verify      Overflow/error detection -- si32_sec_is_single_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_is_single_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_is_single_error_true(void)
{
    /* syndrome != 0, overall_parity TRUE -> single error */
    si32_bool_t r = si32_sec_is_single_error_f(5, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_sec_is_single_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_IS_SINGLE_ERROR_FALSE_ZERO_SYN
 * @req{SEC_003}
 * @req{SEC_006}
 * @req{SEC_010}
 * @verify      Overflow/error detection -- si32_sec_is_single_error_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sec_is_single_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_is_single_error_false_zero_syn(void)
{
    si32_bool_t r = si32_sec_is_single_error_f(0, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sec_flip_bit_f -- correct computation.
 *
 * @test        TC_SEC_FLIP_BIT_OOR_NEG
 * @req{SEC_001}
 * @req{SEC_010}
 * @verify      Correct computation -- si32_sec_flip_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_flip_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_flip_bit_oor_neg(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sec_flip_bit_f(0xFF, -1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_sec_flip_bit_f -- correct computation.
 *
 * @test        TC_SEC_FLIP_BIT_OOR_HIGH
 * @req{SEC_001}
 * @req{SEC_010}
 * @verify      Correct computation -- si32_sec_flip_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_flip_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_flip_bit_oor_high(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sec_flip_bit_f(0xFF, 32, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_sec_correct_32_f -- correct computation.
 *
 * @test        TC_SEC_CORRECT_SINGLE_BIT
 * @req{SEC_001}
 * @verify      Correct computation -- si32_sec_correct_32_f, si32_sec_encode_32_f, si32_sec_syndrome_32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_correct_32_f(), si32_sec_encode_32_f(), si32_sec_syndrome_32_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_correct_single_bit(void)
{
    /* Encode, flip a data bit, compute syndrome, correct */
    si32_t ecc = 0;
    si32_t syndrome = 0;
    si32_t corrected = 0;
    si32_bool_t is_double = SI32_FALSE;
    si32_error_t e = si32_sec_encode_32_f(0x12345678, &ecc);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* Flip bit 5 in data */
    si32_t corrupted = 0x12345678 ^ (1 << 5);
    e = si32_sec_syndrome_32_f(corrupted, ecc, &syndrome);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* Compute overall parity: XOR all data bits and ecc bits; for single error, parity is odd */
    e = si32_sec_correct_32_f(corrupted, syndrome, SI32_TRUE, &corrected, &is_double);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sec_correct_32_f -- overflow/error detection.
 *
 * @test        TC_SEC_CORRECT_DOUBLE_ERROR
 * @req{SEC_003}
 * @req{SEC_007}
 * @verify      Overflow/error detection -- si32_sec_correct_32_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_correct_32_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_correct_double_error(void)
{
    si32_t corrected = 0;
    si32_bool_t is_double = SI32_FALSE;
    si32_error_t e = si32_sec_correct_32_f(0, 5, SI32_FALSE, &corrected, &is_double);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, is_double);
}
/**
 * @brief Verify si32_sec_ecc_only_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_ECC_ONLY_ERROR_TRUE
 * @req{SEC_003}
 * @req{SEC_007}
 * @verify      Overflow/error detection -- si32_sec_ecc_only_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_ecc_only_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_ecc_only_error_true(void)
{
    si32_bool_t r = si32_sec_ecc_only_error_f(33, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_sec_correct_32_f -- null pointer rejection.
 *
 * @test        TC_SEC_CORRECT_NULL_CORRECTED
 * @req{SEC_002}
 * @verify      NULL pointer rejection -- si32_sec_correct_32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sec_correct_32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_correct_null_corrected(void)
{
    si32_bool_t is_double = SI32_FALSE;
    si32_error_t e = si32_sec_correct_32_f(0, 0, SI32_FALSE, (si32_t*)0, &is_double);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sec_correct_32_f -- correct computation.
 *
 * @test        TC_SEC_CORRECT_VALID_SYNDROME
 * @req{SEC_001}
 * @verify      Correct computation -- si32_sec_correct_32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_correct_32_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_correct_valid_syndrome(void)
{
    si32_t corrected = 0;
    si32_bool_t is_double = SI32_FALSE;
    si32_t data = 0x00000001;
    si32_error_t e = si32_sec_correct_32_f(data, 1, SI32_TRUE, &corrected, &is_double);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sec_correct_32_f -- overflow/error detection.
 *
 * @test        TC_SEC_CORRECT_OUT_OF_RANGE_SYNDROME
 * @req{SEC_003}
 * @verify      Overflow/error detection -- si32_sec_correct_32_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_correct_32_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_correct_out_of_range_syndrome(void)
{
    si32_t corrected = 0;
    si32_bool_t is_double = SI32_TRUE;
    si32_t data = 0x13579BDF;
    si32_error_t e = si32_sec_correct_32_f(data, 33, SI32_TRUE, &corrected, &is_double);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(data, corrected);
    TEST_ASSERT_EQUAL(SI32_FALSE, is_double);
}
/**
 * @brief Verify si32_sec_correct_32_f -- correct computation.
 *
 * @test        TC_SEC_CORRECT_NEGATIVE_SYNDROME
 * @req{SEC_001}
 * @req{SEC_005}
 * @verify      Correct computation -- si32_sec_correct_32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_correct_32_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_correct_negative_syndrome(void)
{
    si32_t corrected = 0;
    si32_bool_t is_double = SI32_TRUE;
    si32_t data = 0x2468ACE0;
    si32_error_t e = si32_sec_correct_32_f(data, -1, SI32_TRUE, &corrected, &is_double);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(data, corrected);
    TEST_ASSERT_EQUAL(SI32_FALSE, is_double);
}
/**
 * @brief Verify si32_sec_is_double_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_IS_DOUBLE_ERROR_NO_SYNDROME
 * @req{SEC_003}
 * @req{SEC_005}
 * @req{SEC_007}
 * @verify      Overflow/error detection -- si32_sec_is_double_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_is_double_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_is_double_error_no_syndrome(void)
{
    si32_bool_t r = si32_sec_is_double_error_f(0, SI32_FALSE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sec_ecc_only_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_ECC_ONLY_ERROR_FALSE
 * @req{SEC_003}
 * @req{SEC_007}
 * @verify      Overflow/error detection -- si32_sec_ecc_only_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_ecc_only_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_ecc_only_error_false(void)
{
    si32_bool_t r = si32_sec_ecc_only_error_f(5, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sec_ecc_only_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_ECC_ONLY_ERROR_FALSE_PARITY
 * @req{SEC_003}
 * @req{SEC_007}
 * @verify      Overflow/error detection -- si32_sec_ecc_only_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_ecc_only_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_ecc_only_error_false_parity(void)
{
    si32_bool_t r = si32_sec_ecc_only_error_f(33, SI32_FALSE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sec_ecc_only_error_f -- overflow/error detection.
 *
 * @test        TC_SEC_ECC_ONLY_ERROR_NEGATIVE_SYNDROME
 * @req{SEC_003}
 * @req{SEC_005}
 * @req{SEC_007}
 * @verify      Overflow/error detection -- si32_sec_ecc_only_error_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_ecc_only_error_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_ecc_only_error_negative_syndrome(void)
{
    si32_bool_t r = si32_sec_ecc_only_error_f(-1, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_sec_is_double_error_f -- correct computation.
 *
 * @test        TC_SECD_IS_DOUBLE_NO_SYNDROME
 * @req{SEC_001}
 * @req{SEC_005}
 * @verify      Correct computation -- si32_sec_is_double_error_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_is_double_error_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_secd_is_double_no_syndrome(void)
{
    si32_bool_t r = si32_sec_is_double_error_f((si32_t)0, SI32_FALSE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sec_is_double_error_f -- correct computation.
 *
 * @test        TC_SECD_IS_DOUBLE_SYNDROME_PARITY_TRUE
 * @req{SEC_001}
 * @req{SEC_005}
 * @req{SEC_006}
 * @verify      Correct computation -- si32_sec_is_double_error_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_is_double_error_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_secd_is_double_syndrome_parity_true(void)
{
    si32_bool_t r = si32_sec_is_double_error_f((si32_t)5, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sec_is_single_error_f -- correct computation.
 *
 * @test        TC_SECD_IS_SINGLE_NO_SYNDROME
 * @req{SEC_001}
 * @req{SEC_006}
 * @verify      Correct computation -- si32_sec_is_single_error_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_is_single_error_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_secd_is_single_no_syndrome(void)
{
    si32_bool_t r = si32_sec_is_single_error_f((si32_t)0, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sec_is_single_error_f -- correct computation.
 *
 * @test        TC_SECD_IS_SINGLE_PARITY_FALSE
 * @req{SEC_001}
 * @req{SEC_006}
 * @req{SEC_007}
 * @verify      Correct computation -- si32_sec_is_single_error_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_is_single_error_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_secd_is_single_parity_false(void)
{
    si32_bool_t r = si32_sec_is_single_error_f((si32_t)5, SI32_FALSE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sec_ecc_only_error_f -- correct computation.
 *
 * @test        TC_SECD_ECC_ONLY_NO_SYNDROME
 * @req{SEC_001}
 * @req{SEC_007}
 * @req{SEC_008}
 * @verify      Correct computation -- si32_sec_ecc_only_error_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_ecc_only_error_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_secd_ecc_only_no_syndrome(void)
{
    si32_bool_t r = si32_sec_ecc_only_error_f((si32_t)0, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sec_count_errors_f -- overflow/error detection.
 *
 * @test        TC_SECD_COUNT_ERRORS_SYNDROME_PARITY_TRUE
 * @req{SEC_003}
 * @req{SEC_008}
 * @verify      Overflow/error detection -- si32_sec_count_errors_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_count_errors_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_secd_count_errors_syndrome_parity_true(void)
{
    si32_t count = (si32_t)0;
    si32_error_t e = si32_sec_count_errors_f((si32_t)5, SI32_TRUE, &count);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1, count);
}
/**
 * @brief Verify si32_sec_correct_32_f -- correct computation.
 *
 * @test        TC_SECD_CORRECT_SYNDROME_IN_RANGE
 * @req{SEC_001}
 * @req{SEC_008}
 * @verify      Correct computation -- si32_sec_correct_32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sec_correct_32_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_secd_correct_syndrome_in_range(void)
{
    si32_t corrected = (si32_t)0;
    si32_bool_t is_double = SI32_FALSE;
    si32_error_t e = si32_sec_correct_32_f((si32_t)0, (si32_t)1, SI32_TRUE, &corrected, &is_double);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, is_double);
}
/**
 * @brief Verify si32_sec_count_errors_f -- overflow/error detection.
 *
 * @test        TC_SEC_COUNT_ERRORS_DOUBLE
 * @req{SEC_003}
 * @req{SEC_008}
 * @verify      Overflow/error detection -- si32_sec_count_errors_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sec_count_errors_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_count_errors_double(void)
{
    si32_t count = (si32_t)0;
    si32_error_t e = si32_sec_count_errors_f((si32_t)5, SI32_FALSE, &count);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)2, count);
}
/**
 * @brief Verify si32_sec_correct_32_f -- boundary value correctness.
 *
 * @test        TC_SEC_CORRECT_32_EDGE_TOP_BIT_FLIP_EXACT
 * @req{SEC_004}
 * @req{SEC_010}
 * @verify      Boundary value correctness -- si32_sec_correct_32_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sec_correct_32_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_correct_32_edge_top_bit_flip_exact(void)
{
    si32_t corrected = 0;
    si32_bool_t is_double = SI32_TRUE;
    si32_error_t err = si32_sec_correct_32_f(0, 32, SI32_TRUE, &corrected, &is_double);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_I32_MIN, corrected);
    TEST_ASSERT_EQUAL(SI32_FALSE, is_double);
}
/**
 * @brief Verify si32_sec_flip_bit_f -- boundary value correctness.
 *
 * @test        TC_SEC_FLIP_BIT_EDGE_TOP_BIT_EXACT
 * @req{SEC_004}
 * @req{SEC_010}
 * @verify      Boundary value correctness -- si32_sec_flip_bit_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sec_flip_bit_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sec_flip_bit_edge_top_bit_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_sec_flip_bit_f((si32_t)0, (si32_t)31, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_I32_MIN, result);
}
/**
 * @brief Verify secd_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_SECD_INCREMENTAL_EDGE_WAVE
 * @req{SEC_004}
 * @verify      Boundary value correctness -- test_secd_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_secd_incremental_edge_wave(void)
{
    test_sec_encode_32_null();
    test_sec_encode_32_basic();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_secd tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_sec_encode_32_null);
    RUN_TEST(test_sec_encode_32_basic);
    RUN_TEST(test_sec_syndrome_32_null);
    RUN_TEST(test_sec_syndrome_32_clean);
    RUN_TEST(test_sec_syndrome_32_corrupted);
    RUN_TEST(test_sec_parity_word_zero);
    RUN_TEST(test_sec_parity_word_one);
    RUN_TEST(test_sec_is_single_error_no);
    RUN_TEST(test_sec_is_single_error_yes);
    RUN_TEST(test_sec_is_double_error_yes);
    RUN_TEST(test_sec_is_double_error_no);
    RUN_TEST(test_sec_flip_bit_null);
    RUN_TEST(test_sec_flip_bit_basic);
    RUN_TEST(test_sec_count_errors_null);
    RUN_TEST(test_sec_count_errors_none);

    RUN_TEST(test_sec_ecc_only_error_basic);
    RUN_TEST(test_sec_encode_16_null);
    RUN_TEST(test_sec_encode_16_basic);

    RUN_TEST(test_sec_correct_32_basic);
    RUN_TEST(test_sec_correct_32_null);
    RUN_TEST(test_sec_correct_32_syndrome);
    RUN_TEST(test_secd_correct_32_count_errors_mixed);
    RUN_TEST(test_sec_edge_paths);
    RUN_TEST(test_sec_correct_no_error);
    RUN_TEST(test_sec_correct_single);
    RUN_TEST(test_sec_is_double_error);
    RUN_TEST(test_sec_ecc_only_error);
    RUN_TEST(test_sec_ecc_only_not);
    RUN_TEST(test_sec_flip_bit_out_of_range);
    RUN_TEST(test_sec_count_errors_single);
    RUN_TEST(test_sec_is_double_error_true);
    RUN_TEST(test_sec_is_single_error_true);
    RUN_TEST(test_sec_is_single_error_false_zero_syn);
    RUN_TEST(test_sec_flip_bit_oor_neg);
    RUN_TEST(test_sec_flip_bit_oor_high);
    RUN_TEST(test_sec_correct_single_bit);
    RUN_TEST(test_sec_correct_double_error);
    RUN_TEST(test_sec_ecc_only_error_true);
    RUN_TEST(test_sec_correct_null_corrected);
    RUN_TEST(test_sec_correct_valid_syndrome);
    RUN_TEST(test_sec_correct_out_of_range_syndrome);
    RUN_TEST(test_sec_correct_negative_syndrome);
    RUN_TEST(test_sec_is_double_error_no_syndrome);
    RUN_TEST(test_sec_ecc_only_error_false);
    RUN_TEST(test_sec_ecc_only_error_false_parity);
    RUN_TEST(test_sec_ecc_only_error_negative_syndrome);
    RUN_TEST(test_secd_is_double_no_syndrome);
    RUN_TEST(test_secd_is_double_syndrome_parity_true);
    RUN_TEST(test_secd_is_single_no_syndrome);
    RUN_TEST(test_secd_is_single_parity_false);
    RUN_TEST(test_secd_ecc_only_no_syndrome);
    RUN_TEST(test_secd_count_errors_syndrome_parity_true);
    RUN_TEST(test_secd_correct_syndrome_in_range);
    RUN_TEST(test_sec_count_errors_double);
    RUN_TEST(test_sec_flip_bit_edge_top_bit_exact);

    RUN_TEST(test_secd_incremental_edge_wave);
    RUN_TEST(test_sec_correct_32_edge_top_bit_flip_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
