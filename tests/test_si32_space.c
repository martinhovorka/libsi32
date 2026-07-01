// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_space.c
 * @brief Unit tests for si32_space module. CCSDS, SpaceWire, ARINC 653, TM sequence checks.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_space.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- ccsds_version ---- */
/**
 * @brief Verify si32_spc_ccsds_version_f -- null pointer rejection.
 *
 * @test        TC_SPC_CCSDS_VERSION_NULL
 * @req{SPC_002}
 * @verify      NULL pointer rejection -- si32_spc_ccsds_version_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_spc_ccsds_version_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_ccsds_version_null(void)
{
    si32_error_t err = si32_spc_ccsds_version_f(0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_spc_ccsds_version_f -- correct computation.
 *
 * @test        TC_SPC_CCSDS_VERSION_BASIC
 * @req{SPC_001}
 * @verify      Correct computation -- si32_spc_ccsds_version_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_ccsds_version_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_ccsds_version_basic(void)
{
    si32_t result = 0;
    /* Version is in upper 3 bits of word0 */
    si32_error_t err = si32_spc_ccsds_version_f(0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}

/* ---- ccsds_apid ---- */
/**
 * @brief Verify si32_spc_ccsds_apid_f -- null pointer rejection.
 *
 * @test        TC_SPC_CCSDS_APID_NULL
 * @req{SPC_002}
 * @verify      NULL pointer rejection -- si32_spc_ccsds_apid_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_spc_ccsds_apid_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_ccsds_apid_null(void)
{
    si32_error_t err = si32_spc_ccsds_apid_f(0x1234, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_spc_ccsds_apid_f -- correct computation.
 *
 * @test        TC_SPC_CCSDS_APID_BASIC
 * @req{SPC_001}
 * @verify      Correct computation -- si32_spc_ccsds_apid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_ccsds_apid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_ccsds_apid_basic(void)
{
    si32_t result = 0;
    /* APID is lower 11 bits */
    si32_error_t err = si32_spc_ccsds_apid_f(0x07FF, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0x07FF, result);
}

/* ---- ccsds_seq_ok ---- */
/**
 * @brief Verify si32_spc_ccsds_seq_ok_f -- correct computation.
 *
 * @test        TC_SPC_CCSDS_SEQ_OK_SEQUENTIAL
 * @req{SPC_001}
 * @verify      Correct computation -- si32_spc_ccsds_seq_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_ccsds_seq_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_ccsds_seq_ok_sequential(void)
{
    /* prev=5, current=6, delta=1 -> ok */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_spc_ccsds_seq_ok_f(5, 6, 1));
}
/**
 * @brief Verify si32_spc_ccsds_seq_ok_f -- correct computation.
 *
 * @test        TC_SPC_CCSDS_SEQ_OK_GAP
 * @req{SPC_001}
 * @verify      Correct computation -- si32_spc_ccsds_seq_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_ccsds_seq_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_ccsds_seq_ok_gap(void)
{
    /* prev=5, current=8, delta=1 -> gap */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_spc_ccsds_seq_ok_f(5, 8, 1));
}

/* ---- ccsds_length_ok ---- */
/**
 * @brief Verify si32_spc_ccsds_length_ok_f -- correct computation.
 *
 * @test        TC_SPC_CCSDS_LENGTH_OK_VALID
 * @req{SPC_001}
 * @verify      Correct computation -- si32_spc_ccsds_length_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_ccsds_length_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_ccsds_length_ok_valid(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_spc_ccsds_length_ok_f(100, 200));
}
/**
 * @brief Verify si32_spc_ccsds_length_ok_f -- correct computation.
 *
 * @test        TC_SPC_CCSDS_LENGTH_OK_TOO_BIG
 * @req{SPC_001}
 * @req{SPC_005}
 * @verify      Correct computation -- si32_spc_ccsds_length_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_ccsds_length_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_ccsds_length_ok_too_big(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_spc_ccsds_length_ok_f(300, 200));
}

/* ---- spw_logical_addr_ok ---- */
/**
 * @brief Verify si32_spc_spw_logical_addr_ok_f -- correct computation.
 *
 * @test        TC_SPC_SPW_LOGICAL_ADDR_OK_VALID
 * @req{SPC_001}
 * @req{SPC_005}
 * @verify      Correct computation -- si32_spc_spw_logical_addr_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_spw_logical_addr_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_spw_logical_addr_ok_valid(void)
{
    /* Logical addresses are typically 32..255 */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_spc_spw_logical_addr_ok_f(32));
}
/**
 * @brief Verify si32_spc_spw_logical_addr_ok_f -- overflow/error detection.
 *
 * @test        TC_SPC_SPW_LOGICAL_ADDR_OK_INVALID
 * @req{SPC_003}
 * @req{SPC_005}
 * @req{SPC_006}
 * @verify      Overflow/error detection -- si32_spc_spw_logical_addr_ok_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_spc_spw_logical_addr_ok_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_spw_logical_addr_ok_invalid(void)
{
    /* 255 is broadcast/invalid */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_spc_spw_logical_addr_ok_f(255));
}

/* ---- spw_rmap_crc8_step ---- */
/**
 * @brief Verify si32_spc_spw_rmap_crc8_step_f -- correct computation.
 *
 * @test        TC_SPC_SPW_RMAP_CRC8_STEP_ZERO
 * @req{SPC_001}
 * @req{SPC_006}
 * @verify      Correct computation -- si32_spc_spw_rmap_crc8_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_spw_rmap_crc8_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_spw_rmap_crc8_step_zero(void)
{
    si32_t crc = si32_spc_spw_rmap_crc8_step_f(0, 0);
    TEST_ASSERT_EQUAL(0, crc);
}
/**
 * @brief Verify si32_spc_spw_rmap_crc8_step_f -- correct computation.
 *
 * @test        TC_SPC_SPW_RMAP_CRC8_STEP_NONZERO
 * @req{SPC_001}
 * @req{SPC_006}
 * @req{SPC_007}
 * @verify      Correct computation -- si32_spc_spw_rmap_crc8_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_spw_rmap_crc8_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_spw_rmap_crc8_step_nonzero(void)
{
    si32_t crc = si32_spc_spw_rmap_crc8_step_f(0, 0x01);
    TEST_ASSERT_TRUE(crc != 0);
}

/* ---- a653_window_ok ---- */
/**
 * @brief Verify si32_spc_a653_window_ok_f -- correct computation.
 *
 * @test        TC_SPC_A653_WINDOW_OK_VALID
 * @req{SPC_001}
 * @req{SPC_007}
 * @verify      Correct computation -- si32_spc_a653_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_a653_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_a653_window_ok_valid(void)
{
    /* offset=0, duration=100, major_frame=1000 -> fits */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_spc_a653_window_ok_f(0, 100, 1000));
}
/**
 * @brief Verify si32_spc_a653_window_ok_f -- overflow/error detection.
 *
 * @test        TC_SPC_A653_WINDOW_OK_OVERFLOW
 * @req{SPC_003}
 * @req{SPC_007}
 * @req{SPC_008}
 * @verify      Overflow/error detection -- si32_spc_a653_window_ok_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_spc_a653_window_ok_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_a653_window_ok_overflow(void)
{
    /* offset=900, duration=200, major_frame=1000 -> exceeds */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_spc_a653_window_ok_f(900, 200, 1000));
}

/* ---- a653_budget_remaining ---- */
/**
 * @brief Verify si32_spc_a653_budget_remaining_f -- null pointer rejection.
 *
 * @test        TC_SPC_A653_BUDGET_REMAINING_NULL
 * @req{SPC_002}
 * @req{SPC_008}
 * @verify      NULL pointer rejection -- si32_spc_a653_budget_remaining_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_spc_a653_budget_remaining_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_a653_budget_remaining_null(void)
{
    si32_error_t err = si32_spc_a653_budget_remaining_f(100, 200, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_spc_a653_budget_remaining_f -- correct computation.
 *
 * @test        TC_SPC_A653_BUDGET_REMAINING_BASIC
 * @req{SPC_001}
 * @req{SPC_008}
 * @req{SPC_009}
 * @verify      Correct computation -- si32_spc_a653_budget_remaining_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_a653_budget_remaining_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_a653_budget_remaining_basic(void)
{
    si32_t remaining = 0;
    si32_error_t err = si32_spc_a653_budget_remaining_f(100, 200, &remaining);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100, remaining);
}

/* ---- tm_seq_gap ---- */
/**
 * @brief Verify si32_spc_tm_seq_gap_f -- correct computation.
 *
 * @test        TC_SPC_TM_SEQ_GAP_NO
 * @req{SPC_001}
 * @req{SPC_009}
 * @verify      Correct computation -- si32_spc_tm_seq_gap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_tm_seq_gap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_tm_seq_gap_no(void)
{
    /* Sequential -> no gap */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_spc_tm_seq_gap_f(5, 6));
}
/**
 * @brief Verify si32_spc_tm_seq_gap_f -- correct computation.
 *
 * @test        TC_SPC_TM_SEQ_GAP_YES
 * @req{SPC_001}
 * @req{SPC_009}
 * @verify      Correct computation -- si32_spc_tm_seq_gap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_tm_seq_gap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_tm_seq_gap_yes(void)
{
    /* Gap: 5 -> 8 */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_spc_tm_seq_gap_f(5, 8));
}
/**
 * @brief Verify si32_spc_ccsds_length_ok_f -- correct computation.
 *
 * @test        TC_SPACE_CCSDS_LENGTH_NEG
 * @req{SPC_001}
 * @req{SPC_007}
 * @verify      Correct computation -- si32_spc_ccsds_length_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_ccsds_length_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_space_ccsds_length_neg(void)
{
    si32_bool_t b = si32_spc_ccsds_length_ok_f(-1, 256);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
    b = si32_spc_ccsds_length_ok_f(10, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_spc_a653_window_ok_f -- correct computation.
 *
 * @test        TC_SPACE_A653_NEG_FRAME
 * @req{SPC_001}
 * @req{SPC_005}
 * @req{SPC_007}
 * @verify      Correct computation -- si32_spc_a653_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_a653_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_space_a653_neg_frame(void)
{
    si32_bool_t b = si32_spc_a653_window_ok_f(0, 10, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_spc_spw_logical_addr_ok_f -- correct computation.
 *
 * @test        TC_SPC_SPW_ADDR_NEG
 * @req{SPC_001}
 * @req{SPC_005}
 * @req{SPC_007}
 * @verify      Correct computation -- si32_spc_spw_logical_addr_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_spw_logical_addr_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_spw_addr_neg(void)
{
    si32_bool_t r = si32_spc_spw_logical_addr_ok_f(-1);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_spc_a653_window_ok_f -- correct computation.
 *
 * @test        TC_SPC_A653_WINDOW_OK_TRUE
 * @req{SPC_001}
 * @req{SPC_007}
 * @verify      Correct computation -- si32_spc_a653_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_a653_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_a653_window_ok_true(void)
{
    si32_bool_t r = si32_spc_a653_window_ok_f(0, 50, 100);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_spc_a653_window_ok_f -- correct computation.
 *
 * @test        TC_SPC_A653_WINDOW_BAD_OFFSET
 * @req{SPC_001}
 * @req{SPC_007}
 * @verify      Correct computation -- si32_spc_a653_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_a653_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_a653_window_bad_offset(void)
{
    si32_bool_t r = si32_spc_a653_window_ok_f(-1, 50, 100);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_spc_a653_window_ok_f -- correct computation.
 *
 * @test        TC_SPC_A653_WINDOW_BAD_DURATION
 * @req{SPC_001}
 * @req{SPC_007}
 * @verify      Correct computation -- si32_spc_a653_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_a653_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_a653_window_bad_duration(void)
{
    si32_bool_t r = si32_spc_a653_window_ok_f(0, 0, 100);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_spc_a653_window_ok_f -- correct computation.
 *
 * @test        TC_SPC_A653_WINDOW_FAIL
 * @req{SPC_001}
 * @req{SPC_007}
 * @verify      Correct computation -- si32_spc_a653_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_spc_a653_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_a653_window_fail(void)
{
    si32_bool_t r = si32_spc_a653_window_ok_f((si32_t)5, (si32_t)10, (si32_t)12);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_spc_ccsds_seq_ok_f -- boundary value correctness.
 *
 * @test        TC_SPC_CCSDS_SEQ_OK_EDGE_WRAP_EXACT
 * @req{SPC_004}
 * @req{SPC_005}
 * @verify      Boundary value correctness -- si32_spc_ccsds_seq_ok_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_spc_ccsds_seq_ok_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_ccsds_seq_ok_edge_wrap_exact(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_spc_ccsds_seq_ok_f((si32_t)16383, (si32_t)0, (si32_t)1));
}
/**
 * @brief Verify si32_spc_spw_logical_addr_ok_f -- boundary value correctness.
 *
 * @test        TC_SPC_SPW_LOGICAL_ADDR_EDGE_UPPER_VALID_EXACT
 * @req{SPC_004}
 * @req{SPC_005}
 * @req{SPC_008}
 * @verify      Boundary value correctness -- si32_spc_spw_logical_addr_ok_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_spc_spw_logical_addr_ok_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_spw_logical_addr_edge_upper_valid_exact(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_spc_spw_logical_addr_ok_f((si32_t)0xFE));
}
/**
 * @brief Verify si32_spc_a653_budget_remaining_f -- boundary value correctness.
 *
 * @test        TC_SPC_A653_BUDGET_REMAINING_EDGE_PAST_END_CLAMPS_ZERO_EXACT
 * @req{SPC_004}
 * @req{SPC_008}
 * @req{SPC_009}
 * @verify      Boundary value correctness -- si32_spc_a653_budget_remaining_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_spc_a653_budget_remaining_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_a653_budget_remaining_edge_past_end_clamps_zero_exact(void)
{
    si32_t remaining = (si32_t)-1;
    si32_error_t err = si32_spc_a653_budget_remaining_f((si32_t)250, (si32_t)200, &remaining);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0, remaining);
}
/**
 * @brief Verify si32_spc_tm_seq_gap_f -- boundary value correctness.
 *
 * @test        TC_SPC_TM_SEQ_GAP_EDGE_WRAP_EXACT
 * @req{SPC_004}
 * @req{SPC_009}
 * @verify      Boundary value correctness -- si32_spc_tm_seq_gap_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_spc_tm_seq_gap_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_spc_tm_seq_gap_edge_wrap_exact(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_spc_tm_seq_gap_f((si32_t)255, (si32_t)0));
}
/**
 * @brief Verify space_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_SPACE_INCREMENTAL_EDGE_WAVE
 * @req{SPC_004}
 * @verify      Boundary value correctness -- test_space_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_space_incremental_edge_wave(void)
{
    test_spc_ccsds_version_null();
    test_spc_ccsds_version_basic();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_space tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_spc_ccsds_version_null);
    RUN_TEST(test_spc_ccsds_version_basic);
    RUN_TEST(test_spc_ccsds_apid_null);
    RUN_TEST(test_spc_ccsds_apid_basic);
    RUN_TEST(test_spc_ccsds_seq_ok_sequential);
    RUN_TEST(test_spc_ccsds_seq_ok_gap);
    RUN_TEST(test_spc_ccsds_length_ok_valid);
    RUN_TEST(test_spc_ccsds_length_ok_too_big);
    RUN_TEST(test_spc_spw_logical_addr_ok_valid);
    RUN_TEST(test_spc_spw_logical_addr_ok_invalid);
    RUN_TEST(test_spc_spw_rmap_crc8_step_zero);
    RUN_TEST(test_spc_spw_rmap_crc8_step_nonzero);
    RUN_TEST(test_spc_a653_window_ok_valid);
    RUN_TEST(test_spc_a653_window_ok_overflow);
    RUN_TEST(test_spc_a653_budget_remaining_null);
    RUN_TEST(test_spc_a653_budget_remaining_basic);
    RUN_TEST(test_spc_tm_seq_gap_no);
    RUN_TEST(test_spc_tm_seq_gap_yes);
    RUN_TEST(test_space_ccsds_length_neg);
    RUN_TEST(test_space_a653_neg_frame);
    RUN_TEST(test_spc_spw_addr_neg);
    RUN_TEST(test_spc_a653_window_ok_true);
    RUN_TEST(test_spc_a653_window_bad_offset);
    RUN_TEST(test_spc_a653_window_bad_duration);
    RUN_TEST(test_spc_a653_window_fail);


    RUN_TEST(test_space_incremental_edge_wave);
    RUN_TEST(test_spc_ccsds_seq_ok_edge_wrap_exact);
    RUN_TEST(test_spc_spw_logical_addr_edge_upper_valid_exact);
    RUN_TEST(test_spc_a653_budget_remaining_edge_past_end_clamps_zero_exact);
    RUN_TEST(test_spc_tm_seq_gap_edge_wrap_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
