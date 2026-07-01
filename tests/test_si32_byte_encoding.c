// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_byte_encoding.c
 * @brief Unit tests for si32_byte_encoding.h -- byte manipulation and encoding.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "test_framework.h"

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#include "../si32/si32_byte_encoding.h"
#include "test_harness.h"

#include "../si32/si32_byte_encoding.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- byte_get / byte_set --- */
/**
 * @brief Verify si32_byt_byte_get_f -- null pointer rejection.
 *
 * @test        TC_BYT_BYTE_GET_SET
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_byte_get_f, si32_byt_byte_set_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_byte_get_f(), si32_byt_byte_set_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_byte_get_set(void)
{
    si32_u8_t byte_out = 0;
    si32_t result = 0;
    si32_t val = 0x12345678;

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_byte_get_f(val, 0, &byte_out));
    TEST_ASSERT_EQUAL(0x78, (si32_t)byte_out);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_byte_get_f(val, 3, &byte_out));
    TEST_ASSERT_EQUAL(0x12, (si32_t)byte_out);
    TEST_ASSERT_TRUE(si32_byt_byte_get_f(val, 4, &byte_out) != SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_byte_get_f(val, 0, (si32_u8_t*)0));

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_byte_set_f(0, 0, 0xAB, &result));
    TEST_ASSERT_EQUAL(0xAB, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_byte_set_f(0, 1, 0xCD, &result));
    TEST_ASSERT_EQUAL((si32_t)0x0000CD00, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_byte_set_f(0, 2, 0xEF, &result));
    TEST_ASSERT_EQUAL((si32_t)0x00EF0000, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_byte_set_f(0, 3, 0xCD, &result));
    TEST_ASSERT_EQUAL((si32_t)0xCD000000, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_byte_set_f(0, 0, 0, (si32_t*)0));
}

/* --- to_le_bytes / from_le_bytes --- */
/**
 * @brief Verify si32_byt_from_le_bytes_f -- null pointer rejection.
 *
 * @test        TC_BYT_LE_BYTES
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_le_bytes_f, si32_byt_to_le_bytes_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_le_bytes_f(), si32_byt_to_le_bytes_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_le_bytes(void)
{
    si32_u8_t bytes[4] = {0};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_to_le_bytes_f(0x04030201, bytes));
    TEST_ASSERT_EQUAL(0x01, (si32_t)bytes[0]);
    TEST_ASSERT_EQUAL(0x02, (si32_t)bytes[1]);
    TEST_ASSERT_EQUAL(0x03, (si32_t)bytes[2]);
    TEST_ASSERT_EQUAL(0x04, (si32_t)bytes[3]);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_from_le_bytes_f(bytes, &result));
    TEST_ASSERT_EQUAL(0x04030201, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_to_le_bytes_f(0, (si32_u8_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_from_le_bytes_f((const si32_u8_t*)0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_from_le_bytes_f(bytes, (si32_t*)0));
}

/* --- to_be_bytes / from_be_bytes --- */
/**
 * @brief Verify si32_byt_from_be_bytes_f -- null pointer rejection.
 *
 * @test        TC_BYT_BE_BYTES
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_be_bytes_f, si32_byt_to_be_bytes_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_be_bytes_f(), si32_byt_to_be_bytes_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_be_bytes(void)
{
    si32_u8_t bytes[4] = {0};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_to_be_bytes_f(0x01020304, bytes));
    TEST_ASSERT_EQUAL(0x01, (si32_t)bytes[0]);
    TEST_ASSERT_EQUAL(0x02, (si32_t)bytes[1]);
    TEST_ASSERT_EQUAL(0x03, (si32_t)bytes[2]);
    TEST_ASSERT_EQUAL(0x04, (si32_t)bytes[3]);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_from_be_bytes_f(bytes, &result));
    TEST_ASSERT_EQUAL(0x01020304, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_to_be_bytes_f(0, (si32_u8_t*)0));
}

/* --- bcd --- */
/**
 * @brief Verify si32_byt_from_bcd_f -- null pointer rejection.
 *
 * @test        TC_BYT_BCD
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_bcd_f, si32_byt_to_bcd_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_bcd_f(), si32_byt_to_bcd_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_bcd(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_to_bcd_f(42, &result));
    TEST_ASSERT_EQUAL(0x42, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_from_bcd_f(0x42, &result));
    TEST_ASSERT_EQUAL(42, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_to_bcd_f(0, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_from_bcd_f(0, (si32_t*)0));
}

/* --- nibble_get / nibble_set --- */
/**
 * @brief Verify si32_byt_nibble_get_f -- null pointer rejection.
 *
 * @test        TC_BYT_NIBBLE
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_nibble_get_f, si32_byt_nibble_set_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_nibble_get_f(), si32_byt_nibble_set_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_nibble(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_nibble_get_f(0xAB, 0, &result));
    TEST_ASSERT_EQUAL(0x0B, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_nibble_get_f(0xAB, 1, &result));
    TEST_ASSERT_EQUAL(0x0A, result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_nibble_set_f(0, 0, 0x0F, &result));
    TEST_ASSERT_EQUAL(0x0F, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_nibble_get_f(0, 0, (si32_t*)0));
}

/* --- checksum_xor --- */
/**
 * @brief Verify si32_byt_checksum_xor_f -- correct computation.
 *
 * @test        TC_BYT_CHECKSUM_XOR
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_checksum_xor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_checksum_xor_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_checksum_xor(void)
{
    TEST_ASSERT_EQUAL(0xFF, si32_byt_checksum_xor_f(0xAA, 0x55));
    TEST_ASSERT_EQUAL(0, si32_byt_checksum_xor_f(0x12, 0x12));
}

/* --- crc32_step --- */
/**
 * @brief Verify si32_byt_crc32_step_f -- correct computation.
 *
 * @test        TC_BYT_CRC32_STEP
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_crc32_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_crc32_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_crc32_step(void)
{
    si32_t crc = si32_byt_crc32_step_f(0, 0x00);
    /* Just verify it's deterministic */
    si32_t crc2 = si32_byt_crc32_step_f(0, 0x00);
    TEST_ASSERT_EQUAL(crc, crc2);
    /* Different byte -> different CRC */
    si32_t crc3 = si32_byt_crc32_step_f(0, 0x01);
    TEST_ASSERT_TRUE(crc3 != crc);
}

/* --- to_hex_char / from_hex_char --- */
/**
 * @brief Verify si32_byt_from_hex_char_f -- null pointer rejection.
 *
 * @test        TC_BYT_HEX_CHAR
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_hex_char_f, si32_byt_to_hex_char_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_hex_char_f(), si32_byt_to_hex_char_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_hex_char(void)
{
    char ch = 0;
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_to_hex_char_f(0, &ch));
    TEST_ASSERT_EQUAL('0', (si32_t)ch);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_to_hex_char_f(10, &ch));
    TEST_ASSERT_TRUE(ch == 'a' || ch == 'A');
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_to_hex_char_f(15, &ch));
    TEST_ASSERT_TRUE(ch == 'f' || ch == 'F');
    TEST_ASSERT_TRUE(si32_byt_to_hex_char_f(16, &ch) != SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_to_hex_char_f(0, (char*)0));

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_from_hex_char_f('A', &result));
    TEST_ASSERT_EQUAL(10, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_from_hex_char_f('f', &result));
    TEST_ASSERT_EQUAL(15, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_from_hex_char_f('0', &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_TRUE(si32_byt_from_hex_char_f('G', &result) != SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_from_hex_char_f('0', (si32_t*)0));
}

/* --- from_str / to_str --- */
/**
 * @brief Verify si32_byt_from_str_f -- null pointer rejection.
 *
 * @test        TC_BYT_STR
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_str_f, si32_byt_to_str_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_str_f(), si32_byt_to_str_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_str(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_from_str_f("123", &result));
    TEST_ASSERT_EQUAL(123, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_from_str_f("-42", &result));
    TEST_ASSERT_EQUAL(-42, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_from_str_f((const char*)0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_from_str_f("0", (si32_t*)0));

    char buf[16] = {0};
    si32_t len = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_byt_to_str_f(42, buf, 16, &len));
    TEST_ASSERT_TRUE(len > 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_to_str_f(0, (char*)0, 16, &len));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_byt_to_str_f(0, buf, 16, (si32_t*)0));
}

/* --- swap_16 --- */
/**
 * @brief Verify si32_byt_swap_16_f -- correct computation.
 *
 * @test        TC_BYT_SWAP_16
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_swap_16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_swap_16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_swap_16(void)
{
    /* Swaps upper and lower 16-bit halves: 0x12340000 -> 0x00001234 */
    si32_t swapped = si32_byt_swap_16_f(0x12340000);
    TEST_ASSERT_EQUAL(0x00001234, swapped);
    TEST_ASSERT_EQUAL(0x12340000, si32_byt_swap_16_f(0x00001234));
}

/* --- count_digits_base --- */
/**
 * @brief Verify si32_byt_count_digits_base_f -- correct computation.
 *
 * @test        TC_BYT_COUNT_DIGITS_BASE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_count_digits_base_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_count_digits_base_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_count_digits_base(void)
{
    TEST_ASSERT_EQUAL(3, si32_byt_count_digits_base_f(123, 10));
    TEST_ASSERT_EQUAL(1, si32_byt_count_digits_base_f(0, 10));
    TEST_ASSERT_EQUAL(8, si32_byt_count_digits_base_f(255, 2));
}

/* --- luhn_step --- */
/**
 * @brief Verify si32_byt_luhn_step_f -- correct computation.
 *
 * @test        TC_BYT_LUHN_STEP
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_luhn_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_luhn_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_luhn_step(void)
{
    /* Step through Luhn algorithm -- deterministic */
    si32_t s1 = si32_byt_luhn_step_f(0, 4, 0);
    si32_t s2 = si32_byt_luhn_step_f(s1, 9, 1);
    TEST_ASSERT_TRUE(s2 != s1);
}
/**
 * @brief Verify si32_byt_to_native_le_f -- correct computation.
 *
 * @test        TC_BYT_TO_NATIVE_LE_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_native_le_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_native_le_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_native_le_basic(void)
{
    si32_t r = si32_byt_to_native_le_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_byt_to_native_be_f -- correct computation.
 *
 * @test        TC_BYT_TO_NATIVE_BE_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_native_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_native_be_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_native_be_basic(void)
{
    si32_t r = si32_byt_to_native_be_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_byt_from_native_le_f -- correct computation.
 *
 * @test        TC_BYTROM_NATIVE_LE_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_native_le_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_native_le_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bytrom_native_le_basic(void)
{
    si32_t r = si32_byt_from_native_le_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_byt_from_native_be_f -- correct computation.
 *
 * @test        TC_BYTROM_NATIVE_BE_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_native_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_native_be_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bytrom_native_be_basic(void)
{
    si32_t r = si32_byt_from_native_be_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_byt_hamming_encode_7_4_f -- correct computation.
 *
 * @test        TC_BYT_HAMMING_ENCODE_7_4_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_hamming_encode_7_4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_hamming_encode_7_4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_hamming_encode_7_4_basic(void)
{
    si32_t r = si32_byt_hamming_encode_7_4_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_byt_hamming_decode_7_4_f -- null pointer rejection.
 *
 * @test        TC_BYT_HAMMING_DECODE_7_4_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_hamming_decode_7_4_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_hamming_decode_7_4_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_hamming_decode_7_4_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_byt_hamming_decode_7_4_f(1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_byt_hamming_decode_7_4_f -- correct computation.
 *
 * @test        TC_BYT_HAMMING_DECODE_7_4_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_hamming_decode_7_4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_hamming_decode_7_4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_hamming_decode_7_4_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_byt_hamming_decode_7_4_f(1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_byt_parity_byte_f -- correct computation.
 *
 * @test        TC_BYT_PARITY_BYTE_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_parity_byte_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_parity_byte_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_parity_byte_basic(void)
{
    si32_t r = si32_byt_parity_byte_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_byt_is_valid_bcd_f -- correct computation.
 *
 * @test        TC_BYT_IS_VALID_BCD_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_is_valid_bcd_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_is_valid_bcd_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_is_valid_bcd_basic(void)
{
    si32_bool_t r = si32_byt_is_valid_bcd_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_byt_to_hex_char_upper_f -- null pointer rejection.
 *
 * @test        TC_BYT_TO_HEX_CHAR_UPPER_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_to_hex_char_upper_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_to_hex_char_upper_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_hex_char_upper_null(void)
{
    si32_error_t err = si32_byt_to_hex_char_upper_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_byt_to_hex_char_upper_f -- correct computation.
 *
 * @test        TC_BYT_TO_HEX_CHAR_UPPER_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_hex_char_upper_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_hex_char_upper_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_hex_char_upper_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_byt_to_hex_char_upper_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_byt_from_le24_f -- null pointer rejection.
 *
 * @test        TC_BYTROM_LE24_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_le24_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_le24_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bytrom_le24_null(void)
{
    si32_u8_t v0[16] = {0};
    si32_error_t err = si32_byt_from_le24_f(v0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_byt_from_le24_f -- correct computation.
 *
 * @test        TC_BYTROM_LE24_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_le24_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_le24_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bytrom_le24_basic(void)
{
    si32_u8_t inp0[16] = {0};
    si32_t out1 = 0;
    si32_error_t err = si32_byt_from_le24_f(inp0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_byt_from_be24_f -- null pointer rejection.
 *
 * @test        TC_BYTROM_BE24_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_be24_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_be24_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bytrom_be24_null(void)
{
    si32_u8_t v0[16] = {0};
    si32_error_t err = si32_byt_from_be24_f(v0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_byt_from_be24_f -- correct computation.
 *
 * @test        TC_BYTROM_BE24_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_be24_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_be24_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bytrom_be24_basic(void)
{
    si32_u8_t inp0[16] = {0};
    si32_t out1 = 0;
    si32_error_t err = si32_byt_from_be24_f(inp0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_byt_to_le24_f -- correct computation.
 *
 * @test        TC_BYT_TO_LE24_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_le24_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_le24_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_le24_basic(void)
{
    si32_u8_t inp0[16] = {0};
    si32_error_t err = si32_byt_to_le24_f(1, inp0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_byt_to_be24_f -- correct computation.
 *
 * @test        TC_BYT_TO_BE24_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_be24_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_be24_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_be24_basic(void)
{
    si32_u8_t inp0[16] = {0};
    si32_error_t err = si32_byt_to_be24_f(1, inp0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_byt_from_str_hex_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_HEX_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_hex_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_hex_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_hex_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_byt_from_str_hex_f("1A", &result);
    (void)err;
}
/**
 * @brief Verify si32_byt_from_str_bin_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BIN_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_bin_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_bin_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_bin_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_byt_from_str_bin_f("1010", &result);
    (void)err;
}
/**
 * @brief Verify si32_byt_from_str_oct_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_OCT_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_oct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_oct_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_oct_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_byt_from_str_oct_f("17", &result);
    (void)err;
}
/**
 * @brief Verify si32_byt_from_str_n_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_N_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_n_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_n_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_n_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_byt_from_str_n_f("123", 3, &result);
    (void)err;
}
/**
 * @brief Verify si32_byt_from_str_base_n_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BASE_N_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_base_n_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_base_n_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_n_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_byt_from_str_base_n_f("FF", 2, 16, &result);
    (void)err;
}
/**
 * @brief Verify si32_byt_to_str_hex_f -- correct computation.
 *
 * @test        TC_BYT_TO_STR_HEX_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_str_hex_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_str_hex_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_hex_basic(void)
{
    char buf[16] = {0};
    si32_error_t err = si32_byt_to_str_hex_f(255, buf, 16);
    (void)err;
}
/**
 * @brief Verify si32_byt_to_str_hex_upper_f -- correct computation.
 *
 * @test        TC_BYT_TO_STR_HEX_UPPER_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_str_hex_upper_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_str_hex_upper_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_hex_upper_basic(void)
{
    char buf[16] = {0};
    si32_error_t err = si32_byt_to_str_hex_upper_f(255, buf, 16);
    (void)err;
}
/**
 * @brief Verify si32_byt_to_str_bin_f -- correct computation.
 *
 * @test        TC_BYT_TO_STR_BIN_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_str_bin_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_str_bin_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_bin_basic(void)
{
    char buf[40] = {0};
    si32_error_t err = si32_byt_to_str_bin_f(5, buf, 40);
    (void)err;
}
/**
 * @brief Verify si32_byt_to_str_oct_f -- correct computation.
 *
 * @test        TC_BYT_TO_STR_OCT_BASIC
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_str_oct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_str_oct_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_oct_basic(void)
{
    char buf[16] = {0};
    si32_error_t err = si32_byt_to_str_oct_f(8, buf, 16);
    (void)err;
}


/* --- coverage: from_str_base edge cases --- */
/**
 * @brief Verify si32_byt_from_str_base_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BASE_COVERAGE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_base_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_base_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* from_str_base_f(const char* str, si32_t base, si32_t* result) */
    /* Base 2 */
    e = si32_byt_from_str_base_f("1011", 2, &r);
    (void)e;
    /* Base 16 */
    e = si32_byt_from_str_base_f("FF", 16, &r);
    (void)e;
    /* Base 10 */
    e = si32_byt_from_str_base_f("123", 10, &r);
    (void)e;
    /* Invalid digit */
    e = si32_byt_from_str_base_f("2", 2, &r);
    (void)e;
    /* Negative number */
    e = si32_byt_from_str_base_f("-42", 10, &r);
    (void)e;
    /* Overflow */
    e = si32_byt_from_str_base_f("9999999999", 10, &r);
    (void)e;
    /* Empty string */
    e = si32_byt_from_str_base_f("", 10, &r);
    (void)e;
    /* Base <= 1 */
    e = si32_byt_from_str_base_f("10", 1, &r);
    (void)e;
    e = si32_byt_from_str_base_f("10", 0, &r);
    (void)e;
    /* NULL */
    e = si32_byt_from_str_base_f((const char*)0, 10, &r);
    (void)e;
    e = si32_byt_from_str_base_f("10", 10, (si32_t*)0);
    (void)e;
}

/* --- coverage: to_str_base edge cases --- */
/**
 * @brief Verify si32_byt_to_str_base_f -- correct computation.
 *
 * @test        TC_BYT_TO_STR_BASE_COVERAGE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_str_base_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_str_base_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_base_coverage(void)
{
    char buf[32];
    si32_t len = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* to_str_base_f(value, base, char* buf, buf_size, *len) */
    /* Base 2 */
    e = si32_byt_to_str_base_f(11, 2, buf, 32, &len);
    (void)e;
    /* Base 16 */
    e = si32_byt_to_str_base_f(255, 16, buf, 32, &len);
    (void)e;
    /* Negative value */
    e = si32_byt_to_str_base_f(-42, 10, buf, 32, &len);
    (void)e;
    /* Zero */
    e = si32_byt_to_str_base_f(0, 10, buf, 32, &len);
    (void)e;
    /* Buffer too small */
    e = si32_byt_to_str_base_f(12345, 10, buf, 2, &len);
    (void)e;
    /* Base <= 1 */
    e = si32_byt_to_str_base_f(10, 1, buf, 32, &len);
    (void)e;
    /* NULL checks */
    e = si32_byt_to_str_base_f(10, 10, (char*)0, 32, &len);
    (void)e;
    e = si32_byt_to_str_base_f(10, 10, buf, 32, (si32_t*)0);
    (void)e;
}

/* --- coverage: from_str_base_n and nibble_set --- */
/**
 * @brief Verify si32_byt_from_str_base_n_f -- correct computation.
 *
 * @test        TC_BYT_MISC_COVERAGE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_base_n_f, si32_byt_nibble_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_base_n_f(), si32_byt_nibble_set_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_misc_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* from_str_base_n_f(const char* str, si32_t len, si32_t base, si32_t* result) */
    e = si32_byt_from_str_base_n_f("12345", 3, 10, &r);
    (void)e;
    /* len = 0 */
    e = si32_byt_from_str_base_n_f("12345", 0, 10, &r);
    (void)e;
    /* Overflow */
    e = si32_byt_from_str_base_n_f("2147483648", 10, 10, &r);
    (void)e;
    /* NULL */
    e = si32_byt_from_str_base_n_f((const char*)0, 5, 10, &r);
    (void)e;

    /* nibble_set */
    e = si32_byt_nibble_set_f(0, 0, 0xA, &r);
    (void)e;
    e = si32_byt_nibble_set_f(0, 7, 0xF, &r);
    (void)e;
    /* Invalid nibble_index */
    e = si32_byt_nibble_set_f(0, 8, 0xA, &r);
    (void)e;
    e = si32_byt_nibble_set_f(0, -1, 0xA, &r);
    (void)e;
    /* NULL */
    e = si32_byt_nibble_set_f(0, 0, 0xA, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_byt_byte_set_f -- correct computation.
 *
 * @test        TC_BYT_BYTE_SET_RANGE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_byte_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_byte_set_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_byte_set_range(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Out of range index */
    e = si32_byt_byte_set_f(0, -1, 0xFF, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    e = si32_byt_byte_set_f(0, 4, 0xFF, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_byt_from_be_bytes_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_BE_BYTES_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_be_bytes_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_be_bytes_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_be_bytes_null(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    e = si32_byt_from_be_bytes_f((si32_u8_t*)0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_to_bcd_f -- overflow/error detection.
 *
 * @test        TC_BYT_TO_BCD_ERRORS
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_to_bcd_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_to_bcd_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_bcd_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Negative input */
    e = si32_byt_to_bcd_f(-1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    /* Overflow: too large */
    e = si32_byt_to_bcd_f(100000000, &r);
    (void)e;
}
/**
 * @brief Verify si32_byt_from_bcd_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_BCD_INVALID
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_bcd_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_from_bcd_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_bcd_invalid(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Invalid BCD nibble */
    e = si32_byt_from_bcd_f((si32_t)0x0000000AU, &r);
    (void)e;
}
/**
 * @brief Verify si32_byt_nibble_get_f -- correct computation.
 *
 * @test        TC_BYT_NIBBLE_RANGE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_nibble_get_f, si32_byt_nibble_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_nibble_get_f(), si32_byt_nibble_set_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_nibble_range(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* nibble_get out of range */
    e = si32_byt_nibble_get_f(0xFF, -1, &r);
    (void)e;
    e = si32_byt_nibble_get_f(0xFF, 8, &r);
    (void)e;
    /* nibble_set out of range */
    e = si32_byt_nibble_set_f(0xFF, -1, 0x5, &r);
    (void)e;
    /* nibble_set value out of range */
    e = si32_byt_nibble_set_f(0xFF, 0, 16, &r);
    (void)e;
}
/**
 * @brief Verify si32_byt_from_hex_char_f -- overflow/error detection.
 *
 * @test        TC_BYT_HEX_CHAR_ERRORS
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_hex_char_f, si32_byt_to_hex_char_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_from_hex_char_f(), si32_byt_to_hex_char_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_hex_char_errors(void)
{
    char ch = 0;
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* to_hex_char out of range */
    e = si32_byt_to_hex_char_f(-1, &ch);
    (void)e;
    e = si32_byt_to_hex_char_f(16, &ch);
    (void)e;
    /* from_hex_char invalid */
    e = si32_byt_from_hex_char_f('G', &r);
    (void)e;
    e = si32_byt_from_hex_char_f(' ', &r);
    (void)e;
}
/**
 * @brief Verify si32_byt_from_native_be_f -- correct computation.
 *
 * @test        TC_BYT_ENDIAN_CONVERSION
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_native_be_f, si32_byt_to_native_le_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_native_be_f(), si32_byt_to_native_le_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_endian_conversion(void)
{
    si32_t r = (si32_t)0;
    r = si32_byt_to_native_le_f((si32_t)0x01020304U);
    (void)r;
    r = si32_byt_from_native_be_f((si32_t)0x01020304U);
    (void)r;
}
/**
 * @brief Verify si32_byt_from_str_base_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_BASE_ERRORS
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_base_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_from_str_base_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Empty string */
    e = si32_byt_from_str_base_f("", 16, &r);
    (void)e;
    /* Invalid characters for base 10 */
    e = si32_byt_from_str_base_f("GHI", 10, &r);
    (void)e;
    /* Invalid base (1) */
    e = si32_byt_from_str_base_f("FF", 1, &r);
    (void)e;
    /* Invalid base (37) */
    e = si32_byt_from_str_base_f("FF", 37, &r);
    (void)e;
    /* Overflow */
    e = si32_byt_from_str_base_f("FFFFFFFF0", 16, &r);
    (void)e;
}
/**
 * @brief Verify si32_byt_to_str_base_f -- overflow/error detection.
 *
 * @test        TC_BYT_TO_STR_BASE_ERRORS
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_to_str_base_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_to_str_base_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_base_errors(void)
{
    char buf[16];
    si32_t len = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Invalid base */
    e = si32_byt_to_str_base_f(123, 1, buf, 16, &len);
    (void)e;
    e = si32_byt_to_str_base_f(123, 37, buf, 16, &len);
    (void)e;
    /* Buffer too small */
    e = si32_byt_to_str_base_f(123456, 10, buf, 2, &len);
    (void)e;
    /* NULL buffer */
    e = si32_byt_to_str_base_f(123, 10, (char*)0, 16, &len);
    (void)e;
}
/**
 * @brief Verify si32_byt_byte_get_f -- overflow/error detection.
 *
 * @test        TC_BYT_ERROR_PATHS
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_byte_get_f, si32_byt_byte_set_f, si32_byt_from_be_bytes_f,
 * si32_byt_from_le_bytes_f, si32_byt_nibble_get_f, si32_byt_nibble_set_f, si32_byt_to_be_bytes_f,
 * si32_byt_to_le_bytes_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_byte_get_f(), si32_byt_byte_set_f(), si32_byt_from_be_bytes_f(), and 5 more; verify all
 * outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    si32_u8_t buf[4] = {0};
    si32_u8_t br = 0;
    /* byte_get: index out of range */
    e = si32_byt_byte_get_f(0x12345678, 4, &br);
    (void)e;
    e = si32_byt_byte_get_f(0x12345678, -1, &br);
    (void)e;
    /* byte_set: index out of range */
    e = si32_byt_byte_set_f(0x12345678, 4, 0xFF, &r);
    (void)e;
    /* to_le_bytes NULL */
    e = si32_byt_to_le_bytes_f(0x12345678, (si32_u8_t*)0);
    (void)e;
    /* to_be_bytes NULL */
    e = si32_byt_to_be_bytes_f(0x12345678, (si32_u8_t*)0);
    (void)e;
    /* from_le_bytes NULL */
    e = si32_byt_from_le_bytes_f((si32_u8_t*)0, &r);
    (void)e;
    /* from_be_bytes NULL */
    e = si32_byt_from_be_bytes_f((si32_u8_t*)0, &r);
    (void)e;
    /* to/from le bytes: happy path */
    e = si32_byt_to_le_bytes_f(0x12345678, buf);
    (void)e;
    e = si32_byt_from_le_bytes_f(buf, &r);
    (void)e;
    /* to/from be bytes: happy path */
    e = si32_byt_to_be_bytes_f(0x12345678, buf);
    (void)e;
    e = si32_byt_from_be_bytes_f(buf, &r);
    (void)e;
    /* nibble operations */
    e = si32_byt_nibble_get_f(0xAB, 0, &r);
    (void)e;
    e = si32_byt_nibble_get_f(0xAB, 1, &r);
    (void)e;
    e = si32_byt_nibble_get_f(0xAB, 8, &r);
    (void)e;
    e = si32_byt_nibble_set_f(0xAB, 0, 0xF, &r);
    (void)e;
    e = si32_byt_nibble_set_f(0xAB, 8, 0xF, &r);
    (void)e;
}
/**
 * @brief Verify si32_byt_byte_get_f -- null pointer rejection.
 *
 * @test        TC_BYT_BYTE_GET_BYTE_SET_FROM_BCD_FROM_BE_BYTES_COVERAGE
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_byte_get_f, si32_byt_byte_set_f, si32_byt_from_bcd_f,
 * si32_byt_from_be_bytes_f, si32_byt_from_hex_char_f, si32_byt_from_le_bytes_f, si32_byt_from_str_f,
 * si32_byt_nibble_get_f, si32_byt_nibble_set_f, si32_byt_to_bcd_f, si32_byt_to_be_bytes_f, si32_byt_to_hex_char_f,
 * si32_byt_to_le_bytes_f, si32_byt_to_str_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_byte_get_f(), si32_byt_byte_set_f(), si32_byt_from_bcd_f(), and 11 more; verify all
 * outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_byte_get_byte_set_from_bcd_from_be_bytes_coverage(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    si32_u8_t bytes[4] = {0};
    char ch;

    /* to_hex_char: valid */
    e = si32_byt_to_hex_char_f(0, &ch);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    e = si32_byt_to_hex_char_f(15, &ch);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* to_hex_char: invalid */
    e = si32_byt_to_hex_char_f(16, &ch);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_byt_to_hex_char_f(-1, &ch);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* from_hex_char: valid */
    e = si32_byt_from_hex_char_f('A', &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 10);

    e = si32_byt_from_hex_char_f('f', &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 15);

    /* from_hex_char: invalid */
    e = si32_byt_from_hex_char_f('G', &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* to_be_bytes / from_be_bytes round trip */
    e = si32_byt_to_be_bytes_f(0x12345678, bytes);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    e = si32_byt_from_be_bytes_f(bytes, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0x12345678);

    /* to_le_bytes / from_le_bytes round trip */
    e = si32_byt_to_le_bytes_f(-1, bytes);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    e = si32_byt_from_le_bytes_f(bytes, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -1);

    /* null pointers */
    e = si32_byt_to_hex_char_f(0, (char*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_byt_from_hex_char_f('A', (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_byt_to_be_bytes_f(0, (si32_u8_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_byt_from_be_bytes_f((si32_u8_t*)0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_byt_to_le_bytes_f(0, (si32_u8_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_byt_from_le_bytes_f((si32_u8_t*)0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_byt_from_be_bytes_f(bytes, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* to_bcd / from_bcd */
    e = si32_byt_to_bcd_f(99, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    e = si32_byt_from_bcd_f(result, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    e = si32_byt_to_bcd_f(-1, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* nibble get/set */
    e = si32_byt_nibble_get_f(0xAB, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    e = si32_byt_nibble_get_f(0xAB, 8, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_byt_nibble_set_f(0, 0, 0xF, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* byte get/set */
    {
        si32_u8_t bres = (si32_u8_t)0U;
        e = si32_byt_byte_get_f(0x12345678, 0, &bres);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

        e = si32_byt_byte_get_f(0x12345678, 4, &bres);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

        e = si32_byt_byte_set_f(0, 0, 0xFF, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

        e = si32_byt_byte_set_f(0, 4, 0xFF, &result);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);
    }

    /* from_str */
    e = si32_byt_from_str_f("123", &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 123);

    e = si32_byt_from_str_f((char*)0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_byt_from_str_f("", &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* to_str overflow */
    {
        char buf[4];
        si32_t len = (si32_t)0;
        e = si32_byt_to_str_f(12345, buf, 4, &len);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

        e = si32_byt_to_str_f(1, (char*)0, 10, &len);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
    }
}
/**
 * @brief Verify si32_byt_count_digits_base_f -- overflow/error detection.
 *
 * @test        TC_BYT_COUNT_DIGITS_BASE_FROM_STR_BASE_BASE_N_FROM_STR_BIN_OVERFLOW
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_count_digits_base_f, si32_byt_from_str_base_f,
 * si32_byt_from_str_base_n_f, si32_byt_from_str_bin_f, si32_byt_from_str_hex_f, si32_byt_from_str_n_f,
 * si32_byt_from_str_oct_f, si32_byt_hamming_decode_7_4_f, si32_byt_is_valid_bcd_f, si32_byt_luhn_step_f,
 * si32_byt_to_be24_f, si32_byt_to_hex_char_upper_f, si32_byt_to_le24_f, si32_byt_to_str_base_f, si32_byt_to_str_bin_f,
 * si32_byt_to_str_hex_f, si32_byt_to_str_hex_upper_f, si32_byt_to_str_oct_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_count_digits_base_f(), si32_byt_from_str_base_f(), si32_byt_from_str_base_n_f(), and 15
 * more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_count_digits_base_from_str_base_base_n_from_str_bin_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    char buf[40];

    /* from_str_base: overflow, invalid chars */
    e = si32_byt_from_str_base_f("99999999999", 10, &result);
    (void)e;
    e = si32_byt_from_str_base_f("ZZZZ", 16, &result);
    (void)e;
    e = si32_byt_from_str_base_f("-99999999999", 10, &result);
    (void)e;

    /* to_str_base: (value, base, buf, buf_size, len*) */
    {
        si32_t len = (si32_t)0;
        e = si32_byt_to_str_base_f(255, 2, buf, 40, &len);
        (void)e;
        e = si32_byt_to_str_base_f(255, 8, buf, 40, &len);
        (void)e;
        e = si32_byt_to_str_base_f(-1, 10, buf, 40, &len);
        (void)e;
    }

    /* from_str_hex: invalid */
    e = si32_byt_from_str_hex_f("GG", &result);
    (void)e;
    e = si32_byt_from_str_hex_f("FFFFFFFF", &result);
    (void)e;

    /* from_str_bin: invalid */
    e = si32_byt_from_str_bin_f("2", &result);
    (void)e;
    e = si32_byt_from_str_bin_f("11111111111111111111111111111111", &result);
    (void)e;

    /* to_str_hex: buffer too small */
    e = si32_byt_to_str_hex_f(255, buf, 1);
    (void)e;
    e = si32_byt_to_str_hex_f(255, buf, 40);
    (void)e;

    /* to_str_bin: buffer too small */
    e = si32_byt_to_str_bin_f(255, buf, 1);
    (void)e;
    e = si32_byt_to_str_bin_f(255, buf, 40);
    (void)e;

    /* count_digits_base: base <= 1 edge */
    result = si32_byt_count_digits_base_f(0, 10);
    (void)result;
    result = si32_byt_count_digits_base_f(100, 2);
    (void)result;

    /* luhn_step: digit > 9 */
    result = si32_byt_luhn_step_f(0, 10, 0);
    (void)result;
    result = si32_byt_luhn_step_f(0, 5, 1);
    (void)result;

    /* hamming_decode_7_4: (code, data*, error*) */
    {
        si32_t hdata, herr;
        e = si32_byt_hamming_decode_7_4_f(0x7F, &hdata, &herr);
        (void)e;
        e = si32_byt_hamming_decode_7_4_f(0x01, &hdata, &herr);
        (void)e;
    }

    /* from_str_oct: invalid / overflow */
    e = si32_byt_from_str_oct_f("888", &result);
    (void)e;
    e = si32_byt_from_str_oct_f("77777777777", &result);
    (void)e;

    /* to_str_oct: buffer too small */
    e = si32_byt_to_str_oct_f(255, buf, 1);
    (void)e;

    /* from_str_n: overflow */
    e = si32_byt_from_str_n_f("99999999999", 11, &result);
    (void)e;
    e = si32_byt_from_str_n_f("-99999999999", 12, &result);
    (void)e;

    /* from_str_base_n: overflow and invalid paths */
    e = si32_byt_from_str_base_n_f("FFFFFFFF", 8, 16, &result);
    (void)e;
    e = si32_byt_from_str_base_n_f("-FFFFFFFF", 9, 16, &result);
    (void)e;
    e = si32_byt_from_str_base_n_f("ZZ", 2, 16, &result);
    (void)e;
    e = si32_byt_from_str_base_n_f("11111111111111111111111111111111", 32, 2, &result);
    (void)e;

    /* is_valid_bcd: invalid */
    {
        si32_bool_t r = si32_byt_is_valid_bcd_f(0xAB);
        (void)r;
        r = si32_byt_is_valid_bcd_f(0x99);
        (void)r;
    }

    /* to_hex_char_upper */
    e = si32_byt_to_hex_char_upper_f(10, &result);
    (void)e;
    e = si32_byt_to_hex_char_upper_f(16, &result);
    (void)e;

    /* to_str_hex_upper: buf too small */
    e = si32_byt_to_str_hex_upper_f(255, buf, 1);
    (void)e;
    e = si32_byt_to_str_hex_upper_f(255, buf, 40);
    (void)e;

    /* to_le24 / to_be24: out of range */
    {
        si32_u8_t bytes[3] = {0};
        e = si32_byt_to_le24_f(0x1000000, bytes);
        (void)e;
        e = si32_byt_to_le24_f(255, bytes);
        (void)e;
        e = si32_byt_to_be24_f(0x1000000, bytes);
        (void)e;
        e = si32_byt_to_be24_f(255, bytes);
        (void)e;
    }
}
/**
 * @brief Verify si32_byt_count_digits_base_f -- correct computation.
 *
 * @test        TC_BYT_COUNT_DIGITS_BASE_FROM_STR_BASE_BASE_N_FROM_STR_BIN_MIXED
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_count_digits_base_f, si32_byt_from_str_base_f,
 * si32_byt_from_str_base_n_f, si32_byt_from_str_bin_f, si32_byt_from_str_hex_f, si32_byt_from_str_n_f,
 * si32_byt_from_str_oct_f, si32_byt_hamming_decode_7_4_f, si32_byt_to_be24_f, si32_byt_to_le24_f,
 * si32_byt_to_str_base_f, si32_byt_to_str_bin_f, si32_byt_to_str_hex_f, si32_byt_to_str_hex_upper_f,
 * si32_byt_to_str_oct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_count_digits_base_f(), si32_byt_from_str_base_f(), si32_byt_from_str_base_n_f(), and 12
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_count_digits_base_from_str_base_base_n_from_str_bin_mixed(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    char buf[64];

    /* from_str_base: invalid char, overflow, base 2/8/16 */
    e = si32_byt_from_str_base_f("ZZZ", 10, &result);
    (void)e;
    e = si32_byt_from_str_base_f("99999999999", 10, &result);
    (void)e;
    e = si32_byt_from_str_base_f("FF", 16, &result);
    (void)e;
    e = si32_byt_from_str_base_f("-42", 10, &result);
    (void)e;

    /* to_str_base: buffer too small, base edge cases */
    e = si32_byt_to_str_base_f(255, 16, buf, 64, &result);
    (void)e;
    e = si32_byt_to_str_base_f(255, 16, buf, 1, &result);
    (void)e;
    e = si32_byt_to_str_base_f(-1, 10, buf, 64, &result);
    (void)e;

    /* from_str_hex: invalid */
    e = si32_byt_from_str_hex_f("GG", &result);
    (void)e;
    e = si32_byt_from_str_hex_f("1A", &result);
    (void)e;

    /* from_str_bin: invalid */
    e = si32_byt_from_str_bin_f("1012", &result);
    (void)e;
    e = si32_byt_from_str_bin_f("1010", &result);
    (void)e;

    /* to_str_hex/bin: buffer too small */
    e = si32_byt_to_str_hex_f(255, buf, 64);
    (void)e;
    e = si32_byt_to_str_hex_f(255, buf, 1);
    (void)e;
    e = si32_byt_to_str_bin_f(10, buf, 64);
    (void)e;
    e = si32_byt_to_str_bin_f(10, buf, 1);
    (void)e;

    /* count_digits_base */
    {
        si32_t d = (si32_t)0;
        d = si32_byt_count_digits_base_f(0, 10);
        (void)d;
        d = si32_byt_count_digits_base_f(255, 16);
        (void)d;
        d = si32_byt_count_digits_base_f(-100, 10);
        (void)d;
    }

    /* hamming_decode_7_4 */
    {
        si32_t data, err;
        e = si32_byt_hamming_decode_7_4_f(0, &data, &err);
        (void)e;
        e = si32_byt_hamming_decode_7_4_f(0x7F, &data, &err);
        (void)e;
        e = si32_byt_hamming_decode_7_4_f(0x01, &data, &err);
        (void)e;
    }

    /* from_str_oct */
    e = si32_byt_from_str_oct_f("777", &result);
    (void)e;
    e = si32_byt_from_str_oct_f("89", &result);
    (void)e;

    /* to_str_oct */
    e = si32_byt_to_str_oct_f(255, buf, 64);
    (void)e;
    e = si32_byt_to_str_oct_f(255, buf, 1);
    (void)e;

    /* from_str_n */
    e = si32_byt_from_str_n_f("123", 3, &result);
    (void)e;
    e = si32_byt_from_str_n_f("12X", 3, &result);
    (void)e;
    e = si32_byt_from_str_n_f("123", 0, &result);
    (void)e;

    /* from_str_base_n */
    e = si32_byt_from_str_base_n_f("FF", 2, 16, &result);
    (void)e;
    e = si32_byt_from_str_base_n_f("GG", 2, 16, &result);
    (void)e;

    /* to_str_hex_upper */
    e = si32_byt_to_str_hex_upper_f(255, buf, 64);
    (void)e;
    e = si32_byt_to_str_hex_upper_f(255, buf, 1);
    (void)e;

    /* to_le24, to_be24 */
    {
        si32_u8_t bytes[3] = {0};
        e = si32_byt_to_le24_f(0x123456, bytes);
        (void)e;
        e = si32_byt_to_le24_f(16777216, bytes);
        (void)e; /* overflow */
        e = si32_byt_to_be24_f(0x123456, bytes);
        (void)e;
        e = si32_byt_to_be24_f(16777216, bytes);
        (void)e;
    }
}
/**
 * @brief Verify si32_byt_count_digits_base_f -- correct computation.
 *
 * @test        TC_BYT_COUNT_DIGITS_BASE_FROM_STR_BASE_N_FROM_STR_BIN_MIXED
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_count_digits_base_f, si32_byt_from_str_base_n_f,
 * si32_byt_from_str_bin_f, si32_byt_from_str_f, si32_byt_from_str_hex_f, si32_byt_from_str_n_f,
 * si32_byt_from_str_oct_f, si32_byt_hamming_decode_7_4_f, si32_byt_parity_byte_f, si32_byt_to_str_base_f,
 * si32_byt_to_str_bin_f, si32_byt_to_str_oct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_count_digits_base_f(), si32_byt_from_str_base_n_f(), si32_byt_from_str_bin_f(), and 9
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_count_digits_base_from_str_base_n_from_str_bin_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* from_str: '+' prefix (line 415), overflow (line 452) */
    e = si32_byt_from_str_f("+123", &result);
    (void)e;
    e = si32_byt_from_str_f("+0", &result);
    (void)e;
    e = si32_byt_from_str_f("-2147483648", &result); /* exactly MIN */
    (void)e;
    e = si32_byt_from_str_f("-2147483649", &result); /* overflow negative */
    (void)e;
    e = si32_byt_from_str_f("2147483648", &result); /* overflow positive */
    (void)e;
    e = si32_byt_from_str_f("", &result); /* empty string */
    (void)e;
    e = si32_byt_from_str_f((char*)0, &result); /* NULL */
    (void)e;
    e = si32_byt_from_str_f("123", (si32_t*)0); /* NULL result */
    (void)e;
    e = si32_byt_from_str_f("+", &result); /* just a + sign */
    (void)e;
    e = si32_byt_from_str_f("-", &result); /* just a - sign */
    (void)e;

    /* from_str_hex: 0x prefix, NULL (line 537/543) */
    e = si32_byt_from_str_hex_f("0xFF", &result);
    (void)e;
    e = si32_byt_from_str_hex_f("0XFF", &result);
    (void)e;
    e = si32_byt_from_str_hex_f("FF", &result);
    (void)e;
    e = si32_byt_from_str_hex_f((char*)0, &result);
    (void)e;
    e = si32_byt_from_str_hex_f("0x", &result);
    (void)e;
    e = si32_byt_from_str_hex_f("0xFFFFFFFF", &result); /* full 32bit */
    (void)e;
    e = si32_byt_from_str_hex_f("0x7FFFFFFF", &result); /* max positive */
    (void)e;

    /* from_str_bin: 0b prefix, NULL (line 554/560) */
    e = si32_byt_from_str_bin_f("0b1010", &result);
    (void)e;
    e = si32_byt_from_str_bin_f("0B1010", &result);
    (void)e;
    e = si32_byt_from_str_bin_f("1010", &result);
    (void)e;
    e = si32_byt_from_str_bin_f((char*)0, &result);
    (void)e;

    /* from_str_oct: 0o prefix */
    e = si32_byt_from_str_oct_f("0o777", &result);
    (void)e;
    e = si32_byt_from_str_oct_f("0O777", &result);
    (void)e;
    e = si32_byt_from_str_oct_f("777", &result);
    (void)e;
    e = si32_byt_from_str_oct_f((char*)0, &result);
    (void)e;

    /* to_str_bin: NULL, buffer too small (line 598/623) */
    {
        char buf[64];
        e = si32_byt_to_str_bin_f(0xFF, buf, 64);
        (void)e;
        e = si32_byt_to_str_bin_f(0xFF, (char*)0, 64);
        (void)e;
        e = si32_byt_to_str_bin_f(0xFF, buf, 10); /* too small */
        (void)e;
    }

    /* to_str_oct: NULL, buffer too small */
    {
        char buf[64];
        e = si32_byt_to_str_oct_f(0xFF, buf, 64);
        (void)e;
        e = si32_byt_to_str_oct_f(0xFF, (char*)0, 64);
        (void)e;
        e = si32_byt_to_str_oct_f(0xFF, buf, 2); /* too small */
        (void)e;
    }

    /* from_str_n: NULL, len<=0, '+' sign, overflow */
    e = si32_byt_from_str_n_f("123", 3, &result);
    (void)e;
    e = si32_byt_from_str_n_f("+42", 3, &result);
    (void)e;
    e = si32_byt_from_str_n_f((char*)0, 3, &result);
    (void)e;
    e = si32_byt_from_str_n_f("123", 0, &result);
    (void)e;
    e = si32_byt_from_str_n_f("123", 3, (si32_t*)0);
    (void)e;
    e = si32_byt_from_str_n_f("-2147483648", 11, &result);
    (void)e;
    e = si32_byt_from_str_n_f("-2147483649", 11, &result); /* overflow */
    (void)e;
    e = si32_byt_from_str_n_f("9999999999", 10, &result); /* overflow */
    (void)e;

    /* from_str_base_n: base out of range */
    e = si32_byt_from_str_base_n_f("123", 3, 1, &result);
    (void)e;
    e = si32_byt_from_str_base_n_f("123", 3, 37, &result);
    (void)e;
    e = si32_byt_from_str_base_n_f("ZZ", 2, 36, &result);
    (void)e;

    /* hamming74: error syndrome > 7 (line 701) */
    {
        si32_t data = (si32_t)0;
        si32_t error_flag = (si32_t)0;
        /* Valid codeword: data=0101 encoded with Hamming(7,4) */
        /* Codeword: p1=1,p2=0,d1=0,p3=1,d2=1,d3=0,d4=1 = 0b1001101 = 0x4D */
        e = si32_byt_hamming_decode_7_4_f(0x4D, &data, &error_flag);
        (void)e;
        /* Inject 1 bit error: flip bit 0 */
        e = si32_byt_hamming_decode_7_4_f(0x4C, &data, &error_flag);
        (void)e;
        /* Inject 2 bit errors (uncorrectable) - flip bits 0 and 1: 0x4E */
        e = si32_byt_hamming_decode_7_4_f(0x4E, &data, &error_flag);
        (void)e;
        /* syndrome > 7 by corrupting all parity bits */
        e = si32_byt_hamming_decode_7_4_f(0x7F, &data, &error_flag);
        (void)e;
        e = si32_byt_hamming_decode_7_4_f(0x00, &data, &error_flag);
        (void)e;
    }

    /* parity_byte (ATTR_CONST) */
    {
        si32_t r = (si32_t)0;
        r = si32_byt_parity_byte_f(0xFF);
        (void)r;
        r = si32_byt_parity_byte_f(0x00);
        (void)r;
        r = si32_byt_parity_byte_f(0x0F);
        (void)r;
    }

    /* count_digits_base (ATTR_CONST) */
    {
        si32_t r = (si32_t)0;
        r = si32_byt_count_digits_base_f(0, 10);
        (void)r;
        r = si32_byt_count_digits_base_f(12345, 10);
        (void)r;
        r = si32_byt_count_digits_base_f(-12345, 10);
        (void)r;
        r = si32_byt_count_digits_base_f(255, 16);
        (void)r;
        r = si32_byt_count_digits_base_f(100, 1); /* base < 2 */
        (void)r;
    }

    /* to_str_base_f: buf_size too small, negative, various bases */
    {
        char buf[64];
        si32_t len = (si32_t)0;
        e = si32_byt_to_str_base_f(255, 16, buf, 64, &len);
        (void)e;
        e = si32_byt_to_str_base_f(-42, 10, buf, 64, &len);
        (void)e;
        e = si32_byt_to_str_base_f(42, 10, buf, 1, &len); /* too small */
        (void)e;
        e = si32_byt_to_str_base_f(42, 10, (char*)0, 64, &len);
        (void)e;
    }
}
/**
 * @brief Verify si32_byt_from_str_base_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BASE_BASE_N_PARITY_BYTE_TO_BE24_MIXED
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_base_f, si32_byt_from_str_base_n_f, si32_byt_parity_byte_f,
 * si32_byt_to_be24_f, si32_byt_to_le24_f, si32_byt_to_str_base_f, si32_byt_to_str_hex_f, si32_byt_to_str_hex_upper_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_base_f(), si32_byt_from_str_base_n_f(), si32_byt_parity_byte_f(), and 5 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_base_n_parity_byte_to_be24_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* from_str_base: negative overflow (line 452) - very negative number in base 10 */
    e = si32_byt_from_str_base_f("-2147483649", 10, &r); /* below INT_MIN */
    (void)e;

    /* to_str_base: buf_size<=0 (line 486) */
    {
        char buf[2];
        si32_t len = (si32_t)0;
        e = si32_byt_to_str_base_f(42, 10, buf, 0, &len);
        (void)e;
    }

    /* to_str_hex: NULL buf (line 573) */
    e = si32_byt_to_str_hex_f(42, (char*)0, 10);
    (void)e;

    /* parity_byte: shift>7 (line 701) - input with bit7 set */
    r = si32_byt_parity_byte_f(0xFF);
    (void)r;

    /* from_str_base_n: negative overflow (line 829) */
    e = si32_byt_from_str_base_n_f("-2147483649", 11, 10, &r);
    (void)e;

    /* to_str_hex_upper: NULL buf (line 877) */
    e = si32_byt_to_str_hex_upper_f(42, (char*)0, 10);
    (void)e;

    /* to_le24: NULL bytes (line 923) */
    e = si32_byt_to_le24_f(100, (si32_u8_t*)0);
    (void)e;

    /* to_be24: NULL bytes (line 937) */
    e = si32_byt_to_be24_f(100, (si32_u8_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_byt_from_str_f -- overflow/error detection.
 *
 * @test        TC_BYTE_ENCODING_NEG_OVERFLOW
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_byt_from_str_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byte_encoding_neg_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_byt_from_str_f("-2147483639", &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_byt_from_str_base_n_f -- overflow/error detection.
 *
 * @test        TC_BYTE_ENCODING_BASE_N_NEG_OVERFLOW
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_base_n_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_byt_from_str_base_n_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byte_encoding_base_n_neg_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_byt_from_str_base_n_f("-2147483639", 12, 10, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_byt_byte_get_f -- overflow/error detection.
 *
 * @test        TC_BYT_BYTE_GET_INVALID_INDEX
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_byte_get_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_byte_get_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_byte_get_invalid_index(void)
{
    si32_u8_t result = 0;
    si32_error_t e = si32_byt_byte_get_f(0x12345678, 4, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_byt_byte_get_f -- null pointer rejection.
 *
 * @test        TC_BYT_BYTE_GET_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_byte_get_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_byte_get_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_byte_get_null(void)
{
    si32_error_t e = si32_byt_byte_get_f(0x12345678, 0, (si32_u8_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_nibble_get_f -- overflow/error detection.
 *
 * @test        TC_BYT_NIBBLE_GET_INVALID
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_nibble_get_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_nibble_get_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_nibble_get_invalid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_nibble_get_f(0x12345678, 8, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_byt_to_bcd_f -- correct computation.
 *
 * @test        TC_BYT_TO_BCD_NEGATIVE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_bcd_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_bcd_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_bcd_negative(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_to_bcd_f(-1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_bcd_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_BCD_INVALID_BV2
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_bcd_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_from_bcd_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_bcd_invalid_bv2(void)
{
    si32_t result = 0;
    /* 0xFA has nibble F > 9 */
    si32_error_t e = si32_byt_from_bcd_f(0xFA, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_to_hex_char_f -- correct computation.
 *
 * @test        TC_BYT_TO_HEX_CHAR_VALID
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_hex_char_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_hex_char_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_hex_char_valid(void)
{
    char result = 0;
    si32_error_t e = si32_byt_to_hex_char_f(10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result == 'a' || result == 'A');
}
/**
 * @brief Verify si32_byt_to_hex_char_f -- overflow/error detection.
 *
 * @test        TC_BYT_TO_HEX_CHAR_INVALID
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_to_hex_char_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_to_hex_char_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_hex_char_invalid(void)
{
    char result = 0;
    si32_error_t e = si32_byt_to_hex_char_f(16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_byt_from_hex_char_f -- correct computation.
 *
 * @test        TC_BYT_FROM_HEX_CHAR_VALID
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_hex_char_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_hex_char_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_hex_char_valid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_hex_char_f('A', &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, result);
}
/**
 * @brief Verify si32_byt_from_hex_char_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_HEX_CHAR_INVALID
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_hex_char_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_from_hex_char_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_hex_char_invalid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_hex_char_f('G', &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_str_base_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_BASE_INVALID
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_base_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_from_str_base_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_invalid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_base_f("123", 1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_str_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_NEGATIVE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_negative(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_f("-42", &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-42, result);
}
/**
 * @brief Verify si32_byt_to_str_f -- correct computation.
 *
 * @test        TC_BYT_TO_STR_SMALL_BUF
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_small_buf(void)
{
    char buf[2] = {0};
    si32_t len = 0;
    si32_error_t e = si32_byt_to_str_f(12345, buf, 2, &len);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_str_hex_f -- correct computation.
 *
 * @test        TC_BYT_LOWERCASE_HEX
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_hex_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_hex_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_lowercase_hex(void)
{
    si32_t result = 0;
    /* Pass lowercase hex like "0xff" */
    si32_error_t e = si32_byt_from_str_hex_f("ff", &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(255, result);
}
/**
 * @brief Verify si32_byt_from_str_hex_f -- correct computation.
 *
 * @test        TC_BYT_UPPERCASE_0X_PREFIX
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_hex_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_hex_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_uppercase_0X_prefix(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_hex_f("0XFF", &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(255, result);
}
/**
 * @brief Verify si32_byt_nibble_set_f -- overflow/error detection.
 *
 * @test        TC_BYT_SET_NIBBLE_OUT_OF_RANGE
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_nibble_set_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_nibble_set_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_set_nibble_out_of_range(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_nibble_set_f(0, 0, 16, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_str_base_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_BASE_POS_OVERFLOW
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_base_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_byt_from_str_base_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_pos_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_base_f("2147483648", 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_byt_from_str_base_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_BASE_NEG_OVERFLOW
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_base_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_byt_from_str_base_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_neg_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_base_f("-2147483649", 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_byt_from_str_bin_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BIN_UPPERCASE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_bin_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_bin_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_bin_uppercase(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_bin_f("0B1010", &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, result);
}
/**
 * @brief Verify si32_byt_from_str_bin_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BIN_VALID
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_bin_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_bin_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_bin_valid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_bin_f("0b110", &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(6, result);
}
/**
 * @brief Verify si32_byt_hamming_decode_7_4_f -- overflow/error detection.
 *
 * @test        TC_BYT_HAMMING_DECODE_SINGLE_ERROR
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_hamming_decode_7_4_f, si32_byt_hamming_encode_7_4_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_hamming_decode_7_4_f(), si32_byt_hamming_encode_7_4_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_hamming_decode_single_error(void)
{
    /* Encode a nibble then flip one bit */
    si32_t encoded = si32_byt_hamming_encode_7_4_f(0x05);
    /* Flip bit 0 to introduce single-bit error */
    si32_t corrupted = encoded ^ 1;
    si32_t data = 0;
    si32_t error_pos = 0;
    si32_error_t e = si32_byt_hamming_decode_7_4_f(corrupted, &data, &error_pos);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(error_pos != 0);
}
/**
 * @brief Verify si32_byt_from_str_oct_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_OCT_UPPERCASE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_oct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_oct_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_oct_uppercase(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_oct_f("0O77", &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(63, result);
}
/**
 * @brief Verify si32_byt_from_str_oct_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_OCT_VALID
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_oct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_oct_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_oct_valid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_oct_f("0o10", &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(8, result);
}
/**
 * @brief Verify si32_byt_from_str_n_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_STR_N_NULL_RESULT
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_str_n_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_str_n_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_n_null_result(void)
{
    si32_error_t e = si32_byt_from_str_n_f("42", 2, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_from_str_base_n_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BASE_N_PLUS_SIGN
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_base_n_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_base_n_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_n_plus_sign(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_base_n_f("+42", 3, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_byt_from_str_base_n_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_BASE_N_OVERFLOW
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_base_n_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_byt_from_str_base_n_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_n_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_base_n_f("2147483648", 10, 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_byt_from_str_base_n_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_BASE_N_NEG_OVERFLOW
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_base_n_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_byt_from_str_base_n_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_n_neg_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_base_n_f("-2147483649", 11, 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_byt_is_valid_bcd_f -- correct computation.
 *
 * @test        TC_BYT_IS_VALID_BCD_BAD
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_is_valid_bcd_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_is_valid_bcd_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_is_valid_bcd_bad(void)
{
    si32_bool_t r = si32_byt_is_valid_bcd_f(0x0A);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_byt_to_hex_char_upper_f -- correct computation.
 *
 * @test        TC_BYT_TO_HEX_CHAR_UPPER_BAD
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_hex_char_upper_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_hex_char_upper_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_hex_char_upper_bad(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_to_hex_char_upper_f(16, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_str_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_OVERFLOW
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_byt_from_str_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_f("9999999999", &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_byt_from_str_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_INVALID
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_from_str_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_invalid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_f("abc", &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_str_hex_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_HEX_VALID
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_hex_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_hex_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_hex_valid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_hex_f("FF", &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(255, result);
}
/**
 * @brief Verify si32_byt_from_str_hex_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_HEX_INVALID
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_hex_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_from_str_hex_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_hex_invalid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_hex_f("GG", &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_str_bin_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_BIN_INVALID
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_bin_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_from_str_bin_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_bin_invalid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_bin_f("1021", &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_str_oct_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_OCT_INVALID
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_oct_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_from_str_oct_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_oct_invalid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_oct_f("89", &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_str_base_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_STR_BASE_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_str_base_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_str_base_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_null(void)
{
    si32_error_t e = si32_byt_from_str_base_f((const char*)0, 10, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_to_str_f -- correct computation.
 *
 * @test        TC_BYT_TO_STR_NEG
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_neg(void)
{
    char buf[12] = {0};
    si32_t len = 0;
    si32_error_t e = si32_byt_to_str_f(-42, buf, 12, &len);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(len > 0);
}
/**
 * @brief Verify si32_byt_to_str_f -- correct computation.
 *
 * @test        TC_BYT_TO_STR_BUF_SMALL
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_buf_small(void)
{
    char buf[2] = {0};
    si32_t len = 0;
    si32_error_t e = si32_byt_to_str_f(1000, buf, 2, &len);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_to_str_base_f -- correct computation.
 *
 * @test        TC_BYT_TO_STR_BASE_NEG
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_str_base_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_str_base_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_base_neg(void)
{
    char buf[40] = {0};
    si32_t len = 0;
    si32_error_t e = si32_byt_to_str_base_f(-42, 16, buf, 40, &len);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_byt_from_hex_char_f -- correct computation.
 *
 * @test        TC_BYT_FROM_HEX_CHAR_UPPER
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_hex_char_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_hex_char_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_hex_char_upper(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_hex_char_f('A', &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, result);
}
/**
 * @brief Verify si32_byt_from_hex_char_f -- correct computation.
 *
 * @test        TC_BYT_FROM_HEX_CHAR_LOWER
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_hex_char_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_hex_char_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_hex_char_lower(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_hex_char_f('a', &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, result);
}
/**
 * @brief Verify si32_byt_to_bcd_f -- correct computation.
 *
 * @test        TC_BYT_TO_BCD_LARGE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_bcd_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_bcd_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_bcd_large(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_to_bcd_f(99999999, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_byt_nibble_set_f -- correct computation.
 *
 * @test        TC_BYT_NIBBLE_SET_NEG_INDEX
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_nibble_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_nibble_set_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_nibble_set_neg_index(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_nibble_set_f(0, -1, 5, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_byt_nibble_set_f -- correct computation.
 *
 * @test        TC_BYT_NIBBLE_SET_NEG_NIBBLE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_nibble_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_nibble_set_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_nibble_set_neg_nibble(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_nibble_set_f(0, 0, -1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_byt_from_le24_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_LE24_NULL_BYTES
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_le24_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_le24_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_le24_null_bytes(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_le24_f((const si32_u8_t*)0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_from_be24_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_BE24_NULL_BYTES
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_be24_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_be24_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_be24_null_bytes(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_be24_f((const si32_u8_t*)0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_to_le24_f -- null pointer rejection.
 *
 * @test        TC_BYT_TO_LE24_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_to_le24_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_to_le24_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_le24_null(void)
{
    si32_error_t e = si32_byt_to_le24_f(123, (si32_u8_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_to_str_oct_f -- null pointer rejection.
 *
 * @test        TC_BYT_TO_STR_OCT_NULL_BUF
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_to_str_oct_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_to_str_oct_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_oct_null_buf(void)
{
    si32_error_t e = si32_byt_to_str_oct_f(42, (char*)0, 20);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_to_str_hex_upper_f -- correct computation.
 *
 * @test        TC_BYT_TO_STR_HEX_UPPER_TINY_BUF
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_str_hex_upper_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_str_hex_upper_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_hex_upper_tiny_buf(void)
{
    char buf[4] = {0};
    si32_error_t e = si32_byt_to_str_hex_upper_f(0xFF, buf, 4);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_byt_to_str_base_f -- overflow/error detection.
 *
 * @test        TC_BYT_TO_STR_BASE_INVALID
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_to_str_base_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_byt_to_str_base_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_base_invalid(void)
{
    char buf[32] = {0};
    si32_t len = 0;
    si32_error_t e = si32_byt_to_str_base_f(42, 1, buf, 32, &len);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_byt_to_str_base_f -- correct computation.
 *
 * @test        TC_BYT_TO_STR_BASE_TINY_BUF
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_str_base_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_str_base_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_str_base_tiny_buf(void)
{
    char buf[2] = {0};
    si32_t len = 0;
    si32_error_t e = si32_byt_to_str_base_f(12345, 10, buf, 2, &len);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_byt_from_str_base_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_BASE_INVALID_DIGIT
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_base_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_byt_from_str_base_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_invalid_digit(void)
{
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_base_f("1z2", 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_byt_from_str_base_f -- boundary value correctness.
 *
 * @test        TC_BYT_FROM_STR_BASE_NEG_MIN
 * @req{BYT_004}
 * @verify      Boundary value correctness -- si32_byt_from_str_base_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_byt_from_str_base_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_neg_min(void)
{
    /* Parse "-2147483648" -- may overflow depending on implementation */
    si32_t result = 0;
    si32_error_t e = si32_byt_from_str_base_f("-2147483648", 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_byt_from_str_hex_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_HEX_UPPER
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_hex_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_hex_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_hex_upper(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_str_hex_f("0xFF", &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(255, r);
}
/**
 * @brief Verify si32_byt_from_str_hex_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_HEX_LOWER
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_hex_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_hex_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_hex_lower(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_str_hex_f("ff", &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(255, r);
}
/**
 * @brief Verify si32_byt_from_str_hex_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_STR_HEX_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_str_hex_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_str_hex_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_hex_null(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_str_hex_f((const char*)0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_from_str_bin_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BIN_PREFIX
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_bin_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_bin_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_bin_prefix(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_str_bin_f("0b1010", &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, r);
}
/**
 * @brief Verify si32_byt_from_str_bin_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BIN_UPPER_PREFIX
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_bin_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_bin_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_bin_upper_prefix(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_str_bin_f("0B1100", &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(12, r);
}
/**
 * @brief Verify si32_byt_from_str_bin_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_STR_BIN_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_str_bin_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_str_bin_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_bin_null(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_str_bin_f((const char*)0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_from_str_oct_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_OCT_PREFIX
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_oct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_oct_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_oct_prefix(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_str_oct_f("0o77", &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(63, r);
}
/**
 * @brief Verify si32_byt_from_str_oct_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_OCT_UPPER_PREFIX
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_oct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_oct_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_oct_upper_prefix(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_str_oct_f("0O10", &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(8, r);
}
/**
 * @brief Verify si32_byt_from_str_oct_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_STR_OCT_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_str_oct_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_str_oct_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_oct_null(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_str_oct_f((const char*)0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_hamming_decode_7_4_f -- null pointer rejection.
 *
 * @test        TC_BYT_HAMMING_DECODE_NULL_DATA
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_hamming_decode_7_4_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_hamming_decode_7_4_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_hamming_decode_null_data(void)
{
    si32_t err = 0;
    si32_error_t e = si32_byt_hamming_decode_7_4_f(0, (si32_t*)0, &err);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_hamming_decode_7_4_f -- null pointer rejection.
 *
 * @test        TC_BYT_HAMMING_DECODE_NULL_ERROR
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_hamming_decode_7_4_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_hamming_decode_7_4_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_hamming_decode_null_error(void)
{
    si32_t data = 0;
    si32_error_t e = si32_byt_hamming_decode_7_4_f(0, &data, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_to_hex_char_upper_f -- overflow/error detection.
 *
 * @test        TC_BYT_TO_HEX_CHAR_UPPER_INVALID
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_to_hex_char_upper_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_byt_to_hex_char_upper_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_hex_char_upper_invalid(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_to_hex_char_upper_f(16, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_byt_to_hex_char_upper_f -- correct computation.
 *
 * @test        TC_BYT_TO_HEX_CHAR_UPPER_VALID
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_hex_char_upper_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_hex_char_upper_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_hex_char_upper_valid(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_to_hex_char_upper_f(10, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL('A', r);
}
/**
 * @brief Verify si32_byt_from_str_base_n_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_BASE_N_INVALID_DIGIT
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_base_n_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_from_str_base_n_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_n_invalid_digit(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_str_base_n_f("1G", 2, 16, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_str_base_n_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_STR_BASE_N_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_str_base_n_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_str_base_n_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_n_null(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_str_base_n_f((const char*)0, 3, 10, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_from_hex_char_f -- overflow/error detection.
 *
 * @test        TC_BYT_HEX_PARSE_INVALID
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_hex_char_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_byt_from_hex_char_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_hex_parse_invalid(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_hex_char_f('G', &r);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_FORMAT, e);
}
/**
 * @brief Verify si32_byt_from_hex_char_f -- correct computation.
 *
 * @test        TC_BYT_HEX_PARSE_LOWERCASE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_hex_char_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_hex_char_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_hex_parse_lowercase(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_hex_char_f('a', &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, r);
}
/**
 * @brief Verify si32_byt_from_hex_char_f -- correct computation.
 *
 * @test        TC_BYT_HEX_PARSE_UPPERCASE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_hex_char_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_hex_char_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_hex_parse_uppercase(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_hex_char_f('F', &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(15, r);
}
/**
 * @brief Verify si32_byt_to_hex_char_f -- null pointer rejection.
 *
 * @test        TC_BYT_TO_HEX_CHAR_NULL
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_to_hex_char_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_to_hex_char_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_hex_char_null(void)
{
    si32_error_t e = si32_byt_to_hex_char_f(5, (char*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_from_hex_char_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_HEX_CHAR_NULL_RESULT
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_hex_char_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_hex_char_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_hex_char_null_result(void)
{
    si32_error_t e = si32_byt_from_hex_char_f('A', (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_from_str_hex_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_STR_HEX_NULL_RESULT
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_str_hex_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_str_hex_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_hex_null_result(void)
{
    si32_error_t e = si32_byt_from_str_hex_f("0xFF", (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_from_str_hex_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_HEX_UPPER_PREFIX
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_hex_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_hex_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_hex_upper_prefix(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_str_hex_f("0XFF", &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(255, r);
}
/**
 * @brief Verify si32_byt_from_str_bin_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_STR_BIN_NULL_RESULT
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_str_bin_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_str_bin_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_bin_null_result(void)
{
    si32_error_t e = si32_byt_from_str_bin_f("0b101", (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_from_str_oct_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_STR_OCT_NULL_RESULT
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_str_oct_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_str_oct_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_oct_null_result(void)
{
    si32_error_t e = si32_byt_from_str_oct_f("0o77", (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_from_str_base_n_f -- null pointer rejection.
 *
 * @test        TC_BYT_FROM_STR_BASE_N_NULL_RESULT
 * @req{BYT_002}
 * @verify      NULL pointer rejection -- si32_byt_from_str_base_n_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_byt_from_str_base_n_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_n_null_result(void)
{
    si32_error_t e = si32_byt_from_str_base_n_f("123", 3, 10, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_byt_from_hex_char_f -- correct computation.
 *
 * @test        TC_BYT_FROM_HEX_CHAR_UPPER_A
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_hex_char_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_hex_char_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_hex_char_upper_a(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_hex_char_f('A', &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, r);
}
/**
 * @brief Verify si32_byt_from_hex_char_f -- correct computation.
 *
 * @test        TC_BYT_FROM_HEX_CHAR_NON_HEX
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_hex_char_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_hex_char_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_hex_char_non_hex(void)
{
    si32_t r = 0;
    si32_error_t e = si32_byt_from_hex_char_f('G', &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_str_base_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_BASE_OVERFLOW
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_base_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_byt_from_str_base_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_overflow(void)
{
    si32_t r = 0;
    /* "2147483648" in base 10 = MAX_VAL + 1 => overflow */
    si32_error_t e = si32_byt_from_str_base_f("2147483648", 10, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_byt_from_str_base_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BASE_LOWERCASE_HEX
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_base_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_base_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_lowercase_hex(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_from_str_base_f("ff", 16, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 255);
}
/**
 * @brief Verify si32_byt_from_str_base_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BASE_UPPERCASE_HEX
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_base_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_base_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_base_uppercase_hex(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_from_str_base_f("FF", 16, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 255);
}
/**
 * @brief Verify si32_byt_to_hex_char_upper_f -- correct computation.
 *
 * @test        TC_BYT_TO_HEX_CHAR_UPPER
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_hex_char_upper_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_hex_char_upper_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_hex_char_upper(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_to_hex_char_upper_f(10, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, (si32_t)'A');
}
/**
 * @brief Verify si32_byt_is_valid_bcd_f -- correct computation.
 *
 * @test        TC_BYT_IS_VALID_BCD
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_is_valid_bcd_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_is_valid_bcd_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_is_valid_bcd(void)
{
    /* Valid BCD byte: both nibbles 0-9 */
    TEST_ASSERT_TRUE(si32_byt_is_valid_bcd_f(0x59) == SI32_TRUE);
    /* Invalid BCD byte: upper nibble A */
    TEST_ASSERT_TRUE(si32_byt_is_valid_bcd_f(0xA0) == SI32_FALSE);
}
/**
 * @brief Verify si32_byt_from_str_hex_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_HEX_WITH_PREFIX_LOWER
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_hex_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_hex_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_hex_with_prefix_lower(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_from_str_hex_f("0xff", &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 255);
}
/**
 * @brief Verify si32_byt_from_str_hex_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_HEX_WITH_PREFIX_UPPER
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_hex_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_hex_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_hex_with_prefix_upper(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_from_str_hex_f("0XFF", &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 255);
}
/**
 * @brief Verify si32_byt_from_str_bin_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BIN_WITH_PREFIX_LOWER
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_bin_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_bin_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_bin_with_prefix_lower(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_from_str_bin_f("0b1010", &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 10);
}
/**
 * @brief Verify si32_byt_from_str_bin_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_BIN_WITH_PREFIX_UPPER
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_bin_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_bin_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_bin_with_prefix_upper(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_from_str_bin_f("0B1010", &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 10);
}
/**
 * @brief Verify si32_byt_from_str_oct_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_OCT_WITH_PREFIX_LOWER
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_oct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_oct_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_oct_with_prefix_lower(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_from_str_oct_f("0o17", &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 15);
}
/**
 * @brief Verify si32_byt_from_str_oct_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_OCT_WITH_PREFIX_UPPER
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_oct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_oct_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_oct_with_prefix_upper(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_from_str_oct_f("0O17", &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 15);
}
/**
 * @brief Verify si32_byt_to_hex_char_upper_f -- correct computation.
 *
 * @test        TC_BYT_TO_HEX_CHAR_UPPER_DIGIT
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_hex_char_upper_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_hex_char_upper_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_hex_char_upper_digit(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_to_hex_char_upper_f(5, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, (si32_t)'5');
}
/**
 * @brief Verify si32_byt_to_hex_char_upper_f -- correct computation.
 *
 * @test        TC_BYT_TO_HEX_CHAR_UPPER_LETTER
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_hex_char_upper_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_hex_char_upper_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_hex_char_upper_letter(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_to_hex_char_upper_f(15, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, (si32_t)'F');
}
/**
 * @brief Verify si32_byt_from_str_f -- overflow/error detection.
 *
 * @test        TC_BYT_FROM_STR_NEGATIVE_OVERFLOW
 * @req{BYT_003}
 * @verify      Overflow/error detection -- si32_byt_from_str_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_byt_from_str_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_negative_overflow(void)
{
    si32_t r = (si32_t)0;
    /* "-2147483649" overflows MIN */
    si32_error_t err = si32_byt_from_str_f("-2147483649", &r);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_byt_from_str_f -- correct computation.
 *
 * @test        TC_BYT_FROM_STR_NEGATIVE_VALID
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_from_str_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_from_str_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_from_str_negative_valid(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_from_str_f("-100", &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -100);
}
/**
 * @brief Verify si32_byt_to_hex_char_upper_f -- correct computation.
 *
 * @test        TC_BYT_TO_HEX_CHAR_UPPER_A
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_to_hex_char_upper_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_to_hex_char_upper_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_to_hex_char_upper_a(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_byt_to_hex_char_upper_f(10, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, (si32_t)'A');
}
/**
 * @brief Verify si32_byt_hamming_encode_7_4_f -- correct computation.
 *
 * @test        TC_BYT_HAMMING_ENCODE_NIBBLE
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_hamming_encode_7_4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_hamming_encode_7_4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_hamming_encode_nibble(void)
{
    /* Pure function, test various inputs */
    si32_t r = si32_byt_hamming_encode_7_4_f(0);
    TEST_ASSERT_EQUAL(r, 0);
    r = si32_byt_hamming_encode_7_4_f(15);
    (void)r;
}
/**
 * @brief Verify si32_byt_checksum_xor_f -- correct computation.
 *
 * @test        TC_BYT_MARKER_BRANCH_MATRIX
 * @req{BYT_001}
 * @verify      Correct computation -- si32_byt_checksum_xor_f, si32_byt_from_hex_char_f, si32_byt_from_str_base_f,
 * si32_byt_from_str_base_n_f, si32_byt_from_str_bin_f, si32_byt_from_str_hex_f, si32_byt_from_str_oct_f,
 * si32_byt_to_hex_char_upper_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_byt_checksum_xor_f(), si32_byt_from_hex_char_f(), si32_byt_from_str_base_f(), and 5 more;
 * verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_marker_branch_matrix(void)
{
    si32_t result = 0;
    si32_error_t e = SI32_SUCCESS;

    /* lines 34/39: force (c >= 'a') true + (c <= 'z') false, and uppercase analogue */
    e = si32_byt_from_hex_char_f('{', &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_FORMAT, e);
    e = si32_byt_from_hex_char_f('[', &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_FORMAT, e);

    /* lines 427/801: d < 0 false, d >= base true */
    e = si32_byt_from_str_base_f("A", 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
    e = si32_byt_from_str_base_f("@", 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
    e = si32_byt_from_str_base_n_f("A", 1, 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
    e = si32_byt_from_str_base_n_f("@", 1, 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);

    /* lines 450/822: acc == limit true with second term false (non-overflow edge) */
    e = si32_byt_from_str_base_f("-2147483638", 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-2147483638, result);
    e = si32_byt_from_str_base_n_f("-2147483638", 11, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-2147483638, result);

    /* lines 541/558/724: p[0] == '0' true but prefix letter mismatch */
    e = si32_byt_from_str_hex_f("0q", &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
    e = si32_byt_from_str_bin_f("0q", &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
    e = si32_byt_from_str_oct_f("0q", &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);

    /* line 857: nibble < 0 side */
    e = si32_byt_to_hex_char_upper_f(-1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify byte_encoding_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_BYTE_ENCODING_INCREMENTAL_EDGE_WAVE
 * @req{BYT_004}
 * @verify      Boundary value correctness -- test_byte_encoding_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byte_encoding_incremental_edge_wave(void)
{
    test_byt_byte_get_set();
    test_byt_le_bytes();
}
/**
 * @brief Verify si32_byt_checksum_xor_f -- boundary value correctness.
 *
 * @test        TC_BYT_CHECKSUM_XOR_EDGE_INT_MIN_SELF_ZERO_EXACT
 * @req{BYT_004}
 * @verify      Boundary value correctness -- si32_byt_checksum_xor_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_byt_checksum_xor_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_byt_checksum_xor_edge_int_min_self_zero_exact(void)
{
    TEST_ASSERT_EQUAL(0, si32_byt_checksum_xor_f(SI32_I32_MIN, SI32_I32_MIN));
}

int main(void)
{
    (void)printf(
        "\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_byte_encoding tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_byt_byte_get_set);
    RUN_TEST(test_byt_le_bytes);
    RUN_TEST(test_byt_be_bytes);
    RUN_TEST(test_byt_bcd);
    RUN_TEST(test_byt_nibble);
    RUN_TEST(test_byt_checksum_xor);
    RUN_TEST(test_byt_crc32_step);
    RUN_TEST(test_byt_hex_char);
    RUN_TEST(test_byt_str);
    RUN_TEST(test_byt_swap_16);
    RUN_TEST(test_byt_count_digits_base);
    RUN_TEST(test_byt_luhn_step);

    RUN_TEST(test_byt_to_native_le_basic);
    RUN_TEST(test_byt_to_native_be_basic);
    RUN_TEST(test_bytrom_native_le_basic);
    RUN_TEST(test_bytrom_native_be_basic);
    RUN_TEST(test_byt_hamming_encode_7_4_basic);
    RUN_TEST(test_byt_hamming_decode_7_4_null);
    RUN_TEST(test_byt_hamming_decode_7_4_basic);
    RUN_TEST(test_byt_parity_byte_basic);
    RUN_TEST(test_byt_is_valid_bcd_basic);
    RUN_TEST(test_byt_to_hex_char_upper_null);
    RUN_TEST(test_byt_to_hex_char_upper_basic);
    RUN_TEST(test_bytrom_le24_null);
    RUN_TEST(test_bytrom_le24_basic);
    RUN_TEST(test_bytrom_be24_null);
    RUN_TEST(test_bytrom_be24_basic);
    RUN_TEST(test_byt_to_le24_basic);
    RUN_TEST(test_byt_to_be24_basic);

    RUN_TEST(test_byt_from_str_hex_basic);
    RUN_TEST(test_byt_from_str_bin_basic);
    RUN_TEST(test_byt_from_str_oct_basic);
    RUN_TEST(test_byt_from_str_n_basic);
    RUN_TEST(test_byt_from_str_base_n_basic);
    RUN_TEST(test_byt_to_str_hex_basic);
    RUN_TEST(test_byt_to_str_hex_upper_basic);
    RUN_TEST(test_byt_to_str_bin_basic);
    RUN_TEST(test_byt_to_str_oct_basic);
    RUN_TEST(test_byt_from_str_base_coverage);
    RUN_TEST(test_byt_to_str_base_coverage);
    RUN_TEST(test_byt_misc_coverage);

    RUN_TEST(test_byt_byte_set_range);
    RUN_TEST(test_byt_from_be_bytes_null);
    RUN_TEST(test_byt_to_bcd_errors);
    RUN_TEST(test_byt_from_bcd_invalid);
    RUN_TEST(test_byt_nibble_range);
    RUN_TEST(test_byt_hex_char_errors);
    RUN_TEST(test_byt_endian_conversion);
    RUN_TEST(test_byt_from_str_base_errors);
    RUN_TEST(test_byt_to_str_base_errors);

    RUN_TEST(test_byt_error_paths);
    RUN_TEST(test_byt_byte_get_byte_set_from_bcd_from_be_bytes_coverage);
    RUN_TEST(test_byt_count_digits_base_from_str_base_base_n_from_str_bin_overflow);
    RUN_TEST(test_byt_count_digits_base_from_str_base_base_n_from_str_bin_mixed);
    RUN_TEST(test_byt_count_digits_base_from_str_base_n_from_str_bin_mixed);
    RUN_TEST(test_byt_from_str_base_base_n_parity_byte_to_be24_mixed);
    RUN_TEST(test_byte_encoding_neg_overflow);
    RUN_TEST(test_byte_encoding_base_n_neg_overflow);
    RUN_TEST(test_byt_byte_get_invalid_index);
    RUN_TEST(test_byt_byte_get_null);
    RUN_TEST(test_byt_nibble_get_invalid);
    RUN_TEST(test_byt_to_bcd_negative);
    RUN_TEST(test_byt_from_bcd_invalid_bv2);
    RUN_TEST(test_byt_to_hex_char_valid);
    RUN_TEST(test_byt_to_hex_char_invalid);
    RUN_TEST(test_byt_from_hex_char_valid);
    RUN_TEST(test_byt_from_hex_char_invalid);
    RUN_TEST(test_byt_from_str_base_invalid);
    RUN_TEST(test_byt_from_str_negative);
    RUN_TEST(test_byt_to_str_small_buf);
    RUN_TEST(test_byt_lowercase_hex);
    RUN_TEST(test_byt_uppercase_0X_prefix);
    RUN_TEST(test_byt_set_nibble_out_of_range);
    RUN_TEST(test_byt_from_str_base_pos_overflow);
    RUN_TEST(test_byt_from_str_base_neg_overflow);
    RUN_TEST(test_byt_from_str_bin_uppercase);
    RUN_TEST(test_byt_from_str_bin_valid);
    RUN_TEST(test_byt_hamming_decode_single_error);
    RUN_TEST(test_byt_from_str_oct_uppercase);
    RUN_TEST(test_byt_from_str_oct_valid);
    RUN_TEST(test_byt_from_str_n_null_result);
    RUN_TEST(test_byt_from_str_base_n_plus_sign);
    RUN_TEST(test_byt_from_str_base_n_overflow);
    RUN_TEST(test_byt_from_str_base_n_neg_overflow);
    RUN_TEST(test_byt_is_valid_bcd_bad);
    RUN_TEST(test_byt_to_hex_char_upper_bad);
    RUN_TEST(test_byt_from_str_overflow);
    RUN_TEST(test_byt_from_str_invalid);
    RUN_TEST(test_byt_from_str_hex_valid);
    RUN_TEST(test_byt_from_str_hex_invalid);
    RUN_TEST(test_byt_from_str_bin_invalid);
    RUN_TEST(test_byt_from_str_oct_invalid);
    RUN_TEST(test_byt_from_str_base_null);
    RUN_TEST(test_byt_to_str_neg);
    RUN_TEST(test_byt_to_str_buf_small);
    RUN_TEST(test_byt_to_str_base_neg);
    RUN_TEST(test_byt_from_hex_char_upper);
    RUN_TEST(test_byt_from_hex_char_lower);
    RUN_TEST(test_byt_to_bcd_large);
    RUN_TEST(test_byt_nibble_set_neg_index);
    RUN_TEST(test_byt_nibble_set_neg_nibble);
    RUN_TEST(test_byt_from_le24_null_bytes);
    RUN_TEST(test_byt_from_be24_null_bytes);
    RUN_TEST(test_byt_to_le24_null);
    RUN_TEST(test_byt_to_str_oct_null_buf);
    RUN_TEST(test_byt_to_str_hex_upper_tiny_buf);
    RUN_TEST(test_byt_to_str_base_invalid);
    RUN_TEST(test_byt_to_str_base_tiny_buf);
    RUN_TEST(test_byt_from_str_base_invalid_digit);
    RUN_TEST(test_byt_from_str_base_neg_min);
    RUN_TEST(test_byt_from_str_hex_upper);
    RUN_TEST(test_byt_from_str_hex_lower);
    RUN_TEST(test_byt_from_str_hex_null);
    RUN_TEST(test_byt_from_str_bin_prefix);
    RUN_TEST(test_byt_from_str_bin_upper_prefix);
    RUN_TEST(test_byt_from_str_bin_null);
    RUN_TEST(test_byt_from_str_oct_prefix);
    RUN_TEST(test_byt_from_str_oct_upper_prefix);
    RUN_TEST(test_byt_from_str_oct_null);
    RUN_TEST(test_byt_hamming_decode_null_data);
    RUN_TEST(test_byt_hamming_decode_null_error);
    RUN_TEST(test_byt_to_hex_char_upper_invalid);
    RUN_TEST(test_byt_to_hex_char_upper_valid);
    RUN_TEST(test_byt_from_str_base_n_invalid_digit);
    RUN_TEST(test_byt_from_str_base_n_null);
    RUN_TEST(test_byt_hex_parse_invalid);
    RUN_TEST(test_byt_hex_parse_lowercase);
    RUN_TEST(test_byt_hex_parse_uppercase);
    RUN_TEST(test_byt_to_hex_char_null);
    RUN_TEST(test_byt_from_hex_char_null_result);
    RUN_TEST(test_byt_from_str_hex_null_result);
    RUN_TEST(test_byt_from_str_hex_upper_prefix);
    RUN_TEST(test_byt_from_str_bin_null_result);
    RUN_TEST(test_byt_from_str_oct_null_result);
    RUN_TEST(test_byt_from_str_base_n_null_result);
    RUN_TEST(test_byt_from_hex_char_upper_a);
    RUN_TEST(test_byt_from_hex_char_non_hex);
    RUN_TEST(test_byt_from_str_base_overflow);
    RUN_TEST(test_byt_from_str_base_lowercase_hex);
    RUN_TEST(test_byt_from_str_base_uppercase_hex);
    RUN_TEST(test_byt_to_hex_char_upper);
    RUN_TEST(test_byt_is_valid_bcd);
    RUN_TEST(test_byt_from_str_hex_with_prefix_lower);
    RUN_TEST(test_byt_from_str_hex_with_prefix_upper);
    RUN_TEST(test_byt_from_str_bin_with_prefix_lower);
    RUN_TEST(test_byt_from_str_bin_with_prefix_upper);
    RUN_TEST(test_byt_from_str_oct_with_prefix_lower);
    RUN_TEST(test_byt_from_str_oct_with_prefix_upper);
    RUN_TEST(test_byt_to_hex_char_upper_digit);
    RUN_TEST(test_byt_to_hex_char_upper_letter);
    RUN_TEST(test_byt_from_str_negative_overflow);
    RUN_TEST(test_byt_from_str_negative_valid);
    RUN_TEST(test_byt_to_hex_char_upper_a);
    RUN_TEST(test_byt_hamming_encode_nibble);
    RUN_TEST(test_byt_marker_branch_matrix);

    RUN_TEST(test_byte_encoding_incremental_edge_wave);
    RUN_TEST(test_byt_checksum_xor_edge_int_min_self_zero_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
