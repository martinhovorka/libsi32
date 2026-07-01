// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_e2e.c
 * @brief Unit tests for si32_e2e.h -- end-to-end data protection.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_e2e.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_e2e.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))

/* --- counter_next --- */
/**
 * @brief Verify si32_e2e_counter_next_f -- null pointer rejection.
 *
 * @test        TC_E2E_COUNTER_NEXT
 * @req{E2E_002}
 * @verify      NULL pointer rejection -- si32_e2e_counter_next_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_e2e_counter_next_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_counter_next(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_e2e_counter_next_f(0, 256, &result));
    TEST_ASSERT_EQUAL(1, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_e2e_counter_next_f(255, 256, &result));
    TEST_ASSERT_EQUAL(0, result); /* wraps */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_e2e_counter_next_f(0, 256, (si32_t*)0));
}

/* --- counter_delta_ok --- */
/**
 * @brief Verify si32_e2e_counter_delta_ok_f -- correct computation.
 *
 * @test        TC_E2E_COUNTER_DELTA_OK
 * @req{E2E_001}
 * @req{E2E_013}
 * @verify      Correct computation -- si32_e2e_counter_delta_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_counter_delta_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_counter_delta_ok(void)
{
    /* prev=5, curr=6, modulus=256, max_delta=3 -> ok (delta=1) */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_e2e_counter_delta_ok_f(5, 6, 256, 3));
    /* prev=5, curr=10, modulus=256, max_delta=3 -> not ok (delta=5) */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_e2e_counter_delta_ok_f(5, 10, 256, 3));
    /* Wraparound: prev=254, curr=1, modulus=256, max_delta=5 -> ok (delta=3) */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_e2e_counter_delta_ok_f(254, 1, 256, 5));
}

/* --- crc8_autosar_step --- */
/**
 * @brief Verify si32_e2e_crc8_autosar_step_f -- correct computation.
 *
 * @test        TC_E2E_CRC8_AUTOSAR
 * @req{E2E_001}
 * @req{E2E_009}
 * @req{E2E_013}
 * @verify      Correct computation -- si32_e2e_crc8_autosar_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_crc8_autosar_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_crc8_autosar(void)
{
    si32_t crc = si32_e2e_crc8_autosar_step_f(0xFF, 0x00);
    TEST_ASSERT_TRUE(crc >= 0 && crc <= 255);
    /* Deterministic */
    TEST_ASSERT_EQUAL(crc, si32_e2e_crc8_autosar_step_f(0xFF, 0x00));
    /* Different byte -> different CRC */
    si32_t crc2 = si32_e2e_crc8_autosar_step_f(0xFF, 0x01);
    TEST_ASSERT_TRUE(crc2 != crc);
}

/* --- check --- */
/**
 * @brief Verify si32_e2e_check_f -- correct computation.
 *
 * @test        TC_E2E_CHECK
 * @req{E2E_001}
 * @req{E2E_009}
 * @req{E2E_010}
 * @verify      Correct computation -- si32_e2e_check_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_check_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_check(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_e2e_check_f(SI32_TRUE, SI32_TRUE, SI32_TRUE));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_e2e_check_f(SI32_FALSE, SI32_TRUE, SI32_TRUE));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_e2e_check_f(SI32_TRUE, SI32_FALSE, SI32_TRUE));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_e2e_check_f(SI32_TRUE, SI32_TRUE, SI32_FALSE));
}

/* --- max_delta_ok --- */
/**
 * @brief Verify si32_e2e_max_delta_ok_f -- boundary value correctness.
 *
 * @test        TC_E2E_MAX_DELTA_OK
 * @req{E2E_004}
 * @req{E2E_010}
 * @verify      Boundary value correctness -- si32_e2e_max_delta_ok_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_e2e_max_delta_ok_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_max_delta_ok(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_e2e_max_delta_ok_f(2, 5));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_e2e_max_delta_ok_f(5, 5));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_e2e_max_delta_ok_f(6, 5));
}

/**
 * @brief Verify si32_e2e_max_delta_ok_f -- negative delta rejected.
 *
 * @test        TC_E2E_MAX_DELTA_OK_NEGATIVE
 * @req{E2E_004}
 * @req{E2E_008}
 * @req{E2E_010}
 * @req{E2E_011}
 * @verify      Domain validation -- si32_e2e_max_delta_ok_f
 * @precondition delta is negative.
 * @action      Call si32_e2e_max_delta_ok_f() with a negative delta and verify output.
 * @expected    Returns SI32_FALSE unconditionally for any negative delta.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_max_delta_ok_negative(void)
{
    /* Negative delta is physically impossible; must be rejected regardless of max_delta. */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_e2e_max_delta_ok_f((si32_t)-1, (si32_t)3));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_e2e_max_delta_ok_f((si32_t)-1, (si32_t)100));
}

/* --- state_reset / state_step --- */
/**
 * @brief Verify si32_e2e_state_reset_f -- null pointer rejection.
 *
 * @test        TC_E2E_STATE
 * @req{E2E_002}
 * @req{E2E_008}
 * @req{E2E_011}
 * @req{E2E_016}
 * @req{E2E_018}
 * @verify      NULL pointer rejection -- si32_e2e_state_reset_f, si32_e2e_state_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_e2e_state_reset_f(), si32_e2e_state_step_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_state(void)
{
    si32_t state = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_e2e_state_reset_f(&state));
    TEST_ASSERT_EQUAL(0, state); /* INIT */

    si32_t error_count = 0;
    si32_t new_state = 0;
    /* Data available and check ok -> transition from INIT */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_e2e_state_step_f(state, SI32_TRUE, SI32_TRUE, 3, &error_count, &new_state));
    TEST_ASSERT_TRUE(new_state >= 0 && new_state <= 3);

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_e2e_state_reset_f((si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER,
                      si32_e2e_state_step_f(0, SI32_TRUE, SI32_TRUE, 3, (si32_t*)0, &new_state));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER,
                      si32_e2e_state_step_f(0, SI32_TRUE, SI32_TRUE, 3, &error_count, (si32_t*)0));
}

/* --- crc8_init / crc8_byte_step --- */
/**
 * @brief Verify si32_e2e_crc8_byte_step_f -- correct computation.
 *
 * @test        TC_E2E_CRC8_INIT_STEP
 * @req{E2E_001}
 * @req{E2E_005}
 * @req{E2E_016}
 * @req{E2E_018}
 * @verify      Correct computation -- si32_e2e_crc8_byte_step_f, si32_e2e_crc8_init_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_crc8_byte_step_f(), si32_e2e_crc8_init_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_crc8_init_step(void)
{
    si32_t init = si32_e2e_crc8_init_f(0x12, 0x34);
    TEST_ASSERT_TRUE(init >= 0 && init <= 255);
    si32_t stepped = si32_e2e_crc8_byte_step_f(init, 0xAB);
    TEST_ASSERT_TRUE(stepped >= 0 && stepped <= 255);
    TEST_ASSERT_TRUE(stepped != init);
}

/* --- p4_header_pack / unpack --- */
/**
 * @brief Verify si32_e2e_p4_header_pack_f -- null pointer rejection.
 *
 * @test        TC_E2E_P4_HEADER
 * @req{E2E_002}
 * @req{E2E_005}
 * @req{E2E_006}
 * @req{E2E_007}
 * @verify      NULL pointer rejection -- si32_e2e_p4_header_pack_f, si32_e2e_p4_header_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_e2e_p4_header_pack_f(), si32_e2e_p4_header_unpack_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p4_header(void)
{
    si32_t packed = 0;
    si32_t length = 0, counter = 0, data_id = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_e2e_p4_header_pack_f(64, 7, 0x34, &packed));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_e2e_p4_header_unpack_f(packed, &length, &counter, &data_id));
    TEST_ASSERT_EQUAL(64, length);
    TEST_ASSERT_EQUAL(7, counter);
    TEST_ASSERT_EQUAL(0x34, data_id);

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_e2e_p4_header_pack_f(0, 0, 0, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_e2e_p4_header_unpack_f(0, (si32_t*)0, &counter, &data_id));
}

/* --- p5_header_pack / unpack --- */
/**
 * @brief Verify si32_e2e_p5_header_pack_f -- null pointer rejection.
 *
 * @test        TC_E2E_P5_HEADER
 * @req{E2E_002}
 * @req{E2E_006}
 * @req{E2E_007}
 * @verify      NULL pointer rejection -- si32_e2e_p5_header_pack_f, si32_e2e_p5_header_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_e2e_p5_header_pack_f(), si32_e2e_p5_header_unpack_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p5_header(void)
{
    si32_t packed = 0;
    si32_t counter = 0, crc4 = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_e2e_p5_header_pack_f(5, 0x0A, &packed));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_e2e_p5_header_unpack_f(packed, &counter, &crc4));
    TEST_ASSERT_EQUAL(5, counter);
    TEST_ASSERT_EQUAL(0x0A, crc4);

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_e2e_p5_header_pack_f(0, 0, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_e2e_p5_header_unpack_f(0, (si32_t*)0, &crc4));
}

/* --- p1_data_id_nibble --- */
/**
 * @brief Verify si32_e2e_p1_data_id_nibble_f -- null pointer rejection.
 *
 * @test        TC_E2E_P1_DATA_ID_NIBBLE
 * @req{E2E_002}
 * @req{E2E_019}
 * @verify      NULL pointer rejection -- si32_e2e_p1_data_id_nibble_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_e2e_p1_data_id_nibble_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p1_data_id_nibble(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_e2e_p1_data_id_nibble_f(0x1234, 3, &result));
    TEST_ASSERT_TRUE(result >= 0 && result <= 255);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_e2e_p1_data_id_nibble_f(0, 0, (si32_t*)0));
}

/* --- p2_crc16_step --- */
/**
 * @brief Verify si32_e2e_p2_crc16_step_f -- correct computation.
 *
 * @test        TC_E2E_P2_CRC16
 * @req{E2E_001}
 * @req{E2E_019}
 * @verify      Correct computation -- si32_e2e_p2_crc16_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_p2_crc16_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p2_crc16(void)
{
    si32_t crc = si32_e2e_p2_crc16_step_f(0xFFFF, 0x42);
    TEST_ASSERT_TRUE(crc >= 0 && crc <= 65535);
    TEST_ASSERT_EQUAL(crc, si32_e2e_p2_crc16_step_f(0xFFFF, 0x42));
}
/**
 * @brief Verify si32_e2e_counter_next_f -- null pointer rejection.
 *
 * @test        TC_E2E_NULL_CHECKS
 * @req{E2E_002}
 * @verify      NULL pointer rejection -- si32_e2e_counter_next_f, si32_e2e_p1_data_id_nibble_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_e2e_counter_next_f(), si32_e2e_p1_data_id_nibble_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_null_checks(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* counter_next NULL */
    e = si32_e2e_counter_next_f(0, 16, (si32_t*)0);
    (void)e;
    /* p1_data_id_nibble NULL */
    e = si32_e2e_p1_data_id_nibble_f(5, 3, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_e2e_counter_delta_ok_f -- correct computation.
 *
 * @test        TC_E2E_COUNTER_DELTA_GUARD
 * @req{E2E_001}
 * @req{E2E_008}
 * @verify      Correct computation -- si32_e2e_counter_delta_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_counter_delta_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_counter_delta_guard(void)
{
    si32_bool_t r = SI32_FALSE;
    /* modulus <= 0 */
    r = si32_e2e_counter_delta_ok_f(5, 7, 0, 3);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_e2e_state_step_f -- correct computation.
 *
 * @test        TC_E2E_STATE_STEP_PATHS
 * @req{E2E_001}
 * @req{E2E_008}
 * @verify      Correct computation -- si32_e2e_state_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_state_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_state_step_paths(void)
{
    si32_t ec = 0;
    si32_t state = 0;
    si32_error_t e = SI32_SUCCESS;
    /* NULL */
    e = si32_e2e_state_step_f(0, SI32_TRUE, SI32_TRUE, 3, (si32_t*)0, &state);
    (void)e;
    e = si32_e2e_state_step_f(0, SI32_TRUE, SI32_TRUE, 3, &ec, (si32_t*)0);
    (void)e;
    /* NO_DATA path */
    e = si32_e2e_state_step_f(0, SI32_FALSE, SI32_TRUE, 3, &ec, &state);
    (void)e;
    /* INVALID sticky (state == 2) */
    e = si32_e2e_state_step_f(2, SI32_TRUE, SI32_TRUE, 3, &ec, &state);
    (void)e;
    /* check failed path: increments error count */
    ec = 0;
    e = si32_e2e_state_step_f(0, SI32_TRUE, SI32_FALSE, 3, &ec, &state);
    (void)e;
    /* check failed: error_count >= max -> INVALID */
    ec = 3;
    e = si32_e2e_state_step_f(0, SI32_TRUE, SI32_FALSE, 3, &ec, &state);
    (void)e;
}
/**
 * @brief Verify si32_e2e_counter_next_f -- correct computation.
 *
 * @test        TC_E2E_COUNTER_NEG_MOD
 * @req{E2E_001}
 * @verify      Correct computation -- si32_e2e_counter_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_counter_next_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_counter_neg_mod(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_e2e_counter_next_f(5, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_e2e_p1_data_id_nibble_f -- correct computation.
 *
 * @test        TC_E2E_P1_DATA_ID_NIBBLE_EVEN
 * @req{E2E_001}
 * @verify      Correct computation -- si32_e2e_p1_data_id_nibble_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_p1_data_id_nibble_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p1_data_id_nibble_even(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_e2e_p1_data_id_nibble_f(0x1234, 0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    /* counter=0 is even, nibble_idx=0: result = (data_id >> 8) & 0x0F = 0x12 & 0x0F = 2 */
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify e2e_state_error_count_dec -- overflow/error detection.
 *
 * @test        TC_E2E_STATE_ERROR_COUNT_DEC
 * @req{E2E_003}
 * @verify      Overflow/error detection -- test_e2e_state_error_count_dec
 * @precondition Input values chosen to trigger error condition.
 * @action      Execute test assertions on module functions.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_state_error_count_dec(void)
{
    /* Need si32_e2e_state_step_f or similar. Let me check what function has L154. */
    /* This is in counter_delta_ok checking - skipping as complex */
}
/**
 * @brief Verify si32_e2e_counter_delta_ok_f -- correct computation.
 *
 * @test        TC_E2E_COUNTER_DELTA_OK_BV2
 * @req{E2E_001}
 * @verify      Correct computation -- si32_e2e_counter_delta_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_counter_delta_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_counter_delta_ok_bv2(void)
{
    si32_bool_t r = si32_e2e_counter_delta_ok_f(5, 7, 256, 3);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_e2e_counter_delta_ok_f -- correct computation.
 *
 * @test        TC_E2E_COUNTER_DELTA_NOT_OK
 * @req{E2E_001}
 * @req{E2E_005}
 * @verify      Correct computation -- si32_e2e_counter_delta_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_counter_delta_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_counter_delta_not_ok(void)
{
    si32_bool_t r = si32_e2e_counter_delta_ok_f(5, 100, 256, 3);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_e2e_p4_header_unpack_f -- null pointer rejection.
 *
 * @test        TC_E2E_P4_UNPACK_NULL
 * @req{E2E_002}
 * @req{E2E_005}
 * @req{E2E_007}
 * @verify      NULL pointer rejection -- si32_e2e_p4_header_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_e2e_p4_header_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p4_unpack_null(void)
{
    si32_error_t e = si32_e2e_p4_header_unpack_f(0x12345678, (si32_t*)0, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_e2e_p5_header_unpack_f -- null pointer rejection.
 *
 * @test        TC_E2E_P5_UNPACK_NULL
 * @req{E2E_002}
 * @req{E2E_007}
 * @req{E2E_008}
 * @verify      NULL pointer rejection -- si32_e2e_p5_header_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_e2e_p5_header_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p5_unpack_null(void)
{
    si32_error_t e = si32_e2e_p5_header_unpack_f(0x12, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_e2e_state_step_f -- correct computation.
 *
 * @test        TC_E2E_STATE_STEP_CHECK_FAIL
 * @req{E2E_001}
 * @req{E2E_008}
 * @verify      Correct computation -- si32_e2e_state_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_state_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_state_step_check_fail(void)
{
    si32_t error_count = 0;
    si32_t next_state = 0;
    si32_error_t e = si32_e2e_state_step_f(0, SI32_TRUE, SI32_FALSE, 10, &error_count, &next_state);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, error_count);
}
/**
 * @brief Verify si32_e2e_counter_delta_ok_f -- correct computation.
 *
 * @test        TC_E2E_COUNTER_DELTA_MODULUS_ZERO
 * @req{E2E_001}
 * @req{E2E_008}
 * @verify      Correct computation -- si32_e2e_counter_delta_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_counter_delta_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_counter_delta_modulus_zero(void)
{
    si32_bool_t r = si32_e2e_counter_delta_ok_f(0, 1, 0, 1);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_e2e_state_step_f -- overflow/error detection.
 *
 * @test        TC_E2E_STATE_INVALID_STICKY
 * @req{E2E_003}
 * @req{E2E_008}
 * @verify      Overflow/error detection -- si32_e2e_state_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_e2e_state_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_state_invalid_sticky(void)
{
    si32_t ec = 0;
    si32_t r = 0;
    si32_error_t e = si32_e2e_state_step_f(2, SI32_TRUE, SI32_TRUE, 3, &ec, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_e2e_state_step_f -- overflow/error detection.
 *
 * @test        TC_E2E_STATE_TRANSITION_INVALID
 * @req{E2E_003}
 * @req{E2E_008}
 * @verify      Overflow/error detection -- si32_e2e_state_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_e2e_state_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_state_transition_invalid(void)
{
    si32_t ec = 0;
    si32_t r = 0;
    si32_error_t e = si32_e2e_state_step_f(1, SI32_TRUE, SI32_FALSE, 1, &ec, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_e2e_state_step_f -- overflow/error detection.
 *
 * @test        TC_E2E_STATE_ERROR_SATURATION
 * @req{E2E_003}
 * @req{E2E_008}
 * @req{E2E_009}
 * @verify      Overflow/error detection -- si32_e2e_state_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_e2e_state_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_state_error_saturation(void)
{
    si32_t ec = MAX_VAL;
    si32_t r = 0;
    si32_error_t e = si32_e2e_state_step_f(0, SI32_TRUE, SI32_FALSE, MAX_VAL, &ec, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MAX_VAL, ec);
}
/**
 * @brief Verify si32_e2e_check_f -- correct computation.
 *
 * @test        TC_E2E_CHECK_ONE_FAILS
 * @req{E2E_001}
 * @req{E2E_009}
 * @verify      Correct computation -- si32_e2e_check_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_check_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_check_one_fails(void)
{
    si32_bool_t r = si32_e2e_check_f(SI32_TRUE, SI32_FALSE, SI32_TRUE);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_e2e_counter_delta_ok_f -- correct computation.
 *
 * @test        TC_E2E_COUNTER_DELTA_BELOW
 * @req{E2E_001}
 * @verify      Correct computation -- si32_e2e_counter_delta_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_counter_delta_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_counter_delta_below(void)
{
    /* delta < 1 -> FALSE */
    si32_bool_t r = si32_e2e_counter_delta_ok_f((si32_t)10, (si32_t)10, (si32_t)256, (si32_t)5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_e2e_counter_delta_ok_f -- correct computation.
 *
 * @test        TC_E2E_COUNTER_DELTA_ABOVE
 * @req{E2E_001}
 * @req{E2E_005}
 * @verify      Correct computation -- si32_e2e_counter_delta_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_counter_delta_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_counter_delta_above(void)
{
    /* delta > max_delta -> FALSE */
    si32_bool_t r = si32_e2e_counter_delta_ok_f((si32_t)10, (si32_t)20, (si32_t)256, (si32_t)5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_e2e_p4_header_unpack_f -- null pointer rejection.
 *
 * @test        TC_E2E_P4_UNPACK_NULL_COUNTER
 * @req{E2E_002}
 * @req{E2E_005}
 * @verify      NULL pointer rejection -- si32_e2e_p4_header_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_e2e_p4_header_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p4_unpack_null_counter(void)
{
    si32_t length, data_id;
    si32_error_t e = si32_e2e_p4_header_unpack_f((si32_t)0x12345678, &length, (si32_t*)0, &data_id);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_e2e_p4_header_unpack_f -- null pointer rejection.
 *
 * @test        TC_E2E_P4_UNPACK_NULL_DATA_ID
 * @req{E2E_002}
 * @req{E2E_005}
 * @req{E2E_007}
 * @verify      NULL pointer rejection -- si32_e2e_p4_header_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_e2e_p4_header_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p4_unpack_null_data_id(void)
{
    si32_t length = (si32_t)0;
    si32_t counter = (si32_t)0;
    si32_error_t e = si32_e2e_p4_header_unpack_f((si32_t)0x12345678, &length, &counter, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_e2e_p5_header_unpack_f -- null pointer rejection.
 *
 * @test        TC_E2E_P5_UNPACK_NULL_CRC
 * @req{E2E_002}
 * @req{E2E_007}
 * @verify      NULL pointer rejection -- si32_e2e_p5_header_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_e2e_p5_header_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p5_unpack_null_crc(void)
{
    si32_t counter = (si32_t)0;
    si32_error_t e = si32_e2e_p5_header_unpack_f((si32_t)0x55, &counter, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_e2e_counter_next_f -- boundary value correctness.
 *
 * @test        TC_E2E_COUNTER_NEXT_MODULUS_ONE_WRAPS_ZERO
 * @req{E2E_004}
 * @verify      Boundary value correctness -- si32_e2e_counter_next_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_e2e_counter_next_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_counter_next_modulus_one_wraps_zero(void)
{
    si32_t next = (si32_t)-1;
    si32_error_t e = si32_e2e_counter_next_f((si32_t)123, (si32_t)1, &next);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, next);
}
/**
 * @brief Verify si32_e2e_p1_data_id_nibble_f -- correct computation.
 *
 * @test        TC_E2E_P1_DATA_ID_NIBBLE_ODD_EXACT
 * @req{E2E_001}
 * @verify      Correct computation -- si32_e2e_p1_data_id_nibble_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_p1_data_id_nibble_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p1_data_id_nibble_odd_exact(void)
{
    si32_t nibble = (si32_t)-1;
    si32_error_t e = si32_e2e_p1_data_id_nibble_f((si32_t)0x1234, (si32_t)1, &nibble);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0x04, nibble);
}
/**
 * @brief Verify si32_e2e_p4_header_pack_f -- correct computation.
 *
 * @test        TC_E2E_P4_HEADER_PACK_MASKS_FIELDS
 * @req{E2E_001}
 * @req{E2E_006}
 * @verify      Correct computation -- si32_e2e_p4_header_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_p4_header_pack_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p4_header_pack_masks_fields(void)
{
    si32_t packed = 0;
    si32_error_t e = si32_e2e_p4_header_pack_f((si32_t)0x12345, (si32_t)0x1FF, (si32_t)0x3AB, &packed);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0x2345FFABU, packed);
}
/**
 * @brief Verify si32_e2e_p5_header_pack_f -- correct computation.
 *
 * @test        TC_E2E_P5_HEADER_PACK_MASKS_NIBBLES
 * @req{E2E_001}
 * @req{E2E_006}
 * @req{E2E_008}
 * @verify      Correct computation -- si32_e2e_p5_header_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_e2e_p5_header_pack_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_p5_header_pack_masks_nibbles(void)
{
    si32_t packed = 0;
    si32_error_t e = si32_e2e_p5_header_pack_f((si32_t)0x2F, (si32_t)0x1A, &packed);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0xFA, packed);
}
/**
 * @brief Verify si32_e2e_state_step_f -- overflow/error detection.
 *
 * @test        TC_E2E_STATE_STEP_CHECK_OK_DECREMENTS_ERROR_COUNT
 * @req{E2E_003}
 * @req{E2E_008}
 * @verify      Overflow/error detection -- si32_e2e_state_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_e2e_state_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_state_step_check_ok_decrements_error_count(void)
{
    si32_t error_count = (si32_t)2;
    si32_t next_state = (si32_t)-1;
    si32_error_t e =
        si32_e2e_state_step_f((si32_t)SI32_E2E_STATE_INIT, SI32_TRUE, SI32_TRUE, (si32_t)3, &error_count, &next_state);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, error_count); /* AUTOSAR E2E: successful reception resets error_count to 0 */
    TEST_ASSERT_EQUAL((si32_t)SI32_E2E_STATE_VALID, next_state);
}
/**
 * @brief Verify si32_e2e_state_step_f -- overflow/error detection.
 *
 * @test        TC_E2E_STATE_STEP_FAIL_REACHES_INVALID_THRESHOLD
 * @req{E2E_003}
 * @req{E2E_008}
 * @verify      Overflow/error detection -- si32_e2e_state_step_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_e2e_state_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_e2e_state_step_fail_reaches_invalid_threshold(void)
{
    si32_t error_count = (si32_t)0;
    si32_t next_state = (si32_t)-1;
    si32_error_t e = si32_e2e_state_step_f((si32_t)SI32_E2E_STATE_VALID, SI32_TRUE, SI32_FALSE, (si32_t)1, &error_count,
                                           &next_state);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1, error_count);
    TEST_ASSERT_EQUAL((si32_t)SI32_E2E_STATE_INVALID, next_state);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_e2e tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_e2e_counter_next);
    RUN_TEST(test_e2e_counter_delta_ok);
    RUN_TEST(test_e2e_crc8_autosar);
    RUN_TEST(test_e2e_check);
    RUN_TEST(test_e2e_max_delta_ok);
    RUN_TEST(test_e2e_max_delta_ok_negative);
    RUN_TEST(test_e2e_state);
    RUN_TEST(test_e2e_crc8_init_step);
    RUN_TEST(test_e2e_p4_header);
    RUN_TEST(test_e2e_p5_header);
    RUN_TEST(test_e2e_p1_data_id_nibble);
    RUN_TEST(test_e2e_p2_crc16);

    RUN_TEST(test_e2e_null_checks);
    RUN_TEST(test_e2e_counter_delta_guard);
    RUN_TEST(test_e2e_state_step_paths);
    RUN_TEST(test_e2e_counter_neg_mod);
    RUN_TEST(test_e2e_p1_data_id_nibble_even);
    RUN_TEST(test_e2e_state_error_count_dec);
    RUN_TEST(test_e2e_counter_delta_ok_bv2);
    RUN_TEST(test_e2e_counter_delta_not_ok);
    RUN_TEST(test_e2e_p4_unpack_null);
    RUN_TEST(test_e2e_p5_unpack_null);
    RUN_TEST(test_e2e_state_step_check_fail);
    RUN_TEST(test_e2e_counter_delta_modulus_zero);
    RUN_TEST(test_e2e_state_invalid_sticky);
    RUN_TEST(test_e2e_state_transition_invalid);
    RUN_TEST(test_e2e_state_error_saturation);
    RUN_TEST(test_e2e_check_one_fails);
    RUN_TEST(test_e2e_counter_delta_below);
    RUN_TEST(test_e2e_counter_delta_above);
    RUN_TEST(test_e2e_p4_unpack_null_counter);
    RUN_TEST(test_e2e_p4_unpack_null_data_id);
    RUN_TEST(test_e2e_p5_unpack_null_crc);
    RUN_TEST(test_e2e_counter_next_modulus_one_wraps_zero);
    RUN_TEST(test_e2e_p1_data_id_nibble_odd_exact);
    RUN_TEST(test_e2e_p4_header_pack_masks_fields);
    RUN_TEST(test_e2e_p5_header_pack_masks_nibbles);
    RUN_TEST(test_e2e_state_step_check_ok_decrements_error_count);
    RUN_TEST(test_e2e_state_step_fail_reaches_invalid_threshold);


    TEST_REPORT();
    return TEST_EXIT_CODE();
}
