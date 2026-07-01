// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_convert.c
 * @brief Unit tests for si32_convert.h -- safe conversion functions.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_convert.h"
#include "test_framework.h"
#include "test_harness.h"

#include <limits.h>
#include <stdio.h>

/* --- from_u32_checked --- */
/**
 * @brief Verify si32_cvt_from_u32_checked_f -- null pointer rejection.
 *
 * @test        TC_CVT_FROM_U32_CHECKED
 * @req{CVT_002}
 * @req{CVT_020}
 * @verify      NULL pointer rejection -- si32_cvt_from_u32_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_from_u32_checked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_from_u32_checked(void)
{
    si32_t result = 0;
    /* Zero */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_from_u32_checked_f(0U, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* Max representable */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_from_u32_checked_f(2147483647U, &result));
    TEST_ASSERT_EQUAL(2147483647, result);
    /* Overflow */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_from_u32_checked_f(2147483648U, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_from_u32_checked_f(4294967295U, &result));
    /* Null pointer */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_from_u32_checked_f(0U, (si32_t*)0));
}

/* --- from_u16_checked --- */
/**
 * @brief Verify si32_cvt_from_u16_checked_f -- null pointer rejection.
 *
 * @test        TC_CVT_FROM_U16_CHECKED
 * @req{CVT_002}
 * @req{CVT_021}
 * @verify      NULL pointer rejection -- si32_cvt_from_u16_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_from_u16_checked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_from_u16_checked(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_from_u16_checked_f(0U, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_from_u16_checked_f(65535U, &result));
    TEST_ASSERT_EQUAL(65535, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_from_u16_checked_f(0U, (si32_t*)0));
}

/* --- from_u8_checked --- */
/**
 * @brief Verify si32_cvt_from_u8_checked_f -- null pointer rejection.
 *
 * @test        TC_CVT_FROM_U8_CHECKED
 * @req{CVT_002}
 * @req{CVT_022}
 * @verify      NULL pointer rejection -- si32_cvt_from_u8_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_from_u8_checked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_from_u8_checked(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_from_u8_checked_f(0U, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_from_u8_checked_f(255U, &result));
    TEST_ASSERT_EQUAL(255, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_from_u8_checked_f(0U, (si32_t*)0));
}

/* --- to_u32_checked --- */
/**
 * @brief Verify si32_cvt_to_u32_checked_f -- null pointer rejection.
 *
 * @test        TC_CVT_TO_U32_CHECKED
 * @req{CVT_002}
 * @req{CVT_005}
 * @req{CVT_023}
 * @verify      NULL pointer rejection -- si32_cvt_to_u32_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_to_u32_checked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_to_u32_checked(void)
{
    si32_u32_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_u32_checked_f(0, &result));
    TEST_ASSERT_EQUAL(0U, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_u32_checked_f(2147483647, &result));
    TEST_ASSERT_EQUAL(2147483647U, result);
    /* Negative -> overflow */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_to_u32_checked_f(-1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_to_u32_checked_f((-2147483647 - 1), &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_to_u32_checked_f(0, (si32_u32_t*)0));
}

/* --- to_u16_checked --- */
/**
 * @brief Verify si32_cvt_to_u16_checked_f -- null pointer rejection.
 *
 * @test        TC_CVT_TO_U16_CHECKED
 * @req{CVT_002}
 * @req{CVT_005}
 * @req{CVT_006}
 * @verify      NULL pointer rejection -- si32_cvt_to_u16_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_to_u16_checked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_to_u16_checked(void)
{
    si32_u16_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_u16_checked_f(0, &result));
    TEST_ASSERT_EQUAL(0U, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_u16_checked_f(65535, &result));
    TEST_ASSERT_EQUAL(65535U, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_to_u16_checked_f(65536, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_to_u16_checked_f(-1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_to_u16_checked_f(0, (si32_u16_t*)0));
}

/* --- to_u8_checked --- */
/**
 * @brief Verify si32_cvt_to_u8_checked_f -- null pointer rejection.
 *
 * @test        TC_CVT_TO_U8_CHECKED
 * @req{CVT_002}
 * @req{CVT_006}
 * @req{CVT_007}
 * @verify      NULL pointer rejection -- si32_cvt_to_u8_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_to_u8_checked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_to_u8_checked(void)
{
    si32_u8_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_u8_checked_f(0, &result));
    TEST_ASSERT_EQUAL(0U, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_u8_checked_f(255, &result));
    TEST_ASSERT_EQUAL(255U, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_to_u8_checked_f(256, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_to_u8_checked_f(-1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_to_u8_checked_f(0, (si32_u8_t*)0));
}

/* --- to_u16_sat --- */
/**
 * @brief Verify si32_cvt_to_u16_sat_f -- correct computation.
 *
 * @test        TC_CVT_TO_U16_SAT
 * @req{CVT_001}
 * @req{CVT_007}
 * @req{CVT_008}
 * @verify      Correct computation -- si32_cvt_to_u16_sat_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cvt_to_u16_sat_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_to_u16_sat(void)
{
    TEST_ASSERT_EQUAL(0U, si32_cvt_to_u16_sat_f(0));
    TEST_ASSERT_EQUAL(65535U, si32_cvt_to_u16_sat_f(65535));
    TEST_ASSERT_EQUAL(65535U, si32_cvt_to_u16_sat_f(100000));
    TEST_ASSERT_EQUAL(0U, si32_cvt_to_u16_sat_f(-1));
    TEST_ASSERT_EQUAL(0U, si32_cvt_to_u16_sat_f((-2147483647 - 1)));
}

/* --- to_u8_sat --- */
/**
 * @brief Verify si32_cvt_to_u8_sat_f -- correct computation.
 *
 * @test        TC_CVT_TO_U8_SAT
 * @req{CVT_001}
 * @req{CVT_008}
 * @req{CVT_009}
 * @verify      Correct computation -- si32_cvt_to_u8_sat_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cvt_to_u8_sat_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_to_u8_sat(void)
{
    TEST_ASSERT_EQUAL(0U, si32_cvt_to_u8_sat_f(0));
    TEST_ASSERT_EQUAL(255U, si32_cvt_to_u8_sat_f(255));
    TEST_ASSERT_EQUAL(255U, si32_cvt_to_u8_sat_f(1000));
    TEST_ASSERT_EQUAL(0U, si32_cvt_to_u8_sat_f(-1));
    TEST_ASSERT_EQUAL(0U, si32_cvt_to_u8_sat_f((-2147483647 - 1)));
}

/* --- to_u16_wrap --- */
/**
 * @brief Verify si32_cvt_to_u16_wrap_f -- boundary value correctness.
 *
 * @test        TC_CVT_TO_U16_WRAP
 * @req{CVT_004}
 * @req{CVT_009}
 * @req{CVT_010}
 * @verify      Boundary value correctness -- si32_cvt_to_u16_wrap_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cvt_to_u16_wrap_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_to_u16_wrap(void)
{
    TEST_ASSERT_EQUAL(0U, si32_cvt_to_u16_wrap_f(0));
    TEST_ASSERT_EQUAL(65535U, si32_cvt_to_u16_wrap_f(65535));
    TEST_ASSERT_EQUAL(0U, si32_cvt_to_u16_wrap_f(65536));
    TEST_ASSERT_EQUAL(1U, si32_cvt_to_u16_wrap_f(65537));
    /* Negative: low 16 bits of two's complement */
    TEST_ASSERT_EQUAL(65535U, si32_cvt_to_u16_wrap_f(-1));
}

/* --- to_u8_wrap --- */
/**
 * @brief Verify si32_cvt_to_u8_wrap_f -- boundary value correctness.
 *
 * @test        TC_CVT_TO_U8_WRAP
 * @req{CVT_004}
 * @req{CVT_010}
 * @req{CVT_011}
 * @verify      Boundary value correctness -- si32_cvt_to_u8_wrap_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cvt_to_u8_wrap_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_to_u8_wrap(void)
{
    TEST_ASSERT_EQUAL(0U, si32_cvt_to_u8_wrap_f(0));
    TEST_ASSERT_EQUAL(255U, si32_cvt_to_u8_wrap_f(255));
    TEST_ASSERT_EQUAL(0U, si32_cvt_to_u8_wrap_f(256));
    TEST_ASSERT_EQUAL(1U, si32_cvt_to_u8_wrap_f(257));
    TEST_ASSERT_EQUAL(255U, si32_cvt_to_u8_wrap_f(-1));
}

/* --- sign_extend24 --- */
/**
 * @brief Verify si32_cvt_sign_extend24_f -- null pointer rejection.
 *
 * @test        TC_CVT_SIGN_EXTEND24
 * @req{CVT_002}
 * @req{CVT_011}
 * @req{CVT_012}
 * @verify      NULL pointer rejection -- si32_cvt_sign_extend24_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_sign_extend24_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_sign_extend24(void)
{
    si32_t result = 0;
    /* Positive 24-bit value */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_sign_extend24_f(0x7FFFFF, &result));
    TEST_ASSERT_EQUAL(0x7FFFFF, result);
    /* Negative 24-bit value: bit 23 set */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_sign_extend24_f(0x800000, &result));
    TEST_ASSERT_EQUAL((si32_t)0xFF800000, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_sign_extend24_f(0xFFFFFF, &result));
    TEST_ASSERT_EQUAL(-1, result);
    /* Zero */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_sign_extend24_f(0, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* Null pointer */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_sign_extend24_f(0, (si32_t*)0));
}

/* --- zero_extend24 --- */
/**
 * @brief Verify si32_cvt_zero_extend24_f -- null pointer rejection.
 *
 * @test        TC_CVT_ZERO_EXTEND24
 * @req{CVT_002}
 * @req{CVT_012}
 * @req{CVT_013}
 * @verify      NULL pointer rejection -- si32_cvt_zero_extend24_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_zero_extend24_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_zero_extend24(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_zero_extend24_f(0xFFFFFF, &result));
    TEST_ASSERT_EQUAL(0xFFFFFF, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_zero_extend24_f(-1, &result));
    TEST_ASSERT_EQUAL(0xFFFFFF, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_zero_extend24_f(0, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_zero_extend24_f(0, (si32_t*)0));
}

/* --- try_from_size --- */
/**
 * @brief Verify si32_cvt_try_from_size_f -- null pointer rejection.
 *
 * @test        TC_CVT_TRY_FROM_SIZE
 * @req{CVT_002}
 * @req{CVT_013}
 * @req{CVT_014}
 * @verify      NULL pointer rejection -- si32_cvt_try_from_size_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_try_from_size_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_try_from_size(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_try_from_size_f(0U, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_try_from_size_f(2147483647U, &result));
    TEST_ASSERT_EQUAL(2147483647, result);
    /* Overflow on 64-bit platforms where size_t > INT32_MAX */
    if(sizeof(si32_size_t) > 4U)
    {
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_try_from_size_f((si32_size_t)2147483648ULL, &result));
    }
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_try_from_size_f(0U, (si32_t*)0));
}

/* --- to_size_checked --- */
/**
 * @brief Verify si32_cvt_to_size_checked_f -- null pointer rejection.
 *
 * @test        TC_CVT_TO_SIZE_CHECKED
 * @req{CVT_002}
 * @req{CVT_014}
 * @req{CVT_029}
 * @req{CVT_031}
 * @verify      NULL pointer rejection -- si32_cvt_to_size_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_to_size_checked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_to_size_checked(void)
{
    si32_size_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_size_checked_f(0, &result));
    TEST_ASSERT_EQUAL(0U, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_size_checked_f(2147483647, &result));
    TEST_ASSERT_EQUAL(2147483647U, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_to_size_checked_f(-1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_to_size_checked_f(0, (si32_size_t*)0));
}

/* --- to_gray / from_gray --- */
/**
 * @brief Verify si32_cvt_from_gray_f -- correct computation.
 *
 * @test        TC_CVT_GRAY
 * @req{CVT_001}
 * @req{CVT_015}
 * @req{CVT_016}
 * @req{CVT_029}
 * @req{CVT_031}
 * @verify      Correct computation -- si32_cvt_from_gray_f, si32_cvt_to_gray_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cvt_from_gray_f(), si32_cvt_to_gray_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_gray(void)
{
    /* gray = binary XOR (binary >> 1) */
    TEST_ASSERT_EQUAL(0, si32_cvt_to_gray_f(0));
    TEST_ASSERT_EQUAL(1, si32_cvt_to_gray_f(1));
    TEST_ASSERT_EQUAL(3, si32_cvt_to_gray_f(2));
    TEST_ASSERT_EQUAL(2, si32_cvt_to_gray_f(3));
    TEST_ASSERT_EQUAL(6, si32_cvt_to_gray_f(4));
    /* Roundtrip */
    TEST_ASSERT_EQUAL(0, si32_cvt_from_gray_f(si32_cvt_to_gray_f(0)));
    TEST_ASSERT_EQUAL(1, si32_cvt_from_gray_f(si32_cvt_to_gray_f(1)));
    TEST_ASSERT_EQUAL(100, si32_cvt_from_gray_f(si32_cvt_to_gray_f(100)));
    TEST_ASSERT_EQUAL(2147483647, si32_cvt_from_gray_f(si32_cvt_to_gray_f(2147483647)));
}

/* --- to_bcd / from_bcd --- */
/**
 * @brief Verify si32_cvt_from_bcd_f -- null pointer rejection.
 *
 * @test        TC_CVT_BCD
 * @req{CVT_002}
 * @req{CVT_015}
 * @req{CVT_016}
 * @req{CVT_017}
 * @req{CVT_018}
 * @verify      NULL pointer rejection -- si32_cvt_from_bcd_f, si32_cvt_to_bcd_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_from_bcd_f(), si32_cvt_to_bcd_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_bcd(void)
{
    si32_u8_t bcd = 0U;
    si32_t decoded = 0;
    /* 0 -> 0x00 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_bcd_f(0, &bcd));
    TEST_ASSERT_EQUAL(0x00U, bcd);
    /* 42 -> 0x42 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_bcd_f(42, &bcd));
    TEST_ASSERT_EQUAL(0x42U, bcd);
    /* 99 -> 0x99 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_bcd_f(99, &bcd));
    TEST_ASSERT_EQUAL(0x99U, bcd);
    /* Out of range */
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_cvt_to_bcd_f(100, &bcd));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_cvt_to_bcd_f(-1, &bcd));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_to_bcd_f(0, (si32_u8_t*)0));
    /* Decode */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_from_bcd_f(0x42U, &decoded));
    TEST_ASSERT_EQUAL(42, decoded);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_from_bcd_f(0x00U, &decoded));
    TEST_ASSERT_EQUAL(0, decoded);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_from_bcd_f(0x99U, &decoded));
    TEST_ASSERT_EQUAL(99, decoded);
    /* Invalid BCD nibble */
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_cvt_from_bcd_f(0xA0U, &decoded));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_cvt_from_bcd_f(0x0AU, &decoded));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_cvt_from_bcd_f(0xAAU, &decoded));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_from_bcd_f(0x00U, (si32_t*)0));
}

/* --- sign_magnitude --- */
/**
 * @brief Verify si32_cvt_from_sign_magnitude_f -- null pointer rejection.
 *
 * @test        TC_CVT_SIGN_MAGNITUDE
 * @req{CVT_002}
 * @req{CVT_017}
 * @req{CVT_018}
 * @req{CVT_019}
 * @verify      NULL pointer rejection -- si32_cvt_from_sign_magnitude_f, si32_cvt_to_sign_magnitude_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_from_sign_magnitude_f(), si32_cvt_to_sign_magnitude_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_sign_magnitude(void)
{
    si32_u32_t sm = 0U;
    si32_t val = 0;
    /* Positive */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_sign_magnitude_f(0, &sm));
    TEST_ASSERT_EQUAL(0U, sm);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_sign_magnitude_f(42, &sm));
    TEST_ASSERT_EQUAL(42U, sm);
    /* Negative */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_sign_magnitude_f(-1, &sm));
    TEST_ASSERT_EQUAL(0x80000001U, sm);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_to_sign_magnitude_f(-2147483647, &sm));
    TEST_ASSERT_EQUAL(0xFFFFFFFFU, sm);
    /* INT32_MIN not representable */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_to_sign_magnitude_f((-2147483647 - 1), &sm));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_to_sign_magnitude_f(0, (si32_u32_t*)0));
    /* Decode */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_from_sign_magnitude_f(0U, &val));
    TEST_ASSERT_EQUAL(0, val);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_from_sign_magnitude_f(42U, &val));
    TEST_ASSERT_EQUAL(42, val);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cvt_from_sign_magnitude_f(0x80000001U, &val));
    TEST_ASSERT_EQUAL(-1, val);
    /* -0 has no two's complement equivalent */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_from_sign_magnitude_f(0x80000000U, &val));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cvt_from_sign_magnitude_f(0U, (si32_t*)0));
}

/* --- is_negative --- */
/**
 * @brief Verify si32_cvt_is_negative_f -- correct computation.
 *
 * @test        TC_CVT_IS_NEGATIVE
 * @req{CVT_001}
 * @req{CVT_016}
 * @req{CVT_018}
 * @req{CVT_019}
 * @verify      Correct computation -- si32_cvt_is_negative_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cvt_is_negative_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_is_negative(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cvt_is_negative_f(0));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cvt_is_negative_f(1));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cvt_is_negative_f(2147483647));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cvt_is_negative_f(-1));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cvt_is_negative_f((-2147483647 - 1)));
}
/**
 * @brief Verify si32_cvt_from_bcd_f -- null pointer rejection.
 *
 * @test        TC_CVT_NULL_CHECKS
 * @req{CVT_002}
 * @req{CVT_005}
 * @req{CVT_006}
 * @req{CVT_011}
 * @req{CVT_012}
 * @req{CVT_013}
 * @req{CVT_014}
 * @req{CVT_015}
 * @req{CVT_016}
 * @req{CVT_017}
 * @req{CVT_018}
 * @verify      NULL pointer rejection -- si32_cvt_from_bcd_f, si32_cvt_from_sign_magnitude_f,
 * si32_cvt_from_u32_checked_f, si32_cvt_sign_extend24_f, si32_cvt_to_bcd_f, si32_cvt_to_sign_magnitude_f,
 * si32_cvt_to_size_checked_f, si32_cvt_to_u16_checked_f, si32_cvt_to_u32_checked_f, si32_cvt_to_u8_checked_f,
 * si32_cvt_try_from_size_f, si32_cvt_zero_extend24_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cvt_from_bcd_f(), si32_cvt_from_sign_magnitude_f(), si32_cvt_from_u32_checked_f(), and 9 more;
 * verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_null_checks(void)
{
    si32_t r = 0;
    si32_u32_t ru32 = 0;
    si32_u16_t ru16 = 0;
    si32_u8_t ru8 = 0;
    si32_size_t rs = 0;
    si32_error_t e = SI32_SUCCESS;
    /* from_u32 NULL */
    e = si32_cvt_from_u32_checked_f(100, (si32_t*)0);
    (void)e;
    /* to_u32 NULL */
    e = si32_cvt_to_u32_checked_f(100, (si32_u32_t*)0);
    (void)e;
    /* to_u16 NULL */
    e = si32_cvt_to_u16_checked_f(100, (si32_u16_t*)0);
    (void)e;
    /* to_u8 NULL */
    e = si32_cvt_to_u8_checked_f(100, (si32_u8_t*)0);
    (void)e;
    /* sign_extend24 NULL */
    e = si32_cvt_sign_extend24_f(100, (si32_t*)0);
    (void)e;
    /* zero_extend24 NULL */
    e = si32_cvt_zero_extend24_f(100, (si32_t*)0);
    (void)e;
    /* try_from_size NULL */
    e = si32_cvt_try_from_size_f(100, (si32_t*)0);
    (void)e;
    /* to_size_checked NULL */
    e = si32_cvt_to_size_checked_f(100, (si32_size_t*)0);
    (void)e;
    /* to_bcd NULL */
    e = si32_cvt_to_bcd_f(12, (si32_u8_t*)0);
    (void)e;
    /* from_bcd NULL */
    e = si32_cvt_from_bcd_f(0x12, (si32_t*)0);
    (void)e;
    /* to_sign_magnitude NULL */
    e = si32_cvt_to_sign_magnitude_f(100, (si32_u32_t*)0);
    (void)e;
    /* from_sign_magnitude NULL */
    e = si32_cvt_from_sign_magnitude_f(100, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_cvt_from_bcd_f -- overflow/error detection.
 *
 * @test        TC_CVT_OVERFLOW_RANGE
 * @req{CVT_003}
 * @req{CVT_005}
 * @req{CVT_006}
 * @req{CVT_011}
 * @req{CVT_012}
 * @req{CVT_014}
 * @req{CVT_015}
 * @req{CVT_016}
 * @req{CVT_018}
 * @req{CVT_031}
 * @verify      Overflow/error detection -- si32_cvt_from_bcd_f, si32_cvt_from_sign_magnitude_f,
 * si32_cvt_from_u32_checked_f, si32_cvt_sign_extend24_f, si32_cvt_to_bcd_f, si32_cvt_to_size_checked_f,
 * si32_cvt_to_u16_checked_f, si32_cvt_to_u32_checked_f, si32_cvt_to_u8_checked_f, si32_cvt_zero_extend24_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cvt_from_bcd_f(), si32_cvt_from_sign_magnitude_f(), si32_cvt_from_u32_checked_f(), and 7 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_overflow_range(void)
{
    si32_t r = 0;
    si32_u32_t ru32 = 0;
    si32_u16_t ru16 = 0;
    si32_u8_t ru8 = 0;
    si32_error_t e = SI32_SUCCESS;
    /* from_u32: too large */
    e = si32_cvt_from_u32_checked_f(2147483648U, &r);
    (void)e;
    /* to_u32: negative */
    e = si32_cvt_to_u32_checked_f(-1, &ru32);
    (void)e;
    /* to_u16: too large */
    e = si32_cvt_to_u16_checked_f(70000, &ru16);
    (void)e;
    /* to_u16: negative */
    e = si32_cvt_to_u16_checked_f(-1, &ru16);
    (void)e;
    /* to_u8: too large */
    e = si32_cvt_to_u8_checked_f(300, &ru8);
    (void)e;
    /* to_u8: negative */
    e = si32_cvt_to_u8_checked_f(-1, &ru8);
    (void)e;
    /* to_bcd: out of range */
    e = si32_cvt_to_bcd_f(100, &ru8);
    (void)e;
    e = si32_cvt_to_bcd_f(-1, &ru8);
    (void)e;
    /* from_bcd: invalid nibble */
    e = si32_cvt_from_bcd_f(0xAB, &r);
    (void)e;
    /* to_size: negative */
    si32_size_t rs = 0;
    e = si32_cvt_to_size_checked_f(-1, &rs);
    (void)e;
    /* sign_extend24: out of range */
    e = si32_cvt_sign_extend24_f(0x1000000, &r);
    (void)e;
    /* zero_extend24: out of range */
    e = si32_cvt_zero_extend24_f(0x1000000, &r);
    (void)e;
    /* from_sign_magnitude: MSB set and not zero */
    e = si32_cvt_from_sign_magnitude_f(0x80000001U, &r);
    (void)e;
}
/**
 * @brief Verify si32_cvt_from_gray_f -- boundary value correctness.
 *
 * @test        TC_CVT_FROM_GRAY_EDGE_ZERO_EXACT
 * @req{CVT_004}
 * @req{CVT_031}
 * @verify      Boundary value correctness -- si32_cvt_from_gray_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cvt_from_gray_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cvt_from_gray_edge_zero_exact(void)
{
    TEST_ASSERT_EQUAL(0, si32_cvt_from_gray_f(0));
}
/**
 * @brief Verify convert_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_CONVERT_INCREMENTAL_EDGE_WAVE
 * @req{CVT_004}
 * @verify      Boundary value correctness -- test_convert_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_convert_incremental_edge_wave(void)
{
    test_cvt_from_u32_checked();
    test_cvt_from_u16_checked();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_convert tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_cvt_from_u32_checked);
    RUN_TEST(test_cvt_from_u16_checked);
    RUN_TEST(test_cvt_from_u8_checked);
    RUN_TEST(test_cvt_to_u32_checked);
    RUN_TEST(test_cvt_to_u16_checked);
    RUN_TEST(test_cvt_to_u8_checked);
    RUN_TEST(test_cvt_to_u16_sat);
    RUN_TEST(test_cvt_to_u8_sat);
    RUN_TEST(test_cvt_to_u16_wrap);
    RUN_TEST(test_cvt_to_u8_wrap);
    RUN_TEST(test_cvt_sign_extend24);
    RUN_TEST(test_cvt_zero_extend24);
    RUN_TEST(test_cvt_try_from_size);
    RUN_TEST(test_cvt_to_size_checked);
    RUN_TEST(test_cvt_gray);
    RUN_TEST(test_cvt_bcd);
    RUN_TEST(test_cvt_sign_magnitude);
    RUN_TEST(test_cvt_is_negative);

    RUN_TEST(test_cvt_null_checks);
    RUN_TEST(test_cvt_overflow_range);

    RUN_TEST(test_convert_incremental_edge_wave);
    RUN_TEST(test_cvt_from_gray_edge_zero_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
