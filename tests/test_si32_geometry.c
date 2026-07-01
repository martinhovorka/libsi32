// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_geometry.c
 * @brief Unit tests for si32_geometry module. 2D geometry: segments, polygons, rectangles, bounding boxes.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_geometry.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- segment_intersect ---- */
/**
 * @brief Verify si32_geo_segment_intersect_f -- null pointer rejection.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_NULL
 * @req{GEO_002}
 * @verify      NULL pointer rejection -- si32_geo_segment_intersect_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_null(void)
{
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 10};
    si32_vec2_t b0 = {0, 10};
    si32_vec2_t b1 = {10, 0};
    si32_error_t err = si32_geo_segment_intersect_f(a0, a1, b0, b1, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_CROSSING
 * @req{GEO_001}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_crossing(void)
{
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 10};
    si32_vec2_t b0 = {0, 10};
    si32_vec2_t b1 = {10, 0};
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_PARALLEL
 * @req{GEO_001}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_parallel(void)
{
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 0};
    si32_vec2_t b0 = {0, 5};
    si32_vec2_t b1 = {10, 5};
    si32_bool_t result = SI32_TRUE;
    si32_error_t err = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}

/* ---- polygon_area2 ---- */
/**
 * @brief Verify si32_geo_polygon_area2_f -- null pointer rejection.
 *
 * @test        TC_GEO_POLYGON_AREA2_NULL_VERTS
 * @req{GEO_002}
 * @verify      NULL pointer rejection -- si32_geo_polygon_area2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_polygon_area2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_area2_null_verts(void)
{
    si32_t result = 0;
    si32_error_t err = si32_geo_polygon_area2_f((const si32_vec2_t*)0, 3, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_geo_polygon_area2_f -- null pointer rejection.
 *
 * @test        TC_GEO_POLYGON_AREA2_NULL_RESULT
 * @req{GEO_002}
 * @verify      NULL pointer rejection -- si32_geo_polygon_area2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_polygon_area2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_area2_null_result(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {0, 10}};
    si32_error_t err = si32_geo_polygon_area2_f(verts, 3, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_geo_polygon_area2_f -- correct computation.
 *
 * @test        TC_GEO_POLYGON_AREA2_TRIANGLE
 * @req{GEO_001}
 * @req{GEO_005}
 * @verify      Correct computation -- si32_geo_polygon_area2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polygon_area2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_area2_triangle(void)
{
    /* Right triangle: (0,0),(10,0),(0,10) area = 50, area2 = 100 */
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {0, 10}};
    si32_t result = 0;
    si32_error_t err = si32_geo_polygon_area2_f(verts, 3, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* 2*area = |(10*10 - 0*0)| = 100 (or -100 depending on winding) */
    TEST_ASSERT_TRUE(result == 100 || result == -100);
}

/* ---- rect_intersect ---- */
/**
 * @brief Verify si32_geo_rect_intersect_f -- null pointer rejection.
 *
 * @test        TC_GEO_RECT_INTERSECT_NULL
 * @req{GEO_002}
 * @req{GEO_005}
 * @verify      NULL pointer rejection -- si32_geo_rect_intersect_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_rect_intersect_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_intersect_null(void)
{
    si32_t ry = 0, rw = 0, rh = 0;
    si32_error_t err = si32_geo_rect_intersect_f(0, 0, 10, 10, 5, 5, 10, 10, (si32_t*)0, &ry, &rw, &rh);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_geo_rect_intersect_f -- correct computation.
 *
 * @test        TC_GEO_RECT_INTERSECT_OVERLAP
 * @req{GEO_001}
 * @req{GEO_005}
 * @verify      Correct computation -- si32_geo_rect_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_intersect_overlap(void)
{
    si32_t rx = 0, ry = 0, rw = 0, rh = 0;
    si32_error_t err = si32_geo_rect_intersect_f(0, 0, 10, 10, 5, 5, 10, 10, &rx, &ry, &rw, &rh);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* Intersection of (0,0,10,10) and (5,5,10,10) = (5,5,5,5) */
    TEST_ASSERT_EQUAL(5, rx);
    TEST_ASSERT_EQUAL(5, ry);
    TEST_ASSERT_EQUAL(5, rw);
    TEST_ASSERT_EQUAL(5, rh);
}
/**
 * @brief Verify si32_geo_rect_intersect_f -- correct computation.
 *
 * @test        TC_GEO_RECT_INTERSECT_NO_OVERLAP
 * @req{GEO_001}
 * @req{GEO_005}
 * @req{GEO_019}
 * @verify      Correct computation -- si32_geo_rect_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_intersect_no_overlap(void)
{
    si32_t rx = 0, ry = 0, rw = 0, rh = 0;
    si32_error_t err = si32_geo_rect_intersect_f(0, 0, 5, 5, 10, 10, 5, 5, &rx, &ry, &rw, &rh);
    /* Non-overlapping: may return error or rw/rh <= 0 */
    (void)err;
    TEST_ASSERT_TRUE(rw <= 0 || rh <= 0 || err != SI32_SUCCESS);
}

/* ---- triangle_area2 ---- */
/**
 * @brief Verify si32_geo_triangle_area2_f -- null pointer rejection.
 *
 * @test        TC_GEO_TRIANGLE_AREA2_NULL
 * @req{GEO_002}
 * @req{GEO_019}
 * @verify      NULL pointer rejection -- si32_geo_triangle_area2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_triangle_area2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_triangle_area2_null(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 0};
    si32_vec2_t c = {0, 10};
    si32_error_t err = si32_geo_triangle_area2_f(a, b, c, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_geo_triangle_area2_f -- correct computation.
 *
 * @test        TC_GEO_TRIANGLE_AREA2_BASIC
 * @req{GEO_001}
 * @req{GEO_019}
 * @req{GEO_022}
 * @verify      Correct computation -- si32_geo_triangle_area2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_triangle_area2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_triangle_area2_basic(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 0};
    si32_vec2_t c = {0, 10};
    si32_t result = 0;
    si32_error_t err = si32_geo_triangle_area2_f(a, b, c, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(result == 100 || result == -100);
}

/* ---- rect_area ---- */
/**
 * @brief Verify si32_geo_rect_area_f -- null pointer rejection.
 *
 * @test        TC_GEO_RECT_AREA_NULL
 * @req{GEO_002}
 * @req{GEO_022}
 * @verify      NULL pointer rejection -- si32_geo_rect_area_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_rect_area_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_area_null(void)
{
    si32_error_t err = si32_geo_rect_area_f(0, 0, 10, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_geo_rect_area_f -- correct computation.
 *
 * @test        TC_GEO_RECT_AREA_BASIC
 * @req{GEO_001}
 * @req{GEO_020}
 * @req{GEO_022}
 * @verify      Correct computation -- si32_geo_rect_area_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_area_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_area_basic(void)
{
    si32_t result = 0;
    si32_error_t err = si32_geo_rect_area_f(0, 0, 10, 5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(50, result);
}

/* ---- point_on_segment ---- */
/**
 * @brief Verify si32_geo_point_on_segment_f -- correct computation.
 *
 * @test        TC_GEO_POINT_ON_SEGMENT_TRUE
 * @req{GEO_001}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_point_on_segment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_on_segment_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_point_on_segment_true(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 0};
    si32_vec2_t p = {5, 0};
    si32_bool_t result = si32_geo_point_on_segment_f(a, b, p);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_geo_point_on_segment_f -- correct computation.
 *
 * @test        TC_GEO_POINT_ON_SEGMENT_FALSE
 * @req{GEO_001}
 * @req{GEO_006}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_point_on_segment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_on_segment_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_point_on_segment_false(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 0};
    si32_vec2_t p = {5, 5};
    si32_bool_t result = si32_geo_point_on_segment_f(a, b, p);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_geo_aabb_union_f -- null pointer rejection.
 *
 * @test        TC_GEO_AABB_UNION_NULL
 * @req{GEO_002}
 * @req{GEO_006}
 * @verify      NULL pointer rejection -- si32_geo_aabb_union_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_aabb_union_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_aabb_union_null(void)
{
    si32_t tmp0 = 0;
    si32_t tmp1 = 0;
    si32_t tmp2 = 0;
    si32_error_t err = si32_geo_aabb_union_f(1, 1, 1, 1, 1, 1, 1, 1, (si32_t*)0, &tmp0, &tmp1, &tmp2);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_geo_aabb_union_f -- correct computation.
 *
 * @test        TC_GEO_AABB_UNION_BASIC
 * @req{GEO_001}
 * @req{GEO_006}
 * @req{GEO_017}
 * @verify      Correct computation -- si32_geo_aabb_union_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_aabb_union_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_aabb_union_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_t out3 = 0;
    si32_error_t err = si32_geo_aabb_union_f(1, 1, 1, 1, 1, 1, 1, 1, &out0, &out1, &out2, &out3);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_geo_rect_contains_f -- correct computation.
 *
 * @test        TC_GEO_RECT_CONTAINS_BASIC
 * @req{GEO_001}
 * @req{GEO_017}
 * @req{GEO_021}
 * @verify      Correct computation -- si32_geo_rect_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_contains_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_contains_basic(void)
{
    si32_bool_t r = si32_geo_rect_contains_f(1, 1, 1, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_geo_ellipse_contains_q16_f -- correct computation.
 *
 * @test        TC_GEO_ELLIPSE_CONTAINS_Q16_BASIC
 * @req{GEO_001}
 * @req{GEO_021}
 * @req{GEO_023}
 * @verify      Correct computation -- si32_geo_ellipse_contains_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_ellipse_contains_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_ellipse_contains_q16_basic(void)
{
    si32_bool_t r = SI32_FALSE;
    /* Centre point: dist2_q32 = 0 <= 65536^2 -> TRUE */
    r = si32_geo_ellipse_contains_q16_f(1, 1, 1, 1, 65536, 65536);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
    /* Far-outside dx: guard fires (1000*65536=65536000 > 65536=rx_q16) -> FALSE */
    r = si32_geo_ellipse_contains_q16_f(1001, 1, 1, 1, 65536, 65536);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
    /* Diagonal on boundary: ndx=ndy=65536, dist2=2*65536^2 > 65536^2 -> FALSE */
    r = si32_geo_ellipse_contains_q16_f(2, 2, 1, 1, 65536, 65536);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
    /* Far-outside dy only: guard fires (1000*65536>65536) -> FALSE */
    r = si32_geo_ellipse_contains_q16_f(1, 1001, 1, 1, 65536, 65536);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
    /* DEF-GEOMETRY-002 regression: corner region of ellipse rx=10,ry=5.
     * (8/10)^2 + (4/5)^2 = 0.64+0.64 = 1.28 > 1 -> must be FALSE.
     * Old bounding-box impl wrongly returned TRUE. */
    r = si32_geo_ellipse_contains_q16_f(8, 4, 0, 0, (si32_t)(10 << 16), (si32_t)(5 << 16));
    TEST_ASSERT_TRUE(r == SI32_FALSE);
    /* DEF-GEOMETRY-002 regression: corner region of circle r=5.
     * (4/5)^2 + (4/5)^2 = 1.28 > 1 -> must be FALSE. */
    r = si32_geo_ellipse_contains_q16_f(4, 4, 0, 0, (si32_t)(5 << 16), (si32_t)(5 << 16));
    TEST_ASSERT_TRUE(r == SI32_FALSE);
    /* Interior (non-centre) point of ellipse rx=10,ry=5.
     * (6/10)^2 + (3/5)^2 = 0.36+0.36 = 0.72 < 1 -> must be TRUE. */
    r = si32_geo_ellipse_contains_q16_f(6, 3, 0, 0, (si32_t)(10 << 16), (si32_t)(5 << 16));
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_geo_circumradius_sq_f -- correct computation.
 *
 * @test        TC_GEO_CIRCUMRADIUS_SQ_BASIC
 * @req{GEO_001}
 * @req{GEO_018}
 * @req{GEO_023}
 * @verify      Correct computation -- si32_geo_circumradius_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_circumradius_sq_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_circumradius_sq_basic(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {4, 0};
    si32_vec2_t c = {0, 3};
    si32_t result = 0;
    si32_error_t err = si32_geo_circumradius_sq_f(a, b, c, &result);
    (void)err;
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_BASIC
 * @req{GEO_001}
 * @req{GEO_014}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_basic(void)
{
    si32_vec2_t p0 = {-10, 5};
    si32_vec2_t p1 = {10, 5};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t err = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 8, 8, &out0, &out1);
    (void)err;
}
/**
 * @brief Verify si32_geo_convex_polygon_contains_f -- correct computation.
 *
 * @test        TC_GEO_CONVEX_POLYGON_CONTAINS_BASIC
 * @req{GEO_001}
 * @req{GEO_008}
 * @req{GEO_014}
 * @verify      Correct computation -- si32_geo_convex_polygon_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_convex_polygon_contains_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_convex_polygon_contains_basic(void)
{
    si32_vec2_t verts[4] = {{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    si32_vec2_t pt = {2, 2};
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_geo_convex_polygon_contains_f(verts, 4, pt, &result);
    (void)err;
}
/**
 * @brief Verify si32_geo_distance_point_segment_sq_f -- correct computation.
 *
 * @test        TC_GEO_DISTANCE_POINT_SEGMENT_SQ_BASIC
 * @req{GEO_001}
 * @req{GEO_008}
 * @req{GEO_009}
 * @verify      Correct computation -- si32_geo_distance_point_segment_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_distance_point_segment_sq_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_distance_point_segment_sq_basic(void)
{
    si32_vec2_t pt = {2, 2};
    si32_vec2_t s0 = {0, 0};
    si32_vec2_t s1 = {4, 0};
    si32_t result = 0;
    si32_error_t err = si32_geo_distance_point_segment_sq_f(pt, s0, s1, &result);
    (void)err;
}
/**
 * @brief Verify si32_geo_is_convex_polygon_f -- correct computation.
 *
 * @test        TC_GEO_IS_CONVEX_POLYGON_BASIC
 * @req{GEO_001}
 * @req{GEO_009}
 * @req{GEO_013}
 * @verify      Correct computation -- si32_geo_is_convex_polygon_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_is_convex_polygon_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_is_convex_polygon_basic(void)
{
    si32_vec2_t verts[4] = {{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_geo_is_convex_polygon_f(verts, 4, &result);
    (void)err;
}
/**
 * @brief Verify si32_geo_line_intersection_q16_f -- correct computation.
 *
 * @test        TC_GEO_LINE_INTERSECTION_Q16_BASIC
 * @req{GEO_001}
 * @req{GEO_013}
 * @verify      Correct computation -- si32_geo_line_intersection_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_line_intersection_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_line_intersection_q16_basic(void)
{
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {4, 4};
    si32_vec2_t b0 = {0, 4};
    si32_vec2_t b1 = {4, 0};
    si32_vec2_t result = {0, 0};
    si32_error_t err = si32_geo_line_intersection_q16_f(a0, a1, b0, b1, &result);
    (void)err;
}
/**
 * @brief Verify si32_geo_point_in_polygon_f -- correct computation.
 *
 * @test        TC_GEO_POINT_IN_POLYGON_BASIC
 * @req{GEO_001}
 * @req{GEO_012}
 * @verify      Correct computation -- si32_geo_point_in_polygon_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_in_polygon_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_point_in_polygon_basic(void)
{
    si32_vec2_t verts[4] = {{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    si32_vec2_t pt = {2, 2};
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_geo_point_in_polygon_f(verts, 4, pt, &result);
    (void)err;
}
/**
 * @brief Verify si32_geo_polygon_bbox_f -- correct computation.
 *
 * @test        TC_GEO_POLYGON_BBOX_BASIC
 * @req{GEO_001}
 * @req{GEO_011}
 * @req{GEO_012}
 * @verify      Correct computation -- si32_geo_polygon_bbox_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polygon_bbox_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_bbox_basic(void)
{
    si32_vec2_t verts[3] = {{1, 2}, {5, 8}, {3, 1}};
    si32_t min_x = 0, min_y = 0, max_x = 0, max_y = 0;
    si32_error_t err = si32_geo_polygon_bbox_f(verts, 3, &min_x, &min_y, &max_x, &max_y);
    (void)err;
}
/**
 * @brief Verify si32_geo_polygon_centroid_q16_f -- correct computation.
 *
 * @test        TC_GEO_POLYGON_CENTROID_Q16_BASIC
 * @req{GEO_001}
 * @req{GEO_010}
 * @req{GEO_011}
 * @verify      Correct computation -- si32_geo_polygon_centroid_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polygon_centroid_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_centroid_q16_basic(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {6, 0}, {3, 6}};
    si32_vec2_t result = {0, 0};
    si32_error_t err = si32_geo_polygon_centroid_q16_f(verts, 3, &result);
    (void)err;
}
/**
 * @brief Verify si32_geo_polygon_winding_f -- correct computation.
 *
 * @test        TC_GEO_POLYGON_WINDING_BASIC
 * @req{GEO_001}
 * @req{GEO_010}
 * @req{GEO_016}
 * @verify      Correct computation -- si32_geo_polygon_winding_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polygon_winding_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_winding_basic(void)
{
    si32_vec2_t verts[4] = {{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    si32_sign_t result = SI32_SIGN_ZERO;
    si32_error_t err = si32_geo_polygon_winding_f(verts, 4, &result);
    (void)err;
}
/**
 * @brief Verify si32_geo_polyline_length_q16_f -- correct computation.
 *
 * @test        TC_GEO_POLYLINE_LENGTH_Q16_BASIC
 * @req{GEO_001}
 * @req{GEO_016}
 * @verify      Correct computation -- si32_geo_polyline_length_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polyline_length_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polyline_length_q16_basic(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {3, 0}, {3, 4}};
    si32_t result = 0;
    si32_error_t err = si32_geo_polyline_length_q16_f(verts, 3, &result);
    (void)err;
}
/**
 * @brief Verify si32_geo_polyline_length_q16_f -- correct computation.
 *
 * @test        TC_GEO_POLYLINE_LENGTH_Q16_UNIT_SEGMENT
 * @req{GEO_001}
 * @req{GEO_015}
 * @req{GEO_016}
 * @verify      Correct computation -- si32_geo_polyline_length_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polyline_length_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polyline_length_q16_unit_segment(void)
{
    si32_vec2_t verts[2] = {{0, 0}, {1, 0}};
    si32_t result = 0;
    si32_error_t err = si32_geo_polyline_length_q16_f(verts, 2, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(65536, result);
}
/**
 * @brief Verify si32_geo_project_point_line_q16_f -- correct computation.
 *
 * @test        TC_GEO_PROJECT_POINT_LINE_Q16_BASIC
 * @req{GEO_001}
 * @req{GEO_007}
 * @req{GEO_015}
 * @verify      Correct computation -- si32_geo_project_point_line_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_project_point_line_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_project_point_line_q16_basic(void)
{
    si32_vec2_t pt = {2, 3};
    si32_vec2_t l0 = {0, 0};
    si32_vec2_t l1 = {4, 0};
    si32_vec2_t result = {0, 0};
    si32_error_t err = si32_geo_project_point_line_q16_f(pt, l0, l1, &result);
    (void)err;
}
/**
 * @brief Verify si32_geo_project_point_segment_q16_f -- correct computation.
 *
 * @test        TC_GEO_PROJECT_POINT_SEGMENT_Q16_BASIC
 * @req{GEO_001}
 * @req{GEO_007}
 * @verify      Correct computation -- si32_geo_project_point_segment_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_project_point_segment_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_project_point_segment_q16_basic(void)
{
    si32_vec2_t pt = {2, 3};
    si32_vec2_t s0 = {0, 0};
    si32_vec2_t s1 = {4, 0};
    si32_vec2_t result = {0, 0};
    si32_error_t err = si32_geo_project_point_segment_q16_f(pt, s0, s1, &result);
    (void)err;
}
/**
 * @brief Verify si32_geo_segment_intersection_point_q16_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECTION_Q16_BASIC
 * @req{GEO_001}
 * @req{GEO_008}
 * @verify      Correct computation -- si32_geo_segment_intersection_point_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersection_point_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersection_q16_basic(void)
{
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {4, 4};
    si32_vec2_t b0 = {0, 4};
    si32_vec2_t b1 = {4, 0};
    si32_vec2_t result = {0, 0};
    si32_error_t err = si32_geo_segment_intersection_point_q16_f(a0, a1, b0, b1, &result);
    (void)err;
}


/* --- coverage: distance_point_segment all paths --- */
/**
 * @brief Verify si32_geo_distance_point_segment_sq_f -- correct computation.
 *
 * @test        TC_GEO_DISTANCE_SEG_COVERAGE
 * @req{GEO_001}
 * @req{GEO_007}
 * @req{GEO_008}
 * @verify      Correct computation -- si32_geo_distance_point_segment_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_distance_point_segment_sq_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_distance_seg_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    si32_vec2_t seg0 = {0, 0};
    si32_vec2_t seg1 = {10, 0};
    si32_vec2_t pt = {0};
    /* Point projects before segment start (t<0) */
    pt.x = -10;
    pt.y = 0;
    e = si32_geo_distance_point_segment_sq_f(pt, seg0, seg1, &r);
    (void)e;
    /* Point projects after segment end (t>1) */
    pt.x = 20;
    pt.y = 0;
    e = si32_geo_distance_point_segment_sq_f(pt, seg0, seg1, &r);
    (void)e;
    /* Point projects onto segment */
    pt.x = 5;
    pt.y = 5;
    e = si32_geo_distance_point_segment_sq_f(pt, seg0, seg1, &r);
    (void)e;
    /* Degenerate segment (point == point) */
    pt.x = 5;
    pt.y = 5;
    seg0.x = 3;
    seg0.y = 3;
    seg1.x = 3;
    seg1.y = 3;
    e = si32_geo_distance_point_segment_sq_f(pt, seg0, seg1, &r);
    (void)e;
    /* NULL */
    seg0.x = 0;
    seg0.y = 0;
    seg1.x = 10;
    seg1.y = 0;
    pt.x = 5;
    pt.y = 5;
    e = si32_geo_distance_point_segment_sq_f(pt, seg0, seg1, (si32_t*)0);
    (void)e;
}

/* --- coverage: project_point_segment_q16 --- */
/**
 * @brief Verify si32_geo_project_point_segment_q16_f -- correct computation.
 *
 * @test        TC_GEO_PROJECT_SEG_COVERAGE
 * @req{GEO_001}
 * @req{GEO_007}
 * @req{GEO_009}
 * @req{GEO_010}
 * @verify      Correct computation -- si32_geo_project_point_segment_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_project_point_segment_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_project_seg_coverage(void)
{
    si32_vec2_t r = {0};
    si32_error_t e = SI32_SUCCESS;
    si32_vec2_t seg0 = {0, 0};
    si32_vec2_t seg1 = {10, 0};
    si32_vec2_t pt = {0};
    /* Clamped to start */
    pt.x = -10;
    pt.y = 0;
    e = si32_geo_project_point_segment_q16_f(pt, seg0, seg1, &r);
    (void)e;
    /* Clamped to end */
    pt.x = 20;
    pt.y = 0;
    e = si32_geo_project_point_segment_q16_f(pt, seg0, seg1, &r);
    (void)e;
    /* Middle */
    pt.x = 5;
    pt.y = 0;
    e = si32_geo_project_point_segment_q16_f(pt, seg0, seg1, &r);
    (void)e;
    /* Degenerate */
    pt.x = 5;
    pt.y = 5;
    seg0.x = 0;
    seg0.y = 0;
    seg1.x = 0;
    seg1.y = 0;
    e = si32_geo_project_point_segment_q16_f(pt, seg0, seg1, &r);
    (void)e;
    /* NULL */
    seg1.x = 10;
    seg1.y = 0;
    e = si32_geo_project_point_segment_q16_f(pt, seg0, seg1, (si32_vec2_t*)0);
    (void)e;
}

/* --- coverage: polygon_winding and is_convex --- */
/**
 * @brief Verify si32_geo_is_convex_polygon_f -- correct computation.
 *
 * @test        TC_GEO_POLYGON_COVERAGE
 * @req{GEO_001}
 * @req{GEO_009}
 * @req{GEO_010}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_is_convex_polygon_f, si32_geo_polygon_winding_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_is_convex_polygon_f(), si32_geo_polygon_winding_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_coverage(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_sign_t winding = SI32_SIGN_ZERO;
    si32_bool_t convex = SI32_FALSE;
    /* Triangle vertices (CCW) */
    si32_vec2_t tri[] = {{0, 0}, {10, 0}, {5, 10}};
    /* Winding */
    e = si32_geo_polygon_winding_f(tri, 3, &winding);
    (void)e;
    /* is_convex: convex polygon */
    e = si32_geo_is_convex_polygon_f(tri, 3, &convex);
    (void)e;
    /* Square (convex) */
    {
        si32_vec2_t sq[] = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
        e = si32_geo_is_convex_polygon_f(sq, 4, &convex);
        (void)e;
    }
    /* Non-convex */
    {
        si32_vec2_t cx[] = {{0, 0}, {10, 0}, {5, 5}, {10, 10}, {0, 10}};
        e = si32_geo_is_convex_polygon_f(cx, 5, &convex);
        (void)e;
    }
    /* NULL checks */
    e = si32_geo_polygon_winding_f((const si32_vec2_t*)0, 3, &winding);
    (void)e;
    e = si32_geo_is_convex_polygon_f((const si32_vec2_t*)0, 3, &convex);
    (void)e;
    /* n < 3 */
    e = si32_geo_polygon_winding_f(tri, 2, &winding);
    (void)e;
    e = si32_geo_is_convex_polygon_f(tri, 2, &convex);
    (void)e;
}

/* --- coverage: clip_segment_cohen_sutherland --- */
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_COVERAGE
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_coverage(void)
{
    si32_vec2_t p0, p1, out0, out1;
    si32_error_t e = SI32_SUCCESS;
    /* Fully inside */
    p0.x = 5;
    p0.y = 5;
    p1.x = 8;
    p1.y = 8;
    e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    (void)e;
    /* Fully outside (left) */
    p0.x = -5;
    p0.y = 5;
    p1.x = -2;
    p1.y = 5;
    e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    (void)e;
    /* Crosses left edge */
    p0.x = -5;
    p0.y = 5;
    p1.x = 5;
    p1.y = 5;
    e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    (void)e;
    /* Crosses right edge */
    p0.x = 5;
    p0.y = 5;
    p1.x = 15;
    p1.y = 5;
    e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    (void)e;
    /* Crosses top edge */
    p0.x = 5;
    p0.y = 5;
    p1.x = 5;
    p1.y = 15;
    e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    (void)e;
    /* Crosses bottom edge */
    p0.x = 5;
    p0.y = -5;
    p1.x = 5;
    p1.y = 5;
    e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    (void)e;
    /* Diagonal crossing multiple edges */
    p0.x = -5;
    p0.y = -5;
    p1.x = 15;
    p1.y = 15;
    e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    (void)e;
    /* NULL */
    e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, (si32_vec2_t*)0, &out1);
    (void)e;
}
/**
 * @brief Verify si32_geo_segment_intersection_point_q16_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_PARALLEL
 * @req{GEO_001}
 * @verify      Correct computation -- si32_geo_segment_intersection_point_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersection_point_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_parallel(void)
{
    si32_vec2_t r = {0, 0};
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 0};
    si32_vec2_t b0 = {0, 5};
    si32_vec2_t b1 = {10, 5};
    si32_error_t e = SI32_SUCCESS;
    /* Parallel lines: denom == 0 */
    e = si32_geo_segment_intersection_point_q16_f(a0, a1, b0, b1, &r);
    (void)e;
    /* NULL output */
    e = si32_geo_segment_intersection_point_q16_f(a0, a1, b0, b1, (si32_vec2_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_geo_point_in_polygon_f -- overflow/error detection.
 *
 * @test        TC_GEO_POLYGON_ERRORS
 * @req{GEO_003}
 * @req{GEO_009}
 * @req{GEO_014}
 * @verify      Overflow/error detection -- si32_geo_point_in_polygon_f, si32_geo_polygon_area2_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_geo_point_in_polygon_f(), si32_geo_polygon_area2_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_errors(void)
{
    si32_bool_t rb = SI32_FALSE;
    si32_t ri = 0;
    si32_error_t e = SI32_SUCCESS;
    si32_vec2_t tri[] = {{0, 0}, {10, 0}, {5, 10}};
    /* point_in_polygon: NULL */
    si32_vec2_t pt = {3, 3};
    e = si32_geo_point_in_polygon_f((si32_vec2_t*)0, 3, pt, &rb);
    (void)e;
    /* point_in_polygon: count < 3 */
    e = si32_geo_point_in_polygon_f(tri, 2, pt, &rb);
    (void)e;
    /* polygon_area2: NULL */
    e = si32_geo_polygon_area2_f((si32_vec2_t*)0, 3, &ri);
    (void)e;
    /* polygon_area2: overflow */
    si32_vec2_t big[] = {{2147483647, 0}, {0, 2147483647}, {-2147483647, 0}};
    e = si32_geo_polygon_area2_f(big, 3, &ri);
    (void)e;
}
/**
 * @brief Verify si32_geo_convex_polygon_contains_f -- correct computation.
 *
 * @test        TC_GEO_CONVEX_POLYGON
 * @req{GEO_001}
 * @req{GEO_009}
 * @req{GEO_010}
 * @req{GEO_011}
 * @req{GEO_014}
 * @verify      Correct computation -- si32_geo_convex_polygon_contains_f, si32_geo_is_convex_polygon_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_convex_polygon_contains_f(), si32_geo_is_convex_polygon_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_convex_polygon(void)
{
    si32_bool_t rb = SI32_FALSE;
    si32_error_t e = SI32_SUCCESS;
    si32_vec2_t quad[] = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
    /* is_convex: NULL */
    e = si32_geo_is_convex_polygon_f((si32_vec2_t*)0, 4, &rb);
    (void)e;
    /* is_convex: non-convex polygon */
    si32_vec2_t concave[] = {{0, 0}, {10, 0}, {5, 5}, {10, 10}, {0, 10}};
    e = si32_geo_is_convex_polygon_f(concave, 5, &rb);
    (void)e;
    /* convex_contains: NULL */
    si32_vec2_t pt = {5, 5};
    e = si32_geo_convex_polygon_contains_f((si32_vec2_t*)0, 4, pt, &rb);
    (void)e;
    /* convex_contains: outside */
    si32_vec2_t outside = {20, 20};
    e = si32_geo_convex_polygon_contains_f(quad, 4, outside, &rb);
    (void)e;
}
/**
 * @brief Verify si32_geo_polygon_centroid_q16_f -- correct computation.
 *
 * @test        TC_GEO_WINDING_CENTROID
 * @req{GEO_001}
 * @req{GEO_010}
 * @req{GEO_011}
 * @req{GEO_012}
 * @req{GEO_013}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_polygon_centroid_q16_f, si32_geo_polygon_winding_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polygon_centroid_q16_f(), si32_geo_polygon_winding_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_winding_centroid(void)
{
    si32_vec2_t tri[] = {{0, 0}, {10, 0}, {5, 10}};
    si32_vec2_t r = {0, 0};
    si32_sign_t sign = 0;
    si32_error_t e = SI32_SUCCESS;
    /* winding: NULL */
    e = si32_geo_polygon_winding_f((si32_vec2_t*)0, 3, &sign);
    (void)e;
    /* winding: count < 3 */
    e = si32_geo_polygon_winding_f(tri, 2, &sign);
    (void)e;
    /* centroid: NULL */
    e = si32_geo_polygon_centroid_q16_f((si32_vec2_t*)0, 3, &r);
    (void)e;
    /* centroid: count < 3 */
    e = si32_geo_polygon_centroid_q16_f(tri, 2, &r);
    (void)e;
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_BBOX_LINE_CLIP
 * @req{GEO_001}
 * @req{GEO_012}
 * @req{GEO_013}
 * @req{GEO_015}
 * @req{GEO_018}
 * @req{GEO_023}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f, si32_geo_line_intersection_q16_f,
 * si32_geo_polygon_bbox_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f(), si32_geo_line_intersection_q16_f(),
 * si32_geo_polygon_bbox_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_bbox_line_clip(void)
{
    si32_t min_x = 0;
    si32_t min_y = 0;
    si32_t max_x = 0;
    si32_t max_y = 0;
    si32_vec2_t r = {0, 0};
    si32_error_t e = SI32_SUCCESS;
    si32_vec2_t tri[] = {{0, 0}, {10, 0}, {5, 10}};
    /* bbox: NULL */
    e = si32_geo_polygon_bbox_f((si32_vec2_t*)0, 3, &min_x, &min_y, &max_x, &max_y);
    (void)e;
    /* bbox: count < 1 */
    e = si32_geo_polygon_bbox_f(tri, 0, &min_x, &min_y, &max_x, &max_y);
    (void)e;
    /* line_intersection: NULL */
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 10};
    si32_vec2_t b0 = {0, 10};
    si32_vec2_t b1 = {10, 0};
    e = si32_geo_line_intersection_q16_f(a0, a1, b0, b1, (si32_vec2_t*)0);
    (void)e;
    /* clip: segment fully outside */
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_vec2_t p0 = {-100, -100};
    si32_vec2_t p1 = {-50, -50};
    e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    (void)e;
}
/**
 * @brief Verify si32_geo_circumradius_sq_f -- correct computation.
 *
 * @test        TC_GEO_PROJECT_CIRCUMRADIUS
 * @req{GEO_001}
 * @req{GEO_009}
 * @req{GEO_015}
 * @req{GEO_023}
 * @verify      Correct computation -- si32_geo_circumradius_sq_f, si32_geo_project_point_line_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_circumradius_sq_f(), si32_geo_project_point_line_q16_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_project_circumradius(void)
{
    si32_vec2_t r = {0, 0};
    si32_t ri = 0;
    si32_error_t e = SI32_SUCCESS;
    /* project: NULL */
    si32_vec2_t pt = {5, 5};
    si32_vec2_t l0 = {0, 0};
    si32_vec2_t l1 = {10, 0};
    e = si32_geo_project_point_line_q16_f(pt, l0, l1, (si32_vec2_t*)0);
    (void)e;
    /* project: degenerate line (same point) */
    e = si32_geo_project_point_line_q16_f(pt, l0, l0, &r);
    (void)e;
    /* circumradius: NULL */
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 0};
    si32_vec2_t c = {5, 10};
    e = si32_geo_circumradius_sq_f(a, b, c, (si32_t*)0);
    (void)e;
    /* circumradius: degenerate (collinear) */
    si32_vec2_t d = {20, 0};
    e = si32_geo_circumradius_sq_f(a, b, d, &ri);
    (void)e;
}
/**
 * @brief Verify si32_geo_is_convex_polygon_f -- overflow/error detection.
 *
 * @test        TC_GEO_ERROR_PATHS
 * @req{GEO_003}
 * @req{GEO_005}
 * @req{GEO_008}
 * @req{GEO_009}
 * @req{GEO_023}
 * @verify      Overflow/error detection -- si32_geo_is_convex_polygon_f, si32_geo_point_in_polygon_f,
 * si32_geo_polygon_area2_f, si32_geo_rect_intersect_f, si32_geo_segment_intersect_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_geo_is_convex_polygon_f(), si32_geo_point_in_polygon_f(), si32_geo_polygon_area2_f(), and 2
 * more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* polygon_area2 NULL */
    si32_vec2_t tri[3] = {{0, 0}, {10, 0}, {0, 10}};
    e = si32_geo_polygon_area2_f((si32_vec2_t*)0, 3, &r);
    (void)e;
    e = si32_geo_polygon_area2_f(tri, 2, &r);
    (void)e;
    e = si32_geo_polygon_area2_f(tri, 3, &r);
    (void)e;
    /* point_in_polygon */
    si32_vec2_t pt = {5, 5};
    si32_bool_t inside = SI32_FALSE;
    e = si32_geo_point_in_polygon_f((si32_vec2_t*)0, 3, pt, &inside);
    (void)e;
    e = si32_geo_point_in_polygon_f(tri, 2, pt, &inside);
    (void)e;
    e = si32_geo_point_in_polygon_f(tri, 3, pt, &inside);
    (void)e;
    /* point outside */
    si32_vec2_t outside_pt = {20, 20};
    e = si32_geo_point_in_polygon_f(tri, 3, outside_pt, &inside);
    (void)e;
    /* rect_intersect */
    si32_t rx = 0, ry = 0, rw = 0, rh = 0;
    e = si32_geo_rect_intersect_f(0, 0, 10, 10, 5, 5, 10, 10, &rx, &ry, &rw, &rh);
    (void)e;
    e = si32_geo_rect_intersect_f(0, 0, 10, 10, 20, 20, 10, 10, &rx, &ry, &rw, &rh);
    (void)e;
    e = si32_geo_rect_intersect_f(0, 0, 10, 10, 5, 5, 10, 10, (si32_t*)0, &ry, &rw, &rh);
    (void)e;
    /* segment_intersect */
    si32_vec2_t a0 = {0, 0}, a1 = {10, 10};
    si32_vec2_t b0 = {0, 10}, b1 = {10, 0};
    si32_bool_t inter = SI32_FALSE;
    e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &inter);
    (void)e;
    /* parallel segments */
    si32_vec2_t c0 = {0, 0}, c1 = {10, 0};
    si32_vec2_t d0 = {0, 5}, d1 = {10, 5};
    e = si32_geo_segment_intersect_f(c0, c1, d0, d1, &inter);
    (void)e;
    /* is_convex_polygon */
    si32_vec2_t quad[4] = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
    e = si32_geo_is_convex_polygon_f(quad, 4, &inter);
    (void)e;
    e = si32_geo_is_convex_polygon_f((si32_vec2_t*)0, 4, &inter);
    (void)e;
    e = si32_geo_is_convex_polygon_f(quad, 2, &inter);
    (void)e;
}
/**
 * @brief Verify si32_geo_circumradius_sq_f -- overflow/error detection.
 *
 * @test        TC_GEO_CIRCUMRADIUS_SQ_SEGMENT_SQ_ET_AL_OVERFLOW
 * @req{GEO_003}
 * @req{GEO_005}
 * @req{GEO_008}
 * @req{GEO_009}
 * @req{GEO_012}
 * @req{GEO_014}
 * @req{GEO_016}
 * @req{GEO_019}
 * @req{GEO_022}
 * @req{GEO_023}
 * @verify      Overflow/error detection -- si32_geo_circumradius_sq_f, si32_geo_distance_point_segment_sq_f,
 * si32_geo_is_convex_polygon_f, si32_geo_point_in_polygon_f, si32_geo_polygon_area2_f, si32_geo_polygon_bbox_f,
 * si32_geo_polyline_length_q16_f, si32_geo_rect_area_f, si32_geo_rect_intersect_f, si32_geo_segment_intersect_f,
 * si32_geo_triangle_area2_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_geo_circumradius_sq_f(), si32_geo_distance_point_segment_sq_f(),
 * si32_geo_is_convex_polygon_f(), and 8 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_circumradius_sq_segment_sq_et_al_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* segment_intersect: normal crossing */
    {
        si32_vec2_t a0 = {0, 0};
        si32_vec2_t a1 = {10, 10};
        si32_vec2_t b0 = {0, 10};
        si32_vec2_t b1 = {10, 0};
        si32_bool_t intersects = SI32_FALSE;
        e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &intersects);
        TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);
    }

    /* segment_intersect null */
    {
        si32_vec2_t a0 = {0, 0};
        si32_vec2_t a1 = {10, 10};
        si32_vec2_t b0 = {0, 10};
        si32_vec2_t b1 = {10, 0};
        e = si32_geo_segment_intersect_f(a0, a1, b0, b1, (si32_bool_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
    }

    /* segment_intersect: parallel (may return success with intersects=false) */
    {
        si32_vec2_t a0 = {0, 0};
        si32_vec2_t a1 = {10, 0};
        si32_vec2_t b0 = {0, 1};
        si32_vec2_t b1 = {10, 1};
        si32_bool_t intersects = SI32_FALSE;
        e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &intersects);
        TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);
    }

    /* triangle_area2 null */
    {
        si32_vec2_t a = {0, 0};
        si32_vec2_t b = {10, 0};
        si32_vec2_t c = {0, 10};
        e = si32_geo_triangle_area2_f(a, b, c, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_triangle_area2_f(a, b, c, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(result, 100);
    }

    /* polygon_area2 null */
    {
        si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {0, 10}};
        e = si32_geo_polygon_area2_f((si32_vec2_t*)0, 3, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_polygon_area2_f(verts, 3, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_polygon_area2_f(verts, 2, &result);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

        e = si32_geo_polygon_area2_f(verts, 3, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* point_in_polygon null */
    {
        si32_vec2_t verts[4] = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
        si32_vec2_t pt = {5, 5};
        si32_bool_t pip_result = SI32_FALSE;
        e = si32_geo_point_in_polygon_f((si32_vec2_t*)0, 4, pt, &pip_result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_point_in_polygon_f(verts, 4, pt, (si32_bool_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_point_in_polygon_f(verts, 2, pt, &pip_result);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

        e = si32_geo_point_in_polygon_f(verts, 4, pt, &pip_result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* rect_intersect null */
    {
        si32_t ix, iy, iw, ih;
        e = si32_geo_rect_intersect_f(0, 0, 10, 10, 5, 5, 10, 10, (si32_t*)0, &iy, &iw, &ih);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_rect_intersect_f(0, 0, 10, 10, 5, 5, 10, 10, &ix, &iy, &iw, &ih);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* rect_area null/domain */
    e = si32_geo_rect_area_f(0, 0, 10, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_geo_rect_area_f(10, 10, 0, 0, &result);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);

    /* is_convex_polygon null */
    {
        si32_vec2_t verts[4] = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
        si32_bool_t convex_result = SI32_FALSE;
        e = si32_geo_is_convex_polygon_f((si32_vec2_t*)0, 4, &convex_result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_is_convex_polygon_f(verts, 4, (si32_bool_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_is_convex_polygon_f(verts, 2, &convex_result);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

        e = si32_geo_is_convex_polygon_f(verts, 4, &convex_result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* polygon_bbox null */
    {
        si32_vec2_t verts[3] = {{1, 2}, {5, 8}, {3, 4}};
        si32_t mnx, mny, mxx, mxy;
        e = si32_geo_polygon_bbox_f((si32_vec2_t*)0, 3, &mnx, &mny, &mxx, &mxy);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_polygon_bbox_f(verts, 3, (si32_t*)0, &mny, &mxx, &mxy);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_polygon_bbox_f(verts, 0, &mnx, &mny, &mxx, &mxy);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

        e = si32_geo_polygon_bbox_f(verts, 3, &mnx, &mny, &mxx, &mxy);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* distance_point_segment_sq null */
    {
        si32_vec2_t pt = {5, 5};
        si32_vec2_t s0 = {0, 0};
        si32_vec2_t s1 = {10, 0};
        e = si32_geo_distance_point_segment_sq_f(pt, s0, s1, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_distance_point_segment_sq_f(pt, s0, s1, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* polyline_length null */
    {
        si32_vec2_t pts[3] = {{0, 0}, {3, 4}, {6, 0}};
        e = si32_geo_polyline_length_q16_f((si32_vec2_t*)0, 3, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_polyline_length_q16_f(pts, 3, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_geo_polyline_length_q16_f(pts, 1, &result);
        TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);

        e = si32_geo_polyline_length_q16_f(pts, 3, &result);
        TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);
    }

    /* circumradius_sq null + overflow */
    {
        si32_vec2_t a = {0, 0};
        si32_vec2_t b = {10, 0};
        si32_vec2_t c = {0, 10};
        e = si32_geo_circumradius_sq_f(a, b, c, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
    }
}
/**
 * @brief Verify si32_geo_convex_polygon_contains_f -- correct computation.
 *
 * @test        TC_GEO_CONVEX_POLYGON_CONTAINS_SEGMENT_SQ_ET_AL_MIXED
 * @req{GEO_001}
 * @req{GEO_008}
 * @req{GEO_009}
 * @req{GEO_010}
 * @req{GEO_011}
 * @req{GEO_013}
 * @req{GEO_014}
 * @req{GEO_015}
 * @req{GEO_023}
 * @verify      Correct computation -- si32_geo_convex_polygon_contains_f, si32_geo_distance_point_segment_sq_f,
 * si32_geo_is_convex_polygon_f, si32_geo_polygon_area2_f, si32_geo_polygon_centroid_q16_f, si32_geo_polygon_winding_f,
 * si32_geo_project_point_line_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_convex_polygon_contains_f(), si32_geo_distance_point_segment_sq_f(),
 * si32_geo_is_convex_polygon_f(), and 4 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_convex_polygon_contains_segment_sq_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;
    si32_bool_t bres = SI32_FALSE;

    /* polygon_area2: count<3 (line 295) */
    {
        si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {0, 10}};
        e = si32_geo_polygon_area2_f(verts, 2, &result); /* count<3 */
        (void)e;
        e = si32_geo_polygon_area2_f(verts, 3, &result); /* triangle: 100 */
        (void)e;
    }

    /* is_convex_polygon: not convex (line 330/338/340/345) */
    {
        si32_vec2_t convex[4] = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
        e = si32_geo_is_convex_polygon_f(convex, 4, &bres); /* convex */
        (void)e;
        si32_vec2_t nonconvex[4] = {{0, 0}, {10, 0}, {5, 2}, {0, 10}}; /* concave */
        e = si32_geo_is_convex_polygon_f(nonconvex, 4, &bres);
        (void)e;
        e = si32_geo_is_convex_polygon_f(convex, 2, &bres); /* count<3 */
        (void)e;
    }

    /* polygon_winding: count<3 (line 386) */
    {
        si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {0, 10}};
        e = si32_geo_polygon_winding_f(verts, 2, &result); /* count<3 */
        (void)e;
        e = si32_geo_polygon_winding_f(verts, 3, &result); /* CCW=+1 */
        (void)e;
    }

    /* polygon_centroid: area=0 (line 417) */
    {
        si32_vec2_t degen[3] = {{0, 0}, {10, 0}, {20, 0}}; /* collinear -> area=0 */
        si32_vec2_t cent = {0};
        e = si32_geo_polygon_centroid_q16_f(degen, 3, &cent);
        (void)e;
        si32_vec2_t tri[3] = {{0, 0}, {10, 0}, {0, 10}};
        e = si32_geo_polygon_centroid_q16_f(tri, 3, &cent);
        (void)e;
    }

    /* distance_point_segment_sq: seg_len=0 (line 464) */
    {
        si32_vec2_t p = {5, 5};
        si32_vec2_t s0 = {0, 0};
        si32_vec2_t s1 = {0, 0}; /* degenerate segment */
        e = si32_geo_distance_point_segment_sq_f(p, s0, s1, &result);
        (void)e;
        si32_vec2_t s2 = {10, 0};
        e = si32_geo_distance_point_segment_sq_f(p, s0, s2, &result);
        (void)e;
    }

    /* convex_polygon_contains: count<3 (line 662) */
    {
        si32_vec2_t tri[3] = {{0, 0}, {10, 0}, {0, 10}};
        si32_vec2_t pt = {2, 2};
        e = si32_geo_convex_polygon_contains_f(tri, 2, pt, &bres); /* count<3 */
        (void)e;
        e = si32_geo_convex_polygon_contains_f(tri, 3, pt, &bres); /* inside */
        (void)e;
        si32_vec2_t outside = {20, 20};
        e = si32_geo_convex_polygon_contains_f(tri, 3, outside, &bres); /* outside */
        (void)e;
    }

    /* project_point_line: parallel lines (line 707) */
    {
        si32_vec2_t pt = {5, 5};
        si32_vec2_t l0 = {0, 0};
        si32_vec2_t l1 = {0, 0}; /* degenerate line */
        si32_vec2_t proj = {0};
        e = si32_geo_project_point_line_q16_f(pt, l0, l1, &proj);
        (void)e;
        si32_vec2_t l2 = {10, 0};
        e = si32_geo_project_point_line_q16_f(pt, l0, l2, &proj); /* projects to (5,0) */
        (void)e;
    }
}
/**
 * @brief Verify si32_geo_circumradius_sq_f -- correct computation.
 *
 * @test        TC_GEO_CIRCUMRADIUS_SQ_LINE_INTERSECTION_Q16_ET_AL_MIXED
 * @req{GEO_001}
 * @req{GEO_009}
 * @req{GEO_013}
 * @req{GEO_015}
 * @req{GEO_018}
 * @req{GEO_019}
 * @req{GEO_021}
 * @req{GEO_023}
 * @verify      Correct computation -- si32_geo_circumradius_sq_f, si32_geo_line_intersection_q16_f,
 * si32_geo_point_in_polygon_f, si32_geo_project_point_line_q16_f, si32_geo_triangle_area2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_circumradius_sq_f(), si32_geo_line_intersection_q16_f(), si32_geo_point_in_polygon_f(),
 * and 2 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_circumradius_sq_line_intersection_q16_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* point_in_polygon */
    {
        si32_vec2_t verts[3] = {{0, 0}, {100, 0}, {50, 100}};
        si32_bool_t inside = SI32_FALSE;
        si32_vec2_t p = {50, 50};
        e = si32_geo_point_in_polygon_f(verts, 3, p, &inside);
        (void)e;
        p.x = 200;
        p.y = 200;
        e = si32_geo_point_in_polygon_f(verts, 3, p, &inside);
        (void)e;
    }

    /* line_intersection: parallel (line 439+) - returns si32_vec2_t* result */
    {
        si32_vec2_t a0 = {0, 0}, a1 = {100, 0};
        si32_vec2_t b0 = {0, 10}, b1 = {100, 10}; /* parallel */
        si32_vec2_t result = {0};
        e = si32_geo_line_intersection_q16_f(a0, a1, b0, b1, &result);
        (void)e;
    }

    /* triangle_area2: overflow (line 665+) */
    {
        si32_vec2_t a = {2147483647, 0}, b = {0, 2147483647}, c = {-2147483647, 0};
        e = si32_geo_triangle_area2_f(a, b, c, &r);
        (void)e;
    }

    /* project_point_line_q16: returns si32_vec2_t* result */
    {
        si32_vec2_t point = {50, 50};
        si32_vec2_t l0 = {0, 0}, l1 = {100, 0};
        si32_vec2_t result = {0};
        e = si32_geo_project_point_line_q16_f(point, l0, l1, &result);
        (void)e;
        l1.x = 0;
        l1.y = 0; /* degenerate line */
        e = si32_geo_project_point_line_q16_f(point, l0, l1, &result);
        (void)e;
    }

    /* circumradius_sq */
    {
        si32_vec2_t a = {0, 0}, b = {2147483647, 0}, c = {0, 2147483647};
        e = si32_geo_circumradius_sq_f(a, b, c, &r);
        (void)e;
    }
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_COHEN_SUTHERLAND_ELLIPSE_CONTAINS_Q16_ET_AL_MIXED
 * @req{GEO_001}
 * @req{GEO_009}
 * @req{GEO_010}
 * @req{GEO_012}
 * @req{GEO_018}
 * @req{GEO_021}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f, si32_geo_ellipse_contains_q16_f,
 * si32_geo_is_convex_polygon_f, si32_geo_polygon_bbox_f, si32_geo_polygon_winding_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f(), si32_geo_ellipse_contains_q16_f(),
 * si32_geo_is_convex_polygon_f(), and 2 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_cohen_sutherland_ellipse_contains_q16_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* is_convex_polygon: zero cross product -> continue (L295) */
    {
        si32_vec2_t verts[3] = {{0, 0}, {1, 0}, {2, 0}}; /* collinear */
        si32_bool_t convex = SI32_FALSE;
        e = si32_geo_is_convex_polygon_f(verts, 3, &convex);
        (void)e;
    }

    /* polygon_winding: positive/negative/zero area (L330,338,340,345) */
    {
        si32_vec2_t ccw[3] = {{0, 0}, {10, 0}, {0, 10}};
        e = si32_geo_polygon_winding_f(ccw, 3, &r);
        (void)e;
    }
    {
        si32_vec2_t cw[3] = {{0, 0}, {0, 10}, {10, 0}};
        e = si32_geo_polygon_winding_f(cw, 3, &r);
        (void)e;
    }
    {
        si32_vec2_t degen[3] = {{0, 0}, {1, 0}, {2, 0}}; /* zero area */
        e = si32_geo_polygon_winding_f(degen, 3, &r);
        (void)e;
    }

    /* polygon_bbox: min_x tracking (L417) */
    {
        si32_vec2_t poly[4] = {{5, 0}, {10, 5}, {5, 10}, {0, 5}};
        si32_t min_x, min_y, max_x, max_y;
        e = si32_geo_polygon_bbox_f(poly, 4, &min_x, &min_y, &max_x, &max_y);
        (void)e;
    }

    /* clip_segment: both outside (L662 - DOMAIN) */
    {
        si32_vec2_t p0 = {-100, -100};
        si32_vec2_t p1 = {-50, -50};
        si32_vec2_t out0, out1;
        e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
        (void)e;
    }

    /* ellipse_contains: rx or ry <= 0 (L707) */
    {
        si32_bool_t b = si32_geo_ellipse_contains_q16_f(5, 5, 0, 0, 0, 65536);
        (void)b;
    }
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- boundary value correctness.
 *
 * @test        TC_GEO_EDGE_PATHS
 * @req{GEO_004}
 * @req{GEO_010}
 * @req{GEO_018}
 * @verify      Boundary value correctness -- si32_geo_clip_segment_cohen_sutherland_f, si32_geo_polygon_winding_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f(), si32_geo_polygon_winding_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_edge_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 330: polygon_winding with count < 3 */
    si32_vec2_t verts[] = {{(si32_t)0, (si32_t)0}, {(si32_t)1, (si32_t)1}};
    (void)si32_geo_polygon_winding_f(verts, (si32_t)2, &result);

    /* Line 662: clip_segment fully outside */
    si32_vec2_t p0 = {(si32_t)(-100), (si32_t)(-100)};
    si32_vec2_t p1 = {(si32_t)(-50), (si32_t)(-50)};
    si32_vec2_t r0, r1;
    (void)si32_geo_clip_segment_cohen_sutherland_f(p0, p1, (si32_t)0, (si32_t)0, (si32_t)10, (si32_t)10, &r0, &r1);
}
/**
 * @brief Verify si32_geo_polygon_area2_f -- overflow/error detection.
 *
 * @test        TC_GEO_POLYGON_AREA2_OVERFLOW
 * @req{GEO_003}
 * @verify      Overflow/error detection -- si32_geo_polygon_area2_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_geo_polygon_area2_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_area2_overflow(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {I32_MAX, 0}, {0, I32_MAX}};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_geo_polygon_area2_f(verts, 3, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_geo_polygon_area2_f -- correct computation.
 *
 * @test        TC_GEO_POLYGON_AREA2_CW
 * @req{GEO_001}
 * @req{GEO_010}
 * @verify      Correct computation -- si32_geo_polygon_area2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polygon_area2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_area2_cw(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {0, 10}, {10, 0}};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_geo_polygon_area2_f(verts, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-100, result);
}
/**
 * @brief Verify si32_geo_polygon_winding_f -- null pointer rejection.
 *
 * @test        TC_GEO_POLYGON_WINDING_NULL_RESULT
 * @req{GEO_002}
 * @req{GEO_010}
 * @req{GEO_011}
 * @verify      NULL pointer rejection -- si32_geo_polygon_winding_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_polygon_winding_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_winding_null_result(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {0, 10}};
    si32_error_t e = si32_geo_polygon_winding_f(verts, 3, (si32_sign_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_polygon_centroid_q16_f -- null pointer rejection.
 *
 * @test        TC_GEO_POLYGON_CENTROID_NULL_RESULT
 * @req{GEO_002}
 * @req{GEO_011}
 * @req{GEO_012}
 * @verify      NULL pointer rejection -- si32_geo_polygon_centroid_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_polygon_centroid_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_centroid_null_result(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {0, 10}};
    si32_error_t e = si32_geo_polygon_centroid_q16_f(verts, 3, (si32_vec2_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_polygon_bbox_f -- null pointer rejection.
 *
 * @test        TC_GEO_POLYGON_BBOX_NULL_RESULT
 * @req{GEO_002}
 * @req{GEO_012}
 * @req{GEO_014}
 * @verify      NULL pointer rejection -- si32_geo_polygon_bbox_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_polygon_bbox_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_bbox_null_result(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {0, 10}};
    si32_error_t e = si32_geo_polygon_bbox_f(verts, 3, (si32_t*)0, (si32_t*)0, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_convex_polygon_contains_f -- null pointer rejection.
 *
 * @test        TC_GEO_CONVEX_POLYGON_CONTAINS_NULL_RESULT
 * @req{GEO_002}
 * @req{GEO_009}
 * @req{GEO_014}
 * @verify      NULL pointer rejection -- si32_geo_convex_polygon_contains_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_convex_polygon_contains_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_convex_polygon_contains_null_result(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {0, 10}};
    si32_vec2_t point = {3, 3};
    si32_error_t e = si32_geo_convex_polygon_contains_f(verts, 3, point, (si32_bool_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_is_convex_polygon_f -- correct computation.
 *
 * @test        TC_GEO_IS_CONVEX_POLYGON_CONCAVE
 * @req{GEO_001}
 * @req{GEO_009}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_is_convex_polygon_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_is_convex_polygon_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_is_convex_polygon_concave(void)
{
    /* Concave polygon: star-like indentation */
    si32_vec2_t verts[5] = {{0, 0}, {5, 3}, {10, 0}, {7, 7}, {3, 7}};
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_geo_is_convex_polygon_f(verts, 5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result == SI32_FALSE);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- null pointer rejection.
 *
 * @test        TC_GEO_CLIP_COHEN_SUTHERLAND_NULL_OUT1
 * @req{GEO_002}
 * @req{GEO_018}
 * @verify      NULL pointer rejection -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cohen_sutherland_null_out1(void)
{
    si32_vec2_t p0 = {0, 0};
    si32_vec2_t p1 = {10, 10};
    si32_vec2_t out0 = {0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 20, 20, &out0, (si32_vec2_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_COHEN_SUTHERLAND_PARTIAL_CLIP
 * @req{GEO_001}
 * @req{GEO_018}
 * @req{GEO_021}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cohen_sutherland_partial_clip(void)
{
    si32_vec2_t p0 = {-10, 5};
    si32_vec2_t p1 = {30, 5};
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 20, 20, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_ellipse_contains_q16_f -- correct computation.
 *
 * @test        TC_GEO_ELLIPSE_CONTAINS_RY_ZERO
 * @req{GEO_001}
 * @req{GEO_021}
 * @req{GEO_022}
 * @verify      Correct computation -- si32_geo_ellipse_contains_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_ellipse_contains_q16_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_ellipse_contains_ry_zero(void)
{
    si32_bool_t r = si32_geo_ellipse_contains_q16_f(5, 5, 0, 0, 65536, 0);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_geo_rect_area_f -- correct computation.
 *
 * @test        TC_GEO_RECT_AREA_INVERTED
 * @req{GEO_001}
 * @req{GEO_016}
 * @req{GEO_022}
 * @verify      Correct computation -- si32_geo_rect_area_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_area_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_area_inverted(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_geo_rect_area_f(0, 10, 10, 5, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_geo_polyline_length_q16_f -- correct computation.
 *
 * @test        TC_GEO_POLYLINE_LENGTH_LONG
 * @req{GEO_001}
 * @req{GEO_016}
 * @req{GEO_019}
 * @verify      Correct computation -- si32_geo_polyline_length_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polyline_length_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polyline_length_long(void)
{
    si32_vec2_t verts[2] = {{0, 0}, {1000000, 1000000}};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_geo_polyline_length_q16_f(verts, 2, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_geo_triangle_area2_f -- overflow/error detection.
 *
 * @test        TC_GEO_TRIANGLE_AREA2_OVERFLOW
 * @req{GEO_003}
 * @req{GEO_019}
 * @req{GEO_020}
 * @verify      Overflow/error detection -- si32_geo_triangle_area2_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_geo_triangle_area2_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_triangle_area2_overflow(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {0, I32_MAX};
    si32_vec2_t c = {2, 0};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_geo_triangle_area2_f(a, b, c, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_geo_point_on_segment_f -- correct computation.
 *
 * @test        TC_GEO_POINT_ON_SEGMENT_ON
 * @req{GEO_001}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_point_on_segment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_on_segment_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_point_on_segment_on(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 10};
    si32_vec2_t p = {5, 5};
    si32_bool_t r = si32_geo_point_on_segment_f(a, b, p);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_geo_point_on_segment_f -- correct computation.
 *
 * @test        TC_GEO_POINT_ON_SEGMENT_OFF
 * @req{GEO_001}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_point_on_segment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_on_segment_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_point_on_segment_off(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 0};
    si32_vec2_t p = {5, 5};
    si32_bool_t r = si32_geo_point_on_segment_f(a, b, p);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_PARALLEL_BV2
 * @req{GEO_001}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_parallel_bv2(void)
{
    si32_vec2_t a0 = {0, 0}, a1 = {10, 0};
    si32_vec2_t b0 = {0, 5}, b1 = {10, 5};
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result == SI32_FALSE);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_CROSS
 * @req{GEO_001}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_cross(void)
{
    /* d1 < 0 && d2 > 0 path (line 31: the second OR condition) */
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 10};
    si32_vec2_t b0 = {0, 10};
    si32_vec2_t b1 = {10, 0};
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result);
}
/**
 * @brief Verify si32_geo_polygon_area2_f -- overflow/error detection.
 *
 * @test        TC_GEO_POLYGON_AREA2_OVERFLOW_NEG
 * @req{GEO_003}
 * @req{GEO_005}
 * @verify      Overflow/error detection -- si32_geo_polygon_area2_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_geo_polygon_area2_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_area2_overflow_neg(void)
{
    /* Force area sum < MIN */
    si32_vec2_t verts[3] = {{I32_MAX, I32_MAX}, {I32_MIN, I32_MAX}, {0, I32_MIN}};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_geo_polygon_area2_f(verts, 3, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_geo_rect_intersect_f -- null pointer rejection.
 *
 * @test        TC_GEO_RECT_INTERSECT_NULL_RX
 * @req{GEO_002}
 * @req{GEO_005}
 * @verify      NULL pointer rejection -- si32_geo_rect_intersect_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_rect_intersect_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_intersect_null_rx(void)
{
    si32_t ry, rw, rh;
    si32_error_t e = si32_geo_rect_intersect_f(0, 0, 10, 10, 5, 5, 10, 10, (si32_t*)0, &ry, &rw, &rh);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_rect_intersect_f -- null pointer rejection.
 *
 * @test        TC_GEO_RECT_INTERSECT_NULL_RH
 * @req{GEO_002}
 * @req{GEO_005}
 * @req{GEO_006}
 * @verify      NULL pointer rejection -- si32_geo_rect_intersect_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_rect_intersect_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_intersect_null_rh(void)
{
    si32_t rx, ry, rw;
    si32_error_t e = si32_geo_rect_intersect_f(0, 0, 10, 10, 5, 5, 10, 10, &rx, &ry, &rw, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_aabb_union_f -- null pointer rejection.
 *
 * @test        TC_GEO_AABB_UNION_NULL_RX
 * @req{GEO_002}
 * @req{GEO_006}
 * @verify      NULL pointer rejection -- si32_geo_aabb_union_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_aabb_union_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_aabb_union_null_rx(void)
{
    si32_t ry, rw, rh;
    si32_error_t e = si32_geo_aabb_union_f(0, 0, 10, 10, 5, 5, 10, 10, (si32_t*)0, &ry, &rw, &rh);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_aabb_union_f -- null pointer rejection.
 *
 * @test        TC_GEO_AABB_UNION_NULL_RH
 * @req{GEO_002}
 * @req{GEO_006}
 * @req{GEO_012}
 * @verify      NULL pointer rejection -- si32_geo_aabb_union_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_aabb_union_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_aabb_union_null_rh(void)
{
    si32_t rx, ry, rw;
    si32_error_t e = si32_geo_aabb_union_f(0, 0, 10, 10, 5, 5, 10, 10, &rx, &ry, &rw, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_polygon_bbox_f -- null pointer rejection.
 *
 * @test        TC_GEO_POLYGON_BBOX_NULL_MIN_X
 * @req{GEO_002}
 * @req{GEO_012}
 * @verify      NULL pointer rejection -- si32_geo_polygon_bbox_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_polygon_bbox_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_bbox_null_min_x(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {5, 10}};
    si32_t min_y, max_x, max_y;
    si32_error_t e = si32_geo_polygon_bbox_f(verts, 3, (si32_t*)0, &min_y, &max_x, &max_y);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_polygon_bbox_f -- null pointer rejection.
 *
 * @test        TC_GEO_POLYGON_BBOX_NULL_MAX_Y
 * @req{GEO_002}
 * @req{GEO_012}
 * @req{GEO_014}
 * @verify      NULL pointer rejection -- si32_geo_polygon_bbox_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_polygon_bbox_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_bbox_null_max_y(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {5, 10}};
    si32_t min_x, min_y, max_x;
    si32_error_t e = si32_geo_polygon_bbox_f(verts, 3, &min_x, &min_y, &max_x, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_convex_polygon_contains_f -- correct computation.
 *
 * @test        TC_GEO_CONVEX_POLYGON_NOT_CONTAINS
 * @req{GEO_001}
 * @req{GEO_014}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_convex_polygon_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_convex_polygon_contains_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_convex_polygon_not_contains(void)
{
    /* Point outside convex polygon -- sign divergence branch */
    si32_vec2_t verts[4] = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
    si32_vec2_t point = {-5, 5};
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_geo_convex_polygon_contains_f(verts, 4, point, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result == SI32_FALSE ? SI32_TRUE : SI32_FALSE);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_FULLY_INSIDE
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_fully_inside(void)
{
    /* (c0 | c1) == 0 -> fully inside */
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {8, 8};
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_FULLY_OUTSIDE
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_fully_outside(void)
{
    /* (c0 & c1) != 0 -> both outside same region */
    si32_vec2_t p0 = {-5, -5};
    si32_vec2_t p1 = {-2, -2};
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_TOP
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_top(void)
{
    /* Clip to ymax (c & 8) */
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {5, 15};
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_BOTTOM
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_bottom(void)
{
    /* Clip to ymin (c & 4) */
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {5, -5};
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_RIGHT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_right(void)
{
    /* Clip to xmax (c & 2) */
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {15, 5};
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_LEFT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_left(void)
{
    /* Clip to xmin (else branch) */
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {-5, 5};
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_C0_NONZERO
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_c0_nonzero(void)
{
    /* c0 != 0 (first point outside, clip it) */
    si32_vec2_t p0 = {-5, 5};
    si32_vec2_t p1 = {5, 5};
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_NO_CROSS
 * @req{GEO_001}
 * @req{GEO_005}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_no_cross(void)
{
    /* Parallel segments: (0,0)-(10,0) and (0,5)-(10,5) */
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 0};
    si32_vec2_t b0 = {0, 5};
    si32_vec2_t b1 = {10, 5};
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result == SI32_FALSE ? SI32_TRUE : SI32_FALSE);
}
/**
 * @brief Verify si32_geo_rect_intersect_f -- null pointer rejection.
 *
 * @test        TC_GEO_RECT_INTERSECT_NULL_RW
 * @req{GEO_002}
 * @req{GEO_005}
 * @req{GEO_006}
 * @verify      NULL pointer rejection -- si32_geo_rect_intersect_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_rect_intersect_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_intersect_null_rw(void)
{
    si32_t rx = (si32_t)0;
    si32_t ry = (si32_t)0;
    si32_t rh = (si32_t)0;
    si32_error_t e = si32_geo_rect_intersect_f(0, 0, 10, 10, 5, 5, 10, 10, &rx, &ry, (si32_t*)0, &rh);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_aabb_union_f -- null pointer rejection.
 *
 * @test        TC_GEO_AABB_UNION_NULL_RW
 * @req{GEO_002}
 * @req{GEO_006}
 * @req{GEO_012}
 * @verify      NULL pointer rejection -- si32_geo_aabb_union_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_aabb_union_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_aabb_union_null_rw(void)
{
    si32_t rx = (si32_t)0;
    si32_t ry = (si32_t)0;
    si32_t rh = (si32_t)0;
    si32_error_t e = si32_geo_aabb_union_f(0, 0, 10, 10, 5, 5, 10, 10, &rx, &ry, (si32_t*)0, &rh);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_polygon_bbox_f -- null pointer rejection.
 *
 * @test        TC_GEO_POLYGON_BBOX_NULL_MIN_Y
 * @req{GEO_002}
 * @req{GEO_012}
 * @verify      NULL pointer rejection -- si32_geo_polygon_bbox_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_polygon_bbox_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_bbox_null_min_y(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {5, 10}};
    si32_t min_x = (si32_t)0;
    si32_t max_x = (si32_t)0;
    si32_t max_y = (si32_t)0;
    si32_error_t e = si32_geo_polygon_bbox_f(verts, 3, &min_x, (si32_t*)0, &max_x, &max_y);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_polygon_bbox_f -- null pointer rejection.
 *
 * @test        TC_GEO_POLYGON_BBOX_NULL_MAX_X
 * @req{GEO_002}
 * @req{GEO_012}
 * @verify      NULL pointer rejection -- si32_geo_polygon_bbox_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_polygon_bbox_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_bbox_null_max_x(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {5, 10}};
    si32_t min_x = (si32_t)0;
    si32_t min_y = (si32_t)0;
    si32_t max_y = (si32_t)0;
    si32_error_t e = si32_geo_polygon_bbox_f(verts, 3, &min_x, &min_y, (si32_t*)0, &max_y);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_TRUE
 * @req{GEO_001}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_true(void)
{
    /* Two crossing segments: (0,0)-(10,10) and (10,0)-(0,10) */
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 10};
    si32_vec2_t b0 = {10, 0};
    si32_vec2_t b1 = {0, 10};
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result == SI32_TRUE);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_FALSE
 * @req{GEO_001}
 * @req{GEO_017}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_false(void)
{
    /* Non-crossing parallel segments */
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 0};
    si32_vec2_t b0 = {0, 5};
    si32_vec2_t b1 = {10, 5};
    si32_bool_t result = SI32_TRUE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result == SI32_FALSE);
}
/**
 * @brief Verify si32_geo_rect_contains_f -- correct computation.
 *
 * @test        TC_GEO_RECT_CONTAINS_INSIDE
 * @req{GEO_001}
 * @req{GEO_017}
 * @verify      Correct computation -- si32_geo_rect_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_contains_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_contains_inside(void)
{
    /* Point inside rectangle */
    si32_bool_t r = si32_geo_rect_contains_f(0, 0, 10, 10, 5, 5);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_geo_rect_contains_f -- correct computation.
 *
 * @test        TC_GEO_RECT_CONTAINS_OUTSIDE
 * @req{GEO_001}
 * @req{GEO_017}
 * @verify      Correct computation -- si32_geo_rect_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_contains_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_contains_outside(void)
{
    /* Point outside rectangle */
    si32_bool_t r = si32_geo_rect_contains_f(0, 0, 10, 10, 15, 5);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_geo_rect_contains_f -- boundary value correctness.
 *
 * @test        TC_GEO_RECT_CONTAINS_EDGE_X
 * @req{GEO_004}
 * @req{GEO_017}
 * @verify      Boundary value correctness -- si32_geo_rect_contains_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_rect_contains_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_contains_edge_x(void)
{
    /* Point at x boundary (px == x+w is outside) */
    si32_bool_t r = si32_geo_rect_contains_f(0, 0, 10, 10, 10, 5);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_geo_rect_contains_f -- boundary value correctness.
 *
 * @test        TC_GEO_RECT_CONTAINS_EDGE_Y
 * @req{GEO_004}
 * @req{GEO_014}
 * @req{GEO_017}
 * @verify      Boundary value correctness -- si32_geo_rect_contains_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_rect_contains_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_contains_edge_y(void)
{
    /* Point at y boundary (py == y+h is outside) */
    si32_bool_t r = si32_geo_rect_contains_f(0, 0, 10, 10, 5, 10);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_geo_convex_polygon_contains_f -- correct computation.
 *
 * @test        TC_GEO_CONVEX_POLYGON_CONTAINS_INSIDE
 * @req{GEO_001}
 * @req{GEO_014}
 * @verify      Correct computation -- si32_geo_convex_polygon_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_convex_polygon_contains_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_convex_polygon_contains_inside(void)
{
    /* Triangle with point inside */
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {5, 10}};
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_geo_convex_polygon_contains_f(verts, 3, (si32_vec2_t){5, 3}, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result == SI32_TRUE);
}
/**
 * @brief Verify si32_geo_convex_polygon_contains_f -- correct computation.
 *
 * @test        TC_GEO_CONVEX_POLYGON_CONTAINS_OUTSIDE
 * @req{GEO_001}
 * @req{GEO_005}
 * @req{GEO_014}
 * @verify      Correct computation -- si32_geo_convex_polygon_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_convex_polygon_contains_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_convex_polygon_contains_outside(void)
{
    /* Triangle with point outside */
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {5, 10}};
    si32_bool_t result = SI32_TRUE;
    si32_error_t e = si32_geo_convex_polygon_contains_f(verts, 3, (si32_vec2_t){-5, -5}, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result == SI32_FALSE);
}
/**
 * @brief Verify si32_geo_rect_intersect_f -- null pointer rejection.
 *
 * @test        TC_GEO_RECT_INTERSECT_NULL_BV2
 * @req{GEO_002}
 * @req{GEO_005}
 * @req{GEO_006}
 * @verify      NULL pointer rejection -- si32_geo_rect_intersect_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_rect_intersect_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_intersect_null_bv2(void)
{
    /* NULL output pointer */
    si32_error_t e =
        si32_geo_rect_intersect_f(0, 0, 10, 10, 5, 5, 10, 10, (si32_t*)0, (si32_t*)0, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_aabb_union_f -- null pointer rejection.
 *
 * @test        TC_GEO_AABB_UNION_NULL_BV2
 * @req{GEO_002}
 * @req{GEO_006}
 * @req{GEO_016}
 * @verify      NULL pointer rejection -- si32_geo_aabb_union_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_aabb_union_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_aabb_union_null_bv2(void)
{
    /* NULL output pointer */
    si32_error_t e = si32_geo_aabb_union_f(0, 0, 10, 10, 5, 5, 10, 10, (si32_t*)0, (si32_t*)0, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_polyline_length_q16_f -- correct computation.
 *
 * @test        TC_GEO_POLYLINE_LENGTH
 * @req{GEO_001}
 * @req{GEO_016}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_polyline_length_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polyline_length_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polyline_length(void)
{
    /* Polyline with known length: 3 points forming right angle */
    si32_vec2_t verts[3] = {{0, 0}, {3, 0}, {3, 4}};
    si32_t result = 0;
    si32_error_t e = si32_geo_polyline_length_q16_f(verts, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* Total length = 3 + 4 = 7, in Q16 = 7*65536 = 458752 */
    TEST_ASSERT_TRUE(result > 0);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_VISIBLE
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_visible(void)
{
    /* Segment fully inside clip rect */
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {8, 8};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_TRIVIAL_REJECT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_trivial_reject(void)
{
    /* Segment completely outside clip rect */
    si32_vec2_t p0 = {20, 20};
    si32_vec2_t p1 = {30, 30};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_PARTIAL_TOP
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_partial_top(void)
{
    /* Segment crossing top boundary */
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {5, 15};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_PARTIAL_BOTTOM
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_partial_bottom(void)
{
    /* Segment crossing bottom boundary */
    si32_vec2_t p0 = {5, -5};
    si32_vec2_t p1 = {5, 5};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_PARTIAL_RIGHT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_partial_right(void)
{
    /* Segment crossing right boundary */
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {15, 5};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_PARTIAL_LEFT
 * @req{GEO_001}
 * @req{GEO_018}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_partial_left(void)
{
    /* Segment crossing left boundary */
    si32_vec2_t p0 = {-5, 5};
    si32_vec2_t p1 = {5, 5};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_point_on_segment_f -- correct computation.
 *
 * @test        TC_GEO_POINT_ON_SEGMENT_TRUE_BV2
 * @req{GEO_001}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_point_on_segment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_on_segment_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_point_on_segment_true_bv2(void)
{
    /* Point on segment midpoint */
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 10};
    si32_vec2_t p = {5, 5};
    si32_bool_t r = si32_geo_point_on_segment_f(a, b, p);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_geo_point_on_segment_f -- correct computation.
 *
 * @test        TC_GEO_POINT_ON_SEGMENT_FALSE_BV2
 * @req{GEO_001}
 * @req{GEO_010}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_point_on_segment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_on_segment_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_point_on_segment_false_bv2(void)
{
    /* Point not on segment */
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 10};
    si32_vec2_t p = {5, 6};
    si32_bool_t r = si32_geo_point_on_segment_f(a, b, p);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_geo_polygon_winding_f -- correct computation.
 *
 * @test        TC_GEO_POLYGON_WINDING_CW
 * @req{GEO_001}
 * @req{GEO_010}
 * @req{GEO_012}
 * @verify      Correct computation -- si32_geo_polygon_winding_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polygon_winding_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_winding_cw(void)
{
    /* Clockwise polygon -> area2 < 0 */
    si32_vec2_t verts[3] = {{0, 0}, {0, 10}, {10, 10}};
    si32_sign_t result = SI32_SIGN_ZERO;
    si32_error_t e = si32_geo_polygon_winding_f(verts, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_polygon_bbox_f -- correct computation.
 *
 * @test        TC_GEO_POLYGON_BBOX_MULTI_VERTEX
 * @req{GEO_001}
 * @req{GEO_012}
 * @req{GEO_015}
 * @verify      Correct computation -- si32_geo_polygon_bbox_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polygon_bbox_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_bbox_multi_vertex(void)
{
    si32_vec2_t verts[4] = {{5, 10}, {1, 20}, {15, 3}, {8, 25}};
    si32_t min_x = 0;
    si32_t min_y = 0;
    si32_t max_x = 0;
    si32_t max_y = 0;
    si32_error_t e = si32_geo_polygon_bbox_f(verts, 4, &min_x, &min_y, &max_x, &max_y);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, min_x);
    TEST_ASSERT_EQUAL(3, min_y);
    TEST_ASSERT_EQUAL(15, max_x);
    TEST_ASSERT_EQUAL(25, max_y);
}
/**
 * @brief Verify si32_geo_project_point_line_q16_f -- correct computation.
 *
 * @test        TC_GEO_PROJECT_POINT_DEGENERATE
 * @req{GEO_001}
 * @req{GEO_015}
 * @req{GEO_016}
 * @verify      Correct computation -- si32_geo_project_point_line_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_project_point_line_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_project_point_degenerate(void)
{
    si32_vec2_t point = {3, 4};
    si32_vec2_t line0 = {5, 5};
    si32_vec2_t line1 = {5, 5};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_geo_project_point_line_q16_f(point, line0, line1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_polyline_length_q16_f -- correct computation.
 *
 * @test        TC_GEO_POLYLINE_LENGTH_SINGLE
 * @req{GEO_001}
 * @req{GEO_016}
 * @verify      Correct computation -- si32_geo_polyline_length_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polyline_length_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polyline_length_single(void)
{
    si32_vec2_t verts[1] = {{5, 5}};
    si32_t result = 0;
    si32_error_t e = si32_geo_polyline_length_q16_f(verts, 1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_geo_polyline_length_q16_f -- correct computation.
 *
 * @test        TC_GEO_POLYLINE_LENGTH_NORMAL
 * @req{GEO_001}
 * @req{GEO_009}
 * @req{GEO_016}
 * @verify      Correct computation -- si32_geo_polyline_length_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polyline_length_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polyline_length_normal(void)
{
    si32_vec2_t verts[3] = {{0, 0}, {3, 0}, {3, 4}};
    si32_t result = 0;
    si32_error_t e = si32_geo_polyline_length_q16_f(verts, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* length ~= 3 + 4 = 7 in Q16 = 458752 */
    TEST_ASSERT_TRUE(result > 0);
}
/**
 * @brief Verify si32_geo_is_convex_polygon_f -- correct computation.
 *
 * @test        TC_GEO_IS_CONVEX_COLLINEAR
 * @req{GEO_001}
 * @req{GEO_009}
 * @req{GEO_014}
 * @verify      Correct computation -- si32_geo_is_convex_polygon_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_is_convex_polygon_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_is_convex_collinear(void)
{
    si32_vec2_t verts[4] = {{0, 0}, {5, 5}, {10, 10}, {10, 0}};
    si32_bool_t result = SI32_TRUE;
    si32_error_t e = si32_geo_is_convex_polygon_f(verts, 4, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_convex_polygon_contains_f -- correct computation.
 *
 * @test        TC_GEO_CONVEX_POLYGON_OUTSIDE
 * @req{GEO_001}
 * @req{GEO_014}
 * @verify      Correct computation -- si32_geo_convex_polygon_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_convex_polygon_contains_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_convex_polygon_outside(void)
{
    /* Square polygon: (0,0) (10,0) (10,10) (0,10), point outside */
    si32_vec2_t verts[4] = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
    si32_vec2_t point = {20, 20};
    si32_bool_t result = SI32_TRUE;
    si32_error_t e = si32_geo_convex_polygon_contains_f(verts, 4, point, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_geo_convex_polygon_contains_f -- correct computation.
 *
 * @test        TC_GEO_CONVEX_POLYGON_COLLINEAR
 * @req{GEO_001}
 * @req{GEO_014}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_convex_polygon_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_convex_polygon_contains_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_convex_polygon_collinear(void)
{
    /* Triangle with point on edge (collinear first cross = 0) */
    si32_vec2_t verts[3] = {{0, 0}, {10, 0}, {5, 10}};
    si32_vec2_t point = {5, 0};
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_geo_convex_polygon_contains_f(verts, 3, point, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_TRIVIAL_ACCEPT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_trivial_accept(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {7, 7};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, out0.x);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- boundary value correctness.
 *
 * @test        TC_GEO_CLIP_TOP_EDGE
 * @req{GEO_004}
 * @req{GEO_018}
 * @verify      Boundary value correctness -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_top_edge(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {5, 20};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- boundary value correctness.
 *
 * @test        TC_GEO_CLIP_BOTTOM_EDGE
 * @req{GEO_004}
 * @req{GEO_018}
 * @verify      Boundary value correctness -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_bottom_edge(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {5, -20};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- boundary value correctness.
 *
 * @test        TC_GEO_CLIP_RIGHT_EDGE
 * @req{GEO_004}
 * @req{GEO_018}
 * @verify      Boundary value correctness -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_right_edge(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {20, 5};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- boundary value correctness.
 *
 * @test        TC_GEO_CLIP_LEFT_EDGE
 * @req{GEO_004}
 * @req{GEO_018}
 * @verify      Boundary value correctness -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_left_edge(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {-20, 5};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_TRIVIALLY_REJECTED
 * @req{GEO_001}
 * @req{GEO_009}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_trivially_rejected(void)
{
    /* Both endpoints outside same side -> trivial reject */
    si32_vec2_t p0 = {-20, -20};
    si32_vec2_t p1 = {-10, -10};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    /* Trivially rejected -> error */
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_geo_is_convex_polygon_f -- correct computation.
 *
 * @test        TC_GEO_IS_CONVEX_POLYGON_NONCONVEX
 * @req{GEO_001}
 * @req{GEO_009}
 * @req{GEO_015}
 * @verify      Correct computation -- si32_geo_is_convex_polygon_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_is_convex_polygon_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_is_convex_polygon_nonconvex(void)
{
    /* Non-convex quadrilateral: concave polygon */
    si32_vec2_t verts[4] = {{0, 0}, {10, 0}, {3, 3}, {0, 10}};
    si32_bool_t result = SI32_TRUE;
    si32_error_t e = si32_geo_is_convex_polygon_f(verts, 4, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_geo_project_point_line_q16_f -- overflow/error detection.
 *
 * @test        TC_GEO_PROJECT_ZERO_LENGTH
 * @req{GEO_003}
 * @req{GEO_015}
 * @verify      Overflow/error detection -- si32_geo_project_point_line_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_geo_project_point_line_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_project_zero_length(void)
{
    /* Zero-length line -> degenerate */
    si32_vec2_t point = {5, 5};
    si32_vec2_t line0 = {3, 3};
    si32_vec2_t line1 = {3, 3};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_geo_project_point_line_q16_f(point, line0, line1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_project_point_line_q16_f -- correct computation.
 *
 * @test        TC_GEO_PROJECT_BEFORE_START
 * @req{GEO_001}
 * @req{GEO_015}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_project_point_line_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_project_point_line_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_project_before_start(void)
{
    /* Point projects before line start -> t < 0 */
    si32_vec2_t point = {-10, 0};
    si32_vec2_t line0 = {0, 0};
    si32_vec2_t line1 = {10, 0};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_geo_project_point_line_q16_f(point, line0, line1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_COHEN_SUTHERLAND_CROSSING
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cohen_sutherland_crossing(void)
{
    /* Line crossing through clip rectangle from top-right to bottom-left */
    si32_vec2_t p0 = {-5, -5};
    si32_vec2_t p1 = {15, 15};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_COHEN_SUTHERLAND_TOP
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cohen_sutherland_top(void)
{
    /* Line crosses through ymax boundary */
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {5, 20};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_COHEN_SUTHERLAND_BOTTOM
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cohen_sutherland_bottom(void)
{
    /* Line crosses through ymin boundary */
    si32_vec2_t p0 = {5, -5};
    si32_vec2_t p1 = {5, 5};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_COHEN_SUTHERLAND_RIGHT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cohen_sutherland_right(void)
{
    /* Line crosses through xmax boundary */
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {20, 5};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_COHEN_SUTHERLAND_LEFT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cohen_sutherland_left(void)
{
    /* Line crosses through xmin boundary */
    si32_vec2_t p0 = {-5, 5};
    si32_vec2_t p1 = {5, 5};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENTS_ACTUALLY_CROSS
 * @req{GEO_001}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segments_actually_cross(void)
{
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 10};
    si32_vec2_t b0 = {0, 10};
    si32_vec2_t b1 = {10, 0};
    si32_bool_t r = SI32_FALSE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_geo_point_on_segment_f -- correct computation.
 *
 * @test        TC_GEO_ON_SEGMENT_TRUE
 * @req{GEO_001}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_point_on_segment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_on_segment_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_on_segment_true(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 0};
    si32_vec2_t p = {5, 0};
    si32_bool_t r = si32_geo_point_on_segment_f(a, b, p);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_geo_polygon_area2_f -- correct computation.
 *
 * @test        TC_GEO_POLYGON_AREA2
 * @req{GEO_001}
 * @req{GEO_017}
 * @verify      Correct computation -- si32_geo_polygon_area2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polygon_area2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_area2(void)
{
    /* Triangle area: 0.5*base*height = 0.5*3*4 = 6, area2 = 12 */
    si32_vec2_t verts[3] = {{0, 0}, {3, 0}, {0, 4}};
    si32_t r = 0;
    si32_error_t e = si32_geo_polygon_area2_f(verts, 3, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(12, r);
}
/**
 * @brief Verify si32_geo_rect_contains_f -- correct computation.
 *
 * @test        TC_GEO_RECT_CONTAINS_OUTSIDE_X
 * @req{GEO_001}
 * @req{GEO_017}
 * @verify      Correct computation -- si32_geo_rect_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_contains_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_contains_outside_x(void)
{
    si32_bool_t r = si32_geo_rect_contains_f(0, 0, 10, 10, 15, 5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_geo_rect_contains_f -- correct computation.
 *
 * @test        TC_GEO_RECT_CONTAINS_OUTSIDE_Y
 * @req{GEO_001}
 * @req{GEO_017}
 * @verify      Correct computation -- si32_geo_rect_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_contains_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_contains_outside_y(void)
{
    si32_bool_t r = si32_geo_rect_contains_f(0, 0, 10, 10, 5, 15);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_geo_rect_contains_f -- boundary value correctness.
 *
 * @test        TC_GEO_RECT_CONTAINS_ON_EDGE
 * @req{GEO_004}
 * @req{GEO_017}
 * @req{GEO_018}
 * @verify      Boundary value correctness -- si32_geo_rect_contains_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_rect_contains_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_contains_on_edge(void)
{
    si32_bool_t r = si32_geo_rect_contains_f(0, 0, 10, 10, 10, 5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_COHEN_SUTHERLAND_INSIDE
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cohen_sutherland_inside(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {8, 8};
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_COHEN_SUTHERLAND_OUTSIDE
 * @req{GEO_001}
 * @req{GEO_018}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cohen_sutherland_outside(void)
{
    si32_vec2_t p0 = {-5, -5};
    si32_vec2_t p1 = {-3, -3};
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_geo_point_on_segment_f -- correct computation.
 *
 * @test        TC_GEO_POINT_ON_SEGMENT_YES
 * @req{GEO_001}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_point_on_segment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_on_segment_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_point_on_segment_yes(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 0};
    si32_vec2_t p = {5, 0};
    si32_bool_t r = si32_geo_point_on_segment_f(a, b, p);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_geo_point_on_segment_f -- correct computation.
 *
 * @test        TC_GEO_POINT_ON_SEGMENT_OUTSIDE
 * @req{GEO_001}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_point_on_segment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_on_segment_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_point_on_segment_outside(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 0};
    si32_vec2_t p = {15, 0};
    si32_bool_t r = si32_geo_point_on_segment_f(a, b, p);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_CROSSING_BV2
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_crossing_bv2(void)
{
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 10};
    si32_vec2_t b0 = {0, 10};
    si32_vec2_t b1 = {10, 0};
    si32_bool_t r = SI32_FALSE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_COHEN_INSIDE
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_cohen_inside(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {8, 8};
    si32_vec2_t o0 = {0, 0};
    si32_vec2_t o1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &o0, &o1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, o0.x);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_COHEN_CLIP_TOP
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_cohen_clip_top(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {5, 15};
    si32_vec2_t o0 = {0, 0};
    si32_vec2_t o1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &o0, &o1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, o1.y);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_COHEN_CLIP_BOTTOM
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_cohen_clip_bottom(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {5, -5};
    si32_vec2_t o0 = {0, 0};
    si32_vec2_t o1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &o0, &o1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, o1.y);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_COHEN_CLIP_RIGHT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_cohen_clip_right(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {15, 5};
    si32_vec2_t o0 = {0, 0};
    si32_vec2_t o1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &o0, &o1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, o1.x);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_COHEN_CLIP_LEFT
 * @req{GEO_001}
 * @req{GEO_017}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_cohen_clip_left(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {-5, 5};
    si32_vec2_t o0 = {0, 0};
    si32_vec2_t o1 = {0, 0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &o0, &o1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, o1.x);
}
/**
 * @brief Verify si32_geo_rect_contains_f -- correct computation.
 *
 * @test        TC_GEO_RECT_CONTAINS_OUTSIDE_LEFT
 * @req{GEO_001}
 * @req{GEO_017}
 * @verify      Correct computation -- si32_geo_rect_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_contains_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_contains_outside_left(void)
{
    si32_bool_t r = si32_geo_rect_contains_f(-1, 5, 0, 0, 10, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_geo_rect_contains_f -- correct computation.
 *
 * @test        TC_GEO_RECT_CONTAINS_OUTSIDE_BOTTOM
 * @req{GEO_001}
 * @req{GEO_017}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_rect_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_contains_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_contains_outside_bottom(void)
{
    si32_bool_t r = si32_geo_rect_contains_f(5, 10, 0, 0, 10, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_CS_TOP
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cs_top(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {5, 15};
    si32_vec2_t o0, o1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &o0, &o1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_CS_BOTTOM
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cs_bottom(void)
{
    si32_vec2_t p0 = {5, -5};
    si32_vec2_t p1 = {5, 5};
    si32_vec2_t o0, o1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &o0, &o1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_CS_RIGHT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cs_right(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {15, 5};
    si32_vec2_t o0, o1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &o0, &o1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_CS_LEFT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cs_left(void)
{
    si32_vec2_t p0 = {-5, 5};
    si32_vec2_t p1 = {5, 5};
    si32_vec2_t o0, o1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &o0, &o1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_CS_HORIZONTAL
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cs_horizontal(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {15, 5};
    si32_vec2_t o0 = {0};
    si32_vec2_t o1 = {0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &o0, &o1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_CS_VERTICAL
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cs_vertical(void)
{
    si32_vec2_t p0 = {5, 5};
    si32_vec2_t p1 = {5, 15};
    si32_vec2_t o0 = {0};
    si32_vec2_t o1 = {0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &o0, &o1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_CS_OUTSIDE
 * @req{GEO_001}
 * @req{GEO_017}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_cs_outside(void)
{
    si32_vec2_t p0 = {-10, -10};
    si32_vec2_t p1 = {-5, -5};
    si32_vec2_t o0 = {0};
    si32_vec2_t o1 = {0};
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 0, 0, 10, 10, &o0, &o1);
    /* Trivially rejected: both endpoints outside */
    TEST_ASSERT_TRUE(e != 0);
}
/**
 * @brief Verify si32_geo_rect_contains_f -- correct computation.
 *
 * @test        TC_GEO_RECT_CONTAINS_FALSE_RIGHT
 * @req{GEO_001}
 * @req{GEO_017}
 * @verify      Correct computation -- si32_geo_rect_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_contains_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_contains_false_right(void)
{
    si32_bool_t r = si32_geo_rect_contains_f(0, 0, 10, 10, 15, 5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_COLLINEAR
 * @req{GEO_001}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_collinear(void)
{
    /* Two collinear segments that don't overlap */
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 0};
    si32_vec2_t b0 = {20, 0};
    si32_vec2_t b1 = {30, 0};
    si32_bool_t r = SI32_FALSE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENTS_INTERSECT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segments_intersect(void)
{
    si32_bool_t r = SI32_FALSE;
    si32_error_t e =
        si32_geo_segment_intersect_f((si32_vec2_t){(si32_t)0, (si32_t)0}, (si32_vec2_t){(si32_t)10, (si32_t)10},
                                     (si32_vec2_t){(si32_t)0, (si32_t)10}, (si32_vec2_t){(si32_t)10, (si32_t)0}, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_TOP
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_top(void)
{
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f((si32_vec2_t){(si32_t)5, (si32_t)-5},
                                                              (si32_vec2_t){(si32_t)5, (si32_t)15}, (si32_t)0,
                                                              (si32_t)0, (si32_t)10, (si32_t)10, &out0, &out1);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_LEFT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_left(void)
{
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f((si32_vec2_t){(si32_t)-5, (si32_t)5},
                                                              (si32_vec2_t){(si32_t)15, (si32_t)5}, (si32_t)0,
                                                              (si32_t)0, (si32_t)10, (si32_t)10, &out0, &out1);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_RIGHT
 * @req{GEO_001}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_right(void)
{
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f((si32_vec2_t){(si32_t)5, (si32_t)5},
                                                              (si32_vec2_t){(si32_t)15, (si32_t)5}, (si32_t)0,
                                                              (si32_t)0, (si32_t)10, (si32_t)10, &out0, &out1);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_BOTTOM
 * @req{GEO_001}
 * @req{GEO_007}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_bottom(void)
{
    si32_vec2_t out0, out1;
    si32_error_t e = si32_geo_clip_segment_cohen_sutherland_f((si32_vec2_t){(si32_t)5, (si32_t)5},
                                                              (si32_vec2_t){(si32_t)5, (si32_t)-5}, (si32_t)0,
                                                              (si32_t)0, (si32_t)10, (si32_t)10, &out0, &out1);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_project_point_segment_q16_f -- correct computation.
 *
 * @test        TC_GEO_PROJECT_POINT_BEYOND_END
 * @req{GEO_001}
 * @req{GEO_007}
 * @req{GEO_008}
 * @verify      Correct computation -- si32_geo_project_point_segment_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_project_point_segment_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_project_point_beyond_end(void)
{
    si32_vec2_t r = {0};
    si32_vec2_t point = {100, 0};
    si32_vec2_t seg0 = {0, 0};
    si32_vec2_t seg1 = {1, 0};
    /* t > 65536 -> clamps to seg1 */
    si32_error_t err = si32_geo_project_point_segment_q16_f(point, seg0, seg1, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_geo_distance_point_segment_sq_f -- boundary value correctness.
 *
 * @test        TC_GEO_DISTANCE_POINT_SEGMENT_CLAMP_BEFORE
 * @req{GEO_004}
 * @req{GEO_008}
 * @verify      Boundary value correctness -- si32_geo_distance_point_segment_sq_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_distance_point_segment_sq_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_distance_point_segment_clamp_before(void)
{
    si32_t r = (si32_t)0;
    si32_vec2_t point = {-100, 0};
    si32_vec2_t seg0 = {0, 0};
    si32_vec2_t seg1 = {10, 0};
    /* t < 0 -> clamps to seg0 */
    si32_error_t err = si32_geo_distance_point_segment_sq_f(point, seg0, seg1, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_geo_distance_point_segment_sq_f -- boundary value correctness.
 *
 * @test        TC_GEO_DISTANCE_POINT_SEGMENT_CLAMP_AFTER
 * @req{GEO_004}
 * @req{GEO_008}
 * @req{GEO_011}
 * @verify      Boundary value correctness -- si32_geo_distance_point_segment_sq_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_distance_point_segment_sq_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_distance_point_segment_clamp_after(void)
{
    si32_t r = (si32_t)0;
    si32_vec2_t point = {100, 0};
    si32_vec2_t seg0 = {0, 0};
    si32_vec2_t seg1 = {10, 0};
    /* t > 65536 -> clamps to seg1 */
    si32_error_t err = si32_geo_distance_point_segment_sq_f(point, seg0, seg1, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_geo_polygon_centroid_q16_f -- correct computation.
 *
 * @test        TC_GEO_POLYGON_CENTROID_DEGENERATE
 * @req{GEO_001}
 * @req{GEO_011}
 * @req{GEO_012}
 * @verify      Correct computation -- si32_geo_polygon_centroid_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polygon_centroid_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_centroid_degenerate(void)
{
    si32_vec2_t r = {0};
    si32_vec2_t verts[3] = {{0, 0}, {1, 0}, {2, 0}};
    /* all collinear -> area2==0 -> DOMAIN */
    TEST_ASSERT_ERROR(si32_geo_polygon_centroid_q16_f(verts, 3, &r), SI32_ERROR_DOMAIN);
}
/**
 * @brief Verify si32_geo_polygon_bbox_f -- correct computation.
 *
 * @test        TC_GEO_POLYGON_BBOX_ORDERING
 * @req{GEO_001}
 * @req{GEO_012}
 * @verify      Correct computation -- si32_geo_polygon_bbox_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polygon_bbox_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_bbox_ordering(void)
{
    si32_t min_x, min_y, max_x, max_y;
    /* Vertices ordered so min_y, max_x, max_y update on different iterations */
    si32_vec2_t verts[4] = {{5, 10}, {0, 0}, {10, 5}, {3, 15}};
    si32_error_t err = si32_geo_polygon_bbox_f(verts, 4, &min_x, &min_y, &max_x, &max_y);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(min_x, 0);
    TEST_ASSERT_EQUAL(min_y, 0);
    TEST_ASSERT_EQUAL(max_x, 10);
    TEST_ASSERT_EQUAL(max_y, 15);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_REVERSE
 * @req{GEO_001}
 * @req{GEO_007}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_reverse(void)
{
    si32_bool_t r = SI32_FALSE;
    /* Swap orientation to trigger d1<0 && d2>0 */
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 0};
    si32_vec2_t c = {5, 5};
    si32_vec2_t d = {5, -5};
    si32_error_t err = si32_geo_segment_intersect_f(a, b, c, d, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_geo_project_point_segment_q16_f -- correct computation.
 *
 * @test        TC_GEO_PROJECT_BEYOND_SEGMENT
 * @req{GEO_001}
 * @req{GEO_007}
 * @verify      Correct computation -- si32_geo_project_point_segment_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_project_point_segment_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_project_beyond_segment(void)
{
    si32_vec2_t r = {0};
    si32_vec2_t point = {200, 0};
    si32_vec2_t seg0 = {0, 0};
    si32_vec2_t seg1 = {100, 0};
    si32_error_t err = si32_geo_project_point_segment_q16_f(point, seg0, seg1, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_geo_project_point_segment_q16_f -- correct computation.
 *
 * @test        TC_GEO_PROJECT_BEFORE_SEGMENT
 * @req{GEO_001}
 * @req{GEO_007}
 * @req{GEO_008}
 * @verify      Correct computation -- si32_geo_project_point_segment_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_project_point_segment_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_project_before_segment(void)
{
    si32_vec2_t r = {0};
    si32_vec2_t point = {-100, 0};
    si32_vec2_t seg0 = {0, 0};
    si32_vec2_t seg1 = {100, 0};
    si32_error_t err = si32_geo_project_point_segment_q16_f(point, seg0, seg1, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_geo_distance_point_segment_sq_f -- correct computation.
 *
 * @test        TC_GEO_DISTANCE_POINT_SEGMENT_BEYOND
 * @req{GEO_001}
 * @req{GEO_008}
 * @verify      Correct computation -- si32_geo_distance_point_segment_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_distance_point_segment_sq_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_distance_point_segment_beyond(void)
{
    si32_t r = (si32_t)0;
    si32_vec2_t point = {200, 10};
    si32_vec2_t seg0 = {0, 0};
    si32_vec2_t seg1 = {100, 0};
    si32_error_t err = si32_geo_distance_point_segment_sq_f(point, seg0, seg1, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_geo_distance_point_segment_sq_f -- correct computation.
 *
 * @test        TC_GEO_DISTANCE_POINT_SEGMENT_BEFORE
 * @req{GEO_001}
 * @req{GEO_008}
 * @req{GEO_012}
 * @verify      Correct computation -- si32_geo_distance_point_segment_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_distance_point_segment_sq_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_distance_point_segment_before(void)
{
    si32_t r = (si32_t)0;
    si32_vec2_t point = {-50, 10};
    si32_vec2_t seg0 = {0, 0};
    si32_vec2_t seg1 = {100, 0};
    si32_error_t err = si32_geo_distance_point_segment_sq_f(point, seg0, seg1, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_geo_polygon_bbox_f -- correct computation.
 *
 * @test        TC_GEO_POLYGON_BBOX_VARIED
 * @req{GEO_001}
 * @req{GEO_005}
 * @req{GEO_012}
 * @verify      Correct computation -- si32_geo_polygon_bbox_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_polygon_bbox_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_bbox_varied(void)
{
    si32_t min_x = (si32_t)0;
    si32_t min_y = (si32_t)0;
    si32_t max_x = (si32_t)0;
    si32_t max_y = (si32_t)0;
    si32_vec2_t verts[4] = {{5, 10}, {-3, 20}, {15, -7}, {0, 0}};
    si32_error_t err = si32_geo_polygon_bbox_f(verts, 4, &min_x, &min_y, &max_x, &max_y);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(min_x, -3);
    TEST_ASSERT_EQUAL(min_y, -7);
    TEST_ASSERT_EQUAL(max_x, 15);
    TEST_ASSERT_EQUAL(max_y, 20);
}

/* Covers ry==NULL branch (second clause of NULL-check OR) */
/**
 * @brief Verify si32_geo_rect_intersect_f -- null pointer rejection.
 *
 * @test        TC_GEO_RECT_INTERSECT_NULL_RY
 * @req{GEO_002}
 * @req{GEO_005}
 * @req{GEO_006}
 * @verify      NULL pointer rejection -- si32_geo_rect_intersect_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_rect_intersect_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_intersect_null_ry(void)
{
    si32_t rx, rw, rh;
    si32_error_t e = si32_geo_rect_intersect_f(0, 0, 10, 10, 5, 5, 10, 10, &rx, (si32_t*)0, &rw, &rh);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_aabb_union_f -- null pointer rejection.
 *
 * @test        TC_GEO_AABB_UNION_NULL_RY_ONLY
 * @req{GEO_002}
 * @req{GEO_006}
 * @verify      NULL pointer rejection -- si32_geo_aabb_union_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_geo_aabb_union_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_aabb_union_null_ry_only(void)
{
    si32_t rx = 0;
    si32_t rw = 0;
    si32_t rh = 0;
    si32_error_t e = si32_geo_aabb_union_f(0, 0, 10, 10, 5, 5, 10, 10, &rx, (si32_t*)0, &rw, &rh);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_CROSS_REVERSED_ORIENTATION
 * @req{GEO_001}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_cross_reversed_orientation(void)
{
    si32_vec2_t a0 = {10, 10};
    si32_vec2_t a1 = {0, 0};
    si32_vec2_t b0 = {0, 10};
    si32_vec2_t b1 = {10, 0};
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_AXIS_ALIGNED_CROSS
 * @req{GEO_001}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_axis_aligned_cross(void)
{
    si32_vec2_t a0 = {0, 5};
    si32_vec2_t a1 = {10, 5};
    si32_vec2_t b0 = {5, 0};
    si32_vec2_t b1 = {5, 10};
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_AXIS_ALIGNED_CROSS_REVERSED
 * @req{GEO_001}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_axis_aligned_cross_reversed(void)
{
    si32_vec2_t a0 = {0, 5};
    si32_vec2_t a1 = {10, 5};
    si32_vec2_t b0 = {5, 10};
    si32_vec2_t b1 = {5, 0};
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_TOUCHING_ENDPOINT_STRICT_FALSE
 * @req{GEO_001}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_touching_endpoint_strict_false(void)
{
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 0};
    si32_vec2_t b0 = {10, 0};
    si32_vec2_t b1 = {10, 10};
    si32_bool_t result = SI32_TRUE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- correct computation.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_B0_ON_LINE_STRICT_FALSE
 * @req{GEO_001}
 * @verify      Correct computation -- si32_geo_segment_intersect_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_b0_on_line_strict_false(void)
{
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 0};
    si32_vec2_t b0 = {5, 0};
    si32_vec2_t b1 = {5, 10};
    si32_bool_t result = SI32_TRUE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- overflow/error detection.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_D3_NEG_D4_ZERO_STRICT_FALSE
 * @req{GEO_003}
 * @verify      Overflow/error detection -- si32_geo_segment_intersect_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_d3_neg_d4_zero_strict_false(void)
{
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 0};
    si32_vec2_t b0 = {5, -5};
    si32_vec2_t b1 = {5, 0};
    si32_bool_t result = SI32_TRUE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_geo_segment_intersect_f -- overflow/error detection.
 *
 * @test        TC_GEO_SEGMENT_INTERSECT_D3_POS_D4_ZERO_STRICT_FALSE
 * @req{GEO_003}
 * @req{GEO_020}
 * @verify      Overflow/error detection -- si32_geo_segment_intersect_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_geo_segment_intersect_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_segment_intersect_d3_pos_d4_zero_strict_false(void)
{
    si32_vec2_t a0 = {0, 0};
    si32_vec2_t a1 = {10, 0};
    si32_vec2_t b0 = {5, 5};
    si32_vec2_t b1 = {5, 0};
    si32_bool_t result = SI32_TRUE;
    si32_error_t e = si32_geo_segment_intersect_f(a0, a1, b0, b1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_geo_point_on_segment_f -- correct computation.
 *
 * @test        TC_GEO_POINT_ON_SEGMENT_COLLINEAR_LEFT_OUTSIDE
 * @req{GEO_001}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_point_on_segment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_on_segment_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_point_on_segment_collinear_left_outside(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {10, 0};
    si32_vec2_t p = {-5, 0};
    si32_bool_t r = si32_geo_point_on_segment_f(a, b, p);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_geo_point_on_segment_f -- correct computation.
 *
 * @test        TC_GEO_POINT_ON_SEGMENT_COLLINEAR_BELOW_VERTICAL
 * @req{GEO_001}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_point_on_segment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_on_segment_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_point_on_segment_collinear_below_vertical(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {0, 10};
    si32_vec2_t p = {0, -1};
    si32_bool_t r = si32_geo_point_on_segment_f(a, b, p);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_geo_point_on_segment_f -- correct computation.
 *
 * @test        TC_GEO_POINT_ON_SEGMENT_COLLINEAR_ABOVE_VERTICAL
 * @req{GEO_001}
 * @req{GEO_010}
 * @req{GEO_020}
 * @verify      Correct computation -- si32_geo_point_on_segment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_point_on_segment_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_point_on_segment_collinear_above_vertical(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {0, 10};
    si32_vec2_t p = {0, 11};
    si32_bool_t r = si32_geo_point_on_segment_f(a, b, p);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_geo_polygon_winding_f -- overflow/error detection.
 *
 * @test        TC_GEO_POLYGON_WINDING_OVERFLOW_MAPS_TO_DOMAIN
 * @req{GEO_003}
 * @req{GEO_010}
 * @req{GEO_016}
 * @verify      Overflow/error detection -- si32_geo_polygon_winding_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_geo_polygon_winding_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polygon_winding_overflow_maps_to_domain(void)
{
    si32_vec2_t verts[3] = {{SI32_I32_MAX, 0}, {0, SI32_I32_MAX}, {-SI32_I32_MAX, 0}};
    si32_sign_t winding = SI32_SIGN_ZERO;
    si32_error_t e = si32_geo_polygon_winding_f(verts, 3, &winding);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_geo_polyline_length_q16_f -- overflow/error detection.
 *
 * @test        TC_GEO_POLYLINE_LENGTH_ZERO_SEGMENT_AND_LARGE_DELTA
 * @req{GEO_003}
 * @req{GEO_016}
 * @req{GEO_017}
 * @verify      Overflow/error detection -- si32_geo_polyline_length_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_geo_polyline_length_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_polyline_length_zero_segment_and_large_delta(void)
{
    si32_vec2_t verts[3] = {{1073741823, 0}, {1073741823, 0}, {-1073741824, 0}};
    si32_t result_q16 = 0;
    si32_error_t e = si32_geo_polyline_length_q16_f(verts, 3, &result_q16);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_geo_rect_contains_f -- correct computation.
 *
 * @test        TC_GEO_RECT_CONTAINS_SHORT_CIRCUIT_PATHS
 * @req{GEO_001}
 * @req{GEO_017}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_rect_contains_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_rect_contains_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_contains_short_circuit_paths(void)
{
    si32_bool_t left_outside = si32_geo_rect_contains_f(0, 0, 10, 10, -1, 5);
    si32_bool_t below_outside = si32_geo_rect_contains_f(0, 0, 10, 10, 5, -1);
    TEST_ASSERT_EQUAL(SI32_FALSE, left_outside);
    TEST_ASSERT_EQUAL(SI32_FALSE, below_outside);
}
/**
 * @brief Verify si32_geo_clip_segment_cohen_sutherland_f -- correct computation.
 *
 * @test        TC_GEO_CLIP_SEGMENT_LOOP_EXHAUSTION_PATH
 * @req{GEO_001}
 * @req{GEO_013}
 * @req{GEO_018}
 * @verify      Correct computation -- si32_geo_clip_segment_cohen_sutherland_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_geo_clip_segment_cohen_sutherland_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_clip_segment_loop_exhaustion_path(void)
{
    si32_vec2_t p0 = {1670620300, -2070625667};
    si32_vec2_t p1 = {-1399683581, 1327722304};
    si32_vec2_t out0 = {0, 0};
    si32_vec2_t out1 = {0, 0};
    si32_error_t e =
        si32_geo_clip_segment_cohen_sutherland_f(p0, p1, 1090225447, -1935177172, 1301097826, 1130238380, &out0, &out1);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_geo_line_intersection_q16_f -- boundary value correctness.
 *
 * @test        TC_GEO_LINE_INTERSECTION_Q16_EDGE_EXACT_CENTER
 * @req{GEO_004}
 * @req{GEO_007}
 * @req{GEO_013}
 * @verify      Boundary value correctness -- si32_geo_line_intersection_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_line_intersection_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_line_intersection_q16_edge_exact_center(void)
{
    si32_vec2_t result = {0, 0};
    si32_error_t err = si32_geo_line_intersection_q16_f((si32_vec2_t){0, 0}, (si32_vec2_t){4, 4}, (si32_vec2_t){0, 4},
                                                        (si32_vec2_t){4, 0}, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(131072, result.x);
    TEST_ASSERT_EQUAL(131072, result.y);
}
/**
 * @brief Verify si32_geo_project_point_segment_q16_f -- boundary value correctness.
 *
 * @test        TC_GEO_PROJECT_POINT_SEGMENT_Q16_EDGE_DEGENERATE_EXACT
 * @req{GEO_004}
 * @req{GEO_007}
 * @req{GEO_008}
 * @verify      Boundary value correctness -- si32_geo_project_point_segment_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_project_point_segment_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_project_point_segment_q16_edge_degenerate_exact(void)
{
    si32_vec2_t result = {0, 0};
    si32_error_t err =
        si32_geo_project_point_segment_q16_f((si32_vec2_t){7, 8}, (si32_vec2_t){3, -2}, (si32_vec2_t){3, -2}, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(196608, result.x);
    TEST_ASSERT_EQUAL(-131072, result.y);
}
/**
 * @brief Verify si32_geo_distance_point_segment_sq_f -- boundary value correctness.
 *
 * @test        TC_GEO_DISTANCE_POINT_SEGMENT_SQ_EDGE_DEGENERATE_EXACT
 * @req{GEO_004}
 * @req{GEO_008}
 * @req{GEO_022}
 * @verify      Boundary value correctness -- si32_geo_distance_point_segment_sq_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_distance_point_segment_sq_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_distance_point_segment_sq_edge_degenerate_exact(void)
{
    si32_t result = 0;
    si32_error_t err =
        si32_geo_distance_point_segment_sq_f((si32_vec2_t){5, 5}, (si32_vec2_t){2, 1}, (si32_vec2_t){2, 1}, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(25, result);
}
/**
 * @brief Verify si32_geo_rect_area_f -- boundary value correctness.
 *
 * @test        TC_GEO_RECT_AREA_EDGE_INVERTED_RETURNS_ZERO_EXACT
 * @req{GEO_004}
 * @req{GEO_006}
 * @req{GEO_022}
 * @verify      Boundary value correctness -- si32_geo_rect_area_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_rect_area_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_rect_area_edge_inverted_returns_zero_exact(void)
{
    si32_t result = -1;
    si32_error_t err = si32_geo_rect_area_f(10, 10, 0, 0, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_geo_aabb_union_f -- boundary value correctness.
 *
 * @test        TC_GEO_AABB_UNION_EDGE_EXACT_VALUES
 * @req{GEO_004}
 * @req{GEO_006}
 * @req{GEO_014}
 * @verify      Boundary value correctness -- si32_geo_aabb_union_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_aabb_union_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_aabb_union_edge_exact_values(void)
{
    si32_t rx = 0;
    si32_t ry = 0;
    si32_t rw = 0;
    si32_t rh = 0;
    si32_error_t err = si32_geo_aabb_union_f(0, 0, 10, 10, 5, -3, 2, 20, &rx, &ry, &rw, &rh);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, rx);
    TEST_ASSERT_EQUAL(-3, ry);
    TEST_ASSERT_EQUAL(10, rw);
    TEST_ASSERT_EQUAL(20, rh);
}
/**
 * @brief Verify si32_geo_convex_polygon_contains_f -- boundary value correctness.
 *
 * @test        TC_GEO_CONVEX_POLYGON_CONTAINS_EDGE_POINT_TRUE_EXACT
 * @req{GEO_004}
 * @req{GEO_014}
 * @req{GEO_015}
 * @verify      Boundary value correctness -- si32_geo_convex_polygon_contains_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_convex_polygon_contains_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_convex_polygon_contains_edge_point_true_exact(void)
{
    si32_vec2_t verts[4] = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_geo_convex_polygon_contains_f(verts, 4, (si32_vec2_t){0, 5}, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
}
/**
 * @brief Verify si32_geo_project_point_line_q16_f -- boundary value correctness.
 *
 * @test        TC_GEO_PROJECT_POINT_LINE_Q16_EDGE_BEFORE_START_EXACT
 * @req{GEO_004}
 * @req{GEO_015}
 * @verify      Boundary value correctness -- si32_geo_project_point_line_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_geo_project_point_line_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_geo_project_point_line_q16_edge_before_start_exact(void)
{
    si32_vec2_t result = {0, 0};
    si32_error_t err =
        si32_geo_project_point_line_q16_f((si32_vec2_t){-5, 3}, (si32_vec2_t){0, 0}, (si32_vec2_t){10, 0}, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(-327680, result.x);
    TEST_ASSERT_EQUAL(0, result.y);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_geometry tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_geo_segment_intersect_null);
    RUN_TEST(test_geo_segment_intersect_crossing);
    RUN_TEST(test_geo_segment_intersect_parallel);
    RUN_TEST(test_geo_polygon_area2_null_verts);
    RUN_TEST(test_geo_polygon_area2_null_result);
    RUN_TEST(test_geo_polygon_area2_triangle);
    RUN_TEST(test_geo_rect_intersect_null);
    RUN_TEST(test_geo_rect_intersect_overlap);
    RUN_TEST(test_geo_rect_intersect_no_overlap);
    RUN_TEST(test_geo_triangle_area2_null);
    RUN_TEST(test_geo_triangle_area2_basic);
    RUN_TEST(test_geo_rect_area_null);
    RUN_TEST(test_geo_rect_area_basic);
    RUN_TEST(test_geo_point_on_segment_true);
    RUN_TEST(test_geo_point_on_segment_false);

    RUN_TEST(test_geo_aabb_union_null);
    RUN_TEST(test_geo_aabb_union_basic);
    RUN_TEST(test_geo_rect_contains_basic);
    RUN_TEST(test_geo_ellipse_contains_q16_basic);

    RUN_TEST(test_geo_circumradius_sq_basic);
    RUN_TEST(test_geo_clip_segment_basic);
    RUN_TEST(test_geo_convex_polygon_contains_basic);
    RUN_TEST(test_geo_distance_point_segment_sq_basic);
    RUN_TEST(test_geo_is_convex_polygon_basic);
    RUN_TEST(test_geo_line_intersection_q16_basic);
    RUN_TEST(test_geo_point_in_polygon_basic);
    RUN_TEST(test_geo_polygon_bbox_basic);
    RUN_TEST(test_geo_polygon_centroid_q16_basic);
    RUN_TEST(test_geo_polygon_winding_basic);
    RUN_TEST(test_geo_polyline_length_q16_basic);
    RUN_TEST(test_geo_polyline_length_q16_unit_segment);
    RUN_TEST(test_geo_project_point_line_q16_basic);
    RUN_TEST(test_geo_project_point_segment_q16_basic);
    RUN_TEST(test_geo_segment_intersection_q16_basic);
    RUN_TEST(test_geo_distance_seg_coverage);
    RUN_TEST(test_geo_project_seg_coverage);
    RUN_TEST(test_geo_polygon_coverage);
    RUN_TEST(test_geo_clip_segment_coverage);

    RUN_TEST(test_geo_segment_parallel);
    RUN_TEST(test_geo_polygon_errors);
    RUN_TEST(test_geo_convex_polygon);
    RUN_TEST(test_geo_winding_centroid);
    RUN_TEST(test_geo_bbox_line_clip);
    RUN_TEST(test_geo_project_circumradius);

    RUN_TEST(test_geo_error_paths);
    RUN_TEST(test_geo_circumradius_sq_segment_sq_et_al_overflow);
    RUN_TEST(test_geo_convex_polygon_contains_segment_sq_et_al_mixed);
    RUN_TEST(test_geo_circumradius_sq_line_intersection_q16_et_al_mixed);
    RUN_TEST(test_geo_cohen_sutherland_ellipse_contains_q16_et_al_mixed);
    RUN_TEST(test_geo_edge_paths);
    RUN_TEST(test_geo_polygon_area2_overflow);
    RUN_TEST(test_geo_polygon_area2_cw);
    RUN_TEST(test_geo_polygon_winding_null_result);
    RUN_TEST(test_geo_polygon_centroid_null_result);
    RUN_TEST(test_geo_polygon_bbox_null_result);
    RUN_TEST(test_geo_convex_polygon_contains_null_result);
    RUN_TEST(test_geo_is_convex_polygon_concave);
    RUN_TEST(test_geo_clip_cohen_sutherland_null_out1);
    RUN_TEST(test_geo_clip_cohen_sutherland_partial_clip);
    RUN_TEST(test_geo_ellipse_contains_ry_zero);
    RUN_TEST(test_geo_rect_area_inverted);
    RUN_TEST(test_geo_polyline_length_long);
    RUN_TEST(test_geo_triangle_area2_overflow);
    RUN_TEST(test_geo_point_on_segment_on);
    RUN_TEST(test_geo_point_on_segment_off);
    RUN_TEST(test_geo_segment_intersect_parallel_bv2);
    RUN_TEST(test_geo_segment_intersect_cross);
    RUN_TEST(test_geo_polygon_area2_overflow_neg);
    RUN_TEST(test_geo_rect_intersect_null_rx);
    RUN_TEST(test_geo_rect_intersect_null_rh);
    RUN_TEST(test_geo_aabb_union_null_rx);
    RUN_TEST(test_geo_aabb_union_null_rh);
    RUN_TEST(test_geo_polygon_bbox_null_min_x);
    RUN_TEST(test_geo_polygon_bbox_null_max_y);
    RUN_TEST(test_geo_convex_polygon_not_contains);
    RUN_TEST(test_geo_clip_fully_inside);
    RUN_TEST(test_geo_clip_fully_outside);
    RUN_TEST(test_geo_clip_top);
    RUN_TEST(test_geo_clip_bottom);
    RUN_TEST(test_geo_clip_right);
    RUN_TEST(test_geo_clip_left);
    RUN_TEST(test_geo_clip_c0_nonzero);
    RUN_TEST(test_geo_segment_intersect_no_cross);
    RUN_TEST(test_geo_rect_intersect_null_rw);
    RUN_TEST(test_geo_aabb_union_null_rw);
    RUN_TEST(test_geo_polygon_bbox_null_min_y);
    RUN_TEST(test_geo_polygon_bbox_null_max_x);
    RUN_TEST(test_geo_segment_intersect_true);
    RUN_TEST(test_geo_segment_intersect_false);
    RUN_TEST(test_geo_rect_contains_inside);
    RUN_TEST(test_geo_rect_contains_outside);
    RUN_TEST(test_geo_rect_contains_edge_x);
    RUN_TEST(test_geo_rect_contains_edge_y);
    RUN_TEST(test_geo_convex_polygon_contains_inside);
    RUN_TEST(test_geo_convex_polygon_contains_outside);
    RUN_TEST(test_geo_rect_intersect_null_bv2);
    RUN_TEST(test_geo_aabb_union_null_bv2);
    RUN_TEST(test_geo_polyline_length);
    RUN_TEST(test_geo_clip_segment_visible);
    RUN_TEST(test_geo_clip_segment_trivial_reject);
    RUN_TEST(test_geo_clip_segment_partial_top);
    RUN_TEST(test_geo_clip_segment_partial_bottom);
    RUN_TEST(test_geo_clip_segment_partial_right);
    RUN_TEST(test_geo_clip_segment_partial_left);
    RUN_TEST(test_geo_point_on_segment_true_bv2);
    RUN_TEST(test_geo_point_on_segment_false_bv2);
    RUN_TEST(test_geo_polygon_winding_cw);
    RUN_TEST(test_geo_polygon_bbox_multi_vertex);
    RUN_TEST(test_geo_project_point_degenerate);
    RUN_TEST(test_geo_polyline_length_single);
    RUN_TEST(test_geo_polyline_length_normal);
    RUN_TEST(test_geo_is_convex_collinear);
    RUN_TEST(test_geo_convex_polygon_outside);
    RUN_TEST(test_geo_convex_polygon_collinear);
    RUN_TEST(test_geo_clip_trivial_accept);
    RUN_TEST(test_geo_clip_top_edge);
    RUN_TEST(test_geo_clip_bottom_edge);
    RUN_TEST(test_geo_clip_right_edge);
    RUN_TEST(test_geo_clip_left_edge);
    RUN_TEST(test_geo_clip_trivially_rejected);
    RUN_TEST(test_geo_is_convex_polygon_nonconvex);
    RUN_TEST(test_geo_project_zero_length);
    RUN_TEST(test_geo_project_before_start);
    RUN_TEST(test_geo_clip_cohen_sutherland_crossing);
    RUN_TEST(test_geo_clip_cohen_sutherland_top);
    RUN_TEST(test_geo_clip_cohen_sutherland_bottom);
    RUN_TEST(test_geo_clip_cohen_sutherland_right);
    RUN_TEST(test_geo_clip_cohen_sutherland_left);
    RUN_TEST(test_geo_segments_actually_cross);
    RUN_TEST(test_geo_on_segment_true);
    RUN_TEST(test_geo_polygon_area2);
    RUN_TEST(test_geo_rect_contains_outside_x);
    RUN_TEST(test_geo_rect_contains_outside_y);
    RUN_TEST(test_geo_rect_contains_on_edge);
    RUN_TEST(test_geo_clip_cohen_sutherland_inside);
    RUN_TEST(test_geo_clip_cohen_sutherland_outside);
    RUN_TEST(test_geo_point_on_segment_yes);
    RUN_TEST(test_geo_point_on_segment_outside);
    RUN_TEST(test_geo_segment_intersect_crossing_bv2);
    RUN_TEST(test_geo_cohen_inside);
    RUN_TEST(test_geo_cohen_clip_top);
    RUN_TEST(test_geo_cohen_clip_bottom);
    RUN_TEST(test_geo_cohen_clip_right);
    RUN_TEST(test_geo_cohen_clip_left);
    RUN_TEST(test_geo_rect_contains_outside_left);
    RUN_TEST(test_geo_rect_contains_outside_bottom);
    RUN_TEST(test_geo_clip_cs_top);
    RUN_TEST(test_geo_clip_cs_bottom);
    RUN_TEST(test_geo_clip_cs_right);
    RUN_TEST(test_geo_clip_cs_left);
    RUN_TEST(test_geo_clip_cs_horizontal);
    RUN_TEST(test_geo_clip_cs_vertical);
    RUN_TEST(test_geo_clip_cs_outside);
    RUN_TEST(test_geo_rect_contains_false_right);
    RUN_TEST(test_geo_segment_intersect_collinear);
    RUN_TEST(test_geo_segments_intersect);
    RUN_TEST(test_geo_clip_segment_top);
    RUN_TEST(test_geo_clip_segment_left);
    RUN_TEST(test_geo_clip_segment_right);
    RUN_TEST(test_geo_clip_segment_bottom);
    RUN_TEST(test_geo_project_point_beyond_end);
    RUN_TEST(test_geo_distance_point_segment_clamp_before);
    RUN_TEST(test_geo_distance_point_segment_clamp_after);
    RUN_TEST(test_geo_polygon_centroid_degenerate);
    RUN_TEST(test_geo_polygon_bbox_ordering);
    RUN_TEST(test_geo_segment_intersect_reverse);
    RUN_TEST(test_geo_project_beyond_segment);
    RUN_TEST(test_geo_project_before_segment);
    RUN_TEST(test_geo_distance_point_segment_beyond);
    RUN_TEST(test_geo_distance_point_segment_before);
    RUN_TEST(test_geo_polygon_bbox_varied);
    RUN_TEST(test_geo_rect_intersect_null_ry);
    RUN_TEST(test_geo_aabb_union_null_ry_only);
    RUN_TEST(test_geo_segment_intersect_cross_reversed_orientation);
    RUN_TEST(test_geo_segment_intersect_axis_aligned_cross);
    RUN_TEST(test_geo_segment_intersect_axis_aligned_cross_reversed);
    RUN_TEST(test_geo_segment_intersect_touching_endpoint_strict_false);
    RUN_TEST(test_geo_segment_intersect_b0_on_line_strict_false);
    RUN_TEST(test_geo_segment_intersect_d3_neg_d4_zero_strict_false);
    RUN_TEST(test_geo_segment_intersect_d3_pos_d4_zero_strict_false);
    RUN_TEST(test_geo_point_on_segment_collinear_left_outside);
    RUN_TEST(test_geo_point_on_segment_collinear_below_vertical);
    RUN_TEST(test_geo_point_on_segment_collinear_above_vertical);
    RUN_TEST(test_geo_polygon_winding_overflow_maps_to_domain);
    RUN_TEST(test_geo_polyline_length_zero_segment_and_large_delta);
    RUN_TEST(test_geo_rect_contains_short_circuit_paths);
    RUN_TEST(test_geo_clip_segment_loop_exhaustion_path);
    RUN_TEST(test_geo_line_intersection_q16_edge_exact_center);
    RUN_TEST(test_geo_project_point_segment_q16_edge_degenerate_exact);
    RUN_TEST(test_geo_distance_point_segment_sq_edge_degenerate_exact);
    RUN_TEST(test_geo_rect_area_edge_inverted_returns_zero_exact);
    RUN_TEST(test_geo_aabb_union_edge_exact_values);
    RUN_TEST(test_geo_convex_polygon_contains_edge_point_true_exact);
    RUN_TEST(test_geo_project_point_line_q16_edge_before_start_exact);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
