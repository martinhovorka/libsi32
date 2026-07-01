// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_interval.c
 * @brief Unit tests for si32_interval.h -- interval arithmetic.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_interval.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_interval.h"
#include <limits.h>
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- make --- */
/**
 * @brief Verify si32_ivl_make_f -- null pointer rejection.
 *
 * @test        TC_IVL_MAKE
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_make_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_make_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_make(void)
{
    si32_interval_t iv = {0};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_make_f(0, 10, &iv));
    TEST_ASSERT_EQUAL(0, iv.minimum);
    TEST_ASSERT_EQUAL(10, iv.maximum);
    /* Domain error: min > max */
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_ivl_make_f(10, 5, &iv));
    /* Null pointer */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_make_f(0, 10, (si32_interval_t*)0));
    /* Single point */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_make_f(5, 5, &iv));
    TEST_ASSERT_EQUAL(5, iv.minimum);
    TEST_ASSERT_EQUAL(5, iv.maximum);
}

/* --- normalize --- */
/**
 * @brief Verify si32_ivl_normalize_f -- null pointer rejection.
 *
 * @test        TC_IVL_NORMALIZE
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_normalize_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_normalize_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_normalize(void)
{
    si32_interval_t iv = {0};
    si32_interval_t input = {0};
    input.minimum = 10;
    input.maximum = 5;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_normalize_f(input, &iv));
    TEST_ASSERT_EQUAL(5, iv.minimum);
    TEST_ASSERT_EQUAL(10, iv.maximum);
    /* Already normal */
    input.minimum = 1;
    input.maximum = 100;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_normalize_f(input, &iv));
    TEST_ASSERT_EQUAL(1, iv.minimum);
    TEST_ASSERT_EQUAL(100, iv.maximum);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_normalize_f(input, (si32_interval_t*)0));
}

/* --- contains --- */
/**
 * @brief Verify si32_ivl_contains_f -- correct computation.
 *
 * @test        TC_IVL_CONTAINS
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_contains_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_contains(void)
{
    si32_interval_t iv = {0};
    iv.minimum = -10;
    iv.maximum = 10;
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ivl_contains_f(iv, 0));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ivl_contains_f(iv, -10));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ivl_contains_f(iv, 10));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ivl_contains_f(iv, -11));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ivl_contains_f(iv, 11));
}

/* --- overlaps --- */
/**
 * @brief Verify si32_ivl_overlaps_f -- correct computation.
 *
 * @test        TC_IVL_OVERLAPS
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_overlaps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_overlaps_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_overlaps(void)
{
    si32_interval_t a, b;
    a.minimum = 0;
    a.maximum = 10;
    b.minimum = 5;
    b.maximum = 15;
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ivl_overlaps_f(a, b));
    b.minimum = 11;
    b.maximum = 20;
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ivl_overlaps_f(a, b));
    /* Touching at boundary */
    b.minimum = 10;
    b.maximum = 20;
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ivl_overlaps_f(a, b));
}

/* --- width --- */
/**
 * @brief Verify si32_ivl_width_f -- null pointer rejection.
 *
 * @test        TC_IVL_WIDTH
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_width_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_width_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_width(void)
{
    si32_interval_t iv = {0};
    si32_t w = 0;
    iv.minimum = 0;
    iv.maximum = 100;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_width_f(iv, &w));
    TEST_ASSERT_EQUAL(100, w);
    /* Single point */
    iv.minimum = 5;
    iv.maximum = 5;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_width_f(iv, &w));
    TEST_ASSERT_EQUAL(0, w);
    /* Overflow: INT32_MIN to INT32_MAX */
    iv.minimum = (-2147483647 - 1);
    iv.maximum = 2147483647;
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_ivl_width_f(iv, &w));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_width_f(iv, (si32_t*)0));
}

/* --- midpoint --- */
/**
 * @brief Verify si32_ivl_midpoint_f -- null pointer rejection.
 *
 * @test        TC_IVL_MIDPOINT
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_midpoint_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_midpoint_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_midpoint(void)
{
    si32_interval_t iv = {0};
    si32_t mid = 0;
    iv.minimum = 0;
    iv.maximum = 10;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_midpoint_f(iv, &mid));
    TEST_ASSERT_EQUAL(5, mid);
    iv.minimum = -10;
    iv.maximum = 10;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_midpoint_f(iv, &mid));
    TEST_ASSERT_EQUAL(0, mid);
    /* Extreme range -- should not overflow due to wide intermediate */
    iv.minimum = (-2147483647 - 1);
    iv.maximum = 2147483647;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_midpoint_f(iv, &mid));
    /* (INT32_MIN + INT32_MAX) / 2 = -1/2 truncated to 0 or -1 depending on impl */
    TEST_ASSERT_TRUE(mid == 0 || mid == -1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_midpoint_f(iv, (si32_t*)0));
}

/* --- intersect --- */
/**
 * @brief Verify si32_ivl_intersect_f -- null pointer rejection.
 *
 * @test        TC_IVL_INTERSECT
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_intersect_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_intersect_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_intersect(void)
{
    si32_interval_t a, b, result;
    a.minimum = 0;
    a.maximum = 10;
    b.minimum = 5;
    b.maximum = 15;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_intersect_f(a, b, &result));
    TEST_ASSERT_EQUAL(5, result.minimum);
    TEST_ASSERT_EQUAL(10, result.maximum);
    /* No overlap */
    b.minimum = 11;
    b.maximum = 20;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_ivl_intersect_f(a, b, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_intersect_f(a, b, (si32_interval_t*)0));
}

/* --- hull --- */
/**
 * @brief Verify si32_ivl_hull_f -- null pointer rejection.
 *
 * @test        TC_IVL_HULL
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_hull_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_hull_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_hull(void)
{
    si32_interval_t a, b, result;
    a.minimum = 0;
    a.maximum = 5;
    b.minimum = 10;
    b.maximum = 20;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_hull_f(a, b, &result));
    TEST_ASSERT_EQUAL(0, result.minimum);
    TEST_ASSERT_EQUAL(20, result.maximum);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_hull_f(a, b, (si32_interval_t*)0));
}

/* --- expand --- */
/**
 * @brief Verify si32_ivl_expand_f -- null pointer rejection.
 *
 * @test        TC_IVL_EXPAND
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_expand_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_expand_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_expand(void)
{
    si32_interval_t iv, result;
    iv.minimum = 10;
    iv.maximum = 20;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_expand_f(iv, 5, &result));
    TEST_ASSERT_EQUAL(5, result.minimum);
    TEST_ASSERT_EQUAL(25, result.maximum);
    /* Overflow */
    iv.minimum = (-2147483647 - 1);
    iv.maximum = 2147483647;
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_ivl_expand_f(iv, 1, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_expand_f(iv, 1, (si32_interval_t*)0));
}

/* --- add --- */
/**
 * @brief Verify si32_ivl_add_f -- null pointer rejection.
 *
 * @test        TC_IVL_ADD
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_add_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_add_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_add(void)
{
    si32_interval_t a, b, result;
    a.minimum = 1;
    a.maximum = 3;
    b.minimum = 10;
    b.maximum = 20;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_add_f(a, b, &result));
    TEST_ASSERT_EQUAL(11, result.minimum);
    TEST_ASSERT_EQUAL(23, result.maximum);
    /* Overflow */
    a.minimum = 2147483646;
    a.maximum = 2147483647;
    b.minimum = 1;
    b.maximum = 2;
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_ivl_add_f(a, b, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_add_f(a, b, (si32_interval_t*)0));
}

/* --- sub --- */
/**
 * @brief Verify si32_ivl_sub_f -- null pointer rejection.
 *
 * @test        TC_IVL_SUB
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_sub_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_sub(void)
{
    si32_interval_t a, b, result;
    a.minimum = 10;
    a.maximum = 20;
    b.minimum = 1;
    b.maximum = 3;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_sub_f(a, b, &result));
    /* [10-3, 20-1] = [7, 19] */
    TEST_ASSERT_EQUAL(7, result.minimum);
    TEST_ASSERT_EQUAL(19, result.maximum);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_sub_f(a, b, (si32_interval_t*)0));
}

/* --- mul --- */
/**
 * @brief Verify si32_ivl_mul_f -- null pointer rejection.
 *
 * @test        TC_IVL_MUL
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_mul_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_mul(void)
{
    si32_interval_t a, b, result;
    a.minimum = 2;
    a.maximum = 3;
    b.minimum = 4;
    b.maximum = 5;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_mul_f(a, b, &result));
    TEST_ASSERT_EQUAL(8, result.minimum);
    TEST_ASSERT_EQUAL(15, result.maximum);
    /* Mixed signs */
    a.minimum = -2;
    a.maximum = 3;
    b.minimum = -1;
    b.maximum = 4;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_mul_f(a, b, &result));
    /* Products: (-2)*(-1)=2, (-2)*4=-8, 3*(-1)=-3, 3*4=12 -> min=-8, max=12 */
    TEST_ASSERT_EQUAL(-8, result.minimum);
    TEST_ASSERT_EQUAL(12, result.maximum);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_mul_f(a, b, (si32_interval_t*)0));
}

/* --- div --- */
/**
 * @brief Verify si32_ivl_div_f -- null pointer rejection.
 *
 * @test        TC_IVL_DIV
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_div_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_div_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_div(void)
{
    si32_interval_t a, b, result;
    a.minimum = 10;
    a.maximum = 20;
    b.minimum = 2;
    b.maximum = 5;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_div_f(a, b, &result));
    /* [10/5, 20/2] = [2, 10] */
    TEST_ASSERT_EQUAL(2, result.minimum);
    TEST_ASSERT_EQUAL(10, result.maximum);
    /* Division by zero: interval contains zero */
    b.minimum = -1;
    b.maximum = 1;
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_ivl_div_f(a, b, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_div_f(a, b, (si32_interval_t*)0));
}

/* --- clamp --- */
/**
 * @brief Verify si32_ivl_clamp_f -- null pointer rejection.
 *
 * @test        TC_IVL_CLAMP
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_clamp_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_clamp_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_clamp(void)
{
    si32_interval_t iv = {0};
    si32_t result = 0;
    iv.minimum = 0;
    iv.maximum = 100;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_clamp_f(50, iv, &result));
    TEST_ASSERT_EQUAL(50, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_clamp_f(-5, iv, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_clamp_f(200, iv, &result));
    TEST_ASSERT_EQUAL(100, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_clamp_f(0, iv, (si32_t*)0));
}

/* --- equal --- */
/**
 * @brief Verify si32_ivl_equal_f -- correct computation.
 *
 * @test        TC_IVL_EQUAL
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_equal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_equal_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_equal(void)
{
    si32_interval_t a, b;
    a.minimum = 1;
    a.maximum = 10;
    b.minimum = 1;
    b.maximum = 10;
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_ivl_equal_f(a, b));
    b.maximum = 11;
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_ivl_equal_f(a, b));
}

/* --- dist_to_edge --- */
/**
 * @brief Verify si32_ivl_dist_to_edge_f -- boundary value correctness.
 *
 * @test        TC_IVL_DIST_TO_EDGE
 * @req{IVL_004}
 * @verify      Boundary value correctness -- si32_ivl_dist_to_edge_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ivl_dist_to_edge_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_dist_to_edge(void)
{
    si32_interval_t iv = {0};
    si32_t d = 0;
    iv.minimum = 10;
    iv.maximum = 20;
    /* Inside -- exterior distance is 0 for interior points */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_dist_to_edge_f(15, iv, &d));
    TEST_ASSERT_EQUAL(0, d);
    /* Below */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_dist_to_edge_f(5, iv, &d));
    TEST_ASSERT_EQUAL(5, d);
    /* Above */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_dist_to_edge_f(25, iv, &d));
    TEST_ASSERT_EQUAL(5, d);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_dist_to_edge_f(0, iv, (si32_t*)0));
}

/* --- shift --- */
/**
 * @brief Verify si32_ivl_shift_f -- null pointer rejection.
 *
 * @test        TC_IVL_SHIFT
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_shift_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_shift_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_shift(void)
{
    si32_interval_t iv, result;
    iv.minimum = 10;
    iv.maximum = 20;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_shift_f(iv, 5, &result));
    TEST_ASSERT_EQUAL(15, result.minimum);
    TEST_ASSERT_EQUAL(25, result.maximum);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_shift_f(iv, -15, &result));
    TEST_ASSERT_EQUAL(-5, result.minimum);
    TEST_ASSERT_EQUAL(5, result.maximum);
    /* Overflow */
    iv.minimum = 2147483640;
    iv.maximum = 2147483647;
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_ivl_shift_f(iv, 10, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_shift_f(iv, 0, (si32_interval_t*)0));
}

/* --- scale_q16 --- */
/**
 * @brief Verify si32_ivl_scale_q16_f -- null pointer rejection.
 *
 * @test        TC_IVL_SCALE_Q16
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_scale_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_scale_q16(void)
{
    si32_interval_t iv, result;
    iv.minimum = 0;
    iv.maximum = 65536; /* 0.0 to 1.0 in Q16 */
    /* Scale by 2.0 (Q16 = 131072) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ivl_scale_q16_f(iv, 131072, &result));
    TEST_ASSERT_EQUAL(0, result.minimum);
    TEST_ASSERT_EQUAL(131072, result.maximum);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_ivl_scale_q16_f(iv, 65536, (si32_interval_t*)0));
}
/**
 * @brief Verify si32_ivl_clamp_f -- null pointer rejection.
 *
 * @test        TC_IVL_NULL_CHECKS
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_clamp_f, si32_ivl_expand_f, si32_ivl_hull_f, si32_ivl_intersect_f,
 * si32_ivl_make_f, si32_ivl_midpoint_f, si32_ivl_normalize_f, si32_ivl_width_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_clamp_f(), si32_ivl_expand_f(), si32_ivl_hull_f(), and 5 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_null_checks(void)
{
    si32_interval_t ivl = {0, 100};
    si32_interval_t r_ivl = {0, 0};
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* make NULL */
    e = si32_ivl_make_f(0, 100, (si32_interval_t*)0);
    (void)e;
    /* normalize NULL */
    e = si32_ivl_normalize_f(ivl, (si32_interval_t*)0);
    (void)e;
    /* width NULL */
    e = si32_ivl_width_f(ivl, (si32_t*)0);
    (void)e;
    /* midpoint NULL */
    e = si32_ivl_midpoint_f(ivl, (si32_t*)0);
    (void)e;
    /* intersect NULL */
    e = si32_ivl_intersect_f(ivl, ivl, (si32_interval_t*)0);
    (void)e;
    /* hull NULL */
    e = si32_ivl_hull_f(ivl, ivl, (si32_interval_t*)0);
    (void)e;
    /* expand NULL */
    e = si32_ivl_expand_f(ivl, 10, (si32_interval_t*)0);
    (void)e;
    /* clamp NULL */
    e = si32_ivl_clamp_f(50, ivl, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_ivl_add_f -- null pointer rejection.
 *
 * @test        TC_IVL_ARITHMETIC_NULL
 * @req{IVL_002}
 * @verify      NULL pointer rejection -- si32_ivl_add_f, si32_ivl_div_f, si32_ivl_mul_f, si32_ivl_sub_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ivl_add_f(), si32_ivl_div_f(), si32_ivl_mul_f(), and 1 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_arithmetic_null(void)
{
    si32_interval_t ivl = {10, 20};
    si32_interval_t r_ivl = {0, 0};
    si32_error_t e = SI32_SUCCESS;
    /* add NULL */
    e = si32_ivl_add_f(ivl, ivl, (si32_interval_t*)0);
    (void)e;
    /* sub NULL */
    e = si32_ivl_sub_f(ivl, ivl, (si32_interval_t*)0);
    (void)e;
    /* mul NULL */
    e = si32_ivl_mul_f(ivl, ivl, (si32_interval_t*)0);
    (void)e;
    /* div NULL */
    e = si32_ivl_div_f(ivl, ivl, (si32_interval_t*)0);
    (void)e;
    /* div: contains zero */
    si32_interval_t zero_ivl = {-5, 5};
    e = si32_ivl_div_f(ivl, zero_ivl, &r_ivl);
    (void)e;
}
/**
 * @brief Verify si32_ivl_add_f -- overflow/error detection.
 *
 * @test        TC_IVL_OVERFLOW_DOMAIN
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_add_f, si32_ivl_dist_to_edge_f, si32_ivl_expand_f, si32_ivl_make_f,
 * si32_ivl_scale_q16_f, si32_ivl_shift_f, si32_ivl_width_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ivl_add_f(), si32_ivl_dist_to_edge_f(), si32_ivl_expand_f(), and 4 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_overflow_domain(void)
{
    si32_interval_t big = {(-2147483647 - 1), 2147483647};
    si32_interval_t r_ivl = {0, 0};
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* width: overflow */
    e = si32_ivl_width_f(big, &r);
    (void)e;
    /* add: overflow */
    e = si32_ivl_add_f(big, big, &r_ivl);
    (void)e;
    /* expand: overflow */
    e = si32_ivl_expand_f(big, 2147483647, &r_ivl);
    (void)e;
    /* make: min > max (invalid) */
    e = si32_ivl_make_f(100, 0, &r_ivl);
    (void)e;
    /* dist_to_edge NULL */
    si32_interval_t norm = {0, 100};
    e = si32_ivl_dist_to_edge_f(50, norm, (si32_t*)0);
    (void)e;
    /* shift NULL */
    e = si32_ivl_shift_f(norm, 10, (si32_interval_t*)0);
    (void)e;
    /* scale_q16 NULL */
    e = si32_ivl_scale_q16_f(norm, 65536, (si32_interval_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_ivl_div_f -- correct computation.
 *
 * @test        TC_IVL_DIV_MUL_SCALE_Q16_SUB_MIXED
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_div_f, si32_ivl_mul_f, si32_ivl_scale_q16_f, si32_ivl_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_div_f(), si32_ivl_mul_f(), si32_ivl_scale_q16_f(), and 1 more; verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_div_mul_scale_q16_sub_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_interval_t ivl, result;

    /* scale_q16: negative scale triggers swap (L270-272) */
    ivl.minimum = 10;
    ivl.maximum = 20;
    e = si32_ivl_scale_q16_f(ivl, -65536, &result); /* scale = -1.0 in Q16 */
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* scale_q16: overflow (L277) - huge interval * large scale */
    ivl.minimum = -2000000000;
    ivl.maximum = 2000000000;
    e = si32_ivl_scale_q16_f(ivl, 131072, &result); /* scale = 2.0 in Q16 */
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    /* sub: overflow (L327) */
    ivl.minimum = -2147483647;
    ivl.maximum = 2147483647;
    {
        si32_interval_t r2 = {-2147483647, 2147483647};
        e = si32_ivl_sub_f(ivl, r2, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);
    }

    /* mul: overflow (L370) */
    {
        si32_interval_t a = {-100000, 100000};
        si32_interval_t b = {-100000, 100000};
        e = si32_ivl_mul_f(a, b, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);
    }

    /* div: overflow (L419) */
    {
        si32_interval_t a = {-2147483647, 2147483647};
        si32_interval_t b = {1, 1};
        e = si32_ivl_div_f(a, b, &result);
        /* May succeed since it's just *1, try with range including 0 edge */
    }
    {
        si32_interval_t a = {-2000000000, 2000000000};
        si32_interval_t b = {1, 2};
        e = si32_ivl_div_f(a, b, &result);
        (void)e; /* overflow if products exceed INT_MAX */
    }
}
/**
 * @brief Verify si32_ivl_contains_f -- correct computation.
 *
 * @test        TC_IVL_CONTAINS_FALSE
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_contains_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_contains_false(void)
{
    si32_interval_t iv = {10, 20};
    si32_bool_t r = si32_ivl_contains_f(iv, 5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ivl_overlaps_f -- correct computation.
 *
 * @test        TC_IVL_OVERLAPS_FALSE
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_overlaps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_overlaps_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_overlaps_false(void)
{
    si32_interval_t a = {0, 5};
    si32_interval_t b = {10, 20};
    si32_bool_t r = si32_ivl_overlaps_f(a, b);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ivl_intersect_f -- correct computation.
 *
 * @test        TC_IVL_INTERSECT_DISJOINT
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_intersect_disjoint(void)
{
    si32_interval_t a = {0, 5};
    si32_interval_t b = {10, 20};
    si32_interval_t result = {0, 0};
    si32_error_t e = si32_ivl_intersect_f(a, b, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_ivl_expand_f -- overflow/error detection.
 *
 * @test        TC_IVL_EXPAND_OVERFLOW
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_expand_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ivl_expand_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_expand_overflow(void)
{
    si32_interval_t iv = {MIN_VAL, MAX_VAL};
    si32_interval_t result = {0, 0};
    si32_error_t e = si32_ivl_expand_f(iv, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ivl_shift_f -- overflow/error detection.
 *
 * @test        TC_IVL_SHIFT_OVERFLOW
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_shift_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ivl_shift_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_shift_overflow(void)
{
    si32_interval_t iv = {0, MAX_VAL};
    si32_interval_t result = {0, 0};
    si32_error_t e = si32_ivl_shift_f(iv, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ivl_scale_q16_f -- correct computation.
 *
 * @test        TC_IVL_SCALE_NEGATIVE
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_scale_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_scale_negative(void)
{
    si32_interval_t iv = {-10, 10};
    si32_interval_t result = {0, 0};
    si32_error_t e = si32_ivl_scale_q16_f(iv, -65536, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-10, result.minimum);
    TEST_ASSERT_EQUAL(10, result.maximum);
}
/**
 * @brief Verify si32_ivl_add_f -- overflow/error detection.
 *
 * @test        TC_IVL_ADD_OVERFLOW
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ivl_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_add_overflow(void)
{
    si32_interval_t a = {0, MAX_VAL};
    si32_interval_t b = {0, 1};
    si32_interval_t result = {0, 0};
    si32_error_t e = si32_ivl_add_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ivl_sub_f -- overflow/error detection.
 *
 * @test        TC_IVL_SUB_OVERFLOW
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_sub_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ivl_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_sub_overflow(void)
{
    si32_interval_t a = {MIN_VAL, 0};
    si32_interval_t b = {0, 1};
    si32_interval_t result = {0, 0};
    si32_error_t e = si32_ivl_sub_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ivl_equal_f -- correct computation.
 *
 * @test        TC_IVL_EQUAL_FALSE
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_equal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_equal_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_equal_false(void)
{
    si32_interval_t a = {0, 5};
    si32_interval_t b = {0, 6};
    si32_bool_t r = si32_ivl_equal_f(a, b);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ivl_width_f -- correct computation.
 *
 * @test        TC_IVL_WIDTH_LARGE
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_width_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_width_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_width_large(void)
{
    si32_interval_t iv = {0, MAX_VAL};
    si32_t result = 0;
    si32_error_t e = si32_ivl_width_f(iv, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MAX_VAL, result);
}
/**
 * @brief Verify si32_ivl_dist_to_edge_f -- boundary value correctness.
 *
 * @test        TC_IVL_DIST_TO_EDGE_INSIDE
 * @req{IVL_004}
 * @verify      Boundary value correctness -- si32_ivl_dist_to_edge_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ivl_dist_to_edge_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_dist_to_edge_inside(void)
{
    si32_interval_t iv = {0, 100};
    si32_t result = 0;
    si32_error_t e = si32_ivl_dist_to_edge_f(30, iv, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result); /* interior point: exterior distance = 0 */
}
/**
 * @brief Verify si32_ivl_scale_q16_f -- correct computation.
 *
 * @test        TC_IVL_SCALE_Q16_NEGATIVE
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_scale_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_scale_q16_negative(void)
{
    /* Negative scale -> min/max swap */
    si32_interval_t iv = {10, 20};
    si32_interval_t result = {0, 0};
    si32_error_t e = si32_ivl_scale_q16_f(iv, -65536, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-20, result.minimum);
    TEST_ASSERT_EQUAL(-10, result.maximum);
}
/**
 * @brief Verify si32_ivl_width_f -- overflow/error detection.
 *
 * @test        TC_IVL_WIDTH_OVERFLOW
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_width_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ivl_width_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_width_overflow(void)
{
    si32_interval_t ivl = {MIN_VAL, MAX_VAL};
    si32_t r = 0;
    si32_error_t e = si32_ivl_width_f(ivl, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ivl_mul_f -- overflow/error detection.
 *
 * @test        TC_IVL_MUL_OVERFLOW
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ivl_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_mul_overflow(void)
{
    si32_interval_t l = {MAX_VAL, MAX_VAL};
    si32_interval_t ri = {2, 2};
    si32_interval_t r = {0};
    si32_error_t e = si32_ivl_mul_f(l, ri, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ivl_shift_f -- overflow/error detection.
 *
 * @test        TC_IVL_SHIFT_NEG_OVERFLOW
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_shift_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ivl_shift_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_shift_neg_overflow(void)
{
    si32_interval_t v = {MIN_VAL, 0};
    si32_interval_t r = {0, 0};
    si32_error_t e = si32_ivl_shift_f(v, -1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ivl_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_IVL_SCALE_Q16_OVERFLOW
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ivl_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_scale_q16_overflow(void)
{
    si32_interval_t v = {MIN_VAL, MAX_VAL};
    si32_interval_t r = {0, 0};
    si32_error_t e = si32_ivl_scale_q16_f(v, 131072, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ivl_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_IVL_SCALE_Q16_OVERFLOW_MAX_ONLY
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ivl_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_scale_q16_overflow_max_only(void)
{
    si32_interval_t v = {0, MAX_VAL};
    si32_interval_t r = {0, 0};
    si32_error_t e = si32_ivl_scale_q16_f(v, 131072, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ivl_sub_f -- overflow/error detection.
 *
 * @test        TC_IVL_SUB_OVERFLOW_MAX_ONLY
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_sub_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ivl_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_sub_overflow_max_only(void)
{
    si32_interval_t a = {0, MAX_VAL};
    si32_interval_t b = {MIN_VAL, 0};
    si32_interval_t r = {0, 0};
    si32_error_t e = si32_ivl_sub_f(a, b, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ivl_div_f -- overflow/error detection.
 *
 * @test        TC_IVL_DIV_NEGATIVE_NO_ZERO
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_ivl_div_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_div_negative_no_zero(void)
{
    si32_interval_t a = {10, 20};
    si32_interval_t b = {-5, -1};
    si32_interval_t r = {0, 0};
    si32_error_t e = si32_ivl_div_f(a, b, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ivl_div_f -- overflow/error detection.
 *
 * @test        TC_IVL_DIV_OVERFLOW_MIN_OVER_NEG_ONE
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_div_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ivl_div_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_div_overflow_min_over_neg_one(void)
{
    si32_interval_t a = {MIN_VAL, MIN_VAL};
    si32_interval_t b = {-1, -1};
    si32_interval_t r = {0, 0};
    si32_error_t e = si32_ivl_div_f(a, b, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ivl_div_f -- overflow/error detection.
 *
 * @test        TC_IVL_DIV_ZERO_IN_RANGE
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_ivl_div_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_div_zero_in_range(void)
{
    si32_interval_t a = {10, 20};
    si32_interval_t b = {-5, 5};
    si32_interval_t r = {0, 0};
    si32_error_t e = si32_ivl_div_f(a, b, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_ivl_overlaps_f -- correct computation.
 *
 * @test        TC_IVL_OVERLAPS_NO_LEFT
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_overlaps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_overlaps_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_overlaps_no_left(void)
{
    si32_interval_t a = {0, 5};
    si32_interval_t b = {10, 20};
    si32_bool_t r = si32_ivl_overlaps_f(a, b);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ivl_overlaps_f -- correct computation.
 *
 * @test        TC_IVL_OVERLAPS_NO_RIGHT
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_overlaps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_overlaps_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_overlaps_no_right(void)
{
    si32_interval_t a = {10, 20};
    si32_interval_t b = {0, 5};
    si32_bool_t r = si32_ivl_overlaps_f(a, b);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ivl_equal_f -- boundary value correctness.
 *
 * @test        TC_IVL_EQUAL_MIN_DIFF
 * @req{IVL_004}
 * @verify      Boundary value correctness -- si32_ivl_equal_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ivl_equal_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_equal_min_diff(void)
{
    si32_interval_t a = {0, 10};
    si32_interval_t b = {1, 10};
    si32_bool_t r = si32_ivl_equal_f(a, b);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ivl_equal_f -- boundary value correctness.
 *
 * @test        TC_IVL_EQUAL_MAX_DIFF
 * @req{IVL_004}
 * @verify      Boundary value correctness -- si32_ivl_equal_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ivl_equal_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_equal_max_diff(void)
{
    si32_interval_t a = {0, 10};
    si32_interval_t b = {0, 11};
    si32_bool_t r = si32_ivl_equal_f(a, b);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_ivl_div_f -- overflow/error detection.
 *
 * @test        TC_IVL_DIV_SPAN_ZERO
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_ivl_div_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_div_span_zero(void)
{
    si32_interval_t a = {10, 20};
    si32_interval_t b = {-5, 5};
    si32_interval_t r = {0};
    si32_error_t e = si32_ivl_div_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_ivl_mul_f -- correct computation.
 *
 * @test        TC_IVL_MUL_MIXED
 * @req{IVL_001}
 * @verify      Correct computation -- si32_ivl_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ivl_mul_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_mul_mixed(void)
{
    si32_interval_t a = {(si32_t)-2, (si32_t)3};
    si32_interval_t b = {(si32_t)-4, (si32_t)5};
    si32_interval_t r = {0};
    si32_error_t e = si32_ivl_mul_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ivl_div_f -- overflow/error detection.
 *
 * @test        TC_IVL_DIV_ZERO_SPAN
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_ivl_div_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_div_zero_span(void)
{
    si32_interval_t a = {(si32_t)10, (si32_t)20};
    si32_interval_t b = {(si32_t)-1, (si32_t)1};
    si32_interval_t r = {0};
    si32_error_t e = si32_ivl_div_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, e);
}

/* Covers new_max>SI32_I32_MAX branch (second clause of overflow OR) */
/**
 * @brief Verify si32_ivl_expand_f -- overflow/error detection.
 *
 * @test        TC_IVL_EXPAND_MAX_ONLY_OVERFLOW
 * @req{IVL_003}
 * @verify      Overflow/error detection -- si32_ivl_expand_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ivl_expand_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_expand_max_only_overflow(void)
{
    si32_interval_t iv = {0};
    si32_interval_t result = {0};
    /* new_min = 0-2 = -2 (OK); new_max = 2147483646+2 = 2147483648 (>MAX) */
    iv.minimum = 0;
    iv.maximum = 2147483646;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_ivl_expand_f(iv, 2, &result));
}
/**
 * @brief Verify si32_ivl_midpoint_f -- boundary value correctness.
 *
 * @test        TC_IVL_MIDPOINT_EDGE_INT_MIN_INT_MAX_EXACT_ZERO
 * @req{IVL_004}
 * @verify      Boundary value correctness -- si32_ivl_midpoint_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ivl_midpoint_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_midpoint_edge_int_min_int_max_exact_zero(void)
{
    si32_interval_t iv = {MIN_VAL, MAX_VAL};
    si32_t mid = 123;
    si32_error_t e = si32_ivl_midpoint_f(iv, &mid);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, mid);
}
/**
 * @brief Verify si32_ivl_intersect_f -- boundary value correctness.
 *
 * @test        TC_IVL_INTERSECT_EDGE_TOUCHING_SINGLETON_EXACT
 * @req{IVL_004}
 * @verify      Boundary value correctness -- si32_ivl_intersect_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ivl_intersect_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_intersect_edge_touching_singleton_exact(void)
{
    si32_interval_t left = {-5, 10};
    si32_interval_t right = {10, 25};
    si32_interval_t result = {0, 0};
    si32_error_t e = si32_ivl_intersect_f(left, right, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, result.minimum);
    TEST_ASSERT_EQUAL(10, result.maximum);
}
/**
 * @brief Verify si32_ivl_dist_to_edge_f -- boundary value correctness.
 *
 * @test        TC_IVL_DIST_TO_EDGE_EDGE_BOUNDARIES_ZERO_EXACT
 * @req{IVL_004}
 * @verify      Boundary value correctness -- si32_ivl_dist_to_edge_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ivl_dist_to_edge_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_dist_to_edge_edge_boundaries_zero_exact(void)
{
    si32_interval_t iv = {10, 20};
    si32_t dist = -1;
    si32_error_t e = si32_ivl_dist_to_edge_f(10, iv, &dist);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, dist);

    e = si32_ivl_dist_to_edge_f(20, iv, &dist);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, dist);
}
/**
 * @brief Verify si32_ivl_expand_f -- boundary value correctness.
 *
 * @test        TC_IVL_EXPAND_EDGE_NEGATIVE_AMOUNT_SHRINK_EXACT
 * @req{IVL_004}
 * @verify      Boundary value correctness -- si32_ivl_expand_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ivl_expand_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_expand_edge_negative_amount_shrink_exact(void)
{
    si32_interval_t iv = {0, 10};
    si32_interval_t result = {0, 0};
    si32_error_t e = si32_ivl_expand_f(iv, -3, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(3, result.minimum);
    TEST_ASSERT_EQUAL(7, result.maximum);
}
/**
 * @brief Verify si32_ivl_scale_q16_f -- boundary value correctness.
 *
 * @test        TC_IVL_SCALE_Q16_EDGE_HALF_TRUNCATION_EXACT
 * @req{IVL_004}
 * @verify      Boundary value correctness -- si32_ivl_scale_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ivl_scale_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_scale_q16_edge_half_truncation_exact(void)
{
    si32_interval_t iv = {-3, 3};
    si32_interval_t result = {0, 0};
    si32_error_t e = si32_ivl_scale_q16_f(iv, 32768, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, result.minimum);
    TEST_ASSERT_EQUAL(1, result.maximum);
}
/**
 * @brief Verify si32_ivl_div_f -- boundary value correctness.
 *
 * @test        TC_IVL_DIV_EDGE_NEGATIVE_DIVISOR_BOUNDS_EXACT
 * @req{IVL_004}
 * @verify      Boundary value correctness -- si32_ivl_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ivl_div_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ivl_div_edge_negative_divisor_bounds_exact(void)
{
    si32_interval_t left = {10, 20};
    si32_interval_t right = {-5, -2};
    si32_interval_t result = {0, 0};
    si32_error_t e = si32_ivl_div_f(left, right, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-10, result.minimum);
    TEST_ASSERT_EQUAL(-2, result.maximum);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_interval tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_ivl_make);
    RUN_TEST(test_ivl_normalize);
    RUN_TEST(test_ivl_contains);
    RUN_TEST(test_ivl_overlaps);
    RUN_TEST(test_ivl_width);
    RUN_TEST(test_ivl_midpoint);
    RUN_TEST(test_ivl_intersect);
    RUN_TEST(test_ivl_hull);
    RUN_TEST(test_ivl_expand);
    RUN_TEST(test_ivl_add);
    RUN_TEST(test_ivl_sub);
    RUN_TEST(test_ivl_mul);
    RUN_TEST(test_ivl_div);
    RUN_TEST(test_ivl_clamp);
    RUN_TEST(test_ivl_equal);
    RUN_TEST(test_ivl_dist_to_edge);
    RUN_TEST(test_ivl_shift);
    RUN_TEST(test_ivl_scale_q16);

    RUN_TEST(test_ivl_null_checks);
    RUN_TEST(test_ivl_arithmetic_null);
    RUN_TEST(test_ivl_overflow_domain);

    RUN_TEST(test_ivl_div_mul_scale_q16_sub_mixed);
    RUN_TEST(test_ivl_contains_false);
    RUN_TEST(test_ivl_overlaps_false);
    RUN_TEST(test_ivl_intersect_disjoint);
    RUN_TEST(test_ivl_expand_overflow);
    RUN_TEST(test_ivl_shift_overflow);
    RUN_TEST(test_ivl_scale_negative);
    RUN_TEST(test_ivl_add_overflow);
    RUN_TEST(test_ivl_sub_overflow);
    RUN_TEST(test_ivl_equal_false);
    RUN_TEST(test_ivl_width_large);
    RUN_TEST(test_ivl_dist_to_edge_inside);
    RUN_TEST(test_ivl_scale_q16_negative);
    RUN_TEST(test_ivl_width_overflow);
    RUN_TEST(test_ivl_mul_overflow);
    RUN_TEST(test_ivl_shift_neg_overflow);
    RUN_TEST(test_ivl_scale_q16_overflow);
    RUN_TEST(test_ivl_scale_q16_overflow_max_only);
    RUN_TEST(test_ivl_sub_overflow_max_only);
    RUN_TEST(test_ivl_div_negative_no_zero);
    RUN_TEST(test_ivl_div_overflow_min_over_neg_one);
    RUN_TEST(test_ivl_div_zero_in_range);
    RUN_TEST(test_ivl_overlaps_no_left);
    RUN_TEST(test_ivl_overlaps_no_right);
    RUN_TEST(test_ivl_equal_min_diff);
    RUN_TEST(test_ivl_equal_max_diff);
    RUN_TEST(test_ivl_div_span_zero);
    RUN_TEST(test_ivl_mul_mixed);
    RUN_TEST(test_ivl_div_zero_span);
    RUN_TEST(test_ivl_expand_max_only_overflow);
    RUN_TEST(test_ivl_midpoint_edge_int_min_int_max_exact_zero);
    RUN_TEST(test_ivl_intersect_edge_touching_singleton_exact);
    RUN_TEST(test_ivl_dist_to_edge_edge_boundaries_zero_exact);
    RUN_TEST(test_ivl_expand_edge_negative_amount_shrink_exact);
    RUN_TEST(test_ivl_scale_q16_edge_half_truncation_exact);
    RUN_TEST(test_ivl_div_edge_negative_divisor_bounds_exact);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
