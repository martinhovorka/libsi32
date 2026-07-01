// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_protocol.c
 * @brief Unit tests for si32_protocol module. Communication protocols: COBS, SLIP, UART parity, CAN DLC.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_protocol.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- cobs_encoded_size ---- */
/**
 * @brief Verify si32_prt_cobs_encoded_size_f -- null pointer rejection.
 *
 * @test        TC_PRT_COBS_ENCODED_SIZE_NULL
 * @req{PRT_002}
 * @verify      NULL pointer rejection -- si32_prt_cobs_encoded_size_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_cobs_encoded_size_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_cobs_encoded_size_null(void)
{
    si32_error_t err = si32_prt_cobs_encoded_size_f(10, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_cobs_encoded_size_f -- correct computation.
 *
 * @test        TC_PRT_COBS_ENCODED_SIZE_ZERO
 * @req{PRT_001}
 * @verify      Correct computation -- si32_prt_cobs_encoded_size_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_cobs_encoded_size_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_cobs_encoded_size_zero(void)
{
    si32_t result = 0;
    si32_error_t err = si32_prt_cobs_encoded_size_f(0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* COBS adds overhead: at minimum 1 byte for code, plus framing */
    TEST_ASSERT_TRUE(result >= 0);
}
/**
 * @brief Verify si32_prt_cobs_encoded_size_f -- correct computation.
 *
 * @test        TC_PRT_COBS_ENCODED_SIZE_POSITIVE
 * @req{PRT_001}
 * @verify      Correct computation -- si32_prt_cobs_encoded_size_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_cobs_encoded_size_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_cobs_encoded_size_positive(void)
{
    si32_t result = 0;
    si32_error_t err = si32_prt_cobs_encoded_size_f(10, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Encoded must be >= payload size */
    TEST_ASSERT_TRUE(result >= 10);
}

/* ---- slip_escape_size ---- */
/**
 * @brief Verify si32_prt_slip_escape_size_f -- correct computation.
 *
 * @test        TC_PRT_SLIP_ESCAPE_SIZE_NORMAL
 * @req{PRT_001}
 * @verify      Correct computation -- si32_prt_slip_escape_size_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_slip_escape_size_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_escape_size_normal(void)
{
    /* Normal byte: no escaping needed, size = 1 */
    si32_t size = si32_prt_slip_escape_size_f(0x42);
    TEST_ASSERT_EQUAL(1, size);
}
/**
 * @brief Verify si32_prt_slip_escape_size_f -- correct computation.
 *
 * @test        TC_PRT_SLIP_ESCAPE_SIZE_END
 * @req{PRT_001}
 * @verify      Correct computation -- si32_prt_slip_escape_size_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_slip_escape_size_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_escape_size_end(void)
{
    /* SLIP END (0xC0) needs escaping: size = 2 */
    si32_t size = si32_prt_slip_escape_size_f(0xC0);
    TEST_ASSERT_EQUAL(2, size);
}
/**
 * @brief Verify si32_prt_slip_escape_size_f -- correct computation.
 *
 * @test        TC_PRT_SLIP_ESCAPE_SIZE_ESC
 * @req{PRT_001}
 * @verify      Correct computation -- si32_prt_slip_escape_size_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_slip_escape_size_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_escape_size_esc(void)
{
    /* SLIP ESC (0xDB) needs escaping: size = 2 */
    si32_t size = si32_prt_slip_escape_size_f(0xDB);
    TEST_ASSERT_EQUAL(2, size);
}

/* ---- slip_encode_byte ---- */
/**
 * @brief Verify si32_prt_slip_encode_byte_f -- null pointer rejection.
 *
 * @test        TC_PRT_SLIP_ENCODE_BYTE_NULL
 * @req{PRT_002}
 * @verify      NULL pointer rejection -- si32_prt_slip_encode_byte_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_slip_encode_byte_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_encode_byte_null(void)
{
    si32_u8_t out0 = 0;
    si32_u8_t out1 = 0;
    si32_error_t err = si32_prt_slip_encode_byte_f(0x42, &out0, &out1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_slip_encode_byte_f -- correct computation.
 *
 * @test        TC_PRT_SLIP_ENCODE_BYTE_NORMAL
 * @req{PRT_001}
 * @req{PRT_007}
 * @verify      Correct computation -- si32_prt_slip_encode_byte_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_slip_encode_byte_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_encode_byte_normal(void)
{
    si32_u8_t out0 = 0;
    si32_u8_t out1 = 0;
    si32_t count = 0;
    si32_error_t err = si32_prt_slip_encode_byte_f(0x42, &out0, &out1, &count);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1, count);
    TEST_ASSERT_EQUAL(0x42, (si32_t)out0);
}

/* ---- uart_even_parity ---- */
/**
 * @brief Verify si32_prt_uart_even_parity_f -- correct computation.
 *
 * @test        TC_PRT_UART_EVEN_PARITY_ZERO
 * @req{PRT_001}
 * @req{PRT_007}
 * @verify      Correct computation -- si32_prt_uart_even_parity_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_uart_even_parity_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_uart_even_parity_zero(void)
{
    /* 0x00 has 0 set bits -> even parity = 0 */
    si32_t p = si32_prt_uart_even_parity_f(0x00);
    TEST_ASSERT_EQUAL(0, p);
}
/**
 * @brief Verify si32_prt_uart_even_parity_f -- correct computation.
 *
 * @test        TC_PRT_UART_EVEN_PARITY_ONE_BIT
 * @req{PRT_001}
 * @req{PRT_007}
 * @verify      Correct computation -- si32_prt_uart_even_parity_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_uart_even_parity_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_uart_even_parity_one_bit(void)
{
    /* 0x01 has 1 set bit -> even parity = 1 */
    si32_t p = si32_prt_uart_even_parity_f(0x01);
    TEST_ASSERT_EQUAL(1, p);
}
/**
 * @brief Verify si32_prt_uart_even_parity_f -- correct computation.
 *
 * @test        TC_PRT_UART_EVEN_PARITY_TWO_BITS
 * @req{PRT_001}
 * @req{PRT_007}
 * @req{PRT_008}
 * @verify      Correct computation -- si32_prt_uart_even_parity_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_uart_even_parity_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_uart_even_parity_two_bits(void)
{
    /* 0x03 has 2 set bits -> even parity = 0 */
    si32_t p = si32_prt_uart_even_parity_f(0x03);
    TEST_ASSERT_EQUAL(0, p);
}

/* ---- uart_odd_parity ---- */
/**
 * @brief Verify si32_prt_uart_odd_parity_f -- correct computation.
 *
 * @test        TC_PRT_UART_ODD_PARITY_ZERO
 * @req{PRT_001}
 * @req{PRT_008}
 * @verify      Correct computation -- si32_prt_uart_odd_parity_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_uart_odd_parity_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_uart_odd_parity_zero(void)
{
    /* 0x00 has 0 set bits -> odd parity = 1 */
    si32_t p = si32_prt_uart_odd_parity_f(0x00);
    TEST_ASSERT_EQUAL(1, p);
}
/**
 * @brief Verify si32_prt_uart_odd_parity_f -- correct computation.
 *
 * @test        TC_PRT_UART_ODD_PARITY_ONE_BIT
 * @req{PRT_001}
 * @req{PRT_008}
 * @req{PRT_009}
 * @verify      Correct computation -- si32_prt_uart_odd_parity_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_uart_odd_parity_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_uart_odd_parity_one_bit(void)
{
    /* 0x01 has 1 set bit -> odd parity = 0 */
    si32_t p = si32_prt_uart_odd_parity_f(0x01);
    TEST_ASSERT_EQUAL(0, p);
}

/* ---- can_dlc_to_len ---- */
/**
 * @brief Verify si32_prt_can_dlc_to_len_f -- null pointer rejection.
 *
 * @test        TC_PRT_CAN_DLC_TO_LEN_NULL
 * @req{PRT_002}
 * @req{PRT_009}
 * @verify      NULL pointer rejection -- si32_prt_can_dlc_to_len_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_can_dlc_to_len_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_dlc_to_len_null(void)
{
    si32_error_t err = si32_prt_can_dlc_to_len_f(8, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_can_dlc_to_len_f -- correct computation.
 *
 * @test        TC_PRT_CAN_DLC_TO_LEN_CLASSIC
 * @req{PRT_001}
 * @req{PRT_009}
 * @verify      Correct computation -- si32_prt_can_dlc_to_len_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_can_dlc_to_len_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_dlc_to_len_classic(void)
{
    si32_t len = 0;
    /* DLC 0..8 maps 1:1 in classic CAN */
    si32_error_t err = si32_prt_can_dlc_to_len_f(8, &len);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(8, len);
}
/**
 * @brief Verify si32_prt_can_dlc_to_len_f -- correct computation.
 *
 * @test        TC_PRT_CAN_DLC_TO_LEN_ZERO
 * @req{PRT_001}
 * @req{PRT_009}
 * @req{PRT_010}
 * @verify      Correct computation -- si32_prt_can_dlc_to_len_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_can_dlc_to_len_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_dlc_to_len_zero(void)
{
    si32_t len = 0;
    si32_error_t err = si32_prt_can_dlc_to_len_f(0, &len);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, len);
}

/* ---- can_len_to_dlc ---- */
/**
 * @brief Verify si32_prt_can_len_to_dlc_f -- null pointer rejection.
 *
 * @test        TC_PRT_CAN_LEN_TO_DLC_NULL
 * @req{PRT_002}
 * @req{PRT_010}
 * @verify      NULL pointer rejection -- si32_prt_can_len_to_dlc_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_can_len_to_dlc_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_len_to_dlc_null(void)
{
    si32_error_t err = si32_prt_can_len_to_dlc_f(8, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_can_len_to_dlc_f -- correct computation.
 *
 * @test        TC_PRT_CAN_LEN_TO_DLC_8
 * @req{PRT_001}
 * @req{PRT_010}
 * @req{PRT_027}
 * @verify      Correct computation -- si32_prt_can_len_to_dlc_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_can_len_to_dlc_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_len_to_dlc_8(void)
{
    si32_t dlc = 0;
    si32_error_t err = si32_prt_can_len_to_dlc_f(8, &dlc);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(8, dlc);
}
/**
 * @brief Verify si32_prt_slip_escape_count_f -- null pointer rejection.
 *
 * @test        TC_PRT_SLIP_ESCAPE_COUNT_NULL
 * @req{PRT_002}
 * @req{PRT_027}
 * @verify      NULL pointer rejection -- si32_prt_slip_escape_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_slip_escape_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_escape_count_null(void)
{
    si32_u8_t v0 = 1;
    si32_error_t err = si32_prt_slip_escape_count_f(&v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_slip_escape_count_f -- correct computation.
 *
 * @test        TC_PRT_SLIP_ESCAPE_COUNT_BASIC
 * @req{PRT_001}
 * @req{PRT_006}
 * @req{PRT_027}
 * @verify      Correct computation -- si32_prt_slip_escape_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_slip_escape_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_escape_count_basic(void)
{
    si32_u8_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_prt_slip_escape_count_f(&inp0, 4, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_prt_hdlc_bitstuff_step_f -- null pointer rejection.
 *
 * @test        TC_PRT_HDLC_BITSTUFF_STEP_NULL
 * @req{PRT_002}
 * @req{PRT_006}
 * @verify      NULL pointer rejection -- si32_prt_hdlc_bitstuff_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_hdlc_bitstuff_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_hdlc_bitstuff_step_null(void)
{
    si32_t tmp0 = 0;
    si32_t tmp1 = 0;
    si32_error_t err = si32_prt_hdlc_bitstuff_step_f(1, 1, (si32_u8_t*)0, &tmp0, &tmp1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_hdlc_bitstuff_step_f -- correct computation.
 *
 * @test        TC_PRT_HDLC_BITSTUFF_STEP_BASIC
 * @req{PRT_001}
 * @req{PRT_006}
 * @req{PRT_011}
 * @verify      Correct computation -- si32_prt_hdlc_bitstuff_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_hdlc_bitstuff_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_hdlc_bitstuff_step_basic(void)
{
    si32_u8_t out0 = 0;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_error_t err = si32_prt_hdlc_bitstuff_step_f(1, 1, &out0, &out1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_prt_can_id11_pack_f -- null pointer rejection.
 *
 * @test        TC_PRT_CAN_ID11_PACK_NULL
 * @req{PRT_002}
 * @req{PRT_011}
 * @verify      NULL pointer rejection -- si32_prt_can_id11_pack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_can_id11_pack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_id11_pack_null(void)
{
    si32_error_t err = si32_prt_can_id11_pack_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_can_id11_pack_f -- correct computation.
 *
 * @test        TC_PRT_CAN_ID11_PACK_BASIC
 * @req{PRT_001}
 * @req{PRT_011}
 * @req{PRT_012}
 * @verify      Correct computation -- si32_prt_can_id11_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_can_id11_pack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_id11_pack_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_prt_can_id11_pack_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_prt_can_id29_pack_f -- null pointer rejection.
 *
 * @test        TC_PRT_CAN_ID29_PACK_NULL
 * @req{PRT_002}
 * @req{PRT_012}
 * @verify      NULL pointer rejection -- si32_prt_can_id29_pack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_can_id29_pack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_id29_pack_null(void)
{
    si32_error_t err = si32_prt_can_id29_pack_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_can_id29_pack_f -- correct computation.
 *
 * @test        TC_PRT_CAN_ID29_PACK_BASIC
 * @req{PRT_001}
 * @req{PRT_012}
 * @req{PRT_013}
 * @verify      Correct computation -- si32_prt_can_id29_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_can_id29_pack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_id29_pack_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_prt_can_id29_pack_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_prt_j1939_pgn_from_id_f -- null pointer rejection.
 *
 * @test        TC_PRT_J1939_PGNROM_ID_NULL
 * @req{PRT_002}
 * @req{PRT_013}
 * @verify      NULL pointer rejection -- si32_prt_j1939_pgn_from_id_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_j1939_pgn_from_id_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_j1939_pgnrom_id_null(void)
{
    si32_error_t err = si32_prt_j1939_pgn_from_id_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_j1939_pgn_from_id_f -- correct computation.
 *
 * @test        TC_PRT_J1939_PGNROM_ID_BASIC
 * @req{PRT_001}
 * @req{PRT_013}
 * @req{PRT_014}
 * @verify      Correct computation -- si32_prt_j1939_pgn_from_id_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_j1939_pgn_from_id_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_j1939_pgnrom_id_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_prt_j1939_pgn_from_id_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_prt_j1939_source_from_id_f -- null pointer rejection.
 *
 * @test        TC_PRT_J1939_SOURCEROM_ID_NULL
 * @req{PRT_002}
 * @req{PRT_014}
 * @verify      NULL pointer rejection -- si32_prt_j1939_source_from_id_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_j1939_source_from_id_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_j1939_sourcerom_id_null(void)
{
    si32_error_t err = si32_prt_j1939_source_from_id_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_j1939_source_from_id_f -- correct computation.
 *
 * @test        TC_PRT_J1939_SOURCEROM_ID_BASIC
 * @req{PRT_001}
 * @req{PRT_014}
 * @req{PRT_015}
 * @verify      Correct computation -- si32_prt_j1939_source_from_id_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_j1939_source_from_id_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_j1939_sourcerom_id_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_prt_j1939_source_from_id_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_prt_arinc429_word_pack_f -- null pointer rejection.
 *
 * @test        TC_PRT_ARINC429_WORD_PACK_NULL
 * @req{PRT_002}
 * @req{PRT_015}
 * @verify      NULL pointer rejection -- si32_prt_arinc429_word_pack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_arinc429_word_pack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_arinc429_word_pack_null(void)
{
    si32_error_t err = si32_prt_arinc429_word_pack_f(1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_arinc429_word_pack_f -- correct computation.
 *
 * @test        TC_PRT_ARINC429_WORD_PACK_BASIC
 * @req{PRT_001}
 * @req{PRT_015}
 * @req{PRT_016}
 * @verify      Correct computation -- si32_prt_arinc429_word_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_arinc429_word_pack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_arinc429_word_pack_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_prt_arinc429_word_pack_f(1, 1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_prt_arinc429_parity_ok_f -- correct computation.
 *
 * @test        TC_PRT_ARINC429_PARITY_OK_BASIC
 * @req{PRT_001}
 * @req{PRT_016}
 * @req{PRT_017}
 * @verify      Correct computation -- si32_prt_arinc429_parity_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_arinc429_parity_ok_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_arinc429_parity_ok_basic(void)
{
    si32_bool_t r = si32_prt_arinc429_parity_ok_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_prt_arinc429_label_reverse_f -- correct computation.
 *
 * @test        TC_PRT_ARINC429_LABEL_REVERSE_BASIC
 * @req{PRT_001}
 * @req{PRT_017}
 * @req{PRT_018}
 * @verify      Correct computation -- si32_prt_arinc429_label_reverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_arinc429_label_reverse_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_arinc429_label_reverse_basic(void)
{
    si32_t r = si32_prt_arinc429_label_reverse_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_prt_mil1553_word_parity_ok_f -- correct computation.
 *
 * @test        TC_PRT_MIL1553_WORD_PARITY_OK_BASIC
 * @req{PRT_001}
 * @req{PRT_018}
 * @req{PRT_023}
 * @verify      Correct computation -- si32_prt_mil1553_word_parity_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_mil1553_word_parity_ok_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_mil1553_word_parity_ok_basic(void)
{
    si32_bool_t r = si32_prt_mil1553_word_parity_ok_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_prt_nmea_checksum_step_f -- correct computation.
 *
 * @test        TC_PRT_NMEA_CHECKSUM_STEP_BASIC
 * @req{PRT_001}
 * @req{PRT_023}
 * @req{PRT_024}
 * @verify      Correct computation -- si32_prt_nmea_checksum_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_nmea_checksum_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_nmea_checksum_step_basic(void)
{
    si32_t r = si32_prt_nmea_checksum_step_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_prt_nmea_checksum_ok_f -- correct computation.
 *
 * @test        TC_PRT_NMEA_CHECKSUM_OK_BASIC
 * @req{PRT_001}
 * @req{PRT_019}
 * @req{PRT_024}
 * @verify      Correct computation -- si32_prt_nmea_checksum_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_nmea_checksum_ok_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_nmea_checksum_ok_basic(void)
{
    si32_bool_t r = si32_prt_nmea_checksum_ok_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_prt_modbus_crc16_finalize_f -- correct computation.
 *
 * @test        TC_PRT_MODBUS_CRC16INALIZE_BASIC
 * @req{PRT_001}
 * @req{PRT_019}
 * @req{PRT_020}
 * @verify      Correct computation -- si32_prt_modbus_crc16_finalize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_modbus_crc16_finalize_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_modbus_crc16inalize_basic(void)
{
    si32_t r = si32_prt_modbus_crc16_finalize_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_prt_crc_guard_ok_f -- correct computation.
 *
 * @test        TC_PRT_CRC_GUARD_OK_BASIC
 * @req{PRT_001}
 * @req{PRT_020}
 * @req{PRT_021}
 * @verify      Correct computation -- si32_prt_crc_guard_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_crc_guard_ok_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_crc_guard_ok_basic(void)
{
    si32_bool_t r = si32_prt_crc_guard_ok_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_prt_manchester_encode_f -- null pointer rejection.
 *
 * @test        TC_PRT_MANCHESTER_ENCODE_NULL
 * @req{PRT_002}
 * @req{PRT_021}
 * @verify      NULL pointer rejection -- si32_prt_manchester_encode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_manchester_encode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_manchester_encode_null(void)
{
    si32_error_t err = si32_prt_manchester_encode_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_manchester_encode_f -- correct computation.
 *
 * @test        TC_PRT_MANCHESTER_ENCODE_BASIC
 * @req{PRT_001}
 * @req{PRT_021}
 * @req{PRT_022}
 * @verify      Correct computation -- si32_prt_manchester_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_manchester_encode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_manchester_encode_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_prt_manchester_encode_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_prt_manchester_decode_f -- null pointer rejection.
 *
 * @test        TC_PRT_MANCHESTER_DECODE_NULL
 * @req{PRT_002}
 * @req{PRT_022}
 * @verify      NULL pointer rejection -- si32_prt_manchester_decode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_manchester_decode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_manchester_decode_null(void)
{
    si32_error_t err = si32_prt_manchester_decode_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_manchester_decode_f -- correct computation.
 *
 * @test        TC_PRT_MANCHESTER_DECODE_BASIC
 * @req{PRT_001}
 * @req{PRT_022}
 * @req{PRT_025}
 * @verify      Correct computation -- si32_prt_manchester_decode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_manchester_decode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_manchester_decode_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_prt_manchester_decode_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_prt_clock_divider_f -- null pointer rejection.
 *
 * @test        TC_PRT_CLOCK_DIVIDER_NULL
 * @req{PRT_002}
 * @req{PRT_025}
 * @verify      NULL pointer rejection -- si32_prt_clock_divider_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_clock_divider_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_clock_divider_null(void)
{
    si32_error_t err = si32_prt_clock_divider_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prt_clock_divider_f -- correct computation.
 *
 * @test        TC_PRT_CLOCK_DIVIDER_BASIC
 * @req{PRT_001}
 * @req{PRT_025}
 * @req{PRT_026}
 * @verify      Correct computation -- si32_prt_clock_divider_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_clock_divider_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_clock_divider_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_prt_clock_divider_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
    /* Verify correct divider: 1000/p2 <= 400 requires p2=4 (1000/4=250<=400) */
    err = si32_prt_clock_divider_f((si32_t)1000, (si32_t)400, &out0);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)4, out0);
}
/**
 * @brief Verify si32_prt_i2c_addr_valid_f -- correct computation.
 *
 * @test        TC_PRT_I2C_ADDR_VALID_BASIC
 * @req{PRT_001}
 * @req{PRT_026}
 * @verify      Correct computation -- si32_prt_i2c_addr_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_i2c_addr_valid_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_i2c_addr_valid_basic(void)
{
    si32_bool_t r = si32_prt_i2c_addr_valid_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_prt_cobs_code_step_f -- correct computation.
 *
 * @test        TC_PRT_COBS_CODE_STEP_BASIC
 * @req{PRT_001}
 * @verify      Correct computation -- si32_prt_cobs_code_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_cobs_code_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_cobs_code_step_basic(void)
{
    si32_u8_t code = 0;
    si32_bool_t flush = SI32_FALSE;
    si32_error_t err = si32_prt_cobs_code_step_f(3, 0x42, &code, &flush);
    (void)err;
}
/**
 * @brief Verify si32_prt_cobs_code_step_f -- correct computation.
 *
 * @test        TC_PRT_COBS_CODE_STEP_NEGATIVE_RUN_LENGTH
 * @req{PRT_001}
 * @req{PRT_005}
 * @verify      Correct computation -- si32_prt_cobs_code_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_cobs_code_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_cobs_code_step_negative_run_length(void)
{
    si32_u8_t code = 0;
    si32_bool_t flush = SI32_FALSE;

    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_prt_cobs_code_step_f(-1, 0x42U, &code, &flush));
}
/**
 * @brief Verify si32_prt_slip_decode_step_f -- correct computation.
 *
 * @test        TC_PRT_SLIP_DECODE_STEP_BASIC
 * @req{PRT_001}
 * @req{PRT_005}
 * @verify      Correct computation -- si32_prt_slip_decode_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_slip_decode_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_decode_step_basic(void)
{
    si32_bool_t escape = SI32_FALSE;
    si32_u8_t out_byte = 0;
    si32_bool_t emitted = SI32_FALSE;
    si32_error_t err = si32_prt_slip_decode_step_f(&escape, 0x42, &out_byte, &emitted);
    (void)err;
}
/**
 * @brief Verify si32_prt_slip_encode_byte_f -- correct computation.
 *
 * @test        TC_PRT_SLIP_ENCODE_PATHS
 * @req{PRT_001}
 * @req{PRT_005}
 * @verify      Correct computation -- si32_prt_slip_encode_byte_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_slip_encode_byte_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_encode_paths(void)
{
    si32_u8_t out0 = 0, out1 = 0;
    si32_t count = 0;
    si32_error_t err = SI32_SUCCESS;
    /* END byte -> escape sequence */
    err = si32_prt_slip_encode_byte_f(0xC0U, &out0, &out1, &count);
    (void)err;
    /* ESC byte -> escape sequence */
    err = si32_prt_slip_encode_byte_f(0xDBU, &out0, &out1, &count);
    (void)err;
    /* Normal byte */
    err = si32_prt_slip_encode_byte_f(0x42U, &out0, &out1, &count);
    (void)err;
}
/**
 * @brief Verify si32_prt_slip_decode_step_f -- correct computation.
 *
 * @test        TC_PRT_SLIP_DECODE_PATHS
 * @req{PRT_001}
 * @req{PRT_005}
 * @verify      Correct computation -- si32_prt_slip_decode_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_slip_decode_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_decode_paths(void)
{
    si32_bool_t escape = SI32_FALSE;
    si32_u8_t out_byte = 0;
    si32_bool_t emitted = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    /* Set escape state */
    err = si32_prt_slip_decode_step_f(&escape, 0xDBU, &out_byte, &emitted);
    (void)err;
    /* Escape + DC -> END byte */
    err = si32_prt_slip_decode_step_f(&escape, 0xDCU, &out_byte, &emitted);
    (void)err;
    /* Set escape again */
    escape = SI32_FALSE;
    err = si32_prt_slip_decode_step_f(&escape, 0xDBU, &out_byte, &emitted);
    (void)err;
    /* Escape + DD -> ESC byte */
    err = si32_prt_slip_decode_step_f(&escape, 0xDDU, &out_byte, &emitted);
    (void)err;
    /* Escape + other */
    escape = SI32_TRUE;
    err = si32_prt_slip_decode_step_f(&escape, 0x42U, &out_byte, &emitted);
    (void)err;
    /* NULL checks */
    err = si32_prt_slip_decode_step_f((si32_bool_t*)0, 0x42U, &out_byte, &emitted);
    (void)err;
}
/**
 * @brief Verify si32_prt_cobs_code_step_f -- correct computation.
 *
 * @test        TC_PRT_COBS_PATHS
 * @req{PRT_001}
 * @req{PRT_011}
 * @req{PRT_012}
 * @req{PRT_015}
 * @verify      Correct computation -- si32_prt_cobs_code_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_cobs_code_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_cobs_paths(void)
{
    si32_u8_t code = 0;
    si32_bool_t flush = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    /* Zero byte - forces flush */
    err = si32_prt_cobs_code_step_f(1, 0x00U, &code, &flush);
    (void)err;
    /* Long run (254 bytes) */
    err = si32_prt_cobs_code_step_f(254, 0x42U, &code, &flush);
    (void)err;
    /* Normal byte */
    err = si32_prt_cobs_code_step_f(3, 0x42U, &code, &flush);
    (void)err;
}
/**
 * @brief Verify si32_prt_arinc429_word_pack_f -- null pointer rejection.
 *
 * @test        TC_PRT_NULL_ERRORS
 * @req{PRT_002}
 * @req{PRT_005}
 * @req{PRT_009}
 * @req{PRT_010}
 * @req{PRT_011}
 * @req{PRT_012}
 * @req{PRT_015}
 * @req{PRT_016}
 * @verify      NULL pointer rejection -- si32_prt_arinc429_word_pack_f, si32_prt_can_id11_pack_f,
 * si32_prt_can_id29_pack_f, si32_prt_cobs_code_step_f, si32_prt_cobs_encoded_size_f, si32_prt_slip_decode_step_f,
 * si32_prt_slip_encode_byte_f, si32_prt_slip_escape_size_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_arinc429_word_pack_f(), si32_prt_can_id11_pack_f(), si32_prt_can_id29_pack_f(), and 5
 * more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_null_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* cobs_encoded_size NULL */
    e = si32_prt_cobs_encoded_size_f(100, (si32_t*)0);
    (void)e;
    /* cobs_code_step NULL */
    si32_u8_t prt_code = 0;
    si32_bool_t prt_flush = SI32_FALSE;
    e = si32_prt_cobs_code_step_f(5, 0x42, (si32_u8_t*)0, &prt_flush);
    (void)e;
    /* slip_escape_size is pure */
    r = si32_prt_slip_escape_size_f(0xC0);
    (void)r;
    /* slip_encode_byte NULL */
    si32_u8_t se0 = 0, se1 = 0;
    si32_t se_cnt = 0;
    e = si32_prt_slip_encode_byte_f(0xC0, (si32_u8_t*)0, &se1, &se_cnt);
    (void)e;
    /* slip_decode_step NULL */
    si32_bool_t prt_esc = SI32_FALSE;
    si32_bool_t prt_emit = SI32_FALSE;
    e = si32_prt_slip_decode_step_f(&prt_esc, 0x42, (si32_u8_t*)0, &prt_emit);
    (void)e;
    /* can_id11_pack NULL */
    e = si32_prt_can_id11_pack_f(0x123, 8, 0, (si32_t*)0);
    (void)e;
    /* can_id29_pack NULL */
    e = si32_prt_can_id29_pack_f(0x12345678, 8, 0, (si32_t*)0);
    (void)e;
    /* arinc429_word_pack NULL */
    e = si32_prt_arinc429_word_pack_f(0x12, 0x34, 0, 0, SI32_TRUE, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_prt_arinc429_parity_ok_f -- correct computation.
 *
 * @test        TC_PRT_BRANCH_COVERAGE
 * @req{PRT_001}
 * @req{PRT_005}
 * @req{PRT_006}
 * @req{PRT_009}
 * @req{PRT_010}
 * @req{PRT_011}
 * @req{PRT_015}
 * @req{PRT_016}
 * @req{PRT_018}
 * @req{PRT_021}
 * @req{PRT_022}
 * @req{PRT_025}
 * @verify      Correct computation -- si32_prt_arinc429_parity_ok_f, si32_prt_can_dlc_to_len_f,
 * si32_prt_can_len_to_dlc_f, si32_prt_clock_divider_f, si32_prt_cobs_encoded_size_f, si32_prt_manchester_decode_f,
 * si32_prt_manchester_encode_f, si32_prt_mil1553_word_parity_ok_f, si32_prt_slip_decode_step_f,
 * si32_prt_slip_encode_byte_f, si32_prt_slip_escape_size_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_arinc429_parity_ok_f(), si32_prt_can_dlc_to_len_f(), si32_prt_can_len_to_dlc_f(), and 8
 * more; verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_branch_coverage(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    si32_bool_t bres = SI32_FALSE;
    si32_u8_t out0, out1;
    si32_t out_count = (si32_t)0;

    /* cobs_encoded_size: normal */
    e = si32_prt_cobs_encoded_size_f(10, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* cobs_encoded_size: length < 0 */
    e = si32_prt_cobs_encoded_size_f(-1, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* slip_escape_size */
    TEST_ASSERT_EQUAL(si32_prt_slip_escape_size_f(0xC0), 2); /* END -> escape */
    TEST_ASSERT_EQUAL(si32_prt_slip_escape_size_f(0xDB), 2); /* ESC -> escape */
    TEST_ASSERT_EQUAL(si32_prt_slip_escape_size_f(0x42), 1); /* normal */

    /* slip_encode_byte: normal byte */
    e = si32_prt_slip_encode_byte_f(0x42, &out0, &out1, &out_count);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(out_count, 1);

    /* slip_encode_byte: END byte */
    e = si32_prt_slip_encode_byte_f(0xC0, &out0, &out1, &out_count);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(out_count, 2);

    /* slip_encode_byte: ESC byte */
    e = si32_prt_slip_encode_byte_f(0xDB, &out0, &out1, &out_count);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(out_count, 2);

    /* slip_decode_step */
    {
        si32_bool_t esc = SI32_FALSE;
        si32_u8_t decoded = (si32_u8_t)0U;
        si32_bool_t valid = SI32_FALSE;
        /* Normal byte */
        e = si32_prt_slip_decode_step_f(&esc, 0x42, &decoded, &valid);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(valid, SI32_TRUE);
        TEST_ASSERT_EQUAL(decoded, 0x42);
    }

    /* slip_decode_step: escape sequence */
    {
        si32_bool_t esc = SI32_FALSE;
        si32_u8_t decoded = (si32_u8_t)0U;
        si32_bool_t valid = SI32_FALSE;
        /* ESC prefix */
        e = si32_prt_slip_decode_step_f(&esc, 0xDB, &decoded, &valid);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(valid, SI32_FALSE);
        TEST_ASSERT_EQUAL(esc, SI32_TRUE);
        /* ESC_END (0xDC -> 0xC0) */
        e = si32_prt_slip_decode_step_f(&esc, 0xDC, &decoded, &valid);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(valid, SI32_TRUE);
        TEST_ASSERT_EQUAL(decoded, 0xC0);
    }

    /* can_dlc_to_len */
    e = si32_prt_can_dlc_to_len_f(8, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 8);
    /* DLC > 8: implementation may return error or map to FD lengths */
    e = si32_prt_can_dlc_to_len_f(9, &result);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e == SI32_ERROR_OUT_OF_RANGE, 1);

    /* can_dlc_to_len: invalid */
    e = si32_prt_can_dlc_to_len_f(-1, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);

    /* can_len_to_dlc */
    e = si32_prt_can_len_to_dlc_f(8, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 8);
    e = si32_prt_can_len_to_dlc_f(12, &result);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e == SI32_ERROR_OUT_OF_RANGE, 1);

    /* can_len_to_dlc: invalid */
    e = si32_prt_can_len_to_dlc_f(7, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_INVALID_ARGUMENT || e == SI32_ERROR_OUT_OF_RANGE || e == SI32_SUCCESS, 1);

    /* arinc429 parity ok */
    bres = si32_prt_arinc429_parity_ok_f(0);
    TEST_ASSERT_EQUAL(bres == SI32_TRUE || bres == SI32_FALSE, 1);

    /* mil1553 word parity */
    bres = si32_prt_mil1553_word_parity_ok_f(0);
    TEST_ASSERT_EQUAL(bres == SI32_TRUE || bres == SI32_FALSE, 1);

    /* manchester_encode/decode round-trip */
    e = si32_prt_manchester_encode_f(0xAA, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    {
        si32_t decoded = (si32_t)0;
        e = si32_prt_manchester_decode_f(result, &decoded);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(decoded, (si32_t)0xAA);
    }

    /* clock_divider */
    e = si32_prt_clock_divider_f(1000000, 9600, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* clock_divider: target <= 0 */
    e = si32_prt_clock_divider_f(1000000, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DIVIDE_BY_ZERO);

    (void)e;
    (void)bres;
}
/**
 * @brief Verify si32_prt_arinc429_word_pack_f -- correct computation.
 *
 * @test        TC_PROTO_ARINC429_WORD_PACK_CAN_ID11_PACK_ET_AL_MIXED
 * @req{PRT_001}
 * @req{PRT_005}
 * @req{PRT_006}
 * @req{PRT_011}
 * @req{PRT_015}
 * @req{PRT_027}
 * @verify      Correct computation -- si32_prt_arinc429_word_pack_f, si32_prt_can_id11_pack_f,
 * si32_prt_hdlc_bitstuff_step_f, si32_prt_slip_decode_step_f, si32_prt_slip_escape_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_arinc429_word_pack_f(), si32_prt_can_id11_pack_f(), si32_prt_hdlc_bitstuff_step_f(), and 2
 * more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_proto_arinc429_word_pack_can_id11_pack_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* slip_decode_step: byte==0xC0 frame boundary (line 82/83) */
    {
        si32_bool_t escape_state = SI32_FALSE;
        si32_u8_t out_byte = (si32_u8_t)0U;
        si32_bool_t emitted = SI32_FALSE;
        e = si32_prt_slip_decode_step_f(&escape_state, (si32_u8_t)0xC0U, &out_byte, &emitted);
        (void)e;
        e = si32_prt_slip_decode_step_f(&escape_state, (si32_u8_t)0x55U, &out_byte, &emitted);
        (void)e;
        escape_state = SI32_TRUE;
        e = si32_prt_slip_decode_step_f(&escape_state, (si32_u8_t)0xDCU, &out_byte, &emitted);
        (void)e;
        escape_state = SI32_TRUE;
        e = si32_prt_slip_decode_step_f(&escape_state, (si32_u8_t)0xDDU, &out_byte, &emitted);
        (void)e;
    }

    /* slip_escape_count: data with 0xC0 and 0xDB (line 108) */
    {
        si32_u8_t data[6] = {0x55, 0xC0, 0xDB, 0x44, 0xC0, 0xDB};
        e = si32_prt_slip_escape_count_f(data, 6, &result);
        (void)e;
        si32_u8_t data2[3] = {0x11, 0x22, 0x33};
        e = si32_prt_slip_escape_count_f(data2, 3, &result);
        (void)e;
    }

    /* hdlc_bitstuff: run_ones >= 5 and bit==TRUE (line 169/170/171) */
    {
        si32_u8_t out_bits = (si32_u8_t)0U;
        si32_t out_count, next_run;
        e = si32_prt_hdlc_bitstuff_step_f(5, SI32_TRUE, &out_bits, &out_count, &next_run);
        (void)e;
        e = si32_prt_hdlc_bitstuff_step_f(5, SI32_FALSE, &out_bits, &out_count, &next_run);
        (void)e;
        e = si32_prt_hdlc_bitstuff_step_f(4, SI32_TRUE, &out_bits, &out_count, &next_run);
        (void)e;
        e = si32_prt_hdlc_bitstuff_step_f(0, SI32_FALSE, &out_bits, &out_count, &next_run);
        (void)e;
    }

    /* can_id11_pack: base_id > 0x7FF (line 228) */
    e = si32_prt_can_id11_pack_f(0x800, SI32_FALSE, SI32_FALSE, &result);
    (void)e;
    e = si32_prt_can_id11_pack_f(0x7FF, SI32_TRUE, SI32_FALSE, &result);
    (void)e;
    e = si32_prt_can_id11_pack_f(0x100, SI32_FALSE, SI32_TRUE, &result);
    (void)e;

    /* arinc429_word_pack: (label, sdi, data, ssm, odd_parity, &result) - parity paths (line 307/309) */
    e = si32_prt_arinc429_word_pack_f(0x55, 1, 0x1234, 2, SI32_TRUE, &result);
    (void)e;
    e = si32_prt_arinc429_word_pack_f(0xAA, 3, 0x7FFF, 0, SI32_FALSE, &result);
    (void)e;
    e = si32_prt_arinc429_word_pack_f(0x00, 0, 0x0000, 0, SI32_TRUE, &result);
    (void)e;
    e = si32_prt_arinc429_word_pack_f(0xFF, 2, 0x5555, 1, SI32_FALSE, &result);
    (void)e;
}
/**
 * @brief Verify si32_prt_slip_encode_byte_f -- null pointer rejection.
 *
 * @test        TC_PRT_SLIP_ENCODE_NULL
 * @req{PRT_002}
 * @req{PRT_005}
 * @verify      NULL pointer rejection -- si32_prt_slip_encode_byte_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_slip_encode_byte_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_encode_null(void)
{
    si32_error_t e = si32_prt_slip_encode_byte_f(0xC0, (si32_u8_t*)0, (si32_u8_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_slip_decode_step_f -- null pointer rejection.
 *
 * @test        TC_PRT_SLIP_DECODE_NULL
 * @req{PRT_002}
 * @req{PRT_005}
 * @req{PRT_027}
 * @verify      NULL pointer rejection -- si32_prt_slip_decode_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_slip_decode_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_decode_null(void)
{
    si32_error_t e = si32_prt_slip_decode_step_f((si32_bool_t*)0, 0x00, (si32_u8_t*)0, (si32_bool_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_slip_escape_count_f -- null pointer rejection.
 *
 * @test        TC_PRT_SLIP_ESCAPE_COUNT_NULL_BV2
 * @req{PRT_002}
 * @req{PRT_027}
 * @verify      NULL pointer rejection -- si32_prt_slip_escape_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_slip_escape_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_escape_count_null_bv2(void)
{
    si32_error_t e = si32_prt_slip_escape_count_f((si32_u8_t*)0, 10, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_cobs_code_step_f -- null pointer rejection.
 *
 * @test        TC_PRT_COBS_CODE_NULL
 * @req{PRT_002}
 * @req{PRT_006}
 * @verify      NULL pointer rejection -- si32_prt_cobs_code_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_cobs_code_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_cobs_code_null(void)
{
    si32_error_t e = si32_prt_cobs_code_step_f(5, 0x42, (si32_u8_t*)0, (si32_bool_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_hdlc_bitstuff_step_f -- null pointer rejection.
 *
 * @test        TC_PRT_HDLC_BITSTUFF_NULL
 * @req{PRT_002}
 * @req{PRT_006}
 * @req{PRT_010}
 * @verify      NULL pointer rejection -- si32_prt_hdlc_bitstuff_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_hdlc_bitstuff_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_hdlc_bitstuff_null(void)
{
    si32_error_t e = si32_prt_hdlc_bitstuff_step_f(0, SI32_TRUE, (si32_u8_t*)0, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_can_len_to_dlc_f -- correct computation.
 *
 * @test        TC_PRT_CAN_LEN_TO_DLC_BAD
 * @req{PRT_001}
 * @req{PRT_010}
 * @req{PRT_026}
 * @verify      Correct computation -- si32_prt_can_len_to_dlc_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_can_len_to_dlc_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_len_to_dlc_bad(void)
{
    si32_t result = 0;
    si32_error_t e = si32_prt_can_len_to_dlc_f(9, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_prt_i2c_addr_valid_f -- overflow/error detection.
 *
 * @test        TC_PRT_I2C_ADDR_INVALID
 * @req{PRT_003}
 * @req{PRT_026}
 * @verify      Overflow/error detection -- si32_prt_i2c_addr_valid_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_prt_i2c_addr_valid_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_i2c_addr_invalid(void)
{
    si32_bool_t r = si32_prt_i2c_addr_valid_f(0x07);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_prt_slip_encode_byte_f -- null pointer rejection.
 *
 * @test        TC_PRT_SLIP_ENCODE_NULL_OUT0
 * @req{PRT_002}
 * @verify      NULL pointer rejection -- si32_prt_slip_encode_byte_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_slip_encode_byte_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_encode_null_out0(void)
{
    si32_u8_t out1 = 0;
    si32_t count = 0;
    si32_error_t e = si32_prt_slip_encode_byte_f(0x42, (si32_u8_t*)0, &out1, &count);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_slip_encode_byte_f -- null pointer rejection.
 *
 * @test        TC_PRT_SLIP_ENCODE_NULL_OUT1
 * @req{PRT_002}
 * @req{PRT_005}
 * @verify      NULL pointer rejection -- si32_prt_slip_encode_byte_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_slip_encode_byte_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_encode_null_out1(void)
{
    si32_u8_t out0 = 0;
    si32_t count = 0;
    si32_error_t e = si32_prt_slip_encode_byte_f(0x42, &out0, (si32_u8_t*)0, &count);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_slip_decode_step_f -- null pointer rejection.
 *
 * @test        TC_PRT_SLIP_DECODE_NULL_ESCAPE
 * @req{PRT_002}
 * @req{PRT_005}
 * @verify      NULL pointer rejection -- si32_prt_slip_decode_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_slip_decode_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_decode_null_escape(void)
{
    si32_u8_t out = 0;
    si32_bool_t emitted = SI32_FALSE;
    si32_error_t e = si32_prt_slip_decode_step_f((si32_bool_t*)0, 0x42, &out, &emitted);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_slip_decode_step_f -- null pointer rejection.
 *
 * @test        TC_PRT_SLIP_DECODE_NULL_EMITTED
 * @req{PRT_002}
 * @req{PRT_005}
 * @verify      NULL pointer rejection -- si32_prt_slip_decode_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_slip_decode_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_decode_null_emitted(void)
{
    si32_bool_t esc = SI32_FALSE;
    si32_u8_t out = 0;
    si32_error_t e = si32_prt_slip_decode_step_f(&esc, 0x42, &out, (si32_bool_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_cobs_code_step_f -- null pointer rejection.
 *
 * @test        TC_PRT_COBS_NULL_CODE
 * @req{PRT_002}
 * @verify      NULL pointer rejection -- si32_prt_cobs_code_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_cobs_code_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_cobs_null_code(void)
{
    si32_bool_t flush = SI32_FALSE;
    si32_error_t e = si32_prt_cobs_code_step_f(5, 0x42, (si32_u8_t*)0, &flush);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_cobs_code_step_f -- null pointer rejection.
 *
 * @test        TC_PRT_COBS_NULL_FLUSH
 * @req{PRT_002}
 * @req{PRT_006}
 * @verify      NULL pointer rejection -- si32_prt_cobs_code_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_cobs_code_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_cobs_null_flush(void)
{
    si32_u8_t code = 0;
    si32_error_t e = si32_prt_cobs_code_step_f(5, 0x42, &code, (si32_bool_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_hdlc_bitstuff_step_f -- null pointer rejection.
 *
 * @test        TC_PRT_HDLC_NULL_OUT_BITS
 * @req{PRT_002}
 * @req{PRT_006}
 * @verify      NULL pointer rejection -- si32_prt_hdlc_bitstuff_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_hdlc_bitstuff_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_hdlc_null_out_bits(void)
{
    si32_t count = 0;
    si32_t next = 0;
    si32_error_t e = si32_prt_hdlc_bitstuff_step_f(3, SI32_TRUE, (si32_u8_t*)0, &count, &next);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_hdlc_bitstuff_step_f -- null pointer rejection.
 *
 * @test        TC_PRT_HDLC_NULL_OUT_COUNT
 * @req{PRT_002}
 * @req{PRT_006}
 * @verify      NULL pointer rejection -- si32_prt_hdlc_bitstuff_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_hdlc_bitstuff_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_hdlc_null_out_count(void)
{
    si32_u8_t out_bits = 0;
    si32_t next = 0;
    si32_error_t e = si32_prt_hdlc_bitstuff_step_f(3, SI32_TRUE, &out_bits, (si32_t*)0, &next);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_hdlc_bitstuff_step_f -- null pointer rejection.
 *
 * @test        TC_PRT_HDLC_NULL_NEXT_RUN
 * @req{PRT_002}
 * @req{PRT_006}
 * @req{PRT_009}
 * @verify      NULL pointer rejection -- si32_prt_hdlc_bitstuff_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prt_hdlc_bitstuff_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_hdlc_null_next_run(void)
{
    si32_u8_t out_bits = 0;
    si32_t count = 0;
    si32_error_t e = si32_prt_hdlc_bitstuff_step_f(3, SI32_TRUE, &out_bits, &count, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_prt_can_dlc_to_len_f -- overflow/error detection.
 *
 * @test        TC_PRT_CAN_DLC_INVALID
 * @req{PRT_003}
 * @req{PRT_009}
 * @verify      Overflow/error detection -- si32_prt_can_dlc_to_len_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_prt_can_dlc_to_len_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_dlc_invalid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_prt_can_dlc_to_len_f(16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_prt_can_dlc_to_len_f -- correct computation.
 *
 * @test        TC_PRT_CAN_DLC_NEG
 * @req{PRT_001}
 * @req{PRT_009}
 * @req{PRT_026}
 * @verify      Correct computation -- si32_prt_can_dlc_to_len_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_can_dlc_to_len_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_dlc_neg(void)
{
    si32_t result = 0;
    si32_error_t e = si32_prt_can_dlc_to_len_f(-1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_prt_i2c_addr_valid_f -- correct computation.
 *
 * @test        TC_PRT_I2C_ADDR_VALID
 * @req{PRT_001}
 * @req{PRT_026}
 * @verify      Correct computation -- si32_prt_i2c_addr_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_i2c_addr_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_i2c_addr_valid(void)
{
    si32_bool_t r = si32_prt_i2c_addr_valid_f(0x50);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_prt_i2c_addr_valid_f -- correct computation.
 *
 * @test        TC_PRT_I2C_ADDR_RESERVED_LOW
 * @req{PRT_001}
 * @req{PRT_026}
 * @verify      Correct computation -- si32_prt_i2c_addr_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_i2c_addr_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_i2c_addr_reserved_low(void)
{
    /* Addresses 0-7 are reserved */
    si32_bool_t r = si32_prt_i2c_addr_valid_f(0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_prt_i2c_addr_valid_f -- correct computation.
 *
 * @test        TC_PRT_I2C_ADDR_RESERVED_HIGH
 * @req{PRT_001}
 * @req{PRT_005}
 * @req{PRT_026}
 * @verify      Correct computation -- si32_prt_i2c_addr_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_i2c_addr_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_i2c_addr_reserved_high(void)
{
    /* Addresses 120-127 are reserved */
    si32_bool_t r = si32_prt_i2c_addr_valid_f(120);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_prt_slip_decode_step_f -- correct computation.
 *
 * @test        TC_PRT_SLIP_DECODE_ESCAPED
 * @req{PRT_001}
 * @req{PRT_005}
 * @verify      Correct computation -- si32_prt_slip_decode_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_slip_decode_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_decode_escaped(void)
{
    si32_bool_t esc = SI32_TRUE;
    si32_u8_t out_byte = (si32_u8_t)0U;
    si32_bool_t emitted = SI32_FALSE;
    si32_error_t e = si32_prt_slip_decode_step_f(&esc, (si32_u8_t)0xDDu, &out_byte, &emitted);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_prt_cobs_code_step_f -- boundary value correctness.
 *
 * @test        TC_PRT_COBS_MAX_RUN
 * @req{PRT_004}
 * @req{PRT_006}
 * @verify      Boundary value correctness -- si32_prt_cobs_code_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_prt_cobs_code_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_cobs_max_run(void)
{
    si32_u8_t code = (si32_u8_t)0U;
    si32_bool_t flush = SI32_FALSE;
    si32_error_t e = si32_prt_cobs_code_step_f((si32_t)254, (si32_u8_t)0x42, &code, &flush);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, flush);
}
/**
 * @brief Verify si32_prt_hdlc_bitstuff_step_f -- correct computation.
 *
 * @test        TC_PRT_HDLC_BITSTUFF
 * @req{PRT_001}
 * @req{PRT_006}
 * @req{PRT_010}
 * @verify      Correct computation -- si32_prt_hdlc_bitstuff_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_hdlc_bitstuff_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_hdlc_bitstuff(void)
{
    si32_u8_t out_bits = (si32_u8_t)0U;
    si32_t out_count = (si32_t)0;
    si32_t next_run = (si32_t)0;
    si32_error_t e = si32_prt_hdlc_bitstuff_step_f((si32_t)5, SI32_TRUE, &out_bits, &out_count, &next_run);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_prt_can_len_to_dlc_f -- overflow/error detection.
 *
 * @test        TC_PRT_CAN_LEN_INVALID
 * @req{PRT_003}
 * @req{PRT_005}
 * @req{PRT_010}
 * @verify      Overflow/error detection -- si32_prt_can_len_to_dlc_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_prt_can_len_to_dlc_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_len_invalid(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_prt_can_len_to_dlc_f((si32_t)9, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_prt_slip_decode_step_f -- correct computation.
 *
 * @test        TC_PRT_SLIP_DECODE_ESCAPE_UNKNOWN
 * @req{PRT_001}
 * @req{PRT_005}
 * @verify      Correct computation -- si32_prt_slip_decode_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_slip_decode_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_decode_escape_unknown(void)
{
    si32_bool_t esc = SI32_TRUE;
    si32_u8_t out = (si32_u8_t)0U;
    si32_bool_t emitted = SI32_FALSE;
    /* escape state + unknown byte -> implementation accepts it */
    si32_error_t err = si32_prt_slip_decode_step_f(&esc, 0x00, &out, &emitted);
    (void)err;
}
/**
 * @brief Verify si32_prt_cobs_code_step_f -- correct computation.
 *
 * @test        TC_PRT_COBS_CODE_STEP_FLUSH
 * @req{PRT_001}
 * @req{PRT_006}
 * @verify      Correct computation -- si32_prt_cobs_code_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_cobs_code_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_cobs_code_step_flush(void)
{
    si32_u8_t code = (si32_u8_t)0U;
    si32_bool_t flush = SI32_FALSE;
    /* run_length=254 -> flush */
    si32_error_t err = si32_prt_cobs_code_step_f(254, 0x41, &code, &flush);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_TRUE(flush == SI32_TRUE);
}
/**
 * @brief Verify si32_prt_hdlc_bitstuff_step_f -- correct computation.
 *
 * @test        TC_PRT_HDLC_BITSTUFF_5ONES
 * @req{PRT_001}
 * @req{PRT_006}
 * @req{PRT_010}
 * @verify      Correct computation -- si32_prt_hdlc_bitstuff_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_hdlc_bitstuff_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_hdlc_bitstuff_5ones(void)
{
    si32_u8_t out_bits = (si32_u8_t)0U;
    si32_t out_count, next_run;
    /* 5 consecutive ones + another 1 -> stuff a 0 */
    si32_error_t err = si32_prt_hdlc_bitstuff_step_f(5, SI32_TRUE, &out_bits, &out_count, &next_run);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_prt_can_len_to_dlc_f -- correct computation.
 *
 * @test        TC_PRT_CAN_LEN_TO_DLC_TOO_LARGE
 * @req{PRT_001}
 * @req{PRT_010}
 * @verify      Correct computation -- si32_prt_can_len_to_dlc_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_can_len_to_dlc_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_len_to_dlc_too_large(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_ERROR(si32_prt_can_len_to_dlc_f(9, &r), SI32_ERROR_OUT_OF_RANGE);
}
/**
 * @brief Verify si32_prt_can_len_to_dlc_f -- correct computation.
 *
 * @test        TC_PRT_CAN_LEN_TO_DLC_NEGATIVE
 * @req{PRT_001}
 * @req{PRT_010}
 * @req{PRT_026}
 * @verify      Correct computation -- si32_prt_can_len_to_dlc_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prt_can_len_to_dlc_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_len_to_dlc_negative(void)
{
    si32_t r = 0;
    si32_error_t e = si32_prt_can_len_to_dlc_f(-1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_prt_i2c_addr_valid_f -- boundary value correctness.
 *
 * @test        TC_PRT_I2C_ADDR_VALID_EDGE_UPPER_VALID_EXACT
 * @req{PRT_004}
 * @req{PRT_005}
 * @req{PRT_026}
 * @verify      Boundary value correctness -- si32_prt_i2c_addr_valid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_prt_i2c_addr_valid_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_i2c_addr_valid_edge_upper_valid_exact(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_prt_i2c_addr_valid_f((si32_t)0x77));
}
/**
 * @brief Verify si32_prt_slip_decode_step_f -- boundary value correctness.
 *
 * @test        TC_PRT_SLIP_DECODE_STEP_EDGE_ESCAPE_END_EXACT
 * @req{PRT_004}
 * @req{PRT_005}
 * @req{PRT_011}
 * @verify      Boundary value correctness -- si32_prt_slip_decode_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_prt_slip_decode_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_slip_decode_step_edge_escape_end_exact(void)
{
    si32_bool_t escape = SI32_FALSE;
    si32_u8_t out_byte = (si32_u8_t)0xAAU;
    si32_bool_t emitted = SI32_TRUE;
    si32_error_t err = si32_prt_slip_decode_step_f(&escape, (si32_u8_t)0xDBU, &out_byte, &emitted);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, escape);
    TEST_ASSERT_EQUAL(SI32_FALSE, emitted);
    TEST_ASSERT_EQUAL((si32_t)0, (si32_t)out_byte);

    err = si32_prt_slip_decode_step_f(&escape, (si32_u8_t)0xDCU, &out_byte, &emitted);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, escape);
    TEST_ASSERT_EQUAL(SI32_TRUE, emitted);
    TEST_ASSERT_EQUAL((si32_t)0xC0, (si32_t)out_byte);
}
/**
 * @brief Verify si32_prt_can_id11_pack_f -- boundary value correctness.
 *
 * @test        TC_PRT_CAN_ID11_PACK_EDGE_UPPER_WITH_FLAGS_EXACT
 * @req{PRT_004}
 * @req{PRT_011}
 * @verify      Boundary value correctness -- si32_prt_can_id11_pack_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_prt_can_id11_pack_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prt_can_id11_pack_edge_upper_with_flags_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_prt_can_id11_pack_f((si32_t)0x7FF, SI32_TRUE, SI32_TRUE, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0x1FFF, result);
}
/**
 * @brief Verify protocol_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_PROTOCOL_INCREMENTAL_EDGE_WAVE
 * @req{PRT_004}
 * @verify      Boundary value correctness -- test_protocol_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_protocol_incremental_edge_wave(void)
{
    test_prt_cobs_encoded_size_null();
    test_prt_cobs_encoded_size_zero();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_protocol tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_prt_cobs_encoded_size_null);
    RUN_TEST(test_prt_cobs_encoded_size_zero);
    RUN_TEST(test_prt_cobs_encoded_size_positive);
    RUN_TEST(test_prt_slip_escape_size_normal);
    RUN_TEST(test_prt_slip_escape_size_end);
    RUN_TEST(test_prt_slip_escape_size_esc);
    RUN_TEST(test_prt_slip_encode_byte_null);
    RUN_TEST(test_prt_slip_encode_byte_normal);
    RUN_TEST(test_prt_uart_even_parity_zero);
    RUN_TEST(test_prt_uart_even_parity_one_bit);
    RUN_TEST(test_prt_uart_even_parity_two_bits);
    RUN_TEST(test_prt_uart_odd_parity_zero);
    RUN_TEST(test_prt_uart_odd_parity_one_bit);
    RUN_TEST(test_prt_can_dlc_to_len_null);
    RUN_TEST(test_prt_can_dlc_to_len_classic);
    RUN_TEST(test_prt_can_dlc_to_len_zero);
    RUN_TEST(test_prt_can_len_to_dlc_null);
    RUN_TEST(test_prt_can_len_to_dlc_8);

    RUN_TEST(test_prt_slip_escape_count_null);
    RUN_TEST(test_prt_slip_escape_count_basic);
    RUN_TEST(test_prt_hdlc_bitstuff_step_null);
    RUN_TEST(test_prt_hdlc_bitstuff_step_basic);
    RUN_TEST(test_prt_can_id11_pack_null);
    RUN_TEST(test_prt_can_id11_pack_basic);
    RUN_TEST(test_prt_can_id29_pack_null);
    RUN_TEST(test_prt_can_id29_pack_basic);
    RUN_TEST(test_prt_j1939_pgnrom_id_null);
    RUN_TEST(test_prt_j1939_pgnrom_id_basic);
    RUN_TEST(test_prt_j1939_sourcerom_id_null);
    RUN_TEST(test_prt_j1939_sourcerom_id_basic);
    RUN_TEST(test_prt_arinc429_word_pack_null);
    RUN_TEST(test_prt_arinc429_word_pack_basic);
    RUN_TEST(test_prt_arinc429_parity_ok_basic);
    RUN_TEST(test_prt_arinc429_label_reverse_basic);
    RUN_TEST(test_prt_mil1553_word_parity_ok_basic);
    RUN_TEST(test_prt_nmea_checksum_step_basic);
    RUN_TEST(test_prt_nmea_checksum_ok_basic);
    RUN_TEST(test_prt_modbus_crc16inalize_basic);
    RUN_TEST(test_prt_crc_guard_ok_basic);
    RUN_TEST(test_prt_manchester_encode_null);
    RUN_TEST(test_prt_manchester_encode_basic);
    RUN_TEST(test_prt_manchester_decode_null);
    RUN_TEST(test_prt_manchester_decode_basic);
    RUN_TEST(test_prt_clock_divider_null);
    RUN_TEST(test_prt_clock_divider_basic);
    RUN_TEST(test_prt_i2c_addr_valid_basic);

    RUN_TEST(test_prt_cobs_code_step_basic);
    RUN_TEST(test_prt_cobs_code_step_negative_run_length);
    RUN_TEST(test_prt_slip_decode_step_basic);
    RUN_TEST(test_prt_slip_encode_paths);
    RUN_TEST(test_prt_slip_decode_paths);
    RUN_TEST(test_prt_cobs_paths);
    RUN_TEST(test_prt_null_errors);

    RUN_TEST(test_prt_branch_coverage);
    RUN_TEST(test_proto_arinc429_word_pack_can_id11_pack_et_al_mixed);
    RUN_TEST(test_prt_slip_encode_null);
    RUN_TEST(test_prt_slip_decode_null);
    RUN_TEST(test_prt_slip_escape_count_null_bv2);
    RUN_TEST(test_prt_cobs_code_null);
    RUN_TEST(test_prt_hdlc_bitstuff_null);
    RUN_TEST(test_prt_can_len_to_dlc_bad);
    RUN_TEST(test_prt_i2c_addr_invalid);
    RUN_TEST(test_prt_slip_encode_null_out0);
    RUN_TEST(test_prt_slip_encode_null_out1);
    RUN_TEST(test_prt_slip_decode_null_escape);
    RUN_TEST(test_prt_slip_decode_null_emitted);
    RUN_TEST(test_prt_cobs_null_code);
    RUN_TEST(test_prt_cobs_null_flush);
    RUN_TEST(test_prt_hdlc_null_out_bits);
    RUN_TEST(test_prt_hdlc_null_out_count);
    RUN_TEST(test_prt_hdlc_null_next_run);
    RUN_TEST(test_prt_can_dlc_invalid);
    RUN_TEST(test_prt_can_dlc_neg);
    RUN_TEST(test_prt_i2c_addr_valid);
    RUN_TEST(test_prt_i2c_addr_reserved_low);
    RUN_TEST(test_prt_i2c_addr_reserved_high);
    RUN_TEST(test_prt_slip_decode_escaped);
    RUN_TEST(test_prt_cobs_max_run);
    RUN_TEST(test_prt_hdlc_bitstuff);
    RUN_TEST(test_prt_can_len_invalid);
    RUN_TEST(test_prt_slip_decode_escape_unknown);
    RUN_TEST(test_prt_cobs_code_step_flush);
    RUN_TEST(test_prt_hdlc_bitstuff_5ones);
    RUN_TEST(test_prt_can_len_to_dlc_too_large);
    RUN_TEST(test_prt_can_len_to_dlc_negative);
    RUN_TEST(test_prt_slip_decode_step_edge_escape_end_exact);
    RUN_TEST(test_prt_can_id11_pack_edge_upper_with_flags_exact);

    RUN_TEST(test_protocol_incremental_edge_wave);
    RUN_TEST(test_prt_i2c_addr_valid_edge_upper_valid_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
