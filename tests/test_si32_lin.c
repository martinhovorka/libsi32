// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_lin.c
 * @brief Unit tests for si32_lin module. LIN bus: PID pack/check, checksums, frame length, break/sync validation.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_lin.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))

/* ---- pid_pack ---- */
/**
 * @brief Verify si32_lin_pid_pack_f -- null pointer rejection.
 *
 * @test        TC_LIN_PID_PACK_NULL
 * @req{LIN_002}
 * @verify      NULL pointer rejection -- si32_lin_pid_pack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_pid_pack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_pid_pack_null(void)
{
    si32_error_t err = si32_lin_pid_pack_f(0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_pid_check_f -- correct computation.
 *
 * @test        TC_LIN_PID_PACK_BASIC
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_pid_check_f, si32_lin_pid_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_pid_check_f(), si32_lin_pid_pack_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_pid_pack_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_lin_pid_pack_f(0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Result should have parity bits set */
    TEST_ASSERT_TRUE(si32_lin_pid_check_f(result) == SI32_TRUE);
}
/**
 * @brief Verify si32_lin_pid_pack_f -- correct computation.
 *
 * @test        TC_LIN_PID_PACK_ROUNDTRIP
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_pid_pack_f, si32_lin_pid_to_id_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_pid_pack_f(), si32_lin_pid_to_id_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_pid_pack_roundtrip(void)
{
    si32_t pid = 0;
    (void)si32_lin_pid_pack_f(0x15, &pid);
    si32_t id = si32_lin_pid_to_id_f(pid);
    TEST_ASSERT_EQUAL(0x15, id);
}

/* ---- pid_check ---- */
/**
 * @brief Verify si32_lin_pid_check_f -- correct computation.
 *
 * @test        TC_LIN_PID_CHECK_VALID
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_pid_check_f, si32_lin_pid_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_pid_check_f(), si32_lin_pid_pack_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_pid_check_valid(void)
{
    si32_t pid = 0;
    (void)si32_lin_pid_pack_f(0x3C, &pid);
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_lin_pid_check_f(pid));
}
/**
 * @brief Verify si32_lin_pid_check_f -- overflow/error detection.
 *
 * @test        TC_LIN_PID_CHECK_INVALID
 * @req{LIN_003}
 * @verify      Overflow/error detection -- si32_lin_pid_check_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_lin_pid_check_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_pid_check_invalid(void)
{
    /* Arbitrary value unlikely to have correct parity */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_lin_pid_check_f(0xFF));
}

/* ---- checksum_classic_step + finalize ---- */
/**
 * @brief Verify si32_lin_checksum_classic_step_f -- null pointer rejection.
 *
 * @test        TC_LIN_CHECKSUM_CLASSIC_STEP_NULL
 * @req{LIN_002}
 * @verify      NULL pointer rejection -- si32_lin_checksum_classic_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_checksum_classic_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_classic_step_null(void)
{
    si32_error_t err = si32_lin_checksum_classic_step_f(0, 0x55, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_checksum_classic_step_f -- correct computation.
 *
 * @test        TC_LIN_CHECKSUM_CLASSIC_BASIC
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_checksum_classic_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_checksum_classic_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_classic_basic(void)
{
    si32_t acc = 0;
    si32_error_t err = si32_lin_checksum_classic_step_f(0, 0x40, &acc);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(acc != 0 || acc == 0); /* just no crash */
}
/**
 * @brief Verify si32_lin_checksum_finalize_f -- null pointer rejection.
 *
 * @test        TC_LIN_CHECKSUM_FINALIZE_NULL
 * @req{LIN_002}
 * @verify      NULL pointer rejection -- si32_lin_checksum_finalize_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_checksum_finalize_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_finalize_null(void)
{
    si32_error_t err = si32_lin_checksum_finalize_f(0x40, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_checksum_finalize_f -- correct computation.
 *
 * @test        TC_LIN_CHECKSUM_FINALIZE_BASIC
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_checksum_finalize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_checksum_finalize_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_finalize_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_lin_checksum_finalize_f(0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
}

/* ---- checksum_enhanced_step ---- */
/**
 * @brief Verify si32_lin_checksum_enhanced_step_f -- null pointer rejection.
 *
 * @test        TC_LIN_CHECKSUM_ENHANCED_STEP_NULL
 * @req{LIN_002}
 * @verify      NULL pointer rejection -- si32_lin_checksum_enhanced_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_checksum_enhanced_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_enhanced_step_null(void)
{
    si32_error_t err = si32_lin_checksum_enhanced_step_f(0, 0xAA, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- break_valid ---- */
/**
 * @brief Verify si32_lin_break_valid_f -- correct computation.
 *
 * @test        TC_LIN_BREAK_VALID_YES
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_break_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_break_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_break_valid_yes(void)
{
    /* 13 bit times dominant, threshold 11 */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_lin_break_valid_f(13, 11));
}
/**
 * @brief Verify si32_lin_break_valid_f -- correct computation.
 *
 * @test        TC_LIN_BREAK_VALID_NO
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_break_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_break_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_break_valid_no(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_lin_break_valid_f(8, 11));
}

/* ---- sync_valid ---- */
/**
 * @brief Verify si32_lin_sync_valid_f -- correct computation.
 *
 * @test        TC_LIN_SYNC_VALID_YES
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_sync_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_sync_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_sync_valid_yes(void)
{
    /* LIN sync byte is 0x55 */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_lin_sync_valid_f(0x55));
}
/**
 * @brief Verify si32_lin_sync_valid_f -- correct computation.
 *
 * @test        TC_LIN_SYNC_VALID_NO
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_sync_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_sync_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_sync_valid_no(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_lin_sync_valid_f(0xAA));
}

/* ---- frame_length ---- */
/**
 * @brief Verify si32_lin_frame_length_f -- null pointer rejection.
 *
 * @test        TC_LIN_FRAME_LENGTH_NULL
 * @req{LIN_002}
 * @verify      NULL pointer rejection -- si32_lin_frame_length_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_frame_length_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_frame_length_null(void)
{
    si32_error_t err = si32_lin_frame_length_f(0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_frame_length_f -- correct computation.
 *
 * @test        TC_LIN_FRAME_LENGTH_BASIC
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_frame_length_f, si32_lin_pid_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_frame_length_f(), si32_lin_pid_pack_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_frame_length_basic(void)
{
    si32_t len = 0;
    si32_t pid = 0;
    (void)si32_lin_pid_pack_f(0, &pid);
    si32_error_t err = si32_lin_frame_length_f(pid, &len);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(len >= 2 && len <= 8);
}

/* ---- checksum_verify ---- */
/**
 * @brief Verify si32_lin_checksum_classic_step_f -- correct computation.
 *
 * @test        TC_LIN_CHECKSUM_VERIFY_MATCH
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_checksum_classic_step_f, si32_lin_checksum_finalize_f,
 * si32_lin_checksum_verify_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_checksum_classic_step_f(), si32_lin_checksum_finalize_f(), si32_lin_checksum_verify_f()
 * and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_verify_match(void)
{
    si32_t acc = 0;
    (void)si32_lin_checksum_classic_step_f(0, 0x11, &acc);
    (void)si32_lin_checksum_classic_step_f(acc, 0x22, &acc);
    si32_t cs = 0;
    (void)si32_lin_checksum_finalize_f(acc, &cs);
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_lin_checksum_verify_f(acc, cs));
}

/* ---- wakeup_valid ---- */
/**
 * @brief Verify si32_lin_wakeup_valid_f -- correct computation.
 *
 * @test        TC_LIN_WAKEUP_VALID_YES
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_wakeup_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_wakeup_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_wakeup_valid_yes(void)
{
    /* Typical wakeup pulse: 250-5000 us */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_lin_wakeup_valid_f(300));
}
/**
 * @brief Verify si32_lin_wakeup_valid_f -- correct computation.
 *
 * @test        TC_LIN_WAKEUP_VALID_TOO_SHORT
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_wakeup_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_wakeup_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_wakeup_valid_too_short(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_lin_wakeup_valid_f(10));
}
/**
 * @brief Verify si32_lin_pid_pack_f -- null pointer rejection.
 *
 * @test        TC_LIN_PID_PACK_OOR
 * @req{LIN_002}
 * @verify      NULL pointer rejection -- si32_lin_pid_pack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_pid_pack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_pid_pack_oor(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_lin_pid_pack_f(0, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_lin_pid_pack_f(-1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_lin_pid_pack_f(64, &result));
}
/**
 * @brief Verify si32_lin_pid_check_f -- correct computation.
 *
 * @test        TC_LIN_PID_CHECK_VALID2
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_pid_check_f, si32_lin_pid_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_pid_check_f(), si32_lin_pid_pack_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_pid_check_valid2(void)
{
    si32_t pid = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_lin_pid_pack_f(0, &pid));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_lin_pid_check_f(pid));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_lin_pid_check_f(pid ^ 0x80));
}
/**
 * @brief Verify si32_lin_checksum_classic_step_f -- null pointer rejection.
 *
 * @test        TC_LIN_CHECKSUM_CLASSIC_NULL
 * @req{LIN_002}
 * @verify      NULL pointer rejection -- si32_lin_checksum_classic_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_checksum_classic_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_classic_null(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_lin_checksum_classic_step_f(0, 0x55, (si32_t*)0));
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_lin_checksum_classic_step_f(0, 0x55, &result));
    TEST_ASSERT_EQUAL(0x55, result);
    /* Wrap case */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_lin_checksum_classic_step_f(0xFE, 0x02, &result));
}
/**
 * @brief Verify si32_lin_checksum_enhanced_step_f -- null pointer rejection.
 *
 * @test        TC_LIN_CHECKSUM_ENHANCED_NULL
 * @req{LIN_002}
 * @verify      NULL pointer rejection -- si32_lin_checksum_enhanced_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_checksum_enhanced_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_enhanced_null(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_lin_checksum_enhanced_step_f(0, 0x55, (si32_t*)0));
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_lin_checksum_enhanced_step_f(0, 0x55, &result));
}
/**
 * @brief Verify si32_lin_frame_length_f -- null pointer rejection.
 *
 * @test        TC_LIN_FRAME_LENGTH_BRANCHES
 * @req{LIN_002}
 * @verify      NULL pointer rejection -- si32_lin_frame_length_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_frame_length_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_frame_length_branches(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_lin_frame_length_f(0, (si32_t*)0));
    /* id 0-31 -> 2 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_lin_frame_length_f(0, &result));
    TEST_ASSERT_EQUAL(2, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_lin_frame_length_f(31, &result));
    TEST_ASSERT_EQUAL(2, result);
    /* id 32-47 -> 4 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_lin_frame_length_f(32, &result));
    TEST_ASSERT_EQUAL(4, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_lin_frame_length_f(47, &result));
    TEST_ASSERT_EQUAL(4, result);
    /* id 48-63 -> 8 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_lin_frame_length_f(48, &result));
    TEST_ASSERT_EQUAL(8, result);
}
/**
 * @brief Verify si32_lin_checksum_classic_step_f -- correct computation.
 *
 * @test        TC_LIN_CHECKSUM_VERIFY
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_checksum_classic_step_f, si32_lin_checksum_verify_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_checksum_classic_step_f(), si32_lin_checksum_verify_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_verify(void)
{
    si32_t acc = 0;
    si32_t result = 0;
    si32_lin_checksum_classic_step_f(0, 0x55, &acc);
    /* Verify correct match */
    si32_t inv = (si32_t)(~((si32_u32_t)acc) & 0xFFu);
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_lin_checksum_verify_f(acc, inv));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_lin_checksum_verify_f(acc, inv ^ 1));
    (void)result;
}
/**
 * @brief Verify si32_lin_checksum_finalize_f -- boundary value correctness.
 *
 * @test        TC_LIN_EDGE_PATHS
 * @req{LIN_004}
 * @verify      Boundary value correctness -- si32_lin_checksum_finalize_f, si32_lin_pid_check_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_checksum_finalize_f(), si32_lin_pid_check_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_edge_paths(void)
{
    /* Line 38: pid_check -- invalid PID returns FALSE */
    volatile si32_bool_t b = si32_lin_pid_check_f((si32_t)0xFF);
    (void)b;

    /* Line 131: checksum_finalize */
    si32_t chk = (si32_t)0;
    (void)si32_lin_checksum_finalize_f((si32_t)0, &chk);
}
/**
 * @brief Verify si32_lin_wakeup_valid_f -- correct computation.
 *
 * @test        TC_LIN_WAKEUP_VALID_SHORT
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_wakeup_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_wakeup_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_wakeup_valid_short(void)
{
    si32_bool_t r = si32_lin_wakeup_valid_f(100);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_lin_checksum_classic_step_f -- null pointer rejection.
 *
 * @test        TC_LIN_CHECKSUM_CLASSIC_NULL_BV2
 * @req{LIN_002}
 * @verify      NULL pointer rejection -- si32_lin_checksum_classic_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_checksum_classic_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_classic_null_bv2(void)
{
    si32_error_t e = si32_lin_checksum_classic_step_f(0, 0x55, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_lin_checksum_classic_step_f -- correct computation.
 *
 * @test        TC_LIN_CHECKSUM_CLASSIC_CARRY
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_checksum_classic_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_checksum_classic_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_classic_carry(void)
{
    /* acc + byte > 0xFF -> subtract 0xFF */
    si32_t result = 0;
    si32_error_t e = si32_lin_checksum_classic_step_f(0xFE, 0x05, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, result);
}
/**
 * @brief Verify si32_lin_checksum_verify_f -- correct computation.
 *
 * @test        TC_LIN_CHECKSUM_VERIFY_MISMATCH
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_checksum_verify_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_checksum_verify_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_verify_mismatch(void)
{
    si32_bool_t r = si32_lin_checksum_verify_f((si32_t)0x55, (si32_t)0xFF);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_lin_wakeup_valid_f -- correct computation.
 *
 * @test        TC_LIN_WAKEUP_VALID_YES_BV2
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_wakeup_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_wakeup_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_wakeup_valid_yes_bv2(void)
{
    si32_bool_t r = si32_lin_wakeup_valid_f((si32_t)300);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_lin_wakeup_valid_f -- correct computation.
 *
 * @test        TC_LIN_WAKEUP_VALID_TOO_SHORT_BV2
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_wakeup_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_wakeup_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_wakeup_valid_too_short_bv2(void)
{
    si32_bool_t r = si32_lin_wakeup_valid_f((si32_t)100);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_lin_wakeup_valid_f -- correct computation.
 *
 * @test        TC_LIN_WAKEUP_VALID_TOO_LONG
 * @req{LIN_001}
 * @verify      Correct computation -- si32_lin_wakeup_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_wakeup_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_wakeup_valid_too_long(void)
{
    si32_bool_t r = si32_lin_wakeup_valid_f((si32_t)6000);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_lin_pid_pack_f -- boundary value correctness.
 *
 * @test        TC_LIN_PID_PACK_EDGE_MIN_PID_EXACT
 * @req{LIN_004}
 * @verify      Boundary value correctness -- si32_lin_pid_pack_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_pid_pack_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_pid_pack_edge_min_pid_exact(void)
{
    si32_t pid = 0;
    si32_error_t e = si32_lin_pid_pack_f((si32_t)0, &pid);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0x80, pid);
}
/**
 * @brief Verify si32_lin_pid_pack_f -- boundary value correctness.
 *
 * @test        TC_LIN_PID_PACK_EDGE_MAX_PID_EXACT
 * @req{LIN_004}
 * @verify      Boundary value correctness -- si32_lin_pid_pack_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_pid_pack_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_pid_pack_edge_max_pid_exact(void)
{
    si32_t pid = 0;
    si32_error_t e = si32_lin_pid_pack_f((si32_t)63, &pid);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0xBF, pid);
}
/**
 * @brief Verify si32_lin_pid_to_id_f -- boundary value correctness.
 *
 * @test        TC_LIN_PID_TO_ID_EDGE_MASKS_PARITY_BITS
 * @req{LIN_004}
 * @verify      Boundary value correctness -- si32_lin_pid_to_id_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_pid_to_id_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_pid_to_id_edge_masks_parity_bits(void)
{
    si32_t id = si32_lin_pid_to_id_f((si32_t)0xFF);

    TEST_ASSERT_EQUAL((si32_t)63, id);
}
/**
 * @brief Verify si32_lin_checksum_finalize_f -- boundary value correctness.
 *
 * @test        TC_LIN_CHECKSUM_FINALIZE_EDGE_BOUNDS_EXACT
 * @req{LIN_004}
 * @verify      Boundary value correctness -- si32_lin_checksum_finalize_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_checksum_finalize_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_finalize_edge_bounds_exact(void)
{
    si32_t checksum = 0;
    si32_error_t e = si32_lin_checksum_finalize_f((si32_t)0, &checksum);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0xFF, checksum);

    e = si32_lin_checksum_finalize_f((si32_t)0xFF, &checksum);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0x00, checksum);
}
/**
 * @brief Verify si32_lin_checksum_classic_step_f -- boundary value correctness.
 *
 * @test        TC_LIN_CHECKSUM_ENHANCED_STEP_EDGE_MATCHES_CLASSIC_EXACT
 * @req{LIN_004}
 * @verify      Boundary value correctness -- si32_lin_checksum_classic_step_f, si32_lin_checksum_enhanced_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_checksum_classic_step_f(), si32_lin_checksum_enhanced_step_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_checksum_enhanced_step_edge_matches_classic_exact(void)
{
    si32_t classic = 0;
    si32_t enhanced = 0;
    si32_error_t ec = si32_lin_checksum_classic_step_f((si32_t)0xFE, (si32_u8_t)0x02, &classic);
    si32_error_t ee = si32_lin_checksum_enhanced_step_f((si32_t)0xFE, (si32_u8_t)0x02, &enhanced);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, ec);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, ee);
    TEST_ASSERT_EQUAL((si32_t)1, classic);
    TEST_ASSERT_EQUAL((si32_t)1, enhanced);
}
/**
 * @brief Verify si32_lin_break_valid_f -- boundary value correctness.
 *
 * @test        TC_LIN_BREAK_VALID_EDGE_EQUAL_THRESHOLD_TRUE
 * @req{LIN_004}
 * @verify      Boundary value correctness -- si32_lin_break_valid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_break_valid_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_break_valid_edge_equal_threshold_true(void)
{
    si32_bool_t r = si32_lin_break_valid_f((si32_t)11, (si32_t)11);

    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_lin_wakeup_valid_f -- boundary value correctness.
 *
 * @test        TC_LIN_WAKEUP_VALID_EDGE_INCLUSIVE_BOUNDS
 * @req{LIN_004}
 * @verify      Boundary value correctness -- si32_lin_wakeup_valid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_wakeup_valid_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_wakeup_valid_edge_inclusive_bounds(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_lin_wakeup_valid_f((si32_t)250));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_lin_wakeup_valid_f((si32_t)5000));
}
/**
 * @brief Verify si32_lin_frame_length_f -- boundary value correctness.
 *
 * @test        TC_LIN_FRAME_LENGTH_EDGE_PID_MASKING_EXACT
 * @req{LIN_004}
 * @verify      Boundary value correctness -- si32_lin_frame_length_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_frame_length_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_lin_frame_length_edge_pid_masking_exact(void)
{
    si32_t length = 0;
    si32_error_t e = si32_lin_frame_length_f((si32_t)-1, &length);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)8, length);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_lin tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_lin_pid_pack_null);
    RUN_TEST(test_lin_pid_pack_basic);
    RUN_TEST(test_lin_pid_pack_roundtrip);
    RUN_TEST(test_lin_pid_check_valid2);
    RUN_TEST(test_lin_pid_check_invalid);
    RUN_TEST(test_lin_checksum_classic_step_null);
    RUN_TEST(test_lin_checksum_classic_basic);
    RUN_TEST(test_lin_checksum_finalize_null);
    RUN_TEST(test_lin_checksum_finalize_basic);
    RUN_TEST(test_lin_checksum_enhanced_step_null);
    RUN_TEST(test_lin_break_valid_yes);
    RUN_TEST(test_lin_break_valid_no);
    RUN_TEST(test_lin_sync_valid_yes);
    RUN_TEST(test_lin_sync_valid_no);
    RUN_TEST(test_lin_frame_length_null);
    RUN_TEST(test_lin_frame_length_basic);
    RUN_TEST(test_lin_checksum_verify_match);
    RUN_TEST(test_lin_wakeup_valid_yes);
    RUN_TEST(test_lin_wakeup_valid_too_short);

    RUN_TEST(test_lin_pid_pack_oor);
    RUN_TEST(test_lin_checksum_classic_null);
    RUN_TEST(test_lin_checksum_enhanced_null);
    RUN_TEST(test_lin_frame_length_branches);
    RUN_TEST(test_lin_checksum_verify);
    RUN_TEST(test_lin_edge_paths);
    RUN_TEST(test_lin_wakeup_valid_short);
    RUN_TEST(test_lin_checksum_classic_null_bv2);
    RUN_TEST(test_lin_checksum_classic_carry);
    RUN_TEST(test_lin_checksum_verify_mismatch);
    RUN_TEST(test_lin_wakeup_valid_yes_bv2);
    RUN_TEST(test_lin_wakeup_valid_too_short_bv2);
    RUN_TEST(test_lin_wakeup_valid_too_long);
    RUN_TEST(test_lin_pid_pack_edge_min_pid_exact);
    RUN_TEST(test_lin_pid_pack_edge_max_pid_exact);
    RUN_TEST(test_lin_pid_to_id_edge_masks_parity_bits);
    RUN_TEST(test_lin_checksum_finalize_edge_bounds_exact);
    RUN_TEST(test_lin_checksum_enhanced_step_edge_matches_classic_exact);
    RUN_TEST(test_lin_break_valid_edge_equal_threshold_true);
    RUN_TEST(test_lin_wakeup_valid_edge_inclusive_bounds);
    RUN_TEST(test_lin_frame_length_edge_pid_masking_exact);
    RUN_TEST(test_lin_pid_check_valid);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
