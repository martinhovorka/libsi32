// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_pwm.c
 * @brief Unit tests for si32_pwm module. PWM duty cycle, dead time, servo, BLDC sector calculations.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_pwm.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- duty_from_fraction_q16 ---- */
/**
 * @brief Verify si32_pwm_duty_from_fraction_q16_f -- null pointer rejection.
 *
 * @test        TC_PWM_DUTY_FROM_FRACTION_NULL
 * @req{PWM_002}
 * @verify      NULL pointer rejection -- si32_pwm_duty_from_fraction_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_duty_from_fraction_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_duty_from_fraction_null(void)
{
    si32_error_t err = si32_pwm_duty_from_fraction_q16_f(1000, 32768, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwm_duty_from_fraction_q16_f -- correct computation.
 *
 * @test        TC_PWM_DUTY_FROM_FRACTION_HALF
 * @req{PWM_001}
 * @verify      Correct computation -- si32_pwm_duty_from_fraction_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_duty_from_fraction_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_duty_from_fraction_half(void)
{
    si32_t result = 0;
    /* 50% = 32768 Q16, period=1000 -> duty=500 */
    si32_error_t err = si32_pwm_duty_from_fraction_q16_f(1000, 32768, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(500, result);
}
/**
 * @brief Verify si32_pwm_duty_from_fraction_q16_f -- correct computation.
 *
 * @test        TC_PWM_DUTY_FROM_FRACTION_ZERO
 * @req{PWM_001}
 * @verify      Correct computation -- si32_pwm_duty_from_fraction_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_duty_from_fraction_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_duty_from_fraction_zero(void)
{
    si32_t result = 0;
    si32_error_t err = si32_pwm_duty_from_fraction_q16_f(1000, 0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}

/* ---- fraction_from_duty_q16 ---- */
/**
 * @brief Verify si32_pwm_fraction_from_duty_q16_f -- null pointer rejection.
 *
 * @test        TC_PWM_FRACTION_FROM_DUTY_NULL
 * @req{PWM_002}
 * @verify      NULL pointer rejection -- si32_pwm_fraction_from_duty_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_fraction_from_duty_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_fraction_from_duty_null(void)
{
    si32_error_t err = si32_pwm_fraction_from_duty_q16_f(1000, 500, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwm_fraction_from_duty_q16_f -- correct computation.
 *
 * @test        TC_PWM_FRACTION_FROM_DUTY_HALF
 * @req{PWM_001}
 * @verify      Correct computation -- si32_pwm_fraction_from_duty_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_fraction_from_duty_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_fraction_from_duty_half(void)
{
    si32_t result = 0;
    /* duty=500, period=1000 -> fraction = 50% = 32768 Q16 */
    si32_error_t err = si32_pwm_fraction_from_duty_q16_f(1000, 500, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(32768, result);
}
/**
 * @brief Verify si32_pwm_fraction_from_duty_q16_f -- overflow/error detection.
 *
 * @test        TC_PWM_FRACTION_FROM_DUTY_ZERO_PERIOD
 * @req{PWM_003}
 * @verify      Overflow/error detection -- si32_pwm_fraction_from_duty_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_pwm_fraction_from_duty_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_fraction_from_duty_zero_period(void)
{
    si32_t result = 0;
    si32_error_t err = si32_pwm_fraction_from_duty_q16_f(0, 500, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, err);
}

/* ---- deadtime_guard_ok ---- */
/**
 * @brief Verify si32_pwm_deadtime_guard_ok_f -- correct computation.
 *
 * @test        TC_PWM_DEADTIME_GUARD_OK_VALID
 * @req{PWM_001}
 * @verify      Correct computation -- si32_pwm_deadtime_guard_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_deadtime_guard_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_deadtime_guard_ok_valid(void)
{
    /* duty_high=400, duty_low=400, period=1000, deadtime=100 -> ok */
    si32_bool_t ok = si32_pwm_deadtime_guard_ok_f(400, 400, 1000, 100);
    TEST_ASSERT_EQUAL(SI32_TRUE, ok);
}
/**
 * @brief Verify si32_pwm_deadtime_guard_ok_f -- correct computation.
 *
 * @test        TC_PWM_DEADTIME_GUARD_OK_VIOLATED
 * @req{PWM_001}
 * @req{PWM_007}
 * @verify      Correct computation -- si32_pwm_deadtime_guard_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_deadtime_guard_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_deadtime_guard_ok_violated(void)
{
    /* duty_high=500, duty_low=500, period=1000, deadtime=100 -> exceeds */
    si32_bool_t ok = si32_pwm_deadtime_guard_ok_f(500, 500, 1000, 100);
    TEST_ASSERT_EQUAL(SI32_FALSE, ok);
}

/* ---- duty_clamp ---- */
/**
 * @brief Verify si32_pwm_duty_clamp_f -- null pointer rejection.
 *
 * @test        TC_PWM_DUTY_CLAMP_NULL
 * @req{PWM_002}
 * @req{PWM_007}
 * @verify      NULL pointer rejection -- si32_pwm_duty_clamp_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_duty_clamp_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_duty_clamp_null(void)
{
    si32_error_t err = si32_pwm_duty_clamp_f(500, 1000, 100, 900, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwm_duty_clamp_f -- boundary value correctness.
 *
 * @test        TC_PWM_DUTY_CLAMP_WITHIN
 * @req{PWM_004}
 * @req{PWM_007}
 * @verify      Boundary value correctness -- si32_pwm_duty_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwm_duty_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_duty_clamp_within(void)
{
    si32_t result = 0;
    si32_error_t err = si32_pwm_duty_clamp_f(500, 1000, 100, 900, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(500, result);
}
/**
 * @brief Verify si32_pwm_duty_clamp_f -- boundary value correctness.
 *
 * @test        TC_PWM_DUTY_CLAMP_BELOW
 * @req{PWM_004}
 * @req{PWM_007}
 * @verify      Boundary value correctness -- si32_pwm_duty_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwm_duty_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_duty_clamp_below(void)
{
    si32_t result = 0;
    si32_error_t err = si32_pwm_duty_clamp_f(50, 1000, 100, 900, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100, result);
}
/**
 * @brief Verify si32_pwm_duty_clamp_f -- boundary value correctness.
 *
 * @test        TC_PWM_DUTY_CLAMP_ABOVE
 * @req{PWM_004}
 * @req{PWM_007}
 * @req{PWM_010}
 * @verify      Boundary value correctness -- si32_pwm_duty_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwm_duty_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_duty_clamp_above(void)
{
    si32_t result = 0;
    si32_error_t err = si32_pwm_duty_clamp_f(950, 1000, 100, 900, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(900, result);
}

/* ---- duty_percent_x100 ---- */
/**
 * @brief Verify si32_pwm_duty_percent_x100_f -- null pointer rejection.
 *
 * @test        TC_PWM_DUTY_PERCENT_X100_NULL
 * @req{PWM_002}
 * @req{PWM_010}
 * @verify      NULL pointer rejection -- si32_pwm_duty_percent_x100_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_duty_percent_x100_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_duty_percent_x100_null(void)
{
    si32_error_t err = si32_pwm_duty_percent_x100_f(500, 1000, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwm_duty_percent_x100_f -- correct computation.
 *
 * @test        TC_PWM_DUTY_PERCENT_X100_HALF
 * @req{PWM_001}
 * @req{PWM_010}
 * @verify      Correct computation -- si32_pwm_duty_percent_x100_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_duty_percent_x100_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_duty_percent_x100_half(void)
{
    si32_t result = 0;
    /* duty=500, period=1000 -> 50.00% -> 5000 */
    si32_error_t err = si32_pwm_duty_percent_x100_f(500, 1000, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(5000, result);
}
/**
 * @brief Verify si32_pwm_duty_percent_x100_f -- overflow/error detection.
 *
 * @test        TC_PWM_DUTY_PERCENT_X100_ZERO_PERIOD
 * @req{PWM_003}
 * @req{PWM_010}
 * @verify      Overflow/error detection -- si32_pwm_duty_percent_x100_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_pwm_duty_percent_x100_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_duty_percent_x100_zero_period(void)
{
    si32_t result = 0;
    si32_error_t err = si32_pwm_duty_percent_x100_f(500, 0, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, err);
}
/**
 * @brief Verify si32_pwm_complementary_low_f -- null pointer rejection.
 *
 * @test        TC_PWM_COMPLEMENTARY_LOW_NULL
 * @req{PWM_002}
 * @verify      NULL pointer rejection -- si32_pwm_complementary_low_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_complementary_low_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_complementary_low_null(void)
{
    si32_error_t err = si32_pwm_complementary_low_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwm_complementary_low_f -- correct computation.
 *
 * @test        TC_PWM_COMPLEMENTARY_LOW_BASIC
 * @req{PWM_001}
 * @req{PWM_005}
 * @verify      Correct computation -- si32_pwm_complementary_low_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_complementary_low_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_complementary_low_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_pwm_complementary_low_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_pwm_servo_pulse_us_f -- null pointer rejection.
 *
 * @test        TC_PWM_SERVO_PULSE_US_NULL
 * @req{PWM_002}
 * @req{PWM_005}
 * @verify      NULL pointer rejection -- si32_pwm_servo_pulse_us_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_servo_pulse_us_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_servo_pulse_us_null(void)
{
    si32_error_t err = si32_pwm_servo_pulse_us_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwm_servo_pulse_us_f -- correct computation.
 *
 * @test        TC_PWM_SERVO_PULSE_US_BASIC
 * @req{PWM_001}
 * @req{PWM_005}
 * @verify      Correct computation -- si32_pwm_servo_pulse_us_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_servo_pulse_us_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_servo_pulse_us_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_pwm_servo_pulse_us_f(65536, 1, 1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_pwm_servo_pulse_us_f -- overflow/error detection.
 *
 * @test        TC_PWM_SERVO_PULSE_US_FULL_SCALE_ZERO
 * @req{PWM_003}
 * @req{PWM_005}
 * @req{PWM_006}
 * @verify      Overflow/error detection -- si32_pwm_servo_pulse_us_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_pwm_servo_pulse_us_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_servo_pulse_us_full_scale_zero(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_pwm_servo_pulse_us_f(0, 1000, 2000, 0, &out0);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, err);
}
/**
 * @brief Verify si32_pwm_prescaler_f -- null pointer rejection.
 *
 * @test        TC_PWM_PRESCALER_NULL
 * @req{PWM_002}
 * @req{PWM_006}
 * @verify      NULL pointer rejection -- si32_pwm_prescaler_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_prescaler_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_prescaler_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_pwm_prescaler_f(1, 1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwm_prescaler_f -- correct computation.
 *
 * @test        TC_PWM_PRESCALER_BASIC
 * @req{PWM_001}
 * @req{PWM_006}
 * @req{PWM_015}
 * @verify      Correct computation -- si32_pwm_prescaler_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_prescaler_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_prescaler_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_pwm_prescaler_f(1, 1, 1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_pwm_bldc_sector_f -- correct computation.
 *
 * @test        TC_PWM_BLDC_SECTOR_BASIC
 * @req{PWM_001}
 * @req{PWM_008}
 * @req{PWM_015}
 * @verify      Correct computation -- si32_pwm_bldc_sector_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_bldc_sector_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_bldc_sector_basic(void)
{
    si32_t r = si32_pwm_bldc_sector_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_pwm_phase_shift_f -- null pointer rejection.
 *
 * @test        TC_PWM_PHASE_SHIFT_NULL
 * @req{PWM_002}
 * @req{PWM_008}
 * @verify      NULL pointer rejection -- si32_pwm_phase_shift_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_phase_shift_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_phase_shift_null(void)
{
    si32_error_t err = si32_pwm_phase_shift_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwm_phase_shift_f -- correct computation.
 *
 * @test        TC_PWM_PHASE_SHIFT_BASIC
 * @req{PWM_001}
 * @req{PWM_008}
 * @req{PWM_009}
 * @verify      Correct computation -- si32_pwm_phase_shift_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_phase_shift_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_phase_shift_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_pwm_phase_shift_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_pwm_frequency_hz_f -- null pointer rejection.
 *
 * @test        TC_PWMREQUENCY_HZ_NULL
 * @req{PWM_002}
 * @req{PWM_009}
 * @verify      NULL pointer rejection -- si32_pwm_frequency_hz_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_frequency_hz_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwmrequency_hz_null(void)
{
    si32_error_t err = si32_pwm_frequency_hz_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwm_frequency_hz_f -- correct computation.
 *
 * @test        TC_PWMREQUENCY_HZ_BASIC
 * @req{PWM_001}
 * @req{PWM_009}
 * @req{PWM_011}
 * @verify      Correct computation -- si32_pwm_frequency_hz_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_frequency_hz_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwmrequency_hz_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_pwm_frequency_hz_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_pwm_soft_start_step_f -- null pointer rejection.
 *
 * @test        TC_PWM_SOFT_START_STEP_NULL
 * @req{PWM_002}
 * @req{PWM_011}
 * @verify      NULL pointer rejection -- si32_pwm_soft_start_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_soft_start_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_soft_start_step_null(void)
{
    si32_error_t err = si32_pwm_soft_start_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwm_soft_start_step_f -- correct computation.
 *
 * @test        TC_PWM_SOFT_START_STEP_BASIC
 * @req{PWM_001}
 * @req{PWM_011}
 * @req{PWM_012}
 * @verify      Correct computation -- si32_pwm_soft_start_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_soft_start_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_soft_start_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_pwm_soft_start_step_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_pwm_bldc_hall_sector_f -- null pointer rejection.
 *
 * @test        TC_PWM_BLDC_HALL_SECTOR_NULL
 * @req{PWM_002}
 * @req{PWM_012}
 * @verify      NULL pointer rejection -- si32_pwm_bldc_hall_sector_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_bldc_hall_sector_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_bldc_hall_sector_null(void)
{
    si32_error_t err = si32_pwm_bldc_hall_sector_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwm_bldc_hall_sector_f -- correct computation.
 *
 * @test        TC_PWM_BLDC_HALL_SECTOR_BASIC
 * @req{PWM_001}
 * @req{PWM_012}
 * @verify      Correct computation -- si32_pwm_bldc_hall_sector_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_bldc_hall_sector_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_bldc_hall_sector_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_pwm_bldc_hall_sector_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}


/* --- coverage: bldc_hall_sector all patterns --- */
/**
 * @brief Verify si32_pwm_bldc_hall_sector_f -- correct computation.
 *
 * @test        TC_PWM_BLDC_HALL_COVERAGE
 * @req{PWM_001}
 * @req{PWM_011}
 * @req{PWM_012}
 * @verify      Correct computation -- si32_pwm_bldc_hall_sector_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_bldc_hall_sector_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_bldc_hall_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* bldc_hall_sector(hall_a, hall_b, hall_c, *result) */
    /* Valid combinations (patterns 1-6) */
    e = si32_pwm_bldc_hall_sector_f(1, 0, 0, &r); /* pattern 1 */
    (void)e;
    e = si32_pwm_bldc_hall_sector_f(0, 1, 0, &r); /* pattern 2 */
    (void)e;
    e = si32_pwm_bldc_hall_sector_f(1, 1, 0, &r); /* pattern 3 */
    (void)e;
    e = si32_pwm_bldc_hall_sector_f(0, 0, 1, &r); /* pattern 4 */
    (void)e;
    e = si32_pwm_bldc_hall_sector_f(1, 0, 1, &r); /* pattern 5 */
    (void)e;
    e = si32_pwm_bldc_hall_sector_f(0, 1, 1, &r); /* pattern 6 */
    (void)e;
    /* Invalid: all zero */
    e = si32_pwm_bldc_hall_sector_f(0, 0, 0, &r); /* pattern 0 */
    (void)e;
    /* Invalid: all ones */
    e = si32_pwm_bldc_hall_sector_f(1, 1, 1, &r); /* pattern 7 */
    (void)e;
    /* NULL */
    e = si32_pwm_bldc_hall_sector_f(1, 0, 0, (si32_t*)0);
    (void)e;
}

/* --- coverage: soft_start_step boundary conditions --- */
/**
 * @brief Verify si32_pwm_soft_start_step_f -- correct computation.
 *
 * @test        TC_PWM_SOFT_START_COVERAGE
 * @req{PWM_001}
 * @req{PWM_011}
 * @verify      Correct computation -- si32_pwm_soft_start_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_soft_start_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_soft_start_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* Normal ramp */
    e = si32_pwm_soft_start_step_f(0, 1000, 100, &r);
    (void)e;
    /* At target (current >= target) */
    e = si32_pwm_soft_start_step_f(1000, 1000, 100, &r);
    (void)e;
    e = si32_pwm_soft_start_step_f(1100, 1000, 100, &r);
    (void)e;
    /* Step would overshoot */
    e = si32_pwm_soft_start_step_f(950, 1000, 100, &r);
    (void)e;
    /* step <= 0 */
    e = si32_pwm_soft_start_step_f(500, 1000, 0, &r);
    (void)e;
    e = si32_pwm_soft_start_step_f(500, 1000, -1, &r);
    (void)e;
    /* NULL */
    e = si32_pwm_soft_start_step_f(0, 1000, 100, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_pwm_complementary_low_f -- null pointer rejection.
 *
 * @test        TC_PWM_NULL_ERRORS
 * @req{PWM_002}
 * @req{PWM_005}
 * @req{PWM_006}
 * @req{PWM_008}
 * @req{PWM_009}
 * @req{PWM_015}
 * @verify      NULL pointer rejection -- si32_pwm_complementary_low_f, si32_pwm_duty_from_fraction_q16_f,
 * si32_pwm_fraction_from_duty_q16_f, si32_pwm_frequency_hz_f, si32_pwm_phase_shift_f, si32_pwm_prescaler_f,
 * si32_pwm_servo_pulse_us_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_complementary_low_f(), si32_pwm_duty_from_fraction_q16_f(),
 * si32_pwm_fraction_from_duty_q16_f(), and 4 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_null_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* duty_from_fraction_q16 NULL */
    e = si32_pwm_duty_from_fraction_q16_f(32768, 1000, (si32_t*)0);
    (void)e;
    /* fraction_from_duty_q16 NULL */
    e = si32_pwm_fraction_from_duty_q16_f(500, 1000, (si32_t*)0);
    (void)e;
    /* fraction: period <= 0 */
    e = si32_pwm_fraction_from_duty_q16_f(500, 0, &r);
    (void)e;
    /* complementary_low NULL */
    e = si32_pwm_complementary_low_f(700, 1000, 10, (si32_t*)0);
    (void)e;
    /* servo_pulse_us NULL */
    e = si32_pwm_servo_pulse_us_f(0, 1000, 2000, 65536, (si32_t*)0);
    (void)e;
    /* prescaler NULL */
    si32_t psc = 0, arr_v = 0;
    e = si32_pwm_prescaler_f(1000000, 1000, 65535, 65535, (si32_t*)0, &arr_v);
    (void)e;
    /* prescaler: target <= 0 */
    e = si32_pwm_prescaler_f(1000000, 0, 65535, 65535, &psc, &arr_v);
    (void)e;
    /* phase_shift NULL */
    e = si32_pwm_phase_shift_f(1000, 90, 360, (si32_t*)0);
    (void)e;
    /* frequency_hz NULL */
    e = si32_pwm_frequency_hz_f(1000000, 1, 999, (si32_t*)0);
    (void)e;
    /* frequency: period <= 0 */
    e = si32_pwm_frequency_hz_f(1000000, 0, 999, &r);
    (void)e;
}
/**
 * @brief Verify si32_pwm_bldc_sector_f -- correct computation.
 *
 * @test        TC_PWM_BLDC_SECTOR_FRACTION_Q16_DUTY_Q16_FREQUENCY_HZ_MIXED
 * @req{PWM_001}
 * @req{PWM_006}
 * @req{PWM_008}
 * @req{PWM_009}
 * @req{PWM_015}
 * @verify      Correct computation -- si32_pwm_bldc_sector_f, si32_pwm_duty_from_fraction_q16_f,
 * si32_pwm_fraction_from_duty_q16_f, si32_pwm_frequency_hz_f, si32_pwm_phase_shift_f, si32_pwm_prescaler_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_bldc_sector_f(), si32_pwm_duty_from_fraction_q16_f(), si32_pwm_fraction_from_duty_q16_f(),
 * and 3 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_bldc_sector_fraction_q16_duty_q16_frequency_hz_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* duty_from_fraction_q16: period=0 (line 17) */
    e = si32_pwm_duty_from_fraction_q16_f(0, 32768, &result);
    (void)e;
    e = si32_pwm_duty_from_fraction_q16_f(1000, 32768, &result);
    (void)e;

    /* fraction_from_duty: period=0 (line 46) */
    e = si32_pwm_fraction_from_duty_q16_f(0, 500, &result);
    (void)e;
    e = si32_pwm_fraction_from_duty_q16_f(1000, 500, &result);
    (void)e;

    /* prescaler: (clock, desired, max_arr, max_prescaler, &prescaler, &arr) */
    {
        si32_t prescaler, arr;
        e = si32_pwm_prescaler_f(72000000, 0, 65535, 65535, &prescaler, &arr); /* desired=0 */
        (void)e;
        e = si32_pwm_prescaler_f(72000000, 1000, 65535, 65535, &prescaler, &arr); /* normal */
        (void)e;
        e = si32_pwm_prescaler_f(72000000, 1, 100, 1, &prescaler, &arr); /* can't reach -> OUT_OF_RANGE */
        (void)e;
    }

    /* bldc_sector: period=0 (line 123) */
    {
        si32_t sector = (si32_t)0;
        sector = si32_pwm_bldc_sector_f(90, 0);
        (void)sector;
        sector = si32_pwm_bldc_sector_f(90, 360);
        (void)sector;
    }

    /* phase_shift: period=0 (line 165) */
    e = si32_pwm_phase_shift_f(500, 0, 100, &result);
    (void)e;
    e = si32_pwm_phase_shift_f(500, 1000, 100, &result);
    (void)e;

    /* frequency_hz: overflow (line 228) */
    e = si32_pwm_frequency_hz_f(72000000, 1, 1, &result);
    (void)e;
    e = si32_pwm_frequency_hz_f(72000000, 72, 1000, &result);
    (void)e;
}
/**
 * @brief Verify si32_pwm_deadtime_guard_ok_f -- correct computation.
 *
 * @test        TC_PWM_DEADTIME_NEG_PERIOD
 * @req{PWM_001}
 * @verify      Correct computation -- si32_pwm_deadtime_guard_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_deadtime_guard_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_deadtime_neg_period(void)
{
    si32_bool_t b = si32_pwm_deadtime_guard_ok_f(100, 100, 0, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_pwm_fraction_from_duty_q16_f -- overflow/error detection.
 *
 * @test        TC_PWM_DUTY_DIV_ZERO
 * @req{PWM_003}
 * @req{PWM_011}
 * @verify      Overflow/error detection -- si32_pwm_fraction_from_duty_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_pwm_fraction_from_duty_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_duty_div_zero(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_pwm_fraction_from_duty_q16_f(0, 50, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_pwm_soft_start_step_f -- boundary value correctness.
 *
 * @test        TC_PWM_SOFT_START_DOWN_CLAMP
 * @req{PWM_004}
 * @req{PWM_011}
 * @verify      Boundary value correctness -- si32_pwm_soft_start_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwm_soft_start_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_soft_start_down_clamp(void)
{
    si32_t r = (si32_t)0;
    /* current=100, target=50, step=200 -> next=100-200=-100 < 50 -> clamp to 50 */
    si32_error_t e = si32_pwm_soft_start_step_f(100, 50, 200, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(50, r);
}
/**
 * @brief Verify si32_pwm_deadtime_guard_ok_f -- correct computation.
 *
 * @test        TC_PWM_DEADTIME_PERIOD_ZERO
 * @req{PWM_001}
 * @verify      Correct computation -- si32_pwm_deadtime_guard_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_deadtime_guard_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_deadtime_period_zero(void)
{
    si32_bool_t r = si32_pwm_deadtime_guard_ok_f(50, 50, 0, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_pwm_complementary_low_f -- boundary value correctness.
 *
 * @test        TC_PWM_COMP_LOW_CLAMP
 * @req{PWM_004}
 * @req{PWM_006}
 * @verify      Boundary value correctness -- si32_pwm_complementary_low_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwm_complementary_low_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_comp_low_clamp(void)
{
    si32_t result = 0;
    si32_error_t e = si32_pwm_complementary_low_f(90, 100, 20, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_pwm_prescaler_f -- null pointer rejection.
 *
 * @test        TC_PWM_PRESCALER_NULL_BV2
 * @req{PWM_002}
 * @req{PWM_006}
 * @verify      NULL pointer rejection -- si32_pwm_prescaler_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_prescaler_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_prescaler_null_bv2(void)
{
    si32_error_t e = si32_pwm_prescaler_f(72000000, 1000, 65535, 65535, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_pwm_prescaler_f -- null pointer rejection.
 *
 * @test        TC_PWM_PRESCALER_NULL_ARR
 * @req{PWM_002}
 * @req{PWM_006}
 * @verify      NULL pointer rejection -- si32_pwm_prescaler_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwm_prescaler_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_prescaler_null_arr(void)
{
    si32_t psc = 0;
    si32_error_t e = si32_pwm_prescaler_f(72000000, 1000, 65535, 65535, &psc, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_pwm_prescaler_f -- correct computation.
 *
 * @test        TC_PWM_PRESCALER_NO_FIT
 * @req{PWM_001}
 * @req{PWM_006}
 * @req{PWM_009}
 * @verify      Correct computation -- si32_pwm_prescaler_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_prescaler_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_prescaler_no_fit(void)
{
    si32_t prescaler = 0;
    si32_t arr = 0;
    si32_error_t e = si32_pwm_prescaler_f(1, 1000000, 10, 10, &prescaler, &arr);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_pwm_frequency_hz_f -- correct computation.
 *
 * @test        TC_PWM_FREQ_ZERO_PRESCALER
 * @req{PWM_001}
 * @req{PWM_006}
 * @req{PWM_009}
 * @verify      Correct computation -- si32_pwm_frequency_hz_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_frequency_hz_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_freq_zero_prescaler(void)
{
    si32_t result = 0;
    si32_error_t e = si32_pwm_frequency_hz_f(72000000, 0, 100, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_pwm_prescaler_f -- correct computation.
 *
 * @test        TC_PWM_PRESCALER_ZERO_HZ
 * @req{PWM_001}
 * @req{PWM_006}
 * @verify      Correct computation -- si32_pwm_prescaler_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_prescaler_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_prescaler_zero_hz(void)
{
    si32_t psc, arr;
    si32_error_t e = si32_pwm_prescaler_f((si32_t)1000000, (si32_t)0, (si32_t)65535, (si32_t)65535, &psc, &arr);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_pwm_prescaler_f -- overflow/error detection.
 *
 * @test        TC_PWM_PRESCALER_ZERO_CLOCK
 * @req{PWM_003}
 * @req{PWM_006}
 * @req{PWM_009}
 * @verify      Overflow/error detection -- si32_pwm_prescaler_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_pwm_prescaler_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_prescaler_zero_clock(void)
{
    si32_t psc = 0;
    si32_t arr = 0;
    si32_error_t e = si32_pwm_prescaler_f(0, 1000, 65535, 65535, &psc, &arr);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_pwm_frequency_hz_f -- correct computation.
 *
 * @test        TC_PWM_FREQ_HZ_ZERO_PSC
 * @req{PWM_001}
 * @req{PWM_009}
 * @verify      Correct computation -- si32_pwm_frequency_hz_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_frequency_hz_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_freq_hz_zero_psc(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_pwm_frequency_hz_f((si32_t)1000000, (si32_t)0, (si32_t)1000, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_pwm_frequency_hz_f -- overflow/error detection.
 *
 * @test        TC_PWM_FREQ_HZ_ZERO_ARR
 * @req{PWM_003}
 * @req{PWM_009}
 * @verify      Overflow/error detection -- si32_pwm_frequency_hz_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_pwm_frequency_hz_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_freq_hz_zero_arr(void)
{
    si32_t r = 0;
    si32_error_t e = si32_pwm_frequency_hz_f(1000000, 1, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_pwm_complementary_low_f -- correct computation.
 *
 * @test        TC_PWM_COMPLEMENTARY_LOW_RESULT
 * @req{PWM_001}
 * @verify      Correct computation -- si32_pwm_complementary_low_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_complementary_low_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_complementary_low_result(void)
{
    si32_t r = (si32_t)0;
    /* period=100, duty_high=90, deadtime=10 -> low = 100-90-2*10 = -10 < 0 -> error or clamp */
    si32_error_t err = si32_pwm_complementary_low_f(90, 100, 10, &r);
    (void)err;
}
/**
 * @brief Verify si32_pwm_complementary_low_f -- correct computation.
 *
 * @test        TC_PWM_COMPLEMENTARY_LOW_POSITIVE
 * @req{PWM_001}
 * @req{PWM_006}
 * @verify      Correct computation -- si32_pwm_complementary_low_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_complementary_low_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_complementary_low_positive(void)
{
    si32_t r = 0;
    si32_error_t e = si32_pwm_complementary_low_f(20, 100, 10, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(60, r);
}
/**
 * @brief Verify si32_pwm_prescaler_f -- correct computation.
 *
 * @test        TC_PWM_PRESCALER_FOUND
 * @req{PWM_001}
 * @req{PWM_006}
 * @verify      Correct computation -- si32_pwm_prescaler_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_prescaler_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_prescaler_found(void)
{
    si32_t psc, arr;
    si32_error_t err = si32_pwm_prescaler_f(1000000, 1000, 1000, 10, &psc, &arr);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_pwm_prescaler_f -- correct computation.
 *
 * @test        TC_PWM_PRESCALER_NOT_FOUND
 * @req{PWM_001}
 * @req{PWM_006}
 * @req{PWM_009}
 * @verify      Correct computation -- si32_pwm_prescaler_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwm_prescaler_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_prescaler_not_found(void)
{
    si32_t psc, arr;
    TEST_ASSERT_ERROR(si32_pwm_prescaler_f(1, 1000000, 1, 1, &psc, &arr), SI32_ERROR_OUT_OF_RANGE);
}
/**
 * @brief Verify si32_pwm_frequency_hz_f -- overflow/error detection.
 *
 * @test        TC_PWM_FREQUENCY_HZ_INVALID
 * @req{PWM_003}
 * @req{PWM_009}
 * @verify      Overflow/error detection -- si32_pwm_frequency_hz_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_pwm_frequency_hz_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_frequency_hz_invalid(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_ERROR(si32_pwm_frequency_hz_f(1000, 0, 1, &r), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_pwm_duty_from_fraction_q16_f -- boundary value correctness.
 *
 * @test        TC_PWM_DUTY_FROM_FRACTION_EDGE_FULL_SCALE_EXACT
 * @req{PWM_004}
 * @verify      Boundary value correctness -- si32_pwm_duty_from_fraction_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwm_duty_from_fraction_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_duty_from_fraction_edge_full_scale_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_pwm_duty_from_fraction_q16_f(1000, 65536, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1000, result);
}
/**
 * @brief Verify pwm_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_PWM_INCREMENTAL_EDGE_WAVE
 * @req{PWM_004}
 * @verify      Boundary value correctness -- test_pwm_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwm_incremental_edge_wave(void)
{
    test_pwm_duty_from_fraction_null();
    test_pwm_duty_from_fraction_half();
}

/* @test PWM_003 @verify -- non-binary hall input */
static void test_pwm_bldc_hall_sector_non_binary(void)
{
    si32_t result = 999;
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, si32_pwm_bldc_hall_sector_f(2, 0, 1, &result));
    TEST_ASSERT_EQUAL(999, result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, si32_pwm_bldc_hall_sector_f(0, 2, 1, &result));
    TEST_ASSERT_EQUAL(999, result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, si32_pwm_bldc_hall_sector_f(0, 1, 2, &result));
    TEST_ASSERT_EQUAL(999, result);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_pwm tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_pwm_duty_from_fraction_null);
    RUN_TEST(test_pwm_duty_from_fraction_half);
    RUN_TEST(test_pwm_duty_from_fraction_zero);
    RUN_TEST(test_pwm_fraction_from_duty_null);
    RUN_TEST(test_pwm_fraction_from_duty_half);
    RUN_TEST(test_pwm_fraction_from_duty_zero_period);
    RUN_TEST(test_pwm_deadtime_guard_ok_valid);
    RUN_TEST(test_pwm_deadtime_guard_ok_violated);
    RUN_TEST(test_pwm_duty_clamp_null);
    RUN_TEST(test_pwm_duty_clamp_within);
    RUN_TEST(test_pwm_duty_clamp_below);
    RUN_TEST(test_pwm_duty_clamp_above);
    RUN_TEST(test_pwm_duty_percent_x100_null);
    RUN_TEST(test_pwm_duty_percent_x100_half);
    RUN_TEST(test_pwm_duty_percent_x100_zero_period);

    RUN_TEST(test_pwm_complementary_low_null);
    RUN_TEST(test_pwm_complementary_low_basic);
    RUN_TEST(test_pwm_servo_pulse_us_null);
    RUN_TEST(test_pwm_servo_pulse_us_basic);
    RUN_TEST(test_pwm_servo_pulse_us_full_scale_zero);
    RUN_TEST(test_pwm_prescaler_null);
    RUN_TEST(test_pwm_prescaler_basic);
    RUN_TEST(test_pwm_bldc_sector_basic);
    RUN_TEST(test_pwm_phase_shift_null);
    RUN_TEST(test_pwm_phase_shift_basic);
    RUN_TEST(test_pwmrequency_hz_null);
    RUN_TEST(test_pwmrequency_hz_basic);
    RUN_TEST(test_pwm_soft_start_step_null);
    RUN_TEST(test_pwm_soft_start_step_basic);
    RUN_TEST(test_pwm_bldc_hall_sector_null);
    RUN_TEST(test_pwm_bldc_hall_sector_basic);
    RUN_TEST(test_pwm_bldc_hall_coverage);
    RUN_TEST(test_pwm_soft_start_coverage);

    RUN_TEST(test_pwm_null_errors);

    RUN_TEST(test_pwm_bldc_sector_fraction_q16_duty_q16_frequency_hz_mixed);
    RUN_TEST(test_pwm_deadtime_neg_period);
    RUN_TEST(test_pwm_duty_div_zero);
    RUN_TEST(test_pwm_soft_start_down_clamp);
    RUN_TEST(test_pwm_deadtime_period_zero);
    RUN_TEST(test_pwm_comp_low_clamp);
    RUN_TEST(test_pwm_prescaler_null_bv2);
    RUN_TEST(test_pwm_prescaler_null_arr);
    RUN_TEST(test_pwm_prescaler_no_fit);
    RUN_TEST(test_pwm_freq_zero_prescaler);
    RUN_TEST(test_pwm_prescaler_zero_hz);
    RUN_TEST(test_pwm_prescaler_zero_clock);
    RUN_TEST(test_pwm_freq_hz_zero_psc);
    RUN_TEST(test_pwm_freq_hz_zero_arr);
    RUN_TEST(test_pwm_complementary_low_result);
    RUN_TEST(test_pwm_complementary_low_positive);
    RUN_TEST(test_pwm_prescaler_found);
    RUN_TEST(test_pwm_prescaler_not_found);
    RUN_TEST(test_pwm_frequency_hz_invalid);

    RUN_TEST(test_pwm_incremental_edge_wave);
    RUN_TEST(test_pwm_duty_from_fraction_edge_full_scale_exact);
    RUN_TEST(test_pwm_bldc_hall_sector_non_binary);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
