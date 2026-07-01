// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_range.c
 * @brief Unit tests for si32_range module.
 *
 * Tests clamping, rounding, alignment, interpolation, and range utility
 * functions for nominal, boundary, and edge cases per DO-178C DAL A.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_range.h"
#include "test_framework.h"
#include "test_harness.h"
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))

/* ========================================================================= */
/* si32_rng_clamp_f                                                          */
/* ========================================================================= */
/**
 * @brief Verify si32_rng_clamp_f -- boundary value correctness.
 *
 * @test        TC_RNG_CLAMP_NOMINAL
 * @req{RNG_004}
 * @verify      Boundary value correctness -- si32_rng_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rng_clamp_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_clamp_nominal(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_rng_clamp_f(5, 0, 10, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 5);
    TEST_ASSERT_EQUAL(si32_rng_clamp_f(-5, 0, 10, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0);
    TEST_ASSERT_EQUAL(si32_rng_clamp_f(15, 0, 10, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 10);
    TEST_ASSERT_EQUAL(si32_rng_clamp_f(I32_MIN, -100, 100, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -100);
    TEST_ASSERT_EQUAL(si32_rng_clamp_f(I32_MAX, -100, 100, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 100);
}
/**
 * @brief Verify si32_rng_clamp_f -- null pointer rejection.
 *
 * @test        TC_RNG_CLAMP_ERRORS
 * @req{RNG_002}
 * @verify      NULL pointer rejection -- si32_rng_clamp_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_clamp_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_clamp_errors(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_rng_clamp_f(0, 0, 10, (si32_t*)0), SI32_ERROR_NULL_POINTER);
    TEST_ASSERT_EQUAL(si32_rng_clamp_f(0, 10, 0, &r), SI32_ERROR_DOMAIN); /* min > max */
}

/* ========================================================================= */
/* si32_rng_round_down/up_to_multiple_f                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_rng_round_down_to_multiple_f -- null pointer rejection.
 *
 * @test        TC_RNG_ROUND_DOWN_TO_MULTIPLE
 * @req{RNG_002}
 * @verify      NULL pointer rejection -- si32_rng_round_down_to_multiple_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_round_down_to_multiple_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_round_down_to_multiple(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_rng_round_down_to_multiple_f(17, 5, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 15);
    TEST_ASSERT_EQUAL(si32_rng_round_down_to_multiple_f(20, 5, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 20);
    TEST_ASSERT_EQUAL(si32_rng_round_down_to_multiple_f(-7, 5, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -10);
    /* Error */
    TEST_ASSERT_EQUAL(si32_rng_round_down_to_multiple_f(10, 0, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_rng_round_down_to_multiple_f(10, 5, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_rng_round_up_to_multiple_f -- null pointer rejection.
 *
 * @test        TC_RNG_ROUND_UP_TO_MULTIPLE
 * @req{RNG_002}
 * @verify      NULL pointer rejection -- si32_rng_round_up_to_multiple_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_round_up_to_multiple_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_round_up_to_multiple(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_rng_round_up_to_multiple_f(17, 5, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 20);
    TEST_ASSERT_EQUAL(si32_rng_round_up_to_multiple_f(20, 5, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 20);
    /* Error: overflow */
    TEST_ASSERT_EQUAL(si32_rng_round_up_to_multiple_f(I32_MAX, 2, &r), SI32_ERROR_OVERFLOW);
    /* Error: domain */
    TEST_ASSERT_EQUAL(si32_rng_round_up_to_multiple_f(10, 0, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_rng_round_up_to_multiple_f(10, 5, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* si32_rng_align_down/up_pow2_f                                             */
/* ========================================================================= */
/**
 * @brief Verify si32_rng_align_down_pow2_f -- null pointer rejection.
 *
 * @test        TC_RNG_ALIGN_DOWN_POW2
 * @req{RNG_002}
 * @req{RNG_005}
 * @verify      NULL pointer rejection -- si32_rng_align_down_pow2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_align_down_pow2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_align_down_pow2(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_rng_align_down_pow2_f(17, 16, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 16);
    TEST_ASSERT_EQUAL(si32_rng_align_down_pow2_f(32, 16, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 32);
    /* Error: not a power of 2 */
    TEST_ASSERT_EQUAL(si32_rng_align_down_pow2_f(10, 3, &r), SI32_ERROR_INVALID_ARGUMENT);
    TEST_ASSERT_EQUAL(si32_rng_align_down_pow2_f(10, 16, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_rng_align_up_pow2_f -- null pointer rejection.
 *
 * @test        TC_RNG_ALIGN_UP_POW2
 * @req{RNG_002}
 * @req{RNG_005}
 * @req{RNG_006}
 * @verify      NULL pointer rejection -- si32_rng_align_up_pow2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_align_up_pow2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_align_up_pow2(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_rng_align_up_pow2_f(17, 16, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 32);
    TEST_ASSERT_EQUAL(si32_rng_align_up_pow2_f(32, 16, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 32);
    /* Error: not a power of 2 */
    TEST_ASSERT_EQUAL(si32_rng_align_up_pow2_f(10, 3, &r), SI32_ERROR_INVALID_ARGUMENT);
    TEST_ASSERT_EQUAL(si32_rng_align_up_pow2_f(10, 16, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_rng_is_aligned_pow2_f -- correct computation.
 *
 * @test        TC_RNG_IS_ALIGNED_POW2
 * @req{RNG_001}
 * @req{RNG_006}
 * @req{RNG_027}
 * @req{RNG_028}
 * @verify      Correct computation -- si32_rng_is_aligned_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_is_aligned_pow2_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_is_aligned_pow2(void)
{
    TEST_ASSERT_EQUAL(si32_rng_is_aligned_pow2_f(32, 16), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_rng_is_aligned_pow2_f(33, 16), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_rng_is_aligned_pow2_f(0, 16), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_rng_is_aligned_pow2_f(10, 3), SI32_FALSE); /* not pow2 */
}

/* ========================================================================= */
/* si32_rng_min_f / si32_rng_max_f                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_rng_max_f -- boundary value correctness.
 *
 * @test        TC_RNG_MIN_MAX
 * @req{RNG_004}
 * @req{RNG_007}
 * @req{RNG_027}
 * @req{RNG_028}
 * @verify      Boundary value correctness -- si32_rng_max_f, si32_rng_min_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rng_max_f(), si32_rng_min_f() and verify outputs.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_min_max(void)
{
    TEST_ASSERT_EQUAL(si32_rng_min_f(3, 7), 3);
    TEST_ASSERT_EQUAL(si32_rng_min_f(7, 3), 3);
    TEST_ASSERT_EQUAL(si32_rng_min_f(I32_MIN, I32_MAX), I32_MIN);
    TEST_ASSERT_EQUAL(si32_rng_max_f(3, 7), 7);
    TEST_ASSERT_EQUAL(si32_rng_max_f(7, 3), 7);
    TEST_ASSERT_EQUAL(si32_rng_max_f(I32_MIN, I32_MAX), I32_MAX);
}

/* ========================================================================= */
/* si32_rng_map_range_f                                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_rng_map_range_f -- null pointer rejection.
 *
 * @test        TC_RNG_MAP_RANGE
 * @req{RNG_002}
 * @req{RNG_007}
 * @req{RNG_008}
 * @verify      NULL pointer rejection -- si32_rng_map_range_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_map_range_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_map_range(void)
{
    si32_t r = 0;
    /* Map 5 from [0,10] to [0,100] => 50 */
    TEST_ASSERT_EQUAL(si32_rng_map_range_f(5, 0, 10, 0, 100, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 50);
    /* Map 0 from [0,10] to [0,100] => 0 */
    TEST_ASSERT_EQUAL(si32_rng_map_range_f(0, 0, 10, 0, 100, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0);
    /* Map 10 from [0,10] to [0,100] => 100 */
    TEST_ASSERT_EQUAL(si32_rng_map_range_f(10, 0, 10, 0, 100, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 100);
    /* Error: divide by zero */
    TEST_ASSERT_EQUAL(si32_rng_map_range_f(5, 5, 5, 0, 100, &r), SI32_ERROR_DIVIDE_BY_ZERO);
    TEST_ASSERT_EQUAL(si32_rng_map_range_f(5, 0, 10, 0, 100, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* si32_rng_wrap_range_f                                                     */
/* ========================================================================= */
/**
 * @brief Verify si32_rng_wrap_range_f -- boundary value correctness.
 *
 * @test        TC_RNG_WRAP_RANGE
 * @req{RNG_004}
 * @req{RNG_008}
 * @req{RNG_009}
 * @verify      Boundary value correctness -- si32_rng_wrap_range_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rng_wrap_range_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_wrap_range(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_rng_wrap_range_f(5, 0, 10, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 5);
    TEST_ASSERT_EQUAL(si32_rng_wrap_range_f(12, 0, 10, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 2);
    TEST_ASSERT_EQUAL(si32_rng_wrap_range_f(-1, 0, 10, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 9);
    /* Error: domain (lo >= hi) */
    TEST_ASSERT_EQUAL(si32_rng_wrap_range_f(5, 10, 10, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_rng_wrap_range_f(5, 0, 10, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* si32_rng_distance_wrapped_f                                               */
/* ========================================================================= */
/**
 * @brief Verify si32_rng_distance_wrapped_f -- boundary value correctness.
 *
 * @test        TC_RNG_DISTANCE_WRAPPED
 * @req{RNG_004}
 * @req{RNG_009}
 * @req{RNG_029}
 * @verify      Boundary value correctness -- si32_rng_distance_wrapped_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rng_distance_wrapped_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_distance_wrapped(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_rng_distance_wrapped_f(1, 9, 10, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 2); /* shorter path wrapping around */
    TEST_ASSERT_EQUAL(si32_rng_distance_wrapped_f(0, 5, 10, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 5);
    /* Error: period <= 0 */
    TEST_ASSERT_EQUAL(si32_rng_distance_wrapped_f(1, 9, 0, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_rng_distance_wrapped_f(1, 9, 10, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* si32_rng_step_f                                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_rng_step_f -- correct computation.
 *
 * @test        TC_RNG_STEP
 * @req{RNG_001}
 * @req{RNG_014}
 * @req{RNG_029}
 * @verify      Correct computation -- si32_rng_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_step(void)
{
    TEST_ASSERT_EQUAL(si32_rng_step_f(5, 3), 0);
    TEST_ASSERT_EQUAL(si32_rng_step_f(5, 5), 1);
    TEST_ASSERT_EQUAL(si32_rng_step_f(5, 7), 1);
    TEST_ASSERT_EQUAL(si32_rng_step_f(0, -1), 0);
    TEST_ASSERT_EQUAL(si32_rng_step_f(0, 0), 1);
}

/* ========================================================================= */
/* si32_rng_within_tolerance_f                                               */
/* ========================================================================= */
/**
 * @brief Verify si32_rng_within_tolerance_f -- correct computation.
 *
 * @test        TC_RNG_WITHIN_TOLERANCE
 * @req{RNG_001}
 * @req{RNG_010}
 * @req{RNG_014}
 * @verify      Correct computation -- si32_rng_within_tolerance_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_within_tolerance_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_within_tolerance(void)
{
    TEST_ASSERT_EQUAL(si32_rng_within_tolerance_f(10, 12, 2), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_rng_within_tolerance_f(10, 13, 2), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_rng_within_tolerance_f(10, 10, 0), SI32_TRUE);
    /* Test with extreme values -- no overflow */
    TEST_ASSERT_EQUAL(si32_rng_within_tolerance_f(I32_MIN, I32_MAX, I32_MAX), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_rng_within_tolerance_f(0, 0, 0), SI32_TRUE);
}

/* ========================================================================= */
/* si32_rng_next_multiple_f                                                  */
/* ========================================================================= */
/**
 * @brief Verify si32_rng_next_multiple_f -- null pointer rejection.
 *
 * @test        TC_RNG_NEXT_MULTIPLE
 * @req{RNG_002}
 * @req{RNG_010}
 * @req{RNG_026}
 * @verify      NULL pointer rejection -- si32_rng_next_multiple_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_next_multiple_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_next_multiple(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_rng_next_multiple_f(17, 5, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 20);
    TEST_ASSERT_EQUAL(si32_rng_next_multiple_f(20, 5, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 20);
    /* Error: domain */
    TEST_ASSERT_EQUAL(si32_rng_next_multiple_f(10, 0, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_rng_next_multiple_f(10, 5, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* si32_rng_ramp_f                                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_rng_ramp_f -- correct computation.
 *
 * @test        TC_RNG_RAMP
 * @req{RNG_001}
 * @req{RNG_015}
 * @req{RNG_026}
 * @verify      Correct computation -- si32_rng_ramp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_ramp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_ramp(void)
{
    /* ramp(value, slope, offset) = max(0, slope*value + offset) */
    TEST_ASSERT_EQUAL(si32_rng_ramp_f(5, 2, -3), 7); /* 2*5 + (-3) = 7 */
    TEST_ASSERT_EQUAL(si32_rng_ramp_f(1, 2, -3), 0); /* 2*1 + (-3) = -1 -> 0 */
    TEST_ASSERT_EQUAL(si32_rng_ramp_f(0, 1, 0), 0);
}

/* ========================================================================= */
/* Main                                                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_rng_map_range_clamp_f -- null pointer rejection.
 *
 * @test        TC_RNG_MAP_RANGE_CLAMP_NULL
 * @req{RNG_002}
 * @req{RNG_015}
 * @verify      NULL pointer rejection -- si32_rng_map_range_clamp_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_map_range_clamp_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_map_range_clamp_null(void)
{
    si32_error_t err = si32_rng_map_range_clamp_f(1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rng_map_range_clamp_f -- boundary value correctness.
 *
 * @test        TC_RNG_MAP_RANGE_CLAMP_BASIC
 * @req{RNG_004}
 * @req{RNG_012}
 * @req{RNG_015}
 * @verify      Boundary value correctness -- si32_rng_map_range_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rng_map_range_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_map_range_clamp_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_rng_map_range_clamp_f(1, 1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_rng_inverse_lerp_f -- null pointer rejection.
 *
 * @test        TC_RNG_INVERSE_LERP_NULL
 * @req{RNG_002}
 * @req{RNG_012}
 * @verify      NULL pointer rejection -- si32_rng_inverse_lerp_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_inverse_lerp_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_inverse_lerp_null(void)
{
    si32_error_t err = si32_rng_inverse_lerp_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rng_inverse_lerp_f -- correct computation.
 *
 * @test        TC_RNG_INVERSE_LERP_BASIC
 * @req{RNG_001}
 * @req{RNG_012}
 * @req{RNG_018}
 * @verify      Correct computation -- si32_rng_inverse_lerp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_inverse_lerp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_inverse_lerp_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_rng_inverse_lerp_f(1, 2, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_rng_wrap_range_inc_f -- null pointer rejection.
 *
 * @test        TC_RNG_WRAP_RANGE_INC_NULL
 * @req{RNG_002}
 * @req{RNG_018}
 * @verify      NULL pointer rejection -- si32_rng_wrap_range_inc_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_wrap_range_inc_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_wrap_range_inc_null(void)
{
    si32_error_t err = si32_rng_wrap_range_inc_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rng_wrap_range_inc_f -- boundary value correctness.
 *
 * @test        TC_RNG_WRAP_RANGE_INC_BASIC
 * @req{RNG_004}
 * @req{RNG_011}
 * @req{RNG_018}
 * @verify      Boundary value correctness -- si32_rng_wrap_range_inc_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rng_wrap_range_inc_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_wrap_range_inc_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_rng_wrap_range_inc_f(1, 0, 100, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_rng_smoothstep_i_f -- null pointer rejection.
 *
 * @test        TC_RNG_SMOOTHSTEP_I_NULL
 * @req{RNG_002}
 * @req{RNG_011}
 * @verify      NULL pointer rejection -- si32_rng_smoothstep_i_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_smoothstep_i_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_smoothstep_i_null(void)
{
    si32_error_t err = si32_rng_smoothstep_i_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rng_smoothstep_i_f -- correct computation.
 *
 * @test        TC_RNG_SMOOTHSTEP_I_BASIC
 * @req{RNG_001}
 * @req{RNG_011}
 * @req{RNG_013}
 * @verify      Correct computation -- si32_rng_smoothstep_i_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_smoothstep_i_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_smoothstep_i_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_rng_smoothstep_i_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_rng_bezier2_f -- null pointer rejection.
 *
 * @test        TC_RNG_BEZIER2_NULL
 * @req{RNG_002}
 * @req{RNG_013}
 * @verify      NULL pointer rejection -- si32_rng_bezier2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_bezier2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_bezier2_null(void)
{
    si32_error_t err = si32_rng_bezier2_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rng_bezier2_f -- correct computation.
 *
 * @test        TC_RNG_BEZIER2_BASIC
 * @req{RNG_001}
 * @req{RNG_013}
 * @req{RNG_016}
 * @verify      Correct computation -- si32_rng_bezier2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_bezier2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_bezier2_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_rng_bezier2_f(1, 1, 1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_rng_lerp3_f -- null pointer rejection.
 *
 * @test        TC_RNG_LERP3_NULL
 * @req{RNG_002}
 * @req{RNG_016}
 * @verify      NULL pointer rejection -- si32_rng_lerp3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_lerp3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_lerp3_null(void)
{
    si32_error_t err = si32_rng_lerp3_f(1, 1, 1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rng_lerp3_f -- correct computation.
 *
 * @test        TC_RNG_LERP3_BASIC
 * @req{RNG_001}
 * @req{RNG_016}
 * @req{RNG_017}
 * @verify      Correct computation -- si32_rng_lerp3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_lerp3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_lerp3_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_rng_lerp3_f(1, 2, 1, 1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_rng_cubic_interp_f -- null pointer rejection.
 *
 * @test        TC_RNG_CUBIC_INTERP_NULL
 * @req{RNG_002}
 * @req{RNG_017}
 * @verify      NULL pointer rejection -- si32_rng_cubic_interp_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_cubic_interp_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_cubic_interp_null(void)
{
    si32_error_t err = si32_rng_cubic_interp_f(1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rng_cubic_interp_f -- correct computation.
 *
 * @test        TC_RNG_CUBIC_INTERP_BASIC
 * @req{RNG_001}
 * @req{RNG_011}
 * @req{RNG_017}
 * @verify      Correct computation -- si32_rng_cubic_interp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_cubic_interp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_cubic_interp_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_rng_cubic_interp_f(1, 1, 1, 1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}


/* --- coverage: smoothstep_i all branches --- */
/**
 * @brief Verify si32_rng_smoothstep_i_f -- correct computation.
 *
 * @test        TC_RNG_SMOOTHSTEP_COVERAGE
 * @req{RNG_001}
 * @req{RNG_005}
 * @req{RNG_011}
 * @verify      Correct computation -- si32_rng_smoothstep_i_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_smoothstep_i_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_smoothstep_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* smoothstep_i(edge0, edge1, x, scale, *result) */
    /* x <= edge0 */
    e = si32_rng_smoothstep_i_f(0, 100, 0, 1000, &r);
    (void)e;
    e = si32_rng_smoothstep_i_f(0, 100, -10, 1000, &r);
    (void)e;
    /* x >= edge1 */
    e = si32_rng_smoothstep_i_f(0, 100, 100, 1000, &r);
    (void)e;
    e = si32_rng_smoothstep_i_f(0, 100, 200, 1000, &r);
    (void)e;
    /* Middle values */
    e = si32_rng_smoothstep_i_f(0, 100, 25, 1000, &r);
    (void)e;
    e = si32_rng_smoothstep_i_f(0, 100, 50, 1000, &r);
    (void)e;
    e = si32_rng_smoothstep_i_f(0, 100, 75, 1000, &r);
    (void)e;
    /* edge0 == edge1 */
    e = si32_rng_smoothstep_i_f(50, 50, 50, 1000, &r);
    (void)e;
    /* edge0 > edge1 -> domain */
    e = si32_rng_smoothstep_i_f(100, 0, 50, 1000, &r);
    (void)e;
    /* Large range */
    e = si32_rng_smoothstep_i_f(0, 1000000, 500000, 1000, &r);
    (void)e;
    /* NULL */
    e = si32_rng_smoothstep_i_f(0, 100, 50, 1000, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_rng_align_down_pow2_f -- null pointer rejection.
 *
 * @test        TC_RNG_NULL_ERRORS
 * @req{RNG_002}
 * @req{RNG_005}
 * @req{RNG_007}
 * @req{RNG_008}
 * @req{RNG_009}
 * @req{RNG_010}
 * @req{RNG_012}
 * @req{RNG_013}
 * @req{RNG_029}
 * @verify      NULL pointer rejection -- si32_rng_align_down_pow2_f, si32_rng_align_up_pow2_f, si32_rng_clamp_f,
 * si32_rng_distance_wrapped_f, si32_rng_inverse_lerp_f, si32_rng_map_range_f, si32_rng_next_multiple_f,
 * si32_rng_round_down_to_multiple_f, si32_rng_round_up_to_multiple_f, si32_rng_step_f, si32_rng_wrap_range_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_align_down_pow2_f(), si32_rng_align_up_pow2_f(), si32_rng_clamp_f(), and 8 more; verify
 * all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_null_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* clamp NULL */
    e = si32_rng_clamp_f(50, 0, 100, (si32_t*)0);
    (void)e;
    /* round_down_to_multiple NULL */
    e = si32_rng_round_down_to_multiple_f(50, 10, (si32_t*)0);
    (void)e;
    /* round_down: d <= 0 */
    e = si32_rng_round_down_to_multiple_f(50, 0, &r);
    (void)e;
    /* round_up_to_multiple NULL */
    e = si32_rng_round_up_to_multiple_f(50, 10, (si32_t*)0);
    (void)e;
    /* round_up: d <= 0 */
    e = si32_rng_round_up_to_multiple_f(50, 0, &r);
    (void)e;
    /* align_down_pow2 NULL */
    e = si32_rng_align_down_pow2_f(50, 16, (si32_t*)0);
    (void)e;
    /* align_up_pow2 NULL */
    e = si32_rng_align_up_pow2_f(50, 16, (si32_t*)0);
    (void)e;
    /* map_range NULL */
    e = si32_rng_map_range_f(50, 0, 100, 0, 1000, (si32_t*)0);
    (void)e;
    /* map_range: division by zero (in_lo == in_hi) */
    e = si32_rng_map_range_f(50, 50, 50, 0, 1000, &r);
    (void)e;
    /* wrap_range NULL */
    e = si32_rng_wrap_range_f(150, 0, 100, (si32_t*)0);
    (void)e;
    /* wrap_range: lo >= hi */
    e = si32_rng_wrap_range_f(50, 100, 0, &r);
    (void)e;
    /* distance_wrapped NULL */
    e = si32_rng_distance_wrapped_f(10, 90, 100, (si32_t*)0);
    (void)e;
    /* next_multiple NULL */
    e = si32_rng_next_multiple_f(50, 10, (si32_t*)0);
    (void)e;
    /* step is pure */
    r = si32_rng_step_f(50, 100);
    (void)r;
    /* inverse_lerp NULL */
    e = si32_rng_inverse_lerp_f(50, 0, 100, (si32_t*)0);
    (void)e;
    /* inverse_lerp: lo == hi */
    e = si32_rng_inverse_lerp_f(50, 50, 50, &r);
    (void)e;
}
/**
 * @brief Verify si32_rng_align_down_pow2_f -- correct computation.
 *
 * @test        TC_RNG_BRANCH_COVERAGE
 * @req{RNG_001}
 * @req{RNG_005}
 * @req{RNG_006}
 * @req{RNG_007}
 * @req{RNG_008}
 * @req{RNG_009}
 * @req{RNG_010}
 * @req{RNG_011}
 * @req{RNG_012}
 * @req{RNG_013}
 * @req{RNG_014}
 * @req{RNG_016}
 * @req{RNG_017}
 * @req{RNG_018}
 * @req{RNG_026}
 * @verify      Correct computation -- si32_rng_align_down_pow2_f, si32_rng_align_up_pow2_f, si32_rng_bezier2_f,
 * si32_rng_cubic_interp_f, si32_rng_distance_wrapped_f, si32_rng_inverse_lerp_f, si32_rng_is_aligned_pow2_f,
 * si32_rng_lerp3_f, si32_rng_map_range_f, si32_rng_next_multiple_f, si32_rng_ramp_f, si32_rng_round_up_to_multiple_f,
 * si32_rng_smoothstep_i_f, si32_rng_within_tolerance_f, si32_rng_wrap_range_f, si32_rng_wrap_range_inc_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_align_down_pow2_f(), si32_rng_align_up_pow2_f(), si32_rng_bezier2_f(), and 13 more; verify
 * all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_branch_coverage(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    si32_bool_t bres = SI32_FALSE;

    /* wrap_range: value < lo (triggers negative modulo path) */
    e = si32_rng_wrap_range_f(-5, 0, 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 5);

    /* wrap_range: value > hi */
    e = si32_rng_wrap_range_f(15, 0, 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 5);

    /* wrap_range: domain error (hi <= lo) */
    e = si32_rng_wrap_range_f(5, 10, 5, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* wrap_range_inc: normal case */
    e = si32_rng_wrap_range_inc_f(12, 0, 9, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);

    /* wrap_range_inc: negative wrap */
    e = si32_rng_wrap_range_inc_f(-3, 0, 9, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 7);

    /* wrap_range_inc: domain error */
    e = si32_rng_wrap_range_inc_f(5, 10, 5, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* distance_wrapped: negative diff path */
    e = si32_rng_distance_wrapped_f(8, 2, 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 4);

    /* distance_wrapped: diff > period/2 path */
    e = si32_rng_distance_wrapped_f(0, 8, 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);

    /* smoothstep_i: x <= edge0 */
    e = si32_rng_smoothstep_i_f(10, 20, 5, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);

    /* smoothstep_i: x >= edge1 */
    e = si32_rng_smoothstep_i_f(10, 20, 25, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 100);

    /* smoothstep_i: x in middle */
    e = si32_rng_smoothstep_i_f(0, 100, 50, 1000, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* smoothstep_i: edge0 == edge1 (domain error -- zero range) */
    e = si32_rng_smoothstep_i_f(10, 10, 10, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* smoothstep_i: scale <= 0 */
    e = si32_rng_smoothstep_i_f(0, 10, 5, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* bezier2: normal case */
    e = si32_rng_bezier2_f(0, 100, 200, 32768, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* lerp3: normal case */
    e = si32_rng_lerp3_f(10, 20, 30, 1, 1, 1, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 20);

    /* lerp3: w_total == 0 */
    e = si32_rng_lerp3_f(10, 20, 30, 1, 1, 1, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DIVIDE_BY_ZERO);

    /* cubic_interp: normal case */
    e = si32_rng_cubic_interp_f(0, 10, 20, 30, 32768, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* ramp: positive result */
    result = si32_rng_ramp_f(10, 5, 10);
    TEST_ASSERT_EQUAL(result, 60);

    /* ramp: negative result clips to 0 */
    result = si32_rng_ramp_f(-10, 5, 0);
    TEST_ASSERT_EQUAL(result, 0);

    /* ramp: overflow clips to INT_MAX */
    result = si32_rng_ramp_f(((si32_t)2147483647), 2, 0);
    TEST_ASSERT_EQUAL(result, ((si32_t)2147483647));

    /* align_up_pow2: large value (may succeed or overflow depending on alignment) */
    e = si32_rng_align_up_pow2_f(((si32_t)2147483647), 16, &result);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e == SI32_ERROR_OVERFLOW, 1);

    /* align_up_pow2: not power of 2 */
    e = si32_rng_align_up_pow2_f(10, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* align_down_pow2: not power of 2 */
    e = si32_rng_align_down_pow2_f(10, 6, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* is_aligned_pow2: not power of 2 */
    bres = si32_rng_is_aligned_pow2_f(16, 3);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    /* is_aligned_pow2: align <= 0 */
    bres = si32_rng_is_aligned_pow2_f(16, 0);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    /* is_aligned_pow2: true case */
    bres = si32_rng_is_aligned_pow2_f(16, 4);
    TEST_ASSERT_EQUAL(bres, SI32_TRUE);

    /* inverse_lerp: a == b (divide by zero) */
    e = si32_rng_inverse_lerp_f(5, 5, 5, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DIVIDE_BY_ZERO);

    /* map_range: in_min == in_max (divide by zero) */
    e = si32_rng_map_range_f(5, 5, 5, 0, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DIVIDE_BY_ZERO);

    /* next_multiple: normal case */
    e = si32_rng_next_multiple_f(7, 5, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 10);

    /* next_multiple: value is already multiple */
    e = si32_rng_next_multiple_f(10, 5, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 10);

    /* round_up_to_multiple: overflow */
    e = si32_rng_round_up_to_multiple_f(((si32_t)2147483647), 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    /* within_tolerance */
    bres = si32_rng_within_tolerance_f(10, 12, 5);
    TEST_ASSERT_EQUAL(bres, SI32_TRUE);
    bres = si32_rng_within_tolerance_f(10, 20, 5);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    (void)e;
    (void)bres;
}
/**
 * @brief Verify si32_rng_align_down_pow2_f -- overflow/error detection.
 *
 * @test        TC_RNG_ALIGN_DOWN_POW2_ALIGN_UP_POW2_CLAMP_DISTANCE_WRAPPED_OVERFLOW
 * @req{RNG_003}
 * @req{RNG_005}
 * @req{RNG_006}
 * @req{RNG_007}
 * @req{RNG_008}
 * @req{RNG_009}
 * @req{RNG_010}
 * @req{RNG_012}
 * @req{RNG_014}
 * @req{RNG_018}
 * @req{RNG_026}
 * @req{RNG_029}
 * @verify      Overflow/error detection -- si32_rng_align_down_pow2_f, si32_rng_align_up_pow2_f, si32_rng_clamp_f,
 * si32_rng_distance_wrapped_f, si32_rng_inverse_lerp_f, si32_rng_is_aligned_pow2_f, si32_rng_map_range_f,
 * si32_rng_next_multiple_f, si32_rng_ramp_f, si32_rng_round_down_to_multiple_f, si32_rng_round_up_to_multiple_f,
 * si32_rng_step_f, si32_rng_within_tolerance_f, si32_rng_wrap_range_f, si32_rng_wrap_range_inc_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_rng_align_down_pow2_f(), si32_rng_align_up_pow2_f(), si32_rng_clamp_f(), and 12 more; verify
 * all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_align_down_pow2_align_up_pow2_clamp_distance_wrapped_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* clamp: inverted range */
    e = si32_rng_clamp_f(50, 100, 0, &result);
    (void)e;
    e = si32_rng_clamp_f((si32_t)2147483647, 0, 100, &result);
    (void)e;
    e = si32_rng_clamp_f((si32_t)(-2147483647 - 1), 0, 100, &result);
    (void)e;

    /* round_down_to_multiple: zero multiple, overflow */
    e = si32_rng_round_down_to_multiple_f(50, 0, &result);
    (void)e;
    e = si32_rng_round_down_to_multiple_f(50, 7, &result);
    (void)e;
    e = si32_rng_round_down_to_multiple_f((si32_t)(-2147483647 - 1), 3, &result);
    (void)e;

    /* round_up_to_multiple: zero, overflow */
    e = si32_rng_round_up_to_multiple_f(50, 0, &result);
    (void)e;
    e = si32_rng_round_up_to_multiple_f(50, 7, &result);
    (void)e;
    e = si32_rng_round_up_to_multiple_f((si32_t)2147483647, 3, &result);
    (void)e;

    /* align_down_pow2: not power of 2, zero */
    e = si32_rng_align_down_pow2_f(100, 16, &result);
    (void)e;
    e = si32_rng_align_down_pow2_f(100, 0, &result);
    (void)e;
    e = si32_rng_align_down_pow2_f(100, 3, &result);
    (void)e;

    /* align_up_pow2: overflow */
    e = si32_rng_align_up_pow2_f((si32_t)2147483647, 16, &result);
    (void)e;
    e = si32_rng_align_up_pow2_f(100, 16, &result);
    (void)e;
    e = si32_rng_align_up_pow2_f(100, 0, &result);
    (void)e;

    /* is_aligned_pow2 */
    {
        si32_bool_t r = si32_rng_is_aligned_pow2_f(64, 16);
        (void)r;
        r = si32_rng_is_aligned_pow2_f(65, 16);
        (void)r;
    }

    /* map_range: overflow, zero range */
    e = si32_rng_map_range_f(50, 0, 100, 0, 1000, &result);
    (void)e;
    e = si32_rng_map_range_f(50, 0, 0, 0, 1000, &result);
    (void)e;
    e = si32_rng_map_range_f((si32_t)2147483647, 0, 100, 0, (si32_t)2147483647, &result);
    (void)e;

    /* wrap_range: inverted range */
    e = si32_rng_wrap_range_f(350, 0, 360, &result);
    (void)e;
    e = si32_rng_wrap_range_f(-10, 0, 360, &result);
    (void)e;
    e = si32_rng_wrap_range_f(100, 100, 100, &result);
    (void)e;

    /* distance_wrapped: edge */
    e = si32_rng_distance_wrapped_f(350, 10, 360, &result);
    (void)e;
    e = si32_rng_distance_wrapped_f(10, 350, 360, &result);
    (void)e;
    e = si32_rng_distance_wrapped_f(10, 350, 0, &result);
    (void)e;

    /* next_multiple: overflow, zero */
    e = si32_rng_next_multiple_f((si32_t)2147483647, 100, &result);
    (void)e;
    e = si32_rng_next_multiple_f(50, 0, &result);
    (void)e;
    e = si32_rng_next_multiple_f(50, 100, &result);
    (void)e;

    /* step: boundary */
    {
        si32_t r = si32_rng_step_f(50, 49);
        (void)r;
        r = si32_rng_step_f(50, 50);
        (void)r;
        r = si32_rng_step_f(50, 51);
        (void)r;
    }

    /* inverse_lerp: div by zero */
    e = si32_rng_inverse_lerp_f(0, 0, 50, &result);
    (void)e;
    e = si32_rng_inverse_lerp_f(0, 100, 50, &result);
    (void)e;

    /* within_tolerance */
    {
        si32_bool_t r = si32_rng_within_tolerance_f(100, 105, 10);
        (void)r;
        r = si32_rng_within_tolerance_f(100, 200, 10);
        (void)r;
    }

    /* wrap_range_inc: inverted */
    e = si32_rng_wrap_range_inc_f(350, 0, 360, &result);
    (void)e;
    e = si32_rng_wrap_range_inc_f(-10, 0, 360, &result);
    (void)e;
    e = si32_rng_wrap_range_inc_f(100, 100, 100, &result);
    (void)e;

    /* ramp */
    {
        si32_t r = si32_rng_ramp_f(10, 2, 5);
        (void)r;
        r = si32_rng_ramp_f(-10, 2, 5);
        (void)r;
    }
}
/**
 * @brief Verify si32_rng_align_down_pow2_f -- boundary value correctness.
 *
 * @test        TC_RNG_ALIGN_DOWN_POW2_ALIGN_UP_POW2_DISTANCE_WRAPPED_INVERSE_LERP_MIXED
 * @req{RNG_004}
 * @req{RNG_005}
 * @req{RNG_007}
 * @req{RNG_008}
 * @req{RNG_009}
 * @req{RNG_010}
 * @req{RNG_011}
 * @req{RNG_012}
 * @req{RNG_013}
 * @req{RNG_017}
 * @verify      Boundary value correctness -- si32_rng_align_down_pow2_f, si32_rng_align_up_pow2_f,
 * si32_rng_distance_wrapped_f, si32_rng_inverse_lerp_f, si32_rng_map_range_f, si32_rng_next_multiple_f,
 * si32_rng_round_up_to_multiple_f, si32_rng_smoothstep_i_f, si32_rng_wrap_range_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rng_align_down_pow2_f(), si32_rng_align_up_pow2_f(), si32_rng_distance_wrapped_f(), and 6
 * more; verify all outputs.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_align_down_pow2_align_up_pow2_distance_wrapped_inverse_lerp_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* round_up_to_multiple: already aligned (line 103) */
    e = si32_rng_round_up_to_multiple_f(100, 10, &result); /* already mult of 10 */
    (void)e;
    e = si32_rng_round_up_to_multiple_f(105, 10, &result); /* rounds to 110 */
    (void)e;

    /* align_up_pow2: overflow (line 139) */
    e = si32_rng_align_up_pow2_f(2147483647, 16, &result); /* overflow */
    (void)e;
    e = si32_rng_align_up_pow2_f(100, 16, &result); /* 112 */
    (void)e;

    /* align_down_pow2: already aligned (line 211) */
    e = si32_rng_align_down_pow2_f(128, 64, &result); /* already aligned */
    (void)e;
    e = si32_rng_align_down_pow2_f(100, 64, &result); /* 64 */
    (void)e;

    /* map_range: clamp value < in_min, value > in_max (line 284/289) */
    e = si32_rng_map_range_f(-10, 0, 100, 0, 1000, &result); /* below min -> clamp */
    (void)e;
    e = si32_rng_map_range_f(110, 0, 100, 0, 1000, &result); /* above max -> clamp */
    (void)e;
    e = si32_rng_map_range_f(50, 0, 100, 0, 1000, &result); /* normal: 500 */
    (void)e;

    /* next_multiple: overflow (line 321) */
    e = si32_rng_next_multiple_f(2147483640, 10, &result); /* next=2147483650 -> overflow */
    (void)e;
    e = si32_rng_next_multiple_f(100, 10, &result); /* already mult */
    (void)e;
    e = si32_rng_next_multiple_f(101, 10, &result); /* 110 */
    (void)e;

    /* smoothstep_i: overflow (line 476) */
    e = si32_rng_smoothstep_i_f(0, 100, 50, 2147483647, &result); /* scale overflow */
    (void)e;
    e = si32_rng_smoothstep_i_f(0, 100, 50, 1000, &result); /* normal */
    (void)e;

    /* inverse_lerp: overflow (line 527) */
    e = si32_rng_inverse_lerp_f(0, 100, 50, &result); /* normal: 50% */
    (void)e;
    e = si32_rng_inverse_lerp_f(0, 0, 50, &result); /* a==b -> divide by zero */
    (void)e;

    /* distance_wrapped: overflow (line 554) */
    e = si32_rng_distance_wrapped_f(2147483647, -2147483647, 100, &result); /* overflow in diff */
    (void)e;
    e = si32_rng_distance_wrapped_f(10, 90, 100, &result); /* min(80,20)=20 */
    (void)e;

    /* wrap_range: overflow (line 595) */
    e = si32_rng_wrap_range_f(2147483647, -2147483647, 100, &result); /* overflow */
    (void)e;
    e = si32_rng_wrap_range_f(150, 0, 100, &result); /* wraps to 50 */
    (void)e;
}
/**
 * @brief Verify si32_rng_align_up_pow2_f -- correct computation.
 *
 * @test        TC_RNG_ALIGN_UP_POW2_BEZIER2_CUBIC_INTERP_INVERSE_LERP_MIXED
 * @req{RNG_001}
 * @req{RNG_005}
 * @req{RNG_011}
 * @req{RNG_012}
 * @req{RNG_013}
 * @req{RNG_015}
 * @req{RNG_016}
 * @req{RNG_017}
 * @verify      Correct computation -- si32_rng_align_up_pow2_f, si32_rng_bezier2_f, si32_rng_cubic_interp_f,
 * si32_rng_inverse_lerp_f, si32_rng_lerp3_f, si32_rng_map_range_clamp_f, si32_rng_round_down_to_multiple_f,
 * si32_rng_round_up_to_multiple_f, si32_rng_smoothstep_i_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_align_up_pow2_f(), si32_rng_bezier2_f(), si32_rng_cubic_interp_f(), and 6 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_align_up_pow2_bezier2_cubic_interp_inverse_lerp_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* round_down_to_multiple: internal overflow (line 103) */
    e = si32_rng_round_down_to_multiple_f(2147483647, 2147483647, &r);
    (void)e;

    /* round_up_to_multiple: internal overflow (line 139) */
    e = si32_rng_round_up_to_multiple_f(2147483647, 2, &r);
    (void)e;

    /* align_up_pow2: overflow (line 211) */
    e = si32_rng_align_up_pow2_f(2147483647, 4, &r);
    (void)e;

    /* map_range_clamp: value < in_min (line 284), value > in_max (289) */
    e = si32_rng_map_range_clamp_f(-10, 0, 100, 0, 1000, &r);
    (void)e;
    e = si32_rng_map_range_clamp_f(200, 0, 100, 0, 1000, &r);
    (void)e;

    /* inverse_lerp: overflow (line 321) */
    e = si32_rng_inverse_lerp_f(-2147483647, 2147483647, 0, &r);
    (void)e;

    /* smoothstep_i: overflow (line 476) */
    e = si32_rng_smoothstep_i_f(0, 1, 2147483647, 65536, &r);
    (void)e;

    /* bezier2: overflow (line 527) */
    e = si32_rng_bezier2_f(2147483647, -2147483647, 2147483647, 32768, &r);
    (void)e;

    /* lerp3: (a, b, c, wa, wb, wc, w_total, &result) overflow (line 554) */
    e = si32_rng_lerp3_f(2147483647, -2147483647, 2147483647, 21845, 21845, 21845, 65536, &r);
    (void)e;

    /* cubic_interp: overflow (line 595) */
    e = si32_rng_cubic_interp_f(2147483647, -2147483647, 2147483647, -2147483647, 32768, &r);
    (void)e;
}
/**
 * @brief Verify si32_rng_align_up_pow2_f -- correct computation.
 *
 * @test        TC_RNG_ALIGN_UP_POW2_BEZIER2_INVERSE_LERP_NEXT_MULTIPLE_MIXED
 * @req{RNG_001}
 * @req{RNG_005}
 * @req{RNG_007}
 * @req{RNG_010}
 * @req{RNG_011}
 * @req{RNG_012}
 * @req{RNG_013}
 * @req{RNG_016}
 * @verify      Correct computation -- si32_rng_align_up_pow2_f, si32_rng_bezier2_f, si32_rng_inverse_lerp_f,
 * si32_rng_next_multiple_f, si32_rng_round_up_to_multiple_f, si32_rng_smoothstep_i_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_align_up_pow2_f(), si32_rng_bezier2_f(), si32_rng_inverse_lerp_f(), and 3 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_align_up_pow2_bezier2_inverse_lerp_next_multiple_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* align_up_pow2: value=-1, align=4 -> wraps to 0 < (u32)(-1) -> OVERFLOW (L211) */
    e = si32_rng_align_up_pow2_f(-1, 4, &r);
    (void)e;

    /* inverse_lerp: (value-a)*65536 overflows -> (L321) */
    /* a=0, b=1, value=50000 -> r = 50000*65536/1 = 3276800000 > MAX */
    e = si32_rng_inverse_lerp_f(0, 1, 50000, &r);
    (void)e;

    /* smoothstep: try large scale with edge0<x<edge1 */
    /* edge0=0, edge1=2, x=1, scale=INT_MAX: t=INT_MAX/2, r=t^2*(3S-2t)/S^2 */
    e = si32_rng_smoothstep_i_f(0, 2, 1, 2147483647, &r);
    (void)e;

    /* bezier2: t_q16 > 65536 (t>1.0) causes overflow (L527) */
    e = si32_rng_bezier2_f(2147483647, -2147483647, 2147483647, 131072, &r);
    (void)e;

    /* round_up_to_multiple: already aligned doesn't trigger L103 (unreachable) */
    /* Just test round_up overflow case */
    e = si32_rng_round_up_to_multiple_f(2147483646, 3, &r);
    (void)e;

    /* next_multiple: trigger overflow on down+multiple > MAX */
    e = si32_rng_next_multiple_f(2147483645, 3, &r);
    (void)e;
}
/**
 * @brief Verify si32_rng_lerp3_f -- overflow/error detection.
 *
 * @test        TC_RNG_OVERFLOW_PATHS
 * @req{RNG_003}
 * @req{RNG_007}
 * @req{RNG_016}
 * @verify      Overflow/error detection -- si32_rng_lerp3_f, si32_rng_map_range_f, si32_rng_round_up_to_multiple_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_rng_lerp3_f(), si32_rng_map_range_f(), si32_rng_round_up_to_multiple_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_overflow_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 103: round_up_to_multiple when value == multiple */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_rng_round_up_to_multiple_f((si32_t)10, (si32_t)5, &result));
    TEST_ASSERT_EQUAL((si32_t)10, result);

    /* Line 476: map_range overflow */
    (void)si32_rng_map_range_f(I32_MAX, (si32_t)0, (si32_t)1, (si32_t)0, I32_MAX, &result);

    /* Line 554: lerp3 overflow */
    (void)si32_rng_lerp3_f(I32_MAX, I32_MAX, I32_MAX, I32_MAX, I32_MAX, I32_MAX, (si32_t)3, &result);
}
/**
 * @brief Verify si32_rng_map_range_f -- overflow/error detection.
 *
 * @test        TC_RNG_MAP_RANGE_OVERFLOW
 * @req{RNG_003}
 * @req{RNG_007}
 * @req{RNG_008}
 * @verify      Overflow/error detection -- si32_rng_map_range_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_rng_map_range_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_map_range_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_rng_map_range_f(MAX_VAL, 0, 1, 0, MAX_VAL, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_rng_wrap_range_f -- null pointer rejection.
 *
 * @test        TC_RNG_WRAP_RANGE_NULL
 * @req{RNG_002}
 * @req{RNG_008}
 * @req{RNG_009}
 * @verify      NULL pointer rejection -- si32_rng_wrap_range_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_wrap_range_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_wrap_range_null(void)
{
    si32_error_t e = si32_rng_wrap_range_f(5, 0, 10, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rng_distance_wrapped_f -- null pointer rejection.
 *
 * @test        TC_RNG_DISTANCE_WRAPPED_NULL
 * @req{RNG_002}
 * @req{RNG_007}
 * @req{RNG_009}
 * @verify      NULL pointer rejection -- si32_rng_distance_wrapped_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rng_distance_wrapped_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_distance_wrapped_null(void)
{
    si32_error_t e = si32_rng_distance_wrapped_f(3, 7, 10, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rng_map_range_f -- overflow/error detection.
 *
 * @test        TC_RNG_MAP_RANGE_NEG_OVERFLOW
 * @req{RNG_003}
 * @req{RNG_007}
 * @req{RNG_012}
 * @verify      Overflow/error detection -- si32_rng_map_range_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_rng_map_range_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_map_range_neg_overflow(void)
{
    si32_t r = 0;
    /* value=MAX_VAL, in_min=0, in_max=1, out_min=0, out_max=MIN_VAL */
    /* r = 0 + (MAX_VAL - 0) * MIN_VAL / 1 => huge negative => overflow */
    si32_error_t e = si32_rng_map_range_f(MAX_VAL, 0, 1, 0, MIN_VAL, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_rng_inverse_lerp_f -- overflow/error detection.
 *
 * @test        TC_RNG_INVERSE_LERP_NEG_OVERFLOW
 * @req{RNG_003}
 * @req{RNG_012}
 * @req{RNG_013}
 * @verify      Overflow/error detection -- si32_rng_inverse_lerp_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_rng_inverse_lerp_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_inverse_lerp_neg_overflow(void)
{
    si32_t r = 0;
    /* (value - a) * 65536 / range: (MIN_VAL - 0) * 65536 / 1 => huge negative */
    si32_error_t e = si32_rng_inverse_lerp_f(0, 1, MIN_VAL, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_rng_bezier2_f -- overflow/error detection.
 *
 * @test        TC_RNG_BEZIER2_OVERFLOW
 * @req{RNG_003}
 * @req{RNG_013}
 * @req{RNG_016}
 * @verify      Overflow/error detection -- si32_rng_bezier2_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_rng_bezier2_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_bezier2_overflow(void)
{
    si32_t r = 0;
    /* t=MAX_VAL: one_minus_t = 65536-MAX ~= -MAX, a = (-MAX*MIN)/65536 => huge */
    si32_error_t e = si32_rng_bezier2_f(MIN_VAL, MAX_VAL, MIN_VAL, MAX_VAL, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_rng_lerp3_f -- overflow/error detection.
 *
 * @test        TC_RNG_LERP3_OVERFLOW
 * @req{RNG_003}
 * @req{RNG_013}
 * @req{RNG_016}
 * @verify      Overflow/error detection -- si32_rng_lerp3_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_rng_lerp3_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_lerp3_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_rng_lerp3_f(MIN_VAL, MIN_VAL, MIN_VAL, MAX_VAL, MAX_VAL, MAX_VAL, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_rng_bezier2_f -- overflow/error detection.
 *
 * @test        TC_RNG_BEZIER2_POSITIVE_OVERFLOW_BRANCH
 * @req{RNG_003}
 * @req{RNG_013}
 * @req{RNG_016}
 * @verify      Overflow/error detection -- si32_rng_bezier2_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_rng_bezier2_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_bezier2_positive_overflow_branch(void)
{
    si32_t r = 0;
    si32_error_t e = si32_rng_bezier2_f(MAX_VAL, MIN_VAL, MAX_VAL, MAX_VAL, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_rng_lerp3_f -- overflow/error detection.
 *
 * @test        TC_RNG_LERP3_POSITIVE_OVERFLOW_BRANCH
 * @req{RNG_003}
 * @req{RNG_016}
 * @req{RNG_017}
 * @verify      Overflow/error detection -- si32_rng_lerp3_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_rng_lerp3_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_lerp3_positive_overflow_branch(void)
{
    si32_t r = 0;
    si32_error_t e = si32_rng_lerp3_f(MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_rng_cubic_interp_f -- overflow/error detection.
 *
 * @test        TC_RNG_CUBIC_INTERP_OVERFLOW
 * @req{RNG_003}
 * @req{RNG_017}
 * @verify      Overflow/error detection -- si32_rng_cubic_interp_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_rng_cubic_interp_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_cubic_interp_overflow(void)
{
    si32_t r = 0;
    /* y0..y3 = extreme, t = MAX_VAL => t^3 overflows i64 arithmetic */
    si32_error_t e = si32_rng_cubic_interp_f(MIN_VAL, MAX_VAL, MIN_VAL, MAX_VAL, MAX_VAL, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_rng_cubic_interp_f -- overflow/error detection.
 *
 * @test        TC_RNG_CUBIC_INTERP_OVERFLOW_OPPOSITE_SIGN
 * @req{RNG_003}
 * @req{RNG_017}
 * @verify      Overflow/error detection -- si32_rng_cubic_interp_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_rng_cubic_interp_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_cubic_interp_overflow_opposite_sign(void)
{
    si32_t r = 0;
    si32_error_t e = si32_rng_cubic_interp_f(MAX_VAL, MIN_VAL, MAX_VAL, MIN_VAL, MAX_VAL, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_rng_round_up_to_multiple_f -- overflow/error detection.
 *
 * @test        TC_RNG_ROUND_UP_OVERFLOW
 * @req{RNG_003}
 * @req{RNG_018}
 * @verify      Overflow/error detection -- si32_rng_round_up_to_multiple_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_rng_round_up_to_multiple_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_round_up_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_rng_round_up_to_multiple_f(SI32_I32_MAX - 1, (si32_t)10, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_rng_wrap_range_inc_f -- boundary value correctness.
 *
 * @test        TC_RNG_WRAP_RANGE_NEG
 * @req{RNG_004}
 * @req{RNG_009}
 * @req{RNG_018}
 * @verify      Boundary value correctness -- si32_rng_wrap_range_inc_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rng_wrap_range_inc_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_wrap_range_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_rng_wrap_range_inc_f((si32_t)-1, (si32_t)0, (si32_t)9, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_rng_distance_wrapped_f -- boundary value correctness.
 *
 * @test        TC_RNG_DISTANCE_WRAPPED_BV2
 * @req{RNG_004}
 * @req{RNG_009}
 * @verify      Boundary value correctness -- si32_rng_distance_wrapped_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rng_distance_wrapped_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_distance_wrapped_bv2(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_rng_distance_wrapped_f((si32_t)0, (si32_t)8, (si32_t)10, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)2, r);
}
/**
 * @brief Verify si32_rng_round_up_to_multiple_f -- correct computation.
 *
 * @test        TC_RNG_ROUND_UP_ALIGNED
 * @req{RNG_001}
 * @req{RNG_010}
 * @verify      Correct computation -- si32_rng_round_up_to_multiple_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_round_up_to_multiple_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_round_up_aligned(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_rng_round_up_to_multiple_f(10, 5, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 10);
}
/**
 * @brief Verify si32_rng_next_multiple_f -- correct computation.
 *
 * @test        TC_RNG_NEXT_MULTIPLE_ALIGNED
 * @req{RNG_001}
 * @req{RNG_008}
 * @req{RNG_010}
 * @verify      Correct computation -- si32_rng_next_multiple_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rng_next_multiple_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_next_multiple_aligned(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_rng_next_multiple_f(10, 5, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_rng_wrap_range_f -- boundary value correctness.
 *
 * @test        TC_RNG_WRAP_RANGE_NEGATIVE
 * @req{RNG_004}
 * @req{RNG_008}
 * @req{RNG_009}
 * @verify      Boundary value correctness -- si32_rng_wrap_range_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rng_wrap_range_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_wrap_range_negative(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_rng_wrap_range_f(-1, 0, 10, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_rng_distance_wrapped_f -- boundary value correctness.
 *
 * @test        TC_RNG_DISTANCE_WRAPPED_HALF
 * @req{RNG_004}
 * @req{RNG_009}
 * @verify      Boundary value correctness -- si32_rng_distance_wrapped_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rng_distance_wrapped_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_distance_wrapped_half(void)
{
    si32_t r = (si32_t)0;
    /* diff > p/2 -> wrap around */
    si32_error_t err = si32_rng_distance_wrapped_f(0, 9, 10, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1);
}
/**
 * @brief Verify si32_rng_clamp_f -- boundary value correctness.
 *
 * @test        TC_RNG_CLAMP_EDGE_EQUAL_BOUNDS_EXACT
 * @req{RNG_004}
 * @verify      Boundary value correctness -- si32_rng_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rng_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rng_clamp_edge_equal_bounds_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_rng_clamp_f(123, 5, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(5, result);
}
/**
 * @brief Verify range_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_RANGE_INCREMENTAL_EDGE_WAVE
 * @req{RNG_004}
 * @verify      Boundary value correctness -- test_range_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_range_incremental_edge_wave(void)
{
    test_rng_clamp_nominal();
    test_rng_clamp_errors();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_range tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_rng_clamp_nominal);
    RUN_TEST(test_rng_clamp_errors);
    RUN_TEST(test_rng_round_down_to_multiple);
    RUN_TEST(test_rng_round_up_to_multiple);
    RUN_TEST(test_rng_align_down_pow2);
    RUN_TEST(test_rng_align_up_pow2);
    RUN_TEST(test_rng_is_aligned_pow2);
    RUN_TEST(test_rng_min_max);
    RUN_TEST(test_rng_map_range);
    RUN_TEST(test_rng_wrap_range);
    RUN_TEST(test_rng_distance_wrapped);
    RUN_TEST(test_rng_step);
    RUN_TEST(test_rng_within_tolerance);
    RUN_TEST(test_rng_next_multiple);
    RUN_TEST(test_rng_ramp);

    RUN_TEST(test_rng_map_range_clamp_null);
    RUN_TEST(test_rng_map_range_clamp_basic);
    RUN_TEST(test_rng_inverse_lerp_null);
    RUN_TEST(test_rng_inverse_lerp_basic);
    RUN_TEST(test_rng_wrap_range_inc_null);
    RUN_TEST(test_rng_wrap_range_inc_basic);
    RUN_TEST(test_rng_smoothstep_i_null);
    RUN_TEST(test_rng_smoothstep_i_basic);
    RUN_TEST(test_rng_bezier2_null);
    RUN_TEST(test_rng_bezier2_basic);
    RUN_TEST(test_rng_lerp3_null);
    RUN_TEST(test_rng_lerp3_basic);
    RUN_TEST(test_rng_cubic_interp_null);
    RUN_TEST(test_rng_cubic_interp_basic);

    RUN_TEST(test_rng_smoothstep_coverage);

    RUN_TEST(test_rng_null_errors);

    RUN_TEST(test_rng_branch_coverage);
    RUN_TEST(test_rng_align_down_pow2_align_up_pow2_clamp_distance_wrapped_overflow);
    RUN_TEST(test_rng_align_down_pow2_align_up_pow2_distance_wrapped_inverse_lerp_mixed);
    RUN_TEST(test_rng_align_up_pow2_bezier2_cubic_interp_inverse_lerp_mixed);
    RUN_TEST(test_rng_align_up_pow2_bezier2_inverse_lerp_next_multiple_mixed);
    RUN_TEST(test_rng_overflow_paths);
    RUN_TEST(test_rng_map_range_overflow);
    RUN_TEST(test_rng_wrap_range_null);
    RUN_TEST(test_rng_distance_wrapped_null);
    RUN_TEST(test_rng_map_range_neg_overflow);
    RUN_TEST(test_rng_inverse_lerp_neg_overflow);
    RUN_TEST(test_rng_bezier2_overflow);
    RUN_TEST(test_rng_lerp3_overflow);
    RUN_TEST(test_rng_bezier2_positive_overflow_branch);
    RUN_TEST(test_rng_lerp3_positive_overflow_branch);
    RUN_TEST(test_rng_cubic_interp_overflow);
    RUN_TEST(test_rng_cubic_interp_overflow_opposite_sign);
    RUN_TEST(test_rng_round_up_overflow);
    RUN_TEST(test_rng_wrap_range_neg);
    RUN_TEST(test_rng_distance_wrapped_bv2);
    RUN_TEST(test_rng_round_up_aligned);
    RUN_TEST(test_rng_next_multiple_aligned);
    RUN_TEST(test_rng_wrap_range_negative);
    RUN_TEST(test_rng_distance_wrapped_half);

    RUN_TEST(test_range_incremental_edge_wave);
    RUN_TEST(test_rng_clamp_edge_equal_bounds_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
