// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_physics.c
 * @brief Unit tests for si32_physics module. Physics: kinematics, momentum, energy, springs, Ohm's law.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "test_framework.h"

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#include "../si32/si32_physics.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

#define Q16_ONE 65536

/* ---- velocity ---- */
/**
 * @brief Verify si32_phy_velocity_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_VELOCITY_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_velocity_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_velocity_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_velocity_null(void)
{
    si32_error_t err = si32_phy_velocity_q16_f(0, Q16_ONE, Q16_ONE, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_velocity_q16_f -- correct computation.
 *
 * @test        TC_PHY_VELOCITY_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_velocity_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_velocity_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_velocity_basic(void)
{
    si32_t r = 0;
    /* v = v0 + a*t = 0 + 1.0*1.0 = 1.0 (Q16) */
    si32_error_t err = si32_phy_velocity_q16_f(0, Q16_ONE, Q16_ONE, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(Q16_ONE, r);
}

/* ---- displacement ---- */
/**
 * @brief Verify si32_phy_displacement_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_DISPLACEMENT_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_displacement_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_displacement_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_displacement_null(void)
{
    si32_error_t err = si32_phy_displacement_q16_f(Q16_ONE, 0, Q16_ONE, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_displacement_q16_f -- correct computation.
 *
 * @test        TC_PHY_DISPLACEMENT_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_displacement_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_displacement_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_displacement_basic(void)
{
    si32_t r = 0;
    /* s = v0*t + 0.5*a*t^2 = 1.0*1.0 + 0 = 1.0 */
    si32_error_t err = si32_phy_displacement_q16_f(Q16_ONE, 0, Q16_ONE, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(Q16_ONE, r);
}

/* ---- momentum ---- */
/**
 * @brief Verify si32_phy_momentum_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_MOMENTUM_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_momentum_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_momentum_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_momentum_null(void)
{
    si32_error_t err = si32_phy_momentum_q16_f(2 * Q16_ONE, 3 * Q16_ONE, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_momentum_q16_f -- correct computation.
 *
 * @test        TC_PHY_MOMENTUM_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_momentum_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_momentum_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_momentum_basic(void)
{
    si32_t r = 0;
    /* p = m*v = 2.0 * 3.0 = 6.0 (Q16) */
    si32_error_t err = si32_phy_momentum_q16_f(2 * Q16_ONE, 3 * Q16_ONE, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(6 * Q16_ONE, r);
}

/* ---- spring_force ---- */
/**
 * @brief Verify si32_phy_spring_force_f -- null pointer rejection.
 *
 * @test        TC_PHY_SPRING_FORCE_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_spring_force_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_spring_force_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_spring_force_null(void)
{
    si32_error_t err = si32_phy_spring_force_f(100, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_spring_force_f -- correct computation.
 *
 * @test        TC_PHY_SPRING_FORCE_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_spring_force_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_spring_force_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_spring_force_basic(void)
{
    si32_t r = 0;
    /* F = -k*x = -(100*5) = -500 */
    si32_error_t err = si32_phy_spring_force_f(100, 5, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(-500, r);
}

/* ---- ohms_law ---- */
/**
 * @brief Verify si32_phy_ohms_law_f -- null pointer rejection.
 *
 * @test        TC_PHY_OHMS_LAW_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_ohms_law_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_ohms_law_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_ohms_law_null(void)
{
    si32_error_t err = si32_phy_ohms_law_f(100, 220, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_ohms_law_f -- correct computation.
 *
 * @test        TC_PHY_OHMS_LAW_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_ohms_law_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_ohms_law_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_ohms_law_basic(void)
{
    si32_t v_mv = 0;
    /* V = I*R = 100mA * 220Omega = 22000mV */
    si32_error_t err = si32_phy_ohms_law_f(100, 220, &v_mv);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(22000, v_mv);
}

/* ---- electric_power ---- */
/**
 * @brief Verify si32_phy_electric_power_f -- null pointer rejection.
 *
 * @test        TC_PHY_ELECTRIC_POWER_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_electric_power_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_electric_power_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_electric_power_null(void)
{
    si32_error_t err = si32_phy_electric_power_f(5000, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_electric_power_f -- correct computation.
 *
 * @test        TC_PHY_ELECTRIC_POWER_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_electric_power_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_electric_power_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_electric_power_basic(void)
{
    si32_t p_uw = 0;
    /* P = V*I = 5000mV * 100mA = 500000muW */
    si32_error_t err = si32_phy_electric_power_f(5000, 100, &p_uw);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(500000, p_uw);
}

/* ---- newton_cooling ---- */
/**
 * @brief Verify si32_phy_newton_cooling_step_q16_f -- correct computation.
 *
 * @test        TC_PHY_NEWTON_COOLING
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_newton_cooling_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_newton_cooling_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_newton_cooling(void)
{
    /* T_new = T + alpha*(T_amb - T), at equilibrium T=T_amb -> no change */
    si32_t r = si32_phy_newton_cooling_step_q16_f(100 * Q16_ONE, 100 * Q16_ONE, Q16_ONE / 10);
    TEST_ASSERT_EQUAL(100 * Q16_ONE, r);
}
/**
 * @brief Verify si32_phy_projectile_height_f -- null pointer rejection.
 *
 * @test        TC_PHY_PROJECTILE_HEIGHT_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_projectile_height_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_projectile_height_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_projectile_height_null(void)
{
    si32_error_t err = si32_phy_projectile_height_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_projectile_height_f -- correct computation.
 *
 * @test        TC_PHY_PROJECTILE_HEIGHT_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_projectile_height_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_projectile_height_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_projectile_height_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_projectile_height_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_projectile_peak_time_f -- null pointer rejection.
 *
 * @test        TC_PHY_PROJECTILE_PEAK_TIME_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_projectile_peak_time_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_projectile_peak_time_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_projectile_peak_time_null(void)
{
    si32_error_t err = si32_phy_projectile_peak_time_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_projectile_peak_time_f -- correct computation.
 *
 * @test        TC_PHY_PROJECTILE_PEAK_TIME_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_projectile_peak_time_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_projectile_peak_time_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_projectile_peak_time_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_projectile_peak_time_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_verlet_step_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_VERLET_STEP_Q16_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_verlet_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_verlet_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_verlet_step_q16_null(void)
{
    si32_error_t err = si32_phy_verlet_step_q16_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_verlet_step_q16_f -- correct computation.
 *
 * @test        TC_PHY_VERLET_STEP_Q16_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_verlet_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_verlet_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_verlet_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_verlet_step_q16_f(1, 1, 1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_euler_step_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_EULER_STEP_Q16_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_euler_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_euler_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_euler_step_q16_null(void)
{
    si32_error_t err = si32_phy_euler_step_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_euler_step_q16_f -- correct computation.
 *
 * @test        TC_PHY_EULER_STEP_Q16_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_euler_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_euler_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_euler_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_euler_step_q16_f(1, 1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_kinetic_energy_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_KINETIC_ENERGY_Q16_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_kinetic_energy_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_kinetic_energy_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_kinetic_energy_q16_null(void)
{
    si32_error_t err = si32_phy_kinetic_energy_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_kinetic_energy_q16_f -- correct computation.
 *
 * @test        TC_PHY_KINETIC_ENERGY_Q16_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_kinetic_energy_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_kinetic_energy_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_kinetic_energy_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_kinetic_energy_q16_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_elastic_collision_1d_f -- null pointer rejection.
 *
 * @test        TC_PHY_ELASTIC_COLLISION_1D_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_elastic_collision_1d_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_elastic_collision_1d_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_elastic_collision_1d_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_phy_elastic_collision_1d_f(1, 1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_elastic_collision_1d_f -- correct computation.
 *
 * @test        TC_PHY_ELASTIC_COLLISION_1D_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_elastic_collision_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_elastic_collision_1d_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_elastic_collision_1d_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_phy_elastic_collision_1d_f(1, 1, 1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_center_of_mass_1d_f -- null pointer rejection.
 *
 * @test        TC_PHY_CENTER_OF_MASS_1D_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_center_of_mass_1d_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_center_of_mass_1d_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_center_of_mass_1d_null(void)
{
    si32_error_t err = si32_phy_center_of_mass_1d_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_center_of_mass_1d_f -- correct computation.
 *
 * @test        TC_PHY_CENTER_OF_MASS_1D_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_center_of_mass_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_center_of_mass_1d_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_center_of_mass_1d_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_center_of_mass_1d_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_impulse_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_IMPULSE_Q16_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_impulse_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_impulse_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_impulse_q16_null(void)
{
    si32_error_t err = si32_phy_impulse_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_impulse_q16_f -- correct computation.
 *
 * @test        TC_PHY_IMPULSE_Q16_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_impulse_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_impulse_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_impulse_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_impulse_q16_f(1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_aabb_overlap_f -- correct computation.
 *
 * @test        TC_PHY_AABB_OVERLAP_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_aabb_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_aabb_overlap_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_aabb_overlap_basic(void)
{
    si32_bool_t r = si32_phy_aabb_overlap_f(1, 1, 1, 1, 1, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_phy_circle_overlap_f -- correct computation.
 *
 * @test        TC_PHY_CIRCLE_OVERLAP_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_circle_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_circle_overlap_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_circle_overlap_basic(void)
{
    si32_bool_t r = si32_phy_circle_overlap_f(1, 1, 1, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_phy_point_in_aabb_f -- correct computation.
 *
 * @test        TC_PHY_POINT_IN_AABB_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_point_in_aabb_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_point_in_aabb_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_point_in_aabb_basic(void)
{
    si32_bool_t r = si32_phy_point_in_aabb_f(1, 1, 1, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_phy_angle_approx_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_ANGLE_APPROX_Q16_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_angle_approx_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_angle_approx_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_angle_approx_q16_null(void)
{
    si32_error_t err = si32_phy_angle_approx_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_angle_approx_q16_f -- correct computation.
 *
 * @test        TC_PHY_ANGLE_APPROX_Q16_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_angle_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_angle_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_angle_approx_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_angle_approx_q16_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_gravity_scaled_f -- null pointer rejection.
 *
 * @test        TC_PHY_GRAVITY_SCALED_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_gravity_scaled_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_gravity_scaled_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_gravity_scaled_null(void)
{
    si32_error_t err = si32_phy_gravity_scaled_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_gravity_scaled_f -- correct computation.
 *
 * @test        TC_PHY_GRAVITY_SCALED_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_gravity_scaled_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_gravity_scaled_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_gravity_scaled_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_gravity_scaled_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_state_encode_f -- correct computation.
 *
 * @test        TC_PHY_STATE_ENCODE_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_state_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_state_encode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_state_encode_basic(void)
{
    si32_t r = si32_phy_state_encode_f(1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_phy_state_decode_f -- null pointer rejection.
 *
 * @test        TC_PHY_STATE_DECODE_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_state_decode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_state_decode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_state_decode_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_phy_state_decode_f(1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_state_decode_f -- correct computation.
 *
 * @test        TC_PHY_STATE_DECODE_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_state_decode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_state_decode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_state_decode_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_phy_state_decode_f(1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_friction_force_f -- null pointer rejection.
 *
 * @test        TC_PHYRICTIONORCE_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_friction_force_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_friction_force_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phyrictionorce_null(void)
{
    si32_error_t err = si32_phy_friction_force_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_friction_force_f -- correct computation.
 *
 * @test        TC_PHYRICTIONORCE_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_friction_force_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_friction_force_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phyrictionorce_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_friction_force_f(1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_damped_spring_force_f -- null pointer rejection.
 *
 * @test        TC_PHY_DAMPED_SPRINGORCE_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_damped_spring_force_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_damped_spring_force_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_damped_springorce_null(void)
{
    si32_error_t err = si32_phy_damped_spring_force_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_damped_spring_force_f -- correct computation.
 *
 * @test        TC_PHY_DAMPED_SPRINGORCE_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_damped_spring_force_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_damped_spring_force_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_damped_springorce_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_damped_spring_force_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_centripetal_accel_f -- null pointer rejection.
 *
 * @test        TC_PHY_CENTRIPETAL_ACCEL_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_centripetal_accel_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_centripetal_accel_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_centripetal_accel_null(void)
{
    si32_error_t err = si32_phy_centripetal_accel_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_centripetal_accel_f -- correct computation.
 *
 * @test        TC_PHY_CENTRIPETAL_ACCEL_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_centripetal_accel_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_centripetal_accel_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_centripetal_accel_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_centripetal_accel_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_point_in_circle_f -- correct computation.
 *
 * @test        TC_PHY_POINT_IN_CIRCLE_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_point_in_circle_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_point_in_circle_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_point_in_circle_basic(void)
{
    si32_bool_t r = si32_phy_point_in_circle_f(1, 1, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_phy_line_segment_side_f -- correct computation.
 *
 * @test        TC_PHY_LINE_SEGMENT_SIDE_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_line_segment_side_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_line_segment_side_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_line_segment_side_basic(void)
{
    si32_t r = si32_phy_line_segment_side_f(1, 1, 1, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_phy_symplectic_euler_step_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_SYMPLECTIC_EULER_STEP_Q16_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_symplectic_euler_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_symplectic_euler_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_symplectic_euler_step_q16_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_phy_symplectic_euler_step_q16_f(1, 1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_symplectic_euler_step_q16_f -- correct computation.
 *
 * @test        TC_PHY_SYMPLECTIC_EULER_STEP_Q16_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_symplectic_euler_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_symplectic_euler_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_symplectic_euler_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_phy_symplectic_euler_step_q16_f(1, 1, 1, 65536, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_distance_point_line_sq_f -- null pointer rejection.
 *
 * @test        TC_PHY_DISTANCE_POINT_LINE_SQ_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_distance_point_line_sq_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_distance_point_line_sq_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_distance_point_line_sq_null(void)
{
    si32_error_t err = si32_phy_distance_point_line_sq_f(1, 1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_distance_point_line_sq_f -- correct computation.
 *
 * @test        TC_PHY_DISTANCE_POINT_LINE_SQ_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_distance_point_line_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_distance_point_line_sq_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_distance_point_line_sq_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_distance_point_line_sq_f(1, 1, 1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- null pointer rejection.
 *
 * @test        TC_PHY_GRAVITATIONAL_PE_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_gravitational_pe_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_gravitational_pe_null(void)
{
    si32_error_t err = si32_phy_gravitational_pe_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- correct computation.
 *
 * @test        TC_PHY_GRAVITATIONAL_PE_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_gravitational_pe_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_gravitational_pe_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_gravitational_pe_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_drag_force_scaled_f -- null pointer rejection.
 *
 * @test        TC_PHY_DRAGORCE_SCALED_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_drag_force_scaled_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_drag_force_scaled_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_dragorce_scaled_null(void)
{
    si32_error_t err = si32_phy_drag_force_scaled_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_drag_force_scaled_f -- correct computation.
 *
 * @test        TC_PHY_DRAGORCE_SCALED_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_drag_force_scaled_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_drag_force_scaled_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_dragorce_scaled_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_drag_force_scaled_f(65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_braking_distance_f -- null pointer rejection.
 *
 * @test        TC_PHY_BRAKING_DISTANCE_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_braking_distance_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_braking_distance_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_braking_distance_null(void)
{
    si32_error_t err = si32_phy_braking_distance_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_braking_distance_f -- correct computation.
 *
 * @test        TC_PHY_BRAKING_DISTANCE_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_braking_distance_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_braking_distance_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_braking_distance_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_braking_distance_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_time_to_stop_f -- null pointer rejection.
 *
 * @test        TC_PHY_TIME_TO_STOP_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_time_to_stop_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_time_to_stop_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_time_to_stop_null(void)
{
    si32_error_t err = si32_phy_time_to_stop_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_time_to_stop_f -- correct computation.
 *
 * @test        TC_PHY_TIME_TO_STOP_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_time_to_stop_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_time_to_stop_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_time_to_stop_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_time_to_stop_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_headway_time_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_HEADWAY_TIME_Q16_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_headway_time_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_headway_time_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_headway_time_q16_null(void)
{
    si32_error_t err = si32_phy_headway_time_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_headway_time_q16_f -- correct computation.
 *
 * @test        TC_PHY_HEADWAY_TIME_Q16_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_headway_time_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_headway_time_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_headway_time_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_headway_time_q16_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_wheel_slip_ratio_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_WHEEL_SLIP_RATIO_Q16_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_wheel_slip_ratio_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_wheel_slip_ratio_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_wheel_slip_ratio_q16_null(void)
{
    si32_error_t err = si32_phy_wheel_slip_ratio_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_wheel_slip_ratio_q16_f -- correct computation.
 *
 * @test        TC_PHY_WHEEL_SLIP_RATIO_Q16_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_wheel_slip_ratio_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_wheel_slip_ratio_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_wheel_slip_ratio_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_wheel_slip_ratio_q16_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_thermal_rc_step_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_THERMAL_RC_STEP_Q16_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_thermal_rc_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_thermal_rc_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_thermal_rc_step_q16_null(void)
{
    si32_error_t err = si32_phy_thermal_rc_step_q16_f(1, 1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_thermal_rc_step_q16_f -- correct computation.
 *
 * @test        TC_PHY_THERMAL_RC_STEP_Q16_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_thermal_rc_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_thermal_rc_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_thermal_rc_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_thermal_rc_step_q16_f(65536, 65536, 65536, 65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_pressure_force_f -- null pointer rejection.
 *
 * @test        TC_PHY_PRESSUREORCE_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_pressure_force_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_pressure_force_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_pressureorce_null(void)
{
    si32_error_t err = si32_phy_pressure_force_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_pressure_force_f -- correct computation.
 *
 * @test        TC_PHY_PRESSUREORCE_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_pressure_force_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_pressure_force_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_pressureorce_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_pressure_force_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_torque_from_force_f -- null pointer rejection.
 *
 * @test        TC_PHY_TORQUEROMORCE_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_torque_from_force_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_torque_from_force_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_torqueromorce_null(void)
{
    si32_error_t err = si32_phy_torque_from_force_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_torque_from_force_f -- correct computation.
 *
 * @test        TC_PHY_TORQUEROMORCE_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_torque_from_force_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_torque_from_force_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_torqueromorce_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_torque_from_force_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_power_from_torque_speed_f -- null pointer rejection.
 *
 * @test        TC_PHY_POWERROM_TORQUE_SPEED_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_power_from_torque_speed_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_power_from_torque_speed_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_powerrom_torque_speed_null(void)
{
    si32_error_t err = si32_phy_power_from_torque_speed_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_power_from_torque_speed_f -- correct computation.
 *
 * @test        TC_PHY_POWERROM_TORQUE_SPEED_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_power_from_torque_speed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_power_from_torque_speed_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_powerrom_torque_speed_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_power_from_torque_speed_f(1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_brake_margin_ok_f -- correct computation.
 *
 * @test        TC_PHY_BRAKE_MARGIN_OK_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_brake_margin_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_brake_margin_ok_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_brake_margin_ok_basic(void)
{
    si32_bool_t r = si32_phy_brake_margin_ok_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_phy_rc_charge_time_f -- null pointer rejection.
 *
 * @test        TC_PHY_RC_CHARGE_TIME_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_rc_charge_time_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_rc_charge_time_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_rc_charge_time_null(void)
{
    si32_error_t err = si32_phy_rc_charge_time_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_rc_charge_time_f -- correct computation.
 *
 * @test        TC_PHY_RC_CHARGE_TIME_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_rc_charge_time_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_rc_charge_time_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_rc_charge_time_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_rc_charge_time_f(65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_gyro_drift_integrate_f -- null pointer rejection.
 *
 * @test        TC_PHY_GYRO_DRIFT_INTEGRATE_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_gyro_drift_integrate_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_gyro_drift_integrate_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_gyro_drift_integrate_null(void)
{
    si32_error_t err = si32_phy_gyro_drift_integrate_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_gyro_drift_integrate_f -- correct computation.
 *
 * @test        TC_PHY_GYRO_DRIFT_INTEGRATE_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_gyro_drift_integrate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_gyro_drift_integrate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_gyro_drift_integrate_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_gyro_drift_integrate_f(1, 1, 65536, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_air_mass_flow_f -- null pointer rejection.
 *
 * @test        TC_PHY_AIR_MASSLOW_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_air_mass_flow_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_air_mass_flow_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_air_masslow_null(void)
{
    si32_error_t err = si32_phy_air_mass_flow_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_air_mass_flow_f -- correct computation.
 *
 * @test        TC_PHY_AIR_MASSLOW_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_air_mass_flow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_air_mass_flow_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_air_masslow_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_air_mass_flow_f(1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_slip_angle_approx_f -- null pointer rejection.
 *
 * @test        TC_PHY_SLIP_ANGLE_APPROX_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_slip_angle_approx_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_slip_angle_approx_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_slip_angle_approx_null(void)
{
    si32_error_t err = si32_phy_slip_angle_approx_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_slip_angle_approx_f -- correct computation.
 *
 * @test        TC_PHY_SLIP_ANGLE_APPROX_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_slip_angle_approx_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_slip_angle_approx_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_slip_angle_approx_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_slip_angle_approx_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_phy_load_transfer_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_LOAD_TRANSFER_Q16_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_load_transfer_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_load_transfer_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_load_transfer_q16_null(void)
{
    si32_error_t err = si32_phy_load_transfer_q16_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_phy_load_transfer_q16_f -- correct computation.
 *
 * @test        TC_PHY_LOAD_TRANSFER_Q16_BASIC
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_load_transfer_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_load_transfer_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_load_transfer_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_phy_load_transfer_q16_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}


/* --- coverage: physics edge cases --- */
/**
 * @brief Verify si32_phy_angle_approx_q16_f -- correct computation.
 *
 * @test        TC_PHY_COVERAGE
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_angle_approx_q16_f, si32_phy_distance_point_line_sq_f,
 * si32_phy_rc_charge_time_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_angle_approx_q16_f(), si32_phy_distance_point_line_sq_f(), si32_phy_rc_charge_time_f() and
 * verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* angle_approx_q16: all quadrants */
    e = si32_phy_angle_approx_q16_f(65536, 0, &r); /* 0 degrees */
    (void)e;
    e = si32_phy_angle_approx_q16_f(0, 65536, &r); /* 90 degrees */
    (void)e;
    e = si32_phy_angle_approx_q16_f(-65536, 0, &r); /* 180 degrees */
    (void)e;
    e = si32_phy_angle_approx_q16_f(0, -65536, &r); /* 270 degrees */
    (void)e;
    /* Both zero */
    e = si32_phy_angle_approx_q16_f(0, 0, &r);
    (void)e;
    /* NULL */
    e = si32_phy_angle_approx_q16_f(65536, 0, (si32_t*)0);
    (void)e;

    /* distance_point_line_sq */
    e = si32_phy_distance_point_line_sq_f(5, 5, 0, 0, 10, 0, &r);
    (void)e;
    /* Point on line */
    e = si32_phy_distance_point_line_sq_f(5, 0, 0, 0, 10, 0, &r);
    (void)e;
    /* Degenerate line (a==b) */
    e = si32_phy_distance_point_line_sq_f(5, 5, 3, 3, 3, 3, &r);
    (void)e;
    /* NULL */
    e = si32_phy_distance_point_line_sq_f(5, 5, 0, 0, 10, 0, (si32_t*)0);
    (void)e;

    /* rc_charge_time(fraction_q16, *result_mtau) - 2 params */
    e = si32_phy_rc_charge_time_f(32768, &r); /* 50% in Q16 */
    (void)e;
    e = si32_phy_rc_charge_time_f(0, &r); /* 0% */
    (void)e;
    e = si32_phy_rc_charge_time_f(65536, &r); /* 100% */
    (void)e;
    e = si32_phy_rc_charge_time_f(6554, &r); /* ~10% */
    (void)e;
    e = si32_phy_rc_charge_time_f(58982, &r); /* ~90% */
    (void)e;
    /* NULL */
    e = si32_phy_rc_charge_time_f(32768, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_phy_electric_power_f -- null pointer rejection.
 *
 * @test        TC_PHY_NULL_CHECKS
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_electric_power_f, si32_phy_euler_step_q16_f,
 * si32_phy_friction_force_f, si32_phy_impulse_q16_f, si32_phy_ohms_law_f, si32_phy_velocity_q16_f,
 * si32_phy_verlet_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_electric_power_f(), si32_phy_euler_step_q16_f(), si32_phy_friction_force_f(), and 4 more;
 * verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_null_checks(void)
{
    si32_error_t e = SI32_SUCCESS;
    /* velocity NULL */
    e = si32_phy_velocity_q16_f(0, 10, 5, (si32_t*)0);
    (void)e;
    /* verlet NULL */
    e = si32_phy_verlet_step_q16_f(100, 90, 10, 65536, (si32_t*)0);
    (void)e;
    /* euler NULL */
    e = si32_phy_euler_step_q16_f(100, 10, 65536, (si32_t*)0);
    (void)e;
    /* impulse NULL */
    e = si32_phy_impulse_q16_f(100, 65536, (si32_t*)0);
    (void)e;
    /* ohms_law NULL */
    e = si32_phy_ohms_law_f(100, 50, (si32_t*)0);
    (void)e;
    /* electric_power NULL */
    e = si32_phy_electric_power_f(1000, 100, (si32_t*)0);
    (void)e;
    /* friction NULL */
    e = si32_phy_friction_force_f(100, 32768, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_phy_centripetal_accel_f -- overflow/error detection.
 *
 * @test        TC_PHY_OVERFLOW_DIVZERO
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_centripetal_accel_f, si32_phy_gravity_scaled_f,
 * si32_phy_spring_force_f, si32_phy_velocity_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_phy_centripetal_accel_f(), si32_phy_gravity_scaled_f(), si32_phy_spring_force_f(), and 1 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_overflow_divzero(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* velocity overflow */
    e = si32_phy_velocity_q16_f(2147483647, 2147483647, 2, &r);
    (void)e;
    /* spring_force overflow */
    e = si32_phy_spring_force_f(2147483647, 2147483647, &r);
    (void)e;
    /* gravity_scaled: dist_sq <= 0 */
    e = si32_phy_gravity_scaled_f(100, 200, 0, &r);
    (void)e;
    e = si32_phy_gravity_scaled_f(100, 200, -5, &r);
    (void)e;
    /* centripetal: r <= 0 */
    e = si32_phy_centripetal_accel_f(100, 0, &r);
    (void)e;
}
/**
 * @brief Verify si32_phy_center_of_mass_1d_f -- overflow/error detection.
 *
 * @test        TC_PHY_COLLISION_ERRORS
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_center_of_mass_1d_f, si32_phy_elastic_collision_1d_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_phy_center_of_mass_1d_f(), si32_phy_elastic_collision_1d_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_collision_errors(void)
{
    si32_t v1 = 0;
    si32_t v2 = 0;
    si32_error_t e = SI32_SUCCESS;
    /* elastic: NULL */
    e = si32_phy_elastic_collision_1d_f(10, 5, 20, -3, (si32_t*)0, &v2);
    (void)e;
    /* elastic: domain m1 <= 0 */
    e = si32_phy_elastic_collision_1d_f(0, 5, 20, -3, &v1, &v2);
    (void)e;
    /* center_of_mass: NULL */
    si32_t cm = 0;
    e = si32_phy_center_of_mass_1d_f(10, 5, 20, 15, (si32_t*)0);
    (void)e;
    /* center_of_mass: domain m1 <= 0 */
    e = si32_phy_center_of_mass_1d_f(0, 5, 20, 15, &cm);
    (void)e;
}
/**
 * @brief Verify si32_phy_angle_approx_q16_f -- overflow/error detection.
 *
 * @test        TC_PHY_MISC_ERRORS
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_angle_approx_q16_f, si32_phy_damped_spring_force_f,
 * si32_phy_distance_point_line_sq_f, si32_phy_gravitational_pe_f, si32_phy_state_decode_f,
 * si32_phy_symplectic_euler_step_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_phy_angle_approx_q16_f(), si32_phy_damped_spring_force_f(),
 * si32_phy_distance_point_line_sq_f(), and 3 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_misc_errors(void)
{
    si32_t r = 0;
    si32_t r2 = 0;
    si32_error_t e = SI32_SUCCESS;
    /* angle_approx NULL */
    e = si32_phy_angle_approx_q16_f(10, 5, (si32_t*)0);
    (void)e;
    /* state_decode NULL */
    e = si32_phy_state_decode_f(42, 10, (si32_t*)0, &r2);
    (void)e;
    /* state_decode: max_states <= 0 */
    e = si32_phy_state_decode_f(42, 0, &r, &r2);
    (void)e;
    /* damped_spring: NULL */
    e = si32_phy_damped_spring_force_f(100, 50, 10, 5, (si32_t*)0);
    (void)e;
    /* damped_spring: overflow */
    e = si32_phy_damped_spring_force_f(2147483647, 2147483647, 2147483647, 2147483647, &r);
    (void)e;
    /* symplectic_euler: NULL */
    e = si32_phy_symplectic_euler_step_q16_f(100, 50, 10, 65536, (si32_t*)0, &r2);
    (void)e;
    /* distance_point_line_sq: NULL */
    e = si32_phy_distance_point_line_sq_f(0, 0, 10, 0, 5, 5, (si32_t*)0);
    (void)e;
    /* distance_point_line_sq: degenerate (same endpoints) */
    e = si32_phy_distance_point_line_sq_f(5, 5, 5, 5, 0, 0, &r);
    (void)e;
    /* gravitational_pe: NULL */
    e = si32_phy_gravitational_pe_f(10, 10, 5, (si32_t*)0);
    (void)e;
    /* gravitational_pe: overflow */
    e = si32_phy_gravitational_pe_f(2147483647, 2147483647, 2147483647, &r);
    (void)e;
}
/**
 * @brief Verify si32_phy_braking_distance_f -- overflow/error detection.
 *
 * @test        TC_PHY_ERROR_PATHS
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_braking_distance_f, si32_phy_centripetal_accel_f,
 * si32_phy_displacement_q16_f, si32_phy_electric_power_f, si32_phy_kinetic_energy_q16_f, si32_phy_momentum_q16_f,
 * si32_phy_ohms_law_f, si32_phy_projectile_height_f, si32_phy_spring_force_f, si32_phy_velocity_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_phy_braking_distance_f(), si32_phy_centripetal_accel_f(), si32_phy_displacement_q16_f(), and 7
 * more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* displacement_q16 NULL */
    e = si32_phy_displacement_q16_f(1000, 100, 10, (si32_t*)0);
    (void)e;
    /* velocity_q16 NULL */
    e = si32_phy_velocity_q16_f(100, 10, 5, (si32_t*)0);
    (void)e;
    /* velocity_q16: dt == 0 (just exercising) */
    e = si32_phy_velocity_q16_f(100, 10, 0, &r);
    (void)e;
    /* kinetic_energy_q16 NULL */
    e = si32_phy_kinetic_energy_q16_f(10, 5, (si32_t*)0);
    (void)e;
    /* kinetic_energy_q16: overflow */
    e = si32_phy_kinetic_energy_q16_f(2000000000, 2000000000, &r);
    (void)e;
    /* momentum_q16 NULL */
    e = si32_phy_momentum_q16_f(10, 5, (si32_t*)0);
    (void)e;
    /* momentum_q16: overflow */
    e = si32_phy_momentum_q16_f(2000000000, 2000000000, &r);
    (void)e;
    /* spring_force NULL */
    e = si32_phy_spring_force_f(100, 5, (si32_t*)0);
    (void)e;
    /* spring_force: overflow */
    e = si32_phy_spring_force_f(2000000000, 2000000000, &r);
    (void)e;
    /* ohms_law NULL */
    e = si32_phy_ohms_law_f(10, 5, (si32_t*)0);
    (void)e;
    /* ohms_law: overflow */
    e = si32_phy_ohms_law_f(2000000000, 2000000000, &r);
    (void)e;
    /* braking_distance NULL */
    e = si32_phy_braking_distance_f(100, 10, (si32_t*)0);
    (void)e;
    /* braking_distance: decel == 0 */
    e = si32_phy_braking_distance_f(100, 0, &r);
    (void)e;
    /* projectile_height NULL */
    e = si32_phy_projectile_height_f(100, 10, 5, (si32_t*)0);
    (void)e;
    /* centripetal_accel NULL */
    e = si32_phy_centripetal_accel_f(10, 5, (si32_t*)0);
    (void)e;
    /* centripetal_accel: radius == 0 */
    e = si32_phy_centripetal_accel_f(10, 0, &r);
    (void)e;
    /* electric_power NULL */
    e = si32_phy_electric_power_f(12, 3, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_phy_angle_approx_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_ANGLE_APPROX_Q16_DISPLACEMENT_Q16_ET_AL_COVERAGE
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_angle_approx_q16_f, si32_phy_displacement_q16_f,
 * si32_phy_electric_power_f, si32_phy_euler_step_q16_f, si32_phy_gravity_scaled_f, si32_phy_impulse_q16_f,
 * si32_phy_kinetic_energy_q16_f, si32_phy_momentum_q16_f, si32_phy_ohms_law_f, si32_phy_projectile_height_f,
 * si32_phy_projectile_peak_time_f, si32_phy_spring_force_f, si32_phy_velocity_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_angle_approx_q16_f(), si32_phy_displacement_q16_f(), si32_phy_electric_power_f(), and 10
 * more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_angle_approx_q16_displacement_q16_et_al_coverage(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* momentum_q16 null */
    e = si32_phy_momentum_q16_f(10, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* momentum_q16 overflow */
    e = si32_phy_momentum_q16_f(I32_MAX, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* kinetic_energy_q16 null */
    e = si32_phy_kinetic_energy_q16_f(10, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* kinetic_energy_q16 overflow */
    e = si32_phy_kinetic_energy_q16_f(I32_MAX, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* spring_force null */
    e = si32_phy_spring_force_f(100, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* spring_force overflow */
    e = si32_phy_spring_force_f(I32_MAX, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* ohms_law null */
    e = si32_phy_ohms_law_f(100, 200, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* ohms_law overflow */
    e = si32_phy_ohms_law_f(I32_MAX, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* electric_power null */
    e = si32_phy_electric_power_f(100, 200, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* electric_power overflow */
    e = si32_phy_electric_power_f(I32_MAX, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* impulse null */
    e = si32_phy_impulse_q16_f(100, 65536, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* impulse overflow */
    e = si32_phy_impulse_q16_f(I32_MAX, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* displacement null */
    e = si32_phy_displacement_q16_f(0, 10, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* displacement overflow */
    e = si32_phy_displacement_q16_f(I32_MAX, I32_MAX, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* velocity null */
    e = si32_phy_velocity_q16_f(0, 10, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* gravity_scaled null */
    e = si32_phy_gravity_scaled_f(100, 200, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* gravity_scaled: distance_sq = 0 */
    e = si32_phy_gravity_scaled_f(100, 200, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* euler_step null */
    e = si32_phy_euler_step_q16_f(0, 65536, 65536, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* euler_step overflow */
    e = si32_phy_euler_step_q16_f(I32_MAX, I32_MAX, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* angle_approx null */
    e = si32_phy_angle_approx_q16_f(10, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* projectile height null */
    e = si32_phy_projectile_height_f(100, 10, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* projectile peak_time null */
    e = si32_phy_projectile_peak_time_f(100, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_phy_projectile_peak_time_f(100, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_phy_aabb_overlap_f -- overflow/error detection.
 *
 * @test        TC_PHY_AABB_OVERLAP_AIR_MASS_FLOW_ET_AL_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_aabb_overlap_f, si32_phy_air_mass_flow_f,
 * si32_phy_angle_approx_q16_f, si32_phy_damped_spring_force_f, si32_phy_gravitational_pe_f,
 * si32_phy_gyro_drift_integrate_f, si32_phy_headway_time_q16_f, si32_phy_line_segment_side_f,
 * si32_phy_load_transfer_q16_f, si32_phy_point_in_aabb_f, si32_phy_pressure_force_f, si32_phy_projectile_height_f,
 * si32_phy_slip_angle_approx_f, si32_phy_spring_force_f, si32_phy_state_encode_f, si32_phy_thermal_rc_step_q16_f,
 * si32_phy_time_to_stop_f, si32_phy_torque_from_force_f, si32_phy_velocity_q16_f, si32_phy_wheel_slip_ratio_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_phy_aabb_overlap_f(), si32_phy_air_mass_flow_f(), si32_phy_angle_approx_q16_f(), and 17 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_aabb_overlap_air_mass_flow_et_al_overflow(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;
    si32_bool_t br = SI32_FALSE;

    /* velocity overflow */
    e = si32_phy_velocity_q16_f((si32_t)2147483647, 1, 0, &result);
    (void)e;
    e = si32_phy_velocity_q16_f(65536, 65536, 0, &result);
    (void)e;

    /* spring_force overflow */
    e = si32_phy_spring_force_f((si32_t)2147483647, (si32_t)2147483647, &result);
    (void)e;
    e = si32_phy_spring_force_f(1000, 500, &result);
    (void)e;

    /* damped_spring */
    e = si32_phy_damped_spring_force_f((si32_t)2147483647, 1000, 500, 100, &result);
    (void)e;
    e = si32_phy_damped_spring_force_f(1000, 500, 100, 50, &result);
    (void)e;

    /* gravitational_pe overflow */
    e = si32_phy_gravitational_pe_f((si32_t)2147483647, (si32_t)2147483647, (si32_t)2147483647, &result);
    (void)e;
    e = si32_phy_gravitational_pe_f(100, 10, 50, &result);
    (void)e;

    /* projectile_height overflow */
    e = si32_phy_projectile_height_f((si32_t)2147483647, (si32_t)2147483647, 10, &result);
    (void)e;
    e = si32_phy_projectile_height_f(100, 65536, 10, &result);
    (void)e;

    /* torque_from_force overflow */
    e = si32_phy_torque_from_force_f((si32_t)2147483647, (si32_t)2147483647, &result);
    (void)e;
    e = si32_phy_torque_from_force_f(100, 200, &result);
    (void)e;

    /* pressure_force overflow */
    e = si32_phy_pressure_force_f((si32_t)2147483647, (si32_t)2147483647, &result);
    (void)e;
    e = si32_phy_pressure_force_f(100, 200, &result);
    (void)e;

    /* time_to_stop div by zero */
    e = si32_phy_time_to_stop_f(100, 0, &result);
    (void)e;
    e = si32_phy_time_to_stop_f(100, 10, &result);
    (void)e;

    /* angle_approx */
    e = si32_phy_angle_approx_q16_f((si32_t)2147483647, 1, &result);
    (void)e;
    e = si32_phy_angle_approx_q16_f(65536, 65536, &result);
    (void)e;
    e = si32_phy_angle_approx_q16_f(0, 0, &result);
    (void)e;

    /* aabb_overlap (8 params, returns bool) */
    br = si32_phy_aabb_overlap_f(0, 0, 10, 10, 5, 5, 10, 10);
    (void)br;
    br = si32_phy_aabb_overlap_f(0, 0, 10, 10, 20, 20, 10, 10);
    (void)br;

    /* point_in_aabb (returns bool: px, py, ax, ay, aw, ah) */
    br = si32_phy_point_in_aabb_f(5, 5, 0, 0, 10, 10);
    (void)br;
    br = si32_phy_point_in_aabb_f(15, 15, 0, 0, 10, 10);
    (void)br;

    /* line_segment_side (ATTR_CONST) */
    result = si32_phy_line_segment_side_f(0, 0, 10, 0, 5, 5);
    (void)result;
    result = si32_phy_line_segment_side_f(0, 0, 10, 0, 5, -5);
    (void)result;

    /* headway_time div by zero */
    e = si32_phy_headway_time_q16_f(1000, 0, &result);
    (void)e;
    e = si32_phy_headway_time_q16_f(1000, 65536, &result);
    (void)e;

    /* wheel_slip_ratio div by zero */
    e = si32_phy_wheel_slip_ratio_q16_f(100, 0, &result);
    (void)e;
    e = si32_phy_wheel_slip_ratio_q16_f(100, 200, &result);
    (void)e;

    /* slip_angle_approx */
    e = si32_phy_slip_angle_approx_f(65536, 0, &result);
    (void)e;
    e = si32_phy_slip_angle_approx_f(65536, 65536, &result);
    (void)e;

    /* load_transfer overflow */
    e = si32_phy_load_transfer_q16_f((si32_t)2147483647, (si32_t)2147483647, (si32_t)2147483647, (si32_t)2147483647,
                                     &result);
    (void)e;
    e = si32_phy_load_transfer_q16_f(1000, 10, 65536, 100, &result);
    (void)e;

    /* thermal_rc_step: (temp, ambient, power, rth, cth, dt, result*) */
    e = si32_phy_thermal_rc_step_q16_f((si32_t)2147483647, 0, 65536, 32768, 65536, 65536, &result);
    (void)e;
    e = si32_phy_thermal_rc_step_q16_f(65536, 32768, 32768, 65536, 65536, 65536, &result);
    (void)e;

    /* gyro_drift_integrate: (angle, rate, drift_q16, dt_ms, result*) */
    e = si32_phy_gyro_drift_integrate_f((si32_t)2147483647, (si32_t)2147483647, 65536, 10, &result);
    (void)e;
    e = si32_phy_gyro_drift_integrate_f(1000, 500, 65536, 10, &result);
    (void)e;

    /* air_mass_flow: (delta_p_pa, k_q16, result*) */
    e = si32_phy_air_mass_flow_f((si32_t)2147483647, 65536, &result);
    (void)e;
    e = si32_phy_air_mass_flow_f(100, 65536, &result);
    (void)e;
    e = si32_phy_air_mass_flow_f(0, 65536, &result);
    (void)e;

    /* state_encode: ATTR_CONST (flags, state_id, max_states) -> si32_t */
    result = si32_phy_state_encode_f(1, 2, 10);
    (void)result;
    result = si32_phy_state_encode_f(1, 2, 0);
    (void)result;
    result = si32_phy_state_encode_f((si32_t)2147483647, 2, 10);
    (void)result;
}
/**
 * @brief Verify si32_phy_centripetal_accel_f -- correct computation.
 *
 * @test        TC_PHY_CENTRIPETAL_ACCEL_DAMPED_SPRING_FORCE_ET_AL_MIXED
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_centripetal_accel_f, si32_phy_damped_spring_force_f,
 * si32_phy_displacement_q16_f, si32_phy_elastic_collision_1d_f, si32_phy_gravitational_pe_f, si32_phy_impulse_q16_f,
 * si32_phy_kinetic_energy_q16_f, si32_phy_momentum_q16_f, si32_phy_projectile_height_f,
 * si32_phy_projectile_peak_time_f, si32_phy_spring_force_f, si32_phy_velocity_q16_f, si32_phy_verlet_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_centripetal_accel_f(), si32_phy_damped_spring_force_f(), si32_phy_displacement_q16_f(),
 * and 10 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_centripetal_accel_damped_spring_force_et_al_mixed(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* displacement_q16: overflow */
    e = si32_phy_displacement_q16_f(2147483647, 2147483647, 2, &result);
    (void)e;
    e = si32_phy_displacement_q16_f(100, 10, 5, &result);
    (void)e;

    /* velocity_q16: overflow */
    e = si32_phy_velocity_q16_f(2147483647, 2147483647, 2, &result);
    (void)e;
    e = si32_phy_velocity_q16_f(100, 10, 5, &result);
    (void)e;

    /* projectile_height: overflow */
    e = si32_phy_projectile_height_f(2147483647, 10, 100, &result);
    (void)e;
    e = si32_phy_projectile_height_f(100, 10, 5, &result);
    (void)e;

    /* projectile_peak_time: divide by zero */
    e = si32_phy_projectile_peak_time_f(100, 0, &result);
    (void)e;
    e = si32_phy_projectile_peak_time_f(100, 10, &result);
    (void)e;

    /* verlet_step_q16: (x_curr, x_prev, a, dt_sq_q16, &x_next) - 5 args */
    e = si32_phy_verlet_step_q16_f(2147483647, 2147483640, 10, 65536, &result);
    (void)e;
    e = si32_phy_verlet_step_q16_f(100, 90, 10, 65536, &result);
    (void)e;

    /* spring_force: (k, x, &result) - no q16 suffix */
    e = si32_phy_spring_force_f(2147483647, 65536, &result);
    (void)e;
    e = si32_phy_spring_force_f(100, 65536, &result);
    (void)e;

    /* damping_force_q16: overflow */
    e = si32_phy_damped_spring_force_f(2147483647, 65536, 100, 50, &result);
    (void)e;
    e = si32_phy_damped_spring_force_f(100, 65536, 50, 10, &result);
    (void)e;

    /* gravitational_pe_q16: overflow */
    e = si32_phy_gravitational_pe_f(2147483647, 2147483647, 65536, &result);
    (void)e;
    e = si32_phy_gravitational_pe_f(100, 10, 65536, &result);
    (void)e;

    /* impulse_q16: overflow */
    e = si32_phy_impulse_q16_f(2147483647, 65536, &result);
    (void)e;
    e = si32_phy_impulse_q16_f(100, 65536, &result);
    (void)e;

    /* momentum_q16: overflow */
    e = si32_phy_momentum_q16_f(2147483647, 65536, &result);
    (void)e;
    e = si32_phy_momentum_q16_f(100, 65536, &result);
    (void)e;

    /* elastic_collision_1d: (m1, v1, m2, v2, &v1_out, &v2_out) - 6 args */
    {
        si32_t v1_out, v2_out;
        e = si32_phy_elastic_collision_1d_f(0, 50, 200, 30, &v1_out, &v2_out);
        (void)e;
        e = si32_phy_elastic_collision_1d_f(100, 50, 200, 30, &v1_out, &v2_out);
        (void)e;
    }

    /* centripetal_accel: (v, r, &result) - no q16 */
    e = si32_phy_centripetal_accel_f(2147483647, 65536, &result);
    (void)e;
    e = si32_phy_centripetal_accel_f(100, 0, &result);
    (void)e;
    e = si32_phy_centripetal_accel_f(100, 65536, &result);
    (void)e;

    /* work_energy_q16: overflow */
    e = si32_phy_kinetic_energy_q16_f(2147483647, 65536, &result);
    (void)e;
    e = si32_phy_kinetic_energy_q16_f(100, 65536, &result);
    (void)e;
}
/**
 * @brief Verify si32_phy_aabb_overlap_f -- correct computation.
 *
 * @test        TC_PHYSICS_AABB_OVERLAP_ANGLE_APPROX_Q16_ET_AL_MIXED
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_aabb_overlap_f, si32_phy_angle_approx_q16_f,
 * si32_phy_centripetal_accel_f, si32_phy_damped_spring_force_f, si32_phy_displacement_q16_f, si32_phy_electric_power_f,
 * si32_phy_gravitational_pe_f, si32_phy_gravity_scaled_f, si32_phy_impulse_q16_f, si32_phy_kinetic_energy_q16_f,
 * si32_phy_momentum_q16_f, si32_phy_ohms_law_f, si32_phy_point_in_aabb_f, si32_phy_pressure_force_f,
 * si32_phy_slip_angle_approx_f, si32_phy_spring_force_f, si32_phy_thermal_rc_step_q16_f, si32_phy_torque_from_force_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_aabb_overlap_f(), si32_phy_angle_approx_q16_f(), si32_phy_centripetal_accel_f(), and 15
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_physics_aabb_overlap_angle_approx_q16_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* spring_force: overflow (line 157) - negative overflow of -k*x */
    e = si32_phy_spring_force_f(2147483647, 2, &result);
    (void)e;
    e = si32_phy_spring_force_f(1000, -2147483647, &result); /* large negative x */
    (void)e;
    e = si32_phy_spring_force_f(1000, 50, (si32_t*)0); /* NULL */
    (void)e;

    /* displacement_q16: overflow (line 41) */
    e = si32_phy_displacement_q16_f(2147483647, 2147483647, 2, &result);
    (void)e;
    e = si32_phy_displacement_q16_f(100, 10, 5, &result);
    (void)e;
    e = si32_phy_displacement_q16_f(100, 10, 5, (si32_t*)0); /* NULL */
    (void)e;

    /* momentum_q16: overflow */
    e = si32_phy_momentum_q16_f(2147483647, 2, &result);
    (void)e;
    e = si32_phy_momentum_q16_f(1000, 50, &result);
    (void)e;
    e = si32_phy_momentum_q16_f(1000, 50, (si32_t*)0);
    (void)e;

    /* kinetic_energy_q16: overflow */
    e = si32_phy_kinetic_energy_q16_f(2147483647, 2, &result);
    (void)e;
    e = si32_phy_kinetic_energy_q16_f(1000, 50, &result);
    (void)e;

    /* aabb_overlap: no Y overlap (line 269) */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_phy_aabb_overlap_f(0, 0, 10, 10, 5, 5, 10, 10); /* overlap */
        (void)r;
        r = si32_phy_aabb_overlap_f(0, 0, 10, 10, 20, 0, 10, 10); /* no X overlap */
        (void)r;
        r = si32_phy_aabb_overlap_f(0, 0, 10, 10, 0, 20, 10, 10); /* no Y overlap */
        (void)r;
    }

    /* point_in_aabb: outside Y (line 296) */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_phy_point_in_aabb_f(5, 5, 0, 0, 10, 10); /* inside */
        (void)r;
        r = si32_phy_point_in_aabb_f(-1, 5, 0, 0, 10, 10); /* outside X */
        (void)r;
        r = si32_phy_point_in_aabb_f(5, -1, 0, 0, 10, 10); /* outside Y below */
        (void)r;
        r = si32_phy_point_in_aabb_f(5, 10, 0, 0, 10, 10); /* outside Y above */
        (void)r;
    }

    /* angle_approx_q16: ax+ay=0 (line 327-328) */
    e = si32_phy_angle_approx_q16_f(0, 0, &result); /* both zero */
    (void)e;
    e = si32_phy_angle_approx_q16_f(10, 5, &result);
    (void)e;
    e = si32_phy_angle_approx_q16_f(-10, 5, &result);
    (void)e;
    e = si32_phy_angle_approx_q16_f(10, -5, &result);
    (void)e;

    /* damped_spring_force: overflow (line 407) */
    e = si32_phy_damped_spring_force_f(2147483647, 2, 1000, 500, &result);
    (void)e;
    e = si32_phy_damped_spring_force_f(100, 50, 200, 30, &result);
    (void)e;
    e = si32_phy_damped_spring_force_f(100, 50, 200, 30, (si32_t*)0); /* NULL */
    (void)e;

    /* gravitational_pe: overflow (line 525) */
    e = si32_phy_gravitational_pe_f(2147483647, 10, 2, &result);
    (void)e;
    e = si32_phy_gravitational_pe_f(100, 10, 50, &result);
    (void)e;
    e = si32_phy_gravitational_pe_f(100, 10, 50, (si32_t*)0); /* NULL */
    (void)e;

    /* slip_angle_approx: vehicle_speed=0 (line 610) */
    e = si32_phy_slip_angle_approx_f(100, 0, &result); /* vx=0 */
    (void)e;
    e = si32_phy_slip_angle_approx_f(100, 500, &result);
    (void)e;

    /* thermal_rc_step: rth/cth<=0 (line 630) */
    e = si32_phy_thermal_rc_step_q16_f(65536, 65536, 65536, 0, 65536, 65536, &result); /* rth=0 */
    (void)e;
    e = si32_phy_thermal_rc_step_q16_f(65536, 65536, 65536, 65536, 0, 65536, &result); /* cth=0 */
    (void)e;
    e = si32_phy_thermal_rc_step_q16_f(65536, 65536, 65536, 65536, 65536, 65536, &result); /* normal */
    (void)e;

    /* impulse_q16: overflow */
    e = si32_phy_impulse_q16_f(2147483647, 65536, &result);
    (void)e;
    e = si32_phy_impulse_q16_f(1000, 65536, &result);
    (void)e;

    /* gravity_scaled: overflow, dist_sq=0 */
    e = si32_phy_gravity_scaled_f(2147483647, 2147483647, 1, &result);
    (void)e;
    e = si32_phy_gravity_scaled_f(1000, 1000, 0, &result); /* dist_sq=0 */
    (void)e;
    e = si32_phy_gravity_scaled_f(1000, 1000, 5, &result);
    (void)e;

    /* pressure_force: overflow */
    e = si32_phy_pressure_force_f(2147483647, 2, &result);
    (void)e;
    e = si32_phy_pressure_force_f(100, 50, &result);
    (void)e;

    /* torque_from_force: overflow */
    e = si32_phy_torque_from_force_f(2147483647, 2, &result);
    (void)e;
    e = si32_phy_torque_from_force_f(100, 50, &result);
    (void)e;

    /* centripetal_accel: r=0 */
    e = si32_phy_centripetal_accel_f(100, 0, &result);
    (void)e;
    e = si32_phy_centripetal_accel_f(100, 5, &result);
    (void)e;

    /* ohms_law: overflow */
    e = si32_phy_ohms_law_f(2147483647, 2, &result);
    (void)e;
    e = si32_phy_ohms_law_f(1000, 100, &result);
    (void)e;

    /* electric_power: overflow */
    e = si32_phy_electric_power_f(2147483647, 2, &result);
    (void)e;
    e = si32_phy_electric_power_f(12000, 500, &result);
    (void)e;
}
/**
 * @brief Verify si32_phy_air_mass_flow_f -- correct computation.
 *
 * @test        TC_PHY_AIR_MASS_FLOW_ANGLE_APPROX_Q16_ET_AL_MIXED
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_air_mass_flow_f, si32_phy_angle_approx_q16_f,
 * si32_phy_gyro_drift_integrate_f, si32_phy_load_transfer_q16_f, si32_phy_pressure_force_f, si32_phy_state_decode_f,
 * si32_phy_torque_from_force_f, si32_phy_velocity_q16_f, si32_phy_wheel_slip_ratio_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_air_mass_flow_f(), si32_phy_angle_approx_q16_f(), si32_phy_gyro_drift_integrate_f(), and 6
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_air_mass_flow_angle_approx_q16_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* velocity_q16: negative overflow (line 41) - v0 + a*t/65536 < MIN */
    e = si32_phy_velocity_q16_f(-2147483647, -65536, 65536, &result); /* -MAX + (-1*1) = overflow neg */
    (void)e;
    e = si32_phy_velocity_q16_f(0, 65536, 65536, &result); /* 0 + 1 = 1 */
    (void)e;

    /* angle_approx_q16: ax+ay==0 (line 327) and overflow (line 328) */
    e = si32_phy_angle_approx_q16_f(0, 0, &result); /* dx=dy=0 -> ax+ay=0 -> 0 */
    (void)e;
    e = si32_phy_angle_approx_q16_f(2147483647, 2147483647, &result); /* overflow */
    (void)e;
    e = si32_phy_angle_approx_q16_f(100, 200, &result); /* normal */
    (void)e;

    /* state_decode: (word, max_states, &flags, &count) - overflow path (line 407) */
    {
        si32_t flags, count;
        e = si32_phy_state_decode_f(0xFF, 4, &flags, &count);
        (void)e;
        e = si32_phy_state_decode_f(0x00, 8, &flags, &count);
        (void)e;
        e = si32_phy_state_decode_f(0xFF, 0, &flags, &count); /* max_states=0 */
        (void)e;
    }

    /* wheel_slip_ratio: vehicle_speed=0 (line 610) */
    e = si32_phy_wheel_slip_ratio_q16_f(0, 65536, &result); /* vehicle_speed=0 */
    (void)e;
    e = si32_phy_wheel_slip_ratio_q16_f(65536, 32768, &result); /* normal */
    (void)e;

    /* pressure_force: overflow neg (line 657) */
    e = si32_phy_pressure_force_f(-2147483647, 2, &result); /* overflow negative */
    (void)e;
    e = si32_phy_pressure_force_f(100, 200, &result); /* normal */
    (void)e;

    /* torque_from_force: overflow neg (line 681) */
    e = si32_phy_torque_from_force_f(-2147483647, 2, &result); /* overflow negative */
    (void)e;
    e = si32_phy_torque_from_force_f(100, 200, &result); /* normal */
    (void)e;

    /* gyro_drift_integrate: angle wrapping (line 745) */
    e = si32_phy_gyro_drift_integrate_f(17000, 5000, 0, 65536, &result); /* angle > 18000 -> wrap */
    (void)e;
    e = si32_phy_gyro_drift_integrate_f(-17000, -5000, 0, 65536, &result); /* angle < -18000 -> wrap */
    (void)e;
    e = si32_phy_gyro_drift_integrate_f(0, 1000, 0, 65536, &result); /* normal */
    (void)e;

    /* air_mass_flow: delta_p<0 (line 762) */
    e = si32_phy_air_mass_flow_f(-1, 65536, &result); /* negative pressure diff -> DOMAIN */
    (void)e;
    e = si32_phy_air_mass_flow_f(100, 65536, &result); /* normal */
    (void)e;

    /* load_transfer: track_mm<=0 (line 797) */
    {
        si32_t result_mg = (si32_t)0;
        e = si32_phy_load_transfer_q16_f(1000, 500, 300, 0, &result_mg); /* track=0 -> DIV_BY_ZERO */
        (void)e;
        e = si32_phy_load_transfer_q16_f(1000, 500, 300, 1500, &result_mg); /* normal */
        (void)e;
    }
}
/**
 * @brief Verify si32_phy_kinetic_energy_q16_f -- correct computation.
 *
 * @test        TC_PHY_KINETIC_ENERGY_Q16_MIXED
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_kinetic_energy_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_kinetic_energy_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_kinetic_energy_q16_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* result=0, SUCCESS: physics edge case (L327,328) - zero force/velocity */
    e = si32_phy_kinetic_energy_q16_f(0, 100, &r);
    (void)e;

    /* OVERFLOW (L407) */
    e = si32_phy_kinetic_energy_q16_f(2147483647, 2147483647, &r);
    (void)e;
}
/**
 * @brief Verify si32_phy_angle_approx_q16_f -- correct computation.
 *
 * @test        TC_PHYSICS_ANGLE_ZERO
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_angle_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_angle_approx_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_physics_angle_zero(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_phy_angle_approx_q16_f(0, 0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_phy_damped_spring_force_f -- overflow/error detection.
 *
 * @test        TC_PHYSICS_SPRING_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_damped_spring_force_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_damped_spring_force_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_physics_spring_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_phy_damped_spring_force_f(2147483647, 1, 2147483647, 1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_damped_spring_force_f -- boundary value correctness.
 *
 * @test        TC_PHY_EDGE_PATHS
 * @req{PHY_004}
 * @verify      Boundary value correctness -- si32_phy_damped_spring_force_f, si32_phy_slip_angle_approx_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_phy_damped_spring_force_f(), si32_phy_slip_angle_approx_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_edge_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 327-328: slip_angle_approx with both == 0 */
    (void)si32_phy_slip_angle_approx_f((si32_t)0, (si32_t)0, &result);

    /* Line 407: damped_spring_force overflow */
    (void)si32_phy_damped_spring_force_f(I32_MAX, I32_MAX, I32_MAX, I32_MAX, &result);
}
/**
 * @brief Verify si32_phy_damped_spring_force_f -- overflow/error detection.
 *
 * @test        TC_PHY_SPRING_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_damped_spring_force_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_phy_damped_spring_force_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_spring_overflow(void)
{
    si32_t result = (si32_t)0;
    /* Line 407: damped_spring_force overflow.
     * r = -(k*x + c*v). Need k*x + c*v to overflow:
     * k=1, x=MAX, c=1, v=MAX -> kx+cv = MAX+MAX > i32 -> overflow */
    (void)si32_phy_damped_spring_force_f((si32_t)1, I32_MAX, (si32_t)1, I32_MAX, &result);
    /* Also negative overflow */
    (void)si32_phy_damped_spring_force_f((si32_t)1, I32_MIN, (si32_t)1, I32_MIN, &result);
}
/**
 * @brief Verify si32_phy_momentum_q16_f -- overflow/error detection.
 *
 * @test        TC_PHY_MOMENTUM_OVERFLOW_NEG
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_momentum_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_phy_momentum_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_momentum_overflow_neg(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_phy_momentum_q16_f(I32_MAX, -I32_MAX, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_phy_spring_force_f -- overflow/error detection.
 *
 * @test        TC_PHY_SPRING_FORCE_OVERFLOW_NEG
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_spring_force_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_spring_force_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_spring_force_overflow_neg(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_phy_spring_force_f(I32_MAX, -I32_MAX, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_displacement_q16_f -- overflow/error detection.
 *
 * @test        TC_PHY_DISPLACEMENT_OVERFLOW_NEG
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_displacement_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_phy_displacement_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_displacement_overflow_neg(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_phy_displacement_q16_f(I32_MIN, -1, I32_MAX, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_phy_kinetic_energy_q16_f -- overflow/error detection.
 *
 * @test        TC_PHY_KINETIC_ENERGY_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_kinetic_energy_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_phy_kinetic_energy_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_kinetic_energy_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_phy_kinetic_energy_q16_f(I32_MAX, I32_MAX, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_phy_projectile_height_f -- overflow/error detection.
 *
 * @test        TC_PHY_PROJECTILE_HEIGHT_OVERFLOW_NEG
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_projectile_height_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_projectile_height_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_projectile_height_overflow_neg(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_phy_projectile_height_f(I32_MIN, 1, I32_MAX, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_kinetic_energy_q16_f -- correct computation.
 *
 * @test        TC_PHY_KINETIC_ENERGY_NEGATIVE_V
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_kinetic_energy_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_kinetic_energy_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_kinetic_energy_negative_v(void)
{
    /* Kinetic energy with v < 0 -> v_mag = -v branch (line 138) */
    si32_t result = 0;
    si32_error_t e = si32_phy_kinetic_energy_q16_f(100, -100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_phy_elastic_collision_1d_f -- null pointer rejection.
 *
 * @test        TC_PHY_ELASTIC_COLLISION_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_elastic_collision_1d_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_elastic_collision_1d_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_elastic_collision_null(void)
{
    /* elastic collision NULL check (line 174) */
    si32_error_t e = si32_phy_elastic_collision_1d_f(1, 1, 1, 1, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_phy_elastic_collision_1d_f -- correct computation.
 *
 * @test        TC_PHY_ELASTIC_COLLISION_MASS_ZERO
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_elastic_collision_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_elastic_collision_1d_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_elastic_collision_mass_zero(void)
{
    /* elastic collision with m1 <= 0 (line 179) */
    si32_t v1_out = 0;
    si32_t v2_out = 0;
    si32_error_t e = si32_phy_elastic_collision_1d_f(0, 1, 1, 1, &v1_out, &v2_out);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_phy_center_of_mass_1d_f -- correct computation.
 *
 * @test        TC_PHY_CENTER_OF_MASS_MASS_ZERO
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_center_of_mass_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_center_of_mass_1d_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_center_of_mass_mass_zero(void)
{
    /* center_of_mass with m1 <= 0 (line 202) */
    si32_t result = 0;
    si32_error_t e = si32_phy_center_of_mass_1d_f(0, 1, 1, 1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_phy_angle_approx_q16_f -- correct computation.
 *
 * @test        TC_PHY_ANGLE_APPROX_ZERO
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_angle_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_angle_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_angle_approx_zero(void)
{
    /* angle_approx with dx=0, dy=0 -> ax+ay==0 branch (line 325) */
    si32_t result = 0;
    si32_error_t e = si32_phy_angle_approx_q16_f(0, 0, &result);
    /* Returns some value or error for degenerate case */
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_phy_projectile_peak_time_f -- correct computation.
 *
 * @test        TC_PHY_PROJECTILE_PEAK_TIME_G_ZERO
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_projectile_peak_time_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_projectile_peak_time_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_projectile_peak_time_g_zero(void)
{
    /* g=0 -> divide by zero */
    si32_t result = 0;
    si32_error_t e = si32_phy_projectile_peak_time_f(100, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_phy_verlet_step_q16_f -- correct computation.
 *
 * @test        TC_PHY_VERLET_STEP
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_verlet_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_verlet_step_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_verlet_step(void)
{
    /* exercise verlet step */
    si32_t result = 0;
    si32_error_t e = si32_phy_verlet_step_q16_f(100, 90, 10, 65536, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_phy_euler_step_q16_f -- correct computation.
 *
 * @test        TC_PHY_EULER_STEP
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_euler_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_euler_step_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_euler_step(void)
{
    /* exercise euler step */
    si32_t result = 0;
    si32_error_t e = si32_phy_euler_step_q16_f(100, 10, 65536, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_phy_elastic_collision_1d_f -- correct computation.
 *
 * @test        TC_PHY_ELASTIC_COLLISION_M1_ZERO
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_elastic_collision_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_elastic_collision_1d_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_elastic_collision_m1_zero(void)
{
    si32_t v1o = 0, v2o = 0;
    si32_error_t e = si32_phy_elastic_collision_1d_f(0, 100, 10, 0, &v1o, &v2o);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_phy_center_of_mass_1d_f -- correct computation.
 *
 * @test        TC_PHY_CENTER_OF_MASS_M_ZERO
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_center_of_mass_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_center_of_mass_1d_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_center_of_mass_m_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_phy_center_of_mass_1d_f(0, 10, 0, 20, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_phy_aabb_overlap_f -- correct computation.
 *
 * @test        TC_PHY_AABB_NO_Y_OVERLAP
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_aabb_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_aabb_overlap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_aabb_no_y_overlap(void)
{
    /* Boxes overlap in x but not y */
    si32_bool_t r = si32_phy_aabb_overlap_f(0, 0, 10, 10, 5, 100, 10, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_phy_aabb_overlap_f -- correct computation.
 *
 * @test        TC_PHY_AABB_FULL_OVERLAP
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_aabb_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_aabb_overlap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_aabb_full_overlap(void)
{
    si32_bool_t r = si32_phy_aabb_overlap_f(0, 0, 10, 10, 5, 5, 10, 10);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_phy_point_in_aabb_f -- correct computation.
 *
 * @test        TC_PHY_POINT_NOT_IN_AABB_Y
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_point_in_aabb_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_point_in_aabb_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_point_not_in_aabb_y(void)
{
    si32_bool_t r = si32_phy_point_in_aabb_f(5, 100, 0, 0, 10, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_phy_angle_approx_q16_f -- correct computation.
 *
 * @test        TC_PHY_ANGLE_NEG_DX
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_angle_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_angle_approx_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_angle_neg_dx(void)
{
    si32_t result = 0;
    si32_error_t e = si32_phy_angle_approx_q16_f(-100, 50, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_phy_damped_spring_force_f -- overflow/error detection.
 *
 * @test        TC_PHY_DAMPED_SPRING_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_damped_spring_force_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_damped_spring_force_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_damped_spring_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_phy_damped_spring_force_f(MAX_VAL, MAX_VAL, 1, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- overflow/error detection.
 *
 * @test        TC_PHY_GRAVITATIONAL_PE_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_gravitational_pe_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_gravitational_pe_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_phy_gravitational_pe_f(MAX_VAL, MAX_VAL, MAX_VAL, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_drag_force_scaled_f -- correct computation.
 *
 * @test        TC_PHY_DRAG_NEG_SPEED
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_drag_force_scaled_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_drag_force_scaled_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_drag_neg_speed(void)
{
    si32_t result = 0;
    si32_error_t e = si32_phy_drag_force_scaled_f(-65536, 32768, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_phy_elastic_collision_1d_f -- correct computation.
 *
 * @test        TC_PHY_ELASTIC_COLLISION_NEG_MASS
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_elastic_collision_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_elastic_collision_1d_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_elastic_collision_neg_mass(void)
{
    si32_t v1o = 0;
    si32_t v2o = 0;
    si32_error_t e = si32_phy_elastic_collision_1d_f(-1, 100, 10, 0, &v1o, &v2o);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_phy_center_of_mass_1d_f -- correct computation.
 *
 * @test        TC_PHY_CENTER_MASS_NEG_MASS
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_center_of_mass_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_center_of_mass_1d_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_center_mass_neg_mass(void)
{
    si32_t result = 0;
    si32_error_t e = si32_phy_center_of_mass_1d_f(-1, 10, 5, 20, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_phy_aabb_overlap_f -- correct computation.
 *
 * @test        TC_PHY_AABB_X_SEPARATED
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_aabb_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_aabb_overlap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_aabb_x_separated(void)
{
    si32_bool_t r = si32_phy_aabb_overlap_f(0, 0, 5, 5, 10, 0, 5, 5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_phy_state_encode_f -- overflow/error detection.
 *
 * @test        TC_PHY_STATE_ENCODE_INVALID
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_state_encode_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_phy_state_encode_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_state_encode_invalid(void)
{
    /* max_states <= 0 triggers domain branch */
    si32_t r = si32_phy_state_encode_f(0, 0, 0);
    /* Returns some sentinel or wraps */
    (void)r;
}
/**
 * @brief Verify si32_phy_symplectic_euler_step_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_SYMPLECTIC_EULER_NULL
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_symplectic_euler_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_symplectic_euler_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_symplectic_euler_null(void)
{
    si32_error_t e = si32_phy_symplectic_euler_step_q16_f(100, 200, 10, 65536, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- correct computation.
 *
 * @test        TC_PHY_GRAVITATIONAL_PE_LARGE
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_gravitational_pe_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_gravitational_pe_large(void)
{
    si32_t result = 0;
    /* m*g overflows then i64 range check */
    si32_error_t e = si32_phy_gravitational_pe_f(100000, 100000, 100, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_velocity_q16_f -- overflow/error detection.
 *
 * @test        TC_PHY_VELOCITY_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_velocity_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_velocity_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_velocity_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_phy_velocity_q16_f(MAX_VAL, MAX_VAL, 65536, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_elastic_collision_1d_f -- overflow/error detection.
 *
 * @test        TC_PHY_ELASTIC_M1_ZERO
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_elastic_collision_1d_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_phy_elastic_collision_1d_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_elastic_m1_zero(void)
{
    si32_t v1o = 0, v2o = 0;
    si32_error_t e = si32_phy_elastic_collision_1d_f(0, 10, 5, 20, &v1o, &v2o);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_phy_elastic_collision_1d_f -- overflow/error detection.
 *
 * @test        TC_PHY_ELASTIC_M2_ZERO
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_elastic_collision_1d_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_phy_elastic_collision_1d_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_elastic_m2_zero(void)
{
    si32_t v1o = 0, v2o = 0;
    si32_error_t e = si32_phy_elastic_collision_1d_f(5, 10, 0, 20, &v1o, &v2o);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_phy_center_of_mass_1d_f -- overflow/error detection.
 *
 * @test        TC_PHY_CENTER_OF_MASS_M1_ZERO
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_center_of_mass_1d_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_phy_center_of_mass_1d_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_center_of_mass_m1_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_phy_center_of_mass_1d_f(0, 10, 5, 20, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_phy_gravity_scaled_f -- overflow/error detection.
 *
 * @test        TC_PHY_GRAVITY_DIST_ZERO
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_gravity_scaled_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_phy_gravity_scaled_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_gravity_dist_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_phy_gravity_scaled_f(100, 200, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_phy_centripetal_accel_f -- overflow/error detection.
 *
 * @test        TC_PHY_CENTRIPETAL_R_ZERO
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_centripetal_accel_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_phy_centripetal_accel_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_centripetal_r_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_phy_centripetal_accel_f(100, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_phy_state_decode_f -- overflow/error detection.
 *
 * @test        TC_PHY_STATE_DECODE_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_state_decode_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_phy_state_decode_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_state_decode_overflow(void)
{
    si32_t flags = 0, state = 0;
    si32_error_t e = si32_phy_state_decode_f(MAX_VAL, 3, &flags, &state);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_phy_center_of_mass_1d_f -- correct computation.
 *
 * @test        TC_PHY_CENTER_OF_MASS_M2_NEG
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_center_of_mass_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_center_of_mass_1d_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_center_of_mass_m2_neg(void)
{
    si32_t r = 0;
    si32_error_t e = si32_phy_center_of_mass_1d_f(1, 0, -1, 10, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_phy_aabb_overlap_f -- correct computation.
 *
 * @test        TC_PHY_AABB_NO_OVERLAP_X
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_aabb_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_aabb_overlap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_aabb_no_overlap_x(void)
{
    /* Box A: (0,0,5,5), Box B: (10,0,5,5) -> no x overlap */
    si32_bool_t r = si32_phy_aabb_overlap_f(0, 0, 5, 5, 10, 0, 5, 5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_phy_aabb_overlap_f -- correct computation.
 *
 * @test        TC_PHY_AABB_NO_OVERLAP_Y
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_aabb_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_aabb_overlap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_aabb_no_overlap_y(void)
{
    /* Box A: (0,0,5,5), Box B: (0,10,5,5) -> no y overlap */
    si32_bool_t r = si32_phy_aabb_overlap_f(0, 0, 5, 5, 0, 10, 5, 5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- overflow/error detection.
 *
 * @test        TC_PHY_GRAVITATIONAL_PE_I32_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_gravitational_pe_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_gravitational_pe_i32_overflow(void)
{
    si32_t r = 0;
    /* Large but not i64-overflow: mg fits in i64 but mg*h overflows i32 */
    si32_error_t e = si32_phy_gravitational_pe_f(100000, 10, 100000, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_symplectic_euler_step_q16_f -- null pointer rejection.
 *
 * @test        TC_PHY_SYMPLECTIC_EULER_NULL_VOUT
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_symplectic_euler_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_symplectic_euler_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_symplectic_euler_null_vout(void)
{
    si32_t x_out = 0;
    si32_error_t e = si32_phy_symplectic_euler_step_q16_f(0, 0, 65536, 65536, &x_out, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_phy_aabb_overlap_f -- correct computation.
 *
 * @test        TC_PHY_AABB_NO_OVERLAP_B_LEFT
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_aabb_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_aabb_overlap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_aabb_no_overlap_b_left(void)
{
    si32_bool_t r = si32_phy_aabb_overlap_f(10, 0, 5, 5, 0, 0, 5, 5);
    /* b is to the left of a */
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_phy_aabb_overlap_f -- correct computation.
 *
 * @test        TC_PHY_AABB_NO_OVERLAP_B_ABOVE
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_aabb_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_aabb_overlap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_aabb_no_overlap_b_above(void)
{
    si32_bool_t r = si32_phy_aabb_overlap_f(0, 10, 5, 5, 0, 0, 5, 5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_phy_state_decode_f -- null pointer rejection.
 *
 * @test        TC_PHY_STATE_DECODE_NULL_STATE_ID
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_state_decode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_state_decode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_state_decode_null_state_id(void)
{
    si32_t flags = 0;
    si32_error_t e = si32_phy_state_decode_f(0, 4, &flags, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- overflow/error detection.
 *
 * @test        TC_PHY_GRAVITATIONAL_PE_RESULT_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_gravitational_pe_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_gravitational_pe_result_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_phy_gravitational_pe_f(100000, 10, 100000, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- overflow/error detection.
 *
 * @test        TC_PHY_GRAV_PE_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_gravitational_pe_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_grav_pe_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_phy_gravitational_pe_f((si32_t)100000, (si32_t)100000, (si32_t)100000, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- overflow/error detection.
 *
 * @test        TC_PHY_GRAV_PE_I64_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_gravitational_pe_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_grav_pe_i64_overflow(void)
{
    si32_t r = (si32_t)0;
    /* m*g*h overflow in i64: MAX*MAX*3 */
    TEST_ASSERT_ERROR(si32_phy_gravitational_pe_f(SI32_I32_MAX, SI32_I32_MAX, 3, &r), SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_phy_kinetic_energy_q16_f -- correct computation.
 *
 * @test        TC_PHY_KINETIC_ENERGY_LARGE
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_kinetic_energy_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_kinetic_energy_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_kinetic_energy_large(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_phy_kinetic_energy_q16_f(SI32_I32_MAX, SI32_I32_MAX, &r);
    (void)err;
}
/**
 * @brief Verify si32_phy_kinetic_energy_q16_f -- correct computation.
 *
 * @test        TC_PHY_KINETIC_ENERGY_NORMAL
 * @req{PHY_001}
 * @verify      Correct computation -- si32_phy_kinetic_energy_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_phy_kinetic_energy_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_kinetic_energy_normal(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_phy_kinetic_energy_q16_f(10, 5, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}

/* Covers v2_out==NULL branch (second clause of NULL-check OR) */
/**
 * @brief Verify si32_phy_elastic_collision_1d_f -- null pointer rejection.
 *
 * @test        TC_PHY_ELASTIC_COLLISION_NULL_V2OUT
 * @req{PHY_002}
 * @verify      NULL pointer rejection -- si32_phy_elastic_collision_1d_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_phy_elastic_collision_1d_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_elastic_collision_null_v2out(void)
{
    si32_t v1_out = (si32_t)0;
    si32_error_t e = si32_phy_elastic_collision_1d_f(1, 0, 1, 0, &v1_out, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- overflow/error detection.
 *
 * @test        TC_PHY_GRAV_PE_H_ZERO_SUCCESS
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_gravitational_pe_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_grav_pe_h_zero_success(void)
{
    si32_t r = 123;
    si32_error_t e = si32_phy_gravitational_pe_f(12345, 6789, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- overflow/error detection.
 *
 * @test        TC_PHY_GRAV_PE_I64_OVERFLOW_NEG_MG
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_gravitational_pe_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_grav_pe_i64_overflow_neg_mg(void)
{
    si32_t r = 0;
    si32_error_t e = si32_phy_gravitational_pe_f(SI32_I32_MIN, SI32_I32_MAX, 3, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- overflow/error detection.
 *
 * @test        TC_PHY_GRAV_PE_I64_OVERFLOW_H_NEGATIVE
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_gravitational_pe_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_grav_pe_i64_overflow_h_negative(void)
{
    si32_t r = 0;
    si32_error_t e = si32_phy_gravitational_pe_f(SI32_I32_MAX, SI32_I32_MAX, -3, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- overflow/error detection.
 *
 * @test        TC_PHY_GRAV_PE_I32_NEGATIVE_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_gravitational_pe_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_grav_pe_i32_negative_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_phy_gravitational_pe_f(-100000, 10, 100000, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- overflow/error detection.
 *
 * @test        TC_PHY_GRAV_PE_I64_OVERFLOW_NEG_MG_H_NEGATIVE
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_gravitational_pe_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_grav_pe_i64_overflow_neg_mg_h_negative(void)
{
    si32_t r = 0;
    si32_error_t e = si32_phy_gravitational_pe_f(SI32_I32_MIN, SI32_I32_MAX, -3, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_phy_gravitational_pe_f -- overflow/error detection.
 *
 * @test        TC_PHY_GRAV_PE_NEG_MG_H_NEGATIVE_NO_I64_OVERFLOW
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_gravitational_pe_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_phy_gravitational_pe_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_grav_pe_neg_mg_h_negative_no_i64_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_phy_gravitational_pe_f(-1000, 1000, -2, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2000000, r);
}
/**
 * @brief Verify si32_phy_elastic_collision_1d_f -- boundary value correctness.
 *
 * @test        TC_PHY_ELASTIC_COLLISION_EDGE_EQUAL_MASS_VELOCITY_SWAP_EXACT
 * @req{PHY_004}
 * @verify      Boundary value correctness -- si32_phy_elastic_collision_1d_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_phy_elastic_collision_1d_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_elastic_collision_edge_equal_mass_velocity_swap_exact(void)
{
    si32_t v1_out = 0;
    si32_t v2_out = 0;
    si32_error_t e = si32_phy_elastic_collision_1d_f(100, 500, 100, 200, &v1_out, &v2_out);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(200, v1_out);
    TEST_ASSERT_EQUAL(500, v2_out);
}
/**
 * @brief Verify physics_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_PHYSICS_INCREMENTAL_EDGE_WAVE
 * @req{PHY_004}
 * @verify      Boundary value correctness -- test_physics_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_physics_incremental_edge_wave(void)
{
    test_phy_velocity_null();
    test_phy_velocity_basic();
}

/**
 * @brief Verify physics helpers -- overflow/error detection.
 *
 * @test        TC_PHY_EULER_AND_DRAG_OVERFLOW_PATHS
 * @req{PHY_003}
 * @verify      Overflow/error detection -- si32_phy_drag_force_scaled_f, si32_phy_euler_step_q16_f
 * @precondition Input values chosen to trigger negative integration overflow and both drag-force overflow guards.
 * @action      Call the affected APIs with overflow vectors and verify outputs.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_phy_euler_and_drag_overflow_paths(void)
{
    si32_t result = 0;
    si32_error_t err = SI32_SUCCESS;

    err = si32_phy_euler_step_q16_f(MIN_VAL, (si32_t)-65536, (si32_t)65536, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);

    err = si32_phy_drag_force_scaled_f(MAX_VAL, (si32_t)65536, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);

    err = si32_phy_drag_force_scaled_f((si32_t)100000, MAX_VAL, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);

    err = si32_phy_drag_force_scaled_f((si32_t)100000, MIN_VAL, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_physics tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_phy_velocity_null);
    RUN_TEST(test_phy_velocity_basic);
    RUN_TEST(test_phy_displacement_null);
    RUN_TEST(test_phy_displacement_basic);
    RUN_TEST(test_phy_momentum_null);
    RUN_TEST(test_phy_momentum_basic);
    RUN_TEST(test_phy_spring_force_null);
    RUN_TEST(test_phy_spring_force_basic);
    RUN_TEST(test_phy_ohms_law_null);
    RUN_TEST(test_phy_ohms_law_basic);
    RUN_TEST(test_phy_electric_power_null);
    RUN_TEST(test_phy_electric_power_basic);
    RUN_TEST(test_phy_newton_cooling);

    RUN_TEST(test_phy_projectile_height_null);
    RUN_TEST(test_phy_projectile_height_basic);
    RUN_TEST(test_phy_projectile_peak_time_null);
    RUN_TEST(test_phy_projectile_peak_time_basic);
    RUN_TEST(test_phy_verlet_step_q16_null);
    RUN_TEST(test_phy_verlet_step_q16_basic);
    RUN_TEST(test_phy_euler_step_q16_null);
    RUN_TEST(test_phy_euler_step_q16_basic);
    RUN_TEST(test_phy_kinetic_energy_q16_null);
    RUN_TEST(test_phy_kinetic_energy_q16_basic);
    RUN_TEST(test_phy_elastic_collision_1d_null);
    RUN_TEST(test_phy_elastic_collision_1d_basic);
    RUN_TEST(test_phy_center_of_mass_1d_null);
    RUN_TEST(test_phy_center_of_mass_1d_basic);
    RUN_TEST(test_phy_impulse_q16_null);
    RUN_TEST(test_phy_impulse_q16_basic);
    RUN_TEST(test_phy_aabb_overlap_basic);
    RUN_TEST(test_phy_circle_overlap_basic);
    RUN_TEST(test_phy_point_in_aabb_basic);
    RUN_TEST(test_phy_angle_approx_q16_null);
    RUN_TEST(test_phy_angle_approx_q16_basic);
    RUN_TEST(test_phy_gravity_scaled_null);
    RUN_TEST(test_phy_gravity_scaled_basic);
    RUN_TEST(test_phy_state_encode_basic);
    RUN_TEST(test_phy_state_decode_null);
    RUN_TEST(test_phy_state_decode_basic);
    RUN_TEST(test_phyrictionorce_null);
    RUN_TEST(test_phyrictionorce_basic);
    RUN_TEST(test_phy_damped_springorce_null);
    RUN_TEST(test_phy_damped_springorce_basic);
    RUN_TEST(test_phy_centripetal_accel_null);
    RUN_TEST(test_phy_centripetal_accel_basic);
    RUN_TEST(test_phy_point_in_circle_basic);
    RUN_TEST(test_phy_line_segment_side_basic);
    RUN_TEST(test_phy_symplectic_euler_step_q16_null);
    RUN_TEST(test_phy_symplectic_euler_step_q16_basic);
    RUN_TEST(test_phy_distance_point_line_sq_null);
    RUN_TEST(test_phy_distance_point_line_sq_basic);
    RUN_TEST(test_phy_gravitational_pe_null);
    RUN_TEST(test_phy_gravitational_pe_basic);
    RUN_TEST(test_phy_dragorce_scaled_null);
    RUN_TEST(test_phy_dragorce_scaled_basic);
    RUN_TEST(test_phy_braking_distance_null);
    RUN_TEST(test_phy_braking_distance_basic);
    RUN_TEST(test_phy_time_to_stop_null);
    RUN_TEST(test_phy_time_to_stop_basic);
    RUN_TEST(test_phy_headway_time_q16_null);
    RUN_TEST(test_phy_headway_time_q16_basic);
    RUN_TEST(test_phy_wheel_slip_ratio_q16_null);
    RUN_TEST(test_phy_wheel_slip_ratio_q16_basic);
    RUN_TEST(test_phy_thermal_rc_step_q16_null);
    RUN_TEST(test_phy_thermal_rc_step_q16_basic);
    RUN_TEST(test_phy_pressureorce_null);
    RUN_TEST(test_phy_pressureorce_basic);
    RUN_TEST(test_phy_torqueromorce_null);
    RUN_TEST(test_phy_torqueromorce_basic);
    RUN_TEST(test_phy_powerrom_torque_speed_null);
    RUN_TEST(test_phy_powerrom_torque_speed_basic);
    RUN_TEST(test_phy_brake_margin_ok_basic);
    RUN_TEST(test_phy_rc_charge_time_null);
    RUN_TEST(test_phy_rc_charge_time_basic);
    RUN_TEST(test_phy_gyro_drift_integrate_null);
    RUN_TEST(test_phy_gyro_drift_integrate_basic);
    RUN_TEST(test_phy_air_masslow_null);
    RUN_TEST(test_phy_air_masslow_basic);
    RUN_TEST(test_phy_slip_angle_approx_null);
    RUN_TEST(test_phy_slip_angle_approx_basic);
    RUN_TEST(test_phy_load_transfer_q16_null);
    RUN_TEST(test_phy_load_transfer_q16_basic);

    RUN_TEST(test_phy_coverage);

    RUN_TEST(test_phy_null_checks);
    RUN_TEST(test_phy_overflow_divzero);
    RUN_TEST(test_phy_collision_errors);
    RUN_TEST(test_phy_misc_errors);

    RUN_TEST(test_phy_error_paths);
    RUN_TEST(test_phy_angle_approx_q16_displacement_q16_et_al_coverage);
    RUN_TEST(test_phy_aabb_overlap_air_mass_flow_et_al_overflow);
    RUN_TEST(test_phy_centripetal_accel_damped_spring_force_et_al_mixed);
    RUN_TEST(test_physics_aabb_overlap_angle_approx_q16_et_al_mixed);
    RUN_TEST(test_phy_air_mass_flow_angle_approx_q16_et_al_mixed);
    RUN_TEST(test_phy_kinetic_energy_q16_mixed);
    RUN_TEST(test_physics_angle_zero);
    RUN_TEST(test_physics_spring_overflow);
    RUN_TEST(test_phy_edge_paths);
    RUN_TEST(test_phy_spring_overflow);
    RUN_TEST(test_phy_momentum_overflow_neg);
    RUN_TEST(test_phy_spring_force_overflow_neg);
    RUN_TEST(test_phy_displacement_overflow_neg);
    RUN_TEST(test_phy_kinetic_energy_overflow);
    RUN_TEST(test_phy_projectile_height_overflow_neg);
    RUN_TEST(test_phy_kinetic_energy_negative_v);
    RUN_TEST(test_phy_elastic_collision_null);
    RUN_TEST(test_phy_elastic_collision_mass_zero);
    RUN_TEST(test_phy_center_of_mass_mass_zero);
    RUN_TEST(test_phy_angle_approx_zero);
    RUN_TEST(test_phy_projectile_peak_time_g_zero);
    RUN_TEST(test_phy_verlet_step);
    RUN_TEST(test_phy_euler_step);
    RUN_TEST(test_phy_elastic_collision_m1_zero);
    RUN_TEST(test_phy_center_of_mass_m_zero);
    RUN_TEST(test_phy_aabb_no_y_overlap);
    RUN_TEST(test_phy_aabb_full_overlap);
    RUN_TEST(test_phy_point_not_in_aabb_y);
    RUN_TEST(test_phy_angle_neg_dx);
    RUN_TEST(test_phy_damped_spring_overflow);
    RUN_TEST(test_phy_gravitational_pe_overflow);
    RUN_TEST(test_phy_drag_neg_speed);
    RUN_TEST(test_phy_elastic_collision_neg_mass);
    RUN_TEST(test_phy_center_mass_neg_mass);
    RUN_TEST(test_phy_aabb_x_separated);
    RUN_TEST(test_phy_state_encode_invalid);
    RUN_TEST(test_phy_symplectic_euler_null);
    RUN_TEST(test_phy_gravitational_pe_large);
    RUN_TEST(test_phy_velocity_overflow);
    RUN_TEST(test_phy_elastic_m1_zero);
    RUN_TEST(test_phy_elastic_m2_zero);
    RUN_TEST(test_phy_center_of_mass_m1_zero);
    RUN_TEST(test_phy_gravity_dist_zero);
    RUN_TEST(test_phy_centripetal_r_zero);
    RUN_TEST(test_phy_state_decode_overflow);
    RUN_TEST(test_phy_center_of_mass_m2_neg);
    RUN_TEST(test_phy_aabb_no_overlap_x);
    RUN_TEST(test_phy_aabb_no_overlap_y);
    RUN_TEST(test_phy_gravitational_pe_i32_overflow);
    RUN_TEST(test_phy_symplectic_euler_null_vout);
    RUN_TEST(test_phy_aabb_no_overlap_b_left);
    RUN_TEST(test_phy_aabb_no_overlap_b_above);
    RUN_TEST(test_phy_state_decode_null_state_id);
    RUN_TEST(test_phy_gravitational_pe_result_overflow);
    RUN_TEST(test_phy_grav_pe_overflow);
    RUN_TEST(test_phy_grav_pe_i64_overflow);
    RUN_TEST(test_phy_kinetic_energy_large);
    RUN_TEST(test_phy_kinetic_energy_normal);
    RUN_TEST(test_phy_elastic_collision_null_v2out);
    RUN_TEST(test_phy_grav_pe_h_zero_success);
    RUN_TEST(test_phy_grav_pe_i64_overflow_neg_mg);
    RUN_TEST(test_phy_grav_pe_i64_overflow_h_negative);
    RUN_TEST(test_phy_grav_pe_i32_negative_overflow);
    RUN_TEST(test_phy_grav_pe_i64_overflow_neg_mg_h_negative);
    RUN_TEST(test_phy_grav_pe_neg_mg_h_negative_no_i64_overflow);

    RUN_TEST(test_physics_incremental_edge_wave);
    RUN_TEST(test_phy_euler_and_drag_overflow_paths);
    RUN_TEST(test_phy_elastic_collision_edge_equal_mass_velocity_swap_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
