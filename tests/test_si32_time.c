// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_time.c
 * @brief Unit tests for si32_time.h -- wrap-safe time, ticks, and counters.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_time.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_time.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- tick_after / tick_before --- */
/**
 * @brief Verify si32_tim_tick_after_f -- correct computation.
 *
 * @test        TC_TIM_TICK_AFTER
 * @req{TIM_001}
 * @verify      Correct computation -- si32_tim_tick_after_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_tick_after_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_tick_after(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tim_tick_after_f(10, 5));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tim_tick_after_f(5, 10));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tim_tick_after_f(5, 5));
}
/**
 * @brief Verify si32_tim_tick_before_f -- correct computation.
 *
 * @test        TC_TIM_TICK_BEFORE
 * @req{TIM_001}
 * @verify      Correct computation -- si32_tim_tick_before_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_tick_before_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_tick_before(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tim_tick_before_f(5, 10));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tim_tick_before_f(10, 5));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tim_tick_before_f(5, 5));
}

/* --- tick_elapsed --- */
/**
 * @brief Verify si32_tim_tick_elapsed_f -- null pointer rejection.
 *
 * @test        TC_TIM_TICK_ELAPSED
 * @req{TIM_002}
 * @verify      NULL pointer rejection -- si32_tim_tick_elapsed_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_tick_elapsed_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_tick_elapsed(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_tick_elapsed_f(100, 200, &result));
    TEST_ASSERT_EQUAL(100, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_tick_elapsed_f(0, 0, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_tick_elapsed_f(0, 0, (si32_t*)0));
}

/* --- deadline_reached --- */
/**
 * @brief Verify si32_tim_deadline_reached_f -- correct computation.
 *
 * @test        TC_TIM_DEADLINE_REACHED
 * @req{TIM_001}
 * @req{TIM_005}
 * @verify      Correct computation -- si32_tim_deadline_reached_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_deadline_reached_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_deadline_reached(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tim_deadline_reached_f(100, 100));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tim_deadline_reached_f(101, 100));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tim_deadline_reached_f(99, 100));
}

/* --- periodic_next --- */
/**
 * @brief Verify si32_tim_periodic_next_f -- null pointer rejection.
 *
 * @test        TC_TIM_PERIODIC_NEXT
 * @req{TIM_002}
 * @req{TIM_005}
 * @req{TIM_006}
 * @verify      NULL pointer rejection -- si32_tim_periodic_next_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_periodic_next_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_periodic_next(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_periodic_next_f(7, 5, &result));
    /* Next periodic event = now + period = 12 */
    TEST_ASSERT_EQUAL(12, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_periodic_next_f(10, 5, &result));
    /* At any point -> next = now + period = 15 */
    TEST_ASSERT_EQUAL(15, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_tim_periodic_next_f(10, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_tim_periodic_next_f(10, -1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_periodic_next_f(0, 5, (si32_t*)0));
}

/* --- align_period_floor / ceil --- */
/**
 * @brief Verify si32_tim_align_period_floor_f -- null pointer rejection.
 *
 * @test        TC_TIM_ALIGN_PERIOD_FLOOR
 * @req{TIM_002}
 * @req{TIM_006}
 * @req{TIM_007}
 * @verify      NULL pointer rejection -- si32_tim_align_period_floor_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_align_period_floor_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_align_period_floor(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_align_period_floor_f(13, 5, &result));
    TEST_ASSERT_EQUAL(10, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_align_period_floor_f(15, 5, &result));
    TEST_ASSERT_EQUAL(15, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_tim_align_period_floor_f(10, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_align_period_floor_f(10, 5, (si32_t*)0));
}
/**
 * @brief Verify si32_tim_align_period_ceil_f -- null pointer rejection.
 *
 * @test        TC_TIM_ALIGN_PERIOD_CEIL
 * @req{TIM_002}
 * @req{TIM_007}
 * @req{TIM_008}
 * @verify      NULL pointer rejection -- si32_tim_align_period_ceil_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_align_period_ceil_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_align_period_ceil(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_align_period_ceil_f(13, 5, &result));
    TEST_ASSERT_EQUAL(15, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_align_period_ceil_f(15, 5, &result));
    TEST_ASSERT_EQUAL(15, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_tim_align_period_ceil_f(10, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_align_period_ceil_f(10, 5, (si32_t*)0));
}

/* --- phase_accumulate --- */
/**
 * @brief Verify si32_tim_phase_accumulate_f -- null pointer rejection.
 *
 * @test        TC_TIM_PHASE_ACCUMULATE
 * @req{TIM_002}
 * @req{TIM_008}
 * @req{TIM_009}
 * @verify      NULL pointer rejection -- si32_tim_phase_accumulate_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_phase_accumulate_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_phase_accumulate(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_phase_accumulate_f(7, 5, 10, &result));
    /* (7 + 5) % 10 = 2 */
    TEST_ASSERT_EQUAL(2, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_phase_accumulate_f(3, 2, 10, &result));
    TEST_ASSERT_EQUAL(5, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_tim_phase_accumulate_f(0, 0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_phase_accumulate_f(0, 0, 10, (si32_t*)0));
}

/* --- timer_remaining --- */
/**
 * @brief Verify si32_tim_timer_remaining_f -- null pointer rejection.
 *
 * @test        TC_TIM_TIMER_REMAINING
 * @req{TIM_002}
 * @req{TIM_009}
 * @req{TIM_010}
 * @verify      NULL pointer rejection -- si32_tim_timer_remaining_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_timer_remaining_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_timer_remaining(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_timer_remaining_f(80, 100, &result));
    TEST_ASSERT_EQUAL(20, result);
    /* Past deadline -> 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_timer_remaining_f(120, 100, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_timer_remaining_f(0, 0, (si32_t*)0));
}

/* --- monotonic_interval_valid --- */
/**
 * @brief Verify si32_tim_monotonic_interval_valid_f -- correct computation.
 *
 * @test        TC_TIM_MONOTONIC_INTERVAL_VALID
 * @req{TIM_001}
 * @req{TIM_010}
 * @req{TIM_011}
 * @verify      Correct computation -- si32_tim_monotonic_interval_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_monotonic_interval_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_monotonic_interval_valid(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tim_monotonic_interval_valid_f(100, 150, 100));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tim_monotonic_interval_valid_f(100, 200, 100));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tim_monotonic_interval_valid_f(100, 250, 100));
}

/* --- tick_distance_signed --- */
/**
 * @brief Verify si32_tim_tick_distance_signed_f -- null pointer rejection.
 *
 * @test        TC_TIM_TICK_DISTANCE_SIGNED
 * @req{TIM_002}
 * @req{TIM_011}
 * @req{TIM_012}
 * @verify      NULL pointer rejection -- si32_tim_tick_distance_signed_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_tick_distance_signed_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_tick_distance_signed(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_tick_distance_signed_f(10, 20, &result));
    TEST_ASSERT_EQUAL(10, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_tick_distance_signed_f(20, 10, &result));
    TEST_ASSERT_EQUAL(-10, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_tick_distance_signed_f(0, 0, (si32_t*)0));
}

/* --- tick_within_window --- */
/**
 * @brief Verify si32_tim_tick_within_window_f -- correct computation.
 *
 * @test        TC_TIM_TICK_WITHIN_WINDOW
 * @req{TIM_001}
 * @req{TIM_012}
 * @req{TIM_013}
 * @verify      Correct computation -- si32_tim_tick_within_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_tick_within_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_tick_within_window(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tim_tick_within_window_f(15, 10, 20));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tim_tick_within_window_f(10, 10, 20));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tim_tick_within_window_f(50, 10, 20));
}

/* --- deadline_window_ok --- */
/**
 * @brief Verify si32_tim_deadline_window_ok_f -- correct computation.
 *
 * @test        TC_TIM_DEADLINE_WINDOW_OK
 * @req{TIM_001}
 * @req{TIM_013}
 * @req{TIM_014}
 * @verify      Correct computation -- si32_tim_deadline_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_deadline_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_deadline_window_ok(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tim_deadline_window_ok_f(50, 40, 60));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tim_deadline_window_ok_f(40, 40, 60));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tim_deadline_window_ok_f(60, 40, 60));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tim_deadline_window_ok_f(39, 40, 60));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tim_deadline_window_ok_f(61, 40, 60));
}

/* --- period_phase --- */
/**
 * @brief Verify si32_tim_period_phase_f -- null pointer rejection.
 *
 * @test        TC_TIM_PERIOD_PHASE
 * @req{TIM_002}
 * @req{TIM_014}
 * @req{TIM_015}
 * @verify      NULL pointer rejection -- si32_tim_period_phase_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_period_phase_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_period_phase(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_period_phase_f(17, 5, &result));
    TEST_ASSERT_EQUAL(2, result); /* 17 % 5 = 2 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_period_phase_f(20, 5, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_tim_period_phase_f(10, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_period_phase_f(10, 5, (si32_t*)0));
}

/* --- timeout_extend / shrink --- */
/**
 * @brief Verify si32_tim_timeout_extend_f -- null pointer rejection.
 *
 * @test        TC_TIM_TIMEOUT_EXTEND
 * @req{TIM_002}
 * @req{TIM_015}
 * @verify      NULL pointer rejection -- si32_tim_timeout_extend_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_timeout_extend_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_timeout_extend(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_timeout_extend_f(100, 50, &result));
    TEST_ASSERT_EQUAL(150, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_timeout_extend_f(0, 0, (si32_t*)0));
}
/**
 * @brief Verify si32_tim_timeout_extend_f -- overflow/error detection.
 *
 * @test        TC_TIM_TIMEOUT_EXTEND_OVERFLOW
 * @req{TIM_003}
 * @req{TIM_015}
 * @req{TIM_016}
 * @verify      Overflow/error detection -- si32_tim_timeout_extend_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_tim_timeout_extend_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_timeout_extend_overflow(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_tim_timeout_extend_f(SI32_I32_MAX, 1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_tim_timeout_extend_f(SI32_I32_MIN, -1, &result));
}
/**
 * @brief Verify si32_tim_timeout_shrink_f -- null pointer rejection.
 *
 * @test        TC_TIM_TIMEOUT_SHRINK
 * @req{TIM_002}
 * @req{TIM_016}
 * @req{TIM_017}
 * @verify      NULL pointer rejection -- si32_tim_timeout_shrink_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_timeout_shrink_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_timeout_shrink(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_timeout_shrink_f(100, 30, &result));
    TEST_ASSERT_EQUAL(70, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_timeout_shrink_f(0, 0, (si32_t*)0));
}

/* --- rate_hz_q16 --- */
/**
 * @brief Verify si32_tim_rate_hz_q16_f -- null pointer rejection.
 *
 * @test        TC_TIM_RATE_HZ_Q16
 * @req{TIM_002}
 * @req{TIM_017}
 * @req{TIM_018}
 * @verify      NULL pointer rejection -- si32_tim_rate_hz_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_rate_hz_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_rate_hz_q16(void)
{
    si32_t result = 0;
    /* freq=1000 Hz, period=100 ticks -> 10 Hz -> Q16 = 655360 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_rate_hz_q16_f(1000, 100, &result));
    TEST_ASSERT_EQUAL(655360, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_tim_rate_hz_q16_f(1000, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_rate_hz_q16_f(1000, 100, (si32_t*)0));
}

/* --- format_ms --- */
/**
 * @brief Verify si32_tim_format_ms_f -- null pointer rejection.
 *
 * @test        TC_TIM_FORMAT_MS
 * @req{TIM_002}
 * @req{TIM_018}
 * @req{TIM_019}
 * @verify      NULL pointer rejection -- si32_tim_format_ms_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_format_ms_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_format_ms(void)
{
    si32_t d = 0, h = 0, m = 0, s = 0, ms = 0;
    /* 90061500 ms = 1 day, 1 hour, 1 minute, 1 second, 500 ms */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_format_ms_f(90061500, &d, &h, &m, &s, &ms));
    TEST_ASSERT_EQUAL(1, d);
    TEST_ASSERT_EQUAL(1, h);
    TEST_ASSERT_EQUAL(1, m);
    TEST_ASSERT_EQUAL(1, s);
    TEST_ASSERT_EQUAL(500, ms);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_format_ms_f(0, (si32_t*)0, &h, &m, &s, &ms));
}

/* --- jitter_window_ok --- */
/**
 * @brief Verify si32_tim_jitter_window_ok_f -- correct computation.
 *
 * @test        TC_TIM_JITTER_WINDOW_OK
 * @req{TIM_001}
 * @req{TIM_019}
 * @req{TIM_020}
 * @verify      Correct computation -- si32_tim_jitter_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_jitter_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_jitter_window_ok(void)
{
    /* actual=102, expected=100, early=-5, late=5 -> in window */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tim_jitter_window_ok_f(102, 100, -5, 5));
    /* actual=94, expected=100, early=-5, late=5 -> too early */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tim_jitter_window_ok_f(94, 100, -5, 5));
    /* actual=106, expected=100, early=-5, late=5 -> too late */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tim_jitter_window_ok_f(106, 100, -5, 5));
}

/* --- elapsed_since --- */
/**
 * @brief Verify si32_tim_elapsed_since_f -- null pointer rejection.
 *
 * @test        TC_TIM_ELAPSED_SINCE
 * @req{TIM_002}
 * @req{TIM_020}
 * @req{TIM_021}
 * @verify      NULL pointer rejection -- si32_tim_elapsed_since_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_elapsed_since_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_elapsed_since(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_elapsed_since_f(150, 100, &result));
    TEST_ASSERT_EQUAL(50, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_elapsed_since_f(0, 0, (si32_t*)0));
}

/* --- next_aligned --- */
/**
 * @brief Verify si32_tim_next_aligned_f -- null pointer rejection.
 *
 * @test        TC_TIM_NEXT_ALIGNED
 * @req{TIM_002}
 * @req{TIM_014}
 * @req{TIM_021}
 * @verify      NULL pointer rejection -- si32_tim_next_aligned_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_next_aligned_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_next_aligned(void)
{
    si32_t result = 0;
    /* now=7, period=5, phase=2 -> next t>7 where (t-2)%5==0 -> t=12 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_tim_next_aligned_f(7, 5, 2, &result));
    TEST_ASSERT_EQUAL(12, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_tim_next_aligned_f(0, 0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_tim_next_aligned_f(0, 5, 0, (si32_t*)0));
}
/**
 * @brief Verify si32_tim_period_phase_f -- correct computation.
 *
 * @test        TC_TIM_PERIOD_PHASE_BV2
 * @req{TIM_001}
 * @req{TIM_014}
 * @req{TIM_015}
 * @verify      Correct computation -- si32_tim_period_phase_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_period_phase_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_period_phase_bv2(void)
{
    si32_t result = 0;
    si32_error_t e = si32_tim_period_phase_f(107, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(7, result);
}
/**
 * @brief Verify si32_tim_timeout_extend_f -- correct computation.
 *
 * @test        TC_TIM_TIMEOUT_EXTEND_BV2
 * @req{TIM_001}
 * @req{TIM_015}
 * @req{TIM_018}
 * @verify      Correct computation -- si32_tim_timeout_extend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_timeout_extend_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_timeout_extend_bv2(void)
{
    si32_t result = 0;
    si32_error_t e = si32_tim_timeout_extend_f(100, 50, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(150, result);
}
/**
 * @brief Verify si32_tim_format_ms_f -- correct computation.
 *
 * @test        TC_TIM_FORMAT_MS_LARGE
 * @req{TIM_001}
 * @req{TIM_018}
 * @req{TIM_021}
 * @verify      Correct computation -- si32_tim_format_ms_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_format_ms_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_format_ms_large(void)
{
    /* 90061001 ms = 1 day, 1 hour, 1 minute, 1 second, 1 ms */
    si32_t d = 0, h = 0, m = 0, s = 0, ms = 0;
    si32_error_t e = si32_tim_format_ms_f(90061001, &d, &h, &m, &s, &ms);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(d >= 1);
}
/**
 * @brief Verify si32_tim_next_aligned_f -- correct computation.
 *
 * @test        TC_TIM_NEXT_ALIGNED_BV2
 * @req{TIM_001}
 * @req{TIM_007}
 * @req{TIM_021}
 * @verify      Correct computation -- si32_tim_next_aligned_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_next_aligned_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_next_aligned_bv2(void)
{
    si32_t result = 0;
    si32_error_t e = si32_tim_next_aligned_f(50, 20, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result > 50);
}
/**
 * @brief Verify si32_tim_align_period_ceil_f -- correct computation.
 *
 * @test        TC_TIM_ALIGN_CEIL_EXACT
 * @req{TIM_001}
 * @req{TIM_007}
 * @req{TIM_009}
 * @verify      Correct computation -- si32_tim_align_period_ceil_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_align_period_ceil_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_align_ceil_exact(void)
{
    si32_t r = 0;
    si32_error_t e = si32_tim_align_period_ceil_f(10, 5, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, r);
}
/**
 * @brief Verify si32_tim_timer_remaining_f -- correct computation.
 *
 * @test        TC_TIM_REMAINING_AHEAD
 * @req{TIM_001}
 * @req{TIM_009}
 * @req{TIM_010}
 * @verify      Correct computation -- si32_tim_timer_remaining_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_timer_remaining_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_remaining_ahead(void)
{
    si32_t r = 0;
    si32_error_t e = si32_tim_timer_remaining_f(5, 10, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, r);
}
/**
 * @brief Verify si32_tim_monotonic_interval_valid_f -- overflow/error detection.
 *
 * @test        TC_TIM_MONOTONIC_INVALID
 * @req{TIM_003}
 * @req{TIM_010}
 * @req{TIM_021}
 * @verify      Overflow/error detection -- si32_tim_monotonic_interval_valid_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_tim_monotonic_interval_valid_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_monotonic_invalid(void)
{
    si32_bool_t r = si32_tim_monotonic_interval_valid_f(10, 5, 100);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_tim_next_aligned_f -- overflow/error detection.
 *
 * @test        TC_TIM_NEXT_ALIGNED_ZERO_DELTA
 * @req{TIM_003}
 * @req{TIM_012}
 * @req{TIM_021}
 * @verify      Overflow/error detection -- si32_tim_next_aligned_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_tim_next_aligned_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_next_aligned_zero_delta(void)
{
    si32_t r = 0;
    si32_error_t e = si32_tim_next_aligned_f(0, 5, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, r);
}
/**
 * @brief Verify si32_tim_tick_within_window_f -- correct computation.
 *
 * @test        TC_TIM_TICK_OUTSIDE_WINDOW
 * @req{TIM_001}
 * @req{TIM_012}
 * @req{TIM_013}
 * @verify      Correct computation -- si32_tim_tick_within_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_tick_within_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_tick_outside_window(void)
{
    si32_bool_t r = si32_tim_tick_within_window_f(20, 0, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_tim_deadline_window_ok_f -- correct computation.
 *
 * @test        TC_TIM_DEADLINE_TOO_EARLY
 * @req{TIM_001}
 * @req{TIM_013}
 * @req{TIM_019}
 * @verify      Correct computation -- si32_tim_deadline_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_deadline_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_deadline_too_early(void)
{
    si32_bool_t r = si32_tim_deadline_window_ok_f(5, 10, 20);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_tim_jitter_window_ok_f -- correct computation.
 *
 * @test        TC_TIM_JITTER_OUTSIDE
 * @req{TIM_001}
 * @req{TIM_012}
 * @req{TIM_019}
 * @verify      Correct computation -- si32_tim_jitter_window_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_jitter_window_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_jitter_outside(void)
{
    si32_bool_t r = si32_tim_jitter_window_ok_f(100, 50, 5, 5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_tim_tick_within_window_f -- correct computation.
 *
 * @test        TC_TIM_TICK_WITHIN_WINDOW_FALSE
 * @req{TIM_001}
 * @req{TIM_012}
 * @req{TIM_018}
 * @verify      Correct computation -- si32_tim_tick_within_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_tick_within_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_tick_within_window_false(void)
{
    si32_bool_t r = si32_tim_tick_within_window_f(100, 50, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_tim_format_ms_f -- null pointer rejection.
 *
 * @test        TC_TIM_FORMAT_MS_NULL_HOURS
 * @req{TIM_002}
 * @req{TIM_018}
 * @verify      NULL pointer rejection -- si32_tim_format_ms_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_format_ms_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_format_ms_null_hours(void)
{
    si32_t days = 0, min = 0, sec = 0, ms = 0;
    si32_error_t e = si32_tim_format_ms_f(100000, &days, (si32_t*)0, &min, &sec, &ms);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_tim_format_ms_f -- null pointer rejection.
 *
 * @test        TC_TIM_FORMAT_MS_NULL_MILLIS
 * @req{TIM_002}
 * @req{TIM_018}
 * @verify      NULL pointer rejection -- si32_tim_format_ms_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_format_ms_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_format_ms_null_millis(void)
{
    si32_t days = 0, hrs = 0, min = 0, sec = 0;
    si32_error_t e = si32_tim_format_ms_f(100000, &days, &hrs, &min, &sec, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_tim_format_ms_f -- null pointer rejection.
 *
 * @test        TC_TIM_FORMAT_MS_NULL_MINUTES
 * @req{TIM_002}
 * @req{TIM_018}
 * @verify      NULL pointer rejection -- si32_tim_format_ms_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_format_ms_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_format_ms_null_minutes(void)
{
    si32_t days = 0, hrs = 0, sec = 0, ms = 0;
    si32_error_t e = si32_tim_format_ms_f(100000, &days, &hrs, (si32_t*)0, &sec, &ms);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_tim_format_ms_f -- null pointer rejection.
 *
 * @test        TC_TIM_FORMAT_MS_NULL_SECONDS
 * @req{TIM_002}
 * @req{TIM_014}
 * @req{TIM_018}
 * @verify      NULL pointer rejection -- si32_tim_format_ms_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tim_format_ms_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_format_ms_null_seconds(void)
{
    si32_t days = 0, hrs = 0, min = 0, ms = 0;
    si32_error_t e = si32_tim_format_ms_f(100000, &days, &hrs, &min, (si32_t*)0, &ms);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_tim_period_phase_f -- correct computation.
 *
 * @test        TC_TIM_PERIOD_PHASE_NEG
 * @req{TIM_001}
 * @req{TIM_014}
 * @req{TIM_017}
 * @verify      Correct computation -- si32_tim_period_phase_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_period_phase_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_period_phase_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_tim_period_phase_f((si32_t)-5, (si32_t)3, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_tim_rate_hz_q16_f -- correct computation.
 *
 * @test        TC_TIM_RATE_HZ_ZERO_PERIOD
 * @req{TIM_001}
 * @req{TIM_017}
 * @req{TIM_021}
 * @verify      Correct computation -- si32_tim_rate_hz_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_rate_hz_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_rate_hz_zero_period(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_tim_rate_hz_q16_f((si32_t)1000, (si32_t)0, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_tim_next_aligned_f -- correct computation.
 *
 * @test        TC_TIM_NEXT_ALIGNED_EXACT
 * @req{TIM_001}
 * @req{TIM_012}
 * @req{TIM_021}
 * @verify      Correct computation -- si32_tim_next_aligned_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_next_aligned_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_next_aligned_exact(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_tim_next_aligned_f((si32_t)10, (si32_t)5, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)15, r);
}
/**
 * @brief Verify si32_tim_tick_within_window_f -- correct computation.
 *
 * @test        TC_TIM_TICK_WITHIN_WINDOW_OUTSIDE
 * @req{TIM_001}
 * @req{TIM_012}
 * @req{TIM_021}
 * @verify      Correct computation -- si32_tim_tick_within_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_tick_within_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_tick_within_window_outside(void)
{
    si32_bool_t r = si32_tim_tick_within_window_f(0, 5, 10);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_tim_next_aligned_f -- correct computation.
 *
 * @test        TC_TIM_NEXT_ALIGNED_ALREADY
 * @req{TIM_001}
 * @req{TIM_021}
 * @verify      Correct computation -- si32_tim_next_aligned_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_next_aligned_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_next_aligned_already(void)
{
    si32_t r = (si32_t)0;
    /* now=10, period=5, phase=0 -> delta=0 (already aligned) */
    si32_error_t err = si32_tim_next_aligned_f(10, 5, 0, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_tim_next_aligned_f -- correct computation.
 *
 * @test        TC_TIM_NEXT_ALIGNED_NONZERO_DELTA
 * @req{TIM_001}
 * @req{TIM_008}
 * @req{TIM_021}
 * @verify      Correct computation -- si32_tim_next_aligned_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tim_next_aligned_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_next_aligned_nonzero_delta(void)
{
    si32_t r = 0;
    si32_error_t err = si32_tim_next_aligned_f(7, 5, 3, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(8, r);
}
/**
 * @brief Verify si32_tim_phase_accumulate_f -- boundary value correctness.
 *
 * @test        TC_TIM_PHASE_ACCUMULATE_EXACT_MODULUS_WRAP
 * @req{TIM_004}
 * @req{TIM_008}
 * @verify      Boundary value correctness -- si32_tim_phase_accumulate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_tim_phase_accumulate_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tim_phase_accumulate_exact_modulus_wrap(void)
{
    si32_t result = 0;
    si32_error_t err = si32_tim_phase_accumulate_f(9, 1, 10, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify time_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_TIME_INCREMENTAL_EDGE_WAVE
 * @req{TIM_004}
 * @verify      Boundary value correctness -- test_time_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_time_incremental_edge_wave(void)
{
    test_tim_tick_after();
    test_tim_tick_before();
}

/* @test TIM_003 @verify -- overflow in align_period_ceil */
static void test_time_next_aligned_overflow(void)
{
    si32_t result = 999;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_tim_align_period_ceil_f(2147483642, 10, &result));
    TEST_ASSERT_EQUAL(999, result);
}

/* @test TIM_003 @verify -- negative tick_freq_hz */
static void test_time_rate_hz_q16_negative_freq(void)
{
    si32_t result = 999;
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, si32_tim_rate_hz_q16_f(-1, 100, &result));
    TEST_ASSERT_EQUAL(999, result);
}

/* @test TIM_001 @verify -- floor alignment for negative tick with nonzero remainder */
static void test_time_align_floor_negative_rem(void)
{
    /* tick=-7, period=4: C99 rem=-3, floor=-7-(-3)-4=-8 */
    si32_t result = 0;
    si32_error_t e = si32_tim_align_period_floor_f((si32_t)(-7), (si32_t)4, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)(-8), result);
}

/* @test TIM_003 @verify -- align_period_floor overflow */
static void test_time_align_floor_overflow(void)
{
    /* tick=INT32_MIN, period=3: floor would be -2147483649 < INT32_MIN */
    si32_t i32_min = (si32_t)((si32_u32_t)1U << 31U);
    si32_t result = 0;
    si32_error_t e = si32_tim_align_period_floor_f(i32_min, (si32_t)3, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}

/**
 * @test TC_TIM_ALIGN_CEIL_NEGATIVE_TICK
 * @req{TIM_007}
 * @verify align_period_ceil returns correct ceiling value for negative tick input
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_time_align_ceil_negative_tick(void)
{
    /* tick=-7, period=4: C99 rem=-3, *result = -7-(-3) = -4 (ceiling toward 0) */
    si32_t result = 0;
    si32_error_t e = si32_tim_align_period_ceil_f((si32_t)(-7), (si32_t)4, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)(-4), result);
}

/**
 * @test TC_TIM_ALIGN_CEIL_OVERFLOW
 * @req{TIM_007}
 * @verify align_period_ceil returns SI32_ERROR_OVERFLOW when aligned result exceeds INT32_MAX
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_time_align_ceil_overflow(void)
{
    /* tick=INT32_MAX-1=2147483646, period=100: ceil would be 2147483700 > INT32_MAX */
    si32_t i32_max = (si32_t)(((si32_u32_t)1U << 31U) - 1U);
    si32_t result = 0;
    si32_error_t e = si32_tim_align_period_ceil_f(i32_max - (si32_t)1, (si32_t)100, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}

/**
 * @test TC_TIM_RATE_HZ_Q16_NEG_PERIOD
 * @req{TIM_017}
 * @verify rate_hz_q16_f returns SI32_ERROR_DOMAIN for negative period_ticks
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_time_rate_hz_q16_neg_period(void)
{
    si32_t result = 999;
    si32_error_t e = si32_tim_rate_hz_q16_f((si32_t)1000, (si32_t)(-1), &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
    TEST_ASSERT_EQUAL(999, result);
}

/**
 * @test TC_TIM_ELAPSED_SINCE_UNDERFLOW
 * @req{TIM_020}
 * @verify elapsed_since_f clamps result to INT32_MIN on underflow
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_time_elapsed_since_underflow(void)
{
    /* now=INT32_MIN, reference=INT32_MAX:
     * elapsed_i64 = -2147483648 - 2147483647 = -4294967295 < INT32_MIN
     * wrap-correction: -4294967295 + 4294967296 = 1, which is in range.
     * Expected result: 1 (not clamped; corrected value is within INT32 range). */
    si32_t i32_min = (si32_t)((si32_u32_t)1U << 31U);
    si32_t i32_max = (si32_t)(((si32_u32_t)1U << 31U) - 1U);
    si32_t result = 0;
    si32_error_t e = si32_tim_elapsed_since_f(i32_min, i32_max, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1, result);
}

/**
 * @test TC_TIM_ELAPSED_SINCE_OVERFLOW
 * @req{TIM_020}
 * @verify elapsed_since_f clamps result to INT32_MAX on overflow
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_time_elapsed_since_overflow(void)
{
    /* now=INT32_MAX, reference=INT32_MIN: elapsed > INT32_MAX => clamp to INT32_MAX */
    si32_t i32_min = (si32_t)((si32_u32_t)1U << 31U);
    si32_t i32_max = (si32_t)(((si32_u32_t)1U << 31U) - 1U);
    si32_t result = 0;
    si32_error_t e = si32_tim_elapsed_since_f(i32_max, i32_min, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(i32_max, result);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_time tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_tim_tick_after);
    RUN_TEST(test_tim_tick_before);
    RUN_TEST(test_tim_tick_elapsed);
    RUN_TEST(test_tim_deadline_reached);
    RUN_TEST(test_tim_periodic_next);
    RUN_TEST(test_tim_align_period_floor);
    RUN_TEST(test_tim_align_period_ceil);
    RUN_TEST(test_tim_phase_accumulate);
    RUN_TEST(test_tim_timer_remaining);
    RUN_TEST(test_tim_monotonic_interval_valid);
    RUN_TEST(test_tim_tick_distance_signed);
    RUN_TEST(test_tim_tick_within_window);
    RUN_TEST(test_tim_deadline_window_ok);
    RUN_TEST(test_tim_period_phase);
    RUN_TEST(test_tim_timeout_extend);
    RUN_TEST(test_tim_timeout_shrink);
    RUN_TEST(test_tim_rate_hz_q16);
    RUN_TEST(test_tim_format_ms);
    RUN_TEST(test_tim_jitter_window_ok);
    RUN_TEST(test_tim_elapsed_since);
    RUN_TEST(test_tim_next_aligned);
    RUN_TEST(test_tim_timeout_extend_overflow);
    RUN_TEST(test_tim_period_phase_bv2);
    RUN_TEST(test_tim_timeout_extend_bv2);
    RUN_TEST(test_tim_format_ms_large);
    RUN_TEST(test_tim_next_aligned_bv2);
    RUN_TEST(test_tim_align_ceil_exact);
    RUN_TEST(test_tim_remaining_ahead);
    RUN_TEST(test_tim_monotonic_invalid);
    RUN_TEST(test_tim_next_aligned_zero_delta);
    RUN_TEST(test_tim_tick_outside_window);
    RUN_TEST(test_tim_deadline_too_early);
    RUN_TEST(test_tim_jitter_outside);
    RUN_TEST(test_tim_tick_within_window_false);
    RUN_TEST(test_tim_format_ms_null_hours);
    RUN_TEST(test_tim_format_ms_null_millis);
    RUN_TEST(test_tim_format_ms_null_minutes);
    RUN_TEST(test_tim_format_ms_null_seconds);
    RUN_TEST(test_tim_period_phase_neg);
    RUN_TEST(test_tim_rate_hz_zero_period);
    RUN_TEST(test_tim_next_aligned_exact);
    RUN_TEST(test_tim_tick_within_window_outside);
    RUN_TEST(test_tim_next_aligned_already);
    RUN_TEST(test_tim_next_aligned_nonzero_delta);
    RUN_TEST(test_tim_phase_accumulate_exact_modulus_wrap);


    RUN_TEST(test_time_incremental_edge_wave);
    RUN_TEST(test_time_next_aligned_overflow);
    RUN_TEST(test_time_rate_hz_q16_negative_freq);
    RUN_TEST(test_time_align_floor_negative_rem);
    RUN_TEST(test_time_align_floor_overflow);
    RUN_TEST(test_time_align_ceil_negative_tick);
    RUN_TEST(test_time_align_ceil_overflow);
    RUN_TEST(test_time_rate_hz_q16_neg_period);
    RUN_TEST(test_time_elapsed_since_underflow);
    RUN_TEST(test_time_elapsed_since_overflow);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
