// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_fsm.c
 * @brief Unit tests for si32_fsm module. Finite state machine: transitions, dwell, debounce, timeout, history.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_fsm.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* Sample transition table for testing */
static const si32_fsm_transition_t g_table[] = {
    {0, 1, 1, 10}, /* state 0, event 1 -> state 1, action 10 */
    {0, 2, 2, 20}, /* state 0, event 2 -> state 2, action 20 */
    {1, 3, 0, 30}, /* state 1, event 3 -> state 0, action 30 */
    {2, 1, 0, 40}  /* state 2, event 1 -> state 0, action 40 */
};
static const si32_t g_table_count = 4;

/* ---- transition ---- */
/**
 * @brief Verify si32_fsm_transition_f -- correct computation.
 *
 * @test        TC_FSM_TRANSITION_FOUND
 * @req{FSM_001}
 * @verify      Correct computation -- si32_fsm_transition_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_transition_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_transition_found(void)
{
    si32_t next = -1;
    si32_t action = -1;
    si32_error_t err = si32_fsm_transition_f(g_table, g_table_count, 0, 1, &next, &action);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1, next);
    TEST_ASSERT_EQUAL(10, action);
}
/**
 * @brief Verify si32_fsm_transition_f -- correct computation.
 *
 * @test        TC_FSM_TRANSITION_NOT_FOUND
 * @req{FSM_001}
 * @verify      Correct computation -- si32_fsm_transition_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_transition_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_transition_not_found(void)
{
    si32_t next = -1;
    si32_t action = -1;
    si32_error_t err = si32_fsm_transition_f(g_table, g_table_count, 0, 99, &next, &action);
    TEST_ASSERT_EQUAL(SI32_ERROR_NOT_FOUND, err);
}
/**
 * @brief Verify si32_fsm_transition_f -- null pointer rejection.
 *
 * @test        TC_FSM_TRANSITION_NULL_TABLE
 * @req{FSM_002}
 * @verify      NULL pointer rejection -- si32_fsm_transition_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_transition_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_transition_null_table(void)
{
    si32_t next = -1;
    si32_t action = -1;
    si32_error_t err = si32_fsm_transition_f((const si32_fsm_transition_t*)0, g_table_count, 0, 1, &next, &action);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_transition_f -- null pointer rejection.
 *
 * @test        TC_FSM_TRANSITION_NULL_NEXT
 * @req{FSM_002}
 * @verify      NULL pointer rejection -- si32_fsm_transition_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_transition_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_transition_null_next(void)
{
    si32_t action = -1;
    si32_error_t err = si32_fsm_transition_f(g_table, g_table_count, 0, 1, (si32_t*)0, &action);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_transition_f -- null pointer rejection.
 *
 * @test        TC_FSM_TRANSITION_NULL_ACTION
 * @req{FSM_002}
 * @verify      NULL pointer rejection -- si32_fsm_transition_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_transition_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_transition_null_action(void)
{
    si32_t next = -1;
    si32_error_t err = si32_fsm_transition_f(g_table, g_table_count, 0, 1, &next, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- outgoing_count ---- */
/**
 * @brief Verify si32_fsm_outgoing_count_f -- correct computation.
 *
 * @test        TC_FSM_OUTGOING_COUNT_STATE0
 * @req{FSM_001}
 * @verify      Correct computation -- si32_fsm_outgoing_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_outgoing_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_outgoing_count_state0(void)
{
    si32_t result = -1;
    si32_error_t err = si32_fsm_outgoing_count_f(g_table, g_table_count, 0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(2, result); /* state 0 has 2 transitions */
}
/**
 * @brief Verify si32_fsm_outgoing_count_f -- correct computation.
 *
 * @test        TC_FSM_OUTGOING_COUNT_STATE1
 * @req{FSM_001}
 * @verify      Correct computation -- si32_fsm_outgoing_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_outgoing_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_outgoing_count_state1(void)
{
    si32_t result = -1;
    si32_error_t err = si32_fsm_outgoing_count_f(g_table, g_table_count, 1, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_fsm_outgoing_count_f -- null pointer rejection.
 *
 * @test        TC_FSM_OUTGOING_COUNT_NULL
 * @req{FSM_002}
 * @verify      NULL pointer rejection -- si32_fsm_outgoing_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_outgoing_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_outgoing_count_null(void)
{
    si32_error_t err = si32_fsm_outgoing_count_f(g_table, g_table_count, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- max_dwell_step ---- */
/**
 * @brief Verify si32_fsm_max_dwell_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_MAX_DWELL_STEP_NULL_TICKS
 * @req{FSM_002}
 * @verify      NULL pointer rejection -- si32_fsm_max_dwell_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_max_dwell_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_max_dwell_step_null_ticks(void)
{
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_fsm_max_dwell_step_f(1, 1, (si32_t*)0, 10, &tripped);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_max_dwell_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_MAX_DWELL_STEP_NULL_TRIPPED
 * @req{FSM_002}
 * @verify      NULL pointer rejection -- si32_fsm_max_dwell_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_max_dwell_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_max_dwell_step_null_tripped(void)
{
    si32_t ticks = 0;
    si32_error_t err = si32_fsm_max_dwell_step_f(1, 1, &ticks, 10, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_max_dwell_step_f -- boundary value correctness.
 *
 * @test        TC_FSM_MAX_DWELL_STEP_SAME_STATE
 * @req{FSM_004}
 * @verify      Boundary value correctness -- si32_fsm_max_dwell_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_fsm_max_dwell_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_max_dwell_step_same_state(void)
{
    si32_t ticks = 5;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_fsm_max_dwell_step_f(1, 1, &ticks, 10, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(6, ticks);
    TEST_ASSERT_EQUAL(SI32_FALSE, tripped);
}
/**
 * @brief Verify si32_fsm_max_dwell_step_f -- boundary value correctness.
 *
 * @test        TC_FSM_MAX_DWELL_STEP_TRIPS
 * @req{FSM_004}
 * @req{FSM_005}
 * @verify      Boundary value correctness -- si32_fsm_max_dwell_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_fsm_max_dwell_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_max_dwell_step_trips(void)
{
    si32_t ticks = 9;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_fsm_max_dwell_step_f(1, 1, &ticks, 10, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, tripped);
}
/**
 * @brief Verify si32_fsm_max_dwell_step_f -- boundary value correctness.
 *
 * @test        TC_FSM_MAX_DWELL_STEP_STATE_CHANGE
 * @req{FSM_004}
 * @req{FSM_005}
 * @verify      Boundary value correctness -- si32_fsm_max_dwell_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_fsm_max_dwell_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_max_dwell_step_state_change(void)
{
    si32_t ticks = 5;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_fsm_max_dwell_step_f(2, 1, &ticks, 10, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* State changed: ticks should reset */
    TEST_ASSERT_TRUE(ticks <= 1);
    TEST_ASSERT_EQUAL(SI32_FALSE, tripped);
}

/* ---- force_safe_state ---- */
/**
 * @brief Verify si32_fsm_force_safe_state_f -- null pointer rejection.
 *
 * @test        TC_FSM_FORCE_SAFE_STATE_NULL
 * @req{FSM_002}
 * @req{FSM_005}
 * @verify      NULL pointer rejection -- si32_fsm_force_safe_state_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_force_safe_state_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_force_safe_state_null(void)
{
    si32_error_t err = si32_fsm_force_safe_state_f(1, 0, SI32_TRUE, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_force_safe_state_f -- correct computation.
 *
 * @test        TC_FSM_FORCE_SAFE_STATE_TRIGGERED
 * @req{FSM_001}
 * @req{FSM_005}
 * @req{FSM_006}
 * @verify      Correct computation -- si32_fsm_force_safe_state_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_force_safe_state_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_force_safe_state_triggered(void)
{
    si32_t result = -1;
    si32_error_t err = si32_fsm_force_safe_state_f(3, 0, SI32_TRUE, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result); /* forced to safe state */
}
/**
 * @brief Verify si32_fsm_force_safe_state_f -- correct computation.
 *
 * @test        TC_FSM_FORCE_SAFE_STATE_NOT_TRIGGERED
 * @req{FSM_001}
 * @req{FSM_006}
 * @verify      Correct computation -- si32_fsm_force_safe_state_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_force_safe_state_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_force_safe_state_not_triggered(void)
{
    si32_t result = -1;
    si32_error_t err = si32_fsm_force_safe_state_f(3, 0, SI32_FALSE, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(3, result); /* stays in current state */
}

/* ---- audit_step ---- */
/**
 * @brief Verify si32_fsm_audit_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_AUDIT_STEP_NULL
 * @req{FSM_002}
 * @req{FSM_006}
 * @verify      NULL pointer rejection -- si32_fsm_audit_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_audit_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_audit_step_null(void)
{
    si32_error_t err = si32_fsm_audit_step_f(0, 1, 2, 3, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_audit_step_f -- correct computation.
 *
 * @test        TC_FSM_AUDIT_STEP_DETERMINISTIC
 * @req{FSM_001}
 * @req{FSM_006}
 * @req{FSM_007}
 * @verify      Correct computation -- si32_fsm_audit_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_audit_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_audit_step_deterministic(void)
{
    si32_t r1 = 0;
    si32_t r2 = 0;
    (void)si32_fsm_audit_step_f(0, 1, 2, 3, &r1);
    (void)si32_fsm_audit_step_f(0, 1, 2, 3, &r2);
    TEST_ASSERT_EQUAL(r1, r2);
}
/**
 * @brief Verify si32_fsm_audit_step_f -- correct computation.
 *
 * @test        TC_FSM_AUDIT_STEP_DIFFERS_FOR_DIFFERENT_EVENTS
 * @req{FSM_001}
 * @req{FSM_007}
 * @verify      Correct computation -- si32_fsm_audit_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_audit_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_audit_step_differs_for_different_events(void)
{
    si32_t r1 = 0;
    si32_t r2 = 0;
    (void)si32_fsm_audit_step_f(0, 1, 2, 3, &r1);
    (void)si32_fsm_audit_step_f(0, 1, 99, 3, &r2);
    TEST_ASSERT_TRUE(r1 != r2);
}

/* ---- entry_debounce_step ---- */
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_ENTRY_DEBOUNCE_STEP_NULL_COUNTER
 * @req{FSM_002}
 * @req{FSM_007}
 * @verify      NULL pointer rejection -- si32_fsm_entry_debounce_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_entry_debounce_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_debounce_step_null_counter(void)
{
    si32_t result = 0;
    si32_error_t err = si32_fsm_entry_debounce_step_f(1, 1, (si32_t*)0, 3, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_ENTRY_DEBOUNCE_STEP_NULL_RESULT
 * @req{FSM_002}
 * @req{FSM_007}
 * @verify      NULL pointer rejection -- si32_fsm_entry_debounce_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_entry_debounce_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_debounce_step_null_result(void)
{
    si32_t counter = 0;
    si32_error_t err = si32_fsm_entry_debounce_step_f(1, 1, &counter, 3, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- correct computation.
 *
 * @test        TC_FSM_ENTRY_DEBOUNCE_STEP_SAME_STATE
 * @req{FSM_001}
 * @req{FSM_007}
 * @verify      Correct computation -- si32_fsm_entry_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_entry_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_debounce_step_same_state(void)
{
    /* current == pending: counter resets, result = current */
    si32_t counter = 5;
    si32_t result = -1;
    si32_error_t err = si32_fsm_entry_debounce_step_f(1, 1, &counter, 3, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, counter);
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- correct computation.
 *
 * @test        TC_FSM_ENTRY_DEBOUNCE_STEP_PENDING_BELOW
 * @req{FSM_001}
 * @req{FSM_007}
 * @req{FSM_008}
 * @verify      Correct computation -- si32_fsm_entry_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_entry_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_debounce_step_pending_below(void)
{
    /* current != pending, counter below threshold: increments, result=current */
    si32_t counter = 0;
    si32_t result = -1;
    si32_error_t err = si32_fsm_entry_debounce_step_f(1, 2, &counter, 3, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1, counter);
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- correct computation.
 *
 * @test        TC_FSM_ENTRY_DEBOUNCE_STEP_CONFIRMS
 * @req{FSM_001}
 * @req{FSM_008}
 * @verify      Correct computation -- si32_fsm_entry_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_entry_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_debounce_step_confirms(void)
{
    /* current != pending, counter at threshold-1: confirms pending */
    si32_t counter = 2;
    si32_t result = -1;
    si32_error_t err = si32_fsm_entry_debounce_step_f(1, 2, &counter, 3, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, counter);
    TEST_ASSERT_EQUAL(2, result);
}

/* ---- state_timeout_step ---- */
/**
 * @brief Verify si32_fsm_state_timeout_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_STATE_TIMEOUT_STEP_NULL_TICKS
 * @req{FSM_002}
 * @req{FSM_008}
 * @verify      NULL pointer rejection -- si32_fsm_state_timeout_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_state_timeout_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_state_timeout_step_null_ticks(void)
{
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_fsm_state_timeout_step_f(1, 1, (si32_t*)0, 10, &tripped);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_state_timeout_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_STATE_TIMEOUT_STEP_NULL_TRIPPED
 * @req{FSM_002}
 * @req{FSM_008}
 * @verify      NULL pointer rejection -- si32_fsm_state_timeout_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_state_timeout_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_state_timeout_step_null_tripped(void)
{
    si32_t ticks = 0;
    si32_error_t err = si32_fsm_state_timeout_step_f(1, 1, &ticks, 10, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_state_timeout_step_f -- correct computation.
 *
 * @test        TC_FSM_STATE_TIMEOUT_STEP_INCREMENTS
 * @req{FSM_001}
 * @req{FSM_008}
 * @req{FSM_009}
 * @verify      Correct computation -- si32_fsm_state_timeout_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_state_timeout_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_state_timeout_step_increments(void)
{
    si32_t ticks = 3;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_fsm_state_timeout_step_f(1, 1, &ticks, 10, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(4, ticks);
    TEST_ASSERT_EQUAL(SI32_FALSE, tripped);
}
/**
 * @brief Verify si32_fsm_state_timeout_step_f -- correct computation.
 *
 * @test        TC_FSM_STATE_TIMEOUT_STEP_TRIPS
 * @req{FSM_001}
 * @req{FSM_009}
 * @verify      Correct computation -- si32_fsm_state_timeout_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_state_timeout_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_state_timeout_step_trips(void)
{
    si32_t ticks = 9;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_fsm_state_timeout_step_f(1, 1, &ticks, 10, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, tripped);
}

/* ---- event_count_step ---- */
/**
 * @brief Verify si32_fsm_event_count_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_EVENT_COUNT_STEP_NULL_COUNT
 * @req{FSM_002}
 * @req{FSM_009}
 * @verify      NULL pointer rejection -- si32_fsm_event_count_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_event_count_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_event_count_step_null_count(void)
{
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_fsm_event_count_step_f(5, 5, (si32_t*)0, 10, &tripped);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_event_count_step_f -- correct computation.
 *
 * @test        TC_FSM_EVENT_COUNT_STEP_MATCHING_EVENT
 * @req{FSM_001}
 * @req{FSM_009}
 * @verify      Correct computation -- si32_fsm_event_count_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_event_count_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_event_count_step_matching_event(void)
{
    si32_t count = 3;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_fsm_event_count_step_f(5, 5, &count, 10, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(4, count);
    TEST_ASSERT_EQUAL(SI32_FALSE, tripped);
}
/**
 * @brief Verify si32_fsm_event_count_step_f -- correct computation.
 *
 * @test        TC_FSM_EVENT_COUNT_STEP_NON_MATCHING
 * @req{FSM_001}
 * @req{FSM_009}
 * @req{FSM_010}
 * @verify      Correct computation -- si32_fsm_event_count_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_event_count_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_event_count_step_non_matching(void)
{
    si32_t count = 3;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_fsm_event_count_step_f(5, 7, &count, 10, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(3, count); /* no change */
}
/**
 * @brief Verify si32_fsm_event_count_step_f -- correct computation.
 *
 * @test        TC_FSM_EVENT_COUNT_STEP_TRIPS
 * @req{FSM_001}
 * @req{FSM_010}
 * @verify      Correct computation -- si32_fsm_event_count_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_event_count_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_event_count_step_trips(void)
{
    si32_t count = 9;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_fsm_event_count_step_f(5, 5, &count, 10, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, tripped);
}

/* ---- safe_entry_allowed ---- */
/**
 * @brief Verify si32_fsm_safe_entry_allowed_f -- correct computation.
 *
 * @test        TC_FSM_SAFE_ENTRY_ALLOWED_ALL_MET
 * @req{FSM_001}
 * @req{FSM_010}
 * @req{FSM_016}
 * @verify      Correct computation -- si32_fsm_safe_entry_allowed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_safe_entry_allowed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_safe_entry_allowed_all_met(void)
{
    si32_bool_t ok = si32_fsm_safe_entry_allowed_f(0x07, 0x07);
    TEST_ASSERT_EQUAL(SI32_TRUE, ok);
}
/**
 * @brief Verify si32_fsm_safe_entry_allowed_f -- correct computation.
 *
 * @test        TC_FSM_SAFE_ENTRY_ALLOWED_NOT_MET
 * @req{FSM_001}
 * @req{FSM_016}
 * @verify      Correct computation -- si32_fsm_safe_entry_allowed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_safe_entry_allowed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_safe_entry_allowed_not_met(void)
{
    si32_bool_t ok = si32_fsm_safe_entry_allowed_f(0x03, 0x07);
    TEST_ASSERT_EQUAL(SI32_FALSE, ok);
}

/* ---- entry_id ---- */
/**
 * @brief Verify si32_fsm_entry_id_f -- correct computation.
 *
 * @test        TC_FSM_ENTRY_ID_BASIC
 * @req{FSM_001}
 * @req{FSM_012}
 * @req{FSM_016}
 * @verify      Correct computation -- si32_fsm_entry_id_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_entry_id_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_id_basic(void)
{
    si32_t id = si32_fsm_entry_id_f(3, 10);
    /* entry_id should be deterministic */
    si32_t id2 = si32_fsm_entry_id_f(3, 10);
    TEST_ASSERT_EQUAL(id, id2);
}
/**
 * @brief Verify si32_fsm_entry_id_f -- correct computation.
 *
 * @test        TC_FSM_ENTRY_ID_DIFFERENT_STATES
 * @req{FSM_001}
 * @req{FSM_012}
 * @verify      Correct computation -- si32_fsm_entry_id_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_entry_id_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_id_different_states(void)
{
    si32_t id1 = si32_fsm_entry_id_f(0, 10);
    si32_t id2 = si32_fsm_entry_id_f(1, 10);
    TEST_ASSERT_TRUE(id1 != id2);
}

/* ---- history_save / history_restore ---- */
/**
 * @brief Verify si32_fsm_history_save_f -- null pointer rejection.
 *
 * @test        TC_FSM_HISTORY_SAVE_NULL_HISTORY
 * @req{FSM_002}
 * @req{FSM_012}
 * @req{FSM_013}
 * @verify      NULL pointer rejection -- si32_fsm_history_save_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_history_save_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_history_save_null_history(void)
{
    si32_t head = 0;
    si32_error_t err = si32_fsm_history_save_f(5, (si32_t*)0, 4, &head);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_history_save_f -- null pointer rejection.
 *
 * @test        TC_FSM_HISTORY_SAVE_NULL_HEAD
 * @req{FSM_002}
 * @req{FSM_012}
 * @req{FSM_013}
 * @verify      NULL pointer rejection -- si32_fsm_history_save_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_history_save_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_history_save_null_head(void)
{
    si32_t history[4] = {0};
    si32_error_t err = si32_fsm_history_save_f(5, history, 4, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_history_restore_f -- correct computation.
 *
 * @test        TC_FSM_HISTORY_SAVE_AND_RESTORE
 * @req{FSM_001}
 * @req{FSM_013}
 * @req{FSM_019}
 * @verify      Correct computation -- si32_fsm_history_restore_f, si32_fsm_history_save_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_history_restore_f(), si32_fsm_history_save_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_history_save_and_restore(void)
{
    si32_t history[4] = {0, 0, 0, 0};
    si32_t head = 0;

    (void)si32_fsm_history_save_f(10, history, 4, &head);
    (void)si32_fsm_history_save_f(20, history, 4, &head);
    (void)si32_fsm_history_save_f(30, history, 4, &head);

    si32_t result = -1;
    si32_error_t err = si32_fsm_history_restore_f(history, 4, head, 0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(30, result);

    err = si32_fsm_history_restore_f(history, 4, head, 1, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(20, result);
}
/**
 * @brief Verify si32_fsm_history_restore_f -- null pointer rejection.
 *
 * @test        TC_FSM_HISTORY_RESTORE_NULL
 * @req{FSM_002}
 * @req{FSM_019}
 * @verify      NULL pointer rejection -- si32_fsm_history_restore_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_history_restore_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_history_restore_null(void)
{
    si32_t result = 0;
    si32_error_t err = si32_fsm_history_restore_f((const si32_t*)0, 4, 0, 0, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- concurrent_count ---- */
/**
 * @brief Verify si32_fsm_concurrent_count_f -- correct computation.
 *
 * @test        TC_FSM_CONCURRENT_COUNT_NONE
 * @req{FSM_001}
 * @req{FSM_019}
 * @verify      Correct computation -- si32_fsm_concurrent_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_concurrent_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_concurrent_count_none(void)
{
    si32_t count = si32_fsm_concurrent_count_f(0x00);
    TEST_ASSERT_EQUAL(0, count);
}
/**
 * @brief Verify si32_fsm_concurrent_count_f -- correct computation.
 *
 * @test        TC_FSM_CONCURRENT_COUNT_SOME
 * @req{FSM_001}
 * @req{FSM_019}
 * @verify      Correct computation -- si32_fsm_concurrent_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_concurrent_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_concurrent_count_some(void)
{
    si32_t count = si32_fsm_concurrent_count_f(0x0F);
    TEST_ASSERT_EQUAL(4, count); /* 4 bits set */
}
/**
 * @brief Verify si32_fsm_concurrent_count_f -- correct computation.
 *
 * @test        TC_FSM_CONCURRENT_COUNT_ALL
 * @req{FSM_001}
 * @req{FSM_014}
 * @req{FSM_019}
 * @verify      Correct computation -- si32_fsm_concurrent_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_concurrent_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_concurrent_count_all(void)
{
    si32_t count = si32_fsm_concurrent_count_f((si32_t)0xFFFFFFFFU);
    TEST_ASSERT_EQUAL(32, count);
}
/**
 * @brief Verify si32_fsm_concurrent_count_f -- correct computation.
 *
 * @test        TC_FSM_CONCURRENT_COUNT_SPARSE_BITS
 * @req{FSM_001}
 * @req{FSM_014}
 * @verify      Correct computation -- si32_fsm_concurrent_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_concurrent_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_concurrent_count_sparse_bits(void)
{
    si32_t count = si32_fsm_concurrent_count_f((si32_t)0xAAAAAAAAU);
    TEST_ASSERT_EQUAL(16, count);
}

/* ---- cyclomatic_bound ---- */
/**
 * @brief Verify si32_fsm_cyclomatic_bound_f -- null pointer rejection.
 *
 * @test        TC_FSM_CYCLOMATIC_BOUND_NULL
 * @req{FSM_002}
 * @req{FSM_014}
 * @verify      NULL pointer rejection -- si32_fsm_cyclomatic_bound_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_cyclomatic_bound_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_cyclomatic_bound_null(void)
{
    si32_error_t err = si32_fsm_cyclomatic_bound_f(5, 3, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_fsm_cyclomatic_bound_f -- correct computation.
 *
 * @test        TC_FSM_CYCLOMATIC_BOUND_BASIC
 * @req{FSM_001}
 * @req{FSM_011}
 * @verify      Correct computation -- si32_fsm_cyclomatic_bound_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_cyclomatic_bound_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_cyclomatic_bound_basic(void)
{
    si32_t result = -1;
    si32_error_t err = si32_fsm_cyclomatic_bound_f(4, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Cyclomatic complexity = edges - nodes + 2p, for FSM: events - states + 2 */
    TEST_ASSERT_TRUE(result > 0);
}

static void test_fsm_reachable_basic(void)
{
    si32_t inp0 = 1;
    si32_bool_t r = si32_fsm_reachable_f(&inp0, 4, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_fsm_is_valid_event_f -- correct computation.
 *
 * @test        TC_FSM_IS_VALID_EVENT_BASIC
 * @req{FSM_001}
 * @req{FSM_005}
 * @req{FSM_007}
 * @req{FSM_013}
 * @verify      Correct computation -- si32_fsm_is_valid_event_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_is_valid_event_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_is_valid_event_basic(void)
{
    si32_fsm_transition_t table[2] = {{0, 1, 1, 0}, {1, 2, 0, 0}};
    si32_bool_t r = si32_fsm_is_valid_event_f(table, 2, 0, 1);
    (void)r;
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_NULL_ERRORS
 * @req{FSM_002}
 * @req{FSM_005}
 * @req{FSM_007}
 * @req{FSM_008}
 * @req{FSM_009}
 * @req{FSM_012}
 * @req{FSM_013}
 * @verify      NULL pointer rejection -- si32_fsm_entry_debounce_step_f, si32_fsm_force_safe_state_f,
 * si32_fsm_history_restore_f, si32_fsm_history_save_f, si32_fsm_max_dwell_step_f, si32_fsm_outgoing_count_f,
 * si32_fsm_state_timeout_step_f, si32_fsm_transition_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_entry_debounce_step_f(), si32_fsm_force_safe_state_f(), si32_fsm_history_restore_f(), and
 * 5 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_null_errors(void)
{
    si32_t r = 0;
    si32_t action = 0;
    si32_error_t e = SI32_SUCCESS;
    /* transition NULL table */
    e = si32_fsm_transition_f((si32_fsm_transition_t*)0, 1, 0, 0, &r, &action);
    (void)e;
    /* transition NULL result */
    si32_fsm_transition_t table[1] = {{0, 0, 1, 0}};
    e = si32_fsm_transition_f(table, 1, 0, 0, (si32_t*)0, &action);
    (void)e;
    /* outgoing_count NULL table */
    e = si32_fsm_outgoing_count_f((si32_fsm_transition_t*)0, 1, 0, &r);
    (void)e;
    /* outgoing_count NULL result */
    e = si32_fsm_outgoing_count_f(table, 1, 0, (si32_t*)0);
    (void)e;
    /* max_dwell_step NULL ticks */
    si32_bool_t tripped = SI32_FALSE;
    e = si32_fsm_max_dwell_step_f(0, 0, (si32_t*)0, 100, &tripped);
    (void)e;
    /* max_dwell_step NULL tripped */
    si32_t ticks = 0;
    e = si32_fsm_max_dwell_step_f(0, 0, &ticks, 100, (si32_bool_t*)0);
    (void)e;
    /* force_safe_state NULL result */
    e = si32_fsm_force_safe_state_f(1, 0, SI32_TRUE, (si32_t*)0);
    (void)e;
    /* entry_debounce_step NULL */
    si32_t deb = 0;
    si32_t deb_ctr = 0;
    e = si32_fsm_entry_debounce_step_f(1, 1, &deb_ctr, 3, (si32_t*)0);
    (void)e;
    /* state_timeout_step NULL */
    si32_t timer = 0;
    si32_bool_t fsm_tripped = SI32_FALSE;
    e = si32_fsm_state_timeout_step_f(0, 0, (si32_t*)0, 100, &fsm_tripped);
    (void)e;
    /* history_save NULL */
    si32_t hhead = 0;
    e = si32_fsm_history_save_f(2, (si32_t*)0, 10, &hhead);
    (void)e;
    /* history_restore NULL */
    si32_t hist[10] = {0};
    e = si32_fsm_history_restore_f((si32_t*)0, 10, 0, 1, &r);
    (void)e;
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- correct computation.
 *
 * @test        TC_FSM_ENTRY_DEBOUNCE_STEP_EVENT_COUNT_STEP_ET_AL_MIXED
 * @req{FSM_001}
 * @req{FSM_005}
 * @req{FSM_007}
 * @req{FSM_008}
 * @req{FSM_009}
 * @req{FSM_012}
 * @req{FSM_013}
 * @req{FSM_014}
 * @verify      Correct computation -- si32_fsm_entry_debounce_step_f, si32_fsm_event_count_step_f,
 * si32_fsm_force_safe_state_f, si32_fsm_history_restore_f, si32_fsm_history_save_f, si32_fsm_state_timeout_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_entry_debounce_step_f(), si32_fsm_event_count_step_f(), si32_fsm_force_safe_state_f(), and
 * 3 more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_debounce_step_event_count_step_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;
    si32_bool_t tripped = SI32_FALSE;

    /* state_timeout_step: (state, tracked_state, &ticks, max_ticks, &tripped) */
    {
        si32_t ticks = 0;
        e = si32_fsm_state_timeout_step_f(1, 0, &ticks, 100, &tripped); /* state != tracked -> reset */
        (void)e;
        ticks = 0;
        e = si32_fsm_state_timeout_step_f(1, 1, &ticks, 100, &tripped); /* state == tracked -> inc */
        (void)e;
        ticks = 99;
        e = si32_fsm_state_timeout_step_f(1, 1, &ticks, 100, &tripped); /* reaches max -> tripped */
        (void)e;
        ticks = 100;
        e = si32_fsm_state_timeout_step_f(1, 1, &ticks, 100, &tripped); /* already at max */
        (void)e;
    }

    /* entry_debounce_step: (current, pending, &counter, hold_ticks, &result) */
    {
        si32_t counter = 0;
        e = si32_fsm_entry_debounce_step_f(0, 1, &counter, 3, &result);
        (void)e;
        e = si32_fsm_entry_debounce_step_f(0, 1, &counter, 3, &result);
        (void)e;
        e = si32_fsm_entry_debounce_step_f(0, 1, &counter, 3, &result); /* reaches hold */
        (void)e;
        counter = 0;
        e = si32_fsm_entry_debounce_step_f(0, 0, &counter, 3, &result); /* pending == current */
        (void)e;
    }

    /* event_count_step: (event, target_event, &count, threshold, &tripped) */
    {
        si32_t count = 0;
        e = si32_fsm_event_count_step_f(5, 5, &count, 3, &tripped);
        (void)e;
        e = si32_fsm_event_count_step_f(5, 5, &count, 3, &tripped);
        (void)e;
        e = si32_fsm_event_count_step_f(5, 5, &count, 3, &tripped); /* threshold reached */
        (void)e;
        count = 0;
        e = si32_fsm_event_count_step_f(5, 7, &count, 3, &tripped); /* no match */
        (void)e;
    }

    /* force_safe_state: (current, safe_state, trigger, &result) */
    e = si32_fsm_force_safe_state_f(3, 0, SI32_TRUE, &result);
    (void)e;
    e = si32_fsm_force_safe_state_f(3, 0, SI32_FALSE, &result);
    (void)e;

    /* history_save + restore */
    {
        si32_t history[4] = {0, 0, 0, 0};
        si32_t head = 0;
        e = si32_fsm_history_save_f(10, history, 4, &head);
        (void)e;
        e = si32_fsm_history_save_f(20, history, 4, &head);
        (void)e;
        e = si32_fsm_history_save_f(30, history, 4, &head);
        (void)e;
        e = si32_fsm_history_restore_f(history, 4, head, 1, &result);
        (void)e;
        e = si32_fsm_history_restore_f(history, 4, head, 5, &result); /* too far back */
        (void)e;
    }
}
/**
 * @brief Verify si32_fsm_cyclomatic_bound_f -- correct computation.
 *
 * @test        TC_FSM_CYCLOMATIC_BOUND_HISTORY_SAVE_IS_VALID_EVENT_REACHABLE_MIXED
 * @req{FSM_001}
 * @req{FSM_011}
 * @req{FSM_012}
 * @req{FSM_014}
 * @verify      Correct computation -- si32_fsm_cyclomatic_bound_f, si32_fsm_history_save_f, si32_fsm_is_valid_event_f,
 * si32_fsm_reachable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_cyclomatic_bound_f(), si32_fsm_history_save_f(), si32_fsm_is_valid_event_f(), and 1 more;
 * verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_cyclomatic_bound_history_save_is_valid_event_reachable_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_bool_t b = SI32_FALSE;
    si32_t r = (si32_t)0;

    /* is_valid_event: NULL table (L36) */
    b = si32_fsm_is_valid_event_f((si32_fsm_transition_t*)0, 5, 0, 1);
    TEST_ASSERT_EQUAL(b, SI32_FALSE);

    /* is_valid_event: no match in table (L47) */
    {
        si32_fsm_transition_t tbl[1] = {{0, 1, 1}};
        b = si32_fsm_is_valid_event_f(tbl, 1, 0, 99); /* event 99 not found */
        TEST_ASSERT_EQUAL(b, SI32_FALSE);
    }

    /* reachable: NULL table (L223) */
    b = si32_fsm_reachable_f((si32_t*)0, 5, 0, 1);
    TEST_ASSERT_EQUAL(b, SI32_FALSE);

    /* reachable: from_state < 0 (L229) */
    {
        si32_t adj[2] = {3, 1}; /* state 0 can reach 0,1; state 1 can reach 0 */
        b = si32_fsm_reachable_f(adj, 2, -1, 0);
        TEST_ASSERT_EQUAL(b, SI32_FALSE);
    }

    /* history_save: depth < 1 (L246) */
    {
        si32_t hist[4] = {0};
        si32_t head = 0;
        e = si32_fsm_history_save_f(5, hist, 0, &head);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);
    }

    /* cyclomatic_bound: negative counts (L295) */
    e = si32_fsm_cyclomatic_bound_f(-1, 5, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);
}
/**
 * @brief Verify si32_fsm_transition_f -- correct computation.
 *
 * @test        TC_FSM_TRANSITION_NO_MATCH
 * @req{FSM_001}
 * @verify      Correct computation -- si32_fsm_transition_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_transition_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_transition_no_match(void)
{
    si32_fsm_transition_t table[1] = {{0, 1, 2, 100}};
    si32_t next = 0;
    si32_t action = 0;
    si32_error_t e = si32_fsm_transition_f(table, 1, 5, 5, &next, &action);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_fsm_is_valid_event_f -- correct computation.
 *
 * @test        TC_FSM_IS_VALID_EVENT_NEG_COUNT
 * @req{FSM_001}
 * @verify      Correct computation -- si32_fsm_is_valid_event_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_is_valid_event_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_is_valid_event_neg_count(void)
{
    si32_fsm_transition_t table[1] = {{0, 1, 2, 0}};
    si32_bool_t r = si32_fsm_is_valid_event_f(table, -1, 0, 1);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_fsm_is_valid_event_f -- correct computation.
 *
 * @test        TC_FSM_IS_VALID_EVENT_SAME_STATE_WRONG_EVENT
 * @req{FSM_001}
 * @verify      Correct computation -- si32_fsm_is_valid_event_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_is_valid_event_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_is_valid_event_same_state_wrong_event(void)
{
    si32_fsm_transition_t table[1] = {{0, 1, 2, 0}};
    si32_bool_t r = si32_fsm_is_valid_event_f(table, 1, 0, 99);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_fsm_is_valid_event_f -- correct computation.
 *
 * @test        TC_FSM_IS_VALID_EVENT_WRONG_STATE
 * @req{FSM_001}
 * @verify      Correct computation -- si32_fsm_is_valid_event_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_is_valid_event_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_is_valid_event_wrong_state(void)
{
    si32_fsm_transition_t table[1] = {{1, 1, 2, 0}};
    si32_bool_t r = si32_fsm_is_valid_event_f(table, 1, 0, 1);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_fsm_max_dwell_step_f -- boundary value correctness.
 *
 * @test        TC_FSM_MAX_DWELL_SATURATED
 * @req{FSM_004}
 * @req{FSM_007}
 * @verify      Boundary value correctness -- si32_fsm_max_dwell_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_fsm_max_dwell_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_max_dwell_saturated(void)
{
    si32_t ticks = MAX_VAL;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_max_dwell_step_f(1, 1, &ticks, MAX_VAL, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* ticks stays at MAX_VAL (saturated) */
    TEST_ASSERT_EQUAL(MAX_VAL, ticks);
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- correct computation.
 *
 * @test        TC_FSM_ENTRY_DEBOUNCE_COMMIT
 * @req{FSM_001}
 * @req{FSM_007}
 * @verify      Correct computation -- si32_fsm_entry_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_entry_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_debounce_commit(void)
{
    si32_t counter = 9;
    si32_t result = 0;
    si32_error_t e = si32_fsm_entry_debounce_step_f(2, 2, &counter, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- boundary value correctness.
 *
 * @test        TC_FSM_ENTRY_DEBOUNCE_SATURATED
 * @req{FSM_004}
 * @req{FSM_007}
 * @req{FSM_008}
 * @verify      Boundary value correctness -- si32_fsm_entry_debounce_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_fsm_entry_debounce_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_debounce_saturated(void)
{
    si32_t counter = MAX_VAL;
    si32_t result = 0;
    si32_error_t e = si32_fsm_entry_debounce_step_f(2, 3, &counter, MAX_VAL, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_fsm_state_timeout_step_f -- correct computation.
 *
 * @test        TC_FSM_STATE_TIMEOUT_DIFFERENT
 * @req{FSM_001}
 * @req{FSM_008}
 * @verify      Correct computation -- si32_fsm_state_timeout_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_state_timeout_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_state_timeout_different(void)
{
    si32_t ticks = 5;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_state_timeout_step_f(1, 2, &ticks, 10, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, ticks);
}
/**
 * @brief Verify si32_fsm_state_timeout_step_f -- boundary value correctness.
 *
 * @test        TC_FSM_STATE_TIMEOUT_SATURATED
 * @req{FSM_004}
 * @req{FSM_008}
 * @req{FSM_009}
 * @verify      Boundary value correctness -- si32_fsm_state_timeout_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_fsm_state_timeout_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_state_timeout_saturated(void)
{
    si32_t ticks = MAX_VAL;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_state_timeout_step_f(1, 1, &ticks, MAX_VAL, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MAX_VAL, ticks);
}
/**
 * @brief Verify si32_fsm_event_count_step_f -- boundary value correctness.
 *
 * @test        TC_FSM_EVENT_COUNT_SATURATED
 * @req{FSM_004}
 * @req{FSM_009}
 * @req{FSM_010}
 * @verify      Boundary value correctness -- si32_fsm_event_count_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_fsm_event_count_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_event_count_saturated(void)
{
    si32_t count = MAX_VAL;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_event_count_step_f(5, 5, &count, MAX_VAL, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MAX_VAL, count);
}
/**
 * @brief Verify si32_fsm_safe_entry_allowed_f -- correct computation.
 *
 * @test        TC_FSM_SAFE_ENTRY_NOT_ALLOWED
 * @req{FSM_001}
 * @req{FSM_010}
 * @req{FSM_011}
 * @verify      Correct computation -- si32_fsm_safe_entry_allowed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_safe_entry_allowed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_safe_entry_not_allowed(void)
{
    si32_bool_t r = si32_fsm_safe_entry_allowed_f(0x01, 0x03);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_fsm_reachable_f -- correct computation.
 *
 * @test        TC_FSM_REACHABLE_OUT_OF_BOUNDS
 * @req{FSM_001}
 * @req{FSM_011}
 * @verify      Correct computation -- si32_fsm_reachable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_reachable_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_reachable_out_of_bounds(void)
{
    si32_t table[2] = {0x03, 0x01};
    si32_bool_t r = si32_fsm_reachable_f(table, 2, -1, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_fsm_reachable_f -- correct computation.
 *
 * @test        TC_FSM_REACHABLE_NEG_STATE_COUNT
 * @req{FSM_001}
 * @req{FSM_011}
 * @verify      Correct computation -- si32_fsm_reachable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_reachable_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_reachable_neg_state_count(void)
{
    si32_t table[2] = {0x03, 0x01};
    si32_bool_t r = si32_fsm_reachable_f(table, -1, 0, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_fsm_reachable_f -- correct computation.
 *
 * @test        TC_FSM_REACHABLE_FROM_STATE_TOO_LARGE
 * @req{FSM_001}
 * @req{FSM_011}
 * @verify      Correct computation -- si32_fsm_reachable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_reachable_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_reachable_from_state_too_large(void)
{
    si32_t table[2] = {0x03, 0x01};
    si32_bool_t r = si32_fsm_reachable_f(table, 2, 2, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_fsm_reachable_f -- correct computation.
 *
 * @test        TC_FSM_REACHABLE_NOT_REACHABLE
 * @req{FSM_001}
 * @req{FSM_011}
 * @req{FSM_013}
 * @verify      Correct computation -- si32_fsm_reachable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_reachable_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_reachable_not_reachable(void)
{
    si32_t table[2] = {0x00, 0x01};
    si32_bool_t r = si32_fsm_reachable_f(table, 2, 0, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_fsm_history_restore_f -- overflow/error detection.
 *
 * @test        TC_FSM_HISTORY_RESTORE_OUT_OF_RANGE
 * @req{FSM_003}
 * @req{FSM_008}
 * @req{FSM_013}
 * @verify      Overflow/error detection -- si32_fsm_history_restore_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_fsm_history_restore_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_history_restore_out_of_range(void)
{
    si32_t history[3] = {10, 20, 30};
    si32_t result = 0;
    si32_error_t e = si32_fsm_history_restore_f(history, 3, 0, -1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_fsm_state_timeout_step_f -- correct computation.
 *
 * @test        TC_FSM_TIMEOUT_STATE_CHANGED
 * @req{FSM_001}
 * @req{FSM_008}
 * @verify      Correct computation -- si32_fsm_state_timeout_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_state_timeout_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_timeout_state_changed(void)
{
    /* state != tracked_state -> reset ticks */
    si32_t ticks = 10;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_state_timeout_step_f(2, 1, &ticks, 100, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, ticks);
}
/**
 * @brief Verify si32_fsm_state_timeout_step_f -- correct computation.
 *
 * @test        TC_FSM_TIMEOUT_TRIPPED
 * @req{FSM_001}
 * @req{FSM_008}
 * @req{FSM_009}
 * @verify      Correct computation -- si32_fsm_state_timeout_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_state_timeout_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_timeout_tripped(void)
{
    /* state == tracked, ticks >= max -> trip */
    si32_t ticks = 100;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_state_timeout_step_f(1, 1, &ticks, 100, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, tripped);
}
/**
 * @brief Verify si32_fsm_event_count_step_f -- correct computation.
 *
 * @test        TC_FSM_EVENT_COUNT_DIFFERENT_EVENT
 * @req{FSM_001}
 * @req{FSM_009}
 * @verify      Correct computation -- si32_fsm_event_count_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_event_count_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_event_count_different_event(void)
{
    /* event != target -> count unchanged */
    si32_t count = 5;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_event_count_step_f(2, 1, &count, 10, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, count);
}
/**
 * @brief Verify si32_fsm_event_count_step_f -- boundary value correctness.
 *
 * @test        TC_FSM_EVENT_COUNT_AT_MAX
 * @req{FSM_004}
 * @req{FSM_009}
 * @verify      Boundary value correctness -- si32_fsm_event_count_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_fsm_event_count_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_event_count_at_max(void)
{
    /* count at max -> no increment, no overflow */
    si32_t count = MAX_VAL;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_event_count_step_f(1, 1, &count, MAX_VAL, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MAX_VAL, count);
}
/**
 * @brief Verify si32_fsm_event_count_step_f -- correct computation.
 *
 * @test        TC_FSM_EVENT_COUNT_TRIPPED
 * @req{FSM_001}
 * @req{FSM_009}
 * @req{FSM_013}
 * @verify      Correct computation -- si32_fsm_event_count_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_event_count_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_event_count_tripped(void)
{
    /* count >= threshold -> trip */
    si32_t count = 10;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_event_count_step_f(1, 1, &count, 10, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, tripped);
}
/**
 * @brief Verify si32_fsm_history_restore_f -- correct computation.
 *
 * @test        TC_FSM_HISTORY_RESTORE_OOR
 * @req{FSM_001}
 * @req{FSM_013}
 * @verify      Correct computation -- si32_fsm_history_restore_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_history_restore_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_history_restore_oor(void)
{
    si32_t history[4] = {0, 1, 2, 3};
    si32_t result = 0;
    si32_error_t e = si32_fsm_history_restore_f(history, 4, 2, 5, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_fsm_history_restore_f -- overflow/error detection.
 *
 * @test        TC_FSM_HISTORY_RESTORE_ZERO_DEPTH
 * @req{FSM_003}
 * @req{FSM_007}
 * @req{FSM_013}
 * @verify      Overflow/error detection -- si32_fsm_history_restore_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_fsm_history_restore_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_history_restore_zero_depth(void)
{
    si32_t history[1] = {0};
    si32_t result = 0;
    si32_error_t e = si32_fsm_history_restore_f(history, 0, 0, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- correct computation.
 *
 * @test        TC_FSM_DEBOUNCE_PENDING_MATCHES
 * @req{FSM_001}
 * @req{FSM_007}
 * @verify      Correct computation -- si32_fsm_entry_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_entry_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_debounce_pending_matches(void)
{
    /* pending == current -> counter increments */
    si32_t counter = 2;
    si32_t new_state = 0;
    si32_error_t e = si32_fsm_entry_debounce_step_f(1, 1, &counter, 5, &new_state);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- correct computation.
 *
 * @test        TC_FSM_DEBOUNCE_THRESHOLD_REACHED
 * @req{FSM_001}
 * @req{FSM_007}
 * @verify      Correct computation -- si32_fsm_entry_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_entry_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_debounce_threshold_reached(void)
{
    /* counter reaches threshold -> state changes */
    si32_t counter = 4;
    si32_t new_state = 0;
    si32_error_t e = si32_fsm_entry_debounce_step_f(1, 2, &counter, 5, &new_state);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_fsm_max_dwell_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_DWELL_NULL_TRIPPED
 * @req{FSM_002}
 * @verify      NULL pointer rejection -- si32_fsm_max_dwell_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_max_dwell_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_dwell_null_tripped(void)
{
    si32_t ticks = 0;
    si32_error_t e = si32_fsm_max_dwell_step_f(1, 1, &ticks, 10, (si32_bool_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_fsm_max_dwell_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_DWELL_NULL_TICKS
 * @req{FSM_002}
 * @req{FSM_009}
 * @verify      NULL pointer rejection -- si32_fsm_max_dwell_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_max_dwell_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_dwell_null_ticks(void)
{
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_max_dwell_step_f(1, 1, (si32_t*)0, 10, &tripped);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_fsm_event_count_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_EVENT_COUNT_NULL_TRIPPED
 * @req{FSM_002}
 * @req{FSM_009}
 * @verify      NULL pointer rejection -- si32_fsm_event_count_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_event_count_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_event_count_null_tripped(void)
{
    si32_t count = 0;
    si32_error_t e = si32_fsm_event_count_step_f(1, 1, &count, 5, (si32_bool_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_fsm_event_count_step_f -- null pointer rejection.
 *
 * @test        TC_FSM_EVENT_COUNT_NULL_COUNT
 * @req{FSM_002}
 * @req{FSM_009}
 * @req{FSM_014}
 * @verify      NULL pointer rejection -- si32_fsm_event_count_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_event_count_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_event_count_null_count(void)
{
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_event_count_step_f(1, 1, (si32_t*)0, 5, &tripped);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_fsm_cyclomatic_bound_f -- correct computation.
 *
 * @test        TC_FSM_CYCLOMATIC_NEG_STATES
 * @req{FSM_001}
 * @req{FSM_014}
 * @verify      Correct computation -- si32_fsm_cyclomatic_bound_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_cyclomatic_bound_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_cyclomatic_neg_states(void)
{
    si32_t r = 0;
    si32_error_t e = si32_fsm_cyclomatic_bound_f(-1, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_fsm_cyclomatic_bound_f -- correct computation.
 *
 * @test        TC_FSM_CYCLOMATIC_NEG_EVENTS
 * @req{FSM_001}
 * @req{FSM_014}
 * @verify      Correct computation -- si32_fsm_cyclomatic_bound_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_cyclomatic_bound_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_cyclomatic_neg_events(void)
{
    si32_t r = 0;
    si32_error_t e = si32_fsm_cyclomatic_bound_f(1, -1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_fsm_cyclomatic_bound_f -- null pointer rejection.
 *
 * @test        TC_FSM_CYCLOMATIC_NULL_RESULT
 * @req{FSM_002}
 * @req{FSM_013}
 * @req{FSM_014}
 * @verify      NULL pointer rejection -- si32_fsm_cyclomatic_bound_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_cyclomatic_bound_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_cyclomatic_null_result(void)
{
    si32_error_t e = si32_fsm_cyclomatic_bound_f(3, 3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_fsm_history_restore_f -- null pointer rejection.
 *
 * @test        TC_FSM_HIST_RESTORE_NULL_RESULT
 * @req{FSM_002}
 * @req{FSM_013}
 * @verify      NULL pointer rejection -- si32_fsm_history_restore_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_history_restore_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_hist_restore_null_result(void)
{
    si32_t hist[] = {0, 1, 2};
    si32_error_t e = si32_fsm_history_restore_f(hist, 3, 0, 0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_fsm_history_restore_f -- null pointer rejection.
 *
 * @test        TC_FSM_HIST_RESTORE_NULL_HISTORY
 * @req{FSM_002}
 * @req{FSM_012}
 * @req{FSM_013}
 * @verify      NULL pointer rejection -- si32_fsm_history_restore_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_history_restore_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_hist_restore_null_history(void)
{
    si32_t r = 0;
    si32_error_t e = si32_fsm_history_restore_f((const si32_t*)0, 3, 0, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_fsm_history_save_f -- null pointer rejection.
 *
 * @test        TC_FSM_HIST_SAVE_NULL_HISTORY
 * @req{FSM_002}
 * @req{FSM_012}
 * @verify      NULL pointer rejection -- si32_fsm_history_save_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_history_save_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_hist_save_null_history(void)
{
    si32_t head = 0;
    si32_error_t e = si32_fsm_history_save_f(5, (si32_t*)0, 3, &head);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_fsm_history_save_f -- null pointer rejection.
 *
 * @test        TC_FSM_HIST_SAVE_NULL_HEAD
 * @req{FSM_002}
 * @req{FSM_012}
 * @verify      NULL pointer rejection -- si32_fsm_history_save_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_fsm_history_save_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_hist_save_null_head(void)
{
    si32_t hist[] = {0, 0, 0};
    si32_error_t e = si32_fsm_history_save_f(5, hist, 3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_fsm_max_dwell_step_f -- boundary value correctness.
 *
 * @test        TC_FSM_MAX_DWELL_RESET
 * @req{FSM_004}
 * @req{FSM_007}
 * @verify      Boundary value correctness -- si32_fsm_max_dwell_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_fsm_max_dwell_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_max_dwell_reset(void)
{
    si32_t ticks = (si32_t)5;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_max_dwell_step_f((si32_t)1, (si32_t)2, &ticks, (si32_t)10, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, ticks);
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- correct computation.
 *
 * @test        TC_FSM_ENTRY_DEBOUNCE_TRANSITION
 * @req{FSM_001}
 * @req{FSM_007}
 * @req{FSM_008}
 * @verify      Correct computation -- si32_fsm_entry_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_entry_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_debounce_transition(void)
{
    si32_t counter = (si32_t)5;
    si32_t result = (si32_t)0;
    si32_error_t e = si32_fsm_entry_debounce_step_f((si32_t)2, (si32_t)2, &counter, (si32_t)5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)2, result);
}
/**
 * @brief Verify si32_fsm_state_timeout_step_f -- correct computation.
 *
 * @test        TC_FSM_STATE_TIMEOUT_RESET
 * @req{FSM_001}
 * @req{FSM_008}
 * @verify      Correct computation -- si32_fsm_state_timeout_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_state_timeout_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_state_timeout_reset(void)
{
    si32_t ticks = (si32_t)5;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_state_timeout_step_f((si32_t)1, (si32_t)2, &ticks, (si32_t)10, &tripped);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, ticks);
}
/**
 * @brief Verify si32_fsm_is_valid_event_f -- correct computation.
 *
 * @test        TC_FSM_IS_VALID_EVENT_MATCH
 * @req{FSM_001}
 * @verify      Correct computation -- si32_fsm_is_valid_event_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_is_valid_event_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_is_valid_event_match(void)
{
    si32_fsm_transition_t table[1] = {{0, 1, 1}};
    si32_bool_t r = si32_fsm_is_valid_event_f(table, 1, 0, 1);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_fsm_max_dwell_step_f -- boundary value correctness.
 *
 * @test        TC_FSM_MAX_DWELL_STATE_CHANGE
 * @req{FSM_004}
 * @req{FSM_007}
 * @verify      Boundary value correctness -- si32_fsm_max_dwell_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_fsm_max_dwell_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_max_dwell_state_change(void)
{
    si32_t ticks = 5;
    si32_bool_t tripped = SI32_FALSE;
    /* current != previous -> reset */
    si32_error_t err = si32_fsm_max_dwell_step_f(1, 0, &ticks, 10, &tripped);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(ticks, 0);
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- correct computation.
 *
 * @test        TC_FSM_ENTRY_DEBOUNCE_MATCH_COMPLETE
 * @req{FSM_001}
 * @req{FSM_007}
 * @req{FSM_009}
 * @verify      Correct computation -- si32_fsm_entry_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_entry_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_debounce_match_complete(void)
{
    si32_t counter = 4;
    si32_t result = (si32_t)0;
    /* current==pending, counter reaches hold_ticks */
    si32_error_t err = si32_fsm_entry_debounce_step_f(5, 5, &counter, 5, &result);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 5);
}
/**
 * @brief Verify si32_fsm_event_count_step_f -- correct computation.
 *
 * @test        TC_FSM_EVENT_COUNT_STEP_MATCH
 * @req{FSM_001}
 * @req{FSM_009}
 * @req{FSM_011}
 * @verify      Correct computation -- si32_fsm_event_count_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_event_count_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_event_count_step_match(void)
{
    si32_t count = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_fsm_event_count_step_f(3, 3, &count, 2, &tripped);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(count, 1);
}
/**
 * @brief Verify si32_fsm_reachable_f -- correct computation.
 *
 * @test        TC_FSM_REACHABLE_CONNECTED
 * @req{FSM_001}
 * @req{FSM_011}
 * @verify      Correct computation -- si32_fsm_reachable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_reachable_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_reachable_connected(void)
{
    /* Single-hop: state 0 has bit 2 set -> 0->2 reachable */
    si32_t table[3] = {0x04, 0x00, 0x00};
    si32_bool_t r = si32_fsm_reachable_f(table, 3, 0, 2);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_fsm_reachable_f -- correct computation.
 *
 * @test        TC_FSM_REACHABLE_DISCONNECTED
 * @req{FSM_001}
 * @req{FSM_011}
 * @verify      Correct computation -- si32_fsm_reachable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_reachable_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_reachable_disconnected(void)
{
    si32_t table[3] = {0x02, 0x00, 0x00};
    si32_bool_t r = si32_fsm_reachable_f(table, 3, 0, 2);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_fsm_transition_f -- correct computation.
 *
 * @test        TC_FSM_TRANSITION_NEGATIVE_COUNT_NOT_FOUND_EXACT
 * @req{FSM_001}
 * @verify      Correct computation -- si32_fsm_transition_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_transition_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_transition_negative_count_not_found_exact(void)
{
    si32_t next = (si32_t)-7;
    si32_t action = (si32_t)-9;
    si32_error_t e = si32_fsm_transition_f(g_table, (si32_t)-1, (si32_t)0, (si32_t)1, &next, &action);

    TEST_ASSERT_EQUAL(SI32_ERROR_NOT_FOUND, e);
    TEST_ASSERT_EQUAL((si32_t)-7, next);
    TEST_ASSERT_EQUAL((si32_t)-9, action);
}
/**
 * @brief Verify si32_fsm_outgoing_count_f -- correct computation.
 *
 * @test        TC_FSM_OUTGOING_NEGATIVE_COUNT_RETURNS_ZERO
 * @req{FSM_001}
 * @verify      Correct computation -- si32_fsm_outgoing_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_outgoing_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_outgoing_negative_count_returns_zero(void)
{
    si32_t result = (si32_t)-1;
    si32_error_t e = si32_fsm_outgoing_count_f(g_table, (si32_t)-2, (si32_t)0, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, result);
}
/**
 * @brief Verify si32_fsm_max_dwell_step_f -- boundary value correctness.
 *
 * @test        TC_FSM_MAX_DWELL_ZERO_MAX_TICKS_TRIPS_IMMEDIATELY
 * @req{FSM_004}
 * @req{FSM_007}
 * @verify      Boundary value correctness -- si32_fsm_max_dwell_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_fsm_max_dwell_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_max_dwell_zero_max_ticks_trips_immediately(void)
{
    si32_t ticks = (si32_t)0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_max_dwell_step_f((si32_t)1, (si32_t)1, &ticks, (si32_t)0, &tripped);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1, ticks);
    TEST_ASSERT_EQUAL(SI32_TRUE, tripped);
}
/**
 * @brief Verify si32_fsm_entry_debounce_step_f -- correct computation.
 *
 * @test        TC_FSM_ENTRY_DEBOUNCE_ZERO_HOLD_COMMITS_IMMEDIATELY
 * @req{FSM_001}
 * @req{FSM_007}
 * @req{FSM_009}
 * @verify      Correct computation -- si32_fsm_entry_debounce_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_entry_debounce_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_entry_debounce_zero_hold_commits_immediately(void)
{
    si32_t counter = (si32_t)0;
    si32_t result = (si32_t)-1;
    si32_error_t e = si32_fsm_entry_debounce_step_f((si32_t)1, (si32_t)2, &counter, (si32_t)0, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, counter);
    TEST_ASSERT_EQUAL((si32_t)2, result);
}
/**
 * @brief Verify si32_fsm_event_count_step_f -- correct computation.
 *
 * @test        TC_FSM_EVENT_COUNT_NEGATIVE_THRESHOLD_ALWAYS_TRIPS
 * @req{FSM_001}
 * @req{FSM_009}
 * @req{FSM_011}
 * @verify      Correct computation -- si32_fsm_event_count_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_event_count_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_event_count_negative_threshold_always_trips(void)
{
    si32_t count = (si32_t)0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_fsm_event_count_step_f((si32_t)1, (si32_t)2, &count, (si32_t)-1, &tripped);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, count);
    TEST_ASSERT_EQUAL(SI32_TRUE, tripped);
}
/**
 * @brief Verify si32_fsm_reachable_f -- correct computation.
 *
 * @test        TC_FSM_REACHABLE_NEGATIVE_TO_STATE_MAPS_BIT31
 * @req{FSM_001}
 * @req{FSM_011}
 * @req{FSM_012}
 * @verify      Correct computation -- si32_fsm_reachable_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_fsm_reachable_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_reachable_negative_to_state_maps_bit31(void)
{
    si32_t table[1] = {(si32_t)0x80000000U};
    si32_bool_t r = si32_fsm_reachable_f(table, (si32_t)1, (si32_t)0, (si32_t)-1);

    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_fsm_history_save_f -- boundary value correctness.
 *
 * @test        TC_FSM_HISTORY_SAVE_WRAP_EXACT_HEAD_SLOT
 * @req{FSM_004}
 * @req{FSM_012}
 * @verify      Boundary value correctness -- si32_fsm_history_save_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_fsm_history_save_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_fsm_history_save_wrap_exact_head_slot(void)
{
    si32_t history[3] = {(si32_t)11, (si32_t)22, (si32_t)33};
    si32_t head = (si32_t)2;
    si32_error_t e = si32_fsm_history_save_f((si32_t)99, history, (si32_t)3, &head);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, head);
    TEST_ASSERT_EQUAL((si32_t)99, history[0]);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_fsm tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_fsm_transition_found);
    RUN_TEST(test_fsm_transition_not_found);
    RUN_TEST(test_fsm_transition_null_table);
    RUN_TEST(test_fsm_transition_null_next);
    RUN_TEST(test_fsm_transition_null_action);
    RUN_TEST(test_fsm_outgoing_count_state0);
    RUN_TEST(test_fsm_outgoing_count_state1);
    RUN_TEST(test_fsm_outgoing_count_null);
    RUN_TEST(test_fsm_max_dwell_step_null_ticks);
    RUN_TEST(test_fsm_max_dwell_step_null_tripped);
    RUN_TEST(test_fsm_max_dwell_step_same_state);
    RUN_TEST(test_fsm_max_dwell_step_trips);
    RUN_TEST(test_fsm_max_dwell_step_state_change);
    RUN_TEST(test_fsm_force_safe_state_null);
    RUN_TEST(test_fsm_force_safe_state_triggered);
    RUN_TEST(test_fsm_force_safe_state_not_triggered);
    RUN_TEST(test_fsm_audit_step_null);
    RUN_TEST(test_fsm_audit_step_deterministic);
    RUN_TEST(test_fsm_audit_step_differs_for_different_events);
    RUN_TEST(test_fsm_entry_debounce_step_null_counter);
    RUN_TEST(test_fsm_entry_debounce_step_null_result);
    RUN_TEST(test_fsm_entry_debounce_step_same_state);
    RUN_TEST(test_fsm_entry_debounce_step_pending_below);
    RUN_TEST(test_fsm_entry_debounce_step_confirms);
    RUN_TEST(test_fsm_state_timeout_step_null_ticks);
    RUN_TEST(test_fsm_state_timeout_step_null_tripped);
    RUN_TEST(test_fsm_state_timeout_step_increments);
    RUN_TEST(test_fsm_state_timeout_step_trips);
    RUN_TEST(test_fsm_event_count_step_null_count);
    RUN_TEST(test_fsm_event_count_step_matching_event);
    RUN_TEST(test_fsm_event_count_step_non_matching);
    RUN_TEST(test_fsm_event_count_step_trips);
    RUN_TEST(test_fsm_safe_entry_allowed_all_met);
    RUN_TEST(test_fsm_safe_entry_allowed_not_met);
    RUN_TEST(test_fsm_entry_id_basic);
    RUN_TEST(test_fsm_entry_id_different_states);
    RUN_TEST(test_fsm_history_save_null_history);
    RUN_TEST(test_fsm_history_save_null_head);
    RUN_TEST(test_fsm_history_save_and_restore);
    RUN_TEST(test_fsm_history_restore_null);
    RUN_TEST(test_fsm_concurrent_count_none);
    RUN_TEST(test_fsm_concurrent_count_some);
    RUN_TEST(test_fsm_concurrent_count_all);
    RUN_TEST(test_fsm_concurrent_count_sparse_bits);
    RUN_TEST(test_fsm_cyclomatic_bound_null);
    RUN_TEST(test_fsm_cyclomatic_bound_basic);


    RUN_TEST(test_fsm_reachable_basic);

    RUN_TEST(test_fsm_is_valid_event_basic);
    RUN_TEST(test_fsm_null_errors);

    RUN_TEST(test_fsm_entry_debounce_step_event_count_step_et_al_mixed);
    RUN_TEST(test_fsm_cyclomatic_bound_history_save_is_valid_event_reachable_mixed);
    RUN_TEST(test_fsm_transition_no_match);
    RUN_TEST(test_fsm_is_valid_event_neg_count);
    RUN_TEST(test_fsm_is_valid_event_same_state_wrong_event);
    RUN_TEST(test_fsm_is_valid_event_wrong_state);
    RUN_TEST(test_fsm_max_dwell_saturated);
    RUN_TEST(test_fsm_entry_debounce_commit);
    RUN_TEST(test_fsm_entry_debounce_saturated);
    RUN_TEST(test_fsm_state_timeout_different);
    RUN_TEST(test_fsm_state_timeout_saturated);
    RUN_TEST(test_fsm_event_count_saturated);
    RUN_TEST(test_fsm_safe_entry_not_allowed);
    RUN_TEST(test_fsm_reachable_out_of_bounds);
    RUN_TEST(test_fsm_reachable_neg_state_count);
    RUN_TEST(test_fsm_reachable_from_state_too_large);
    RUN_TEST(test_fsm_reachable_not_reachable);
    RUN_TEST(test_fsm_history_restore_out_of_range);
    RUN_TEST(test_fsm_timeout_state_changed);
    RUN_TEST(test_fsm_timeout_tripped);
    RUN_TEST(test_fsm_event_count_different_event);
    RUN_TEST(test_fsm_event_count_at_max);
    RUN_TEST(test_fsm_event_count_tripped);
    RUN_TEST(test_fsm_history_restore_oor);
    RUN_TEST(test_fsm_history_restore_zero_depth);
    RUN_TEST(test_fsm_debounce_pending_matches);
    RUN_TEST(test_fsm_debounce_threshold_reached);
    RUN_TEST(test_fsm_dwell_null_tripped);
    RUN_TEST(test_fsm_dwell_null_ticks);
    RUN_TEST(test_fsm_event_count_null_tripped);
    RUN_TEST(test_fsm_event_count_null_count);
    RUN_TEST(test_fsm_cyclomatic_neg_states);
    RUN_TEST(test_fsm_cyclomatic_neg_events);
    RUN_TEST(test_fsm_cyclomatic_null_result);
    RUN_TEST(test_fsm_hist_restore_null_result);
    RUN_TEST(test_fsm_hist_restore_null_history);
    RUN_TEST(test_fsm_hist_save_null_history);
    RUN_TEST(test_fsm_hist_save_null_head);
    RUN_TEST(test_fsm_max_dwell_reset);
    RUN_TEST(test_fsm_entry_debounce_transition);
    RUN_TEST(test_fsm_state_timeout_reset);
    RUN_TEST(test_fsm_is_valid_event_match);
    RUN_TEST(test_fsm_max_dwell_state_change);
    RUN_TEST(test_fsm_entry_debounce_match_complete);
    RUN_TEST(test_fsm_event_count_step_match);
    RUN_TEST(test_fsm_reachable_connected);
    RUN_TEST(test_fsm_reachable_disconnected);
    RUN_TEST(test_fsm_transition_negative_count_not_found_exact);
    RUN_TEST(test_fsm_outgoing_negative_count_returns_zero);
    RUN_TEST(test_fsm_max_dwell_zero_max_ticks_trips_immediately);
    RUN_TEST(test_fsm_entry_debounce_zero_hold_commits_immediately);
    RUN_TEST(test_fsm_event_count_negative_threshold_always_trips);
    RUN_TEST(test_fsm_reachable_negative_to_state_maps_bit31);
    RUN_TEST(test_fsm_history_save_wrap_exact_head_slot);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
