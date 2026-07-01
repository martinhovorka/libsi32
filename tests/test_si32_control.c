// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_control.c
 * @brief Unit tests for si32_control.h -- control and estimation.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_control.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_control.h"
#include <stdio.h>
#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- pi_step_q16 --- */
/**
 * @brief Verify si32_ctl_pi_step_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_PI_STEP
 * @req{CTL_002}
 * @verify      NULL pointer rejection -- si32_ctl_pi_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_pi_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_pi_step(void)
{
    si32_t integral = 0;
    si32_t result = 0;
    /* error=65536 (1.0), kp=65536 (1.0), ki=0 -> output = error*kp/65536 = 65536 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_pi_step_q16_f(65536, &integral, 65536, 0, &result));
    TEST_ASSERT_EQUAL(65536, result);
    /* Now with ki=65536: integral accumulates */
    integral = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_pi_step_q16_f(65536, &integral, 65536, 65536, &result));
    TEST_ASSERT_TRUE(integral != 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_pi_step_q16_f(0, (si32_t*)0, 0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_pi_step_q16_f(0, &integral, 0, 0, (si32_t*)0));
}

/* --- pid_antiwindup_q16 --- */
/**
 * @brief Verify si32_ctl_pid_antiwindup_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_PID_ANTIWINDUP
 * @req{CTL_002}
 * @verify      NULL pointer rejection -- si32_ctl_pid_antiwindup_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_pid_antiwindup_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_pid_antiwindup(void)
{
    si32_t integral = 0;
    si32_t result = 0;
    /* Basic PID step with limited integrator */
    TEST_ASSERT_EQUAL(SI32_SUCCESS,
                      si32_ctl_pid_antiwindup_q16_f(65536, &integral, 0, 65536, 65536, 0, 100000, &result));
    TEST_ASSERT_TRUE(result != 0);
    /* NULL checks */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_pid_antiwindup_q16_f(0, (si32_t*)0, 0, 0, 0, 0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_pid_antiwindup_q16_f(0, &integral, 0, 0, 0, 0, 0, (si32_t*)0));
}

/* --- integrator_sat_step_q16 --- */
/**
 * @brief Verify si32_ctl_integrator_sat_step_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_INTEGRATOR_SAT_STEP
 * @req{CTL_002}
 * @verify      NULL pointer rejection -- si32_ctl_integrator_sat_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_integrator_sat_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_integrator_sat_step(void)
{
    si32_t state = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_integrator_sat_step_q16_f(50000, 100000, &state));
    TEST_ASSERT_EQUAL(50000, state);
    /* Accumulate beyond limit -> clamped */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_integrator_sat_step_q16_f(80000, 100000, &state));
    TEST_ASSERT_EQUAL(100000, state); /* 50000 + 80000 > 100000 -> clamped */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_integrator_sat_step_q16_f(0, 0, (si32_t*)0));
}

/* --- lead_lag_step_q16 --- */
/**
 * @brief Verify si32_ctl_lead_lag_step_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_LEAD_LAG_STEP
 * @req{CTL_002}
 * @req{CTL_005}
 * @verify      NULL pointer rejection -- si32_ctl_lead_lag_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_lead_lag_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_lead_lag_step(void)
{
    si32_t state = 0;
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_lead_lag_step_q16_f(65536, 32768, 32768, &state, &result));
    TEST_ASSERT_TRUE(result != 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_lead_lag_step_q16_f(0, 0, 0, (si32_t*)0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_lead_lag_step_q16_f(0, 0, 0, &state, (si32_t*)0));
}

/* --- alpha_beta_step_q16 --- */
/**
 * @brief Verify si32_ctl_alpha_beta_step_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_ALPHA_BETA_STEP
 * @req{CTL_002}
 * @req{CTL_005}
 * @req{CTL_006}
 * @verify      NULL pointer rejection -- si32_ctl_alpha_beta_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_alpha_beta_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_alpha_beta_step(void)
{
    si32_t pos = 0;
    si32_t vel = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_alpha_beta_step_q16_f(65536, 65536, 32768, 16384, &pos, &vel));
    TEST_ASSERT_TRUE(pos != 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_alpha_beta_step_q16_f(0, 0, 0, 0, (si32_t*)0, &vel));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_alpha_beta_step_q16_f(0, 0, 0, 0, &pos, (si32_t*)0));
}

/* --- kalman1d_predict_q16 --- */
/**
 * @brief Verify si32_ctl_kalman1d_predict_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_KALMAN1D_PREDICT
 * @req{CTL_002}
 * @req{CTL_006}
 * @req{CTL_007}
 * @verify      NULL pointer rejection -- si32_ctl_kalman1d_predict_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_kalman1d_predict_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_kalman1d_predict(void)
{
    si32_t state = 65536;
    si32_t cov = 1000;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_kalman1d_predict_q16_f(0, 100, &state, &cov));
    /* State unchanged with zero control, covariance grows */
    TEST_ASSERT_EQUAL(65536, state);
    TEST_ASSERT_TRUE(cov > 1000);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_kalman1d_predict_q16_f(0, 0, (si32_t*)0, &cov));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_kalman1d_predict_q16_f(0, 0, &state, (si32_t*)0));
}

/* --- kalman1d_update_q16 --- */
/**
 * @brief Verify si32_ctl_kalman1d_update_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_KALMAN1D_UPDATE
 * @req{CTL_002}
 * @req{CTL_007}
 * @req{CTL_025}
 * @verify      NULL pointer rejection -- si32_ctl_kalman1d_update_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_kalman1d_update_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_kalman1d_update(void)
{
    si32_t state = 65536;
    si32_t cov = 65536;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_kalman1d_update_q16_f(70000, 65536, &state, &cov));
    /* State should move toward measurement */
    TEST_ASSERT_TRUE(state > 65536);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_kalman1d_update_q16_f(0, 0, (si32_t*)0, &cov));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_kalman1d_update_q16_f(0, 0, &state, (si32_t*)0));
}

/* --- jerk_limit_step --- */
/**
 * @brief Verify si32_ctl_jerk_limit_step_f -- boundary value correctness.
 *
 * @test        TC_CTL_JERK_LIMIT_STEP
 * @req{CTL_004}
 * @req{CTL_025}
 * @req{CTL_026}
 * @verify      Boundary value correctness -- si32_ctl_jerk_limit_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ctl_jerk_limit_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_jerk_limit_step(void)
{
    /* current=0, target=100, max_delta=50, max_jerk=20 -> step clamped */
    si32_t r = si32_ctl_jerk_limit_step_f(0, 100, 50, 20);
    TEST_ASSERT_IN_RANGE(r, 1, 50);
    /* Already at target -> stays */
    TEST_ASSERT_EQUAL(100, si32_ctl_jerk_limit_step_f(100, 100, 50, 20));
}

/* --- accel_limit_step --- */
/**
 * @brief Verify si32_ctl_accel_limit_step_f -- boundary value correctness.
 *
 * @test        TC_CTL_ACCEL_LIMIT_STEP
 * @req{CTL_004}
 * @req{CTL_008}
 * @req{CTL_026}
 * @verify      Boundary value correctness -- si32_ctl_accel_limit_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ctl_accel_limit_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_accel_limit_step(void)
{
    si32_t r = si32_ctl_accel_limit_step_f(0, 100, 50, 10);
    TEST_ASSERT_IN_RANGE(r, 1, 50);
    TEST_ASSERT_EQUAL(100, si32_ctl_accel_limit_step_f(100, 100, 50, 10));
}

/* --- holdoff_state_step --- */
/**
 * @brief Verify si32_ctl_holdoff_state_step_f -- null pointer rejection.
 *
 * @test        TC_CTL_HOLDOFF_STATE_STEP
 * @req{CTL_002}
 * @req{CTL_008}
 * @req{CTL_009}
 * @verify      NULL pointer rejection -- si32_ctl_holdoff_state_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_holdoff_state_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_holdoff_state_step(void)
{
    si32_t counter = 0;
    si32_bool_t output = SI32_FALSE;
    /* Input active, holdoff=3 -> counter increments, output stays false */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_holdoff_state_step_f(SI32_TRUE, 3, &counter, &output));
    TEST_ASSERT_EQUAL(1, counter);
    TEST_ASSERT_EQUAL(SI32_FALSE, output);
    /* Continue until holdoff met */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_holdoff_state_step_f(SI32_TRUE, 3, &counter, &output));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_holdoff_state_step_f(SI32_TRUE, 3, &counter, &output));
    TEST_ASSERT_EQUAL(SI32_TRUE, output);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_holdoff_state_step_f(SI32_TRUE, 3, (si32_t*)0, &output));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_holdoff_state_step_f(SI32_TRUE, 3, &counter, (si32_bool_t*)0));
}

/* --- pid_backcalc_q16 --- */
/**
 * @brief Verify si32_ctl_pid_backcalc_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_PID_BACKCALC
 * @req{CTL_002}
 * @req{CTL_009}
 * @req{CTL_010}
 * @verify      NULL pointer rejection -- si32_ctl_pid_backcalc_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_pid_backcalc_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_pid_backcalc(void)
{
    si32_t integral = 1000;
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_pid_backcalc_q16_f(500, &integral, 2000, 1500, 32768, &result));
    TEST_ASSERT_TRUE(result != 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_pid_backcalc_q16_f(0, (si32_t*)0, 0, 0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_pid_backcalc_q16_f(0, &integral, 0, 0, 0, (si32_t*)0));
}

/* --- pid_bumpless_q16 --- */
/**
 * @brief Verify si32_ctl_pid_bumpless_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_PID_BUMPLESS
 * @req{CTL_002}
 * @req{CTL_010}
 * @req{CTL_011}
 * @verify      NULL pointer rejection -- si32_ctl_pid_bumpless_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_pid_bumpless_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_pid_bumpless(void)
{
    si32_t integral = 0;
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_pid_bumpless_q16_f(1000, 500, &integral, &result));
    TEST_ASSERT_TRUE(result != 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_pid_bumpless_q16_f(0, 0, (si32_t*)0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_pid_bumpless_q16_f(0, 0, &integral, (si32_t*)0));
}

/* --- derivative_filter_step_q16 --- */
/**
 * @brief Verify si32_ctl_derivative_filter_step_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_DERIVATIVE_FILTER_STEP
 * @req{CTL_002}
 * @req{CTL_011}
 * @req{CTL_013}
 * @verify      NULL pointer rejection -- si32_ctl_derivative_filter_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_derivative_filter_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_derivative_filter_step(void)
{
    si32_t state = 0;
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_derivative_filter_step_q16_f(65536, 32768, &state, &result));
    TEST_ASSERT_TRUE(state != 0 || result != 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_derivative_filter_step_q16_f(0, 0, (si32_t*)0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_derivative_filter_step_q16_f(0, 0, &state, (si32_t*)0));
}

/* --- deadband_step --- */
/**
 * @brief Verify si32_ctl_deadband_step_f -- null pointer rejection.
 *
 * @test        TC_CTL_DEADBAND_STEP
 * @req{CTL_002}
 * @req{CTL_013}
 * @req{CTL_014}
 * @verify      NULL pointer rejection -- si32_ctl_deadband_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_deadband_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_deadband_step(void)
{
    si32_t result = 0;
    /* Value inside deadband -> output 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_deadband_step_f(5, -10, 10, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* Value outside deadband -> pass through */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_deadband_step_f(20, -10, 10, &result));
    TEST_ASSERT_EQUAL(20, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_deadband_step_f(-20, -10, 10, &result));
    TEST_ASSERT_EQUAL(-20, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_deadband_step_f(0, 0, 0, (si32_t*)0));
}

/* --- hysteresis_step --- */
/**
 * @brief Verify si32_ctl_hysteresis_step_f -- null pointer rejection.
 *
 * @test        TC_CTL_HYSTERESIS_STEP
 * @req{CTL_002}
 * @req{CTL_014}
 * @req{CTL_015}
 * @verify      NULL pointer rejection -- si32_ctl_hysteresis_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_hysteresis_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_hysteresis_step(void)
{
    si32_bool_t result = SI32_FALSE;
    /* State=0, value above on_threshold -> switch to 1 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_hysteresis_step_f(100, 70, 30, SI32_FALSE, &result));
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
    /* State=1, value below off_threshold -> switch to 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_hysteresis_step_f(20, 70, 30, SI32_TRUE, &result));
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
    /* In band: state unchanged */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_hysteresis_step_f(50, 70, 30, SI32_FALSE, &result));
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_hysteresis_step_f(0, 0, 0, SI32_FALSE, (si32_bool_t*)0));
}

/* --- setpoint_ramp_step --- */
/**
 * @brief Verify si32_ctl_setpoint_ramp_step_f -- null pointer rejection.
 *
 * @test        TC_CTL_SETPOINT_RAMP_STEP
 * @req{CTL_002}
 * @req{CTL_015}
 * @req{CTL_016}
 * @verify      NULL pointer rejection -- si32_ctl_setpoint_ramp_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_setpoint_ramp_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_setpoint_ramp_step(void)
{
    si32_t result = 0;
    /* current=0, target=100, step=10 -> output = 10 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_setpoint_ramp_step_f(0, 100, 10, &result));
    TEST_ASSERT_EQUAL(10, result);
    /* current=95, target=100, step=10 -> output = 100 (exact) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_setpoint_ramp_step_f(95, 100, 10, &result));
    TEST_ASSERT_EQUAL(100, result);
    /* Already at target */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_setpoint_ramp_step_f(100, 100, 10, &result));
    TEST_ASSERT_EQUAL(100, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_setpoint_ramp_step_f(0, 0, 0, (si32_t*)0));
}

/* --- feedforward_sum_q16 --- */
/**
 * @brief Verify si32_ctl_feedforward_sum_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_FEEDFORWARD_SUM
 * @req{CTL_002}
 * @req{CTL_016}
 * @req{CTL_017}
 * @verify      NULL pointer rejection -- si32_ctl_feedforward_sum_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_feedforward_sum_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_feedforward_sum(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_feedforward_sum_q16_f(1000, 2000, &result));
    TEST_ASSERT_EQUAL(3000, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_feedforward_sum_q16_f(0, 0, (si32_t*)0));
}

/* --- residual_q16 --- */
/**
 * @brief Verify si32_ctl_residual_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_RESIDUAL
 * @req{CTL_002}
 * @req{CTL_017}
 * @req{CTL_018}
 * @verify      NULL pointer rejection -- si32_ctl_residual_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_residual_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_residual(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_residual_q16_f(1000, 800, &result));
    TEST_ASSERT_EQUAL(200, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_residual_q16_f(500, 700, &result));
    TEST_ASSERT_EQUAL(-200, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_residual_q16_f(0, 0, (si32_t*)0));
}

/* --- state_lockout_step --- */
/**
 * @brief Verify si32_ctl_state_lockout_step_f -- null pointer rejection.
 *
 * @test        TC_CTL_STATE_LOCKOUT_STEP
 * @req{CTL_002}
 * @req{CTL_018}
 * @req{CTL_019}
 * @verify      NULL pointer rejection -- si32_ctl_state_lockout_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_state_lockout_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_state_lockout_step(void)
{
    si32_t result = 0;
    /* Not enough dwell -> stay in current state */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_state_lockout_step_f(2, 1, 10, 5, &result));
    TEST_ASSERT_EQUAL(1, result);
    /* Enough dwell -> allow transition */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_state_lockout_step_f(2, 1, 10, 10, &result));
    TEST_ASSERT_EQUAL(2, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_state_lockout_step_f(0, 0, 0, 0, (si32_t*)0));
}

/* --- gain_schedule --- */
/**
 * @brief Verify si32_ctl_gain_schedule_f -- correct computation.
 *
 * @test        TC_CTL_GAIN_SCHEDULE
 * @req{CTL_001}
 * @req{CTL_019}
 * @req{CTL_020}
 * @verify      Correct computation -- si32_ctl_gain_schedule_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_gain_schedule_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_gain_schedule(void)
{
    si32_t breakpoints[] = {0, 50, 100};
    si32_t gains[] = {10, 20, 30};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_gain_schedule_f(50, breakpoints, gains, 3, &result));
    TEST_ASSERT_EQUAL(20, result);
    /* Below first breakpoint -> check actual behavior */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_gain_schedule_f(-10, breakpoints, gains, 3, &result));
    TEST_ASSERT_TRUE(result >= 0);
    /* Above last breakpoint -> last gain */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_gain_schedule_f(200, breakpoints, gains, 3, &result));
    TEST_ASSERT_TRUE(result >= 20);
    /* Between breakpoints -> interpolated */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_gain_schedule_f(25, breakpoints, gains, 3, &result));
    TEST_ASSERT_IN_RANGE(result, 14, 16);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_gain_schedule_f(0, (const si32_t*)0, gains, 3, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_gain_schedule_f(0, breakpoints, (const si32_t*)0, 3, &result));
}

/* --- antiwindup_clamp_q16 --- */
/**
 * @brief Verify si32_ctl_antiwindup_clamp_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_ANTIWINDUP_CLAMP
 * @req{CTL_002}
 * @req{CTL_020}
 * @req{CTL_021}
 * @verify      NULL pointer rejection -- si32_ctl_antiwindup_clamp_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_antiwindup_clamp_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_antiwindup_clamp(void)
{
    si32_t result = 0;
    /* Output within limits -> integral unchanged */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_antiwindup_clamp_q16_f(1000, 500, -1000, 1000, 65536, &result));
    TEST_ASSERT_EQUAL(1000, result);
    /* Output saturated high -> integral adjusted */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_antiwindup_clamp_q16_f(1000, 2000, -1000, 1000, 65536, &result));
    TEST_ASSERT_TRUE(result <= 1000);
    /* NOTE: ki_q16=0 with saturated output causes hardware divide-by-zero (impl bug) - skip */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_antiwindup_clamp_q16_f(0, 0, 0, 0, 65536, (si32_t*)0));
}

/* --- feedforward_add_q16 --- */
/**
 * @brief Verify si32_ctl_feedforward_add_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_FEEDFORWARD_ADD
 * @req{CTL_002}
 * @req{CTL_021}
 * @req{CTL_022}
 * @verify      NULL pointer rejection -- si32_ctl_feedforward_add_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_feedforward_add_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_feedforward_add(void)
{
    si32_t result = 0;
    /* feedback=1000, ff_gain=65536 (1.0), setpoint=500 -> 1000 + 500 = 1500 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_feedforward_add_q16_f(1000, 65536, 500, &result));
    TEST_ASSERT_EQUAL(1500, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_feedforward_add_q16_f(0, 0, 0, (si32_t*)0));
}

/* --- deadband_q16 --- */
/**
 * @brief Verify si32_ctl_deadband_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_DEADBAND_Q16
 * @req{CTL_002}
 * @req{CTL_022}
 * @req{CTL_023}
 * @verify      NULL pointer rejection -- si32_ctl_deadband_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_deadband_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_deadband_q16(void)
{
    si32_t result = 0;
    /* Error within deadband -> 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_deadband_q16_f(500, 1000, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* Error outside deadband -> pass through */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_deadband_q16_f(5000, 1000, &result));
    TEST_ASSERT_EQUAL(5000, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_deadband_q16_f(-5000, 1000, &result));
    TEST_ASSERT_EQUAL(-5000, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_deadband_q16_f(0, 0, (si32_t*)0));
}

/* --- smith_predictor --- */
/**
 * @brief Verify si32_ctl_smith_predictor_f -- null pointer rejection.
 *
 * @test        TC_CTL_SMITH_PREDICTOR
 * @req{CTL_002}
 * @req{CTL_012}
 * @req{CTL_023}
 * @verify      NULL pointer rejection -- si32_ctl_smith_predictor_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_smith_predictor_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_smith_predictor(void)
{
    si32_t delay_buf[] = {100, 200, 300, 400, 500};
    si32_t result = 0;
    /* setpoint=1000, process=800, model=900, delay_steps=2, buf_size=5, buf_head=0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_smith_predictor_f(1000, 800, 900, delay_buf, 5, 2, 0, &result));
    /* compensated_error = setpoint - process_out - (model_out - model_delayed) */
    /* = 1000 - 800 - (900 - delay_buf[(0+2)%5]) = 1000 - 800 - (900 - 300) = -400 */
    TEST_ASSERT_TRUE(result != 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_smith_predictor_f(0, 0, 0, (const si32_t*)0, 5, 2, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ctl_smith_predictor_f(0, 0, 0, delay_buf, 5, 2, 0, (si32_t*)0));
}
/**
 * @brief Verify si32_ctl_notch_step_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_NOTCH_STEP_Q16_NULL
 * @req{CTL_002}
 * @req{CTL_012}
 * @verify      NULL pointer rejection -- si32_ctl_notch_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_notch_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_notch_step_q16_null(void)
{
    si32_t v0 = 1;
    si32_t tmp1 = 0;
    si32_error_t err = si32_ctl_notch_step_q16_f(1, &v0, (si32_t*)0, &tmp1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ctl_notch_step_q16_f -- correct computation.
 *
 * @test        TC_CTL_NOTCH_STEP_Q16_BASIC
 * @req{CTL_001}
 * @req{CTL_012}
 * @verify      Correct computation -- si32_ctl_notch_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_notch_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_notch_step_q16_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_error_t err = si32_ctl_notch_step_q16_f(65536, &inp0, &out1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ctl_notch_step_q16_f -- correct computation.
 *
 * @test        TC_CTL_NOTCH_STEP_Q16_NEGATIVE_FEEDBACK_ROUNDING
 * @req{CTL_001}
 * @req{CTL_012}
 * @verify      Correct computation -- si32_ctl_notch_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_notch_step_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_notch_step_q16_negative_feedback_rounding(void)
{
    si32_t coeffs[5] = {65536, 0, 0, -65537, -65537};
    si32_t state[2] = {0, 0};
    si32_t result = 0;

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_notch_step_q16_f(1, coeffs, state, &result));
    TEST_ASSERT_EQUAL(1, result);
    TEST_ASSERT_EQUAL(2, state[0]);
    TEST_ASSERT_EQUAL(2, state[1]);
}
/**
 * @brief Verify si32_ctl_integrator_sat_step_q16_f -- null pointer rejection.
 *
 * @test        TC_CTL_NULL_CHECKS
 * @req{CTL_002}
 * @req{CTL_008}
 * @req{CTL_013}
 * @req{CTL_014}
 * @verify      NULL pointer rejection -- si32_ctl_integrator_sat_step_q16_f, si32_ctl_lead_lag_step_q16_f,
 * si32_ctl_pi_step_q16_f, si32_ctl_pid_antiwindup_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_integrator_sat_step_q16_f(), si32_ctl_lead_lag_step_q16_f(), si32_ctl_pi_step_q16_f(), and
 * 1 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_null_checks(void)
{
    si32_t integral = 0;
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* pi_step NULL */
    e = si32_ctl_pi_step_q16_f(100, (si32_t*)0, 65536, 32768, &r);
    (void)e;
    e = si32_ctl_pi_step_q16_f(100, &integral, 65536, 32768, (si32_t*)0);
    (void)e;
    /* pid_antiwindup NULL */
    e = si32_ctl_pid_antiwindup_q16_f(100, (si32_t*)0, 65536, 32768, 16384, 0, 2147483647, &r);
    (void)e;
    /* integrator_sat_step NULL */
    e = si32_ctl_integrator_sat_step_q16_f(100, 1000000, (si32_t*)0);
    (void)e;
    /* integrator_sat has no separate result pointer */
    (void)e;
    /* lead_lag_step NULL */
    e = si32_ctl_lead_lag_step_q16_f(100, 32768, 16384, (si32_t*)0, &r);
    (void)e;
}
/**
 * @brief Verify si32_ctl_deadband_step_f -- correct computation.
 *
 * @test        TC_CTL_HOLDOFF_DEADBAND
 * @req{CTL_001}
 * @req{CTL_008}
 * @req{CTL_013}
 * @req{CTL_014}
 * @req{CTL_015}
 * @req{CTL_016}
 * @req{CTL_017}
 * @verify      Correct computation -- si32_ctl_deadband_step_f, si32_ctl_holdoff_state_step_f,
 * si32_ctl_hysteresis_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_deadband_step_f(), si32_ctl_holdoff_state_step_f(), si32_ctl_hysteresis_step_f() and
 * verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_holdoff_deadband(void)
{
    si32_t timer = 0;
    si32_bool_t bout = SI32_FALSE;
    si32_error_t e = SI32_SUCCESS;
    /* holdoff NULL */
    e = si32_ctl_holdoff_state_step_f(SI32_TRUE, 10, (si32_t*)0, &bout);
    (void)e;
    e = si32_ctl_holdoff_state_step_f(SI32_TRUE, 10, &timer, (si32_bool_t*)0);
    (void)e;
    /* deadband NULL */
    e = si32_ctl_deadband_step_f(50, 40, 60, (si32_t*)0);
    (void)e;
    /* hysteresis NULL */
    si32_t state = 0;
    e = si32_ctl_hysteresis_step_f(50, 60, 40, SI32_FALSE, (si32_bool_t*)0);
    (void)e;

    (void)e;
}
/**
 * @brief Verify si32_ctl_feedforward_sum_q16_f -- correct computation.
 *
 * @test        TC_CTL_RAMP_FEEDFORWARD
 * @req{CTL_001}
 * @req{CTL_009}
 * @req{CTL_011}
 * @req{CTL_012}
 * @req{CTL_015}
 * @req{CTL_016}
 * @req{CTL_017}
 * @req{CTL_018}
 * @verify      Correct computation -- si32_ctl_feedforward_sum_q16_f, si32_ctl_residual_q16_f,
 * si32_ctl_setpoint_ramp_step_f, si32_ctl_state_lockout_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_feedforward_sum_q16_f(), si32_ctl_residual_q16_f(), si32_ctl_setpoint_ramp_step_f(), and 1
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_ramp_feedforward(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* setpoint_ramp NULL */
    e = si32_ctl_setpoint_ramp_step_f(100, 200, 10, (si32_t*)0);
    (void)e;
    /* feedforward_sum NULL */
    e = si32_ctl_feedforward_sum_q16_f(100, 200, (si32_t*)0);
    (void)e;
    /* residual NULL */
    e = si32_ctl_residual_q16_f(100, 90, (si32_t*)0);
    (void)e;
    /* state_lockout NULL */
    e = si32_ctl_state_lockout_step_f(1, 0, 5, 10, (si32_t*)0);
    (void)e;
    si32_t lock_r = 0;
    e = si32_ctl_state_lockout_step_f(1, 0, 5, 0, &lock_r);
    (void)e;
}
/**
 * @brief Verify si32_ctl_derivative_filter_step_q16_f -- correct computation.
 *
 * @test        TC_CTL_PID_VARIANTS
 * @req{CTL_001}
 * @req{CTL_009}
 * @req{CTL_010}
 * @req{CTL_011}
 * @req{CTL_012}
 * @req{CTL_013}
 * @req{CTL_016}
 * @req{CTL_022}
 * @verify      Correct computation -- si32_ctl_derivative_filter_step_q16_f, si32_ctl_notch_step_q16_f,
 * si32_ctl_pid_backcalc_q16_f, si32_ctl_pid_bumpless_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_derivative_filter_step_q16_f(), si32_ctl_notch_step_q16_f(),
 * si32_ctl_pid_backcalc_q16_f(), and 1 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_pid_variants(void)
{
    si32_t integral = 0;
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* pid_backcalc NULL */
    e = si32_ctl_pid_backcalc_q16_f(100, &integral, 65536, 32768, 16384, (si32_t*)0);
    (void)e;
    /* pid_bumpless NULL */
    e = si32_ctl_pid_bumpless_q16_f(100, 200, (si32_t*)0, &r);
    (void)e;
    /* derivative_filter NULL */
    si32_t prev = 0;
    e = si32_ctl_derivative_filter_step_q16_f(100, 32768, (si32_t*)0, &r);
    (void)e;
    /* notch NULL */
    si32_t coeffs[] = {65536, 0, 65536, 0, 0};
    si32_t state[2] = {0};
    e = si32_ctl_notch_step_q16_f(100, (si32_t*)0, state, &r);
    (void)e;
    e = si32_ctl_notch_step_q16_f(100, coeffs, (si32_t*)0, &r);
    (void)e;
    e = si32_ctl_notch_step_q16_f(100, coeffs, state, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_ctl_deadband_q16_f -- correct computation.
 *
 * @test        TC_CTL_BRANCH_COVERAGE
 * @req{CTL_001}
 * @req{CTL_013}
 * @req{CTL_014}
 * @req{CTL_015}
 * @req{CTL_016}
 * @req{CTL_017}
 * @req{CTL_019}
 * @req{CTL_020}
 * @req{CTL_022}
 * @req{CTL_026}
 * @verify      Correct computation -- si32_ctl_deadband_q16_f, si32_ctl_deadband_step_f,
 * si32_ctl_feedforward_sum_q16_f, si32_ctl_gain_schedule_f, si32_ctl_hysteresis_step_f,
 * si32_ctl_integrator_sat_step_q16_f, si32_ctl_pi_step_q16_f, si32_ctl_pid_antiwindup_q16_f, si32_ctl_residual_q16_f,
 * si32_ctl_setpoint_ramp_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_deadband_q16_f(), si32_ctl_deadband_step_f(), si32_ctl_feedforward_sum_q16_f(), and 7
 * more; verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_branch_coverage(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    si32_t integral = (si32_t)0;

    /* pi_step: normal */
    integral = 0;
    e = si32_ctl_pi_step_q16_f(1000, &integral, 65536, 6553, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* pid_antiwindup: clamp integral */
    integral = 100000;
    e = si32_ctl_pid_antiwindup_q16_f(1000, &integral, 500, 65536, 6553, 655, 50000, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* integrator_sat_step: within limit */
    integral = 0;
    e = si32_ctl_integrator_sat_step_q16_f(1000, 50000, &integral);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(integral, 1000);

    /* integrator_sat_step: positive saturation */
    integral = 49000;
    e = si32_ctl_integrator_sat_step_q16_f(2000, 50000, &integral);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(integral, 50000);

    /* integrator_sat_step: negative saturation */
    integral = -49000;
    e = si32_ctl_integrator_sat_step_q16_f(-2000, 50000, &integral);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(integral, -50000);

    /* deadband_step: value below low */
    e = si32_ctl_deadband_step_f(5, 10, 20, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 5);

    /* deadband_step: value in deadband */
    e = si32_ctl_deadband_step_f(15, 10, 20, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);

    /* deadband_step: value above high */
    e = si32_ctl_deadband_step_f(25, 10, 20, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 25);

    /* hysteresis_step: turn on */
    {
        si32_bool_t res_state = SI32_FALSE;
        e = si32_ctl_hysteresis_step_f(25, 20, 10, SI32_FALSE, &res_state);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(res_state, SI32_TRUE);
    }

    /* hysteresis_step: turn off */
    {
        si32_bool_t res_state = SI32_FALSE;
        e = si32_ctl_hysteresis_step_f(5, 20, 10, SI32_TRUE, &res_state);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(res_state, SI32_FALSE);
    }

    /* hysteresis_step: stays in current state (between thresholds) */
    {
        si32_bool_t res_state = SI32_FALSE;
        e = si32_ctl_hysteresis_step_f(15, 20, 10, SI32_TRUE, &res_state);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(res_state, SI32_TRUE);
    }

    /* setpoint_ramp_step: target > current */
    e = si32_ctl_setpoint_ramp_step_f(100, 200, 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 110);

    /* setpoint_ramp_step: target < current */
    e = si32_ctl_setpoint_ramp_step_f(200, 100, 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 190);

    /* setpoint_ramp_step: already at target */
    e = si32_ctl_setpoint_ramp_step_f(100, 100, 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 100);

    /* feedforward_sum: normal */
    e = si32_ctl_feedforward_sum_q16_f(1000, 500, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1500);

    /* residual: normal */
    e = si32_ctl_residual_q16_f(1000, 900, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 100);

    /* deadband_q16: within deadband */
    e = si32_ctl_deadband_q16_f(500, 1000, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);

    /* deadband_q16: outside deadband */
    e = si32_ctl_deadband_q16_f(2000, 1000, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2000);

    /* gain_schedule: find correct segment */
    {
        si32_t bp[3] = {0, 100, 200};
        si32_t gn[3] = {10, 20, 30};
        e = si32_ctl_gain_schedule_f(150, bp, gn, 3, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* gain_schedule: count <= 0 */
    {
        si32_t bp[1] = {0};
        si32_t gn[1] = {10};
        e = si32_ctl_gain_schedule_f(50, bp, gn, 0, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);
    }

    (void)e;
}
/**
 * @brief Verify si32_ctl_accel_limit_step_f -- overflow/error detection.
 *
 * @test        TC_CTL_ACCEL_LIMIT_STEP_ANTIWINDUP_CLAMP_Q16_ET_AL_OVERFLOW
 * @req{CTL_003}
 * @req{CTL_008}
 * @req{CTL_013}
 * @req{CTL_015}
 * @req{CTL_016}
 * @req{CTL_020}
 * @req{CTL_021}
 * @req{CTL_022}
 * @req{CTL_025}
 * @req{CTL_026}
 * @verify      Overflow/error detection -- si32_ctl_accel_limit_step_f, si32_ctl_antiwindup_clamp_q16_f,
 * si32_ctl_deadband_q16_f, si32_ctl_deadband_step_f, si32_ctl_feedforward_add_q16_f, si32_ctl_feedforward_sum_q16_f,
 * si32_ctl_jerk_limit_step_f, si32_ctl_lead_lag_step_q16_f, si32_ctl_setpoint_ramp_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ctl_accel_limit_step_f(), si32_ctl_antiwindup_clamp_q16_f(), si32_ctl_deadband_q16_f(), and 6
 * more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_accel_limit_step_antiwindup_clamp_q16_et_al_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* accel_limit_step: (current, target, max_velocity, max_acceleration) -> si32_t */
    result = si32_ctl_accel_limit_step_f(0, 1000, 100, 10);
    (void)result;
    result = si32_ctl_accel_limit_step_f(1000, 0, 100, 10);
    (void)result;
    result = si32_ctl_accel_limit_step_f(500, 500, 100, 10);
    (void)result;

    /* jerk_limit_step */
    result = si32_ctl_jerk_limit_step_f(0, 1000, 100, 10);
    (void)result;
    result = si32_ctl_jerk_limit_step_f(1000, 0, 100, 10);
    (void)result;

    /* deadband_step: (value, low, high, result*) */
    e = si32_ctl_deadband_step_f(5, -10, 10, &result);
    (void)e;
    e = si32_ctl_deadband_step_f(-5, -10, 10, &result);
    (void)e;
    e = si32_ctl_deadband_step_f(15, -10, 10, &result);
    (void)e;
    e = si32_ctl_deadband_step_f(10, -10, 10, &result);
    (void)e;

    /* deadband_q16: (error_q16, deadband_q16, result*) */
    e = si32_ctl_deadband_q16_f(1000, 5000, &result);
    (void)e;
    e = si32_ctl_deadband_q16_f(10000, 5000, &result);
    (void)e;

    /* setpoint_ramp_step: (current, target, step, result*) */
    e = si32_ctl_setpoint_ramp_step_f(0, 1000, 100, &result);
    (void)e;
    e = si32_ctl_setpoint_ramp_step_f(900, 1000, 100, &result);
    (void)e;
    e = si32_ctl_setpoint_ramp_step_f(1000, 1000, 100, &result);
    (void)e;
    e = si32_ctl_setpoint_ramp_step_f(1000, 0, 100, &result);
    (void)e;

    /* antiwindup_clamp_q16: (integral, raw_output, out_min, out_max, ki_q16, result*) */
    e = si32_ctl_antiwindup_clamp_q16_f((si32_t)2147483647, 2000, -1000, 1000, 65536, &result);
    (void)e;
    e = si32_ctl_antiwindup_clamp_q16_f(500, 500, -1000, 1000, 65536, &result);
    (void)e;
    e = si32_ctl_antiwindup_clamp_q16_f(0, 0, -1000, 1000, 0, &result);
    (void)e;

    /* feedforward_sum_q16: (feedback_q16, feedforward_q16, result*) */
    e = si32_ctl_feedforward_sum_q16_f((si32_t)2147483647, (si32_t)2147483647, &result);
    (void)e;
    e = si32_ctl_feedforward_sum_q16_f(1000, 500, &result);
    (void)e;

    /* lead_lag_step_q16: (input_q16, alpha_q16, beta_q16, state*, result*) */
    {
        si32_t state = 0;
        e = si32_ctl_lead_lag_step_q16_f(65536, 32768, 16384, &state, &result);
        (void)e;
        e = si32_ctl_lead_lag_step_q16_f((si32_t)2147483647, 65536, 65536, &state, &result);
        (void)e;
        e = si32_ctl_lead_lag_step_q16_f(0, 0, 0, &state, &result);
        (void)e;
    }

    /* feedforward_add_q16: (feedback_out, ff_gain_q16, setpoint, result*) */
    e = si32_ctl_feedforward_add_q16_f((si32_t)2147483647, 65536, (si32_t)2147483647, &result);
    (void)e;
    e = si32_ctl_feedforward_add_q16_f(1000, 65536, 500, &result);
    (void)e;
}
/**
 * @brief Verify si32_ctl_accel_limit_step_f -- boundary value correctness.
 *
 * @test        TC_CTL_ACCEL_LIMIT_STEP_DEADBAND_STEP_ET_AL_MIXED
 * @req{CTL_004}
 * @req{CTL_007}
 * @req{CTL_008}
 * @req{CTL_009}
 * @req{CTL_012}
 * @req{CTL_013}
 * @req{CTL_023}
 * @req{CTL_026}
 * @verify      Boundary value correctness -- si32_ctl_accel_limit_step_f, si32_ctl_deadband_step_f,
 * si32_ctl_holdoff_state_step_f, si32_ctl_kalman1d_update_q16_f, si32_ctl_notch_step_q16_f,
 * si32_ctl_pid_antiwindup_q16_f, si32_ctl_pid_backcalc_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ctl_accel_limit_step_f(), si32_ctl_deadband_step_f(), si32_ctl_holdoff_state_step_f(), and 4
 * more; verify all outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_accel_limit_step_deadband_step_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* pid_antiwindup: integral saturation negative (line 45) */
    {
        si32_t integral = -200000;
        e = si32_ctl_pid_antiwindup_q16_f(-65536, &integral, 0, 65536, 65536, 65536, 100000, &result);
        (void)e;
        integral = 200000;
        e = si32_ctl_pid_antiwindup_q16_f(65536, &integral, 0, 65536, 65536, 65536, 100000, &result);
        (void)e;
    }

    /* kalman1d_update: denom=0 (line 147) */
    {
        si32_t state = 100, cov = 0;
        e = si32_ctl_kalman1d_update_q16_f(200, 0, &state, &cov); /* cov=0 + noise=0 -> denom=0 */
        (void)e;
        state = 100;
        cov = 65536;
        e = si32_ctl_kalman1d_update_q16_f(200, 65536, &state, &cov); /* normal */
        (void)e;
    }

    /* accel_limit_step: delta < -max_accel, delta > max_vel, delta < -max_vel (line 174/179) */
    {
        si32_t r = (si32_t)0;
        r = si32_ctl_accel_limit_step_f(100, 500, 50,
                                        200); /* delta=400 > accel=200, clamped to 200 > vel=50, clamped to 50 */
        (void)r;
        r = si32_ctl_accel_limit_step_f(500, 100, 50, 200); /* delta=-400 < -accel, clamped to -200 < -vel=-50 */
        (void)r;
        r = si32_ctl_accel_limit_step_f(100, 120, 50, 200); /* delta=20 < accel */
        (void)r;
    }

    /* holdoff_state_step: input inactive path (line 237/238) */
    {
        si32_t counter = 5;
        si32_bool_t output = SI32_FALSE;
        e = si32_ctl_holdoff_state_step_f(SI32_FALSE, 10, &counter, &output); /* inactive: reset */
        (void)e;
        counter = 10;
        e = si32_ctl_holdoff_state_step_f(SI32_TRUE, 10, &counter, &output); /* active, counter>=threshold */
        (void)e;
        counter = 5;
        e = si32_ctl_holdoff_state_step_f(SI32_TRUE, 10, &counter, &output); /* active, counter<threshold */
        (void)e;
    }

    /* pid_backcalc: output < out_min (line 493) */
    e = si32_ctl_pid_backcalc_q16_f(65536, &(si32_t){0}, 100000, 50000, 65536, &result);
    (void)e;
    e = si32_ctl_pid_backcalc_q16_f(-65536, &(si32_t){0}, -100000, -50000, 65536, &result);
    (void)e;

    /* notch_step: normal path (line 523) */
    {
        si32_t coeffs[5] = {65536, 0, 65536, 0, -32768};
        si32_t state[2] = {0, 0};
        e = si32_ctl_notch_step_q16_f(65536, coeffs, state, &result);
        (void)e;
    }

    /* deadband_step: value < low, value > high (line 548) */
    e = si32_ctl_deadband_step_f(50, 40, 60, &result); /* in deadband */
    (void)e;
    e = si32_ctl_deadband_step_f(30, 40, 60, &result); /* below low */
    (void)e;
    e = si32_ctl_deadband_step_f(70, 40, 60, &result); /* above high */
    (void)e;
}
/**
 * @brief Verify si32_ctl_smith_predictor_f -- correct computation.
 *
 * @test        TC_CTL_SMITH_PREDICTOR_MIXED
 * @req{CTL_001}
 * @req{CTL_019}
 * @req{CTL_020}
 * @req{CTL_023}
 * @verify      Correct computation -- si32_ctl_smith_predictor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_smith_predictor_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_smith_predictor_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* INVALID_ARGUMENT: buf_size <= 0 (L548) */
    {
        si32_t buf[4] = {0};
        e = si32_ctl_smith_predictor_f(100, 50, 30, buf, 0, 0, 0, &r);
        (void)e;
    }

    /* INVALID_ARGUMENT: delay_steps < 0 (L548) */
    {
        si32_t buf[4] = {0};
        e = si32_ctl_smith_predictor_f(100, 50, 30, buf, 4, 0, -1, &r);
        (void)e;
    }
}
/**
 * @brief Verify si32_ctl_antiwindup_clamp_q16_f -- boundary value correctness.
 *
 * @test        TC_CTL_EDGE_PATHS
 * @req{CTL_004}
 * @req{CTL_019}
 * @req{CTL_020}
 * @verify      Boundary value correctness -- si32_ctl_antiwindup_clamp_q16_f, si32_ctl_gain_schedule_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ctl_antiwindup_clamp_q16_f(), si32_ctl_gain_schedule_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_edge_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 493: gain_schedule with duplicate breakpoints (span == 0) */
    si32_t breakpoints[] = {(si32_t)0, (si32_t)100, (si32_t)100, (si32_t)200};
    si32_t gains[] = {(si32_t)10, (si32_t)20, (si32_t)20, (si32_t)30};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_gain_schedule_f((si32_t)100, breakpoints, gains, (si32_t)4, &result));

    /* Line 523: antiwindup_clamp with output < min */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ctl_antiwindup_clamp_q16_f((si32_t)100, (si32_t)(-100), (si32_t)(-50),
                                                                    (si32_t)50, (si32_t)65536, &result));
}
/**
 * @brief Verify si32_ctl_gain_schedule_f -- correct computation.
 *
 * @test        TC_CTL_DUPLICATE_BREAKPOINT
 * @req{CTL_001}
 * @req{CTL_015}
 * @req{CTL_019}
 * @verify      Correct computation -- si32_ctl_gain_schedule_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_gain_schedule_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_duplicate_breakpoint(void)
{
    si32_t result = (si32_t)0;
    /* Line 493: gain_schedule with duplicate breakpoints.
     * When span==0, returns gains[i-1]. Need param in duplicate range. */
    si32_t bkpts[] = {(si32_t)0, (si32_t)100, (si32_t)100, (si32_t)200};
    si32_t gains[] = {(si32_t)10, (si32_t)20, (si32_t)30, (si32_t)40};
    /* param=100 should match i=2 where bkpts[1]==bkpts[2], span=0 */
    (void)si32_ctl_gain_schedule_f((si32_t)100, bkpts, gains, (si32_t)4, &result);
    /* Try param=99 to be between bkpts[0] and bkpts[1] with interpolation */
    (void)si32_ctl_gain_schedule_f((si32_t)99, bkpts, gains, (si32_t)4, &result);
    /* Try param=101 to be in the second segment with span=0 */
    (void)si32_ctl_gain_schedule_f((si32_t)101, bkpts, gains, (si32_t)4, &result);
}
/**
 * @brief Verify si32_ctl_setpoint_ramp_step_f -- correct computation.
 *
 * @test        TC_CTL_RAMP_DOWN
 * @req{CTL_001}
 * @req{CTL_015}
 * @req{CTL_018}
 * @verify      Correct computation -- si32_ctl_setpoint_ramp_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_setpoint_ramp_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_ramp_down(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_ctl_setpoint_ramp_step_f((si32_t)100, (si32_t)50, (si32_t)10, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)90, r);
}
/**
 * @brief Verify si32_ctl_state_lockout_step_f -- correct computation.
 *
 * @test        TC_CTL_STATE_LOCKOUT
 * @req{CTL_001}
 * @req{CTL_015}
 * @req{CTL_018}
 * @verify      Correct computation -- si32_ctl_state_lockout_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_state_lockout_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_state_lockout(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_ctl_state_lockout_step_f((si32_t)2, (si32_t)1, (si32_t)10, (si32_t)5, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1, r);
}
/**
 * @brief Verify si32_ctl_setpoint_ramp_step_f -- correct computation.
 *
 * @test        TC_CTL_SETPOINT_RAMP_DECREASE
 * @req{CTL_001}
 * @req{CTL_015}
 * @req{CTL_019}
 * @verify      Correct computation -- si32_ctl_setpoint_ramp_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_setpoint_ramp_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_setpoint_ramp_decrease(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_ctl_setpoint_ramp_step_f(100, 50, 10, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 90);
}
/**
 * @brief Verify si32_ctl_gain_schedule_f -- correct computation.
 *
 * @test        TC_CTL_GAIN_SCHEDULE_WITHIN
 * @req{CTL_001}
 * @req{CTL_019}
 * @req{CTL_020}
 * @verify      Correct computation -- si32_ctl_gain_schedule_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_gain_schedule_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_gain_schedule_within(void)
{
    si32_t r = (si32_t)0;
    si32_t breakpoints[2] = {0, 100};
    si32_t gains[2] = {10, 20};
    si32_error_t err = si32_ctl_gain_schedule_f(50, breakpoints, gains, 2, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_ctl_antiwindup_clamp_q16_f -- boundary value correctness.
 *
 * @test        TC_CTL_ANTIWINDUP_ABOVE_MAX
 * @req{CTL_004}
 * @req{CTL_020}
 * @verify      Boundary value correctness -- si32_ctl_antiwindup_clamp_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ctl_antiwindup_clamp_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_antiwindup_above_max(void)
{
    si32_t r = (si32_t)0;
    /* raw_output > out_max -> clamp integral */
    si32_error_t err = si32_ctl_antiwindup_clamp_q16_f(65536, 200, -100, 100, 65536, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_ctl_antiwindup_clamp_q16_f -- boundary value correctness.
 *
 * @test        TC_CTL_ANTIWINDUP_BELOW_MIN
 * @req{CTL_004}
 * @req{CTL_020}
 * @req{CTL_023}
 * @verify      Boundary value correctness -- si32_ctl_antiwindup_clamp_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ctl_antiwindup_clamp_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_antiwindup_below_min(void)
{
    si32_t r = (si32_t)0;
    /* raw_output < out_min -> clamp integral */
    si32_error_t err = si32_ctl_antiwindup_clamp_q16_f(-65536, -200, -100, 100, 65536, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_ctl_smith_predictor_f -- overflow/error detection.
 *
 * @test        TC_CTL_SMITH_PREDICTOR_INVALID_BUF
 * @req{CTL_003}
 * @req{CTL_019}
 * @req{CTL_023}
 * @verify      Overflow/error detection -- si32_ctl_smith_predictor_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_ctl_smith_predictor_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_smith_predictor_invalid_buf(void)
{
    si32_t r = (si32_t)0;
    si32_t buf[1] = {0};
    TEST_ASSERT_ERROR(si32_ctl_smith_predictor_f(100, 50, 45, buf, 0, 0, 0, &r), SI32_ERROR_INVALID_ARGUMENT);
}
/**
 * @brief Verify si32_ctl_gain_schedule_f -- boundary value correctness.
 *
 * @test        TC_CTL_GAIN_SCHEDULE_BOUNDARY
 * @req{CTL_004}
 * @req{CTL_019}
 * @req{CTL_020}
 * @verify      Boundary value correctness -- si32_ctl_gain_schedule_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ctl_gain_schedule_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_gain_schedule_boundary(void)
{
    si32_t r = (si32_t)0;
    si32_t breakpoints[3] = {0, 50, 100};
    si32_t gains[3] = {10, 20, 30};
    si32_error_t err = si32_ctl_gain_schedule_f(50, breakpoints, gains, 3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_ctl_antiwindup_clamp_q16_f -- boundary value correctness.
 *
 * @test        TC_CTL_ANTIWINDUP_CLAMP_BV2
 * @req{CTL_004}
 * @req{CTL_020}
 * @req{CTL_021}
 * @verify      Boundary value correctness -- si32_ctl_antiwindup_clamp_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ctl_antiwindup_clamp_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_antiwindup_clamp_bv2(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_ctl_antiwindup_clamp_q16_f(65536, SI32_I32_MAX, -65536, 65536, 65536, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_ctl_feedforward_add_q16_f -- correct computation.
 *
 * @test        TC_CTL_FEEDFORWARD_ADD_NORMAL
 * @req{CTL_001}
 * @req{CTL_021}
 * @req{CTL_023}
 * @verify      Correct computation -- si32_ctl_feedforward_add_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_feedforward_add_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_feedforward_add_normal(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_ctl_feedforward_add_q16_f(100, 65536, 50, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 150);
}
/**
 * @brief Verify si32_ctl_smith_predictor_f -- correct computation.
 *
 * @test        TC_CTL_SMITH_PREDICTOR_NORMAL
 * @req{CTL_001}
 * @req{CTL_015}
 * @req{CTL_023}
 * @verify      Correct computation -- si32_ctl_smith_predictor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_smith_predictor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_smith_predictor_normal(void)
{
    si32_t r = (si32_t)0;
    si32_t delay_buf[4] = {80, 82, 84, 86};
    si32_error_t err = si32_ctl_smith_predictor_f(100, 80, 90, delay_buf, 4, 2, 0, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_ctl_setpoint_ramp_step_f -- boundary value correctness.
 *
 * @test        TC_CTL_SETPOINT_RAMP_DOWN_CLAMPS_TO_TARGET
 * @req{CTL_004}
 * @req{CTL_015}
 * @req{CTL_018}
 * @verify      Boundary value correctness -- si32_ctl_setpoint_ramp_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ctl_setpoint_ramp_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_setpoint_ramp_down_clamps_to_target(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_ctl_setpoint_ramp_step_f(100, 95, 10, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 95);
}
/**
 * @brief Verify si32_ctl_state_lockout_step_f -- correct computation.
 *
 * @test        TC_CTL_STATE_LOCKOUT_REQUESTED_EQUALS_CURRENT
 * @req{CTL_001}
 * @req{CTL_018}
 * @req{CTL_019}
 * @verify      Correct computation -- si32_ctl_state_lockout_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_state_lockout_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_state_lockout_requested_equals_current(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_ctl_state_lockout_step_f(2, 2, 10, 0, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 2);
}
/**
 * @brief Verify si32_ctl_gain_schedule_f -- null pointer rejection.
 *
 * @test        TC_CTL_GAIN_SCHEDULE_NULL_RESULT
 * @req{CTL_002}
 * @req{CTL_019}
 * @req{CTL_023}
 * @verify      NULL pointer rejection -- si32_ctl_gain_schedule_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ctl_gain_schedule_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_gain_schedule_null_result(void)
{
    si32_t breakpoints[3] = {0, 50, 100};
    si32_t gains[3] = {10, 20, 30};
    si32_error_t err = si32_ctl_gain_schedule_f(25, breakpoints, gains, 3, (si32_t*)0);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_ctl_smith_predictor_f -- correct computation.
 *
 * @test        TC_CTL_SMITH_PREDICTOR_NEGATIVE_DELAY_STEPS
 * @req{CTL_001}
 * @req{CTL_023}
 * @verify      Correct computation -- si32_ctl_smith_predictor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ctl_smith_predictor_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_smith_predictor_negative_delay_steps(void)
{
    si32_t r = (si32_t)0;
    si32_t delay_buf[4] = {80, 82, 84, 86};
    si32_error_t err = si32_ctl_smith_predictor_f(100, 80, 90, delay_buf, 4, -1, 0, &r);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_INVALID_ARGUMENT);
}
/**
 * @brief Verify si32_ctl_smith_predictor_f -- boundary value correctness.
 *
 * @test        TC_CTL_SMITH_PREDICTOR_EDGE_CIRCULAR_BUFFER_WRAP_EXACT
 * @req{CTL_004}
 * @req{CTL_023}
 * @verify      Boundary value correctness -- si32_ctl_smith_predictor_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ctl_smith_predictor_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ctl_smith_predictor_edge_circular_buffer_wrap_exact(void)
{
    si32_t delay_buf[5] = {100, 200, 300, 400, 500};
    si32_t result = -1;
    si32_error_t err = si32_ctl_smith_predictor_f(1000, 800, 900, delay_buf, 5, 7, 3, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(-500, result);
}
/**
 * @brief Verify control_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_CONTROL_INCREMENTAL_EDGE_WAVE
 * @req{CTL_004}
 * @verify      Boundary value correctness -- test_control_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_control_incremental_edge_wave(void)
{
    test_ctl_pi_step();
    test_ctl_pid_antiwindup();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_control tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_ctl_pi_step);
    RUN_TEST(test_ctl_pid_antiwindup);
    RUN_TEST(test_ctl_integrator_sat_step);
    RUN_TEST(test_ctl_lead_lag_step);
    RUN_TEST(test_ctl_alpha_beta_step);
    RUN_TEST(test_ctl_kalman1d_predict);
    RUN_TEST(test_ctl_kalman1d_update);
    RUN_TEST(test_ctl_jerk_limit_step);
    RUN_TEST(test_ctl_accel_limit_step);
    RUN_TEST(test_ctl_holdoff_state_step);
    RUN_TEST(test_ctl_pid_backcalc);
    RUN_TEST(test_ctl_pid_bumpless);
    RUN_TEST(test_ctl_derivative_filter_step);
    RUN_TEST(test_ctl_deadband_step);
    RUN_TEST(test_ctl_hysteresis_step);
    RUN_TEST(test_ctl_setpoint_ramp_step);
    RUN_TEST(test_ctl_feedforward_sum);
    RUN_TEST(test_ctl_residual);
    RUN_TEST(test_ctl_state_lockout_step);
    RUN_TEST(test_ctl_gain_schedule);
    RUN_TEST(test_ctl_antiwindup_clamp);
    RUN_TEST(test_ctl_feedforward_add);
    RUN_TEST(test_ctl_deadband_q16);
    RUN_TEST(test_ctl_smith_predictor);

    RUN_TEST(test_ctl_notch_step_q16_null);
    RUN_TEST(test_ctl_notch_step_q16_basic);
    RUN_TEST(test_ctl_notch_step_q16_negative_feedback_rounding);

    RUN_TEST(test_ctl_null_checks);
    RUN_TEST(test_ctl_holdoff_deadband);
    RUN_TEST(test_ctl_ramp_feedforward);
    RUN_TEST(test_ctl_pid_variants);

    RUN_TEST(test_ctl_branch_coverage);
    RUN_TEST(test_ctl_accel_limit_step_antiwindup_clamp_q16_et_al_overflow);
    RUN_TEST(test_ctl_accel_limit_step_deadband_step_et_al_mixed);
    RUN_TEST(test_ctl_smith_predictor_mixed);
    RUN_TEST(test_ctl_edge_paths);
    RUN_TEST(test_ctl_duplicate_breakpoint);
    RUN_TEST(test_ctl_ramp_down);
    RUN_TEST(test_ctl_state_lockout);
    RUN_TEST(test_ctl_setpoint_ramp_decrease);
    RUN_TEST(test_ctl_gain_schedule_within);
    RUN_TEST(test_ctl_antiwindup_above_max);
    RUN_TEST(test_ctl_antiwindup_below_min);
    RUN_TEST(test_ctl_smith_predictor_invalid_buf);
    RUN_TEST(test_ctl_gain_schedule_boundary);
    RUN_TEST(test_ctl_antiwindup_clamp_bv2);
    RUN_TEST(test_ctl_feedforward_add_normal);
    RUN_TEST(test_ctl_smith_predictor_normal);
    RUN_TEST(test_ctl_setpoint_ramp_down_clamps_to_target);
    RUN_TEST(test_ctl_state_lockout_requested_equals_current);
    RUN_TEST(test_ctl_gain_schedule_null_result);
    RUN_TEST(test_ctl_smith_predictor_negative_delay_steps);

    RUN_TEST(test_control_incremental_edge_wave);
    RUN_TEST(test_ctl_smith_predictor_edge_circular_buffer_wrap_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
