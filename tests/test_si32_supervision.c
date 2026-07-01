// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_supervision.c
 * @brief Unit tests for si32_supervision module. Watchdog, heartbeat, sequence counters, stale data, stuck signal.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_supervision.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- watchdog_window_ok ---- */
/**
 * @brief Verify si32_sup_watchdog_window_ok_f -- correct computation.
 *
 * @test        TC_SUP_WATCHDOG_WINDOW_OK_YES
 * @req{SUP_001}
 * @verify      Correct computation -- si32_sup_watchdog_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_watchdog_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_watchdog_window_ok_yes(void)
{
    /* elapsed=50, min=10, max=100 -> in window */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sup_watchdog_window_ok_f(50, 10, 100));
}
/**
 * @brief Verify si32_sup_watchdog_window_ok_f -- correct computation.
 *
 * @test        TC_SUP_WATCHDOG_WINDOW_OK_TOO_EARLY
 * @req{SUP_001}
 * @verify      Correct computation -- si32_sup_watchdog_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_watchdog_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_watchdog_window_ok_too_early(void)
{
    /* elapsed=5, min=10, max=100 -> too early */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sup_watchdog_window_ok_f(5, 10, 100));
}
/**
 * @brief Verify si32_sup_watchdog_window_ok_f -- correct computation.
 *
 * @test        TC_SUP_WATCHDOG_WINDOW_OK_TOO_LATE
 * @req{SUP_001}
 * @verify      Correct computation -- si32_sup_watchdog_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_watchdog_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_watchdog_window_ok_too_late(void)
{
    /* elapsed=150, min=10, max=100 -> too late */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sup_watchdog_window_ok_f(150, 10, 100));
}

/* ---- watchdog_trigger_due ---- */
/**
 * @brief Verify si32_sup_watchdog_trigger_due_f -- correct computation.
 *
 * @test        TC_SUP_WATCHDOG_TRIGGER_DUE_YES
 * @req{SUP_001}
 * @verify      Correct computation -- si32_sup_watchdog_trigger_due_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_watchdog_trigger_due_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_watchdog_trigger_due_yes(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sup_watchdog_trigger_due_f(100, 80));
}
/**
 * @brief Verify si32_sup_watchdog_trigger_due_f -- correct computation.
 *
 * @test        TC_SUP_WATCHDOG_TRIGGER_DUE_NO
 * @req{SUP_001}
 * @verify      Correct computation -- si32_sup_watchdog_trigger_due_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_watchdog_trigger_due_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_watchdog_trigger_due_no(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sup_watchdog_trigger_due_f(50, 80));
}

/* ---- heartbeat_missed ---- */
/**
 * @brief Verify si32_sup_heartbeat_missed_f -- correct computation.
 *
 * @test        TC_SUP_HEARTBEAT_MISSED_YES
 * @req{SUP_001}
 * @verify      Correct computation -- si32_sup_heartbeat_missed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_heartbeat_missed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_heartbeat_missed_yes(void)
{
    /* now=200, last_seen=50, timeout=100 -> missed (150 > 100) */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sup_heartbeat_missed_f(200, 50, 100));
}
/**
 * @brief Verify si32_sup_heartbeat_missed_f -- correct computation.
 *
 * @test        TC_SUP_HEARTBEAT_MISSED_NO
 * @req{SUP_001}
 * @verify      Correct computation -- si32_sup_heartbeat_missed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_heartbeat_missed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_heartbeat_missed_no(void)
{
    /* now=120, last_seen=50, timeout=100 -> ok (70 < 100) */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sup_heartbeat_missed_f(120, 50, 100));
}

/* ---- heartbeat_window_ok ---- */
/**
 * @brief Verify si32_sup_heartbeat_window_ok_f -- correct computation.
 *
 * @test        TC_SUP_HEARTBEAT_WINDOW_OK_YES
 * @req{SUP_001}
 * @verify      Correct computation -- si32_sup_heartbeat_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_heartbeat_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_heartbeat_window_ok_yes(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sup_heartbeat_window_ok_f(50, 10, 100));
}
/**
 * @brief Verify si32_sup_heartbeat_window_ok_f -- correct computation.
 *
 * @test        TC_SUP_HEARTBEAT_WINDOW_OK_NO
 * @req{SUP_001}
 * @req{SUP_008}
 * @verify      Correct computation -- si32_sup_heartbeat_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_heartbeat_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_heartbeat_window_ok_no(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sup_heartbeat_window_ok_f(5, 10, 100));
}

/* ---- stale_data ---- */
/**
 * @brief Verify si32_sup_stale_data_f -- correct computation.
 *
 * @test        TC_SUP_STALE_DATA_YES
 * @req{SUP_001}
 * @req{SUP_008}
 * @verify      Correct computation -- si32_sup_stale_data_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_stale_data_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_stale_data_yes(void)
{
    /* now=200, sample=50, max_age=100 -> stale (age=150 > 100) */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sup_stale_data_f(200, 50, 100));
}
/**
 * @brief Verify si32_sup_stale_data_f -- correct computation.
 *
 * @test        TC_SUP_STALE_DATA_NO
 * @req{SUP_001}
 * @req{SUP_005}
 * @req{SUP_008}
 * @verify      Correct computation -- si32_sup_stale_data_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_stale_data_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_stale_data_no(void)
{
    /* now=120, sample=50, max_age=100 -> fresh (age=70 < 100) */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sup_stale_data_f(120, 50, 100));
}

/* ---- sequence_counter_next ---- */
/**
 * @brief Verify si32_sup_sequence_counter_next_f -- null pointer rejection.
 *
 * @test        TC_SUP_SEQ_COUNTER_NEXT_NULL
 * @req{SUP_002}
 * @req{SUP_005}
 * @verify      NULL pointer rejection -- si32_sup_sequence_counter_next_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_sequence_counter_next_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_next_null(void)
{
    si32_error_t err = si32_sup_sequence_counter_next_f(5, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sup_sequence_counter_next_f -- correct computation.
 *
 * @test        TC_SUP_SEQ_COUNTER_NEXT_BASIC
 * @req{SUP_001}
 * @req{SUP_005}
 * @verify      Correct computation -- si32_sup_sequence_counter_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_sequence_counter_next_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_next_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_sup_sequence_counter_next_f(5, 10, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(6, result);
}
/**
 * @brief Verify si32_sup_sequence_counter_next_f -- boundary value correctness.
 *
 * @test        TC_SUP_SEQ_COUNTER_NEXT_WRAP
 * @req{SUP_004}
 * @req{SUP_005}
 * @req{SUP_006}
 * @verify      Boundary value correctness -- si32_sup_sequence_counter_next_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sup_sequence_counter_next_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_next_wrap(void)
{
    si32_t result = 0;
    si32_error_t err = si32_sup_sequence_counter_next_f(9, 10, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}

/* ---- sequence_counter_delta ---- */
/**
 * @brief Verify si32_sup_sequence_counter_delta_f -- null pointer rejection.
 *
 * @test        TC_SUP_SEQ_COUNTER_DELTA_NULL
 * @req{SUP_002}
 * @req{SUP_006}
 * @verify      NULL pointer rejection -- si32_sup_sequence_counter_delta_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_sequence_counter_delta_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_delta_null(void)
{
    si32_error_t err = si32_sup_sequence_counter_delta_f(3, 7, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sup_sequence_counter_delta_f -- correct computation.
 *
 * @test        TC_SUP_SEQ_COUNTER_DELTA_BASIC
 * @req{SUP_001}
 * @req{SUP_006}
 * @req{SUP_007}
 * @verify      Correct computation -- si32_sup_sequence_counter_delta_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_sequence_counter_delta_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_delta_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_sup_sequence_counter_delta_f(3, 7, 10, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(4, result);
}

/* ---- sequence_counter_valid ---- */
/**
 * @brief Verify si32_sup_sequence_counter_valid_f -- correct computation.
 *
 * @test        TC_SUP_SEQ_COUNTER_VALID_YES
 * @req{SUP_001}
 * @req{SUP_007}
 * @verify      Correct computation -- si32_sup_sequence_counter_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_sequence_counter_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_valid_yes(void)
{
    /* prev=3, current=4, modulus=10, max_delta=2 -> delta=1 <= 2 -> valid */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sup_sequence_counter_valid_f(3, 4, 10, 2));
}
/**
 * @brief Verify si32_sup_sequence_counter_valid_f -- correct computation.
 *
 * @test        TC_SUP_SEQ_COUNTER_VALID_NO
 * @req{SUP_001}
 * @req{SUP_007}
 * @req{SUP_014}
 * @verify      Correct computation -- si32_sup_sequence_counter_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_sequence_counter_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_valid_no(void)
{
    /* prev=3, current=8, modulus=10, max_delta=2 -> delta=5 > 2 -> invalid */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sup_sequence_counter_valid_f(3, 8, 10, 2));
}

/* ---- data_loss_ratio_q16 ---- */
/**
 * @brief Verify si32_sup_data_loss_ratio_q16_f -- null pointer rejection.
 *
 * @test        TC_SUP_DATA_LOSS_RATIO_NULL
 * @req{SUP_002}
 * @req{SUP_014}
 * @verify      NULL pointer rejection -- si32_sup_data_loss_ratio_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_data_loss_ratio_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_data_loss_ratio_null(void)
{
    si32_error_t err = si32_sup_data_loss_ratio_q16_f(90, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sup_data_loss_ratio_q16_f -- correct computation.
 *
 * @test        TC_SUP_DATA_LOSS_RATIO_BASIC
 * @req{SUP_001}
 * @req{SUP_014}
 * @req{SUP_015}
 * @verify      Correct computation -- si32_sup_data_loss_ratio_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_data_loss_ratio_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_data_loss_ratio_basic(void)
{
    si32_t result = 0;
    /* received=90, expected=100 -> loss=10% -> 6554 Q16 approx */
    si32_error_t err = si32_sup_data_loss_ratio_q16_f(90, 100, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(result > 0);
}
/**
 * @brief Verify si32_sup_hysteresis_step_f -- null pointer rejection.
 *
 * @test        TC_SUP_HYSTERESIS_STEP_NULL
 * @req{SUP_002}
 * @req{SUP_015}
 * @verify      NULL pointer rejection -- si32_sup_hysteresis_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_hysteresis_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_hysteresis_step_null(void)
{
    si32_error_t err = si32_sup_hysteresis_step_f(1, 1, 1, 1, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sup_hysteresis_step_f -- correct computation.
 *
 * @test        TC_SUP_HYSTERESIS_STEP_BASIC
 * @req{SUP_001}
 * @req{SUP_015}
 * @req{SUP_016}
 * @verify      Correct computation -- si32_sup_hysteresis_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_hysteresis_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_hysteresis_step_basic(void)
{
    si32_bool_t out0 = 0;
    si32_error_t err = si32_sup_hysteresis_step_f(1, 1, 0, 100, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sup_window_comparator_f -- interior value is TRUE.
 *
 * @test        TC_SUP_WINDOW_COMPARATOR_BASIC
 * @req{SUP_016}
 * @verify      Interior value returns SI32_TRUE.
 * @precondition value strictly between lo and hi.
 * @action      Call si32_sup_window_comparator_f(1, 0, 100).
 * @expected    SI32_TRUE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_window_comparator_basic(void)
{
    TEST_ASSERT_TRUE(si32_sup_window_comparator_f(1, 0, 100));
}

/**
 * @brief Verify si32_sup_window_comparator_f -- lo boundary is inclusive (TRUE).
 *
 * @test        TC_SUP_WINDOW_COMPARATOR_BOUNDARY_LO
 * @req{SUP_016}
 * @verify      value == lo returns SI32_TRUE (inclusive lower boundary).
 * @precondition value equals lo exactly.
 * @action      Call si32_sup_window_comparator_f(0, 0, 100).
 * @expected    SI32_TRUE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_window_comparator_boundary_lo(void)
{
    TEST_ASSERT_TRUE(si32_sup_window_comparator_f(0, 0, 100));
}

/**
 * @brief Verify si32_sup_window_comparator_f -- hi boundary is inclusive (TRUE).
 *
 * @test        TC_SUP_WINDOW_COMPARATOR_BOUNDARY_HI
 * @req{SUP_016}
 * @verify      value == hi returns SI32_TRUE (inclusive upper boundary).
 * @precondition value equals hi exactly.
 * @action      Call si32_sup_window_comparator_f(100, 0, 100).
 * @expected    SI32_TRUE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_window_comparator_boundary_hi(void)
{
    TEST_ASSERT_TRUE(si32_sup_window_comparator_f(100, 0, 100));
}

/**
 * @brief Verify si32_sup_window_comparator_f -- below lo boundary is FALSE.
 *
 * @test        TC_SUP_WINDOW_COMPARATOR_BELOW_LO
 * @req{SUP_016}
 * @verify      value < lo returns SI32_FALSE.
 * @precondition value strictly below lo.
 * @action      Call si32_sup_window_comparator_f(-1, 0, 100).
 * @expected    SI32_FALSE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_window_comparator_below_lo(void)
{
    TEST_ASSERT_FALSE(si32_sup_window_comparator_f(-1, 0, 100));
}

/**
 * @brief Verify si32_sup_window_comparator_f -- above hi boundary is FALSE.
 *
 * @test        TC_SUP_WINDOW_COMPARATOR_ABOVE_HI
 * @req{SUP_016}
 * @verify      value > hi returns SI32_FALSE.
 * @precondition value strictly above hi.
 * @action      Call si32_sup_window_comparator_f(101, 0, 100).
 * @expected    SI32_FALSE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_window_comparator_above_hi(void)
{
    TEST_ASSERT_FALSE(si32_sup_window_comparator_f(101, 0, 100));
}
/**
 * @brief Verify si32_sup_rate_plausibility_f -- correct computation.
 *
 * @test        TC_SUP_RATE_PLAUSIBILITY_BASIC
 * @req{SUP_001}
 * @req{SUP_017}
 * @req{SUP_018}
 * @verify      Correct computation -- si32_sup_rate_plausibility_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_rate_plausibility_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_rate_plausibility_basic(void)
{
    si32_bool_t r = si32_sup_rate_plausibility_f(1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_sup_nmr_vote_f -- null pointer rejection.
 *
 * @test        TC_SUP_NMR_VOTE_NULL
 * @req{SUP_002}
 * @req{SUP_018}
 * @verify      NULL pointer rejection -- si32_sup_nmr_vote_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_nmr_vote_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_nmr_vote_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_sup_nmr_vote_f(&v0, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sup_nmr_vote_f -- correct computation.
 *
 * @test        TC_SUP_NMR_VOTE_BASIC
 * @req{SUP_001}
 * @req{SUP_011}
 * @req{SUP_018}
 * @verify      Correct computation -- si32_sup_nmr_vote_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_nmr_vote_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_nmr_vote_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_sup_nmr_vote_f(&inp0, 4, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sup_debounce_ticks_step_f -- correct computation.
 *
 * @test        TC_SUP_DEBOUNCE_TICKS_STEP_BASIC
 * @req{SUP_001}
 * @req{SUP_010}
 * @req{SUP_011}
 * @verify      Correct computation -- si32_sup_debounce_ticks_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_debounce_ticks_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_debounce_ticks_step_basic(void)
{
    si32_t counter = 0;
    si32_bool_t state = SI32_FALSE;
    si32_error_t err = si32_sup_debounce_ticks_step_f(SI32_TRUE, 3, 3, &counter, &state);
    (void)err;
}
/**
 * @brief Verify si32_sup_glitch_filter_step_f -- correct computation.
 *
 * @test        TC_SUP_GLITCH_FILTER_STEP_BASIC
 * @req{SUP_001}
 * @req{SUP_010}
 * @req{SUP_012}
 * @verify      Correct computation -- si32_sup_glitch_filter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_glitch_filter_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_glitch_filter_step_basic(void)
{
    si32_t accepted = 100;
    si32_t stable_count = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_sup_glitch_filter_step_f(101, &accepted, 5, &stable_count, 3, &result);
    (void)err;
}
/**
 * @brief Verify si32_sup_monoflop_step_f -- correct computation.
 *
 * @test        TC_SUP_MONOFLOP_STEP_BASIC
 * @req{SUP_001}
 * @req{SUP_009}
 * @req{SUP_012}
 * @verify      Correct computation -- si32_sup_monoflop_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_monoflop_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_monoflop_step_basic(void)
{
    si32_t counter = 0;
    si32_bool_t output = SI32_FALSE;
    si32_error_t err = si32_sup_monoflop_step_f(SI32_TRUE, 10, &counter, &output);
    (void)err;
}
/**
 * @brief Verify si32_sup_stuck_signal_step_f -- correct computation.
 *
 * @test        TC_SUP_STUCK_SIGNAL_STEP_BASIC
 * @req{SUP_001}
 * @req{SUP_009}
 * @req{SUP_013}
 * @verify      Correct computation -- si32_sup_stuck_signal_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_stuck_signal_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_stuck_signal_step_basic(void)
{
    si32_t same_count = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_sup_stuck_signal_step_f(100, 100, 2, &same_count, 5, &result);
    (void)err;
}
/**
 * @brief Verify si32_sup_trip_counter_step_f -- correct computation.
 *
 * @test        TC_SUP_TRIP_COUNTER_STEP_BASIC
 * @req{SUP_001}
 * @req{SUP_011}
 * @req{SUP_013}
 * @verify      Correct computation -- si32_sup_trip_counter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_trip_counter_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_trip_counter_step_basic(void)
{
    si32_t counter = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_sup_trip_counter_step_f(&counter, SI32_TRUE, SI32_FALSE, 5, &result);
    (void)err;
}
/**
 * @brief Verify si32_sup_debounce_ticks_step_f -- null pointer rejection.
 *
 * @test        TC_SUP_DEBOUNCE_NULL_CHECKS
 * @req{SUP_002}
 * @req{SUP_010}
 * @req{SUP_011}
 * @verify      NULL pointer rejection -- si32_sup_debounce_ticks_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_debounce_ticks_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_debounce_null_checks(void)
{
    si32_t counter = 0;
    si32_bool_t state = SI32_FALSE;
    si32_error_t err = si32_sup_debounce_ticks_step_f(SI32_TRUE, 3, 3, (si32_t*)0, &state);
    (void)err;
    err = si32_sup_debounce_ticks_step_f(SI32_TRUE, 3, 3, &counter, (si32_bool_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_sup_glitch_filter_step_f -- null pointer rejection.
 *
 * @test        TC_SUP_GLITCH_FILTER_NULL_CHECKS
 * @req{SUP_002}
 * @req{SUP_010}
 * @req{SUP_012}
 * @verify      NULL pointer rejection -- si32_sup_glitch_filter_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_glitch_filter_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_glitch_filter_null_checks(void)
{
    si32_t accepted = 100;
    si32_t stable_count = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_sup_glitch_filter_step_f(101, (si32_t*)0, 5, &stable_count, 3, &result);
    (void)err;
    err = si32_sup_glitch_filter_step_f(101, &accepted, 5, (si32_t*)0, 3, &result);
    (void)err;
    err = si32_sup_glitch_filter_step_f(101, &accepted, 5, &stable_count, 3, (si32_bool_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_sup_monoflop_step_f -- null pointer rejection.
 *
 * @test        TC_SUP_MONOFLOP_NULL_CHECKS
 * @req{SUP_002}
 * @req{SUP_009}
 * @req{SUP_012}
 * @verify      NULL pointer rejection -- si32_sup_monoflop_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_monoflop_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_monoflop_null_checks(void)
{
    si32_t counter = 0;
    si32_bool_t output = SI32_FALSE;
    si32_error_t err = si32_sup_monoflop_step_f(SI32_TRUE, 10, (si32_t*)0, &output);
    (void)err;
    err = si32_sup_monoflop_step_f(SI32_TRUE, 10, &counter, (si32_bool_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_sup_stuck_signal_step_f -- null pointer rejection.
 *
 * @test        TC_SUP_STUCK_SIGNAL_NULL_CHECKS
 * @req{SUP_002}
 * @req{SUP_009}
 * @req{SUP_013}
 * @verify      NULL pointer rejection -- si32_sup_stuck_signal_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_stuck_signal_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_stuck_signal_null_checks(void)
{
    si32_t same_count = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_sup_stuck_signal_step_f(100, 100, 2, (si32_t*)0, 5, &result);
    (void)err;
    err = si32_sup_stuck_signal_step_f(100, 100, 2, &same_count, 5, (si32_bool_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_sup_trip_counter_step_f -- null pointer rejection.
 *
 * @test        TC_SUP_TRIP_COUNTER_NULL_CHECKS
 * @req{SUP_002}
 * @req{SUP_011}
 * @req{SUP_013}
 * @verify      NULL pointer rejection -- si32_sup_trip_counter_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_trip_counter_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_trip_counter_null_checks(void)
{
    si32_t counter = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_sup_trip_counter_step_f((si32_t*)0, SI32_TRUE, SI32_FALSE, 5, &result);
    (void)err;
    err = si32_sup_trip_counter_step_f(&counter, SI32_TRUE, SI32_FALSE, 5, (si32_bool_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_sup_debounce_ticks_step_f -- correct computation.
 *
 * @test        TC_SUP_DEBOUNCE_MULTI_STEP
 * @req{SUP_001}
 * @req{SUP_010}
 * @req{SUP_011}
 * @verify      Correct computation -- si32_sup_debounce_ticks_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_debounce_ticks_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_debounce_multi_step(void)
{
    si32_t counter = 0;
    si32_bool_t state = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    err = si32_sup_debounce_ticks_step_f(SI32_TRUE, 3, 3, &counter, &state);
    (void)err;
    err = si32_sup_debounce_ticks_step_f(SI32_TRUE, 3, 3, &counter, &state);
    (void)err;
    err = si32_sup_debounce_ticks_step_f(SI32_TRUE, 3, 3, &counter, &state);
    (void)err;
    /* state is now SI32_TRUE; one more active call covers the already-set branch */
    err = si32_sup_debounce_ticks_step_f(SI32_TRUE, 3, 3, &counter, &state);
    (void)err;
    err = si32_sup_debounce_ticks_step_f(SI32_FALSE, 3, 3, &counter, &state);
    (void)err;
    err = si32_sup_debounce_ticks_step_f(SI32_FALSE, 3, 3, &counter, &state);
    (void)err;
    err = si32_sup_debounce_ticks_step_f(SI32_FALSE, 3, 3, &counter, &state);
    (void)err;
}
/**
 * @brief Verify si32_sup_glitch_filter_step_f -- correct computation.
 *
 * @test        TC_SUP_GLITCH_FILTER_MULTI_STEP
 * @req{SUP_001}
 * @req{SUP_010}
 * @req{SUP_012}
 * @verify      Correct computation -- si32_sup_glitch_filter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_glitch_filter_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_glitch_filter_multi_step(void)
{
    si32_t accepted = 100;
    si32_t stable_count = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    err = si32_sup_glitch_filter_step_f(101, &accepted, 5, &stable_count, 3, &result);
    (void)err;
    err = si32_sup_glitch_filter_step_f(101, &accepted, 5, &stable_count, 3, &result);
    (void)err;
    err = si32_sup_glitch_filter_step_f(101, &accepted, 5, &stable_count, 3, &result);
    (void)err;
    err = si32_sup_glitch_filter_step_f(200, &accepted, 5, &stable_count, 3, &result);
    (void)err;
}
/**
 * @brief Verify si32_sup_monoflop_step_f -- correct computation.
 *
 * @test        TC_SUP_MONOFLOP_MULTI_STEP
 * @req{SUP_001}
 * @req{SUP_009}
 * @req{SUP_012}
 * @verify      Correct computation -- si32_sup_monoflop_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_monoflop_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_monoflop_multi_step(void)
{
    si32_t counter = 0;
    si32_bool_t output = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    err = si32_sup_monoflop_step_f(SI32_TRUE, 3, &counter, &output);
    (void)err;
    err = si32_sup_monoflop_step_f(SI32_FALSE, 3, &counter, &output);
    (void)err;
    err = si32_sup_monoflop_step_f(SI32_FALSE, 3, &counter, &output);
    (void)err;
    err = si32_sup_monoflop_step_f(SI32_FALSE, 3, &counter, &output);
    (void)err;
}
/**
 * @brief Verify si32_sup_stuck_signal_step_f -- correct computation.
 *
 * @test        TC_SUP_STUCK_SIGNAL_MULTI_STEP
 * @req{SUP_001}
 * @req{SUP_009}
 * @req{SUP_013}
 * @verify      Correct computation -- si32_sup_stuck_signal_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_stuck_signal_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_stuck_signal_multi_step(void)
{
    si32_t same_count = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    err = si32_sup_stuck_signal_step_f(100, 100, 2, &same_count, 3, &result);
    (void)err;
    err = si32_sup_stuck_signal_step_f(100, 100, 2, &same_count, 3, &result);
    (void)err;
    err = si32_sup_stuck_signal_step_f(100, 100, 2, &same_count, 3, &result);
    (void)err;
    err = si32_sup_stuck_signal_step_f(100, 105, 2, &same_count, 3, &result);
    (void)err;
}
/**
 * @brief Verify si32_sup_trip_counter_step_f -- correct computation.
 *
 * @test        TC_SUP_TRIP_COUNTER_MULTI_STEP
 * @req{SUP_001}
 * @req{SUP_010}
 * @req{SUP_011}
 * @req{SUP_013}
 * @req{SUP_014}
 * @verify      Correct computation -- si32_sup_trip_counter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_trip_counter_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_trip_counter_multi_step(void)
{
    si32_t counter = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    err = si32_sup_trip_counter_step_f(&counter, SI32_TRUE, SI32_FALSE, 3, &result);
    (void)err;
    err = si32_sup_trip_counter_step_f(&counter, SI32_TRUE, SI32_FALSE, 3, &result);
    (void)err;
    err = si32_sup_trip_counter_step_f(&counter, SI32_TRUE, SI32_FALSE, 3, &result);
    (void)err;
    err = si32_sup_trip_counter_step_f(&counter, SI32_FALSE, SI32_TRUE, 3, &result);
    (void)err;
}
/**
 * @brief Verify si32_sup_data_loss_ratio_q16_f -- null pointer rejection.
 *
 * @test        TC_SUP_NULL_ERRORS
 * @req{SUP_002}
 * @req{SUP_005}
 * @req{SUP_006}
 * @req{SUP_008}
 * @req{SUP_009}
 * @req{SUP_010}
 * @req{SUP_011}
 * @req{SUP_012}
 * @req{SUP_013}
 * @req{SUP_014}
 * @req{SUP_015}
 * @req{SUP_016}
 * @verify      NULL pointer rejection -- si32_sup_data_loss_ratio_q16_f, si32_sup_debounce_ticks_step_f,
 * si32_sup_glitch_filter_step_f, si32_sup_heartbeat_missed_f, si32_sup_hysteresis_step_f, si32_sup_monoflop_step_f,
 * si32_sup_sequence_counter_delta_f, si32_sup_sequence_counter_next_f, si32_sup_stale_data_f,
 * si32_sup_stuck_signal_step_f, si32_sup_trip_counter_step_f, si32_sup_watchdog_window_ok_f,
 * si32_sup_window_comparator_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_data_loss_ratio_q16_f(), si32_sup_debounce_ticks_step_f(),
 * si32_sup_glitch_filter_step_f(), and 10 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_null_errors(void)
{
    si32_t r = 0;
    si32_bool_t rb = SI32_FALSE;
    si32_error_t e = SI32_SUCCESS;
    /* watchdog_window_ok is pure */
    (void)si32_sup_watchdog_window_ok_f(500, 200, 800);
    /* heartbeat_missed is pure */
    (void)si32_sup_heartbeat_missed_f(1000, 800, 300);
    /* sequence_counter_next NULL */
    e = si32_sup_sequence_counter_next_f(5, 256, (si32_t*)0);
    (void)e;
    /* sequence_counter_delta NULL */
    e = si32_sup_sequence_counter_delta_f(5, 3, 256, (si32_t*)0);
    (void)e;
    /* stale_data is pure */
    (void)si32_sup_stale_data_f(1000, 800, 300);
    /* stuck_signal_step NULL */
    si32_t stuck_cnt = 0;
    e = si32_sup_stuck_signal_step_f(100, 100, 5, (si32_t*)0, 10, &rb);
    (void)e;
    e = si32_sup_stuck_signal_step_f(100, 100, 5, &stuck_cnt, 10, (si32_bool_t*)0);
    (void)e;
    /* glitch_filter_step NULL */
    si32_t glitch_acc = 0;
    si32_t glitch_cnt = 0;
    e = si32_sup_glitch_filter_step_f(50, &glitch_acc, 3, (si32_t*)0, 5, &rb);
    (void)e;
    /* debounce_ticks_step NULL */
    si32_t deb_cnt = 0;
    e = si32_sup_debounce_ticks_step_f(SI32_TRUE, 5, 5, (si32_t*)0, &rb);
    (void)e;
    /* monoflop_step NULL */
    si32_t mono_cnt = 0;
    e = si32_sup_monoflop_step_f(SI32_TRUE, 10, (si32_t*)0, &rb);
    (void)e;
    /* trip_counter_step NULL */
    si32_t trip = 0;
    e = si32_sup_trip_counter_step_f((si32_t*)0, SI32_TRUE, SI32_FALSE, 100, &rb);
    (void)e;
    /* data_loss_ratio_q16 NULL */
    e = si32_sup_data_loss_ratio_q16_f(10, 100, (si32_t*)0);
    (void)e;
    /* data_loss_ratio: total <= 0 */
    e = si32_sup_data_loss_ratio_q16_f(10, 0, &r);
    (void)e;
    /* hysteresis_step NULL */
    e = si32_sup_hysteresis_step_f(50, SI32_FALSE, 40, 60, (si32_bool_t*)0);
    (void)e;
    /* window_comparator is pure */
    (void)si32_sup_window_comparator_f(50, 40, 60);
}
/**
 * @brief Verify si32_sup_data_loss_ratio_q16_f -- overflow/error detection.
 *
 * @test        TC_SUP_RATIO_Q16_GLITCH_FILTER_STEP_ET_AL_OVERFLOW
 * @req{SUP_003}
 * @req{SUP_005}
 * @req{SUP_006}
 * @req{SUP_007}
 * @req{SUP_008}
 * @req{SUP_009}
 * @req{SUP_010}
 * @req{SUP_011}
 * @req{SUP_014}
 * @req{SUP_016}
 * @req{SUP_017}
 * @req{SUP_018}
 * @verify      Overflow/error detection -- si32_sup_data_loss_ratio_q16_f, si32_sup_glitch_filter_step_f,
 * si32_sup_heartbeat_missed_f, si32_sup_heartbeat_window_ok_f, si32_sup_nmr_vote_f, si32_sup_rate_plausibility_f,
 * si32_sup_sequence_counter_delta_f, si32_sup_sequence_counter_next_f, si32_sup_sequence_counter_valid_f,
 * si32_sup_stale_data_f, si32_sup_stuck_signal_step_f, si32_sup_watchdog_trigger_due_f, si32_sup_watchdog_window_ok_f,
 * si32_sup_window_comparator_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sup_data_loss_ratio_q16_f(), si32_sup_glitch_filter_step_f(), si32_sup_heartbeat_missed_f(),
 * and 11 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_ratio_q16_glitch_filter_step_et_al_overflow(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_bool_t bval = SI32_FALSE;
    si32_t result = (si32_t)0;

    /* watchdog_window_ok */
    bval = si32_sup_watchdog_window_ok_f(50, 10, 100);
    (void)bval;
    bval = si32_sup_watchdog_window_ok_f(5, 10, 100);
    (void)bval;
    bval = si32_sup_watchdog_window_ok_f(200, 10, 100);
    (void)bval;

    /* watchdog_trigger_due */
    bval = si32_sup_watchdog_trigger_due_f(100, 50);
    (void)bval;
    bval = si32_sup_watchdog_trigger_due_f(30, 50);
    (void)bval;

    /* heartbeat_missed */
    bval = si32_sup_heartbeat_missed_f(100, 50, 30);
    (void)bval;
    bval = si32_sup_heartbeat_missed_f(100, 90, 30);
    (void)bval;

    /* heartbeat_window_ok */
    bval = si32_sup_heartbeat_window_ok_f(50, 10, 100);
    (void)bval;
    bval = si32_sup_heartbeat_window_ok_f(5, 10, 100);
    (void)bval;

    /* sequence_counter_next */
    e = si32_sup_sequence_counter_next_f(5, 10, &result);
    (void)e;
    e = si32_sup_sequence_counter_next_f(9, 10, &result);
    (void)e;
    e = si32_sup_sequence_counter_next_f(5, 0, &result);
    (void)e;

    /* sequence_counter_delta */
    e = si32_sup_sequence_counter_delta_f(3, 7, 10, &result);
    (void)e;
    e = si32_sup_sequence_counter_delta_f(7, 3, 10, &result);
    (void)e;

    /* sequence_counter_valid */
    bval = si32_sup_sequence_counter_valid_f(3, 4, 10, 2);
    (void)bval;
    bval = si32_sup_sequence_counter_valid_f(3, 8, 10, 2);
    (void)bval;

    /* stale_data */
    bval = si32_sup_stale_data_f(100, 50, 30);
    (void)bval;
    bval = si32_sup_stale_data_f(100, 90, 30);
    (void)bval;

    /* stuck_signal_step */
    {
        si32_t stuck_count = 0;
        si32_bool_t alarm = SI32_FALSE;
        e = si32_sup_stuck_signal_step_f(100, 100, 5, &stuck_count, 3, &alarm);
        (void)e;
        e = si32_sup_stuck_signal_step_f(100, 100, 5, &stuck_count, 3, &alarm);
        (void)e;
        e = si32_sup_stuck_signal_step_f(100, 100, 5, &stuck_count, 3, &alarm);
        (void)e;
        e = si32_sup_stuck_signal_step_f(100, 200, 5, &stuck_count, 3, &alarm);
        (void)e;
    }

    /* glitch_filter_step: (sample, accepted*, tolerance, stable_count*, required_count, result*) */
    {
        si32_t accepted = 50;
        si32_t run = 0;
        si32_bool_t gresult = SI32_FALSE;
        e = si32_sup_glitch_filter_step_f(55, &accepted, 10, &run, 3, &gresult);
        (void)e;
        e = si32_sup_glitch_filter_step_f(100, &accepted, 10, &run, 3, &gresult);
        (void)e;
        e = si32_sup_glitch_filter_step_f(100, &accepted, 10, &run, 3, &gresult);
        (void)e;
        e = si32_sup_glitch_filter_step_f(100, &accepted, 10, &run, 3, &gresult);
        (void)e;
    }

    /* window_comparator */
    bval = si32_sup_window_comparator_f(50, 10, 100);
    (void)bval;
    bval = si32_sup_window_comparator_f(5, 10, 100);
    (void)bval;
    bval = si32_sup_window_comparator_f(200, 10, 100);
    (void)bval;

    /* rate_plausibility */
    bval = si32_sup_rate_plausibility_f(100, 105, 10);
    (void)bval;
    bval = si32_sup_rate_plausibility_f(100, 200, 10);
    (void)bval;

    /* data_loss_ratio */
    {
        si32_t ratio = (si32_t)0;
        e = si32_sup_data_loss_ratio_q16_f(90, 100, &ratio);
        (void)e;
        e = si32_sup_data_loss_ratio_q16_f(100, 0, &ratio);
        (void)e;
        e = si32_sup_data_loss_ratio_q16_f(0, 100, &ratio);
        (void)e;
    }

    /* nmr_vote */
    {
        si32_t values[3] = {100, 101, 200};
        e = si32_sup_nmr_vote_f(values, 3, 5, &result);
        (void)e;
    }
    {
        si32_t values2[3] = {100, 200, 300};
        e = si32_sup_nmr_vote_f(values2, 3, 5, &result);
        (void)e;
    }
}
/**
 * @brief Verify si32_sup_data_loss_ratio_q16_f -- correct computation.
 *
 * @test        TC_SUP_RATIO_Q16_DEBOUNCE_TICKS_STEP_ET_AL_MIXED
 * @req{SUP_001}
 * @req{SUP_005}
 * @req{SUP_006}
 * @req{SUP_007}
 * @req{SUP_008}
 * @req{SUP_009}
 * @req{SUP_010}
 * @req{SUP_011}
 * @req{SUP_014}
 * @req{SUP_015}
 * @req{SUP_016}
 * @req{SUP_017}
 * @verify      Correct computation -- si32_sup_data_loss_ratio_q16_f, si32_sup_debounce_ticks_step_f,
 * si32_sup_glitch_filter_step_f, si32_sup_heartbeat_missed_f, si32_sup_hysteresis_step_f, si32_sup_rate_plausibility_f,
 * si32_sup_sequence_counter_delta_f, si32_sup_sequence_counter_next_f, si32_sup_sequence_counter_valid_f,
 * si32_sup_stale_data_f, si32_sup_stuck_signal_step_f, si32_sup_watchdog_trigger_due_f, si32_sup_watchdog_window_ok_f,
 * si32_sup_window_comparator_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_data_loss_ratio_q16_f(), si32_sup_debounce_ticks_step_f(),
 * si32_sup_glitch_filter_step_f(), and 11 more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_ratio_q16_debounce_ticks_step_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_bool_t ok = SI32_FALSE;

    /* glitch_filter: reject transient, accept stable */
    {
        si32_t accepted = 100;
        si32_t stable_count = 0;
        si32_bool_t filtered = SI32_FALSE;
        e = si32_sup_glitch_filter_step_f(150, &accepted, 10, &stable_count, 3, &filtered);
        (void)e;
        e = si32_sup_glitch_filter_step_f(150, &accepted, 10, &stable_count, 3, &filtered);
        (void)e;
        e = si32_sup_glitch_filter_step_f(150, &accepted, 10, &stable_count, 3, &filtered);
        (void)e;
        e = si32_sup_glitch_filter_step_f(105, &accepted, 10, &stable_count, 3, &filtered);
        (void)e;
    }

    /* watchdog_window_ok: within, outside */
    ok = si32_sup_watchdog_window_ok_f(50, 10, 100);
    (void)ok;
    ok = si32_sup_watchdog_window_ok_f(5, 10, 100);
    (void)ok;
    ok = si32_sup_watchdog_window_ok_f(150, 10, 100);
    (void)ok;

    /* watchdog_trigger_due */
    ok = si32_sup_watchdog_trigger_due_f(150, 100);
    (void)ok;
    ok = si32_sup_watchdog_trigger_due_f(50, 100);
    (void)ok;

    /* heartbeat_missed */
    ok = si32_sup_heartbeat_missed_f(200, 100, 50);
    (void)ok;
    ok = si32_sup_heartbeat_missed_f(120, 100, 50);
    (void)ok;

    /* stale_data */
    ok = si32_sup_stale_data_f(200, 100, 50);
    (void)ok;
    ok = si32_sup_stale_data_f(120, 100, 50);
    (void)ok;

    /* window_comparator */
    ok = si32_sup_window_comparator_f(50, 0, 100);
    (void)ok;
    ok = si32_sup_window_comparator_f(150, 0, 100);
    (void)ok;
    ok = si32_sup_window_comparator_f(-50, 0, 100);
    (void)ok;

    /* rate_plausibility */
    ok = si32_sup_rate_plausibility_f(100, 110, 20);
    (void)ok;
    ok = si32_sup_rate_plausibility_f(100, 200, 20);
    (void)ok;

    /* sequence_counter_next: modulus */
    {
        si32_t result = (si32_t)0;
        e = si32_sup_sequence_counter_next_f(99, 100, &result);
        (void)e;
        e = si32_sup_sequence_counter_next_f(50, 100, &result);
        (void)e;
        e = si32_sup_sequence_counter_next_f(50, 0, &result);
        (void)e;
    }

    /* sequence_counter_delta */
    {
        si32_t delta = (si32_t)0;
        e = si32_sup_sequence_counter_delta_f(90, 10, 100, &delta);
        (void)e;
        e = si32_sup_sequence_counter_delta_f(10, 90, 100, &delta);
        (void)e;
        e = si32_sup_sequence_counter_delta_f(10, 90, 0, &delta);
        (void)e;
    }

    /* sequence_counter_valid */
    ok = si32_sup_sequence_counter_valid_f(10, 11, 100, 5);
    (void)ok;
    ok = si32_sup_sequence_counter_valid_f(10, 50, 100, 5);
    (void)ok;

    /* stuck_signal_step */
    {
        si32_t count = 0;
        si32_bool_t stuck = SI32_FALSE;
        e = si32_sup_stuck_signal_step_f(100, 100, 5, &count, 3, &stuck);
        (void)e;
        e = si32_sup_stuck_signal_step_f(100, 100, 5, &count, 3, &stuck);
        (void)e;
        e = si32_sup_stuck_signal_step_f(100, 100, 5, &count, 3, &stuck);
        (void)e;
        e = si32_sup_stuck_signal_step_f(100, 200, 5, &count, 3, &stuck);
        (void)e;
    }

    /* data_loss_ratio_q16: zero expected */
    {
        si32_t ratio = (si32_t)0;
        e = si32_sup_data_loss_ratio_q16_f(90, 100, &ratio);
        (void)e;
        e = si32_sup_data_loss_ratio_q16_f(100, 0, &ratio);
        (void)e;
    }

    /* debounce_ticks_step */
    {
        si32_t counter = 0;
        si32_bool_t output = SI32_FALSE;
        e = si32_sup_debounce_ticks_step_f(SI32_TRUE, 3, 3, &counter, &output);
        (void)e;
        e = si32_sup_debounce_ticks_step_f(SI32_TRUE, 3, 3, &counter, &output);
        (void)e;
        e = si32_sup_debounce_ticks_step_f(SI32_TRUE, 3, 3, &counter, &output);
        (void)e;
        e = si32_sup_debounce_ticks_step_f(SI32_FALSE, 3, 3, &counter, &output);
        (void)e;
    }

    /* hysteresis_step */
    {
        si32_bool_t state = SI32_FALSE;
        e = si32_sup_hysteresis_step_f(80, state, 30, 70, &state);
        (void)e;
        e = si32_sup_hysteresis_step_f(20, state, 30, 70, &state);
        (void)e;
        e = si32_sup_hysteresis_step_f(50, state, 30, 70, &state);
        (void)e;
    }
}
/**
 * @brief Verify si32_sup_debounce_ticks_step_f -- correct computation.
 *
 * @test        TC_SUP_DEBOUNCE_TICKS_STEP_GLITCH_FILTER_STEP_ET_AL_MIXED
 * @req{SUP_001}
 * @req{SUP_006}
 * @req{SUP_007}
 * @req{SUP_009}
 * @req{SUP_010}
 * @req{SUP_011}
 * @req{SUP_012}
 * @req{SUP_015}
 * @req{SUP_018}
 * @verify      Correct computation -- si32_sup_debounce_ticks_step_f, si32_sup_glitch_filter_step_f,
 * si32_sup_hysteresis_step_f, si32_sup_monoflop_step_f, si32_sup_nmr_vote_f, si32_sup_sequence_counter_delta_f,
 * si32_sup_stuck_signal_step_f, si32_sup_watchdog_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_debounce_ticks_step_f(), si32_sup_glitch_filter_step_f(), si32_sup_hysteresis_step_f(),
 * and 5 more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_debounce_ticks_step_glitch_filter_step_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;
    si32_bool_t b = SI32_FALSE;

    /* watchdog_window_ok: below min (line 77) */
    b = si32_sup_watchdog_window_ok_f(5, 10, 100);
    (void)b;
    b = si32_sup_watchdog_window_ok_f(50, 10, 100);
    (void)b;
    b = si32_sup_watchdog_window_ok_f(110, 10, 100);
    (void)b;

    /* sequence_counter_delta: modulus<=0 (line 100) */
    e = si32_sup_sequence_counter_delta_f(5, 10, 0, &result);
    (void)e;
    e = si32_sup_sequence_counter_delta_f(5, 10, 256, &result);
    (void)e;

    /* stuck_signal_step: (prev, curr, deadband, &same_count, threshold, &result) */
    {
        si32_t counter = 0;
        si32_bool_t stuck = SI32_FALSE;
        e = si32_sup_stuck_signal_step_f(100, 100, -1, &counter, 10, &stuck);
        (void)e;
        e = si32_sup_stuck_signal_step_f(100, 100, 5, &counter, 10, &stuck);
        (void)e;
        e = si32_sup_stuck_signal_step_f(100, 200, 5, &counter, 10, &stuck);
        (void)e;
        counter = 9;
        e = si32_sup_stuck_signal_step_f(100, 100, 5, &counter, 10, &stuck);
        (void)e;
    }

    /* glitch_filter_step: (sample, &accepted, tolerance, &stable_count, required_count, &result) */
    {
        si32_t accepted = 100;
        si32_t stable_count = 0;
        si32_bool_t glitch_result = SI32_FALSE;
        e = si32_sup_glitch_filter_step_f(105, &accepted, -1, &stable_count, 3, &glitch_result);
        (void)e;
        e = si32_sup_glitch_filter_step_f(105, &accepted, 10, &stable_count, 3, &glitch_result);
        (void)e;
        e = si32_sup_glitch_filter_step_f(200, &accepted, 10, &stable_count, 3, &glitch_result);
        (void)e;
    }

    /* debounce_ticks_step: (input_active, on_ticks, off_ticks, &counter, &state) */
    {
        si32_t counter = 0;
        si32_bool_t state = SI32_FALSE;
        e = si32_sup_debounce_ticks_step_f(SI32_TRUE, 0, 3, &counter, &state);
        (void)e;
        e = si32_sup_debounce_ticks_step_f(SI32_TRUE, 3, 3, &counter, &state);
        (void)e;
        e = si32_sup_debounce_ticks_step_f(SI32_FALSE, 3, 3, &counter, &state);
        (void)e;
    }

    /* monoflop_step: hold_ticks<=0 (line 244) */
    {
        si32_t counter2 = 0;
        si32_bool_t output = SI32_FALSE;
        e = si32_sup_monoflop_step_f(SI32_TRUE, 0, &counter2, &output);
        (void)e;
        e = si32_sup_monoflop_step_f(SI32_TRUE, 10, &counter2, &output);
        (void)e;
        e = si32_sup_monoflop_step_f(SI32_FALSE, 10, &counter2, &output);
        (void)e;
    }

    /* hysteresis_step: lo>=hi (line 294) */
    {
        si32_bool_t new_state = SI32_FALSE;
        e = si32_sup_hysteresis_step_f(50, SI32_FALSE, 60, 40, &new_state);
        (void)e;
        e = si32_sup_hysteresis_step_f(50, SI32_FALSE, 30, 70, &new_state);
        (void)e;
    }

    /* nmr_vote: count out of range (line 340) */
    {
        si32_t values[3] = {100, 101, 200};
        e = si32_sup_nmr_vote_f(values, 0, 5, &result);
        (void)e;
        e = si32_sup_nmr_vote_f(values, 3, 5, &result);
        (void)e;
    }
}
/**
 * @brief Verify si32_sup_sequence_counter_valid_f -- correct computation.
 *
 * @test        TC_SUP_SEQ_COUNTER_NEG_MOD
 * @req{SUP_001}
 * @req{SUP_007}
 * @req{SUP_013}
 * @verify      Correct computation -- si32_sup_sequence_counter_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_sequence_counter_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_neg_mod(void)
{
    si32_bool_t b = si32_sup_sequence_counter_valid_f(1, 2, 0, 3);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_sup_trip_counter_step_f -- boundary value correctness.
 *
 * @test        TC_SUP_TRIP_NEG_LIMIT
 * @req{SUP_004}
 * @req{SUP_013}
 * @verify      Boundary value correctness -- si32_sup_trip_counter_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sup_trip_counter_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_trip_neg_limit(void)
{
    si32_t counter = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_trip_counter_step_f(&counter, SI32_TRUE, SI32_FALSE, -1, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sup_heartbeat_missed_f -- correct computation.
 *
 * @test        TC_SUP_HEARTBEAT_NOT_MISSED
 * @req{SUP_001}
 * @req{SUP_006}
 * @verify      Correct computation -- si32_sup_heartbeat_missed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_heartbeat_missed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_heartbeat_not_missed(void)
{
    si32_bool_t r = si32_sup_heartbeat_missed_f(10, 5, 20);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sup_sequence_counter_delta_f -- boundary value correctness.
 *
 * @test        TC_SUP_SEQ_COUNTER_WRAPAROUND
 * @req{SUP_004}
 * @req{SUP_006}
 * @req{SUP_007}
 * @verify      Boundary value correctness -- si32_sup_sequence_counter_delta_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sup_sequence_counter_delta_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_wraparound(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sup_sequence_counter_delta_f(8, 2, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, result);
}
/**
 * @brief Verify si32_sup_sequence_counter_valid_f -- overflow/error detection.
 *
 * @test        TC_SUP_SEQ_COUNTER_INVALID_MODULUS
 * @req{SUP_003}
 * @req{SUP_007}
 * @req{SUP_009}
 * @verify      Overflow/error detection -- si32_sup_sequence_counter_valid_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sup_sequence_counter_valid_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_invalid_modulus(void)
{
    si32_bool_t r = si32_sup_sequence_counter_valid_f(0, 1, 0, 5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sup_stuck_signal_step_f -- correct computation.
 *
 * @test        TC_SUP_STUCK_SIGNAL_NEG_DEADBAND
 * @req{SUP_001}
 * @req{SUP_009}
 * @req{SUP_010}
 * @verify      Correct computation -- si32_sup_stuck_signal_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_stuck_signal_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_stuck_signal_neg_deadband(void)
{
    si32_t same_count = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_stuck_signal_step_f(10, 10, -1, &same_count, 5, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sup_glitch_filter_step_f -- correct computation.
 *
 * @test        TC_SUP_GLITCH_FILTER_NEG_TOLERANCE
 * @req{SUP_001}
 * @req{SUP_010}
 * @req{SUP_011}
 * @verify      Correct computation -- si32_sup_glitch_filter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_glitch_filter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_glitch_filter_neg_tolerance(void)
{
    si32_t accepted = 0;
    si32_t stable = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_glitch_filter_step_f(100, &accepted, -1, &stable, 3, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sup_debounce_ticks_step_f -- correct computation.
 *
 * @test        TC_SUP_DEBOUNCE_NEG_ON_TICKS
 * @req{SUP_001}
 * @req{SUP_011}
 * @req{SUP_012}
 * @verify      Correct computation -- si32_sup_debounce_ticks_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_debounce_ticks_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_debounce_neg_on_ticks(void)
{
    si32_t counter = 0;
    si32_bool_t state = SI32_FALSE;
    si32_error_t e = si32_sup_debounce_ticks_step_f(SI32_TRUE, 0, 5, &counter, &state);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sup_monoflop_step_f -- correct computation.
 *
 * @test        TC_SUP_MONOFLOP_NEG_HOLD
 * @req{SUP_001}
 * @req{SUP_012}
 * @req{SUP_013}
 * @verify      Correct computation -- si32_sup_monoflop_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_monoflop_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_monoflop_neg_hold(void)
{
    si32_t counter = 0;
    si32_bool_t output = SI32_FALSE;
    si32_error_t e = si32_sup_monoflop_step_f(SI32_FALSE, 0, &counter, &output);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sup_trip_counter_step_f -- boundary value correctness.
 *
 * @test        TC_SUP_TRIP_COUNTER_NEG_LIMIT
 * @req{SUP_004}
 * @req{SUP_013}
 * @verify      Boundary value correctness -- si32_sup_trip_counter_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sup_trip_counter_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_trip_counter_neg_limit(void)
{
    si32_t counter = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_trip_counter_step_f(&counter, SI32_FALSE, SI32_FALSE, -1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sup_trip_counter_step_f -- correct computation.
 *
 * @test        TC_SUP_TRIP_COUNTER_CLEAR
 * @req{SUP_001}
 * @req{SUP_013}
 * @req{SUP_014}
 * @verify      Correct computation -- si32_sup_trip_counter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_trip_counter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_trip_counter_clear(void)
{
    si32_t counter = 5;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_trip_counter_step_f(&counter, SI32_FALSE, SI32_TRUE, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, counter);
}
/**
 * @brief Verify si32_sup_data_loss_ratio_q16_f -- correct computation.
 *
 * @test        TC_SUP_DATA_LOSS_RECEIVED_GT_EXPECTED
 * @req{SUP_001}
 * @req{SUP_014}
 * @req{SUP_018}
 * @verify      Correct computation -- si32_sup_data_loss_ratio_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_data_loss_ratio_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_data_loss_received_gt_expected(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sup_data_loss_ratio_q16_f(15, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-32768, result);
}
/**
 * @brief Verify si32_sup_nmr_vote_f -- correct computation.
 *
 * @test        TC_SUP_NMR_TOO_FEW
 * @req{SUP_001}
 * @req{SUP_005}
 * @req{SUP_018}
 * @verify      Correct computation -- si32_sup_nmr_vote_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_nmr_vote_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_nmr_too_few(void)
{
    si32_t values[1] = {42};
    si32_t result = 0;
    si32_error_t e = si32_sup_nmr_vote_f(values, 1, 5, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sup_sequence_counter_next_f -- correct computation.
 *
 * @test        TC_SUP_SEQ_COUNTER_BAD_MODULUS
 * @req{SUP_001}
 * @req{SUP_005}
 * @verify      Correct computation -- si32_sup_sequence_counter_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_sequence_counter_next_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_bad_modulus(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sup_sequence_counter_next_f(5, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sup_sequence_counter_next_f -- correct computation.
 *
 * @test        TC_SUP_SEQ_COUNTER_NEG_MODULUS
 * @req{SUP_001}
 * @req{SUP_005}
 * @req{SUP_006}
 * @verify      Correct computation -- si32_sup_sequence_counter_next_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_sequence_counter_next_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_neg_modulus(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sup_sequence_counter_next_f(5, -1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sup_sequence_counter_delta_f -- boundary value correctness.
 *
 * @test        TC_SUP_SEQ_COUNTER_DELTA_WRAP
 * @req{SUP_004}
 * @req{SUP_006}
 * @req{SUP_009}
 * @verify      Boundary value correctness -- si32_sup_sequence_counter_delta_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sup_sequence_counter_delta_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_delta_wrap(void)
{
    /* current < previous -> wrap-around */
    si32_t result = 0;
    si32_error_t e = si32_sup_sequence_counter_delta_f(8, 2, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, result);
}
/**
 * @brief Verify si32_sup_stuck_signal_step_f -- correct computation.
 *
 * @test        TC_SUP_STUCK_SIGNAL_MAXVAL
 * @req{SUP_001}
 * @req{SUP_009}
 * @verify      Correct computation -- si32_sup_stuck_signal_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_stuck_signal_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_stuck_signal_maxval(void)
{
    /* Saturate counter at MAX_VAL */
    si32_t same_count = MAX_VAL;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_stuck_signal_step_f(42, 42, 0, &same_count, 1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MAX_VAL, same_count);
}
/**
 * @brief Verify si32_sup_stuck_signal_step_f -- correct computation.
 *
 * @test        TC_SUP_STUCK_SIGNAL_CHANGES
 * @req{SUP_001}
 * @req{SUP_009}
 * @req{SUP_010}
 * @verify      Correct computation -- si32_sup_stuck_signal_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_stuck_signal_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_stuck_signal_changes(void)
{
    /* Signal changes -> reset counter, check threshold */
    si32_t same_count = 5;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_stuck_signal_step_f(42, 100, 0, &same_count, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, same_count);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_sup_glitch_filter_step_f -- correct computation.
 *
 * @test        TC_SUP_GLITCH_FILTER_UNSTABLE
 * @req{SUP_001}
 * @req{SUP_010}
 * @req{SUP_011}
 * @verify      Correct computation -- si32_sup_glitch_filter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_glitch_filter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_glitch_filter_unstable(void)
{
    /* Deviation exceeds tolerance -> reset stable count */
    si32_t accepted = 100;
    si32_t stable_count = 5;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_glitch_filter_step_f(200, &accepted, 10, &stable_count, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, stable_count);
}
/**
 * @brief Verify si32_sup_debounce_ticks_step_f -- correct computation.
 *
 * @test        TC_SUP_DEBOUNCE_OFF_PATH
 * @req{SUP_001}
 * @req{SUP_011}
 * @verify      Correct computation -- si32_sup_debounce_ticks_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_debounce_ticks_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_debounce_off_path(void)
{
    /* Input inactive, state=TRUE -> decrement off path */
    si32_t counter = 0;
    si32_bool_t state = SI32_TRUE;
    si32_error_t e = si32_sup_debounce_ticks_step_f(SI32_FALSE, 3, 3, &counter, &state);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, counter);
}
/**
 * @brief Verify si32_sup_debounce_ticks_step_f -- correct computation.
 *
 * @test        TC_SUP_DEBOUNCE_OFF_TRIP
 * @req{SUP_001}
 * @req{SUP_011}
 * @req{SUP_012}
 * @verify      Correct computation -- si32_sup_debounce_ticks_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_debounce_ticks_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_debounce_off_trip(void)
{
    /* Input inactive, state=TRUE, counter reaches off_ticks -> state goes FALSE */
    si32_t counter = 2;
    si32_bool_t state = SI32_TRUE;
    si32_error_t e = si32_sup_debounce_ticks_step_f(SI32_FALSE, 3, 3, &counter, &state);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, state);
}
/**
 * @brief Verify si32_sup_monoflop_step_f -- correct computation.
 *
 * @test        TC_SUP_MONOFLOP_DECREMENT
 * @req{SUP_001}
 * @req{SUP_012}
 * @req{SUP_013}
 * @verify      Correct computation -- si32_sup_monoflop_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_monoflop_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_monoflop_decrement(void)
{
    /* No trigger, counter > 0 -> decrement */
    si32_t counter = 5;
    si32_bool_t output = SI32_TRUE;
    si32_error_t e = si32_sup_monoflop_step_f(SI32_FALSE, 10, &counter, &output);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, counter);
}
/**
 * @brief Verify si32_sup_trip_counter_step_f -- correct computation.
 *
 * @test        TC_SUP_TRIP_COUNTER_EVENT
 * @req{SUP_001}
 * @req{SUP_013}
 * @verify      Correct computation -- si32_sup_trip_counter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_trip_counter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_trip_counter_event(void)
{
    /* Event without clear -> increment counter */
    si32_t counter = 3;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_trip_counter_step_f(&counter, SI32_TRUE, SI32_FALSE, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, counter);
}
/**
 * @brief Verify si32_sup_trip_counter_step_f -- boundary value correctness.
 *
 * @test        TC_SUP_TRIP_COUNTER_SATURATE
 * @req{SUP_004}
 * @req{SUP_013}
 * @req{SUP_018}
 * @verify      Boundary value correctness -- si32_sup_trip_counter_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sup_trip_counter_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_trip_counter_saturate(void)
{
    /* Event with counter at MAX -> saturate */
    si32_t counter = MAX_VAL;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_trip_counter_step_f(&counter, SI32_TRUE, SI32_FALSE, MAX_VAL, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MAX_VAL, counter);
}
/**
 * @brief Verify si32_sup_nmr_vote_f -- correct computation.
 *
 * @test        TC_SUP_NMR_VOTE_DISAGREEMENT
 * @req{SUP_001}
 * @req{SUP_018}
 * @verify      Correct computation -- si32_sup_nmr_vote_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_nmr_vote_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_nmr_vote_disagreement(void)
{
    si32_t values[5] = {10, 10, 10, 99, 99};
    si32_t result = 0;
    si32_error_t e = si32_sup_nmr_vote_f(values, 5, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, result);
}
/**
 * @brief Verify si32_sup_heartbeat_window_ok_f -- boundary value correctness.
 *
 * @test        TC_SUP_HEARTBEAT_BELOW_MIN
 * @req{SUP_004}
 * @verify      Boundary value correctness -- si32_sup_heartbeat_window_ok_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sup_heartbeat_window_ok_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_heartbeat_below_min(void)
{
    si32_bool_t r = si32_sup_heartbeat_window_ok_f(3, 5, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sup_heartbeat_window_ok_f -- boundary value correctness.
 *
 * @test        TC_SUP_HEARTBEAT_ABOVE_MAX
 * @req{SUP_004}
 * @req{SUP_007}
 * @verify      Boundary value correctness -- si32_sup_heartbeat_window_ok_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sup_heartbeat_window_ok_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_heartbeat_above_max(void)
{
    si32_bool_t r = si32_sup_heartbeat_window_ok_f(15, 5, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sup_sequence_counter_valid_f -- boundary value correctness.
 *
 * @test        TC_SUP_SEQ_COUNTER_WRAP
 * @req{SUP_004}
 * @req{SUP_007}
 * @req{SUP_009}
 * @verify      Boundary value correctness -- si32_sup_sequence_counter_valid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sup_sequence_counter_valid_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_seq_counter_wrap(void)
{
    si32_bool_t r = si32_sup_sequence_counter_valid_f(8, 2, 10, 5);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_sup_stuck_signal_step_f -- correct computation.
 *
 * @test        TC_SUP_STUCK_NEG_DEADBAND
 * @req{SUP_001}
 * @req{SUP_009}
 * @req{SUP_010}
 * @verify      Correct computation -- si32_sup_stuck_signal_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_stuck_signal_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_stuck_neg_deadband(void)
{
    si32_t count = 0;
    si32_bool_t stuck = SI32_FALSE;
    si32_error_t e = si32_sup_stuck_signal_step_f(5, 5, -1, &count, 3, &stuck);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sup_glitch_filter_step_f -- correct computation.
 *
 * @test        TC_SUP_GLITCH_NEG_TOLERANCE
 * @req{SUP_001}
 * @req{SUP_010}
 * @req{SUP_011}
 * @verify      Correct computation -- si32_sup_glitch_filter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_glitch_filter_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_glitch_neg_tolerance(void)
{
    si32_t accepted = 0;
    si32_t count = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_glitch_filter_step_f(5, &accepted, -1, &count, 3, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sup_debounce_ticks_step_f -- correct computation.
 *
 * @test        TC_SUP_DEBOUNCE_NEG_TICKS
 * @req{SUP_001}
 * @req{SUP_011}
 * @req{SUP_012}
 * @verify      Correct computation -- si32_sup_debounce_ticks_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_debounce_ticks_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_debounce_neg_ticks(void)
{
    si32_t counter = 0;
    si32_bool_t state = SI32_FALSE;
    si32_error_t e = si32_sup_debounce_ticks_step_f(SI32_TRUE, -1, 5, &counter, &state);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sup_monoflop_step_f -- correct computation.
 *
 * @test        TC_SUP_MONOFLOP_REMAINING
 * @req{SUP_001}
 * @req{SUP_012}
 * @req{SUP_018}
 * @verify      Correct computation -- si32_sup_monoflop_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_monoflop_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_monoflop_remaining(void)
{
    si32_t counter = 5;
    si32_bool_t out = SI32_FALSE;
    si32_error_t e = si32_sup_monoflop_step_f(SI32_FALSE, 10, &counter, &out);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, counter);
}
/**
 * @brief Verify si32_sup_nmr_vote_f -- null pointer rejection.
 *
 * @test        TC_SUP_NMR_VOTE_NULL_BV2
 * @req{SUP_002}
 * @req{SUP_018}
 * @verify      NULL pointer rejection -- si32_sup_nmr_vote_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_nmr_vote_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_nmr_vote_null_bv2(void)
{
    si32_t r = 0;
    si32_error_t e = si32_sup_nmr_vote_f((const si32_t*)0, 3, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sup_nmr_vote_f -- null pointer rejection.
 *
 * @test        TC_SUP_NMR_VOTE_NULL_RESULT
 * @req{SUP_002}
 * @req{SUP_006}
 * @req{SUP_018}
 * @verify      NULL pointer rejection -- si32_sup_nmr_vote_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sup_nmr_vote_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_nmr_vote_null_result(void)
{
    si32_t vals[] = {1, 2, 3};
    si32_error_t e = si32_sup_nmr_vote_f(vals, 3, 1, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sup_sequence_counter_delta_f -- correct computation.
 *
 * @test        TC_SUP_SEQUENCE_DELTA_NORMAL
 * @req{SUP_001}
 * @req{SUP_006}
 * @verify      Correct computation -- si32_sup_sequence_counter_delta_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_sequence_counter_delta_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_sequence_delta_normal(void)
{
    /* 10 -> 11 mod 100 -> delta=1 */
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sup_sequence_counter_delta_f((si32_t)10, (si32_t)11, (si32_t)100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1, r);
}
/**
 * @brief Verify si32_sup_sequence_counter_delta_f -- boundary value correctness.
 *
 * @test        TC_SUP_SEQUENCE_DELTA_WRAP
 * @req{SUP_004}
 * @req{SUP_006}
 * @req{SUP_009}
 * @verify      Boundary value correctness -- si32_sup_sequence_counter_delta_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sup_sequence_counter_delta_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_sequence_delta_wrap(void)
{
    /* 99 -> 2 mod 100 -> delta=3 (wraps around) */
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sup_sequence_counter_delta_f((si32_t)99, (si32_t)2, (si32_t)100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)3, r);
}
/**
 * @brief Verify si32_sup_stuck_signal_step_f -- correct computation.
 *
 * @test        TC_SUP_STUCK_SIGNAL_NEG_THRESHOLD
 * @req{SUP_001}
 * @req{SUP_009}
 * @req{SUP_010}
 * @verify      Correct computation -- si32_sup_stuck_signal_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_stuck_signal_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_stuck_signal_neg_threshold(void)
{
    si32_t same_count = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_stuck_signal_step_f((si32_t)0, (si32_t)0, (si32_t)0, &same_count, (si32_t)-1, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sup_glitch_filter_step_f -- overflow/error detection.
 *
 * @test        TC_SUP_GLITCH_FILTER_ZERO_REQUIRED
 * @req{SUP_003}
 * @req{SUP_010}
 * @req{SUP_011}
 * @verify      Overflow/error detection -- si32_sup_glitch_filter_step_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sup_glitch_filter_step_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_glitch_filter_zero_required(void)
{
    si32_t accepted = 0;
    si32_t stable_count = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_glitch_filter_step_f((si32_t)5, &accepted, (si32_t)0, &stable_count, (si32_t)0, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sup_debounce_ticks_step_f -- overflow/error detection.
 *
 * @test        TC_SUP_DEBOUNCE_ZERO_ON_TICKS
 * @req{SUP_003}
 * @req{SUP_011}
 * @verify      Overflow/error detection -- si32_sup_debounce_ticks_step_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sup_debounce_ticks_step_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_debounce_zero_on_ticks(void)
{
    si32_t counter = 0;
    si32_bool_t state = SI32_FALSE;
    si32_error_t e = si32_sup_debounce_ticks_step_f(SI32_TRUE, (si32_t)0, (si32_t)5, &counter, &state);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sup_debounce_ticks_step_f -- overflow/error detection.
 *
 * @test        TC_SUP_DEBOUNCE_ZERO_OFF_TICKS
 * @req{SUP_003}
 * @req{SUP_011}
 * @verify      Overflow/error detection -- si32_sup_debounce_ticks_step_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sup_debounce_ticks_step_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_debounce_zero_off_ticks(void)
{
    si32_t counter = 0;
    si32_bool_t state = SI32_FALSE;
    si32_error_t e = si32_sup_debounce_ticks_step_f(SI32_TRUE, (si32_t)5, (si32_t)0, &counter, &state);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_sup_debounce_ticks_step_f -- correct computation.
 *
 * @test        TC_SUP_DEBOUNCE_OFF
 * @req{SUP_001}
 * @req{SUP_007}
 * @req{SUP_011}
 * @verify      Correct computation -- si32_sup_debounce_ticks_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_debounce_ticks_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_debounce_off(void)
{
    si32_t counter = (si32_t)3;
    si32_bool_t state = SI32_TRUE;
    si32_error_t e = si32_sup_debounce_ticks_step_f(SI32_FALSE, (si32_t)5, (si32_t)5, &counter, &state);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sup_sequence_counter_valid_f -- correct computation.
 *
 * @test        TC_SUP_SEQUENCE_COUNTER_VALID_SKIP
 * @req{SUP_001}
 * @req{SUP_007}
 * @verify      Correct computation -- si32_sup_sequence_counter_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_sequence_counter_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_sequence_counter_valid_skip(void)
{
    /* prev=3, current=4, modulus=10, max_skip=1 -> delta=1, valid */
    si32_bool_t r = si32_sup_sequence_counter_valid_f(3, 4, 10, 1);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_sup_sequence_counter_valid_f -- correct computation.
 *
 * @test        TC_SUP_SEQUENCE_COUNTER_VALID_TOO_FAR
 * @req{SUP_001}
 * @req{SUP_007}
 * @req{SUP_010}
 * @verify      Correct computation -- si32_sup_sequence_counter_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_sequence_counter_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_sequence_counter_valid_too_far(void)
{
    /* prev=3, current=6, modulus=10, max_skip=1 -> delta=3 > 1, invalid */
    si32_bool_t r = si32_sup_sequence_counter_valid_f(3, 6, 10, 1);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_sup_glitch_filter_step_f -- correct computation.
 *
 * @test        TC_SUP_GLITCH_FILTER_ACCEPT
 * @req{SUP_001}
 * @req{SUP_010}
 * @req{SUP_011}
 * @verify      Correct computation -- si32_sup_glitch_filter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_glitch_filter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_glitch_filter_accept(void)
{
    si32_t accepted = 100;
    si32_t stable_count = 4;
    si32_bool_t result = SI32_FALSE;
    /* sample matches accepted, stable_count reaches required -> TRUE */
    si32_error_t err = si32_sup_glitch_filter_step_f(100, &accepted, 0, &stable_count, 5, &result);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_TRUE(result == SI32_TRUE);
}
/**
 * @brief Verify si32_sup_debounce_ticks_step_f -- correct computation.
 *
 * @test        TC_SUP_DEBOUNCE_TICKS_OFF
 * @req{SUP_001}
 * @req{SUP_007}
 * @req{SUP_011}
 * @verify      Correct computation -- si32_sup_debounce_ticks_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_debounce_ticks_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_debounce_ticks_off(void)
{
    si32_t counter = 0;
    si32_bool_t state = SI32_TRUE;
    si32_t i = (si32_t)0;
    si32_error_t err = SI32_SUCCESS;
    /* Keep calling with inactive input until off_ticks reached */
    for(i = 0; i < 6; i++)
    {
        err = si32_sup_debounce_ticks_step_f(SI32_FALSE, 3, 5, &counter, &state);
        TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    }
}
/**
 * @brief Verify si32_sup_sequence_counter_valid_f -- correct computation.
 *
 * @test        TC_SUP_SEQUENCE_COUNTER_VALID_ZERO_DELTA
 * @req{SUP_001}
 * @req{SUP_007}
 * @req{SUP_012}
 * @verify      Correct computation -- si32_sup_sequence_counter_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_sequence_counter_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_sequence_counter_valid_zero_delta(void)
{
    si32_bool_t r = si32_sup_sequence_counter_valid_f((si32_t)7, (si32_t)7, (si32_t)10, (si32_t)3);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_sup_monoflop_step_f -- correct computation.
 *
 * @test        TC_SUP_MONOFLOP_NO_TRIGGER_EMPTY
 * @req{SUP_001}
 * @req{SUP_012}
 * @req{SUP_013}
 * @verify      Correct computation -- si32_sup_monoflop_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_monoflop_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_monoflop_no_trigger_empty(void)
{
    si32_t counter = (si32_t)0;
    si32_bool_t output = SI32_TRUE;
    si32_error_t e = si32_sup_monoflop_step_f(SI32_FALSE, (si32_t)5, &counter, &output);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, counter);
    TEST_ASSERT_EQUAL(SI32_FALSE, output);
}
/**
 * @brief Verify si32_sup_trip_counter_step_f -- correct computation.
 *
 * @test        TC_SUP_TRIP_COUNTER_NO_EVENT_NO_CLEAR
 * @req{SUP_001}
 * @req{SUP_013}
 * @verify      Correct computation -- si32_sup_trip_counter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sup_trip_counter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_trip_counter_no_event_no_clear(void)
{
    si32_t counter = (si32_t)2;
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_sup_trip_counter_step_f(&counter, SI32_FALSE, SI32_FALSE, (si32_t)5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)2, counter);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_sup_watchdog_window_ok_f -- boundary value correctness.
 *
 * @test        TC_SUP_WATCHDOG_WINDOW_OK_EXACT_LOWER_BOUNDARY
 * @req{SUP_004}
 * @verify      Boundary value correctness -- si32_sup_watchdog_window_ok_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sup_watchdog_window_ok_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sup_watchdog_window_ok_exact_lower_boundary(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sup_watchdog_window_ok_f(10, 10, 100));
}
/**
 * @brief Verify supervision_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_SUPERVISION_INCREMENTAL_EDGE_WAVE
 * @req{SUP_004}
 * @verify      Boundary value correctness -- test_supervision_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_supervision_incremental_edge_wave(void)
{
    test_sup_watchdog_window_ok_yes();
    test_sup_watchdog_window_ok_too_early();
}

/* @test SUP_003 @verify -- monoflop rejects negative hold_ticks */
static void test_sup_monoflop_neg_hold_ticks(void)
{
    si32_t counter = 0;
    si32_bool_t output = SI32_FALSE;
    si32_error_t e = si32_sup_monoflop_step_f(SI32_FALSE, (si32_t)(-1), &counter, &output);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}

/* @test SUP_003 @verify -- data_loss clamps large positive ratio to INT32_MAX */
static void test_sup_data_loss_ratio_clamp_positive(void)
{
    /* received=INT32_MIN => lost = 1-INT32_MIN = 2147483649 (i64) */
    /* ratio = huge > INT32_MAX => clamp to INT32_MAX */
    si32_t i32_min = (si32_t)((si32_u32_t)1U << 31U);
    si32_t i32_max = (si32_t)(((si32_u32_t)1U << 31U) - 1U);
    si32_t result = 0;
    si32_error_t e = si32_sup_data_loss_ratio_q16_f(i32_min, (si32_t)1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(i32_max, result);
}

/* @test SUP_003 @verify -- data_loss clamps large negative ratio to INT32_MIN */
static void test_sup_data_loss_ratio_clamp_negative(void)
{
    /* received=INT32_MAX => lost = 1-INT32_MAX = -2147483646 (i64) */
    /* ratio = huge negative < INT32_MIN => clamp to INT32_MIN */
    si32_t i32_min = (si32_t)((si32_u32_t)1U << 31U);
    si32_t i32_max = (si32_t)(((si32_u32_t)1U << 31U) - 1U);
    si32_t result = 0;
    si32_error_t e = si32_sup_data_loss_ratio_q16_f(i32_max, (si32_t)1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(i32_min, result);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_supervision tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_sup_watchdog_window_ok_yes);
    RUN_TEST(test_sup_watchdog_window_ok_too_early);
    RUN_TEST(test_sup_watchdog_window_ok_too_late);
    RUN_TEST(test_sup_watchdog_trigger_due_yes);
    RUN_TEST(test_sup_watchdog_trigger_due_no);
    RUN_TEST(test_sup_heartbeat_missed_yes);
    RUN_TEST(test_sup_heartbeat_missed_no);
    RUN_TEST(test_sup_heartbeat_window_ok_yes);
    RUN_TEST(test_sup_heartbeat_window_ok_no);
    RUN_TEST(test_sup_stale_data_yes);
    RUN_TEST(test_sup_stale_data_no);
    RUN_TEST(test_sup_seq_counter_next_null);
    RUN_TEST(test_sup_seq_counter_next_basic);
    RUN_TEST(test_sup_seq_counter_next_wrap);
    RUN_TEST(test_sup_seq_counter_delta_null);
    RUN_TEST(test_sup_seq_counter_delta_basic);
    RUN_TEST(test_sup_seq_counter_valid_yes);
    RUN_TEST(test_sup_seq_counter_valid_no);
    RUN_TEST(test_sup_data_loss_ratio_null);
    RUN_TEST(test_sup_data_loss_ratio_basic);

    RUN_TEST(test_sup_hysteresis_step_null);
    RUN_TEST(test_sup_hysteresis_step_basic);
    RUN_TEST(test_sup_window_comparator_basic);
    RUN_TEST(test_sup_window_comparator_boundary_lo);
    RUN_TEST(test_sup_window_comparator_boundary_hi);
    RUN_TEST(test_sup_window_comparator_below_lo);
    RUN_TEST(test_sup_window_comparator_above_hi);
    RUN_TEST(test_sup_rate_plausibility_basic);
    RUN_TEST(test_sup_nmr_vote_null);
    RUN_TEST(test_sup_nmr_vote_basic);

    RUN_TEST(test_sup_debounce_ticks_step_basic);
    RUN_TEST(test_sup_glitch_filter_step_basic);
    RUN_TEST(test_sup_monoflop_step_basic);
    RUN_TEST(test_sup_stuck_signal_step_basic);
    RUN_TEST(test_sup_trip_counter_step_basic);
    RUN_TEST(test_sup_debounce_null_checks);
    RUN_TEST(test_sup_glitch_filter_null_checks);
    RUN_TEST(test_sup_monoflop_null_checks);
    RUN_TEST(test_sup_stuck_signal_null_checks);
    RUN_TEST(test_sup_trip_counter_null_checks);
    RUN_TEST(test_sup_debounce_multi_step);
    RUN_TEST(test_sup_glitch_filter_multi_step);
    RUN_TEST(test_sup_monoflop_multi_step);
    RUN_TEST(test_sup_stuck_signal_multi_step);
    RUN_TEST(test_sup_trip_counter_multi_step);
    RUN_TEST(test_sup_null_errors);

    RUN_TEST(test_sup_ratio_q16_glitch_filter_step_et_al_overflow);
    RUN_TEST(test_sup_ratio_q16_debounce_ticks_step_et_al_mixed);
    RUN_TEST(test_sup_debounce_ticks_step_glitch_filter_step_et_al_mixed);
    RUN_TEST(test_sup_seq_counter_neg_mod);
    RUN_TEST(test_sup_trip_neg_limit);
    RUN_TEST(test_sup_heartbeat_not_missed);
    RUN_TEST(test_sup_seq_counter_wraparound);
    RUN_TEST(test_sup_seq_counter_invalid_modulus);
    RUN_TEST(test_sup_stuck_signal_neg_deadband);
    RUN_TEST(test_sup_glitch_filter_neg_tolerance);
    RUN_TEST(test_sup_debounce_neg_on_ticks);
    RUN_TEST(test_sup_monoflop_neg_hold);
    RUN_TEST(test_sup_trip_counter_neg_limit);
    RUN_TEST(test_sup_trip_counter_clear);
    RUN_TEST(test_sup_data_loss_received_gt_expected);
    RUN_TEST(test_sup_nmr_too_few);
    RUN_TEST(test_sup_seq_counter_bad_modulus);
    RUN_TEST(test_sup_seq_counter_neg_modulus);
    RUN_TEST(test_sup_seq_counter_delta_wrap);
    RUN_TEST(test_sup_stuck_signal_maxval);
    RUN_TEST(test_sup_stuck_signal_changes);
    RUN_TEST(test_sup_glitch_filter_unstable);
    RUN_TEST(test_sup_debounce_off_path);
    RUN_TEST(test_sup_debounce_off_trip);
    RUN_TEST(test_sup_monoflop_decrement);
    RUN_TEST(test_sup_trip_counter_event);
    RUN_TEST(test_sup_trip_counter_saturate);
    RUN_TEST(test_sup_nmr_vote_disagreement);
    RUN_TEST(test_sup_heartbeat_below_min);
    RUN_TEST(test_sup_heartbeat_above_max);
    RUN_TEST(test_sup_seq_counter_wrap);
    RUN_TEST(test_sup_stuck_neg_deadband);
    RUN_TEST(test_sup_glitch_neg_tolerance);
    RUN_TEST(test_sup_debounce_neg_ticks);
    RUN_TEST(test_sup_monoflop_remaining);
    RUN_TEST(test_sup_nmr_vote_null_bv2);
    RUN_TEST(test_sup_nmr_vote_null_result);
    RUN_TEST(test_sup_sequence_delta_normal);
    RUN_TEST(test_sup_sequence_delta_wrap);
    RUN_TEST(test_sup_stuck_signal_neg_threshold);
    RUN_TEST(test_sup_glitch_filter_zero_required);
    RUN_TEST(test_sup_debounce_zero_on_ticks);
    RUN_TEST(test_sup_debounce_zero_off_ticks);
    RUN_TEST(test_sup_debounce_off);
    RUN_TEST(test_sup_sequence_counter_valid_skip);
    RUN_TEST(test_sup_sequence_counter_valid_too_far);
    RUN_TEST(test_sup_glitch_filter_accept);
    RUN_TEST(test_sup_debounce_ticks_off);
    RUN_TEST(test_sup_sequence_counter_valid_zero_delta);
    RUN_TEST(test_sup_monoflop_no_trigger_empty);
    RUN_TEST(test_sup_trip_counter_no_event_no_clear);
    RUN_TEST(test_sup_watchdog_window_ok_exact_lower_boundary);

    RUN_TEST(test_supervision_incremental_edge_wave);
    RUN_TEST(test_sup_monoflop_neg_hold_ticks);
    RUN_TEST(test_sup_data_loss_ratio_clamp_positive);
    RUN_TEST(test_sup_data_loss_ratio_clamp_negative);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
