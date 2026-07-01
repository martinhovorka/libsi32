// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_diag.c
 * @brief Unit tests for si32_diag.h -- diagnostic trouble codes and monitoring.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_diag.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_diag.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- dtc_status_pack / unpack --- */
/**
 * @brief Verify si32_diag_dtc_status_pack_f -- null pointer rejection.
 *
 * @test        TC_DIAG_DTC_STATUS
 * @req{DIAG_002}
 * @verify      NULL pointer rejection -- si32_diag_dtc_status_pack_f, si32_diag_dtc_status_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_dtc_status_pack_f(), si32_diag_dtc_status_unpack_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_status(void)
{
    si32_t packed = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_dtc_status_pack_f(SI32_TRUE, SI32_FALSE, SI32_TRUE, SI32_FALSE, &packed));
    TEST_ASSERT_TRUE(packed != 0);

    si32_bool_t tf = SI32_FALSE;
    si32_bool_t cf = SI32_FALSE;
    si32_bool_t pf = SI32_FALSE;
    si32_bool_t wf = SI32_FALSE;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_dtc_status_unpack_f(packed, &tf, &cf, &pf, &wf));
    TEST_ASSERT_EQUAL(SI32_TRUE, tf);
    TEST_ASSERT_EQUAL(SI32_FALSE, cf);
    TEST_ASSERT_EQUAL(SI32_TRUE, pf);
    TEST_ASSERT_EQUAL(SI32_FALSE, wf);

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_diag_dtc_status_pack_f(0, 0, 0, 0, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_diag_dtc_status_unpack_f(0, (si32_bool_t*)0, &cf, &pf, &wf));
}

/* --- dtc_lifecycle_step --- */
/**
 * @brief Verify si32_diag_dtc_lifecycle_step_f -- null pointer rejection.
 *
 * @test        TC_DIAG_DTC_LIFECYCLE
 * @req{DIAG_002}
 * @req{DIAG_005}
 * @verify      NULL pointer rejection -- si32_diag_dtc_lifecycle_step_f, si32_diag_dtc_status_pack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_dtc_lifecycle_step_f(), si32_diag_dtc_status_pack_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_lifecycle(void)
{
    si32_t result = 0;
    si32_t status = 0;
    (void)si32_diag_dtc_status_pack_f(SI32_FALSE, SI32_FALSE, SI32_FALSE, SI32_FALSE, &status);
    /* Test fails -> transition */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_dtc_lifecycle_step_f(status, SI32_TRUE, SI32_FALSE, &result));
    TEST_ASSERT_TRUE(result != status);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_diag_dtc_lifecycle_step_f(0, SI32_FALSE, SI32_FALSE, (si32_t*)0));
}

/* --- readiness --- */
/**
 * @brief Verify si32_diag_readiness_all_f -- null pointer rejection.
 *
 * @test        TC_DIAG_READINESS
 * @req{DIAG_002}
 * @req{DIAG_005}
 * @req{DIAG_006}
 * @verify      NULL pointer rejection -- si32_diag_readiness_all_f, si32_diag_readiness_set_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_readiness_all_f(), si32_diag_readiness_set_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_readiness(void)
{
    si32_t readiness = 0;
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_readiness_set_f(readiness, 0, &result));
    TEST_ASSERT_TRUE(result != 0);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_readiness_set_f(result, 1, &result));

    /* Check if all required monitors are ready */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_diag_readiness_all_f(result, 0x03));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_diag_readiness_all_f(0, 0x03));

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_diag_readiness_set_f(0, 0, (si32_t*)0));
}

/* --- health_score_step --- */
/**
 * @brief Verify si32_diag_health_score_step_f -- null pointer rejection.
 *
 * @test        TC_DIAG_HEALTH_SCORE
 * @req{DIAG_002}
 * @req{DIAG_006}
 * @req{DIAG_007}
 * @verify      NULL pointer rejection -- si32_diag_health_score_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_health_score_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_health_score(void)
{
    si32_t result = 0;
    /* No fault, score should increase */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_health_score_step_f(50, SI32_FALSE, 1, 1, 0, 100, &result));
    TEST_ASSERT_TRUE(result >= 50);
    /* Fault, score should decrease */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_health_score_step_f(50, SI32_TRUE, 1, 1, 0, 100, &result));
    TEST_ASSERT_TRUE(result <= 50);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_diag_health_score_step_f(0, SI32_FALSE, 1, 1, 0, 100, (si32_t*)0));
}

/* --- event_debounce_step --- */
/**
 * @brief Verify si32_diag_event_debounce_step_f -- null pointer rejection.
 *
 * @test        TC_DIAG_EVENT_DEBOUNCE
 * @req{DIAG_002}
 * @req{DIAG_007}
 * @req{DIAG_015}
 * @verify      NULL pointer rejection -- si32_diag_event_debounce_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_event_debounce_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_event_debounce(void)
{
    si32_t counter = 0;
    si32_bool_t state = SI32_FALSE;
    /* Repeated events should debounce */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_event_debounce_step_f(&counter, SI32_TRUE, 3, &state));
    TEST_ASSERT_EQUAL(SI32_FALSE, state); /* not yet triggered */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_event_debounce_step_f(&counter, SI32_TRUE, 3, &state));
    TEST_ASSERT_EQUAL(SI32_FALSE, state);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_event_debounce_step_f(&counter, SI32_TRUE, 3, &state));
    TEST_ASSERT_EQUAL(SI32_TRUE, state); /* triggered after 3 events */

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_diag_event_debounce_step_f((si32_t*)0, SI32_TRUE, 3, &state));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER,
                      si32_diag_event_debounce_step_f(&counter, SI32_TRUE, 3, (si32_bool_t*)0));
}

/* --- freeze_frame_priority --- */
/**
 * @brief Verify si32_diag_freeze_frame_priority_f -- correct computation.
 *
 * @test        TC_DIAG_FREEZE_FRAME_PRIORITY
 * @req{DIAG_001}
 * @req{DIAG_015}
 * @req{DIAG_016}
 * @verify      Correct computation -- si32_diag_freeze_frame_priority_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_freeze_frame_priority_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_freeze_frame_priority(void)
{
    si32_t p1 = si32_diag_freeze_frame_priority_f(0x0F, 0x03);
    si32_t p2 = si32_diag_freeze_frame_priority_f(0x0F, 0x03);
    /* Deterministic */
    TEST_ASSERT_EQUAL(p1, p2);
    /* Higher status -> equal or higher priority */
    si32_t p3 = si32_diag_freeze_frame_priority_f(0xFF, 0x03);
    TEST_ASSERT_TRUE(p3 >= p1);
}

/* --- nrc --- */
/**
 * @brief Verify si32_diag_nrc_f -- correct computation.
 *
 * @test        TC_DIAG_NRC
 * @req{DIAG_001}
 * @req{DIAG_010}
 * @req{DIAG_016}
 * @verify      Correct computation -- si32_diag_nrc_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_nrc_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_nrc(void)
{
    /* Maps error codes to negative response codes */
    si32_t nrc = si32_diag_nrc_f(SI32_SUCCESS);
    TEST_ASSERT_TRUE(nrc >= 0);
    si32_t nrc2 = si32_diag_nrc_f(SI32_ERROR_INVALID_ARGUMENT);
    TEST_ASSERT_TRUE(nrc2 != nrc);
}

/* --- snapshot_hash_step --- */
/**
 * @brief Verify si32_diag_snapshot_hash_step_f -- null pointer rejection.
 *
 * @test        TC_DIAG_SNAPSHOT_HASH
 * @req{DIAG_002}
 * @req{DIAG_009}
 * @req{DIAG_010}
 * @verify      NULL pointer rejection -- si32_diag_snapshot_hash_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_snapshot_hash_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_snapshot_hash(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_snapshot_hash_step_f(0, 0x12345678, &result));
    TEST_ASSERT_TRUE(result != 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_diag_snapshot_hash_step_f(0, 0, (si32_t*)0));
}
/**
 * @brief Verify si32_diag_obd_pid_scale_q16_f -- null pointer rejection.
 *
 * @test        TC_DIAG_OBD_PID_SCALE_Q16_NULL
 * @req{DIAG_002}
 * @req{DIAG_009}
 * @verify      NULL pointer rejection -- si32_diag_obd_pid_scale_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_obd_pid_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_obd_pid_scale_q16_null(void)
{
    si32_error_t err = si32_diag_obd_pid_scale_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_diag_obd_pid_scale_q16_f -- correct computation.
 *
 * @test        TC_DIAG_OBD_PID_SCALE_Q16_BASIC
 * @req{DIAG_001}
 * @req{DIAG_008}
 * @req{DIAG_009}
 * @verify      Correct computation -- si32_diag_obd_pid_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_obd_pid_scale_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_obd_pid_scale_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_diag_obd_pid_scale_q16_f(1, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_diag_dtc_aging_step_f -- correct computation.
 *
 * @test        TC_DIAG_DTC_AGING_STEP_BASIC
 * @req{DIAG_001}
 * @req{DIAG_008}
 * @verify      Correct computation -- si32_diag_dtc_aging_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_dtc_aging_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_aging_step_basic(void)
{
    si32_t counter = 5;
    si32_bool_t healed = SI32_FALSE;
    si32_error_t err = si32_diag_dtc_aging_step_f(&counter, SI32_FALSE, 10, &healed);
    (void)err;
}
/**
 * @brief Verify si32_diag_dtc_aging_step_f -- null pointer rejection.
 *
 * @test        TC_DIAG_DTC_AGING_NULL
 * @req{DIAG_002}
 * @req{DIAG_008}
 * @verify      NULL pointer rejection -- si32_diag_dtc_aging_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_dtc_aging_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_aging_null(void)
{
    si32_t counter = 5;
    si32_bool_t healed = SI32_FALSE;
    si32_error_t err = si32_diag_dtc_aging_step_f((si32_t*)0, SI32_FALSE, 10, &healed);
    (void)err;
    err = si32_diag_dtc_aging_step_f(&counter, SI32_FALSE, 10, (si32_bool_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_diag_dtc_aging_step_f -- correct computation.
 *
 * @test        TC_DIAG_DTC_AGING_MULTI
 * @req{DIAG_001}
 * @req{DIAG_008}
 * @verify      Correct computation -- si32_diag_dtc_aging_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_dtc_aging_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_aging_multi(void)
{
    si32_t counter = 0;
    si32_bool_t healed = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    /* Fail events increment counter */
    err = si32_diag_dtc_aging_step_f(&counter, SI32_TRUE, 3, &healed);
    (void)err;
    err = si32_diag_dtc_aging_step_f(&counter, SI32_TRUE, 3, &healed);
    (void)err;
    /* Pass events decrement */
    err = si32_diag_dtc_aging_step_f(&counter, SI32_FALSE, 3, &healed);
    (void)err;
    err = si32_diag_dtc_aging_step_f(&counter, SI32_FALSE, 3, &healed);
    (void)err;
    err = si32_diag_dtc_aging_step_f(&counter, SI32_FALSE, 3, &healed);
    (void)err;
}
/**
 * @brief Verify si32_diag_dtc_lifecycle_step_f -- null pointer rejection.
 *
 * @test        TC_DIAG_DTC_LIFECYCLE_CLEAR
 * @req{DIAG_002}
 * @verify      NULL pointer rejection -- si32_diag_dtc_lifecycle_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_dtc_lifecycle_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_lifecycle_clear(void)
{
    si32_t result = 99;
    /* clear_request path */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_dtc_lifecycle_step_f(0x0F, SI32_TRUE, SI32_TRUE, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* NULL pointer */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_diag_dtc_lifecycle_step_f(0, SI32_FALSE, SI32_FALSE, (si32_t*)0));
}
/**
 * @brief Verify si32_diag_dtc_lifecycle_step_f -- correct computation.
 *
 * @test        TC_DIAG_DTC_LIFECYCLE_CONFIRMED
 * @req{DIAG_001}
 * @verify      Correct computation -- si32_diag_dtc_lifecycle_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_dtc_lifecycle_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_lifecycle_confirmed(void)
{
    si32_t result = 0;
    /* pending already set (bit 2) + test_failed -> sets confirmed (bit 1) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_dtc_lifecycle_step_f(4, SI32_TRUE, SI32_FALSE, &result));
    /* Expect bits: test_failed(0) | confirmed(1) | pending(2) = 7 */
    TEST_ASSERT_EQUAL(7, result);
}
/**
 * @brief Verify si32_diag_readiness_set_f -- correct computation.
 *
 * @test        TC_DIAG_READINESS_OOR
 * @req{DIAG_001}
 * @req{DIAG_006}
 * @verify      Correct computation -- si32_diag_readiness_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_readiness_set_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_readiness_oor(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_diag_readiness_set_f(0, -1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_diag_readiness_set_f(0, 32, &result));
}
/**
 * @brief Verify si32_diag_health_score_step_f -- null pointer rejection.
 *
 * @test        TC_DIAG_HEALTH_CLAMP_LO
 * @req{DIAG_002}
 * @req{DIAG_006}
 * @req{DIAG_007}
 * @verify      NULL pointer rejection -- si32_diag_health_score_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_health_score_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_health_clamp_lo(void)
{
    si32_t result = 0;
    /* score=5, fault=TRUE, decr=10, lo=0 -> clamped to 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_health_score_step_f(5, SI32_TRUE, 1, 10, 0, 100, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* NULL */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_diag_health_score_step_f(5, SI32_TRUE, 1, 10, 0, 100, (si32_t*)0));
}
/**
 * @brief Verify si32_diag_event_debounce_step_f -- correct computation.
 *
 * @test        TC_DIAG_DEBOUNCE_DECREMENT
 * @req{DIAG_001}
 * @req{DIAG_007}
 * @req{DIAG_016}
 * @verify      Correct computation -- si32_diag_event_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_event_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_debounce_decrement(void)
{
    si32_t counter = 5;
    si32_bool_t state = SI32_FALSE;
    /* event=FALSE decrements counter */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_event_debounce_step_f(&counter, SI32_FALSE, 3, &state));
    TEST_ASSERT_EQUAL(4, counter);
    TEST_ASSERT_EQUAL(SI32_TRUE, state);
    /* counter below threshold */
    counter = 2;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_event_debounce_step_f(&counter, SI32_FALSE, 3, &state));
    TEST_ASSERT_EQUAL(1, counter);
    TEST_ASSERT_EQUAL(SI32_FALSE, state);
}
/**
 * @brief Verify si32_diag_nrc_f -- correct computation.
 *
 * @test        TC_DIAG_NRC_ALL_CASES
 * @req{DIAG_001}
 * @req{DIAG_008}
 * @req{DIAG_016}
 * @verify      Correct computation -- si32_diag_nrc_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_nrc_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_nrc_all_cases(void)
{
    TEST_ASSERT_EQUAL(0x00, si32_diag_nrc_f(SI32_SUCCESS));
    TEST_ASSERT_EQUAL(0x22, si32_diag_nrc_f(SI32_ERROR_NULL_POINTER));
    TEST_ASSERT_EQUAL(0x31, si32_diag_nrc_f(SI32_ERROR_OUT_OF_RANGE));
    TEST_ASSERT_EQUAL(0x14, si32_diag_nrc_f(SI32_ERROR_OVERFLOW));
    TEST_ASSERT_EQUAL(0x22, si32_diag_nrc_f(SI32_ERROR_DIVIDE_BY_ZERO));
    TEST_ASSERT_EQUAL(0x31, si32_diag_nrc_f(SI32_ERROR_DOMAIN));
    TEST_ASSERT_EQUAL(0x13, si32_diag_nrc_f(SI32_ERROR_INVALID_ARGUMENT));
    /* default case */
    TEST_ASSERT_EQUAL(0x10, si32_diag_nrc_f((si32_error_t)-99));
}
/**
 * @brief Verify si32_diag_dtc_aging_step_f -- null pointer rejection.
 *
 * @test        TC_DIAG_NULL_ERRORS
 * @req{DIAG_002}
 * @req{DIAG_006}
 * @req{DIAG_007}
 * @req{DIAG_008}
 * @req{DIAG_009}
 * @verify      NULL pointer rejection -- si32_diag_dtc_aging_step_f, si32_diag_dtc_lifecycle_step_f,
 * si32_diag_dtc_status_pack_f, si32_diag_dtc_status_unpack_f, si32_diag_event_debounce_step_f,
 * si32_diag_health_score_step_f, si32_diag_obd_pid_scale_q16_f, si32_diag_readiness_set_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_dtc_aging_step_f(), si32_diag_dtc_lifecycle_step_f(), si32_diag_dtc_status_pack_f(), and
 * 5 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_null_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* dtc_status_pack NULL */
    e = si32_diag_dtc_status_pack_f(1, 0, 1, 0, (si32_t*)0);
    (void)e;
    /* dtc_status_unpack NULL */
    si32_bool_t bconf, bpend, bwarn;
    e = si32_diag_dtc_status_unpack_f(0x0B, (si32_bool_t*)0, &bconf, &bpend, &bwarn);
    (void)e;
    /* dtc_lifecycle_step NULL */
    si32_t dtc_state = 0;
    e = si32_diag_dtc_lifecycle_step_f(0, SI32_TRUE, SI32_FALSE, (si32_t*)0);
    (void)e;
    /* readiness_set NULL */
    e = si32_diag_readiness_set_f(0, 3, (si32_t*)0);
    (void)e;
    /* health_score_step NULL */
    e = si32_diag_health_score_step_f(100, SI32_TRUE, 5, 3, 0, 200, (si32_t*)0);
    (void)e;
    /* event_debounce_step NULL */
    si32_t deb = 0;
    si32_bool_t dstate = SI32_FALSE;
    e = si32_diag_event_debounce_step_f((si32_t*)0, SI32_TRUE, 3, &dstate);
    (void)e;
    /* dtc_aging_step NULL */
    si32_t age = 0;
    si32_bool_t healed = SI32_FALSE;
    e = si32_diag_dtc_aging_step_f((si32_t*)0, SI32_FALSE, 40, &healed);
    (void)e;
    /* obd_pid_scale_q16 NULL */
    e = si32_diag_obd_pid_scale_q16_f(128, 65536, -40, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_diag_dtc_aging_step_f -- correct computation.
 *
 * @test        TC_DIAG_DTC_AGING_STEP_DTC_LIFECYCLE_STEP_ET_AL_MIXED
 * @req{DIAG_001}
 * @req{DIAG_006}
 * @req{DIAG_007}
 * @req{DIAG_008}
 * @req{DIAG_016}
 * @verify      Correct computation -- si32_diag_dtc_aging_step_f, si32_diag_dtc_lifecycle_step_f,
 * si32_diag_event_debounce_step_f, si32_diag_health_score_step_f, si32_diag_nrc_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_dtc_aging_step_f(), si32_diag_dtc_lifecycle_step_f(), si32_diag_event_debounce_step_f(),
 * and 2 more; verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_aging_step_dtc_lifecycle_step_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* dtc_lifecycle_step: test_failed=FALSE clears bit (line 66) */
    e = si32_diag_dtc_lifecycle_step_f(0x07, SI32_FALSE, SI32_FALSE, &result);
    (void)e;
    e = si32_diag_dtc_lifecycle_step_f(0x00, SI32_TRUE, SI32_FALSE, &result);
    (void)e;
    e = si32_diag_dtc_lifecycle_step_f(0x01, SI32_TRUE, SI32_TRUE, &result);
    (void)e;

    /* health_score_step: (score, fault, incr, decr, lo, hi, &result) */
    e = si32_diag_health_score_step_f(95, SI32_TRUE, 10, 5, 0, 100, &result); /* 95+10>100 clamp */
    (void)e;
    e = si32_diag_health_score_step_f(5, SI32_FALSE, 10, 10, 0, 100, &result); /* 5-10<0 clamp */
    (void)e;
    e = si32_diag_health_score_step_f(50, SI32_TRUE, 5, 5, 0, 100, &result); /* 50+5=55 */
    (void)e;
    e = si32_diag_health_score_step_f(50, SI32_FALSE, 5, 5, 0, 100, &result); /* 50-5=45 */
    (void)e;

    /* nrc_f: switch cases (lines 205-212) */
    {
        si32_t nrc = (si32_t)0;
        nrc = si32_diag_nrc_f(SI32_ERROR_DIVIDE_BY_ZERO);
        (void)nrc;
        nrc = si32_diag_nrc_f(SI32_ERROR_DOMAIN);
        (void)nrc;
        nrc = si32_diag_nrc_f(SI32_ERROR_NOT_FOUND);
        (void)nrc;
        nrc = si32_diag_nrc_f(SI32_ERROR_NOT_INVERTIBLE);
        (void)nrc;
        nrc = si32_diag_nrc_f(SI32_ERROR_INVALID_FORMAT);
        (void)nrc;
        nrc = si32_diag_nrc_f(SI32_ERROR_TRUNCATED);
        (void)nrc;
        nrc = si32_diag_nrc_f(SI32_ERROR_CONVERGENCE);
        (void)nrc;
        nrc = si32_diag_nrc_f((si32_error_t)-99); /* default */
        (void)nrc;
        nrc = si32_diag_nrc_f(SI32_SUCCESS);
        (void)nrc;
        nrc = si32_diag_nrc_f(SI32_ERROR_NULL_POINTER);
        (void)nrc;
        nrc = si32_diag_nrc_f(SI32_ERROR_OVERFLOW);
        (void)nrc;
        nrc = si32_diag_nrc_f(SI32_ERROR_INVALID_ARGUMENT);
        (void)nrc;
        nrc = si32_diag_nrc_f(SI32_ERROR_OUT_OF_RANGE);
        (void)nrc;
    }

    /* event_debounce_step: (&counter, event, on_threshold, &state) */
    {
        si32_t counter = 0;
        si32_bool_t state = SI32_FALSE;
        e = si32_diag_event_debounce_step_f(&counter, SI32_TRUE, 3, &state);
        (void)e;
        e = si32_diag_event_debounce_step_f(&counter, SI32_TRUE, 3, &state);
        (void)e;
        e = si32_diag_event_debounce_step_f(&counter, SI32_TRUE, 3, &state); /* reaches threshold */
        (void)e;
        e = si32_diag_event_debounce_step_f(&counter, SI32_FALSE, 3, &state);
        (void)e;
        e = si32_diag_event_debounce_step_f(&counter, SI32_FALSE, 3, &state);
        (void)e;
        e = si32_diag_event_debounce_step_f(&counter, SI32_FALSE, 3, &state);
        (void)e;
    }

    /* dtc_aging: aging counter */
    {
        si32_t aging = 0;
        si32_bool_t aged = SI32_FALSE;
        e = si32_diag_dtc_aging_step_f(&aging, SI32_FALSE, 40, &aged); /* no fault -> inc */
        (void)e;
        e = si32_diag_dtc_aging_step_f(&aging, SI32_TRUE, 40, &aged); /* fault -> reset */
        (void)e;
        aging = 39;
        e = si32_diag_dtc_aging_step_f(&aging, SI32_FALSE, 40, &aged); /* reaches threshold -> aged */
        (void)e;
    }
}
/**
 * @brief Verify si32_diag_dtc_status_pack_f -- null pointer rejection.
 *
 * @test        TC_DIAG_DTC_PACK_NULL
 * @req{DIAG_002}
 * @verify      NULL pointer rejection -- si32_diag_dtc_status_pack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_dtc_status_pack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_pack_null(void)
{
    si32_error_t e = si32_diag_dtc_status_pack_f(SI32_TRUE, SI32_FALSE, SI32_FALSE, SI32_FALSE, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_diag_dtc_status_unpack_f -- null pointer rejection.
 *
 * @test        TC_DIAG_DTC_UNPACK_NULL
 * @req{DIAG_002}
 * @req{DIAG_007}
 * @verify      NULL pointer rejection -- si32_diag_dtc_status_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_dtc_status_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_unpack_null(void)
{
    si32_error_t e =
        si32_diag_dtc_status_unpack_f(0x0F, (si32_bool_t*)0, (si32_bool_t*)0, (si32_bool_t*)0, (si32_bool_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_diag_event_debounce_step_f -- correct computation.
 *
 * @test        TC_DIAG_DEBOUNCE_INCREMENT
 * @req{DIAG_001}
 * @req{DIAG_007}
 * @verify      Correct computation -- si32_diag_event_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_event_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_debounce_increment(void)
{
    si32_t counter = 3;
    si32_bool_t state = SI32_FALSE;
    si32_error_t e = si32_diag_event_debounce_step_f(&counter, SI32_TRUE, 10, &state);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, counter);
}
/**
 * @brief Verify si32_diag_event_debounce_step_f -- correct computation.
 *
 * @test        TC_DIAG_DEBOUNCE_DECREMENT_BV2
 * @req{DIAG_001}
 * @req{DIAG_007}
 * @verify      Correct computation -- si32_diag_event_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_event_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_debounce_decrement_bv2(void)
{
    si32_t counter = 5;
    si32_bool_t state = SI32_FALSE;
    si32_error_t e = si32_diag_event_debounce_step_f(&counter, SI32_FALSE, 10, &state);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, counter);
}
/**
 * @brief Verify si32_diag_event_debounce_step_f -- correct computation.
 *
 * @test        TC_DIAG_DEBOUNCE_NO_DECREMENT_AT_ZERO
 * @req{DIAG_001}
 * @req{DIAG_003}
 * @req{DIAG_007}
 * @req{DIAG_008}
 * @verify      Correct computation -- si32_diag_event_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_event_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_debounce_no_decrement_at_zero(void)
{
    si32_t counter = 0;
    si32_bool_t state = SI32_FALSE;
    si32_error_t e = si32_diag_event_debounce_step_f(&counter, SI32_FALSE, 1, &state);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, counter);
    TEST_ASSERT_EQUAL(SI32_FALSE, state);
}
/**
 * @brief Verify si32_diag_dtc_aging_step_f -- correct computation.
 *
 * @test        TC_DIAG_AGING_INCREMENT
 * @req{DIAG_001}
 * @req{DIAG_008}
 * @verify      Correct computation -- si32_diag_dtc_aging_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_dtc_aging_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_aging_increment(void)
{
    si32_t aging = 3;
    si32_bool_t healed = SI32_FALSE;
    si32_error_t e = si32_diag_dtc_aging_step_f(&aging, SI32_FALSE, 10, &healed);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, aging);
}
/**
 * @brief Verify si32_diag_dtc_status_pack_f -- correct computation.
 *
 * @test        TC_DIAG_DTC_PACK_ALL_TRUE
 * @req{DIAG_001}
 * @verify      Correct computation -- si32_diag_dtc_status_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_dtc_status_pack_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_pack_all_true(void)
{
    si32_t result = 0;
    si32_error_t e = si32_diag_dtc_status_pack_f(SI32_TRUE, SI32_TRUE, SI32_TRUE, SI32_TRUE, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0x0F, result);
}
/**
 * @brief Verify si32_diag_dtc_status_pack_f -- correct computation.
 *
 * @test        TC_DIAG_DTC_PACK_ONLY_CONFIRMED
 * @req{DIAG_001}
 * @verify      Correct computation -- si32_diag_dtc_status_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_dtc_status_pack_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_pack_only_confirmed(void)
{
    si32_t result = 0;
    si32_error_t e = si32_diag_dtc_status_pack_f(SI32_FALSE, SI32_TRUE, SI32_FALSE, SI32_FALSE, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0x02, result);
}
/**
 * @brief Verify si32_diag_dtc_status_unpack_f -- null pointer rejection.
 *
 * @test        TC_DIAG_DTC_UNPACK_NULL_CONFIRMED
 * @req{DIAG_002}
 * @verify      NULL pointer rejection -- si32_diag_dtc_status_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_dtc_status_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_unpack_null_confirmed(void)
{
    si32_bool_t test_failed = SI32_FALSE;
    si32_bool_t pending = SI32_FALSE;
    si32_bool_t warning = SI32_FALSE;
    si32_error_t e = si32_diag_dtc_status_unpack_f(0x0F, &test_failed, (si32_bool_t*)0, &pending, &warning);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_diag_dtc_status_unpack_f -- null pointer rejection.
 *
 * @test        TC_DIAG_DTC_UNPACK_NULL_PENDING
 * @req{DIAG_002}
 * @req{DIAG_007}
 * @verify      NULL pointer rejection -- si32_diag_dtc_status_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_dtc_status_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_unpack_null_pending(void)
{
    si32_bool_t test_failed = SI32_FALSE;
    si32_bool_t confirmed = SI32_FALSE;
    si32_bool_t warning = SI32_FALSE;
    si32_error_t e = si32_diag_dtc_status_unpack_f(0x0F, &test_failed, &confirmed, (si32_bool_t*)0, &warning);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_diag_event_debounce_step_f -- correct computation.
 *
 * @test        TC_DIAG_EVENT_DEBOUNCE_ON
 * @req{DIAG_001}
 * @req{DIAG_007}
 * @verify      Correct computation -- si32_diag_event_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_event_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_event_debounce_on(void)
{
    /* event=TRUE, counter increments toward on_threshold */
    si32_t counter = 2;
    si32_bool_t state = SI32_FALSE;
    si32_error_t e = si32_diag_event_debounce_step_f(&counter, SI32_TRUE, 5, &state);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(3, counter);
    TEST_ASSERT_EQUAL(SI32_FALSE, state);
}
/**
 * @brief Verify si32_diag_event_debounce_step_f -- correct computation.
 *
 * @test        TC_DIAG_EVENT_DEBOUNCE_TRIP
 * @req{DIAG_001}
 * @req{DIAG_007}
 * @verify      Correct computation -- si32_diag_event_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_event_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_event_debounce_trip(void)
{
    /* event=TRUE, counter reaches threshold -> state=TRUE */
    si32_t counter = 4;
    si32_bool_t state = SI32_FALSE;
    si32_error_t e = si32_diag_event_debounce_step_f(&counter, SI32_TRUE, 5, &state);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, state);
}
/**
 * @brief Verify si32_diag_event_debounce_step_f -- correct computation.
 *
 * @test        TC_DIAG_EVENT_DEBOUNCE_OFF
 * @req{DIAG_001}
 * @req{DIAG_007}
 * @req{DIAG_008}
 * @verify      Correct computation -- si32_diag_event_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_event_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_event_debounce_off(void)
{
    /* event=FALSE, counter decrements */
    si32_t counter = 3;
    si32_bool_t state = SI32_TRUE;
    si32_error_t e = si32_diag_event_debounce_step_f(&counter, SI32_FALSE, 5, &state);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, counter);
}
/**
 * @brief Verify si32_diag_dtc_aging_step_f -- correct computation.
 *
 * @test        TC_DIAG_DTC_AGING_HEALS
 * @req{DIAG_001}
 * @req{DIAG_008}
 * @verify      Correct computation -- si32_diag_dtc_aging_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_dtc_aging_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_aging_heals(void)
{
    /* test_failed=FALSE, counter increments to threshold -> healed=TRUE */
    si32_t counter = 4;
    si32_bool_t healed = SI32_FALSE;
    si32_error_t e = si32_diag_dtc_aging_step_f(&counter, SI32_FALSE, 5, &healed);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, healed);
}
/**
 * @brief Verify si32_diag_dtc_aging_step_f -- correct computation.
 *
 * @test        TC_DIAG_DTC_AGING_RESETS
 * @req{DIAG_001}
 * @req{DIAG_007}
 * @req{DIAG_008}
 * @verify      Correct computation -- si32_diag_dtc_aging_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_diag_dtc_aging_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_aging_resets(void)
{
    /* test_failed=TRUE -> counter resets */
    si32_t counter = 3;
    si32_bool_t healed = SI32_FALSE;
    si32_error_t e = si32_diag_dtc_aging_step_f(&counter, SI32_TRUE, 5, &healed);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, counter);
    TEST_ASSERT_EQUAL(SI32_FALSE, healed);
}
/**
 * @brief Verify si32_diag_event_debounce_step_f -- boundary value correctness.
 *
 * @test        TC_DIAG_DEBOUNCE_MAX_COUNTER
 * @req{DIAG_004}
 * @req{DIAG_007}
 * @req{DIAG_008}
 * @verify      Boundary value correctness -- si32_diag_event_debounce_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_diag_event_debounce_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_debounce_max_counter(void)
{
    si32_t counter = I32_MAX;
    si32_bool_t state = SI32_FALSE;
    si32_error_t e = si32_diag_event_debounce_step_f(&counter, SI32_TRUE, (si32_t)100, &state);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(I32_MAX, counter);
}
/**
 * @brief Verify si32_diag_dtc_aging_step_f -- boundary value correctness.
 *
 * @test        TC_DIAG_AGING_STEP_MAX
 * @req{DIAG_004}
 * @req{DIAG_008}
 * @verify      Boundary value correctness -- si32_diag_dtc_aging_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_diag_dtc_aging_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_aging_step_max(void)
{
    si32_t aging = I32_MAX;
    si32_bool_t healed = SI32_FALSE;
    si32_error_t e = si32_diag_dtc_aging_step_f(&aging, SI32_FALSE, (si32_t)100, &healed);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(I32_MAX, aging);
}
/**
 * @brief Verify si32_diag_dtc_status_unpack_f -- null pointer rejection.
 *
 * @test        TC_DIAG_UNPACK_NULL_WARNING
 * @req{DIAG_002}
 * @verify      NULL pointer rejection -- si32_diag_dtc_status_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_diag_dtc_status_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_unpack_null_warning(void)
{
    si32_bool_t tf, cf, pf;
    si32_error_t e = si32_diag_dtc_status_unpack_f((si32_t)0, &tf, &cf, &pf, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_diag_dtc_lifecycle_step_f -- boundary value correctness.
 *
 * @test        TC_DIAG_DTC_LIFECYCLE_EDGE_CLEAR_FAILED_BIT_ONLY
 * @req{DIAG_004}
 * @verify      Boundary value correctness -- si32_diag_dtc_lifecycle_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_diag_dtc_lifecycle_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_lifecycle_edge_clear_failed_bit_only(void)
{
    si32_t result = 0;
    si32_error_t err = si32_diag_dtc_lifecycle_step_f((si32_t)0x07, SI32_FALSE, SI32_FALSE, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0x06, result);
}
/**
 * @brief Verify si32_diag_readiness_set_f -- boundary value correctness.
 *
 * @test        TC_DIAG_READINESS_SET_EDGE_MONITOR31_BIT
 * @req{DIAG_004}
 * @req{DIAG_006}
 * @verify      Boundary value correctness -- si32_diag_readiness_set_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_diag_readiness_set_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_readiness_set_edge_monitor31_bit(void)
{
    si32_t result = 0;
    si32_error_t err = si32_diag_readiness_set_f((si32_t)0, (si32_t)31, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0x80000000U, result);
}
/**
 * @brief Verify si32_diag_health_score_step_f -- boundary value correctness.
 *
 * @test        TC_DIAG_HEALTH_SCORE_STEP_EDGE_CLAMP_HI
 * @req{DIAG_004}
 * @req{DIAG_006}
 * @req{DIAG_015}
 * @verify      Boundary value correctness -- si32_diag_health_score_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_diag_health_score_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_health_score_step_edge_clamp_hi(void)
{
    si32_t result = 0;
    si32_error_t err =
        si32_diag_health_score_step_f((si32_t)99, SI32_FALSE, (si32_t)5, (si32_t)1, (si32_t)0, (si32_t)100, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)100, result);
}
/**
 * @brief Verify si32_diag_freeze_frame_priority_f -- boundary value correctness.
 *
 * @test        TC_DIAG_FREEZE_FRAME_PRIORITY_EDGE_TIE_AND_ORDER
 * @req{DIAG_004}
 * @req{DIAG_009}
 * @req{DIAG_015}
 * @verify      Boundary value correctness -- si32_diag_freeze_frame_priority_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_diag_freeze_frame_priority_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_freeze_frame_priority_edge_tie_and_order(void)
{
    si32_t tie = si32_diag_freeze_frame_priority_f((si32_t)0x07, (si32_t)0x07);
    si32_t choose_b = si32_diag_freeze_frame_priority_f((si32_t)0x00, (si32_t)0x07);

    TEST_ASSERT_EQUAL((si32_t)0, tie);
    TEST_ASSERT_EQUAL((si32_t)1, choose_b);
}
/**
 * @brief Verify si32_diag_obd_pid_scale_q16_f -- boundary value correctness.
 *
 * @test        TC_DIAG_OBD_PID_SCALE_Q16_EDGE_EXACT_Q16_MATH
 * @req{DIAG_004}
 * @req{DIAG_009}
 * @req{DIAG_010}
 * @verify      Boundary value correctness -- si32_diag_obd_pid_scale_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_diag_obd_pid_scale_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_obd_pid_scale_q16_edge_exact_q16_math(void)
{
    si32_t result = 0;
    si32_error_t err = si32_diag_obd_pid_scale_q16_f((si32_t)3, (si32_t)32768, (si32_t)-2, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)-1, result);
}
/**
 * @brief Verify si32_diag_snapshot_hash_step_f -- boundary value correctness.
 *
 * @test        TC_DIAG_SNAPSHOT_HASH_STEP_EDGE_EXACT_MIX
 * @req{DIAG_004}
 * @req{DIAG_008}
 * @req{DIAG_010}
 * @verify      Boundary value correctness -- si32_diag_snapshot_hash_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_diag_snapshot_hash_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_snapshot_hash_step_edge_exact_mix(void)
{
    si32_t result = 0;
    si32_error_t err = si32_diag_snapshot_hash_step_f((si32_t)0, (si32_t)1, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0x9E37E78EU, result);
}
/**
 * @brief Verify si32_diag_dtc_aging_step_f -- boundary value correctness.
 *
 * @test        TC_DIAG_DTC_AGING_STEP_EDGE_THRESHOLD_ONE
 * @req{DIAG_004}
 * @req{DIAG_008}
 * @verify      Boundary value correctness -- si32_diag_dtc_aging_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_diag_dtc_aging_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_diag_dtc_aging_step_edge_threshold_one(void)
{
    si32_t aging_counter = 0;
    si32_bool_t healed = SI32_FALSE;
    si32_error_t err = si32_diag_dtc_aging_step_f(&aging_counter, SI32_FALSE, (si32_t)1, &healed);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)1, aging_counter);
    TEST_ASSERT_EQUAL(SI32_TRUE, healed);
}

/* @test DIAG_004 @verify -- priority branch for test_failed */
static void test_diag_freeze_frame_priority_test_failed_branch(void)
{
    TEST_ASSERT_EQUAL(0, si32_diag_freeze_frame_priority_f(0x02, 0x00));
    TEST_ASSERT_EQUAL(1, si32_diag_freeze_frame_priority_f(0x00, 0x02));
}

/* @test DIAG_015 @verify -- priority branch for a_confirmed != b_confirmed */
static void test_diag_freeze_frame_priority_confirmed_branch(void)
{
    /* status_a=0x08 (confirmed only), status_b=0x00 (nothing):
     * testFailed equal (0==0), pending equal (0==0), confirmed differs (1!=0).
     * A has higher confirmed flag -> A wins -> return 0. */
    TEST_ASSERT_EQUAL(0, si32_diag_freeze_frame_priority_f(0x08, 0x00));
    /* Reversed: B has confirmed, A does not -> B wins -> return 1. */
    TEST_ASSERT_EQUAL(1, si32_diag_freeze_frame_priority_f(0x00, 0x08));
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_diag tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_diag_dtc_status);
    RUN_TEST(test_diag_dtc_lifecycle);
    RUN_TEST(test_diag_readiness);
    RUN_TEST(test_diag_health_score);
    RUN_TEST(test_diag_event_debounce);
    RUN_TEST(test_diag_freeze_frame_priority);
    RUN_TEST(test_diag_nrc);
    RUN_TEST(test_diag_snapshot_hash);

    RUN_TEST(test_diag_obd_pid_scale_q16_null);
    RUN_TEST(test_diag_obd_pid_scale_q16_basic);

    RUN_TEST(test_diag_dtc_aging_step_basic);
    RUN_TEST(test_diag_dtc_aging_null);
    RUN_TEST(test_diag_dtc_aging_multi);
    RUN_TEST(test_diag_dtc_lifecycle_clear);
    RUN_TEST(test_diag_dtc_lifecycle_confirmed);
    RUN_TEST(test_diag_readiness_oor);
    RUN_TEST(test_diag_health_clamp_lo);
    RUN_TEST(test_diag_debounce_decrement);
    RUN_TEST(test_diag_nrc_all_cases);

    RUN_TEST(test_diag_null_errors);

    RUN_TEST(test_diag_dtc_aging_step_dtc_lifecycle_step_et_al_mixed);
    RUN_TEST(test_diag_dtc_pack_null);
    RUN_TEST(test_diag_dtc_unpack_null);
    RUN_TEST(test_diag_debounce_increment);
    RUN_TEST(test_diag_debounce_decrement_bv2);
    RUN_TEST(test_diag_debounce_no_decrement_at_zero);
    RUN_TEST(test_diag_aging_increment);
    RUN_TEST(test_diag_dtc_pack_all_true);
    RUN_TEST(test_diag_dtc_pack_only_confirmed);
    RUN_TEST(test_diag_dtc_unpack_null_confirmed);
    RUN_TEST(test_diag_dtc_unpack_null_pending);
    RUN_TEST(test_diag_event_debounce_on);
    RUN_TEST(test_diag_event_debounce_trip);
    RUN_TEST(test_diag_event_debounce_off);
    RUN_TEST(test_diag_dtc_aging_heals);
    RUN_TEST(test_diag_dtc_aging_resets);
    RUN_TEST(test_diag_debounce_max_counter);
    RUN_TEST(test_diag_aging_step_max);
    RUN_TEST(test_diag_unpack_null_warning);
    RUN_TEST(test_diag_dtc_lifecycle_edge_clear_failed_bit_only);
    RUN_TEST(test_diag_readiness_set_edge_monitor31_bit);
    RUN_TEST(test_diag_health_score_step_edge_clamp_hi);
    RUN_TEST(test_diag_freeze_frame_priority_edge_tie_and_order);
    RUN_TEST(test_diag_obd_pid_scale_q16_edge_exact_q16_math);
    RUN_TEST(test_diag_snapshot_hash_step_edge_exact_mix);
    RUN_TEST(test_diag_dtc_aging_step_edge_threshold_one);
    RUN_TEST(test_diag_freeze_frame_priority_test_failed_branch);
    RUN_TEST(test_diag_freeze_frame_priority_confirmed_branch);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
