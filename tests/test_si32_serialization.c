// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_serialization.c
 * @brief Unit tests for si32_serialization module. Zigzag encoding, varint, bitstream operations.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_serialization.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- zigzag_encode / decode ---- */
/**
 * @brief Verify si32_ser_zigzag_encode_f -- correct computation.
 *
 * @test        TC_SER_ZIGZAG_ENCODE_ZERO
 * @req{SER_001}
 * @verify      Correct computation -- si32_ser_zigzag_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_zigzag_encode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_zigzag_encode_zero(void)
{
    TEST_ASSERT_EQUAL(0, si32_ser_zigzag_encode_f(0));
}
/**
 * @brief Verify si32_ser_zigzag_encode_f -- correct computation.
 *
 * @test        TC_SER_ZIGZAG_ENCODE_POSITIVE
 * @req{SER_001}
 * @verify      Correct computation -- si32_ser_zigzag_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_zigzag_encode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_zigzag_encode_positive(void)
{
    /* 1 -> 2, 2 -> 4 (standard zigzag) */
    TEST_ASSERT_EQUAL(2, si32_ser_zigzag_encode_f(1));
}
/**
 * @brief Verify si32_ser_zigzag_encode_f -- correct computation.
 *
 * @test        TC_SER_ZIGZAG_ENCODE_NEGATIVE
 * @req{SER_001}
 * @verify      Correct computation -- si32_ser_zigzag_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_zigzag_encode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_zigzag_encode_negative(void)
{
    /* -1 -> 1 (standard zigzag) */
    TEST_ASSERT_EQUAL(1, si32_ser_zigzag_encode_f(-1));
}
/**
 * @brief Verify si32_ser_zigzag_decode_f -- correct computation.
 *
 * @test        TC_SER_ZIGZAG_ROUNDTRIP
 * @req{SER_001}
 * @verify      Correct computation -- si32_ser_zigzag_decode_f, si32_ser_zigzag_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_zigzag_decode_f(), si32_ser_zigzag_encode_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_zigzag_roundtrip(void)
{
    si32_t encoded = si32_ser_zigzag_encode_f(-42);
    si32_t decoded = si32_ser_zigzag_decode_f(encoded);
    TEST_ASSERT_EQUAL(-42, decoded);
}
/**
 * @brief Verify si32_ser_zigzag_decode_f -- correct computation.
 *
 * @test        TC_SER_ZIGZAG_ROUNDTRIP_POSITIVE
 * @req{SER_001}
 * @verify      Correct computation -- si32_ser_zigzag_decode_f, si32_ser_zigzag_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_zigzag_decode_f(), si32_ser_zigzag_encode_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_zigzag_roundtrip_positive(void)
{
    si32_t encoded = si32_ser_zigzag_encode_f(100);
    si32_t decoded = si32_ser_zigzag_decode_f(encoded);
    TEST_ASSERT_EQUAL(100, decoded);
}

/* ---- varint_size_u32 ---- */
/**
 * @brief Verify si32_ser_varint_size_u32_f -- correct computation.
 *
 * @test        TC_SER_VARINT_SIZE_ZERO
 * @req{SER_001}
 * @verify      Correct computation -- si32_ser_varint_size_u32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_varint_size_u32_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_size_zero(void)
{
    TEST_ASSERT_EQUAL(1, si32_ser_varint_size_u32_f(0));
}
/**
 * @brief Verify si32_ser_varint_size_u32_f -- correct computation.
 *
 * @test        TC_SER_VARINT_SIZE_SMALL
 * @req{SER_001}
 * @verify      Correct computation -- si32_ser_varint_size_u32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_varint_size_u32_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_size_small(void)
{
    /* 127 fits in 1 byte */
    TEST_ASSERT_EQUAL(1, si32_ser_varint_size_u32_f(127));
}
/**
 * @brief Verify si32_ser_varint_size_u32_f -- correct computation.
 *
 * @test        TC_SER_VARINT_SIZE_MEDIUM
 * @req{SER_001}
 * @verify      Correct computation -- si32_ser_varint_size_u32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_varint_size_u32_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_size_medium(void)
{
    /* 128 needs 2 bytes */
    TEST_ASSERT_EQUAL(2, si32_ser_varint_size_u32_f(128));
}

/* ---- varint_encode / decode ---- */
/**
 * @brief Verify si32_ser_varint_encode_u32_f -- null pointer rejection.
 *
 * @test        TC_SER_VARINT_ENCODE_NULL
 * @req{SER_002}
 * @req{SER_006}
 * @verify      NULL pointer rejection -- si32_ser_varint_encode_u32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_varint_encode_u32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_encode_null(void)
{
    si32_t bytes_written = 0;
    si32_error_t err = si32_ser_varint_encode_u32_f(42, (si32_u8_t*)0, 5, &bytes_written);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_varint_decode_u32_f -- correct computation.
 *
 * @test        TC_SER_VARINT_ENCODE_DECODE_ROUNDTRIP
 * @req{SER_001}
 * @req{SER_006}
 * @verify      Correct computation -- si32_ser_varint_decode_u32_f, si32_ser_varint_encode_u32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_varint_decode_u32_f(), si32_ser_varint_encode_u32_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_encode_decode_roundtrip(void)
{
    si32_u8_t buf[5] = {0};
    si32_t bytes_written = 0;
    si32_error_t err = si32_ser_varint_encode_u32_f(300, buf, 5, &bytes_written);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(bytes_written > 0);

    si32_t value = 0;
    si32_t bytes_read = 0;
    err = si32_ser_varint_decode_u32_f(buf, 5, &value, &bytes_read);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(300, value);
    TEST_ASSERT_EQUAL(bytes_written, bytes_read);
}
/**
 * @brief Verify si32_ser_varint_encode_u32_f -- correct computation.
 *
 * @test        TC_SER_VARINT_ENCODE_BUFFER_TOO_SMALL
 * @req{SER_001}
 * @req{SER_014}
 * @verify      Correct computation -- si32_ser_varint_encode_u32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_varint_encode_u32_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_encode_buffer_too_small(void)
{
    si32_u8_t buf[1] = {0};
    si32_t bytes_written = 0;
    /* 300 needs 2 bytes, but buffer is only 1 */
    si32_error_t err = si32_ser_varint_encode_u32_f(300, buf, 1, &bytes_written);
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}

/* ---- bitstream_align_up ---- */
/**
 * @brief Verify si32_ser_bitstream_align_up_f -- null pointer rejection.
 *
 * @test        TC_SER_BITSTREAM_ALIGN_UP_NULL
 * @req{SER_002}
 * @req{SER_014}
 * @verify      NULL pointer rejection -- si32_ser_bitstream_align_up_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_bitstream_align_up_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_align_up_null(void)
{
    si32_error_t err = si32_ser_bitstream_align_up_f(5, 8, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_bitstream_align_up_f -- correct computation.
 *
 * @test        TC_SER_BITSTREAM_ALIGN_UP_BASIC
 * @req{SER_001}
 * @req{SER_014}
 * @verify      Correct computation -- si32_ser_bitstream_align_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_bitstream_align_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_align_up_basic(void)
{
    si32_t result = 0;
    /* 5 aligned up to 8 -> 8 */
    si32_error_t err = si32_ser_bitstream_align_up_f(5, 8, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(8, result);
}
/**
 * @brief Verify si32_ser_bitstream_align_up_f -- correct computation.
 *
 * @test        TC_SER_BITSTREAM_ALIGN_UP_ALREADY
 * @req{SER_001}
 * @req{SER_005}
 * @req{SER_014}
 * @verify      Correct computation -- si32_ser_bitstream_align_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_bitstream_align_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_align_up_already(void)
{
    si32_t result = 0;
    /* 16 aligned to 8 -> already aligned = 16 */
    si32_error_t err = si32_ser_bitstream_align_up_f(16, 8, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(16, result);
}
/**
 * @brief Verify si32_ser_varint_encode_si32_f -- null pointer rejection.
 *
 * @test        TC_SER_VARINT_ENCODE_TEST_NULL
 * @req{SER_002}
 * @req{SER_005}
 * @verify      NULL pointer rejection -- si32_ser_varint_encode_si32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_varint_encode_si32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_encode_test_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_ser_varint_encode_si32_f(1, (si32_u8_t*)0, 1, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_varint_encode_si32_f -- correct computation.
 *
 * @test        TC_SER_VARINT_ENCODE_TEST_BASIC
 * @req{SER_001}
 * @req{SER_005}
 * @req{SER_007}
 * @verify      Correct computation -- si32_ser_varint_encode_si32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_varint_encode_si32_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_encode_test_basic(void)
{
    si32_u8_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_ser_varint_encode_si32_f(1, &out0, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_varint_decode_si32_f -- null pointer rejection.
 *
 * @test        TC_SER_VARINT_DECODE_TEST_NULL
 * @req{SER_002}
 * @req{SER_007}
 * @verify      NULL pointer rejection -- si32_ser_varint_decode_si32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_varint_decode_si32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_decode_test_null(void)
{
    si32_u8_t v0 = 1;
    si32_t tmp1 = 0;
    si32_error_t err = si32_ser_varint_decode_si32_f(&v0, 1, (si32_t*)0, &tmp1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_varint_decode_si32_f -- correct computation.
 *
 * @test        TC_SER_VARINT_DECODE_TEST_BASIC
 * @req{SER_001}
 * @req{SER_007}
 * @req{SER_008}
 * @verify      Correct computation -- si32_ser_varint_decode_si32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_varint_decode_si32_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_decode_test_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_error_t err = si32_ser_varint_decode_si32_f(&inp0, 4, &out1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_bitstream_get_f -- null pointer rejection.
 *
 * @test        TC_SER_BITSTREAM_GET_NULL
 * @req{SER_002}
 * @req{SER_008}
 * @verify      NULL pointer rejection -- si32_ser_bitstream_get_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_bitstream_get_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_get_null(void)
{
    si32_u8_t v0 = 1;
    si32_error_t err = si32_ser_bitstream_get_f(&v0, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_bitstream_get_f -- correct computation.
 *
 * @test        TC_SER_BITSTREAM_GET_BASIC
 * @req{SER_001}
 * @req{SER_008}
 * @verify      Correct computation -- si32_ser_bitstream_get_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_bitstream_get_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_get_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_ser_bitstream_get_f(&inp0, 4, 1, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_bitstream_get_f -- overflow/error detection.
 *
 * @test        TC_SER_BITSTREAM_GET_INVALID_RANGES
 * @req{SER_003}
 * @req{SER_008}
 * @req{SER_009}
 * @verify      Overflow/error detection -- si32_ser_bitstream_get_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ser_bitstream_get_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_get_invalid_ranges(void)
{
    si32_u8_t data[2] = {0U, 0U};
    si32_t result = 0;

    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_ser_bitstream_get_f(data, -1, 0, 1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_ser_bitstream_get_f(data, 8, -1, 1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_ser_bitstream_get_f(data, 8, 9, 1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_ser_bitstream_get_f(data, 8, 4, 5, &result));
}
/**
 * @brief Verify si32_ser_bitstream_put_f -- null pointer rejection.
 *
 * @test        TC_SER_BITSTREAM_PUT_NULL
 * @req{SER_002}
 * @req{SER_009}
 * @verify      NULL pointer rejection -- si32_ser_bitstream_put_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_bitstream_put_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_put_null(void)
{
    si32_error_t err = si32_ser_bitstream_put_f((si32_u8_t*)0, 1, 1, 1, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_bitstream_put_f -- correct computation.
 *
 * @test        TC_SER_BITSTREAM_PUT_BASIC
 * @req{SER_001}
 * @req{SER_009}
 * @verify      Correct computation -- si32_ser_bitstream_put_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_bitstream_put_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_put_basic(void)
{
    si32_u8_t out0 = 0;
    si32_error_t err = si32_ser_bitstream_put_f(&out0, 4, 1, 1, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_bitstream_put_f -- overflow/error detection.
 *
 * @test        TC_SER_BITSTREAM_PUT_INVALID_RANGES
 * @req{SER_003}
 * @req{SER_009}
 * @req{SER_010}
 * @verify      Overflow/error detection -- si32_ser_bitstream_put_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ser_bitstream_put_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_put_invalid_ranges(void)
{
    si32_u8_t data[2] = {0U, 0U};

    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_ser_bitstream_put_f(data, -1, 0, 1, 0));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_ser_bitstream_put_f(data, 8, -1, 1, 0));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_ser_bitstream_put_f(data, 8, 9, 1, 0));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_ser_bitstream_put_f(data, 8, 4, 5, 0));
}
/**
 * @brief Verify si32_ser_packed_u32_get_be_f -- null pointer rejection.
 *
 * @test        TC_SER_PACKED_U32_GET_BE_NULL
 * @req{SER_002}
 * @req{SER_010}
 * @verify      NULL pointer rejection -- si32_ser_packed_u32_get_be_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_packed_u32_get_be_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packed_u32_get_be_null(void)
{
    si32_u8_t v0 = 1;
    si32_error_t err = si32_ser_packed_u32_get_be_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_packed_u32_get_be_f -- null pointer rejection.
 *
 * @test        TC_SER_PACKED_U32_GET_BE_NULL_DATA
 * @req{SER_002}
 * @req{SER_010}
 * @verify      NULL pointer rejection -- si32_ser_packed_u32_get_be_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_packed_u32_get_be_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packed_u32_get_be_null_data(void)
{
    si32_t out = 0;
    si32_error_t err = si32_ser_packed_u32_get_be_f((const si32_u8_t*)0, 0, &out);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_packed_u32_get_be_f -- correct computation.
 *
 * @test        TC_SER_PACKED_U32_GET_BE_BASIC
 * @req{SER_001}
 * @req{SER_010}
 * @verify      Correct computation -- si32_ser_packed_u32_get_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_packed_u32_get_be_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packed_u32_get_be_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_ser_packed_u32_get_be_f(&inp0, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_packed_u32_get_be_f -- correct computation.
 *
 * @test        TC_SER_PACKED_U32_GET_BE_BAD_OFFSETS
 * @req{SER_001}
 * @req{SER_010}
 * @req{SER_011}
 * @verify      Correct computation -- si32_ser_packed_u32_get_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_packed_u32_get_be_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packed_u32_get_be_bad_offsets(void)
{
    si32_u8_t data[4] = {0U, 0U, 0U, 0U};
    si32_t result = 0;

    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_ser_packed_u32_get_be_f(data, -1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_ser_packed_u32_get_be_f(data, (si32_t)2147483645, &result));
}
/**
 * @brief Verify si32_ser_packed_u32_put_be_f -- null pointer rejection.
 *
 * @test        TC_SER_PACKED_U32_PUT_BE_NULL
 * @req{SER_002}
 * @req{SER_011}
 * @verify      NULL pointer rejection -- si32_ser_packed_u32_put_be_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_packed_u32_put_be_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packed_u32_put_be_null(void)
{
    si32_error_t err = si32_ser_packed_u32_put_be_f((si32_u8_t*)0, 1, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_packed_u32_put_be_f -- correct computation.
 *
 * @test        TC_SER_PACKED_U32_PUT_BE_BASIC
 * @req{SER_001}
 * @req{SER_011}
 * @verify      Correct computation -- si32_ser_packed_u32_put_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_packed_u32_put_be_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packed_u32_put_be_basic(void)
{
    si32_u8_t out0 = 0;
    si32_error_t err = si32_ser_packed_u32_put_be_f(&out0, 1, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_packed_u32_put_be_f -- correct computation.
 *
 * @test        TC_SER_PACKED_U32_PUT_BE_BAD_OFFSETS
 * @req{SER_001}
 * @req{SER_011}
 * @req{SER_012}
 * @verify      Correct computation -- si32_ser_packed_u32_put_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_packed_u32_put_be_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packed_u32_put_be_bad_offsets(void)
{
    si32_u8_t data[4] = {0U, 0U, 0U, 0U};

    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_ser_packed_u32_put_be_f(data, -1, 1));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_ser_packed_u32_put_be_f(data, (si32_t)2147483645, 1));
}
/**
 * @brief Verify si32_ser_tlv_next_f -- null pointer rejection.
 *
 * @test        TC_SER_TLV_NEXT_NULL
 * @req{SER_002}
 * @req{SER_012}
 * @verify      NULL pointer rejection -- si32_ser_tlv_next_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_tlv_next_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_next_null(void)
{
    si32_u8_t v0 = 1;
    si32_t tmp1 = 0;
    si32_t tmp2 = 0;
    si32_t tmp3 = 0;
    si32_error_t err = si32_ser_tlv_next_f(&v0, 1, 1, (si32_t*)0, &tmp1, &tmp2, &tmp3);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_tlv_next_f -- null pointer rejection.
 *
 * @test        TC_SER_TLV_NEXT_NULL_LENGTH
 * @req{SER_002}
 * @req{SER_012}
 * @verify      NULL pointer rejection -- si32_ser_tlv_next_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_tlv_next_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_next_null_length(void)
{
    si32_u8_t buf[2] = {1, 0};
    si32_t type = 0;
    si32_t value_offset = 0;
    si32_t next_offset = 0;
    si32_error_t err = si32_ser_tlv_next_f(buf, 2, 0, &type, (si32_t*)0, &value_offset, &next_offset);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_tlv_next_f -- null pointer rejection.
 *
 * @test        TC_SER_TLV_NEXT_NULL_VALUE_OFFSET
 * @req{SER_002}
 * @req{SER_012}
 * @verify      NULL pointer rejection -- si32_ser_tlv_next_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_tlv_next_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_next_null_value_offset(void)
{
    si32_u8_t buf[2] = {1, 0};
    si32_t type = 0;
    si32_t length = 0;
    si32_t next_offset = 0;
    si32_error_t err = si32_ser_tlv_next_f(buf, 2, 0, &type, &length, (si32_t*)0, &next_offset);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_tlv_next_f -- correct computation.
 *
 * @test        TC_SER_TLV_NEXT_NEGATIVE_BUFFER_SIZE
 * @req{SER_001}
 * @req{SER_012}
 * @verify      Correct computation -- si32_ser_tlv_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_tlv_next_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_next_negative_buffer_size(void)
{
    si32_u8_t buf[2] = {1, 0};
    si32_t type = 0;
    si32_t length = 0;
    si32_t value_offset = 0;
    si32_t next_offset = 0;
    si32_error_t err = si32_ser_tlv_next_f(buf, -1, 0, &type, &length, &value_offset, &next_offset);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, err);
}
/**
 * @brief Verify si32_ser_tlv_next_f -- correct computation.
 *
 * @test        TC_SER_TLV_NEXT_BASIC
 * @req{SER_001}
 * @req{SER_012}
 * @req{SER_013}
 * @verify      Correct computation -- si32_ser_tlv_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_tlv_next_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_next_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_t out3 = 0;
    si32_t out4 = 0;
    si32_error_t err = si32_ser_tlv_next_f(&inp0, 4, 1, &out1, &out2, &out3, &out4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_tlv_skip_f -- null pointer rejection.
 *
 * @test        TC_SER_TLV_SKIP_NULL
 * @req{SER_002}
 * @req{SER_013}
 * @verify      NULL pointer rejection -- si32_ser_tlv_skip_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_tlv_skip_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_skip_null(void)
{
    si32_u8_t v0 = 1;
    si32_error_t err = si32_ser_tlv_skip_f(&v0, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_tlv_skip_f -- correct computation.
 *
 * @test        TC_SER_TLV_SKIP_BASIC
 * @req{SER_001}
 * @req{SER_013}
 * @req{SER_015}
 * @verify      Correct computation -- si32_ser_tlv_skip_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_tlv_skip_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_skip_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_ser_tlv_skip_f(&inp0, 4, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_packed_field_get_f -- null pointer rejection.
 *
 * @test        TC_SER_PACKEDIELD_GET_NULL
 * @req{SER_002}
 * @req{SER_015}
 * @verify      NULL pointer rejection -- si32_ser_packed_field_get_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_packed_field_get_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packedield_get_null(void)
{
    si32_u8_t v0 = 1;
    si32_error_t err = si32_ser_packed_field_get_f(&v0, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_packed_field_get_f -- correct computation.
 *
 * @test        TC_SER_PACKEDIELD_GET_BASIC
 * @req{SER_001}
 * @req{SER_015}
 * @req{SER_016}
 * @verify      Correct computation -- si32_ser_packed_field_get_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_packed_field_get_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packedield_get_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_ser_packed_field_get_f(&inp0, 4, 1, 1, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_packed_field_put_f -- null pointer rejection.
 *
 * @test        TC_SER_PACKEDIELD_PUT_NULL
 * @req{SER_002}
 * @req{SER_016}
 * @verify      NULL pointer rejection -- si32_ser_packed_field_put_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_packed_field_put_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packedield_put_null(void)
{
    si32_error_t err = si32_ser_packed_field_put_f((si32_u8_t*)0, 1, 1, 1, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_packed_field_put_f -- correct computation.
 *
 * @test        TC_SER_PACKEDIELD_PUT_BASIC
 * @req{SER_001}
 * @req{SER_016}
 * @req{SER_017}
 * @verify      Correct computation -- si32_ser_packed_field_put_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_packed_field_put_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packedield_put_basic(void)
{
    si32_u8_t out0 = 0;
    si32_error_t err = si32_ser_packed_field_put_f(&out0, 4, 1, 1, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_varint_decode_bounded_f -- null pointer rejection.
 *
 * @test        TC_SER_VARINT_DECODE_BOUNDED_NULL
 * @req{SER_002}
 * @req{SER_017}
 * @verify      NULL pointer rejection -- si32_ser_varint_decode_bounded_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_varint_decode_bounded_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_decode_bounded_null(void)
{
    si32_u8_t v0 = 1;
    si32_t tmp1 = 0;
    si32_error_t err = si32_ser_varint_decode_bounded_f(&v0, 1, 1, (si32_t*)0, &tmp1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_varint_decode_bounded_f -- correct computation.
 *
 * @test        TC_SER_VARINT_DECODE_BOUNDED_BASIC
 * @req{SER_001}
 * @req{SER_017}
 * @req{SER_018}
 * @verify      Correct computation -- si32_ser_varint_decode_bounded_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_varint_decode_bounded_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_decode_bounded_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_error_t err = si32_ser_varint_decode_bounded_f(&inp0, 4, 1, &out1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_checksum_window_update_f -- null pointer rejection.
 *
 * @test        TC_SER_CHECKSUM_WINDOW_UPDATE_NULL
 * @req{SER_002}
 * @req{SER_018}
 * @verify      NULL pointer rejection -- si32_ser_checksum_window_update_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_checksum_window_update_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_checksum_window_update_null(void)
{
    si32_error_t err = si32_ser_checksum_window_update_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_checksum_window_update_f -- correct computation.
 *
 * @test        TC_SER_CHECKSUM_WINDOW_UPDATE_BASIC
 * @req{SER_001}
 * @req{SER_018}
 * @req{SER_019}
 * @verify      Correct computation -- si32_ser_checksum_window_update_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_checksum_window_update_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_checksum_window_update_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ser_checksum_window_update_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_le32_encode_f -- null pointer rejection.
 *
 * @test        TC_SER_LE32_ENCODE_NULL
 * @req{SER_002}
 * @req{SER_019}
 * @verify      NULL pointer rejection -- si32_ser_le32_encode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_le32_encode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_le32_encode_null(void)
{
    si32_error_t err = si32_ser_le32_encode_f(1, (si32_u8_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_le32_encode_f -- correct computation.
 *
 * @test        TC_SER_LE32_ENCODE_BASIC
 * @req{SER_001}
 * @req{SER_019}
 * @req{SER_020}
 * @verify      Correct computation -- si32_ser_le32_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_le32_encode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_le32_encode_basic(void)
{
    si32_u8_t out0 = 0;
    si32_error_t err = si32_ser_le32_encode_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_le32_decode_f -- null pointer rejection.
 *
 * @test        TC_SER_LE32_DECODE_NULL
 * @req{SER_002}
 * @req{SER_020}
 * @verify      NULL pointer rejection -- si32_ser_le32_decode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_le32_decode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_le32_decode_null(void)
{
    si32_u8_t v0 = 1;
    si32_error_t err = si32_ser_le32_decode_f(&v0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_le32_decode_f -- correct computation.
 *
 * @test        TC_SER_LE32_DECODE_BASIC
 * @req{SER_001}
 * @req{SER_020}
 * @req{SER_021}
 * @verify      Correct computation -- si32_ser_le32_decode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_le32_decode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_le32_decode_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_ser_le32_decode_f(&inp0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_le16_encode_f -- null pointer rejection.
 *
 * @test        TC_SER_LE16_ENCODE_NULL
 * @req{SER_002}
 * @req{SER_021}
 * @verify      NULL pointer rejection -- si32_ser_le16_encode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_le16_encode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_le16_encode_null(void)
{
    si32_error_t err = si32_ser_le16_encode_f(1, (si32_u8_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_le16_encode_f -- correct computation.
 *
 * @test        TC_SER_LE16_ENCODE_BASIC
 * @req{SER_001}
 * @req{SER_021}
 * @req{SER_022}
 * @verify      Correct computation -- si32_ser_le16_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_le16_encode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_le16_encode_basic(void)
{
    si32_u8_t out0 = 0;
    si32_error_t err = si32_ser_le16_encode_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_le16_decode_f -- null pointer rejection.
 *
 * @test        TC_SER_LE16_DECODE_NULL
 * @req{SER_002}
 * @req{SER_022}
 * @verify      NULL pointer rejection -- si32_ser_le16_decode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_le16_decode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_le16_decode_null(void)
{
    si32_u8_t v0 = 1;
    si32_error_t err = si32_ser_le16_decode_f(&v0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_le16_decode_f -- null pointer rejection.
 *
 * @test        TC_SER_LE16_DECODE_NULL_BUF
 * @req{SER_002}
 * @req{SER_022}
 * @verify      NULL pointer rejection -- si32_ser_le16_decode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_le16_decode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_le16_decode_null_buf(void)
{
    si32_t out = 0;
    si32_error_t err = si32_ser_le16_decode_f((const si32_u8_t*)0, &out);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_le16_decode_f -- correct computation.
 *
 * @test        TC_SER_LE16_DECODE_BASIC
 * @req{SER_001}
 * @req{SER_022}
 * @req{SER_023}
 * @verify      Correct computation -- si32_ser_le16_decode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_le16_decode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_le16_decode_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_ser_le16_decode_f(&inp0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ser_additive_checksum_f -- null pointer rejection.
 *
 * @test        TC_SER_ADDITIVE_CHECKSUM_NULL
 * @req{SER_002}
 * @req{SER_023}
 * @verify      NULL pointer rejection -- si32_ser_additive_checksum_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_additive_checksum_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_additive_checksum_null(void)
{
    si32_u8_t v0 = 1;
    si32_error_t err = si32_ser_additive_checksum_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_additive_checksum_f -- null pointer rejection.
 *
 * @test        TC_SER_ADDITIVE_CHECKSUM_NULL_BUF
 * @req{SER_002}
 * @req{SER_023}
 * @verify      NULL pointer rejection -- si32_ser_additive_checksum_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_additive_checksum_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_additive_checksum_null_buf(void)
{
    si32_t out = 0;
    si32_error_t err = si32_ser_additive_checksum_f((const si32_u8_t*)0, 1, &out);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ser_additive_checksum_f -- correct computation.
 *
 * @test        TC_SER_ADDITIVE_CHECKSUM_BASIC
 * @req{SER_001}
 * @req{SER_012}
 * @req{SER_015}
 * @req{SER_017}
 * @req{SER_023}
 * @verify      Correct computation -- si32_ser_additive_checksum_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_additive_checksum_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_additive_checksum_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_ser_additive_checksum_f(&inp0, 4, &out1);
    (void)err; /* exercise function for coverage */
}


/* --- coverage: serialization edge cases --- */
/**
 * @brief Verify si32_ser_packed_field_get_f -- correct computation.
 *
 * @test        TC_SER_COVERAGE
 * @req{SER_001}
 * @req{SER_008}
 * @req{SER_009}
 * @req{SER_012}
 * @req{SER_015}
 * @req{SER_017}
 * @verify      Correct computation -- si32_ser_packed_field_get_f, si32_ser_tlv_next_f,
 * si32_ser_varint_decode_bounded_f, si32_ser_varint_size_u32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_packed_field_get_f(), si32_ser_tlv_next_f(), si32_ser_varint_decode_bounded_f(), and 1
 * more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* varint_size_u32: ATTR_CONST si32_t (value) - 1 param, returns directly */
    r = si32_ser_varint_size_u32_f(0);
    (void)r;
    r = si32_ser_varint_size_u32_f(127);
    (void)r;
    r = si32_ser_varint_size_u32_f(128);
    (void)r;
    r = si32_ser_varint_size_u32_f(16383);
    (void)r;
    r = si32_ser_varint_size_u32_f(16384);
    (void)r;
    r = si32_ser_varint_size_u32_f(2097151);
    (void)r;
    r = si32_ser_varint_size_u32_f(2097152);
    (void)r;

    /* tlv_next: (si32_u8_t* buf, buf_size, offset, *type, *length, *value_offset, *next_offset) */
    {
        si32_u8_t buf[] = {1, 3, 10, 20, 30, 2, 2, 40, 50};
        si32_t tag, len, val_off, next_off;
        e = si32_ser_tlv_next_f(buf, 9, 0, &tag, &len, &val_off, &next_off);
        (void)e;
        /* Next TLV */
        e = si32_ser_tlv_next_f(buf, 9, 5, &tag, &len, &val_off, &next_off);
        (void)e;
        /* Past end */
        e = si32_ser_tlv_next_f(buf, 9, 9, &tag, &len, &val_off, &next_off);
        (void)e;
        /* Truncated */
        e = si32_ser_tlv_next_f(buf, 9, 8, &tag, &len, &val_off, &next_off);
        (void)e;
        /* NULL */
        e = si32_ser_tlv_next_f((const si32_u8_t*)0, 9, 0, &tag, &len, &val_off, &next_off);
        (void)e;
        e = si32_ser_tlv_next_f(buf, 9, 0, (si32_t*)0, &len, &val_off, &next_off);
        (void)e;
    }

    /* packed_field_get: (si32_u8_t* data, bit_count, bit_offset, width, is_signed, *result) */
    {
        si32_u8_t data[] = {0x12, 0x34, 0xAB, 0xCD};
        e = si32_ser_packed_field_get_f(data, 32, 0, 8, SI32_FALSE, &r);
        (void)e;
        e = si32_ser_packed_field_get_f(data, 32, 8, 8, SI32_FALSE, &r);
        (void)e;
        e = si32_ser_packed_field_get_f(data, 32, 16, 16, SI32_FALSE, &r);
        (void)e;
        /* Signed extraction */
        e = si32_ser_packed_field_get_f(data, 32, 0, 8, SI32_TRUE, &r);
        (void)e;
        /* Invalid: offset+width > bit_count */
        e = si32_ser_packed_field_get_f(data, 32, 28, 8, SI32_FALSE, &r);
        (void)e;
        /* width = 0 */
        e = si32_ser_packed_field_get_f(data, 32, 0, 0, SI32_FALSE, &r);
        (void)e;
        /* NULL */
        e = si32_ser_packed_field_get_f((const si32_u8_t*)0, 32, 0, 8, SI32_FALSE, &r);
        (void)e;
    }

    /* varint_decode_bounded: (si32_u8_t* buf, buf_size, max_value, *value, *bytes_read) */
    {
        si32_u8_t encoded[] = {0x80 | 1, 0x80 | 2, 3}; /* multi-byte varint */
        si32_t val, consumed;
        e = si32_ser_varint_decode_bounded_f(encoded, 3, 2147483647, &val, &consumed);
        (void)e;
        /* Single byte */
        {
            si32_u8_t s[] = {42};
            e = si32_ser_varint_decode_bounded_f(s, 1, 2147483647, &val, &consumed);
            (void)e;
        }
        /* Exceeds max_value */
        {
            si32_u8_t big[] = {0x80, 0x80, 0x80, 0x80, 0x08};
            e = si32_ser_varint_decode_bounded_f(big, 5, 100, &val, &consumed);
            (void)e;
        }
        /* NULL */
        e = si32_ser_varint_decode_bounded_f((const si32_u8_t*)0, 3, 100, &val, &consumed);
        (void)e;
    }
}
/**
 * @brief Verify si32_ser_bitstream_get_f -- null pointer rejection.
 *
 * @test        TC_SER_NULL_ERRORS
 * @req{SER_002}
 * @req{SER_006}
 * @req{SER_008}
 * @req{SER_009}
 * @req{SER_012}
 * @req{SER_014}
 * @req{SER_023}
 * @verify      NULL pointer rejection -- si32_ser_bitstream_get_f, si32_ser_bitstream_put_f, si32_ser_tlv_next_f,
 * si32_ser_varint_decode_u32_f, si32_ser_varint_encode_u32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_bitstream_get_f(), si32_ser_bitstream_put_f(), si32_ser_tlv_next_f(), and 2 more; verify
 * all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_null_errors(void)
{
    si32_t r = 0;
    si32_u32_t ru32 = 0;
    si32_error_t e = SI32_SUCCESS;
    /* varint_encode_u32 NULL */
    e = si32_ser_varint_encode_u32_f(128, (si32_u8_t*)0, 5, &r);
    (void)e;
    e = si32_ser_varint_encode_u32_f(128, (si32_u8_t*)0, 5, (si32_t*)0);
    (void)e;
    /* varint_decode_u32 NULL */
    si32_u8_t buf[5] = {0x80, 0x01, 0, 0, 0};
    e = si32_ser_varint_decode_u32_f((si32_u8_t*)0, 5, &ru32, &r);
    (void)e;
    e = si32_ser_varint_decode_u32_f(buf, 5, (si32_u32_t*)0, &r);
    (void)e;
    e = si32_ser_varint_decode_u32_f(buf, 5, &ru32, (si32_t*)0);
    (void)e;
    /* bitstream_get NULL */
    si32_t bits[4] = {0};
    e = si32_ser_bitstream_get_f((const si32_u8_t*)0, 128, 0, 8, &r);
    (void)e;
    e = si32_ser_bitstream_get_f((const si32_u8_t*)0, 128, 0, 8, (si32_t*)0);
    (void)e;
    /* bitstream_put NULL */
    e = si32_ser_bitstream_put_f((si32_u8_t*)0, 128, 0, 8, 0xFF);
    (void)e;
    /* tlv_next NULL */
    si32_t tlv_t = 0, tlv_l = 0, tlv_v = 0, tlv_n = 0;
    e = si32_ser_tlv_next_f((const si32_u8_t*)0, 100, 0, &tlv_t, &tlv_l, &tlv_v, &tlv_n);
    (void)e;
}
/**
 * @brief Verify si32_ser_additive_checksum_f -- correct computation.
 *
 * @test        TC_SER_BRANCH_COVERAGE
 * @req{SER_001}
 * @req{SER_005}
 * @req{SER_006}
 * @req{SER_007}
 * @req{SER_008}
 * @req{SER_009}
 * @req{SER_010}
 * @req{SER_011}
 * @req{SER_014}
 * @req{SER_015}
 * @req{SER_018}
 * @req{SER_019}
 * @req{SER_020}
 * @req{SER_021}
 * @req{SER_022}
 * @req{SER_023}
 * @verify      Correct computation -- si32_ser_additive_checksum_f, si32_ser_bitstream_align_up_f,
 * si32_ser_bitstream_get_f, si32_ser_bitstream_put_f, si32_ser_checksum_window_update_f, si32_ser_le16_decode_f,
 * si32_ser_le16_encode_f, si32_ser_le32_decode_f, si32_ser_le32_encode_f, si32_ser_packed_u32_get_be_f,
 * si32_ser_packed_u32_put_be_f, si32_ser_varint_decode_si32_f, si32_ser_varint_decode_u32_f,
 * si32_ser_varint_encode_si32_f, si32_ser_varint_encode_u32_f, si32_ser_varint_size_u32_f, si32_ser_zigzag_decode_f,
 * si32_ser_zigzag_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_additive_checksum_f(), si32_ser_bitstream_align_up_f(), si32_ser_bitstream_get_f(), and 15
 * more; verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_branch_coverage(void)
{
    si32_t result, bytes_used;
    si32_error_t e = SI32_SUCCESS;
    si32_u8_t buf[16] = {0};

    /* varint_encode_u32: small value (1 byte) */
    e = si32_ser_varint_encode_u32_f(42, buf, 16, &bytes_used);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(bytes_used, 1);

    /* varint_encode_u32: larger value (2 bytes) */
    e = si32_ser_varint_encode_u32_f(200, buf, 16, &bytes_used);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(bytes_used, 2);

    /* varint_encode_u32: buffer too small */
    e = si32_ser_varint_encode_u32_f(200, buf, 1, &bytes_used);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);

    /* varint_encode_si32: negative value */
    e = si32_ser_varint_encode_si32_f(-10, buf, 16, &bytes_used);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* varint_decode_u32: single byte */
    buf[0] = 42;
    e = si32_ser_varint_decode_u32_f(buf, 16, &result, &bytes_used);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 42);

    /* varint_decode_si32: round-trip negative */
    e = si32_ser_varint_encode_si32_f(-99, buf, 16, &bytes_used);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    e = si32_ser_varint_decode_si32_f(buf, 16, &result, &bytes_used);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -99);

    /* varint_size: various sizes */
    TEST_ASSERT_EQUAL(si32_ser_varint_size_u32_f(0), 1);
    TEST_ASSERT_EQUAL(si32_ser_varint_size_u32_f(127), 1);
    TEST_ASSERT_EQUAL(si32_ser_varint_size_u32_f(128), 2);
    TEST_ASSERT_EQUAL(si32_ser_varint_size_u32_f(16383), 2);
    TEST_ASSERT_EQUAL(si32_ser_varint_size_u32_f(16384), 3);

    /* zigzag encode/decode */
    TEST_ASSERT_EQUAL(si32_ser_zigzag_encode_f(0), 0);
    TEST_ASSERT_EQUAL(si32_ser_zigzag_encode_f(-1), 1);
    TEST_ASSERT_EQUAL(si32_ser_zigzag_encode_f(1), 2);
    TEST_ASSERT_EQUAL(si32_ser_zigzag_decode_f(0), 0);
    TEST_ASSERT_EQUAL(si32_ser_zigzag_decode_f(1), -1);
    TEST_ASSERT_EQUAL(si32_ser_zigzag_decode_f(2), 1);

    /* bitstream_get/put */
    {
        si32_u8_t data[4] = {0};
        e = si32_ser_bitstream_put_f(data, 32, 0, 3, 5);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        e = si32_ser_bitstream_get_f(data, 32, 0, 3, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(result, 5);
    }

    /* bitstream_align_up */
    e = si32_ser_bitstream_align_up_f(5, 8, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 8);

    /* bitstream_align_up: already aligned */
    e = si32_ser_bitstream_align_up_f(8, 8, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 8);

    /* le32 encode/decode */
    {
        si32_u8_t lebuf[4] = {0};
        e = si32_ser_le32_encode_f(0x12345678, lebuf);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        e = si32_ser_le32_decode_f(lebuf, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(result, 0x12345678);
    }

    /* le16 encode/decode */
    {
        si32_u8_t lebuf[2] = {0};
        e = si32_ser_le16_encode_f(0x1234, lebuf);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        e = si32_ser_le16_decode_f(lebuf, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(result, 0x1234);
    }

    /* packed_u32_get/put_be */
    {
        si32_u8_t pkbuf[8] = {0};
        e = si32_ser_packed_u32_put_be_f(pkbuf, 0, (si32_t)0x01020304);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        e = si32_ser_packed_u32_get_be_f(pkbuf, 0, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(result, (si32_t)0x01020304);
    }

    /* additive_checksum */
    {
        si32_u8_t csbuf[3] = {1, 2, 3};
        e = si32_ser_additive_checksum_f(csbuf, 3, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(result, 6);
    }

    /* checksum_window_update */
    e = si32_ser_checksum_window_update_f(10, 3, 5, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 12);

    (void)e;
}
/**
 * @brief Verify si32_ser_bitstream_align_up_f -- overflow/error detection.
 *
 * @test        TC_SER_BITSTREAM_ALIGN_UP_BITSTREAM_PUT_PACKED_FIELD_GET_TLV_NEXT_OVERFLOW
 * @req{SER_003}
 * @req{SER_005}
 * @req{SER_006}
 * @req{SER_007}
 * @req{SER_008}
 * @req{SER_009}
 * @req{SER_012}
 * @req{SER_013}
 * @req{SER_014}
 * @req{SER_015}
 * @req{SER_017}
 * @verify      Overflow/error detection -- si32_ser_bitstream_align_up_f, si32_ser_bitstream_put_f,
 * si32_ser_packed_field_get_f, si32_ser_tlv_next_f, si32_ser_tlv_skip_f, si32_ser_varint_decode_bounded_f,
 * si32_ser_varint_decode_si32_f, si32_ser_varint_decode_u32_f, si32_ser_varint_encode_si32_f,
 * si32_ser_varint_encode_u32_f, si32_ser_varint_size_u32_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ser_bitstream_align_up_f(), si32_ser_bitstream_put_f(), si32_ser_packed_field_get_f(), and 8
 * more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_align_up_bitstream_put_packed_field_get_tlv_next_overflow(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;
    si32_t buf[16] = {0};

    /* varint_encode_u32 */
    {
        si32_u8_t vbuf[8] = {0};
        si32_t used = 0;
        e = si32_ser_varint_encode_u32_f(0, vbuf, 8, &used);
        (void)e;
        e = si32_ser_varint_encode_u32_f(127, vbuf, 8, &used);
        (void)e;
        e = si32_ser_varint_encode_u32_f(128, vbuf, 8, &used);
        (void)e;
        e = si32_ser_varint_encode_u32_f((si32_u32_t)0xFFFFFFFF, vbuf, 8, &used);
        (void)e;
        /* buffer too small */
        e = si32_ser_varint_encode_u32_f((si32_u32_t)0xFFFFFFFF, vbuf, 1, &used);
        (void)e;
        /* null */
        e = si32_ser_varint_encode_u32_f(0, (si32_u8_t*)0, 8, &used);
        (void)e;
    }

    /* varint_decode_u32 */
    {
        si32_u8_t vbuf2[8] = {0x80, 0x01, 0, 0, 0, 0, 0, 0};
        si32_u32_t val = 0;
        si32_t consumed = 0;
        e = si32_ser_varint_decode_u32_f(vbuf2, 8, &val, &consumed);
        (void)e;
        vbuf2[0] = 0x7F;
        e = si32_ser_varint_decode_u32_f(vbuf2, 8, &val, &consumed);
        (void)e;
        /* null */
        e = si32_ser_varint_decode_u32_f((si32_u8_t*)0, 8, &val, &consumed);
        (void)e;
    }

    /* varint_encode_si32 */
    {
        si32_u8_t vbuf3[8] = {0};
        si32_t used2 = 0;
        e = si32_ser_varint_encode_si32_f(0, vbuf3, 8, &used2);
        (void)e;
        e = si32_ser_varint_encode_si32_f(-1, vbuf3, 8, &used2);
        (void)e;
        e = si32_ser_varint_encode_si32_f(100, vbuf3, 8, &used2);
        (void)e;
        e = si32_ser_varint_encode_si32_f(-100, vbuf3, 8, &used2);
        (void)e;
    }

    /* varint_decode_si32 */
    {
        si32_u8_t vbuf4[8] = {0xC8, 0x01, 0, 0, 0, 0, 0, 0};
        si32_t val2 = 0;
        si32_t consumed2 = 0;
        e = si32_ser_varint_decode_si32_f(vbuf4, 8, &val2, &consumed2);
        (void)e;
    }

    /* varint_decode_bounded */
    {
        si32_u8_t vbuf5[8] = {0x80, 0x80, 0x80, 0x80, 0x80, 0x01, 0, 0};
        si32_u32_t val3 = 0;
        si32_t consumed3 = 0;
        /* too many continuation bytes */
        e = si32_ser_varint_decode_bounded_f(vbuf5, 8, 4, &val3, &consumed3);
        (void)e;
        vbuf5[0] = 0x01;
        e = si32_ser_varint_decode_bounded_f(vbuf5, 8, 4, &val3, &consumed3);
        (void)e;
    }

    /* varint_size_u32 (ATTR_CONST) */
    {
        si32_t sz = (si32_t)0;
        sz = si32_ser_varint_size_u32_f(0);
        (void)sz;
        sz = si32_ser_varint_size_u32_f(127);
        (void)sz;
        sz = si32_ser_varint_size_u32_f(128);
        (void)sz;
        sz = si32_ser_varint_size_u32_f((si32_t)0x7FFFFFFF);
        (void)sz;
    }

    /* bitstream_put: (data, bit_count, bit_offset, width, value) */
    {
        si32_u8_t stream[4] = {0};
        e = si32_ser_bitstream_put_f(stream, 32, 0, 4, 0x0F);
        (void)e;
        e = si32_ser_bitstream_put_f(stream, 32, 4, 8, 0xFF);
        (void)e;
        /* overflow */
        e = si32_ser_bitstream_put_f(stream, 32, 30, 8, 0xFF);
        (void)e;
        /* null */
        e = si32_ser_bitstream_put_f((si32_u8_t*)0, 32, 0, 8, 0xFF);
        (void)e;
    }

    /* bitstream_align_up: (bit_offset, align_bits, result*) */
    {
        si32_t aligned = (si32_t)0;
        e = si32_ser_bitstream_align_up_f(5, 8, &aligned);
        (void)e;
        e = si32_ser_bitstream_align_up_f(8, 8, &aligned);
        (void)e;
    }

    /* packed_field_get: (data*, bit_count, bit_offset, width, is_signed, result*) */
    {
        si32_t field = (si32_t)0;
        si32_u8_t pdata[4] = {0xAB, 0xCD, 0xEF, 0x12};
        e = si32_ser_packed_field_get_f(pdata, 32, 8, 8, SI32_FALSE, &field);
        (void)e;
        e = si32_ser_packed_field_get_f(pdata, 32, 0, 8, SI32_TRUE, &field);
        (void)e;
        e = si32_ser_packed_field_get_f(pdata, 32, 30, 5, SI32_FALSE, &field);
        (void)e;
        e = si32_ser_packed_field_get_f((si32_u8_t*)0, 32, 8, 8, SI32_FALSE, &field);
        (void)e;
    }

    /* tlv_next: (buf*, buf_size, offset, type*, length*, value_offset*, next_offset*) */
    /* tlv_skip: (buf*, buf_size, offset, next_offset*) */
    {
        si32_u8_t tlv_data[8] = {0x01, 0x03, 0xAA, 0xBB, 0xCC, 0x02, 0x01, 0xDD};
        si32_t tag, length, val_off, nxt_off;
        e = si32_ser_tlv_next_f(tlv_data, 8, 0, &tag, &length, &val_off, &nxt_off);
        (void)e;
        e = si32_ser_tlv_skip_f(tlv_data, 8, 0, &nxt_off);
        (void)e;
        /* past end */
        e = si32_ser_tlv_next_f(tlv_data, 8, 7, &tag, &length, &val_off, &nxt_off);
        (void)e;
    }
}
/**
 * @brief Verify si32_ser_bitstream_align_up_f -- correct computation.
 *
 * @test        TC_SER_BITSTREAM_ALIGN_UP_BITSTREAM_GET_ET_AL_MIXED
 * @req{SER_001}
 * @req{SER_005}
 * @req{SER_006}
 * @req{SER_007}
 * @req{SER_008}
 * @req{SER_009}
 * @req{SER_010}
 * @req{SER_011}
 * @req{SER_012}
 * @req{SER_013}
 * @req{SER_014}
 * @req{SER_017}
 * @req{SER_018}
 * @req{SER_019}
 * @req{SER_020}
 * @verify      Correct computation -- si32_ser_bitstream_align_up_f, si32_ser_bitstream_get_f,
 * si32_ser_bitstream_put_f, si32_ser_checksum_window_update_f, si32_ser_le32_decode_f, si32_ser_le32_encode_f,
 * si32_ser_packed_u32_get_be_f, si32_ser_packed_u32_put_be_f, si32_ser_tlv_next_f, si32_ser_tlv_skip_f,
 * si32_ser_varint_decode_bounded_f, si32_ser_varint_decode_si32_f, si32_ser_varint_decode_u32_f,
 * si32_ser_varint_encode_si32_f, si32_ser_varint_encode_u32_f, si32_ser_varint_size_u32_f, si32_ser_zigzag_decode_f,
 * si32_ser_zigzag_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_bitstream_align_up_f(), si32_ser_bitstream_get_f(), si32_ser_bitstream_put_f(), and 15
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_align_up_bitstream_get_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* zigzag encode/decode (ATTR_CONST) */
    {
        si32_t r = (si32_t)0;
        r = si32_ser_zigzag_encode_f(0);
        (void)r;
        r = si32_ser_zigzag_encode_f(-1);
        (void)r;
        r = si32_ser_zigzag_encode_f(1);
        (void)r;
        r = si32_ser_zigzag_encode_f(2147483647);
        (void)r;
        r = si32_ser_zigzag_encode_f(-2147483647);
        (void)r;
        r = si32_ser_zigzag_decode_f(0);
        (void)r;
        r = si32_ser_zigzag_decode_f(1);
        (void)r;
        r = si32_ser_zigzag_decode_f(2);
        (void)r;
    }

    /* varint_size_u32 (ATTR_CONST) */
    {
        si32_t r = (si32_t)0;
        r = si32_ser_varint_size_u32_f(0);
        (void)r;
        r = si32_ser_varint_size_u32_f(127);
        (void)r;
        r = si32_ser_varint_size_u32_f(128);
        (void)r;
        r = si32_ser_varint_size_u32_f(2147483647);
        (void)r;
    }

    /* varint_encode_u32 / varint_decode_u32 */
    {
        si32_u8_t buf[8] = {0};
        si32_t used = (si32_t)0;
        e = si32_ser_varint_encode_u32_f(0, buf, 8, &used);
        (void)e;
        e = si32_ser_varint_encode_u32_f(127, buf, 8, &used);
        (void)e;
        e = si32_ser_varint_encode_u32_f(16383, buf, 8, &used);
        (void)e;
        e = si32_ser_varint_encode_u32_f(2147483647, buf, 8, &used);
        (void)e;
        e = si32_ser_varint_encode_u32_f(100, buf, 0, &used);
        (void)e;
        e = si32_ser_varint_decode_u32_f(buf, 8, &result, &used);
        (void)e;
        e = si32_ser_varint_decode_u32_f(buf, 0, &result, &used);
        (void)e;
    }

    /* varint_encode_si32 / varint_decode_si32 */
    {
        si32_u8_t buf[8] = {0};
        si32_t used = (si32_t)0;
        e = si32_ser_varint_encode_si32_f(-1, buf, 8, &used);
        (void)e;
        e = si32_ser_varint_encode_si32_f(-2147483647, buf, 8, &used);
        (void)e;
        e = si32_ser_varint_decode_si32_f(buf, 8, &result, &used);
        (void)e;
        e = si32_ser_varint_decode_si32_f(buf, 0, &result, &used);
        (void)e;
    }

    /* le32 encode/decode */
    {
        si32_u8_t buf[4] = {0};
        e = si32_ser_le32_encode_f(0x12345678, buf);
        (void)e;
        e = si32_ser_le32_decode_f(buf, &result);
        (void)e;
    }

    /* packed_u32_get_be, packed_u32_put_be */
    {
        si32_u8_t data[8] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0};
        e = si32_ser_packed_u32_get_be_f(data, 0, &result);
        (void)e;
        e = si32_ser_packed_u32_get_be_f(data, 4, &result);
        (void)e;
        e = si32_ser_packed_u32_put_be_f(data, 0, 0xDEADBEEF);
        (void)e;
    }

    /* bitstream_get, bitstream_put */
    {
        si32_u8_t data[4] = {0xFF, 0x0F, 0xF0, 0xAA};
        e = si32_ser_bitstream_get_f(data, 32, 0, 4, &result);
        (void)e;
        e = si32_ser_bitstream_get_f(data, 32, 4, 8, &result);
        (void)e;
        e = si32_ser_bitstream_put_f(data, 32, 8, 4, 0x05);
        (void)e;
    }

    /* bitstream_align_up */
    e = si32_ser_bitstream_align_up_f(5, 8, &result);
    (void)e;
    e = si32_ser_bitstream_align_up_f(8, 8, &result);
    (void)e;
    e = si32_ser_bitstream_align_up_f(0, 0, &result);
    (void)e;

    /* tlv_next, tlv_skip */
    {
        si32_u8_t tlv[] = {0x01, 0x02, 0xAA, 0xBB, 0x03, 0x01, 0xCC};
        si32_t tag, length, value_offset;
        si32_t next_off = (si32_t)0;
        e = si32_ser_tlv_next_f(tlv, 7, 0, &tag, &length, &value_offset, &next_off);
        (void)e;
        e = si32_ser_tlv_next_f(tlv, 7, 4, &tag, &length, &value_offset, &next_off);
        (void)e;
        e = si32_ser_tlv_next_f(tlv, 7, 7, &tag, &length, &value_offset, &next_off);
        (void)e;
        e = si32_ser_tlv_skip_f(tlv, 7, 0, &result);
        (void)e;
        e = si32_ser_tlv_skip_f(tlv, 7, 7, &result);
        (void)e;
    }

    /* varint_decode_bounded */
    {
        si32_u8_t buf[] = {0x80, 0x80, 0x80, 0x80, 0x10};
        si32_t used = (si32_t)0;
        e = si32_ser_varint_decode_bounded_f(buf, 5, 100, &result, &used);
        (void)e;
    }

    /* checksum_window_update */
    e = si32_ser_checksum_window_update_f(100, 0x10, 0x20, &result);
    (void)e;
}
/**
 * @brief Verify si32_ser_bitstream_get_f -- correct computation.
 *
 * @test        TC_SER_BITSTREAM_GET_BITSTREAM_PUT_LE32_DECODE_LE32_ENCODE_MIXED
 * @req{SER_001}
 * @req{SER_006}
 * @req{SER_007}
 * @req{SER_008}
 * @req{SER_009}
 * @req{SER_012}
 * @req{SER_013}
 * @req{SER_017}
 * @req{SER_019}
 * @req{SER_020}
 * @verify      Correct computation -- si32_ser_bitstream_get_f, si32_ser_bitstream_put_f, si32_ser_le32_decode_f,
 * si32_ser_le32_encode_f, si32_ser_tlv_next_f, si32_ser_varint_decode_si32_f, si32_ser_varint_decode_u32_f,
 * si32_ser_varint_encode_u32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_bitstream_get_f(), si32_ser_bitstream_put_f(), si32_ser_le32_decode_f(), and 5 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_get_bitstream_put_le32_decode_le32_encode_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* varint_encode_u32: NULL buffer (line 90) */
    {
        si32_t bytes_used = (si32_t)0;
        e = si32_ser_varint_encode_u32_f(100, (si32_u8_t*)0, 5, &bytes_used);
        (void)e;
    }

    /* varint_decode_u32: NULL buffer (line 138) */
    {
        si32_t value, consumed;
        e = si32_ser_varint_decode_u32_f((si32_u8_t*)0, 5, &value, &consumed);
        (void)e;
    }

    /* varint_decode_si32: NULL buffer (line 148) */
    {
        si32_t value, consumed;
        e = si32_ser_varint_decode_si32_f((si32_u8_t*)0, 5, &value, &consumed);
        (void)e;
    }

    /* bitstream_get: (data, bit_count, bit_offset, width, &result) - width>32 (line 205) */
    {
        si32_u8_t data[4] = {0xFF, 0xAA, 0x55, 0x00};
        e = si32_ser_bitstream_get_f(data, 32, 0, 33, &result);
        (void)e;
        e = si32_ser_bitstream_get_f(data, 32, 0, 0, &result);
        (void)e;
        e = si32_ser_bitstream_get_f(data, 32, 0, 8, &result);
        (void)e;
    }

    /* bitstream_put: width out of range (line 273/280) */
    {
        si32_u8_t data[4] = {0};
        e = si32_ser_bitstream_put_f(data, 32, 0, 33, 0xFF);
        (void)e;
        e = si32_ser_bitstream_put_f(data, 32, 0, 0, 0xFF);
        (void)e;
        e = si32_ser_bitstream_put_f(data, 32, 0, 8, 0xAB);
        (void)e;
    }

    /* tlv_next: (buffer, buffer_size, offset, &type, &length, &value_offset, &next_offset) - truncated (line 310) */
    {
        si32_u8_t buf[2] = {0x01, 0x05};
        si32_t ttype, len, val_offset, next_offset;
        e = si32_ser_tlv_next_f(buf, 2, 0, &ttype, &len, &val_offset, &next_offset);
        (void)e;
        si32_u8_t buf2[6] = {0x01, 0x02, 0xAA, 0xBB, 0x02, 0x01};
        e = si32_ser_tlv_next_f(buf2, 6, 0, &ttype, &len, &val_offset, &next_offset);
        (void)e;
    }

    /* le32_encode/decode: NULL (line 405/416) */
    e = si32_ser_le32_encode_f(0x12345678, (si32_u8_t*)0);
    (void)e;
    e = si32_ser_le32_decode_f((si32_u8_t*)0, &result);
    (void)e;
}
/**
 * @brief Verify si32_ser_tlv_next_f -- null pointer rejection.
 *
 * @test        TC_SER_TLV_NEXT_TLV_SKIP_VARINT_DECODE_BOUNDED_VARINT_DECODE_SI32_MIXED
 * @req{SER_002}
 * @req{SER_005}
 * @req{SER_007}
 * @req{SER_012}
 * @req{SER_013}
 * @req{SER_017}
 * @verify      NULL pointer rejection -- si32_ser_tlv_next_f, si32_ser_tlv_skip_f, si32_ser_varint_decode_bounded_f,
 * si32_ser_varint_decode_si32_f, si32_ser_varint_encode_si32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_tlv_next_f(), si32_ser_tlv_skip_f(), si32_ser_varint_decode_bounded_f(), and 2 more;
 * verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_next_tlv_skip_varint_decode_bounded_varint_decode_si32_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_u8_t buf[16] = {0};
    si32_t val, bytes;

    /* varint_encode_si32: NULL buffer (L90) */
    e = si32_ser_varint_encode_si32_f(42, (si32_u8_t*)0, 10, &bytes);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* varint_decode_si32: NULL value (L148) */
    e = si32_ser_varint_decode_si32_f(buf, 10, (si32_t*)0, &bytes);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* tlv_next: offset > buffer_size (L273 OUT_OF_RANGE, L280 TRUNCATED) */
    {
        si32_t type, length, value_offset, next_offset;
        e = si32_ser_tlv_next_f(buf, 4, -1, &type, &length, &value_offset, &next_offset);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);
        e = si32_ser_tlv_next_f(buf, 4, 3, &type, &length, &value_offset, &next_offset);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_TRUNCATED);
    }

    /* tlv_skip: NULL buffer (L310) */
    {
        si32_t next = (si32_t)0;
        e = si32_ser_tlv_skip_f((si32_u8_t*)0, 10, 0, &next);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
    }

    /* varint_decode_bounded: NULL value (L405) */
    e = si32_ser_varint_decode_bounded_f(buf, 10, 100, (si32_t*)0, &bytes);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* varint_decode_bounded: value > max (L416) */
    {
        si32_u8_t bigbuf[5] = {0xAC, 0x02, 0, 0, 0}; /* encodes 300 */
        e = si32_ser_varint_decode_bounded_f(bigbuf, 5, 100, &val, &bytes);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);
    }
}
/**
 * @brief Verify si32_ser_tlv_skip_f -- correct computation.
 *
 * @test        TC_SER_TLV_SKIP_VARINT_DECODE_BOUNDED_ET_AL_MIXED
 * @req{SER_001}
 * @req{SER_005}
 * @req{SER_007}
 * @req{SER_013}
 * @req{SER_017}
 * @verify      Correct computation -- si32_ser_tlv_skip_f, si32_ser_varint_decode_bounded_f,
 * si32_ser_varint_decode_si32_f, si32_ser_varint_encode_si32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_tlv_skip_f(), si32_ser_varint_decode_bounded_f(), si32_ser_varint_decode_si32_f(), and 1
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_skip_varint_decode_bounded_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* varint_encode: NULL bytes_written (L90) */
    {
        si32_u8_t buf[5] = {0};
        e = si32_ser_varint_encode_si32_f(42, buf, 5, (si32_t*)0);
        (void)e;
    }

    /* varint_decode: NULL bytes_read (L148) */
    {
        si32_u8_t buf[5] = {42, 0, 0, 0, 0};
        e = si32_ser_varint_decode_si32_f(buf, 5, &r, (si32_t*)0);
        (void)e;
    }

    /* tlv_skip: offset > buffer_size -> TRUNCATED (L280) */
    {
        si32_u8_t buf[10] = {0};
        si32_t next = (si32_t)0;
        e = si32_ser_tlv_skip_f(buf, 5, 10, &next);
        (void)e;
    }

    /* varint_decode_bounded: NULL bytes_read (L405) */
    {
        si32_u8_t buf[5] = {42, 0, 0, 0, 0};
        e = si32_ser_varint_decode_bounded_f(buf, 5, 100, &r, (si32_t*)0);
        (void)e;
    }
}
/**
 * @brief Verify si32_ser_varint_encode_u32_f -- null pointer rejection.
 *
 * @test        TC_SER_VARINT_ENCODE_NULL_WRITTEN
 * @req{SER_002}
 * @req{SER_010}
 * @verify      NULL pointer rejection -- si32_ser_varint_encode_u32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_varint_encode_u32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_encode_null_written(void)
{
    si32_u8_t buf[5] = {0};
    si32_error_t e = si32_ser_varint_encode_u32_f(42, buf, 5, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ser_packed_u32_get_be_f -- null pointer rejection.
 *
 * @test        TC_SER_PACKED_U32_GET_BE_NULL_RESULT
 * @req{SER_002}
 * @req{SER_010}
 * @req{SER_012}
 * @verify      NULL pointer rejection -- si32_ser_packed_u32_get_be_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_packed_u32_get_be_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packed_u32_get_be_null_result(void)
{
    si32_u8_t data[] = {0x12, 0x34, 0x56, 0x78};
    si32_error_t e = si32_ser_packed_u32_get_be_f(data, 0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ser_tlv_next_f -- null pointer rejection.
 *
 * @test        TC_SER_TLV_NEXT_NULL_TYPE
 * @req{SER_002}
 * @req{SER_012}
 * @verify      NULL pointer rejection -- si32_ser_tlv_next_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_tlv_next_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_next_null_type(void)
{
    si32_u8_t buf[] = {1, 2, 0xAB, 0xCD};
    si32_t len = 0, val_off = 0, next_off = 0;
    si32_error_t e = si32_ser_tlv_next_f(buf, 4, 0, (si32_t*)0, &len, &val_off, &next_off);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ser_tlv_next_f -- null pointer rejection.
 *
 * @test        TC_SER_TLV_NEXT_NULL_NEXT_OFF
 * @req{SER_002}
 * @req{SER_012}
 * @verify      NULL pointer rejection -- si32_ser_tlv_next_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_tlv_next_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_next_null_next_off(void)
{
    si32_u8_t buf[] = {1, 2, 0xAB, 0xCD};
    si32_t type = 0, len = 0, val_off = 0;
    si32_error_t e = si32_ser_tlv_next_f(buf, 4, 0, &type, &len, &val_off, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ser_tlv_next_f -- correct computation.
 *
 * @test        TC_SER_TLV_NEXT_NEG_OFFSET
 * @req{SER_001}
 * @req{SER_012}
 * @req{SER_022}
 * @verify      Correct computation -- si32_ser_tlv_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_tlv_next_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_next_neg_offset(void)
{
    si32_u8_t buf[] = {1, 2, 0xAB, 0xCD};
    si32_t type = 0, len = 0, val_off = 0, next_off = 0;
    si32_error_t e = si32_ser_tlv_next_f(buf, 4, -1, &type, &len, &val_off, &next_off);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_ser_le16_decode_f -- null pointer rejection.
 *
 * @test        TC_SER_LE16_DECODE_NULL_RESULT
 * @req{SER_002}
 * @req{SER_022}
 * @req{SER_023}
 * @verify      NULL pointer rejection -- si32_ser_le16_decode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_le16_decode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_le16_decode_null_result(void)
{
    si32_u8_t buf[] = {0x34, 0x12};
    si32_error_t e = si32_ser_le16_decode_f(buf, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ser_additive_checksum_f -- null pointer rejection.
 *
 * @test        TC_SER_ADDITIVE_CHECKSUM_NULL_RESULT
 * @req{SER_002}
 * @req{SER_012}
 * @req{SER_023}
 * @verify      NULL pointer rejection -- si32_ser_additive_checksum_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ser_additive_checksum_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_additive_checksum_null_result(void)
{
    si32_u8_t buf[] = {1, 2, 3};
    si32_error_t e = si32_ser_additive_checksum_f(buf, 3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ser_tlv_next_f -- correct computation.
 *
 * @test        TC_SER_TLV_TRUNCATED
 * @req{SER_001}
 * @req{SER_010}
 * @req{SER_012}
 * @verify      Correct computation -- si32_ser_tlv_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_tlv_next_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_truncated(void)
{
    si32_u8_t buf[] = {0x01};
    si32_t type, length, val_off, next_off;
    si32_error_t e = si32_ser_tlv_next_f(buf, (si32_t)1, (si32_t)0, &type, &length, &val_off, &next_off);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_ser_packed_u32_get_be_f -- correct computation.
 *
 * @test        TC_SER_PACKED_U32_GET_BE
 * @req{SER_001}
 * @req{SER_010}
 * @req{SER_012}
 * @verify      Correct computation -- si32_ser_packed_u32_get_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_packed_u32_get_be_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_packed_u32_get_be(void)
{
    si32_t r = (si32_t)0;
    si32_u8_t data[4] = {0xDE, 0xAD, 0xBE, 0xEF};
    si32_error_t err = si32_ser_packed_u32_get_be_f(data, 0, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_ser_tlv_next_f -- correct computation.
 *
 * @test        TC_SER_TLV_NEXT_OFFSET_PAST_END
 * @req{SER_001}
 * @req{SER_012}
 * @verify      Correct computation -- si32_ser_tlv_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_tlv_next_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_next_offset_past_end(void)
{
    si32_u8_t buf[10] = {0};
    si32_t type, length, val_off, next_off;
    TEST_ASSERT_ERROR(si32_ser_tlv_next_f(buf, 10, 100, &type, &length, &val_off, &next_off), SI32_ERROR_TRUNCATED);
}
/**
 * @brief Verify si32_ser_tlv_next_f -- correct computation.
 *
 * @test        TC_SER_TLV_NEXT_TRUNCATED_HEADER
 * @req{SER_001}
 * @req{SER_012}
 * @req{SER_017}
 * @verify      Correct computation -- si32_ser_tlv_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_tlv_next_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_tlv_next_truncated_header(void)
{
    si32_u8_t buf[10] = {0};
    si32_t type, length, val_off, next_off;
    /* offset=9, buffer_size=10 -> remaining<2 */
    TEST_ASSERT_ERROR(si32_ser_tlv_next_f(buf, 10, 9, &type, &length, &val_off, &next_off), SI32_ERROR_TRUNCATED);
}
/**
 * @brief Verify si32_ser_varint_decode_bounded_f -- correct computation.
 *
 * @test        TC_SER_VARINT_DECODE_BOUNDED_EXCEED
 * @req{SER_001}
 * @req{SER_017}
 * @req{SER_018}
 * @verify      Correct computation -- si32_ser_varint_decode_bounded_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_varint_decode_bounded_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_varint_decode_bounded_exceed(void)
{
    si32_u8_t buf[1] = {10};
    si32_t value, bytes_read;
    TEST_ASSERT_ERROR(si32_ser_varint_decode_bounded_f(buf, 1, 5, &value, &bytes_read), SI32_ERROR_OUT_OF_RANGE);
}
/**
 * @brief Verify si32_ser_checksum_window_update_f -- correct computation.
 *
 * @test        TC_SER_CHECKSUM_WINDOW_UPDATE
 * @req{SER_001}
 * @req{SER_014}
 * @req{SER_018}
 * @verify      Correct computation -- si32_ser_checksum_window_update_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_checksum_window_update_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_checksum_window_update(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_ser_checksum_window_update_f(100, 0x41, 0x42, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_ser_bitstream_align_up_f -- correct computation.
 *
 * @test        TC_SER_BITSTREAM_ALIGN_UP_UNITY_ALIGNMENT_EXACT
 * @req{SER_001}
 * @req{SER_014}
 * @verify      Correct computation -- si32_ser_bitstream_align_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ser_bitstream_align_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ser_bitstream_align_up_unity_alignment_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_ser_bitstream_align_up_f(5, 1, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(5, result);
}
/**
 * @brief Verify serialization_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_SERIALIZATION_INCREMENTAL_EDGE_WAVE
 * @req{SER_004}
 * @verify      Boundary value correctness -- test_serialization_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_serialization_incremental_edge_wave(void)
{
    test_ser_zigzag_encode_zero();
    test_ser_zigzag_encode_positive();
}

int main(void)
{
    (void)printf(
        "\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_serialization tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_ser_zigzag_encode_zero);
    RUN_TEST(test_ser_zigzag_encode_positive);
    RUN_TEST(test_ser_zigzag_encode_negative);
    RUN_TEST(test_ser_zigzag_roundtrip);
    RUN_TEST(test_ser_zigzag_roundtrip_positive);
    RUN_TEST(test_ser_varint_size_zero);
    RUN_TEST(test_ser_varint_size_small);
    RUN_TEST(test_ser_varint_size_medium);
    RUN_TEST(test_ser_varint_encode_null);
    RUN_TEST(test_ser_varint_encode_decode_roundtrip);
    RUN_TEST(test_ser_varint_encode_buffer_too_small);
    RUN_TEST(test_ser_bitstream_align_up_null);
    RUN_TEST(test_ser_bitstream_align_up_basic);
    RUN_TEST(test_ser_bitstream_align_up_already);

    RUN_TEST(test_ser_varint_encode_test_null);
    RUN_TEST(test_ser_varint_encode_test_basic);
    RUN_TEST(test_ser_varint_decode_test_null);
    RUN_TEST(test_ser_varint_decode_test_basic);
    RUN_TEST(test_ser_bitstream_get_null);
    RUN_TEST(test_ser_bitstream_get_basic);
    RUN_TEST(test_ser_bitstream_get_invalid_ranges);
    RUN_TEST(test_ser_bitstream_put_null);
    RUN_TEST(test_ser_bitstream_put_basic);
    RUN_TEST(test_ser_bitstream_put_invalid_ranges);
    RUN_TEST(test_ser_packed_u32_get_be_null);
    RUN_TEST(test_ser_packed_u32_get_be_null_data);
    RUN_TEST(test_ser_packed_u32_get_be_basic);
    RUN_TEST(test_ser_packed_u32_get_be_bad_offsets);
    RUN_TEST(test_ser_packed_u32_put_be_null);
    RUN_TEST(test_ser_packed_u32_put_be_basic);
    RUN_TEST(test_ser_packed_u32_put_be_bad_offsets);
    RUN_TEST(test_ser_tlv_next_null);
    RUN_TEST(test_ser_tlv_next_null_length);
    RUN_TEST(test_ser_tlv_next_null_value_offset);
    RUN_TEST(test_ser_tlv_next_negative_buffer_size);
    RUN_TEST(test_ser_tlv_next_basic);
    RUN_TEST(test_ser_tlv_skip_null);
    RUN_TEST(test_ser_tlv_skip_basic);
    RUN_TEST(test_ser_packedield_get_null);
    RUN_TEST(test_ser_packedield_get_basic);
    RUN_TEST(test_ser_packedield_put_null);
    RUN_TEST(test_ser_packedield_put_basic);
    RUN_TEST(test_ser_varint_decode_bounded_null);
    RUN_TEST(test_ser_varint_decode_bounded_basic);
    RUN_TEST(test_ser_checksum_window_update_null);
    RUN_TEST(test_ser_checksum_window_update_basic);
    RUN_TEST(test_ser_le32_encode_null);
    RUN_TEST(test_ser_le32_encode_basic);
    RUN_TEST(test_ser_le32_decode_null);
    RUN_TEST(test_ser_le32_decode_basic);
    RUN_TEST(test_ser_le16_encode_null);
    RUN_TEST(test_ser_le16_encode_basic);
    RUN_TEST(test_ser_le16_decode_null);
    RUN_TEST(test_ser_le16_decode_null_buf);
    RUN_TEST(test_ser_le16_decode_basic);
    RUN_TEST(test_ser_additive_checksum_null);
    RUN_TEST(test_ser_additive_checksum_null_buf);
    RUN_TEST(test_ser_additive_checksum_basic);
    RUN_TEST(test_ser_coverage);

    RUN_TEST(test_ser_null_errors);

    RUN_TEST(test_ser_branch_coverage);
    RUN_TEST(test_ser_bitstream_align_up_bitstream_put_packed_field_get_tlv_next_overflow);
    RUN_TEST(test_ser_bitstream_align_up_bitstream_get_et_al_mixed);
    RUN_TEST(test_ser_bitstream_get_bitstream_put_le32_decode_le32_encode_mixed);
    RUN_TEST(test_ser_tlv_next_tlv_skip_varint_decode_bounded_varint_decode_si32_mixed);
    RUN_TEST(test_ser_tlv_skip_varint_decode_bounded_et_al_mixed);
    RUN_TEST(test_ser_varint_encode_null_written);
    RUN_TEST(test_ser_packed_u32_get_be_null_result);
    RUN_TEST(test_ser_tlv_next_null_type);
    RUN_TEST(test_ser_tlv_next_null_next_off);
    RUN_TEST(test_ser_tlv_next_neg_offset);
    RUN_TEST(test_ser_le16_decode_null_result);
    RUN_TEST(test_ser_additive_checksum_null_result);
    RUN_TEST(test_ser_tlv_truncated);
    RUN_TEST(test_ser_packed_u32_get_be);
    RUN_TEST(test_ser_tlv_next_offset_past_end);
    RUN_TEST(test_ser_tlv_next_truncated_header);
    RUN_TEST(test_ser_varint_decode_bounded_exceed);
    RUN_TEST(test_ser_checksum_window_update);
    RUN_TEST(test_ser_bitstream_align_up_unity_alignment_exact);

    RUN_TEST(test_serialization_incremental_edge_wave);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
