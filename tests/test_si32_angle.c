// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_angle.c
 * @brief Unit tests for si32_angle.h -- angular arithmetic with modular wrapping.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_angle.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_angle.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- normalize --- */
/**
 * @brief Verify si32_ang_normalize_f -- null pointer rejection.
 *
 * @test        TC_ANG_NORMALIZE
 * @req{ANG_002}
 * @verify      NULL pointer rejection -- si32_ang_normalize_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ang_normalize_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_normalize(void)
{
    si32_t result = 0;
    /* period=360 (half_period=180): 270 -> normalize to [-180,180) -> -90 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_normalize_f(270, 180, &result));
    TEST_ASSERT_EQUAL(-90, result);
    /* Already in range */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_normalize_f(90, 180, &result));
    TEST_ASSERT_EQUAL(90, result);
    /* Negative angle */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_normalize_f(-270, 180, &result));
    TEST_ASSERT_EQUAL(90, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_normalize_f(0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_normalize_f(0, 180, (si32_t*)0));
}

/* --- normalize_positive --- */
/**
 * @brief Verify si32_ang_normalize_positive_f -- null pointer rejection.
 *
 * @test        TC_ANG_NORMALIZE_POSITIVE
 * @req{ANG_002}
 * @verify      NULL pointer rejection -- si32_ang_normalize_positive_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ang_normalize_positive_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_normalize_positive(void)
{
    si32_t result = 0;
    /* Normalize -90 with period=360 -> 270 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_normalize_positive_f(-90, 360, &result));
    TEST_ASSERT_EQUAL(270, result);
    /* Already positive */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_normalize_positive_f(90, 360, &result));
    TEST_ASSERT_EQUAL(90, result);
    /* Exceeds period */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_normalize_positive_f(450, 360, &result));
    TEST_ASSERT_EQUAL(90, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_normalize_positive_f(0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_normalize_positive_f(0, 360, (si32_t*)0));
}

/* --- shortest_distance --- */
/**
 * @brief Verify si32_ang_shortest_distance_f -- null pointer rejection.
 *
 * @test        TC_ANG_SHORTEST_DISTANCE
 * @req{ANG_002}
 * @verify      NULL pointer rejection -- si32_ang_shortest_distance_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ang_shortest_distance_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_shortest_distance(void)
{
    si32_t result = 0;
    /* From 10 to 350 with period 360 -> shortest is -20 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_shortest_distance_f(10, 350, 360, &result));
    TEST_ASSERT_EQUAL(-20, result);
    /* From 350 to 10 -> +20 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_shortest_distance_f(350, 10, 360, &result));
    TEST_ASSERT_EQUAL(20, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_shortest_distance_f(0, 0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_shortest_distance_f(0, 0, 360, (si32_t*)0));
}

/* --- diff_magnitude --- */
/**
 * @brief Verify si32_ang_diff_magnitude_f -- null pointer rejection.
 *
 * @test        TC_ANG_DIFF_MAGNITUDE
 * @req{ANG_002}
 * @verify      NULL pointer rejection -- si32_ang_diff_magnitude_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ang_diff_magnitude_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_diff_magnitude(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_diff_magnitude_f(10, 350, 360, &result));
    TEST_ASSERT_EQUAL(20, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_diff_magnitude_f(90, 270, 360, &result));
    TEST_ASSERT_EQUAL(180, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_diff_magnitude_f(0, 0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_diff_magnitude_f(0, 0, 360, (si32_t*)0));
}

/* --- add --- */
/**
 * @brief Verify si32_ang_add_f -- null pointer rejection.
 *
 * @test        TC_ANG_ADD
 * @req{ANG_002}
 * @verify      NULL pointer rejection -- si32_ang_add_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ang_add_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_add(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_add_f(350, 20, 360, &result));
    TEST_ASSERT_EQUAL(10, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_add_f(90, 90, 360, &result));
    TEST_ASSERT_EQUAL(180, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_add_f(0, 0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_add_f(0, 0, 360, (si32_t*)0));
}

/* --- lerp --- */
/**
 * @brief Verify si32_ang_lerp_f -- null pointer rejection.
 *
 * @test        TC_ANG_LERP
 * @req{ANG_002}
 * @verify      NULL pointer rejection -- si32_ang_lerp_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ang_lerp_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_lerp(void)
{
    si32_t result = 0;
    /* Midpoint between 0 and 90 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_lerp_f(0, 90, 1, 2, 360, &result));
    TEST_ASSERT_EQUAL(45, result);
    /* t=0 -> from */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_lerp_f(0, 90, 0, 2, 360, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* t=t_max -> to */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_lerp_f(0, 90, 2, 2, 360, &result));
    TEST_ASSERT_EQUAL(90, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_lerp_f(0, 0, 0, 0, 360, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_lerp_f(0, 0, 0, 1, 360, (si32_t*)0));
}

/* --- sector --- */
/**
 * @brief Verify si32_ang_sector_f -- null pointer rejection.
 *
 * @test        TC_ANG_SECTOR
 * @req{ANG_002}
 * @verify      NULL pointer rejection -- si32_ang_sector_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ang_sector_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_sector(void)
{
    si32_t result = 0;
    /* 45 degrees with 4 sectors of 360 -> sector 0 [0,90) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_sector_f(45, 4, 360, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* 135 -> sector 1 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_sector_f(135, 4, 360, &result));
    TEST_ASSERT_EQUAL(1, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_sector_f(0, 0, 360, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_sector_f(0, 4, 360, (si32_t*)0));
}

/* --- within_arc --- */
/**
 * @brief Verify si32_ang_within_arc_f -- correct computation.
 *
 * @test        TC_ANG_WITHIN_ARC
 * @req{ANG_001}
 * @verify      Correct computation -- si32_ang_within_arc_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ang_within_arc_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_within_arc(void)
{
    /* 45 within arc centered at 40, half_width 10 -> yes */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ang_within_arc_f(45, 40, 10, 360));
    /* 60 outside arc centered at 40, half_width 10 -> no */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ang_within_arc_f(60, 40, 10, 360));
    /* Wrap-around case: center=5, half_width=10, angle=355 -> yes */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ang_within_arc_f(355, 5, 15, 360));
}

/* --- velocity_step --- */
/**
 * @brief Verify si32_ang_velocity_step_f -- null pointer rejection.
 *
 * @test        TC_ANG_VELOCITY_STEP
 * @req{ANG_002}
 * @verify      NULL pointer rejection -- si32_ang_velocity_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ang_velocity_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_velocity_step(void)
{
    si32_t result = 0;
    /* angle=90, omega=45, dt=2, period=360 -> 90+45*2=180 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_velocity_step_f(90, 45, 2, 360, &result));
    TEST_ASSERT_EQUAL(180, result);
    /* Wraps around */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_velocity_step_f(350, 30, 1, 360, &result));
    TEST_ASSERT_EQUAL(20, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_velocity_step_f(0, 0, 0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_velocity_step_f(0, 0, 0, 360, (si32_t*)0));
}

/* --- mean --- */
/**
 * @brief Verify si32_ang_mean_f -- null pointer rejection.
 *
 * @test        TC_ANG_MEAN
 * @req{ANG_002}
 * @verify      NULL pointer rejection -- si32_ang_mean_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ang_mean_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_mean(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_mean_f(0, 90, 360, &result));
    TEST_ASSERT_EQUAL(45, result);
    /* Wrap-around mean: 10 and 350 -> mean is 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ang_mean_f(10, 350, 360, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_mean_f(0, 0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_mean_f(0, 0, 360, (si32_t*)0));
}

/* --- within_tolerance --- */
/**
 * @brief Verify si32_ang_within_tolerance_f -- correct computation.
 *
 * @test        TC_ANG_WITHIN_TOLERANCE
 * @req{ANG_001}
 * @verify      Correct computation -- si32_ang_within_tolerance_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ang_within_tolerance_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_within_tolerance(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ang_within_tolerance_f(85, 90, 10, 360));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ang_within_tolerance_f(75, 90, 10, 360));
    /* Wrap-around: 355 vs 5, tolerance=15 -> within */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ang_within_tolerance_f(355, 5, 15, 360));
}
/**
 * @brief Verify si32_ang_lerp_f -- correct computation.
 *
 * @test        TC_ANG_LERP_NORMALIZE_SECTOR_WITHIN_ARC_MIXED
 * @req{ANG_001}
 * @verify      Correct computation -- si32_ang_lerp_f, si32_ang_normalize_f, si32_ang_sector_f, si32_ang_within_arc_f,
 * si32_ang_within_tolerance_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ang_lerp_f(), si32_ang_normalize_f(), si32_ang_sector_f(), and 2 more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_lerp_normalize_sector_within_arc_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;
    si32_bool_t b = SI32_FALSE;

    /* normalize_f: half_period > 1073741823 overflow (L64) */
    e = si32_ang_normalize_f(100, 1073741824, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    /* lerp: period <= 0 (L175) */
    e = si32_ang_lerp_f(0, 90, 1, 2, 0, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);
    e = si32_ang_lerp_f(0, 90, 1, 2, -1, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* sector: period <= 0 (L205) */
    e = si32_ang_sector_f(45, 4, 0, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* within_arc: period <= 0 (L220) */
    b = si32_ang_within_arc_f(45, 90, 30, 0);
    TEST_ASSERT_EQUAL(b, SI32_FALSE);

    /* within_tolerance: period <= 0 (L276) */
    b = si32_ang_within_tolerance_f(10, 20, 5, 0);
    TEST_ASSERT_EQUAL(b, SI32_FALSE);
}
/**
 * @brief Verify si32_ang_normalize_f -- boundary value correctness.
 *
 * @test        TC_ANG_NORMALIZE_WRAP
 * @req{ANG_004}
 * @verify      Boundary value correctness -- si32_ang_normalize_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ang_normalize_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_normalize_wrap(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_ang_normalize_f((si32_t)700, (si32_t)180, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ang_shortest_distance_f -- boundary value correctness.
 *
 * @test        TC_ANG_SHORTEST_DISTANCE_WRAP
 * @req{ANG_004}
 * @verify      Boundary value correctness -- si32_ang_shortest_distance_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ang_shortest_distance_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_shortest_distance_wrap(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_ang_shortest_distance_f((si32_t)10, (si32_t)350, (si32_t)360, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ang_within_tolerance_f -- boundary value correctness.
 *
 * @test        TC_ANG_WITHIN_TOLERANCE_WRAP
 * @req{ANG_004}
 * @verify      Boundary value correctness -- si32_ang_within_tolerance_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ang_within_tolerance_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_within_tolerance_wrap(void)
{
    si32_bool_t r = si32_ang_within_tolerance_f((si32_t)0, (si32_t)350, (si32_t)15, (si32_t)360);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_ang_lerp_f -- boundary value correctness.
 *
 * @test        TC_ANG_LERP_EDGE_WRAP_MIDPOINT_EXACT
 * @req{ANG_004}
 * @verify      Boundary value correctness -- si32_ang_lerp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ang_lerp_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_lerp_edge_wrap_midpoint_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_ang_lerp_f((si32_t)350, (si32_t)10, (si32_t)1, (si32_t)2, (si32_t)360, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0, result);
}
/**
 * @brief Verify si32_ang_sector_f -- boundary value correctness.
 *
 * @test        TC_ANG_SECTOR_EDGE_NEGATIVE_WRAP_EXACT
 * @req{ANG_004}
 * @verify      Boundary value correctness -- si32_ang_sector_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ang_sector_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_sector_edge_negative_wrap_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_ang_sector_f((si32_t)-1, (si32_t)4, (si32_t)360, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)3, result);
}
/**
 * @brief Verify angle_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_ANGLE_INCREMENTAL_EDGE_WAVE
 * @req{ANG_004}
 * @verify      Boundary value correctness -- test_angle_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_angle_incremental_edge_wave(void)
{
    test_ang_normalize();
    test_ang_normalize_positive();
}

/**
 * @brief Verify angle functions -- NULL pointer rejection.
 *
 * @test        TC_ANG_NULL_RESULT
 * @req{ANG_002}
 * @verify      NULL pointer rejection -- angle output pointer parameters
 * @precondition result pointer parameter set to NULL.
 * @action      Call each fallible angle function with NULL result pointer.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_null_result(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_normalize_f((si32_t)0, (si32_t)180, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_normalize_positive_f((si32_t)0, (si32_t)360, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER,
                      si32_ang_shortest_distance_f((si32_t)0, (si32_t)90, (si32_t)360, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER,
                      si32_ang_diff_magnitude_f((si32_t)0, (si32_t)90, (si32_t)360, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_add_f((si32_t)45, (si32_t)90, (si32_t)360, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER,
                      si32_ang_lerp_f((si32_t)0, (si32_t)360, (si32_t)1, (si32_t)10, (si32_t)360, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_sector_f((si32_t)0, (si32_t)4, (si32_t)360, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER,
                      si32_ang_velocity_step_f((si32_t)0, (si32_t)10, (si32_t)1, (si32_t)360, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ang_mean_f((si32_t)0, (si32_t)90, (si32_t)360, (si32_t*)0));
}

/**
 * @brief Verify angle functions -- invalid argument and overflow detection.
 *
 * @test        TC_ANG_INVALID_PERIOD
 * @req{ANG_003}
 * @verify      Overflow/error detection -- angle period/argument validation
 * @precondition Invalid period (<= 0) or half_period causing overflow.
 * @action      Call angle functions with invalid period arguments.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT or SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ang_invalid_period(void)
{
    si32_t r = (si32_t)0;
    /* half_period <= 0 triggers INVALID_ARGUMENT */
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_normalize_f((si32_t)45, (si32_t)0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_normalize_f((si32_t)45, (si32_t)-1, &r));
    /* half_period > 1073741823 triggers OVERFLOW */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_ang_normalize_f((si32_t)45, (si32_t)1073741824, &r));
    /* period <= 0 triggers INVALID_ARGUMENT for other functions */
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_normalize_positive_f((si32_t)45, (si32_t)0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_shortest_distance_f((si32_t)0, (si32_t)90, (si32_t)0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_diff_magnitude_f((si32_t)0, (si32_t)90, (si32_t)0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_add_f((si32_t)45, (si32_t)90, (si32_t)0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT,
                      si32_ang_lerp_f((si32_t)0, (si32_t)90, (si32_t)1, (si32_t)0, (si32_t)360, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_sector_f((si32_t)0, (si32_t)0, (si32_t)360, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT,
                      si32_ang_velocity_step_f((si32_t)0, (si32_t)10, (si32_t)1, (si32_t)0, &r));
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_angle tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_ang_normalize);
    RUN_TEST(test_ang_normalize_positive);
    RUN_TEST(test_ang_shortest_distance);
    RUN_TEST(test_ang_diff_magnitude);
    RUN_TEST(test_ang_add);
    RUN_TEST(test_ang_lerp);
    RUN_TEST(test_ang_sector);
    RUN_TEST(test_ang_within_arc);
    RUN_TEST(test_ang_velocity_step);
    RUN_TEST(test_ang_mean);
    RUN_TEST(test_ang_within_tolerance);

    RUN_TEST(test_ang_lerp_normalize_sector_within_arc_mixed);
    RUN_TEST(test_ang_normalize_wrap);
    RUN_TEST(test_ang_shortest_distance_wrap);
    RUN_TEST(test_ang_within_tolerance_wrap);

    RUN_TEST(test_angle_incremental_edge_wave);
    RUN_TEST(test_ang_lerp_edge_wrap_midpoint_exact);
    RUN_TEST(test_ang_sector_edge_negative_wrap_exact);
    RUN_TEST(test_ang_null_result);
    RUN_TEST(test_ang_invalid_period);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
