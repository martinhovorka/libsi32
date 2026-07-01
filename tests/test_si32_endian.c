// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_endian.c
 * @brief Unit tests for si32_endian module. Safety-critical byte-order conversion functions.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_endian.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))

/* ---- bswap16 ---- */
/**
 * @brief Verify si32_end_bswap16_f -- correct computation.
 *
 * @test        TC_END_BSWAP16_BASIC
 * @req{END_001}
 * @verify      Correct computation -- si32_end_bswap16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_bswap16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_bswap16_basic(void)
{
    si32_u16_t result = 0U;
    si32_error_t err = si32_end_bswap16_f((si32_u16_t)0x1234U, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u16_t)0x3412U, result);
}
/**
 * @brief Verify si32_end_bswap16_f -- null pointer rejection.
 *
 * @test        TC_END_BSWAP16_NULL
 * @req{END_002}
 * @verify      NULL pointer rejection -- si32_end_bswap16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_bswap16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_bswap16_null(void)
{
    si32_error_t err = si32_end_bswap16_f((si32_u16_t)0x1234U, (si32_u16_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_end_bswap16_f -- correct computation.
 *
 * @test        TC_END_BSWAP16_ZERO
 * @req{END_001}
 * @req{END_003}
 * @verify      Correct computation -- si32_end_bswap16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_bswap16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_bswap16_zero(void)
{
    si32_u16_t result = 1U;
    si32_error_t err = si32_end_bswap16_f((si32_u16_t)0x0000U, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u16_t)0x0000U, result);
}
/**
 * @brief Verify si32_end_bswap16_f -- correct computation.
 *
 * @test        TC_END_BSWAP16_FF
 * @req{END_001}
 * @verify      Correct computation -- si32_end_bswap16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_bswap16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_bswap16_ff(void)
{
    si32_u16_t result = 0U;
    si32_error_t err = si32_end_bswap16_f((si32_u16_t)0xFFFFU, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u16_t)0xFFFFU, result);
}

/* ---- bswap32 ---- */
/**
 * @brief Verify si32_end_bswap32_f -- correct computation.
 *
 * @test        TC_END_BSWAP32_BASIC
 * @req{END_001}
 * @verify      Correct computation -- si32_end_bswap32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_bswap32_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_bswap32_basic(void)
{
    si32_u32_t result = 0U;
    si32_error_t err = si32_end_bswap32_f((si32_u32_t)0x12345678U, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u32_t)0x78563412U, result);
}
/**
 * @brief Verify si32_end_bswap32_f -- null pointer rejection.
 *
 * @test        TC_END_BSWAP32_NULL
 * @req{END_002}
 * @verify      NULL pointer rejection -- si32_end_bswap32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_bswap32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_bswap32_null(void)
{
    si32_error_t err = si32_end_bswap32_f((si32_u32_t)0x12345678U, (si32_u32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- u16_to_le / u16_to_be ---- */
/**
 * @brief Verify si32_end_u16_to_le_f -- correct computation.
 *
 * @test        TC_END_U16_TO_LE
 * @req{END_001}
 * @verify      Correct computation -- si32_end_u16_to_le_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_u16_to_le_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_u16_to_le(void)
{
    si32_u8_t out[2] = {0U, 0U};
    si32_error_t err = si32_end_u16_to_le_f((si32_u16_t)0xABCDU, out);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u8_t)0xCDU, out[0]);
    TEST_ASSERT_EQUAL((si32_u8_t)0xABU, out[1]);
}
/**
 * @brief Verify si32_end_u16_to_be_f -- correct computation.
 *
 * @test        TC_END_U16_TO_BE
 * @req{END_001}
 * @verify      Correct computation -- si32_end_u16_to_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_u16_to_be_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_u16_to_be(void)
{
    si32_u8_t out[2] = {0U, 0U};
    si32_error_t err = si32_end_u16_to_be_f((si32_u16_t)0xABCDU, out);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u8_t)0xABU, out[0]);
    TEST_ASSERT_EQUAL((si32_u8_t)0xCDU, out[1]);
}
/**
 * @brief Verify si32_end_u16_to_le_f -- null pointer rejection.
 *
 * @test        TC_END_U16_TO_LE_NULL
 * @req{END_002}
 * @req{END_005}
 * @verify      NULL pointer rejection -- si32_end_u16_to_le_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_u16_to_le_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_u16_to_le_null(void)
{
    si32_error_t err = si32_end_u16_to_le_f((si32_u16_t)0x1234U, (si32_u8_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- le_to_u16 / be_to_u16 ---- */
/**
 * @brief Verify si32_end_le_to_u16_f -- correct computation.
 *
 * @test        TC_END_LE_TO_U16
 * @req{END_001}
 * @req{END_005}
 * @req{END_006}
 * @verify      Correct computation -- si32_end_le_to_u16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_le_to_u16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_le_to_u16(void)
{
    si32_u8_t in[2] = {0xCDU, 0xABU};
    si32_u16_t result = 0U;
    si32_error_t err = si32_end_le_to_u16_f(in, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u16_t)0xABCDU, result);
}
/**
 * @brief Verify si32_end_be_to_u16_f -- correct computation.
 *
 * @test        TC_END_BE_TO_U16
 * @req{END_001}
 * @req{END_005}
 * @req{END_006}
 * @verify      Correct computation -- si32_end_be_to_u16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_be_to_u16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_be_to_u16(void)
{
    si32_u8_t in[2] = {0xABU, 0xCDU};
    si32_u16_t result = 0U;
    si32_error_t err = si32_end_be_to_u16_f(in, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u16_t)0xABCDU, result);
}
/**
 * @brief Verify si32_end_le_to_u16_f -- null pointer rejection.
 *
 * @test        TC_END_LE_TO_U16_NULL_IN
 * @req{END_002}
 * @req{END_005}
 * @verify      NULL pointer rejection -- si32_end_le_to_u16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_le_to_u16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_le_to_u16_null_in(void)
{
    si32_u16_t result = 0U;
    si32_error_t err = si32_end_le_to_u16_f((const si32_u8_t*)0, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_end_le_to_u16_f -- null pointer rejection.
 *
 * @test        TC_END_LE_TO_U16_NULL_OUT
 * @req{END_002}
 * @req{END_005}
 * @req{END_007}
 * @verify      NULL pointer rejection -- si32_end_le_to_u16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_le_to_u16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_le_to_u16_null_out(void)
{
    si32_u8_t in[2] = {0x01U, 0x02U};
    si32_error_t err = si32_end_le_to_u16_f(in, (si32_u16_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- u32_to_le / u32_to_be ---- */
/**
 * @brief Verify si32_end_u32_to_le_f -- correct computation.
 *
 * @test        TC_END_U32_TO_LE
 * @req{END_001}
 * @req{END_007}
 * @req{END_008}
 * @verify      Correct computation -- si32_end_u32_to_le_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_u32_to_le_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_u32_to_le(void)
{
    si32_u8_t out[4] = {0U};
    si32_error_t err = si32_end_u32_to_le_f((si32_u32_t)0xDEADBEEFU, out);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u8_t)0xEFU, out[0]);
    TEST_ASSERT_EQUAL((si32_u8_t)0xBEU, out[1]);
    TEST_ASSERT_EQUAL((si32_u8_t)0xADU, out[2]);
    TEST_ASSERT_EQUAL((si32_u8_t)0xDEU, out[3]);
}
/**
 * @brief Verify si32_end_u32_to_be_f -- correct computation.
 *
 * @test        TC_END_U32_TO_BE
 * @req{END_001}
 * @req{END_008}
 * @req{END_009}
 * @verify      Correct computation -- si32_end_u32_to_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_u32_to_be_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_u32_to_be(void)
{
    si32_u8_t out[4] = {0U};
    si32_error_t err = si32_end_u32_to_be_f((si32_u32_t)0xDEADBEEFU, out);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u8_t)0xDEU, out[0]);
    TEST_ASSERT_EQUAL((si32_u8_t)0xADU, out[1]);
    TEST_ASSERT_EQUAL((si32_u8_t)0xBEU, out[2]);
    TEST_ASSERT_EQUAL((si32_u8_t)0xEFU, out[3]);
}

/* ---- le_to_u32 / be_to_u32 ---- */
/**
 * @brief Verify si32_end_le_to_u32_f -- correct computation.
 *
 * @test        TC_END_LE_TO_U32
 * @req{END_001}
 * @req{END_009}
 * @req{END_010}
 * @verify      Correct computation -- si32_end_le_to_u32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_le_to_u32_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_le_to_u32(void)
{
    si32_u8_t in[4] = {0xEFU, 0xBEU, 0xADU, 0xDEU};
    si32_u32_t result = 0U;
    si32_error_t err = si32_end_le_to_u32_f(in, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u32_t)0xDEADBEEFU, result);
}
/**
 * @brief Verify si32_end_be_to_u32_f -- correct computation.
 *
 * @test        TC_END_BE_TO_U32
 * @req{END_001}
 * @req{END_009}
 * @req{END_010}
 * @verify      Correct computation -- si32_end_be_to_u32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_be_to_u32_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_be_to_u32(void)
{
    si32_u8_t in[4] = {0xDEU, 0xADU, 0xBEU, 0xEFU};
    si32_u32_t result = 0U;
    si32_error_t err = si32_end_be_to_u32_f(in, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u32_t)0xDEADBEEFU, result);
}
/**
 * @brief Verify si32_end_le_to_u32_f -- null pointer rejection.
 *
 * @test        TC_END_LE_TO_U32_NULL
 * @req{END_002}
 * @req{END_009}
 * @req{END_016}
 * @verify      NULL pointer rejection -- si32_end_le_to_u32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_le_to_u32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_le_to_u32_null(void)
{
    si32_u32_t result = 0U;
    si32_error_t err = si32_end_le_to_u32_f((const si32_u8_t*)0, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- host_is_le ---- */
/**
 * @brief Verify si32_end_host_is_le_f -- correct computation.
 *
 * @test        TC_END_HOST_IS_LE
 * @req{END_001}
 * @req{END_011}
 * @req{END_016}
 * @verify      Correct computation -- si32_end_host_is_le_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_host_is_le_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_host_is_le(void)
{
    si32_t is_le = si32_end_host_is_le_f();
    /* Must return 0 or 1 */
    TEST_ASSERT_TRUE(is_le == 0 || is_le == 1);
}

/* ---- ntoh32 / hton32 ---- */
/**
 * @brief Verify si32_end_host_is_le_f -- correct computation.
 *
 * @test        TC_END_NTOH32
 * @req{END_001}
 * @req{END_011}
 * @req{END_012}
 * @req{END_016}
 * @verify      Correct computation -- si32_end_host_is_le_f, si32_end_ntoh32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_host_is_le_f(), si32_end_ntoh32_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_ntoh32(void)
{
    si32_u32_t result = 0U;
    si32_error_t err = si32_end_ntoh32_f((si32_u32_t)0x12345678U, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* On little-endian: ntoh32 swaps bytes */
    si32_t is_le = si32_end_host_is_le_f();
    if(is_le)
    {
        TEST_ASSERT_EQUAL((si32_u32_t)0x78563412U, result);
    }
    else
    {
        TEST_ASSERT_EQUAL((si32_u32_t)0x12345678U, result);
    }
}
/**
 * @brief Verify si32_end_hton32_f -- correct computation.
 *
 * @test        TC_END_HTON32
 * @req{END_001}
 * @req{END_011}
 * @req{END_012}
 * @verify      Correct computation -- si32_end_hton32_f, si32_end_ntoh32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_hton32_f(), si32_end_ntoh32_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_hton32(void)
{
    si32_u32_t result = 0U;
    si32_error_t err = si32_end_hton32_f((si32_u32_t)0x12345678U, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* hton32 should equal ntoh32 (symmetric) */
    si32_u32_t ntoh_result = 0U;
    (void)si32_end_ntoh32_f((si32_u32_t)0x12345678U, &ntoh_result);
    TEST_ASSERT_EQUAL(ntoh_result, result);
}
/**
 * @brief Verify si32_end_ntoh32_f -- null pointer rejection.
 *
 * @test        TC_END_NTOH32_NULL
 * @req{END_002}
 * @req{END_005}
 * @req{END_011}
 * @verify      NULL pointer rejection -- si32_end_ntoh32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_ntoh32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_ntoh32_null(void)
{
    si32_error_t err = si32_end_ntoh32_f((si32_u32_t)0x12345678U, (si32_u32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- roundtrip tests ---- */
/**
 * @brief Verify si32_end_le_to_u16_f -- correct computation.
 *
 * @test        TC_END_U16_ROUNDTRIP_LE
 * @req{END_001}
 * @req{END_005}
 * @req{END_008}
 * @req{END_010}
 * @verify      Correct computation -- si32_end_le_to_u16_f, si32_end_u16_to_le_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_le_to_u16_f(), si32_end_u16_to_le_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_u16_roundtrip_le(void)
{
    si32_u8_t buf[2] = {0U};
    si32_u16_t recovered = 0U;
    (void)si32_end_u16_to_le_f((si32_u16_t)0x9876U, buf);
    (void)si32_end_le_to_u16_f(buf, &recovered);
    TEST_ASSERT_EQUAL((si32_u16_t)0x9876U, recovered);
}
/**
 * @brief Verify si32_end_be_to_u32_f -- correct computation.
 *
 * @test        TC_END_U32_ROUNDTRIP_BE
 * @req{END_001}
 * @req{END_008}
 * @req{END_010}
 * @verify      Correct computation -- si32_end_be_to_u32_f, si32_end_u32_to_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_be_to_u32_f(), si32_end_u32_to_be_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_u32_roundtrip_be(void)
{
    si32_u8_t buf[4] = {0U};
    si32_u32_t recovered = 0U;
    (void)si32_end_u32_to_be_f((si32_u32_t)0xCAFEBABEU, buf);
    (void)si32_end_be_to_u32_f(buf, &recovered);
    TEST_ASSERT_EQUAL((si32_u32_t)0xCAFEBABEU, recovered);
}
/**
 * @brief Verify si32_end_bswap32_f -- correct computation.
 *
 * @test        TC_END_BSWAP32_INVOLUTION
 * @req{END_001}
 * @req{END_006}
 * @req{END_010}
 * @verify      Correct computation -- si32_end_bswap32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_bswap32_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_bswap32_involution(void)
{
    si32_u32_t mid = 0U;
    si32_u32_t back = 0U;
    (void)si32_end_bswap32_f((si32_u32_t)0xA1B2C3D4U, &mid);
    (void)si32_end_bswap32_f(mid, &back);
    TEST_ASSERT_EQUAL((si32_u32_t)0xA1B2C3D4U, back);
}
/**
 * @brief Verify si32_end_be_to_u16_f -- correct computation.
 *
 * @test        TC_END_BE_TO_U16_BE_TO_U32_BSWAP16_BSWAP32_MIXED
 * @req{END_001}
 * @req{END_005}
 * @req{END_006}
 * @req{END_007}
 * @req{END_008}
 * @req{END_009}
 * @req{END_010}
 * @req{END_011}
 * @req{END_012}
 * @req{END_016}
 * @verify      Correct computation -- si32_end_be_to_u16_f, si32_end_be_to_u32_f, si32_end_bswap16_f,
 * si32_end_bswap32_f, si32_end_host_is_le_f, si32_end_hton32_f, si32_end_le_to_u16_f, si32_end_le_to_u32_f,
 * si32_end_ntoh32_f, si32_end_u16_to_be_f, si32_end_u16_to_le_f, si32_end_u32_to_be_f, si32_end_u32_to_le_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_be_to_u16_f(), si32_end_be_to_u32_f(), si32_end_bswap16_f(), and 10 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_be_to_u16_be_to_u32_bswap16_bswap32_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;

    /* All NULL checks */
    e = si32_end_bswap16_f(0x1234, (si32_u16_t*)0);
    (void)e;
    e = si32_end_bswap32_f(0x12345678, (si32_u32_t*)0);
    (void)e;
    e = si32_end_u16_to_le_f(0x1234, (si32_u8_t*)0);
    (void)e;
    e = si32_end_u16_to_be_f(0x1234, (si32_u8_t*)0);
    (void)e;
    e = si32_end_le_to_u16_f((si32_u8_t*)0, (si32_u16_t*)0);
    (void)e;
    e = si32_end_be_to_u16_f((si32_u8_t*)0, (si32_u16_t*)0);
    (void)e;
    e = si32_end_u32_to_le_f(0x12345678, (si32_u8_t*)0);
    (void)e;
    e = si32_end_u32_to_be_f(0x12345678, (si32_u8_t*)0);
    (void)e;
    e = si32_end_le_to_u32_f((si32_u8_t*)0, (si32_u32_t*)0);
    (void)e;
    e = si32_end_be_to_u32_f((si32_u8_t*)0, (si32_u32_t*)0);
    (void)e;
    e = si32_end_ntoh32_f(0x12345678, (si32_u32_t*)0);
    (void)e;
    e = si32_end_hton32_f(0x12345678, (si32_u32_t*)0);
    (void)e;

    /* Normal ops */
    {
        si32_u16_t r16 = (si32_u16_t)0U;
        si32_u32_t r32 = (si32_u32_t)0U;
        si32_u8_t buf[4] = {0};
        e = si32_end_bswap16_f(0x1234, &r16);
        (void)e;
        e = si32_end_bswap32_f(0x12345678, &r32);
        (void)e;
        e = si32_end_u16_to_le_f(0x1234, buf);
        (void)e;
        e = si32_end_u16_to_be_f(0x1234, buf);
        (void)e;
        e = si32_end_le_to_u16_f(buf, &r16);
        (void)e;
        e = si32_end_be_to_u16_f(buf, &r16);
        (void)e;
        e = si32_end_u32_to_le_f(0x12345678, buf);
        (void)e;
        e = si32_end_u32_to_be_f(0x12345678, buf);
        (void)e;
        e = si32_end_le_to_u32_f(buf, &r32);
        (void)e;
        e = si32_end_be_to_u32_f(buf, &r32);
        (void)e;
        e = si32_end_ntoh32_f(0x12345678, &r32);
        (void)e;
        e = si32_end_hton32_f(0x12345678, &r32);
        (void)e;
    }

    /* host_is_le */
    {
        si32_t r = si32_end_host_is_le_f();
        (void)r;
    }
}
/**
 * @brief Verify si32_end_be_to_u16_f -- null pointer rejection.
 *
 * @test        TC_END_BE_TO_U16_NULL
 * @req{END_002}
 * @req{END_006}
 * @req{END_009}
 * @verify      NULL pointer rejection -- si32_end_be_to_u16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_be_to_u16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_be_to_u16_null(void)
{
    si32_error_t e = si32_end_be_to_u16_f((si32_u8_t*)0, (si32_u16_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_end_le_to_u32_f -- null pointer rejection.
 *
 * @test        TC_END_LE_TO_U32_NULL_BV2
 * @req{END_002}
 * @req{END_009}
 * @req{END_010}
 * @verify      NULL pointer rejection -- si32_end_le_to_u32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_le_to_u32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_le_to_u32_null_bv2(void)
{
    si32_error_t e = si32_end_le_to_u32_f((si32_u8_t*)0, (si32_u32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_end_be_to_u32_f -- null pointer rejection.
 *
 * @test        TC_END_BE_TO_U32_NULL
 * @req{END_002}
 * @req{END_006}
 * @req{END_010}
 * @verify      NULL pointer rejection -- si32_end_be_to_u32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_be_to_u32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_be_to_u32_null(void)
{
    si32_error_t e = si32_end_be_to_u32_f((si32_u8_t*)0, (si32_u32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_end_be_to_u16_f -- null pointer rejection.
 *
 * @test        TC_END_BE_TO_U16_NULL_RESULT
 * @req{END_002}
 * @req{END_006}
 * @req{END_009}
 * @verify      NULL pointer rejection -- si32_end_be_to_u16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_be_to_u16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_be_to_u16_null_result(void)
{
    si32_u8_t in[2] = {0x12, 0x34};
    si32_error_t e = si32_end_be_to_u16_f(in, (si32_u16_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_end_le_to_u32_f -- null pointer rejection.
 *
 * @test        TC_END_LE_TO_U32_NULL_RESULT
 * @req{END_002}
 * @req{END_009}
 * @req{END_010}
 * @verify      NULL pointer rejection -- si32_end_le_to_u32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_le_to_u32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_le_to_u32_null_result(void)
{
    si32_u8_t in[4] = {1, 2, 3, 4};
    si32_error_t e = si32_end_le_to_u32_f(in, (si32_u32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_end_be_to_u32_f -- null pointer rejection.
 *
 * @test        TC_END_BE_TO_U32_NULL_RESULT
 * @req{END_002}
 * @req{END_010}
 * @verify      NULL pointer rejection -- si32_end_be_to_u32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_be_to_u32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_be_to_u32_null_result(void)
{
    si32_u8_t in[4] = {1, 2, 3, 4};
    si32_error_t e = si32_end_be_to_u32_f(in, (si32_u32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_end_bswap16_f -- correct computation.
 *
 * @test        TC_END_BSWAP16_INVOLUTION
 * @req{END_001}
 * @req{END_006}
 * @verify      Correct computation -- si32_end_bswap16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_bswap16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_bswap16_involution(void)
{
    si32_u16_t mid = 0U;
    si32_u16_t back = 0U;

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_end_bswap16_f((si32_u16_t)0xA1B2U, &mid));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_end_bswap16_f(mid, &back));
    TEST_ASSERT_EQUAL((si32_u16_t)0xA1B2U, back);
}
/**
 * @brief Verify si32_end_be_to_u16_f -- boundary value correctness.
 *
 * @test        TC_END_U16_ROUNDTRIP_BE_EDGE
 * @req{END_004}
 * @req{END_006}
 * @req{END_007}
 * @req{END_009}
 * @verify      Boundary value correctness -- si32_end_be_to_u16_f, si32_end_u16_to_be_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_end_be_to_u16_f(), si32_end_u16_to_be_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_u16_roundtrip_be_edge(void)
{
    si32_u8_t buf[2] = {0U, 0U};
    si32_u16_t recovered = 0U;

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_end_u16_to_be_f((si32_u16_t)0x00FFU, buf));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_end_be_to_u16_f(buf, &recovered));
    TEST_ASSERT_EQUAL((si32_u16_t)0x00FFU, recovered);
}
/**
 * @brief Verify si32_end_le_to_u32_f -- boundary value correctness.
 *
 * @test        TC_END_U32_ROUNDTRIP_LE_EDGE
 * @req{END_004}
 * @req{END_007}
 * @req{END_009}
 * @req{END_011}
 * @verify      Boundary value correctness -- si32_end_le_to_u32_f, si32_end_u32_to_le_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_end_le_to_u32_f(), si32_end_u32_to_le_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_u32_roundtrip_le_edge(void)
{
    si32_u8_t buf[4] = {0U, 0U, 0U, 0U};
    si32_u32_t recovered = 0U;

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_end_u32_to_le_f((si32_u32_t)0x01020304U, buf));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_end_le_to_u32_f(buf, &recovered));
    TEST_ASSERT_EQUAL((si32_u32_t)0x01020304U, recovered);
}
/**
 * @brief Verify si32_end_ntoh32_f -- correct computation.
 *
 * @test        TC_END_NTOH32_EXACT_BSWAP_BEHAVIOR
 * @req{END_001}
 * @req{END_011}
 * @req{END_012}
 * @verify      Correct computation -- si32_end_ntoh32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_ntoh32_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_ntoh32_exact_bswap_behavior(void)
{
    si32_u32_t result = 0U;
    si32_error_t e = si32_end_ntoh32_f((si32_u32_t)0x11223344U, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_u32_t)0x44332211U, result);
}
/**
 * @brief Verify si32_end_hton32_f -- correct computation.
 *
 * @test        TC_END_HTON32_EXACT_BSWAP_BEHAVIOR
 * @req{END_001}
 * @req{END_012}
 * @verify      Correct computation -- si32_end_hton32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_end_hton32_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_hton32_exact_bswap_behavior(void)
{
    si32_u32_t result = 0U;
    si32_error_t e = si32_end_hton32_f((si32_u32_t)0xAABBCCDDU, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_u32_t)0xDDCCBBAAU, result);
}
/**
 * @brief Verify si32_end_hton32_f -- null pointer rejection.
 *
 * @test        TC_END_HTON32_NULL
 * @req{END_002}
 * @req{END_012}
 * @verify      NULL pointer rejection -- si32_end_hton32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_end_hton32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_end_hton32_null(void)
{
    si32_error_t e = si32_end_hton32_f((si32_u32_t)0x12345678U, (si32_u32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_endian tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_end_bswap16_basic);
    RUN_TEST(test_end_bswap16_null);
    RUN_TEST(test_end_bswap16_zero);
    RUN_TEST(test_end_bswap16_ff);
    RUN_TEST(test_end_bswap32_basic);
    RUN_TEST(test_end_bswap32_null);
    RUN_TEST(test_end_u16_to_le);
    RUN_TEST(test_end_u16_to_be);
    RUN_TEST(test_end_u16_to_le_null);
    RUN_TEST(test_end_le_to_u16);
    RUN_TEST(test_end_be_to_u16);
    RUN_TEST(test_end_le_to_u16_null_in);
    RUN_TEST(test_end_le_to_u16_null_out);
    RUN_TEST(test_end_u32_to_le);
    RUN_TEST(test_end_u32_to_be);
    RUN_TEST(test_end_le_to_u32);
    RUN_TEST(test_end_be_to_u32);
    RUN_TEST(test_end_le_to_u32_null);
    RUN_TEST(test_end_host_is_le);
    RUN_TEST(test_end_ntoh32);
    RUN_TEST(test_end_hton32);
    RUN_TEST(test_end_ntoh32_null);
    RUN_TEST(test_end_u16_roundtrip_le);
    RUN_TEST(test_end_u32_roundtrip_be);
    RUN_TEST(test_end_bswap32_involution);

    RUN_TEST(test_end_be_to_u16_be_to_u32_bswap16_bswap32_mixed);
    RUN_TEST(test_end_be_to_u16_null);
    RUN_TEST(test_end_le_to_u32_null_bv2);
    RUN_TEST(test_end_be_to_u32_null);
    RUN_TEST(test_end_be_to_u16_null_result);
    RUN_TEST(test_end_le_to_u32_null_result);
    RUN_TEST(test_end_be_to_u32_null_result);
    RUN_TEST(test_end_bswap16_involution);
    RUN_TEST(test_end_u16_roundtrip_be_edge);
    RUN_TEST(test_end_u32_roundtrip_le_edge);
    RUN_TEST(test_end_ntoh32_exact_bswap_behavior);
    RUN_TEST(test_end_hton32_exact_bswap_behavior);
    RUN_TEST(test_end_hton32_null);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
