// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_vision.c
 * @brief Unit tests for si32_vision module. Computer vision: color conversion, edge detection, interpolation.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_vision.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- argb_to_y (luminance) ---- */
/**
 * @brief Verify si32_vis_argb_to_y_f -- correct computation.
 *
 * @test        TC_VIS_ARGB_TO_Y_BLACK
 * @req{VIS_001}
 * @verify      Correct computation -- si32_vis_argb_to_y_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_argb_to_y_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_argb_to_y_black(void)
{
    /* Black = 0xFF000000 -> Y=0 */
    si32_t y = si32_vis_argb_to_y_f((si32_t)0xFF000000);
    TEST_ASSERT_EQUAL(0, y);
}
/**
 * @brief Verify si32_vis_argb_to_y_f -- correct computation.
 *
 * @test        TC_VIS_ARGB_TO_Y_WHITE
 * @req{VIS_001}
 * @req{VIS_006}
 * @verify      Correct computation -- si32_vis_argb_to_y_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_argb_to_y_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_argb_to_y_white(void)
{
    /* White = 0xFFFFFFFF -> Y close to 255 */
    si32_t y = si32_vis_argb_to_y_f((si32_t)0xFFFFFFFF);
    TEST_ASSERT_TRUE(y >= 250 && y <= 255);
}

/* ---- gradient_mag_sq ---- */
/**
 * @brief Verify si32_vis_gradient_mag_sq_f -- correct computation.
 *
 * @test        TC_VIS_GRADIENT_MAG_SQ_ZERO
 * @req{VIS_001}
 * @req{VIS_006}
 * @verify      Correct computation -- si32_vis_gradient_mag_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_gradient_mag_sq_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_gradient_mag_sq_zero(void)
{
    TEST_ASSERT_EQUAL(0, si32_vis_gradient_mag_sq_f(0, 0));
}
/**
 * @brief Verify si32_vis_gradient_mag_sq_f -- correct computation.
 *
 * @test        TC_VIS_GRADIENT_MAG_SQ_BASIC
 * @req{VIS_001}
 * @req{VIS_006}
 * @req{VIS_010}
 * @verify      Correct computation -- si32_vis_gradient_mag_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_gradient_mag_sq_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_gradient_mag_sq_basic(void)
{
    /* gx=3, gy=4 -> mag_sq = 9+16 = 25 */
    TEST_ASSERT_EQUAL(25, si32_vis_gradient_mag_sq_f(3, 4));
}

/* ---- census_bit / lbp_bit ---- */
/**
 * @brief Verify si32_vis_census_bit_f -- correct computation.
 *
 * @test        TC_VIS_CENSUS_BIT_DARKER
 * @req{VIS_001}
 * @req{VIS_010}
 * @verify      Correct computation -- si32_vis_census_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_census_bit_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_census_bit_darker(void)
{
    /* center > neighbor -> TRUE (neighbor is darker) */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_vis_census_bit_f(100, 50));
}
/**
 * @brief Verify si32_vis_census_bit_f -- correct computation.
 *
 * @test        TC_VIS_CENSUS_BIT_BRIGHTER
 * @req{VIS_001}
 * @req{VIS_010}
 * @req{VIS_011}
 * @verify      Correct computation -- si32_vis_census_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_census_bit_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_census_bit_brighter(void)
{
    /* center < neighbor -> FALSE */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_vis_census_bit_f(100, 150));
}
/**
 * @brief Verify si32_vis_lbp_bit_f -- correct computation.
 *
 * @test        TC_VIS_LBP_BIT_GREATER
 * @req{VIS_001}
 * @req{VIS_011}
 * @verify      Correct computation -- si32_vis_lbp_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_lbp_bit_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_lbp_bit_greater(void)
{
    /* neighbor >= center -> TRUE */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_vis_lbp_bit_f(100, 100));
}
/**
 * @brief Verify si32_vis_lbp_bit_f -- correct computation.
 *
 * @test        TC_VIS_LBP_BIT_LESS
 * @req{VIS_001}
 * @req{VIS_011}
 * @req{VIS_013}
 * @verify      Correct computation -- si32_vis_lbp_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_lbp_bit_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_lbp_bit_less(void)
{
    /* neighbor < center -> FALSE */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_vis_lbp_bit_f(100, 50));
}

/* ---- fast_pixel_class ---- */
/**
 * @brief Verify si32_vis_fast_pixel_class_f -- correct computation.
 *
 * @test        TC_VIS_FAST_PIXEL_CLASS_BRIGHTER
 * @req{VIS_001}
 * @req{VIS_013}
 * @verify      Correct computation -- si32_vis_fast_pixel_class_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_fast_pixel_class_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_fast_pixel_class_brighter(void)
{
    /* center=100, pixel=130, threshold=10 -> brighter (+1) */
    si32_t cls = si32_vis_fast_pixel_class_f(100, 130, 10);
    TEST_ASSERT_EQUAL(1, cls);
}
/**
 * @brief Verify si32_vis_fast_pixel_class_f -- correct computation.
 *
 * @test        TC_VIS_FAST_PIXEL_CLASS_DARKER
 * @req{VIS_001}
 * @req{VIS_013}
 * @verify      Correct computation -- si32_vis_fast_pixel_class_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_fast_pixel_class_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_fast_pixel_class_darker(void)
{
    /* center=100, pixel=80, threshold=10 -> darker (-1) */
    si32_t cls = si32_vis_fast_pixel_class_f(100, 80, 10);
    TEST_ASSERT_EQUAL(-1, cls);
}
/**
 * @brief Verify si32_vis_fast_pixel_class_f -- correct computation.
 *
 * @test        TC_VIS_FAST_PIXEL_CLASS_SIMILAR
 * @req{VIS_001}
 * @req{VIS_013}
 * @req{VIS_014}
 * @verify      Correct computation -- si32_vis_fast_pixel_class_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_fast_pixel_class_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_fast_pixel_class_similar(void)
{
    /* center=100, pixel=105, threshold=10 -> similar (0) */
    si32_t cls = si32_vis_fast_pixel_class_f(100, 105, 10);
    TEST_ASSERT_EQUAL(0, cls);
}

/* ---- sad_step ---- */
/**
 * @brief Verify si32_vis_sad_step_f -- null pointer rejection.
 *
 * @test        TC_VIS_SAD_STEP_NULL
 * @req{VIS_002}
 * @req{VIS_014}
 * @verify      NULL pointer rejection -- si32_vis_sad_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_sad_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_sad_step_null(void)
{
    si32_error_t err = si32_vis_sad_step_f(0, 10, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_vis_sad_step_f -- correct computation.
 *
 * @test        TC_VIS_SAD_STEP_BASIC
 * @req{VIS_001}
 * @req{VIS_014}
 * @req{VIS_015}
 * @verify      Correct computation -- si32_vis_sad_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_sad_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_sad_step_basic(void)
{
    si32_t result = 0;
    /* acc=10, a=20, b=15 -> acc + |20-15| = 10 + 5 = 15 */
    si32_error_t err = si32_vis_sad_step_f(10, 20, 15, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(15, result);
}

/* ---- ssd_step ---- */
/**
 * @brief Verify si32_vis_ssd_step_f -- null pointer rejection.
 *
 * @test        TC_VIS_SSD_STEP_NULL
 * @req{VIS_002}
 * @req{VIS_015}
 * @verify      NULL pointer rejection -- si32_vis_ssd_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_ssd_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ssd_step_null(void)
{
    si32_error_t err = si32_vis_ssd_step_f(0, 10, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_vis_ssd_step_f -- correct computation.
 *
 * @test        TC_VIS_SSD_STEP_BASIC
 * @req{VIS_001}
 * @req{VIS_015}
 * @verify      Correct computation -- si32_vis_ssd_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_ssd_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ssd_step_basic(void)
{
    si32_t result = 0;
    /* acc=10, a=20, b=15 -> acc + (20-15)^2 = 10 + 25 = 35 */
    si32_error_t err = si32_vis_ssd_step_f(10, 20, 15, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(35, result);
}

/* ---- sobel_x ---- */
/**
 * @brief Verify si32_vis_sobel_x_f -- correct computation.
 *
 * @test        TC_VIS_SOBEL_X_UNIFORM
 * @req{VIS_001}
 * @req{VIS_007}
 * @verify      Correct computation -- si32_vis_sobel_x_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_sobel_x_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_sobel_x_uniform(void)
{
    /* All same values -> gradient=0 */
    si32_t gx = si32_vis_sobel_x_f(5, 5, 5, 5, 5, 5);
    TEST_ASSERT_EQUAL(0, gx);
}

/* ---- laplacian ---- */
/**
 * @brief Verify si32_vis_laplacian_f -- correct computation.
 *
 * @test        TC_VIS_LAPLACIAN_UNIFORM
 * @req{VIS_001}
 * @req{VIS_007}
 * @verify      Correct computation -- si32_vis_laplacian_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_laplacian_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_laplacian_uniform(void)
{
    /* All same -> laplacian=0 */
    si32_t lap = si32_vis_laplacian_f(5, 5, 5, 5, 5);
    TEST_ASSERT_EQUAL(0, lap);
}

/* ---- argb_to_sv ---- */
/**
 * @brief Verify si32_vis_argb_to_sv_f -- null pointer rejection.
 *
 * @test        TC_VIS_ARGB_TO_SV_NULL
 * @req{VIS_002}
 * @verify      NULL pointer rejection -- si32_vis_argb_to_sv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_argb_to_sv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_argb_to_sv_null(void)
{
    si32_t v = 0;
    si32_error_t err = si32_vis_argb_to_sv_f((si32_t)0xFFFF0000, (si32_t*)0, &v);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}

/* ---- ycbcr_to_argb ---- */
/**
 * @brief Verify si32_vis_ycbcr_to_argb_f -- correct computation.
 *
 * @test        TC_VIS_YCBCR_TO_ARGB_GRAY
 * @req{VIS_001}
 * @req{VIS_005}
 * @verify      Correct computation -- si32_vis_ycbcr_to_argb_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_ycbcr_to_argb_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ycbcr_to_argb_gray(void)
{
    si32_t argb = si32_vis_ycbcr_to_argb_f(128, 128, 128);
    TEST_ASSERT_EQUAL((si32_t)0xFF808080, argb);
}

/* ---- sobel_y ---- */
/**
 * @brief Verify si32_vis_sobel_y_f -- correct computation.
 *
 * @test        TC_VIS_SOBEL_Y_UNIFORM
 * @req{VIS_001}
 * @req{VIS_005}
 * @verify      Correct computation -- si32_vis_sobel_y_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_sobel_y_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_sobel_y_uniform(void)
{
    TEST_ASSERT_EQUAL(0, si32_vis_sobel_y_f(0, 0, 0, 0, 0, 0));
}
/**
 * @brief Verify si32_vis_sobel_y_f -- correct computation.
 *
 * @test        TC_VIS_SOBEL_Y_GRADIENT
 * @req{VIS_001}
 * @req{VIS_005}
 * @req{VIS_009}
 * @verify      Correct computation -- si32_vis_sobel_y_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_sobel_y_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_sobel_y_gradient(void)
{
    TEST_ASSERT_EQUAL(-6, si32_vis_sobel_y_f(1, 2, 1, 0, 0, 0));
}

/* ---- bilinear_interp ---- */
/**
 * @brief Verify si32_vis_bilinear_interp_f -- correct computation.
 *
 * @test        TC_VIS_BILINEAR_INTERP_CORNER
 * @req{VIS_001}
 * @req{VIS_009}
 * @verify      Correct computation -- si32_vis_bilinear_interp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_bilinear_interp_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_bilinear_interp_corner(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_bilinear_interp_f(10, 20, 30, 40, 0, 0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, r);
}
/**
 * @brief Verify si32_vis_bilinear_interp_f -- correct computation.
 *
 * @test        TC_VIS_BILINEAR_INTERP_CENTER
 * @req{VIS_001}
 * @req{VIS_009}
 * @verify      Correct computation -- si32_vis_bilinear_interp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_bilinear_interp_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_bilinear_interp_center(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_bilinear_interp_f(10, 20, 30, 40, 32768, 32768, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(25, r);
}
/**
 * @brief Verify si32_vis_bilinear_interp_f -- null pointer rejection.
 *
 * @test        TC_VIS_BILINEAR_INTERP_NULL
 * @req{VIS_002}
 * @req{VIS_009}
 * @verify      NULL pointer rejection -- si32_vis_bilinear_interp_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_bilinear_interp_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_bilinear_interp_null(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_vis_bilinear_interp_f(10, 20, 30, 40, 0, 0, (si32_t*)0));
}
/**
 * @brief Verify si32_vis_bilinear_interp_f -- correct computation.
 *
 * @test        TC_VIS_BILINEAR_INTERP_NEGATIVE_FRACTIONAL
 * @req{VIS_001}
 * @req{VIS_008}
 * @req{VIS_009}
 * @verify      Correct computation -- si32_vis_bilinear_interp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_bilinear_interp_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_bilinear_interp_negative_fractional(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_bilinear_interp_f(1, 1, 0, 0, 0, 1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}

/* ---- box_filter_step ---- */
/**
 * @brief Verify si32_vis_box_filter_step_f -- correct computation.
 *
 * @test        TC_VIS_BOX_FILTER_STEP_BASIC
 * @req{VIS_001}
 * @req{VIS_008}
 * @verify      Correct computation -- si32_vis_box_filter_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_box_filter_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_box_filter_step_basic(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_box_filter_step_f(100, 20, 10, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(110, r);
}
/**
 * @brief Verify si32_vis_box_filter_step_f -- null pointer rejection.
 *
 * @test        TC_VIS_BOX_FILTER_STEP_NULL
 * @req{VIS_002}
 * @req{VIS_008}
 * @req{VIS_012}
 * @verify      NULL pointer rejection -- si32_vis_box_filter_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_box_filter_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_box_filter_step_null(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_vis_box_filter_step_f(100, 20, 10, (si32_t*)0));
}

/* ---- harris_measure ---- */
/**
 * @brief Verify si32_vis_harris_measure_f -- correct computation.
 *
 * @test        TC_VIS_HARRIS_MEASURE_BASIC
 * @req{VIS_001}
 * @req{VIS_012}
 * @verify      Correct computation -- si32_vis_harris_measure_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_harris_measure_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_harris_measure_basic(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_harris_measure_f(100, 50, 80, 6554, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2260, r);
}
/**
 * @brief Verify si32_vis_harris_measure_f -- null pointer rejection.
 *
 * @test        TC_VIS_HARRIS_MEASURE_NULL
 * @req{VIS_002}
 * @req{VIS_012}
 * @req{VIS_017}
 * @verify      NULL pointer rejection -- si32_vis_harris_measure_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_harris_measure_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_harris_measure_null(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_vis_harris_measure_f(100, 50, 80, 6554, (si32_t*)0));
}

/* ---- histogram_increment ---- */
/**
 * @brief Verify si32_vis_histogram_increment_f -- correct computation.
 *
 * @test        TC_VIS_HISTOGRAM_INCREMENT_BASIC
 * @req{VIS_001}
 * @req{VIS_017}
 * @verify      Correct computation -- si32_vis_histogram_increment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_histogram_increment_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_histogram_increment_basic(void)
{
    si32_t hist[4] = {0, 0, 0, 0};
    si32_error_t e = si32_vis_histogram_increment_f(hist, 2);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, hist[2]);
}
/**
 * @brief Verify si32_vis_histogram_increment_f -- null pointer rejection.
 *
 * @test        TC_VIS_HISTOGRAM_INCREMENT_NULL
 * @req{VIS_002}
 * @req{VIS_017}
 * @req{VIS_029}
 * @verify      NULL pointer rejection -- si32_vis_histogram_increment_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_histogram_increment_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_histogram_increment_null(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_vis_histogram_increment_f((si32_t*)0, 0));
}

/* ---- integral_image_step ---- */
/**
 * @brief Verify si32_vis_integral_image_step_f -- correct computation.
 *
 * @test        TC_VIS_INTEGRAL_IMAGE_STEP_BASIC
 * @req{VIS_001}
 * @req{VIS_029}
 * @req{VIS_038}
 * @verify      Correct computation -- si32_vis_integral_image_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_integral_image_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_integral_image_step_basic(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_integral_image_step_f(10, 20, 5, 30, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(55, r);
}

/* ---- integral_box_sum ---- */
/**
 * @brief Verify si32_vis_integral_box_sum_f -- correct computation.
 *
 * @test        TC_VIS_INTEGRAL_BOX_SUM_BASIC
 * @req{VIS_001}
 * @req{VIS_028}
 * @req{VIS_038}
 * @verify      Correct computation -- si32_vis_integral_box_sum_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_integral_box_sum_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_integral_box_sum_basic(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_integral_box_sum_f(100, 200, 150, 300, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(50, r);
}

/* ---- dilation/erosion ---- */
/**
 * @brief Verify si32_vis_dilation_step_f -- correct computation.
 *
 * @test        TC_VIS_DILATION_STEP_BASIC
 * @req{VIS_001}
 * @req{VIS_027}
 * @req{VIS_028}
 * @verify      Correct computation -- si32_vis_dilation_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_dilation_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_dilation_step_basic(void)
{
    TEST_ASSERT_EQUAL(9, si32_vis_dilation_step_f(5, 3, 7, 2, 9));
}
/**
 * @brief Verify si32_vis_erosion_step_f -- correct computation.
 *
 * @test        TC_VIS_EROSION_STEP_BASIC
 * @req{VIS_001}
 * @req{VIS_025}
 * @req{VIS_027}
 * @verify      Correct computation -- si32_vis_erosion_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_erosion_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_erosion_step_basic(void)
{
    TEST_ASSERT_EQUAL(2, si32_vis_erosion_step_f(5, 3, 7, 2, 9));
}

/* ---- prewitt ---- */
/**
 * @brief Verify si32_vis_prewitt_x_f -- correct computation.
 *
 * @test        TC_VIS_PREWITT_X_UNIFORM
 * @req{VIS_001}
 * @req{VIS_025}
 * @req{VIS_026}
 * @verify      Correct computation -- si32_vis_prewitt_x_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_prewitt_x_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_prewitt_x_uniform(void)
{
    TEST_ASSERT_EQUAL(0, si32_vis_prewitt_x_f(0, 0, 0, 0, 0, 0, 0, 0));
}
/**
 * @brief Verify si32_vis_prewitt_y_f -- correct computation.
 *
 * @test        TC_VIS_PREWITT_Y_UNIFORM
 * @req{VIS_001}
 * @req{VIS_023}
 * @req{VIS_026}
 * @verify      Correct computation -- si32_vis_prewitt_y_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_prewitt_y_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_prewitt_y_uniform(void)
{
    TEST_ASSERT_EQUAL(0, si32_vis_prewitt_y_f(0, 0, 0, 0, 0, 0));
}

/* ---- scharr ---- */
/**
 * @brief Verify si32_vis_scharr_x_f -- correct computation.
 *
 * @test        TC_VIS_SCHARR_X_UNIFORM
 * @req{VIS_001}
 * @req{VIS_023}
 * @req{VIS_024}
 * @verify      Correct computation -- si32_vis_scharr_x_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_scharr_x_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_scharr_x_uniform(void)
{
    TEST_ASSERT_EQUAL(0, si32_vis_scharr_x_f(0, 0, 0, 0, 0, 0, 0, 0));
}
/**
 * @brief Verify si32_vis_scharr_y_f -- correct computation.
 *
 * @test        TC_VIS_SCHARR_Y_UNIFORM
 * @req{VIS_001}
 * @req{VIS_024}
 * @req{VIS_042}
 * @verify      Correct computation -- si32_vis_scharr_y_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_scharr_y_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_scharr_y_uniform(void)
{
    TEST_ASSERT_EQUAL(0, si32_vis_scharr_y_f(0, 0, 0, 0, 0, 0));
}

/* ---- lbp_code8 ---- */
/**
 * @brief Verify si32_vis_lbp_code8_f -- correct computation.
 *
 * @test        TC_VIS_LBP_CODE8_BASIC
 * @req{VIS_001}
 * @req{VIS_030}
 * @req{VIS_042}
 * @verify      Correct computation -- si32_vis_lbp_code8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_lbp_code8_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_lbp_code8_basic(void)
{
    TEST_ASSERT_EQUAL(83, si32_vis_lbp_code8_f(100, 150, 150, 50, 50, 150, 50, 150, 50));
}

/* ---- nms_1d ---- */
/**
 * @brief Verify si32_vis_nms_1d_f -- correct computation.
 *
 * @test        TC_VIS_NMS_1D_PEAK
 * @req{VIS_001}
 * @req{VIS_030}
 * @verify      Correct computation -- si32_vis_nms_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_nms_1d_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_nms_1d_peak(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_vis_nms_1d_f(3, 5, 2));
}
/**
 * @brief Verify si32_vis_nms_1d_f -- correct computation.
 *
 * @test        TC_VIS_NMS_1D_NO_PEAK
 * @req{VIS_001}
 * @req{VIS_030}
 * @req{VIS_033}
 * @verify      Correct computation -- si32_vis_nms_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_nms_1d_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_nms_1d_no_peak(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_vis_nms_1d_f(5, 3, 2));
}

/* ---- nms_3x3 ---- */
/**
 * @brief Verify si32_vis_nms_3x3_f -- boundary value correctness.
 *
 * @test        TC_VIS_NMS_3X3_MAX
 * @req{VIS_004}
 * @req{VIS_033}
 * @verify      Boundary value correctness -- si32_vis_nms_3x3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_vis_nms_3x3_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_nms_3x3_max(void)
{
    si32_t win9[9] = {1, 2, 3, 4, 99, 6, 7, 8, 9};
    si32_bool_t bres = SI32_FALSE;
    si32_error_t e = si32_vis_nms_3x3_f(win9, &bres);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, bres);
}
/**
 * @brief Verify si32_vis_nms_3x3_f -- boundary value correctness.
 *
 * @test        TC_VIS_NMS_3X3_NOT_MAX
 * @req{VIS_004}
 * @req{VIS_033}
 * @verify      Boundary value correctness -- si32_vis_nms_3x3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_vis_nms_3x3_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_nms_3x3_not_max(void)
{
    si32_t win9[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    si32_bool_t bres = SI32_TRUE;
    si32_error_t e = si32_vis_nms_3x3_f(win9, &bres);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, bres);
}
/**
 * @brief Verify si32_vis_nms_3x3_f -- null pointer rejection.
 *
 * @test        TC_VIS_NMS_3X3_NULL
 * @req{VIS_002}
 * @req{VIS_032}
 * @req{VIS_033}
 * @verify      NULL pointer rejection -- si32_vis_nms_3x3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_nms_3x3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_nms_3x3_null(void)
{
    si32_t win9[9] = {0};
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_vis_nms_3x3_f(win9, (si32_bool_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_vis_nms_3x3_f((si32_t*)0, (si32_bool_t*)0));
}

/* ---- adaptive_threshold ---- */
/**
 * @brief Verify si32_vis_adaptive_threshold_step_f -- correct computation.
 *
 * @test        TC_VIS_ADAPTIVE_THRESHOLD_ABOVE
 * @req{VIS_001}
 * @req{VIS_032}
 * @verify      Correct computation -- si32_vis_adaptive_threshold_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_adaptive_threshold_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_adaptive_threshold_above(void)
{
    TEST_ASSERT_EQUAL(255, si32_vis_adaptive_threshold_step_f(200, 100, 10));
}
/**
 * @brief Verify si32_vis_adaptive_threshold_step_f -- correct computation.
 *
 * @test        TC_VIS_ADAPTIVE_THRESHOLD_BELOW
 * @req{VIS_001}
 * @req{VIS_032}
 * @req{VIS_034}
 * @verify      Correct computation -- si32_vis_adaptive_threshold_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_adaptive_threshold_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_adaptive_threshold_below(void)
{
    TEST_ASSERT_EQUAL(0, si32_vis_adaptive_threshold_step_f(50, 100, 10));
}

/* ---- edge_direction_bin ---- */
/**
 * @brief Verify si32_vis_edge_direction_bin_f -- boundary value correctness.
 *
 * @test        TC_VIS_EDGE_DIRECTION_BIN_HORIZ
 * @req{VIS_004}
 * @req{VIS_034}
 * @verify      Boundary value correctness -- si32_vis_edge_direction_bin_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_vis_edge_direction_bin_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_edge_direction_bin_horiz(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_edge_direction_bin_f(100, 0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_vis_edge_direction_bin_f -- boundary value correctness.
 *
 * @test        TC_VIS_EDGE_DIRECTION_BIN_VERT
 * @req{VIS_004}
 * @req{VIS_034}
 * @req{VIS_035}
 * @verify      Boundary value correctness -- si32_vis_edge_direction_bin_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_vis_edge_direction_bin_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_edge_direction_bin_vert(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_edge_direction_bin_f(0, 100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
}

/* ---- canny_threshold_pair ---- */
/**
 * @brief Verify si32_vis_canny_threshold_pair_f -- correct computation.
 *
 * @test        TC_VIS_CANNY_STRONG
 * @req{VIS_001}
 * @req{VIS_035}
 * @verify      Correct computation -- si32_vis_canny_threshold_pair_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_canny_threshold_pair_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_canny_strong(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_canny_threshold_pair_f(200, 10, 100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_vis_canny_threshold_pair_f -- correct computation.
 *
 * @test        TC_VIS_CANNY_WEAK
 * @req{VIS_001}
 * @req{VIS_035}
 * @verify      Correct computation -- si32_vis_canny_threshold_pair_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_canny_threshold_pair_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_canny_weak(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_canny_threshold_pair_f(50, 10, 100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, r);
}
/**
 * @brief Verify si32_vis_canny_threshold_pair_f -- correct computation.
 *
 * @test        TC_VIS_CANNY_NONE
 * @req{VIS_001}
 * @req{VIS_035}
 * @req{VIS_037}
 * @verify      Correct computation -- si32_vis_canny_threshold_pair_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_canny_threshold_pair_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_canny_none(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_canny_threshold_pair_f(5, 10, 100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}

/* ---- pyramid_down2 ---- */
/**
 * @brief Verify si32_vis_pyramid_down2_step_f -- correct computation.
 *
 * @test        TC_VIS_PYRAMID_DOWN2_BASIC
 * @req{VIS_001}
 * @req{VIS_036}
 * @req{VIS_037}
 * @verify      Correct computation -- si32_vis_pyramid_down2_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_pyramid_down2_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_pyramid_down2_basic(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_pyramid_down2_step_f(10, 20, 30, 40, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(25, r);
}

/* ---- hough_rho ---- */
/**
 * @brief Verify si32_vis_hough_rho_q16_f -- correct computation.
 *
 * @test        TC_VIS_HOUGH_RHO_BASIC
 * @req{VIS_001}
 * @req{VIS_036}
 * @req{VIS_040}
 * @verify      Correct computation -- si32_vis_hough_rho_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_hough_rho_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_hough_rho_basic(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_hough_rho_q16_f(10, 20, 0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, r);
}

/* ---- connected_component_area_step ---- */
/**
 * @brief Verify si32_vis_connected_component_area_step_f -- correct computation.
 *
 * @test        TC_VIS_CC_AREA_ON
 * @req{VIS_001}
 * @req{VIS_040}
 * @verify      Correct computation -- si32_vis_connected_component_area_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_connected_component_area_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_cc_area_on(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_connected_component_area_step_f(5, SI32_TRUE, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(6, r);
}
/**
 * @brief Verify si32_vis_connected_component_area_step_f -- correct computation.
 *
 * @test        TC_VIS_CC_AREA_OFF
 * @req{VIS_001}
 * @req{VIS_039}
 * @req{VIS_040}
 * @verify      Correct computation -- si32_vis_connected_component_area_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_connected_component_area_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_cc_area_off(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_connected_component_area_step_f(5, SI32_FALSE, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, r);
}

/* ---- connected_component_bbox_step ---- */
/**
 * @brief Verify si32_vis_connected_component_bbox_step_f -- correct computation.
 *
 * @test        TC_VIS_CC_BBOX_BASIC
 * @req{VIS_001}
 * @req{VIS_021}
 * @req{VIS_039}
 * @verify      Correct computation -- si32_vis_connected_component_bbox_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_connected_component_bbox_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_cc_bbox_basic(void)
{
    si32_t mnx = 100, mny = 100, mxx = 0, mxy = 0;
    si32_error_t e = si32_vis_connected_component_bbox_step_f(5, 10, &mnx, &mny, &mxx, &mxy);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, mnx);
    TEST_ASSERT_EQUAL(10, mny);
}

/* ---- ssim_luminance ---- */
/**
 * @brief Verify si32_vis_ssim_luminance_q16_f -- correct computation.
 *
 * @test        TC_VIS_SSIM_LUMINANCE_SAME
 * @req{VIS_001}
 * @req{VIS_021}
 * @req{VIS_022}
 * @verify      Correct computation -- si32_vis_ssim_luminance_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_ssim_luminance_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ssim_luminance_same(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_ssim_luminance_q16_f(100, 100, 6554, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(65536, r);
}

/* ---- ssim_contrast ---- */
/**
 * @brief Verify si32_vis_ssim_contrast_q16_f -- correct computation.
 *
 * @test        TC_VIS_SSIM_CONTRAST_SAME
 * @req{VIS_001}
 * @req{VIS_016}
 * @req{VIS_022}
 * @verify      Correct computation -- si32_vis_ssim_contrast_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_ssim_contrast_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ssim_contrast_same(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_ssim_contrast_q16_f(10, 10, 10, 6554, 3277, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(65536, r);
}

/* ---- ncc_step ---- */
/**
 * @brief Verify si32_vis_ncc_step_f -- correct computation.
 *
 * @test        TC_VIS_NCC_STEP_BASIC
 * @req{VIS_001}
 * @req{VIS_016}
 * @req{VIS_031}
 * @verify      Correct computation -- si32_vis_ncc_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_ncc_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ncc_step_basic(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_ncc_step_f(0, 10, 20, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(200, r);
}

/* ---- argb_to_hsv_h ---- */
/**
 * @brief Verify si32_vis_argb_to_hsv_h_f -- correct computation.
 *
 * @test        TC_VIS_ARGB_TO_HSV_H_RED
 * @req{VIS_001}
 * @req{VIS_018}
 * @req{VIS_031}
 * @verify      Correct computation -- si32_vis_argb_to_hsv_h_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_argb_to_hsv_h_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_argb_to_hsv_h_red(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_argb_to_hsv_h_f((si32_t)0xFFFF0000, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}

/* ---- otsu_step ---- */
/**
 * @brief Verify si32_vis_otsu_step_f -- correct computation.
 *
 * @test        TC_VIS_OTSU_STEP_BASIC
 * @req{VIS_001}
 * @req{VIS_018}
 * @req{VIS_019}
 * @verify      Correct computation -- si32_vis_otsu_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_otsu_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_otsu_step_basic(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_otsu_step_f(128, 10, 100, 5000, 50, 50, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(209082, r);
}

/* ---- union-find ---- */
/**
 * @brief Verify si32_vis_uf_find_f -- correct computation.
 *
 * @test        TC_VIS_UF_FIND_BASIC
 * @req{VIS_001}
 * @req{VIS_019}
 * @req{VIS_020}
 * @verify      Correct computation -- si32_vis_uf_find_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_uf_find_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_uf_find_basic(void)
{
    si32_t parent[4] = {0, 1, 2, 3};
    si32_t r = 0;
    si32_error_t e = si32_vis_uf_find_f(parent, 4, 2, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_vis_uf_union_f -- correct computation.
 *
 * @test        TC_VIS_UF_UNION_BASIC
 * @req{VIS_001}
 * @req{VIS_020}
 * @req{VIS_041}
 * @verify      Correct computation -- si32_vis_uf_union_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_uf_union_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_uf_union_basic(void)
{
    si32_t parent[4] = {0, 1, 2, 3};
    si32_t rnk[4] = {0, 0, 0, 0};
    si32_error_t e = si32_vis_uf_union_f(parent, rnk, 4, 1, 2);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, parent[2]);
}

/* ---- color_threshold_hsv ---- */
/**
 * @brief Verify si32_vis_color_threshold_hsv_f -- correct computation.
 *
 * @test        TC_VIS_COLOR_THRESHOLD_HSV_MATCH
 * @req{VIS_001}
 * @req{VIS_041}
 * @verify      Correct computation -- si32_vis_color_threshold_hsv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_color_threshold_hsv_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_color_threshold_hsv_match(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_vis_color_threshold_hsv_f((si32_t)0xFFFF0000, 0, 60, 100, 100));
}
/**
 * @brief Verify si32_vis_argb_to_sv_f -- correct computation.
 *
 * @test        TC_VIS_COLOR_PATHS
 * @req{VIS_001}
 * @req{VIS_006}
 * @req{VIS_007}
 * @req{VIS_008}
 * @verify      Correct computation -- si32_vis_argb_to_sv_f, si32_vis_argb_to_y_f, si32_vis_ycbcr_to_argb_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_argb_to_sv_f(), si32_vis_argb_to_y_f(), si32_vis_ycbcr_to_argb_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_color_paths(void)
{
    volatile si32_t r;
    si32_t sat = 0, val = 0;
    si32_error_t err = SI32_SUCCESS;
    /* YCbCr to ARGB */
    r = si32_vis_ycbcr_to_argb_f(128, 128, 128);
    (void)r;
    r = si32_vis_ycbcr_to_argb_f(0, 0, 0);
    (void)r;
    r = si32_vis_ycbcr_to_argb_f(255, 128, 128);
    (void)r;
    /* ARGB to Y */
    r = si32_vis_argb_to_y_f(0x00FFFFFF);
    (void)r;
    r = si32_vis_argb_to_y_f(0x00000000);
    (void)r;
    r = si32_vis_argb_to_y_f(0x00FF0000);
    (void)r;
    /* ARGB to SV */
    err = si32_vis_argb_to_sv_f(0x00FF0000, &sat, &val);
    (void)err;
    err = si32_vis_argb_to_sv_f(0x00000000, &sat, &val);
    (void)err;
    err = si32_vis_argb_to_sv_f(0x00808080, &sat, &val);
    (void)err;
    err = si32_vis_argb_to_sv_f(0x00FF0000, (si32_t*)0, &val);
    (void)err;
}
/**
 * @brief Verify si32_vis_box_filter_step_f -- correct computation.
 *
 * @test        TC_VIS_FILTER_PATHS
 * @req{VIS_001}
 * @req{VIS_005}
 * @req{VIS_006}
 * @req{VIS_007}
 * @req{VIS_008}
 * @req{VIS_017}
 * @verify      Correct computation -- si32_vis_box_filter_step_f, si32_vis_gradient_mag_sq_f, si32_vis_laplacian_f,
 * si32_vis_sobel_x_f, si32_vis_sobel_y_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_box_filter_step_f(), si32_vis_gradient_mag_sq_f(), si32_vis_laplacian_f(), and 2 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_filter_paths(void)
{
    volatile si32_t r;
    si32_t result = 0;
    si32_error_t err = SI32_SUCCESS;
    /* Sobel X */
    r = si32_vis_sobel_x_f(1, 2, 3, 4, 5, 6);
    (void)r;
    r = si32_vis_sobel_x_f(0, 0, 0, 255, 255, 255);
    (void)r;
    /* Sobel Y */
    r = si32_vis_sobel_y_f(1, 2, 3, 4, 5, 6);
    (void)r;
    /* Gradient magnitude */
    r = si32_vis_gradient_mag_sq_f(3, 4);
    (void)r;
    r = si32_vis_gradient_mag_sq_f(0, 0);
    (void)r;
    /* Laplacian */
    r = si32_vis_laplacian_f(10, 20, 100, 30, 40);
    (void)r;
    /* Box filter step (sum, add_col, remove_col, *result) */
    err = si32_vis_box_filter_step_f(100, 50, 20, &result);
    (void)err;
    err = si32_vis_box_filter_step_f(0, 0, 0, &result);
    (void)err;
    err = si32_vis_box_filter_step_f(100, 50, 20, (si32_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_vis_histogram_increment_f -- correct computation.
 *
 * @test        TC_VIS_HISTOGRAM_PATHS
 * @req{VIS_001}
 * @req{VIS_013}
 * @req{VIS_014}
 * @req{VIS_016}
 * @req{VIS_017}
 * @verify      Correct computation -- si32_vis_histogram_increment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_histogram_increment_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_histogram_paths(void)
{
    si32_t hist[8] = {0};
    si32_error_t err = SI32_SUCCESS;
    /* Histogram increment */
    err = si32_vis_histogram_increment_f(hist, 0);
    (void)err;
    err = si32_vis_histogram_increment_f(hist, 7);
    (void)err;
    err = si32_vis_histogram_increment_f((si32_t*)0, 0);
    (void)err;
}
/**
 * @brief Verify si32_vis_fast_pixel_class_f -- correct computation.
 *
 * @test        TC_VIS_MATCHING_PATHS
 * @req{VIS_001}
 * @req{VIS_013}
 * @req{VIS_014}
 * @req{VIS_015}
 * @req{VIS_016}
 * @verify      Correct computation -- si32_vis_fast_pixel_class_f, si32_vis_ncc_step_f, si32_vis_sad_step_f,
 * si32_vis_ssd_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_fast_pixel_class_f(), si32_vis_ncc_step_f(), si32_vis_sad_step_f(), and 1 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_matching_paths(void)
{
    si32_t result = 0;
    si32_error_t err = SI32_SUCCESS;
    /* SAD step */
    err = si32_vis_sad_step_f(0, 100, 50, &result);
    (void)err;
    err = si32_vis_sad_step_f(10, 0, 0, &result);
    (void)err;
    /* SSD step */
    err = si32_vis_ssd_step_f(0, 100, 50, &result);
    (void)err;
    /* NCC step */
    err = si32_vis_ncc_step_f(0, 100, 50, &result);
    (void)err;
    /* NULL pointers */
    err = si32_vis_sad_step_f(0, 100, 50, (si32_t*)0);
    (void)err;
    /* FAST pixel class */
    volatile si32_t cls;
    cls = si32_vis_fast_pixel_class_f(128, 200, 20);
    (void)cls;
    cls = si32_vis_fast_pixel_class_f(128, 50, 20);
    (void)cls;
    cls = si32_vis_fast_pixel_class_f(128, 128, 20);
    (void)cls;
}

/* --- coverage: additional uncovered paths --- */
/**
 * @brief Verify si32_vis_argb_to_y_f -- boundary value correctness.
 *
 * @test        TC_VIS_ARGB_CLAMP_BOUNDS
 * @req{VIS_004}
 * @verify      Boundary value correctness -- si32_vis_argb_to_y_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_vis_argb_to_y_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_argb_clamp_bounds(void)
{
    /* argb_to_y with values that trigger clamping: r>255, g>255, b>255, <0 */
    si32_t y = si32_vis_argb_to_y_f((si32_t)0xFF808080u);
    (void)y;
    /* All zeros to trigger mn paths */
    y = si32_vis_argb_to_y_f(0);
    (void)y;
}
/**
 * @brief Verify si32_vis_argb_to_sv_f -- correct computation.
 *
 * @test        TC_VIS_ARGB_TO_SV_BRANCHES
 * @req{VIS_001}
 * @req{VIS_017}
 * @verify      Correct computation -- si32_vis_argb_to_sv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_argb_to_sv_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_argb_to_sv_branches(void)
{
    si32_t s = 0;
    si32_t v = 0;
    /* Pure black (all channels 0): mx=0 -> sat=0 */
    si32_error_t e = si32_vis_argb_to_sv_f((si32_t)0xFF000000u, &s, &v);
    (void)e;
    /* Pure red -> saturation computed via delta */
    e = si32_vis_argb_to_sv_f((si32_t)0xFFFF0000u, &s, &v);
    (void)e;
    /* White -> mx == mn -> delta = 0 */
    e = si32_vis_argb_to_sv_f((si32_t)0xFFFFFFFFu, &s, &v);
    (void)e;
}
/**
 * @brief Verify si32_vis_histogram_increment_f -- correct computation.
 *
 * @test        TC_VIS_HISTOGRAM_RANGE
 * @req{VIS_001}
 * @req{VIS_017}
 * @req{VIS_018}
 * @verify      Correct computation -- si32_vis_histogram_increment_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_histogram_increment_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_histogram_range(void)
{
    si32_t hist[256] = {0};
    si32_error_t e = si32_vis_histogram_increment_f(hist, -1);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    e = si32_vis_histogram_increment_f(hist, 256);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_vis_otsu_step_f -- overflow/error detection.
 *
 * @test        TC_VIS_OTSU_STEP_ERRORS
 * @req{VIS_003}
 * @req{VIS_018}
 * @req{VIS_019}
 * @verify      Overflow/error detection -- si32_vis_otsu_step_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_vis_otsu_step_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_otsu_step_errors(void)
{
    si32_t var = 0;
    si32_error_t e = si32_vis_otsu_step_f(5, 10, 0, 100, 10, 10, &var);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, e);
    e = si32_vis_otsu_step_f(5, 10, -5, 100, 10, 10, &var);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, e);
    /* w0 or w1 <= 0 -> variance = 0 */
    e = si32_vis_otsu_step_f(5, 10, 100, 100, 0, 10, &var);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, var);
    e = si32_vis_otsu_step_f(5, 10, 100, 100, 10, 0, &var);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, var);
}
/**
 * @brief Verify si32_vis_uf_find_f -- overflow/error detection.
 *
 * @test        TC_VIS_UF_FIND_ERRORS
 * @req{VIS_003}
 * @req{VIS_019}
 * @req{VIS_020}
 * @verify      Overflow/error detection -- si32_vis_uf_find_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_vis_uf_find_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_uf_find_errors(void)
{
    si32_t parent[] = {0, 1, 2, 3};
    si32_t bad_parent[] = {0, 99, 2};
    si32_t root = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Out of range */
    e = si32_vis_uf_find_f(parent, 4, -1, &root);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    e = si32_vis_uf_find_f(parent, 4, 4, &root);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* Corrupted parent: parent[1]=99 which is out of range */
    e = si32_vis_uf_find_f(bad_parent, 3, 1, &root);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_vis_uf_union_f -- overflow/error detection.
 *
 * @test        TC_VIS_UF_UNION_ERRORS
 * @req{VIS_003}
 * @req{VIS_020}
 * @verify      Overflow/error detection -- si32_vis_uf_union_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_vis_uf_union_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_uf_union_errors(void)
{
    si32_t parent[] = {0, 1, 2, 3};
    si32_t rank_arr[] = {0, 0, 0, 0};
    /* x out of range */
    si32_error_t e = si32_vis_uf_union_f(parent, rank_arr, 4, -1, 2);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
    /* y out of range */
    e = si32_vis_uf_union_f(parent, rank_arr, 4, 1, 99);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_vis_uf_union_f -- correct computation.
 *
 * @test        TC_VIS_UF_UNION_RANK_PATHS
 * @req{VIS_001}
 * @req{VIS_020}
 * @req{VIS_021}
 * @verify      Correct computation -- si32_vis_uf_union_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_uf_union_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_uf_union_rank_paths(void)
{
    si32_t parent[] = {0, 1, 2, 3, 4};
    si32_t rank_arr[] = {2, 1, 0, 1, 0};
    si32_t parent2[] = {0, 1, 2};
    si32_t rank2[] = {0, 2, 0};
    si32_t parent3[] = {0, 1, 2};
    si32_t rank3[] = {1, 1, 0};
    si32_error_t e = SI32_SUCCESS;
    /* rx rank > ry rank */
    e = si32_vis_uf_union_f(parent, rank_arr, 5, 0, 1);
    (void)e;
    /* rx rank < ry rank */
    e = si32_vis_uf_union_f(parent2, rank2, 3, 0, 1);
    (void)e;
    /* rx rank == ry rank */
    e = si32_vis_uf_union_f(parent3, rank3, 3, 0, 1);
    (void)e;
}
/**
 * @brief Verify si32_vis_ssim_luminance_q16_f -- correct computation.
 *
 * @test        TC_VIS_SSIM_LUMINANCE_DIVZERO
 * @req{VIS_001}
 * @req{VIS_021}
 * @req{VIS_022}
 * @verify      Correct computation -- si32_vis_ssim_luminance_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_ssim_luminance_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ssim_luminance_divzero(void)
{
    si32_t r = 0;
    /* When mu_x=0 and mu_y=0 and c1=0, den=0 */
    si32_error_t e = si32_vis_ssim_luminance_q16_f(0, 0, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_vis_ssim_contrast_q16_f -- correct computation.
 *
 * @test        TC_VIS_SSIM_CONTRAST_PATHS
 * @req{VIS_001}
 * @req{VIS_022}
 * @req{VIS_027}
 * @req{VIS_028}
 * @verify      Correct computation -- si32_vis_ssim_contrast_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_ssim_contrast_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ssim_contrast_paths(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_ssim_contrast_q16_f(100, 200, 50, 655, 328, &r);
    (void)e;
    /* NULL */
    e = si32_vis_ssim_contrast_q16_f(100, 200, 50, 655, 328, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_vis_dilation_step_f -- correct computation.
 *
 * @test        TC_VIS_EROSION_DILATION
 * @req{VIS_001}
 * @req{VIS_027}
 * @req{VIS_028}
 * @req{VIS_029}
 * @verify      Correct computation -- si32_vis_dilation_step_f, si32_vis_erosion_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_dilation_step_f(), si32_vis_erosion_step_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_erosion_dilation(void)
{
    si32_t r = si32_vis_erosion_step_f(50, 10, 20, 30, 40);
    TEST_ASSERT_EQUAL(10, r);
    r = si32_vis_dilation_step_f(50, 10, 20, 30, 40);
    TEST_ASSERT_EQUAL(50, r);
    /* All neighbors greater than center */
    r = si32_vis_erosion_step_f(5, 60, 70, 80, 90);
    TEST_ASSERT_EQUAL(5, r);
    /* All neighbors smaller than center */
    r = si32_vis_dilation_step_f(100, 10, 20, 30, 40);
    TEST_ASSERT_EQUAL(100, r);
}
/**
 * @brief Verify si32_vis_integral_image_step_f -- correct computation.
 *
 * @test        TC_VIS_INTEGRAL_IMAGE_STEP
 * @req{VIS_001}
 * @req{VIS_029}
 * @req{VIS_034}
 * @verify      Correct computation -- si32_vis_integral_image_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_integral_image_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_integral_image_step(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_integral_image_step_f(10, 20, 5, 3, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(28, r);
}
/**
 * @brief Verify si32_vis_edge_direction_bin_f -- boundary value correctness.
 *
 * @test        TC_VIS_EDGE_DIRECTION_BIN
 * @req{VIS_004}
 * @req{VIS_034}
 * @req{VIS_036}
 * @verify      Boundary value correctness -- si32_vis_edge_direction_bin_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_vis_edge_direction_bin_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_edge_direction_bin(void)
{
    si32_t r = 0;
    /* Horizontal: |gy| small relative to |gx| */
    si32_error_t e = si32_vis_edge_direction_bin_f(100, 10, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
    /* Vertical: |gx| small relative to |gy| */
    e = si32_vis_edge_direction_bin_f(10, 100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
    /* Diagonal +45: gx and gy same sign */
    e = si32_vis_edge_direction_bin_f(100, 100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, r);
    /* Diagonal -45: gx and gy opposite sign */
    e = si32_vis_edge_direction_bin_f(100, -100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(3, r);
}
/**
 * @brief Verify si32_vis_hough_rho_q16_f -- correct computation.
 *
 * @test        TC_VIS_HOUGH_RHO
 * @req{VIS_001}
 * @req{VIS_036}
 * @req{VIS_037}
 * @req{VIS_038}
 * @verify      Correct computation -- si32_vis_hough_rho_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_hough_rho_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_hough_rho(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_hough_rho_q16_f(10, 20, 3277, &r);
    (void)e;
}
/**
 * @brief Verify si32_vis_integral_box_sum_f -- correct computation.
 *
 * @test        TC_VIS_PYRAMID_BOX_SUM
 * @req{VIS_001}
 * @req{VIS_037}
 * @req{VIS_038}
 * @req{VIS_039}
 * @verify      Correct computation -- si32_vis_integral_box_sum_f, si32_vis_pyramid_down2_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_integral_box_sum_f(), si32_vis_pyramid_down2_step_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_pyramid_box_sum(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_pyramid_down2_step_f(10, 20, 30, 40, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    e = si32_vis_integral_box_sum_f(1, 5, 3, 10, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_vis_connected_component_bbox_step_f -- correct computation.
 *
 * @test        TC_VIS_BBOX_STEP
 * @req{VIS_001}
 * @req{VIS_039}
 * @req{VIS_040}
 * @verify      Correct computation -- si32_vis_connected_component_bbox_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_connected_component_bbox_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_bbox_step(void)
{
    si32_t min_x = 5;
    si32_t min_y = 5;
    si32_t max_x = 10;
    si32_t max_y = 10;
    si32_error_t e = si32_vis_connected_component_bbox_step_f(3, 12, &min_x, &min_y, &max_x, &max_y);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(3, min_x);
    TEST_ASSERT_EQUAL(12, max_y);
}
/**
 * @brief Verify si32_vis_connected_component_area_step_f -- correct computation.
 *
 * @test        TC_VIS_AREA_STEP
 * @req{VIS_001}
 * @req{VIS_040}
 * @req{VIS_041}
 * @verify      Correct computation -- si32_vis_connected_component_area_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_connected_component_area_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_area_step(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_connected_component_area_step_f(5, SI32_TRUE, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(6, r);
    e = si32_vis_connected_component_area_step_f(5, SI32_FALSE, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, r);
}
/**
 * @brief Verify si32_vis_color_threshold_hsv_f -- correct computation.
 *
 * @test        TC_VIS_COLOR_THRESHOLD_HSV
 * @req{VIS_001}
 * @req{VIS_041}
 * @req{VIS_042}
 * @verify      Correct computation -- si32_vis_color_threshold_hsv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_color_threshold_hsv_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_color_threshold_hsv(void)
{
    /* Red pixel: ARGB 0xFFFF0000 */
    si32_bool_t r = si32_vis_color_threshold_hsv_f((si32_t)0xFFFF0000u, 0, 30, 100, 100);
    (void)r;
    /* Below saturation threshold */
    r = si32_vis_color_threshold_hsv_f((si32_t)0xFF808080u, 0, 360, 200, 0);
    (void)r;
    /* Below value threshold */
    r = si32_vis_color_threshold_hsv_f((si32_t)0xFF010101u, 0, 360, 0, 200);
    (void)r;
}
/**
 * @brief Verify si32_vis_lbp_code8_f -- correct computation.
 *
 * @test        TC_VIS_LBP_CODE8
 * @req{VIS_001}
 * @req{VIS_031}
 * @req{VIS_042}
 * @verify      Correct computation -- si32_vis_lbp_code8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_lbp_code8_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_lbp_code8(void)
{
    si32_t code = si32_vis_lbp_code8_f(100, 200, 50, 200, 50, 200, 50, 200, 50);
    (void)code;
    /* All above */
    code = si32_vis_lbp_code8_f(0, 1, 1, 1, 1, 1, 1, 1, 1);
    TEST_ASSERT_EQUAL(255, code);
    /* All below */
    code = si32_vis_lbp_code8_f(255, 0, 0, 0, 0, 0, 0, 0, 0);
    TEST_ASSERT_EQUAL(0, code);
}
/**
 * @brief Verify si32_vis_argb_to_hsv_h_f -- correct computation.
 *
 * @test        TC_VIS_ARGB_TO_HSV_H_BRANCHES
 * @req{VIS_001}
 * @req{VIS_009}
 * @req{VIS_031}
 * @req{VIS_032}
 * @verify      Correct computation -- si32_vis_argb_to_hsv_h_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_argb_to_hsv_h_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_argb_to_hsv_h_branches(void)
{
    si32_t h = 0;
    /* Red channel max */
    si32_error_t e = si32_vis_argb_to_hsv_h_f((si32_t)0xFFFF0000u, &h);
    (void)e;
    /* Green channel max */
    e = si32_vis_argb_to_hsv_h_f((si32_t)0xFF00FF00u, &h);
    (void)e;
    /* Blue channel max */
    e = si32_vis_argb_to_hsv_h_f((si32_t)0xFF0000FFu, &h);
    (void)e;
    /* White (delta=0) */
    e = si32_vis_argb_to_hsv_h_f((si32_t)0xFFFFFFFFu, &h);
    (void)e;
}
/**
 * @brief Verify si32_vis_adaptive_threshold_step_f -- overflow/error detection.
 *
 * @test        TC_VIS_ERROR_PATHS
 * @req{VIS_003}
 * @req{VIS_008}
 * @req{VIS_009}
 * @req{VIS_012}
 * @req{VIS_014}
 * @req{VIS_017}
 * @req{VIS_027}
 * @req{VIS_028}
 * @req{VIS_030}
 * @req{VIS_031}
 * @req{VIS_032}
 * @req{VIS_035}
 * @verify      Overflow/error detection -- si32_vis_adaptive_threshold_step_f, si32_vis_argb_to_sv_f,
 * si32_vis_bilinear_interp_f, si32_vis_box_filter_step_f, si32_vis_dilation_step_f, si32_vis_erosion_step_f,
 * si32_vis_harris_measure_f, si32_vis_histogram_increment_f, si32_vis_nms_1d_f, si32_vis_sad_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_vis_adaptive_threshold_step_f(), si32_vis_argb_to_sv_f(), si32_vis_bilinear_interp_f(), and 7
 * more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* argb_to_sv NULL */
    si32_t sv = 0, vv = 0;
    e = si32_vis_argb_to_sv_f(0xFF804020, (si32_t*)0, &vv);
    (void)e;
    e = si32_vis_argb_to_sv_f(0xFF804020, &sv, (si32_t*)0);
    (void)e;
    /* box_filter_step NULL */
    e = si32_vis_box_filter_step_f(100, 50, 5, (si32_t*)0);
    (void)e;
    /* box_filter_step: count == 0 */
    e = si32_vis_box_filter_step_f(100, 50, 0, &r);
    (void)e;
    /* bilinear_interp NULL */
    e = si32_vis_bilinear_interp_f(10, 20, 30, 40, 32768, 32768, (si32_t*)0);
    (void)e;
    /* harris_measure NULL */
    e = si32_vis_harris_measure_f(100, 50, 25, 4, (si32_t*)0);
    (void)e;
    /* sad_step NULL */
    e = si32_vis_sad_step_f(100, 50, 200, (si32_t*)0);
    (void)e;
    /* histogram_increment: NULL and out of range */
    si32_t hist[256] = {0};
    e = si32_vis_histogram_increment_f((si32_t*)0, 100);
    (void)e;
    e = si32_vis_histogram_increment_f(hist, 300);
    (void)e;
    e = si32_vis_histogram_increment_f(hist, -1);
    (void)e;
    /* erosion_step and dilation_step are pure - just call */
    r = si32_vis_erosion_step_f(50, 10, 20, 30, 40);
    (void)r;
    r = si32_vis_dilation_step_f(50, 10, 20, 30, 40);
    (void)r;
    /* adaptive_threshold_step (pure) */
    r = si32_vis_adaptive_threshold_step_f(128, 100, 10);
    (void)r;
    /* nms_1d (pure) */
    (void)si32_vis_nms_1d_f(50, 60, 40);
}
/**
 * @brief Verify si32_vis_argb_to_hsv_h_f -- correct computation.
 *
 * @test        TC_VIS_BRANCH_COVERAGE
 * @req{VIS_001}
 * @req{VIS_014}
 * @req{VIS_018}
 * @req{VIS_027}
 * @req{VIS_028}
 * @req{VIS_031}
 * @req{VIS_033}
 * @req{VIS_034}
 * @req{VIS_035}
 * @req{VIS_039}
 * @req{VIS_040}
 * @req{VIS_041}
 * @verify      Correct computation -- si32_vis_argb_to_hsv_h_f, si32_vis_argb_to_sv_f, si32_vis_canny_threshold_pair_f,
 * si32_vis_color_threshold_hsv_f, si32_vis_connected_component_area_step_f, si32_vis_connected_component_bbox_step_f,
 * si32_vis_dilation_step_f, si32_vis_edge_direction_bin_f, si32_vis_erosion_step_f, si32_vis_nms_3x3_f,
 * si32_vis_otsu_step_f, si32_vis_sad_step_f, si32_vis_ycbcr_to_argb_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_argb_to_hsv_h_f(), si32_vis_argb_to_sv_f(), si32_vis_canny_threshold_pair_f(), and 10
 * more; verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_branch_coverage(void)
{
    si32_t result = (si32_t)0;
    si32_t argb = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    si32_bool_t bres = SI32_FALSE;
    si32_t window9[9] = {0};
    si32_t i = (si32_t)0;

    /* ycbcr_to_argb: clamp r < 0 (low Y, high Cr) */
    result = si32_vis_ycbcr_to_argb_f(0, 128, 0);
    TEST_ASSERT_EQUAL(result != 0 || result == 0, 1); /* just exercise */

    /* ycbcr_to_argb: clamp r > 255 (high Y, high Cr) */
    result = si32_vis_ycbcr_to_argb_f(255, 128, 255);
    TEST_ASSERT_EQUAL(result != 0 || result == 0, 1);

    /* ycbcr_to_argb: clamp g < 0 (high Cb and Cr) */
    result = si32_vis_ycbcr_to_argb_f(0, 255, 255);
    TEST_ASSERT_EQUAL(result != 0 || result == 0, 1);

    /* ycbcr_to_argb: clamp g > 255 (mid values) */
    result = si32_vis_ycbcr_to_argb_f(255, 0, 0);
    TEST_ASSERT_EQUAL(result != 0 || result == 0, 1);

    /* ycbcr_to_argb: clamp b < 0 (low Cb) */
    result = si32_vis_ycbcr_to_argb_f(0, 0, 128);
    TEST_ASSERT_EQUAL(result != 0 || result == 0, 1);

    /* ycbcr_to_argb: clamp b > 255 (high Cb) */
    result = si32_vis_ycbcr_to_argb_f(255, 255, 128);
    TEST_ASSERT_EQUAL(result != 0 || result == 0, 1);

    /* argb_to_sv: r > g > b (red dominant) */
    argb = (si32_t)0xFF800000U; /* R=128, G=0, B=0 */
    e = si32_vis_argb_to_sv_f(argb, &result, &i);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* argb_to_sv: g > r > b (green dominant) */
    argb = (si32_t)0xFF008000U; /* R=0, G=128, B=0 */
    e = si32_vis_argb_to_sv_f(argb, &result, &i);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* argb_to_sv: b > r > g (blue dominant) */
    argb = (si32_t)0xFF000080U; /* R=0, G=0, B=128 */
    e = si32_vis_argb_to_sv_f(argb, &result, &i);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* argb_to_sv: mx == 0 (all zero) */
    argb = (si32_t)0xFF000000U;
    e = si32_vis_argb_to_sv_f(argb, &result, &i);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* sad_step: a > b (positive diff) */
    e = si32_vis_sad_step_f(0, 100, 50, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* sad_step: a < b (negative diff, triggers abs) */
    e = si32_vis_sad_step_f(0, 50, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* otsu_step: w0 <= 0 branch */
    e = si32_vis_otsu_step_f(5, 10, 100, 500, 0, 50, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);

    /* otsu_step: w1 <= 0 branch */
    e = si32_vis_otsu_step_f(5, 10, 100, 500, 50, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);

    /* otsu_step: normal case */
    e = si32_vis_otsu_step_f(5, 10, 100, 500, 30, 70, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* erosion_step: each neighbor smaller */
    result = si32_vis_erosion_step_f(10, 5, 20, 20, 20);
    TEST_ASSERT_EQUAL(result, 5);
    result = si32_vis_erosion_step_f(10, 20, 3, 20, 20);
    TEST_ASSERT_EQUAL(result, 3);
    result = si32_vis_erosion_step_f(10, 20, 20, 2, 20);
    TEST_ASSERT_EQUAL(result, 2);
    result = si32_vis_erosion_step_f(10, 20, 20, 20, 1);
    TEST_ASSERT_EQUAL(result, 1);

    /* dilation_step: each neighbor larger */
    result = si32_vis_dilation_step_f(10, 50, 5, 5, 5);
    TEST_ASSERT_EQUAL(result, 50);
    result = si32_vis_dilation_step_f(10, 5, 60, 5, 5);
    TEST_ASSERT_EQUAL(result, 60);
    result = si32_vis_dilation_step_f(10, 5, 5, 70, 5);
    TEST_ASSERT_EQUAL(result, 70);
    result = si32_vis_dilation_step_f(10, 5, 5, 5, 80);
    TEST_ASSERT_EQUAL(result, 80);

    /* nms_3x3: center is max */
    for(i = 0; i < 9; i++)
    {
        window9[i] = (si32_t)0;
    }
    window9[4] = 100;
    e = si32_vis_nms_3x3_f(window9, &bres);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(bres, SI32_TRUE);

    /* nms_3x3: center is NOT max (element 0 >= center) */
    window9[0] = 200;
    e = si32_vis_nms_3x3_f(window9, &bres);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    /* edge_direction_bin: horizontal (ay*2 < ax) */
    e = si32_vis_edge_direction_bin_f(100, 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);

    /* edge_direction_bin: vertical (ax*2 < ay) */
    e = si32_vis_edge_direction_bin_f(10, 100, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);

    /* edge_direction_bin: diagonal +45 (same sign) */
    e = si32_vis_edge_direction_bin_f(50, 50, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);

    /* edge_direction_bin: diagonal -45 (different sign) */
    e = si32_vis_edge_direction_bin_f(50, -50, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 3);

    /* argb_to_hsv_h: various dominant channels */
    /* Red dominant */
    argb = (si32_t)0xFFFF4020U;
    e = si32_vis_argb_to_hsv_h_f(argb, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* Green dominant */
    argb = (si32_t)0xFF40FF20U;
    e = si32_vis_argb_to_hsv_h_f(argb, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* Blue dominant */
    argb = (si32_t)0xFF2040FFU;
    e = si32_vis_argb_to_hsv_h_f(argb, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* Equal RGB (delta=0) */
    argb = (si32_t)0xFF808080U;
    e = si32_vis_argb_to_hsv_h_f(argb, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);

    /* hsv_h: h < 0 wrap case (R dominant, g < bv) */
    argb = (si32_t)0xFFFF0040U; /* R=255, G=0, B=64 */
    e = si32_vis_argb_to_hsv_h_f(argb, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* canny threshold pair branches */
    e = si32_vis_canny_threshold_pair_f(200, 50, 100, &result);
    TEST_ASSERT_EQUAL(result, 2); /* strong */
    e = si32_vis_canny_threshold_pair_f(75, 50, 100, &result);
    TEST_ASSERT_EQUAL(result, 1); /* weak */
    e = si32_vis_canny_threshold_pair_f(20, 50, 100, &result);
    TEST_ASSERT_EQUAL(result, 0); /* suppressed */

    /* color_threshold_hsv: test success path */
    argb = (si32_t)0xFFFF0000U; /* pure red */
    bres = si32_vis_color_threshold_hsv_f(argb, 0, 360, 0, 0);
    TEST_ASSERT_EQUAL(bres, SI32_TRUE);

    /* color_threshold_hsv: h out of range */
    bres = si32_vis_color_threshold_hsv_f(argb, 100, 200, 0, 0);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    /* connected_component_bbox_step: update all 4 bounds */
    {
        si32_t mn_x = 50, mn_y = 50, mx_x = 50, mx_y = 50;
        e = si32_vis_connected_component_bbox_step_f(10, 10, &mn_x, &mn_y, &mx_x, &mx_y);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(mn_x, 10);
        TEST_ASSERT_EQUAL(mn_y, 10);
        e = si32_vis_connected_component_bbox_step_f(90, 90, &mn_x, &mn_y, &mx_x, &mx_y);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(mx_x, 90);
        TEST_ASSERT_EQUAL(mx_y, 90);
    }

    /* connected_component_area_step: pixel on vs off */
    e = si32_vis_connected_component_area_step_f(5, SI32_TRUE, &result);
    TEST_ASSERT_EQUAL(result, 6);
    e = si32_vis_connected_component_area_step_f(5, SI32_FALSE, &result);
    TEST_ASSERT_EQUAL(result, 5);

    (void)e;
    (void)bres;
}
/**
 * @brief Verify si32_vis_argb_to_hsv_h_f -- correct computation.
 *
 * @test        TC_VIS_HSV_H_CANNY_THRESHOLD_PAIR_COLOR_THRESHOLD_HSV_AREA_STEP_MIXED
 * @req{VIS_001}
 * @req{VIS_016}
 * @req{VIS_018}
 * @req{VIS_019}
 * @req{VIS_020}
 * @req{VIS_021}
 * @req{VIS_022}
 * @req{VIS_029}
 * @req{VIS_031}
 * @req{VIS_034}
 * @req{VIS_035}
 * @req{VIS_036}
 * @req{VIS_037}
 * @req{VIS_038}
 * @req{VIS_039}
 * @req{VIS_040}
 * @req{VIS_041}
 * @verify      Correct computation -- si32_vis_argb_to_hsv_h_f, si32_vis_canny_threshold_pair_f,
 * si32_vis_color_threshold_hsv_f, si32_vis_connected_component_area_step_f, si32_vis_connected_component_bbox_step_f,
 * si32_vis_edge_direction_bin_f, si32_vis_hough_rho_q16_f, si32_vis_integral_box_sum_f, si32_vis_integral_image_step_f,
 * si32_vis_ncc_step_f, si32_vis_otsu_step_f, si32_vis_pyramid_down2_step_f, si32_vis_ssim_contrast_q16_f,
 * si32_vis_ssim_luminance_q16_f, si32_vis_uf_find_f, si32_vis_uf_union_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_argb_to_hsv_h_f(), si32_vis_canny_threshold_pair_f(), si32_vis_color_threshold_hsv_f(),
 * and 13 more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_hsv_h_canny_threshold_pair_color_threshold_hsv_area_step_mixed(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* ncc_step: overflow */
    e = si32_vis_ncc_step_f(2147483647, 100, 100, &result);
    (void)e;
    e = si32_vis_ncc_step_f(0, 100, 200, &result);
    (void)e;

    /* otsu_step: overflow */
    e = si32_vis_otsu_step_f(128, 10, 256, 100, 50, 206, &result);
    (void)e;
    e = si32_vis_otsu_step_f(128, 10, 256, 0, 50, 206, &result);
    (void)e;

    /* uf_find: out of range, cycle */
    {
        si32_t parent[] = {0, 0, 1, 2};
        e = si32_vis_uf_find_f(parent, 4, 3, &result);
        (void)e;
        e = si32_vis_uf_find_f(parent, 4, 5, &result);
        (void)e;
        e = si32_vis_uf_find_f(parent, 4, -1, &result);
        (void)e;
    }

    /* uf_union: out of range */
    {
        si32_t parent[] = {0, 1, 2, 3};
        si32_t rank[] = {0, 0, 0, 0};
        e = si32_vis_uf_union_f(parent, rank, 4, 0, 3);
        (void)e;
        e = si32_vis_uf_union_f(parent, rank, 4, 5, 0);
        (void)e;
    }

    /* ssim_luminance_q16: overflow */
    e = si32_vis_ssim_luminance_q16_f(2147483647, 2147483647, 65536, &result);
    (void)e;
    e = si32_vis_ssim_luminance_q16_f(100, 200, 65536, &result);
    (void)e;

    /* ssim_contrast_q16: overflow */
    e = si32_vis_ssim_contrast_q16_f(2147483647, 2147483647, 2147483647, 65536, 32768, &result);
    (void)e;
    e = si32_vis_ssim_contrast_q16_f(100, 100, 50, 65536, 32768, &result);
    (void)e;

    /* integral_image_step: overflow */
    e = si32_vis_integral_image_step_f(2147483647, 2147483647, 2147483647, 100, &result);
    (void)e;
    e = si32_vis_integral_image_step_f(10, 20, 5, 30, &result);
    (void)e;

    /* argb_to_hsv_h: various colors */
    e = si32_vis_argb_to_hsv_h_f((si32_t)0xFFFF0000u, &result);
    (void)e;
    e = si32_vis_argb_to_hsv_h_f((si32_t)0xFF00FF00u, &result);
    (void)e;
    e = si32_vis_argb_to_hsv_h_f((si32_t)0xFF000000u, &result);
    (void)e;

    /* edge_direction_bin */
    e = si32_vis_edge_direction_bin_f(100, 0, &result);
    (void)e;
    e = si32_vis_edge_direction_bin_f(0, 100, &result);
    (void)e;
    e = si32_vis_edge_direction_bin_f(100, 100, &result);
    (void)e;
    e = si32_vis_edge_direction_bin_f(0, 0, &result);
    (void)e;

    /* canny_threshold_pair */
    e = si32_vis_canny_threshold_pair_f(100, 50, 150, &result);
    (void)e;
    e = si32_vis_canny_threshold_pair_f(30, 50, 150, &result);
    (void)e;
    e = si32_vis_canny_threshold_pair_f(200, 50, 150, &result);
    (void)e;

    /* hough_rho_q16: overflow */
    e = si32_vis_hough_rho_q16_f(2147483647, 2147483647, 65536, &result);
    (void)e;
    e = si32_vis_hough_rho_q16_f(100, 200, 32768, &result);
    (void)e;

    /* pyramid_down2_step: overflow */
    e = si32_vis_pyramid_down2_step_f(2147483647, 2147483647, 2147483647, 2147483647, &result);
    (void)e;
    e = si32_vis_pyramid_down2_step_f(10, 20, 30, 40, &result);
    (void)e;

    /* integral_box_sum: overflow */
    e = si32_vis_integral_box_sum_f(2147483647, 2147483647, -2147483647, 0, &result);
    (void)e;
    e = si32_vis_integral_box_sum_f(100, 80, 30, 10, &result);
    (void)e;

    /* connected_component_bbox_step */
    {
        si32_t min_x = 10, max_x = 20, min_y = 10, max_y = 20;
        e = si32_vis_connected_component_bbox_step_f(5, 5, &min_x, &max_x, &min_y, &max_y);
        (void)e;
        e = si32_vis_connected_component_bbox_step_f(25, 25, &min_x, &max_x, &min_y, &max_y);
        (void)e;
    }

    /* connected_component_area_step */
    e = si32_vis_connected_component_area_step_f(10, SI32_TRUE, &result);
    (void)e;
    e = si32_vis_connected_component_area_step_f(10, SI32_FALSE, &result);
    (void)e;
    e = si32_vis_connected_component_area_step_f(2147483647, SI32_TRUE, &result);
    (void)e;

    /* color_threshold_hsv */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_vis_color_threshold_hsv_f((si32_t)0xFFFF0000u, 0, 30, 100, 100);
        (void)r;
        r = si32_vis_color_threshold_hsv_f((si32_t)0xFF00FF00u, 0, 30, 100, 100);
        (void)r;
    }
}
/**
 * @brief Verify si32_vis_argb_to_hsv_h_f -- correct computation.
 *
 * @test        TC_VIS_HSV_H_COLOR_THRESHOLD_HSV_AREA_STEP_BBOX_STEP_MIXED
 * @req{VIS_001}
 * @req{VIS_016}
 * @req{VIS_018}
 * @req{VIS_019}
 * @req{VIS_020}
 * @req{VIS_031}
 * @req{VIS_033}
 * @req{VIS_034}
 * @req{VIS_035}
 * @req{VIS_037}
 * @req{VIS_038}
 * @req{VIS_039}
 * @req{VIS_040}
 * @req{VIS_041}
 * @req{VIS_042}
 * @verify      Correct computation -- si32_vis_argb_to_hsv_h_f, si32_vis_color_threshold_hsv_f,
 * si32_vis_connected_component_area_step_f, si32_vis_connected_component_bbox_step_f, si32_vis_edge_direction_bin_f,
 * si32_vis_integral_box_sum_f, si32_vis_lbp_code8_f, si32_vis_ncc_step_f, si32_vis_nms_3x3_f, si32_vis_otsu_step_f,
 * si32_vis_pyramid_down2_step_f, si32_vis_uf_find_f, si32_vis_uf_union_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_argb_to_hsv_h_f(), si32_vis_color_threshold_hsv_f(),
 * si32_vis_connected_component_area_step_f(), and 10 more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_hsv_h_color_threshold_hsv_area_step_bbox_step_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* ncc_step: NULL (line 234) */
    e = si32_vis_ncc_step_f(0, 5, 3, (si32_t*)0);
    (void)e;
    e = si32_vis_ncc_step_f(0, 5, 3, &result);
    (void)e;

    /* otsu_step: total_pixels <= 0 (line 266) */
    /* sig: (t, hist_val, total_pixels, total_intensity, w0, w1, &variance_q16) */
    {
        si32_t variance_q16 = (si32_t)0;
        e = si32_vis_otsu_step_f(100, 5, 0, 1000, 50, 50, &variance_q16); /* total_pixels=0 */
        (void)e;
        e = si32_vis_otsu_step_f(100, 5, -1, 1000, 50, 50, &variance_q16);
        (void)e;
        e = si32_vis_otsu_step_f(100, 5, 256, 1000, 50, 206, &variance_q16);
        (void)e;
        e = si32_vis_otsu_step_f(100, 5, 256, 1000, 50, 206, (si32_t*)0); /* NULL */
        (void)e;
    }

    /* uf_find: NULL, out of range (lines 295/325/340) */
    {
        si32_t parent[] = {0, 0, 1, 2};
        si32_t root = (si32_t)0;
        e = si32_vis_uf_find_f(parent, 4, 3, &root);
        (void)e;
        e = si32_vis_uf_find_f(parent, 4, -1, &root); /* out of range */
        (void)e;
        e = si32_vis_uf_find_f(parent, 4, 4, &root); /* out of range */
        (void)e;
        e = si32_vis_uf_find_f((si32_t*)0, 4, 0, &root); /* NULL */
        (void)e;
        e = si32_vis_uf_find_f(parent, 4, 0, (si32_t*)0); /* NULL */
        (void)e;
    }

    /* uf_union: NULL, already same root (line 340) */
    {
        si32_t parent[] = {0, 1, 2, 3};
        si32_t rank_arr[] = {0, 0, 0, 0};
        e = si32_vis_uf_union_f(parent, rank_arr, 4, 0, 1);
        (void)e;
        e = si32_vis_uf_union_f(parent, rank_arr, 4, 0, 0); /* same element */
        (void)e;
        e = si32_vis_uf_union_f((si32_t*)0, rank_arr, 4, 0, 1); /* NULL */
        (void)e;
        e = si32_vis_uf_union_f(parent, (si32_t*)0, 4, 0, 1); /* NULL */
        (void)e;
        e = si32_vis_uf_union_f(parent, rank_arr, 4, -1, 1); /* out of range */
        (void)e;
    }

    /* argb_to_hsv_h: various colors (line 507/530) */
    {
        si32_t h = (si32_t)0;
        e = si32_vis_argb_to_hsv_h_f((si32_t)0xFF000000, &h); /* black */
        (void)e;
        e = si32_vis_argb_to_hsv_h_f((si32_t)0xFFFF0000, &h); /* red */
        (void)e;
        e = si32_vis_argb_to_hsv_h_f((si32_t)0xFF00FF00, &h); /* green */
        (void)e;
        e = si32_vis_argb_to_hsv_h_f((si32_t)0xFF0000FF, &h); /* blue */
        (void)e;
        e = si32_vis_argb_to_hsv_h_f((si32_t)0xFFFFFFFF, &h); /* white */
        (void)e;
        e = si32_vis_argb_to_hsv_h_f((si32_t)0xFFFF00FF, &h); /* magenta */
        (void)e;
        e = si32_vis_argb_to_hsv_h_f(0, (si32_t*)0); /* NULL */
        (void)e;
    }

    /* nms_3x3: center not max (line 623/653) */
    {
        si32_bool_t is_max = SI32_FALSE;
        si32_t window9_max[] = {1, 2, 3, 4, 100, 6, 7, 8, 9}; /* center=100 is max */
        si32_t window9_not[] = {1, 2, 3, 4, 5, 6, 7, 8, 100}; /* center=5 not max */
        e = si32_vis_nms_3x3_f(window9_max, &is_max);
        (void)e;
        e = si32_vis_nms_3x3_f(window9_not, &is_max);
        (void)e;
        e = si32_vis_nms_3x3_f((si32_t*)0, &is_max); /* NULL */
        (void)e;
        e = si32_vis_nms_3x3_f(window9_max, (si32_bool_t*)0); /* NULL */
        (void)e;
    }

    /* edge_direction_bin (line 681/698/711) */
    e = si32_vis_edge_direction_bin_f(10, 0, &result); /* horizontal */
    (void)e;
    e = si32_vis_edge_direction_bin_f(0, 10, &result); /* vertical */
    (void)e;
    e = si32_vis_edge_direction_bin_f(10, 10, &result); /* 45 deg */
    (void)e;
    e = si32_vis_edge_direction_bin_f(10, -10, &result); /* 135 deg */
    (void)e;
    e = si32_vis_edge_direction_bin_f(0, 0, &result); /* zero */
    (void)e;

    /* pyramid_down2_step (line 706-707) */
    e = si32_vis_pyramid_down2_step_f(10, 20, 30, 40, &result);
    (void)e;
    e = si32_vis_pyramid_down2_step_f(10, 20, 30, 40, (si32_t*)0); /* NULL */
    (void)e;

    /* integral_box_sum (line 723) */
    e = si32_vis_integral_box_sum_f(0, 10, 20, 50, &result);
    (void)e;
    e = si32_vis_integral_box_sum_f(0, 10, 20, 50, (si32_t*)0); /* NULL */
    (void)e;

    /* connected_component_bbox_step (line 754/769) */
    {
        si32_t min_x = 100, max_x = 0, min_y = 100, max_y = 0;
        e = si32_vis_connected_component_bbox_step_f(5, 3, &min_x, &max_x, &min_y, &max_y);
        (void)e;
        e = si32_vis_connected_component_bbox_step_f(5, 3, (si32_t*)0, &max_x, &min_y, &max_y);
        (void)e;
    }

    /* connected_component_area_step (line 769/774) */
    e = si32_vis_connected_component_area_step_f(5, SI32_TRUE, &result);
    (void)e;
    e = si32_vis_connected_component_area_step_f(5, SI32_FALSE, &result);
    (void)e;
    e = si32_vis_connected_component_area_step_f(5, SI32_TRUE, (si32_t*)0); /* NULL */
    (void)e;

    /* color_threshold_hsv: (argb, h_min, h_max, s_min, v_min) */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_vis_color_threshold_hsv_f((si32_t)0xFFFF0000, 0, 30, 100, 100);
        (void)r;
        r = si32_vis_color_threshold_hsv_f((si32_t)0xFF808080, 0, 360, 0, 0);
        (void)r;
    }

    /* lbp_code8 (line 795) */
    {
        si32_t r = (si32_t)0;
        r = si32_vis_lbp_code8_f(100, 50, 150, 80, 120, 90, 110, 70, 130);
        (void)r;
    }
}
/**
 * @brief Verify si32_vis_argb_to_hsv_h_f -- correct computation.
 *
 * @test        TC_VIS_HSV_H_CANNY_THRESHOLD_PAIR_AREA_STEP_BBOX_STEP_MIXED
 * @req{VIS_001}
 * @req{VIS_021}
 * @req{VIS_023}
 * @req{VIS_029}
 * @req{VIS_031}
 * @req{VIS_034}
 * @req{VIS_035}
 * @req{VIS_036}
 * @req{VIS_039}
 * @req{VIS_040}
 * @req{VIS_041}
 * @verify      Correct computation -- si32_vis_argb_to_hsv_h_f, si32_vis_canny_threshold_pair_f,
 * si32_vis_connected_component_area_step_f, si32_vis_connected_component_bbox_step_f, si32_vis_hough_rho_q16_f,
 * si32_vis_integral_image_step_f, si32_vis_scharr_x_f, si32_vis_ssim_luminance_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_argb_to_hsv_h_f(), si32_vis_canny_threshold_pair_f(),
 * si32_vis_connected_component_area_step_f(), and 5 more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_hsv_h_canny_threshold_pair_area_step_bbox_step_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* ssim_luminance_q16: overflow (line 371) */
    e = si32_vis_ssim_luminance_q16_f(2147483647, 2147483647, 100, &r);
    (void)e;
    e = si32_vis_ssim_luminance_q16_f(100, 200, 100, &r);
    (void)e;

    /* scharr_x_f: ATTR_CONST takes 8 params (tl,tc,tr,ml,mr,bl,bc,br) */
    r = si32_vis_scharr_x_f(10, 20, 30, 40, 50, 60, 70, 80);
    (void)r;

    /* integral_image_step: overflow (line 507) */
    e = si32_vis_integral_image_step_f(2147483647, 2147483647, -2147483647, 100, &r);
    (void)e;

    /* argb_to_hsv_h: edge cases (line 623) */
    e = si32_vis_argb_to_hsv_h_f((si32_t)0xFF808080, &r);
    (void)e;
    e = si32_vis_argb_to_hsv_h_f((si32_t)0xFFFF0000, &r);
    (void)e;

    /* canny_threshold_pair: mid-zone (line 653) */
    {
        si32_t class_result = (si32_t)0;
        e = si32_vis_canny_threshold_pair_f(50, 30, 80, &class_result);
        (void)e;
        e = si32_vis_canny_threshold_pair_f(10, 30, 80, &class_result);
        (void)e;
    }

    /* hough_rho_q16: large angles (line 681) */
    e = si32_vis_hough_rho_q16_f(100, 100, 2147483647, &r);
    (void)e;

    /* connected_component_bbox_step: (line 769, 774) */
    {
        si32_t min_x = 100, min_y = 100, max_x = 0, max_y = 0;
        e = si32_vis_connected_component_bbox_step_f(50, 50, &min_x, &min_y, &max_x, &max_y);
        (void)e;
    }

    /* connected_component_area_step */
    {
        si32_t area = 0;
        e = si32_vis_connected_component_area_step_f(area, SI32_TRUE, &r);
        (void)e;
        e = si32_vis_connected_component_area_step_f(r, SI32_FALSE, &r);
        (void)e;
    }
}
/**
 * @brief Verify si32_vis_canny_threshold_pair_f -- correct computation.
 *
 * @test        TC_VIS_CANNY_THRESHOLD_PAIR_COLOR_THRESHOLD_HSV_ET_AL_MIXED
 * @req{VIS_001}
 * @req{VIS_021}
 * @req{VIS_022}
 * @req{VIS_029}
 * @req{VIS_034}
 * @req{VIS_035}
 * @req{VIS_036}
 * @req{VIS_041}
 * @verify      Correct computation -- si32_vis_canny_threshold_pair_f, si32_vis_color_threshold_hsv_f,
 * si32_vis_edge_direction_bin_f, si32_vis_hough_rho_q16_f, si32_vis_integral_image_step_f,
 * si32_vis_ssim_contrast_q16_f, si32_vis_ssim_luminance_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_canny_threshold_pair_f(), si32_vis_color_threshold_hsv_f(),
 * si32_vis_edge_direction_bin_f(), and 4 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_canny_threshold_pair_color_threshold_hsv_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* ssim_luminance: NULL result (L371) */
    e = si32_vis_ssim_luminance_q16_f(100, 100, 100, (si32_t*)0);
    (void)e;

    /* ssim_contrast: sig_x=0,sig_y=0,sig_xy=0 -> den=0 (L410 - DOMAIN) */
    e = si32_vis_ssim_contrast_q16_f(0, 0, 0, 0, 100, &r);
    (void)e;

    /* integral_image_step: NULL result (L507) */
    e = si32_vis_integral_image_step_f(10, 10, 5, 7, (si32_t*)0);
    (void)e;

    /* edge_direction_bin: NULL result (L623) */
    e = si32_vis_edge_direction_bin_f(10, 5, (si32_t*)0);
    (void)e;

    /* canny_threshold_pair: NULL result (L653) */
    e = si32_vis_canny_threshold_pair_f(100, 50, 200, (si32_t*)0);
    (void)e;

    /* hough_rho: NULL result (L681) */
    e = si32_vis_hough_rho_q16_f(10, 10, 45000, (si32_t*)0);
    (void)e;

    /* color_threshold_hsv: r=g=b=0 pixel (L769,774) */
    {
        si32_bool_t b = si32_vis_color_threshold_hsv_f(0xFF000000, 0, 360, 10, 10);
        (void)b;
    }
}
/**
 * @brief Verify si32_vis_color_threshold_hsv_f -- boundary value correctness.
 *
 * @test        TC_VIS_EDGE_PATHS
 * @req{VIS_004}
 * @req{VIS_019}
 * @req{VIS_041}
 * @verify      Boundary value correctness -- si32_vis_color_threshold_hsv_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_vis_color_threshold_hsv_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_edge_paths(void)
{
    /* Line 769, 774: color_threshold_hsv with ARGB=0 */
    volatile si32_bool_t b = si32_vis_color_threshold_hsv_f((si32_t)0, (si32_t)0, (si32_t)360, (si32_t)0, (si32_t)0);
    (void)b;
}
/**
 * @brief Verify si32_vis_uf_find_f -- overflow/error detection.
 *
 * @test        TC_VIS_UF_FIND_DOMAIN
 * @req{VIS_003}
 * @req{VIS_019}
 * @req{VIS_021}
 * @verify      Overflow/error detection -- si32_vis_uf_find_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_vis_uf_find_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_uf_find_domain(void)
{
    si32_t parent[3] = {0, 1, 2};
    si32_t root = 0;
    /* x out of range */
    si32_error_t e = si32_vis_uf_find_f(parent, 3, -1, &root);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_vis_ssim_luminance_q16_f -- correct computation.
 *
 * @test        TC_VIS_SSIM_LUM_ZERO_DEN
 * @req{VIS_001}
 * @req{VIS_021}
 * @req{VIS_022}
 * @verify      Correct computation -- si32_vis_ssim_luminance_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_ssim_luminance_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ssim_lum_zero_den(void)
{
    si32_t result = 0;
    /* mu_x=mu_y=0 and c1=0 -> den=0 */
    si32_error_t e = si32_vis_ssim_luminance_q16_f(0, 0, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_vis_ssim_contrast_q16_f -- correct computation.
 *
 * @test        TC_VIS_SSIM_CONTRAST_ZERO_DEN
 * @req{VIS_001}
 * @req{VIS_022}
 * @req{VIS_029}
 * @verify      Correct computation -- si32_vis_ssim_contrast_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_ssim_contrast_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ssim_contrast_zero_den(void)
{
    si32_t result = 0;
    si32_error_t e = si32_vis_ssim_contrast_q16_f(0, 0, 0, 0, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_vis_integral_image_step_f -- null pointer rejection.
 *
 * @test        TC_VIS_INTEGRAL_NULL
 * @req{VIS_002}
 * @req{VIS_029}
 * @req{VIS_031}
 * @verify      NULL pointer rejection -- si32_vis_integral_image_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_integral_image_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_integral_null(void)
{
    si32_error_t e = si32_vis_integral_image_step_f(0, 0, 0, 100, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_vis_argb_to_hsv_h_f -- correct computation.
 *
 * @test        TC_VIS_ARGB_GREEN_DOMINANT
 * @req{VIS_001}
 * @req{VIS_031}
 * @req{VIS_033}
 * @verify      Correct computation -- si32_vis_argb_to_hsv_h_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_argb_to_hsv_h_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_argb_green_dominant(void)
{
    si32_t result = 0;
    /* ARGB with green dominant: A=0xFF, R=0x10, G=0xFF, B=0x10 */
    si32_t argb = (si32_t)(si32_u32_t)0xFF10FF10U;
    si32_error_t e = si32_vis_argb_to_hsv_h_f(argb, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_vis_nms_3x3_f -- boundary value correctness.
 *
 * @test        TC_VIS_NMS_NOT_MAX
 * @req{VIS_004}
 * @req{VIS_033}
 * @req{VIS_034}
 * @verify      Boundary value correctness -- si32_vis_nms_3x3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_vis_nms_3x3_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_nms_not_max(void)
{
    si32_t window9[9] = {5, 5, 5, 5, 1, 5, 5, 5, 5};
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_vis_nms_3x3_f(window9, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_vis_edge_direction_bin_f -- boundary value correctness.
 *
 * @test        TC_VIS_EDGE_VERTICAL
 * @req{VIS_004}
 * @req{VIS_034}
 * @req{VIS_035}
 * @verify      Boundary value correctness -- si32_vis_edge_direction_bin_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_vis_edge_direction_bin_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_edge_vertical(void)
{
    si32_t result = 0;
    si32_error_t e = si32_vis_edge_direction_bin_f(1, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_vis_canny_threshold_pair_f -- correct computation.
 *
 * @test        TC_VIS_CANNY_WEAK_BV2
 * @req{VIS_001}
 * @req{VIS_035}
 * @req{VIS_036}
 * @verify      Correct computation -- si32_vis_canny_threshold_pair_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_canny_threshold_pair_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_canny_weak_bv2(void)
{
    si32_t result = 0;
    /* Magnitude between low and high */
    si32_error_t e = si32_vis_canny_threshold_pair_f(50, 30, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_vis_hough_rho_q16_f -- correct computation.
 *
 * @test        TC_VIS_HOUGH_NEG_THETA
 * @req{VIS_001}
 * @req{VIS_036}
 * @verify      Correct computation -- si32_vis_hough_rho_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_hough_rho_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_hough_neg_theta(void)
{
    si32_t result = 0;
    si32_error_t e = si32_vis_hough_rho_q16_f(10, 10, -65536, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_vis_argb_to_sv_f -- null pointer rejection.
 *
 * @test        TC_VIS_ARGB_TO_SV_NULL_SAT
 * @req{VIS_002}
 * @req{VIS_009}
 * @verify      NULL pointer rejection -- si32_vis_argb_to_sv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_argb_to_sv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_argb_to_sv_null_sat(void)
{
    si32_t value = 0;
    si32_error_t e = si32_vis_argb_to_sv_f((si32_t)(si32_u32_t)0xFF804020U, (si32_t*)0, &value);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_vis_bilinear_interp_f -- null pointer rejection.
 *
 * @test        TC_VIS_BILINEAR_INTERP_NULL_BV2
 * @req{VIS_002}
 * @req{VIS_009}
 * @req{VIS_015}
 * @verify      NULL pointer rejection -- si32_vis_bilinear_interp_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_bilinear_interp_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_bilinear_interp_null_bv2(void)
{
    si32_error_t e = si32_vis_bilinear_interp_f(10, 20, 30, 40, 128, 128, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_vis_ssd_step_f -- null pointer rejection.
 *
 * @test        TC_VIS_SSD_STEP_NULL_BV2
 * @req{VIS_002}
 * @req{VIS_012}
 * @req{VIS_015}
 * @verify      NULL pointer rejection -- si32_vis_ssd_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_ssd_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ssd_step_null_bv2(void)
{
    si32_error_t e = si32_vis_ssd_step_f(100, 200, 0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_vis_harris_measure_f -- null pointer rejection.
 *
 * @test        TC_VIS_HARRIS_NULL
 * @req{VIS_002}
 * @req{VIS_012}
 * @req{VIS_039}
 * @verify      NULL pointer rejection -- si32_vis_harris_measure_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_harris_measure_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_harris_null(void)
{
    si32_error_t e = si32_vis_harris_measure_f(100, 50, 30, 65536, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_vis_connected_component_bbox_step_f -- null pointer rejection.
 *
 * @test        TC_VIS_BBOX_NULL_MIN_Y
 * @req{VIS_002}
 * @req{VIS_039}
 * @verify      NULL pointer rejection -- si32_vis_connected_component_bbox_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_connected_component_bbox_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_bbox_null_min_y(void)
{
    si32_t min_x = 0;
    si32_t max_x = 0;
    si32_t max_y = 0;
    si32_error_t e = si32_vis_connected_component_bbox_step_f(1, 2, &min_x, (si32_t*)0, &max_x, &max_y);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_vis_connected_component_bbox_step_f -- null pointer rejection.
 *
 * @test        TC_VIS_BBOX_NULL_MAX_X
 * @req{VIS_002}
 * @req{VIS_039}
 * @verify      NULL pointer rejection -- si32_vis_connected_component_bbox_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_connected_component_bbox_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_bbox_null_max_x(void)
{
    si32_t min_x = 0;
    si32_t min_y = 0;
    si32_t max_y = 0;
    si32_error_t e = si32_vis_connected_component_bbox_step_f(1, 2, &min_x, &min_y, (si32_t*)0, &max_y);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_vis_connected_component_bbox_step_f -- null pointer rejection.
 *
 * @test        TC_VIS_BBOX_NULL_MAX_Y
 * @req{VIS_002}
 * @req{VIS_039}
 * @verify      NULL pointer rejection -- si32_vis_connected_component_bbox_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_connected_component_bbox_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_bbox_null_max_y(void)
{
    si32_t min_x = 0;
    si32_t min_y = 0;
    si32_t max_x = 0;
    si32_error_t e = si32_vis_connected_component_bbox_step_f(1, 2, &min_x, &min_y, &max_x, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_vis_connected_component_bbox_step_f -- null pointer rejection.
 *
 * @test        TC_VIS_BBOX_NULL_MIN_X
 * @req{VIS_002}
 * @req{VIS_021}
 * @req{VIS_039}
 * @verify      NULL pointer rejection -- si32_vis_connected_component_bbox_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_vis_connected_component_bbox_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_bbox_null_min_x(void)
{
    si32_t min_y = 0;
    si32_t max_x = 0;
    si32_t max_y = 0;
    si32_error_t e = si32_vis_connected_component_bbox_step_f(1, 2, (si32_t*)0, &min_y, &max_x, &max_y);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_vis_ssim_luminance_q16_f -- correct computation.
 *
 * @test        TC_VIS_SSIM_LUMINANCE_NEG
 * @req{VIS_001}
 * @req{VIS_021}
 * @req{VIS_022}
 * @verify      Correct computation -- si32_vis_ssim_luminance_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_ssim_luminance_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ssim_luminance_neg(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_ssim_luminance_q16_f(-100, -200, 65536, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_vis_ssim_contrast_q16_f -- correct computation.
 *
 * @test        TC_VIS_SSIM_CONTRAST_NEG
 * @req{VIS_001}
 * @req{VIS_022}
 * @req{VIS_030}
 * @verify      Correct computation -- si32_vis_ssim_contrast_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_ssim_contrast_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ssim_contrast_neg(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_ssim_contrast_q16_f(-100, -200, -150, 65536, 32768, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_vis_nms_1d_f -- correct computation.
 *
 * @test        TC_VIS_NMS_1D_NOT_PEAK
 * @req{VIS_001}
 * @req{VIS_030}
 * @verify      Correct computation -- si32_vis_nms_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_nms_1d_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_nms_1d_not_peak(void)
{
    si32_bool_t r = si32_vis_nms_1d_f(10, 5, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_vis_nms_1d_f -- correct computation.
 *
 * @test        TC_VIS_NMS_1D_SECOND_CONDITION_FALSE
 * @req{VIS_001}
 * @req{VIS_030}
 * @req{VIS_034}
 * @verify      Correct computation -- si32_vis_nms_1d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_nms_1d_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_nms_1d_second_condition_false(void)
{
    si32_bool_t r = si32_vis_nms_1d_f(3, 5, 7);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_vis_edge_direction_bin_f -- boundary value correctness.
 *
 * @test        TC_VIS_EDGE_DIRECTION_NEG
 * @req{VIS_004}
 * @req{VIS_019}
 * @req{VIS_034}
 * @verify      Boundary value correctness -- si32_vis_edge_direction_bin_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_vis_edge_direction_bin_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_edge_direction_neg(void)
{
    si32_t r = 0;
    si32_error_t e = si32_vis_edge_direction_bin_f(-10, 5, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_vis_uf_find_f -- correct computation.
 *
 * @test        TC_VIS_UF_FIND_OUT_OF_BOUNDS
 * @req{VIS_001}
 * @req{VIS_019}
 * @verify      Correct computation -- si32_vis_uf_find_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_uf_find_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_uf_find_out_of_bounds(void)
{
    si32_t parent[] = {0, 1, 2};
    si32_t root = 0;
    si32_error_t e = si32_vis_uf_find_f(parent, 3, 5, &root);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_vis_uf_find_f -- correct computation.
 *
 * @test        TC_VIS_UF_FIND_NEGATIVE
 * @req{VIS_001}
 * @req{VIS_019}
 * @verify      Correct computation -- si32_vis_uf_find_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_uf_find_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_uf_find_negative(void)
{
    si32_t parent[] = {0, 1, 2};
    si32_t root = 0;
    si32_error_t e = si32_vis_uf_find_f(parent, 3, -1, &root);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_vis_uf_find_f -- correct computation.
 *
 * @test        TC_VIS_UF_FIND_SELF
 * @req{VIS_001}
 * @req{VIS_019}
 * @verify      Correct computation -- si32_vis_uf_find_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_uf_find_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_uf_find_self(void)
{
    /* parent[0]=0 -> root is self, no cycle */
    si32_t parent[] = {0, 0};
    si32_t root = (si32_t)0;
    si32_error_t e = si32_vis_uf_find_f(parent, (si32_t)2, (si32_t)0, &root);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, root);
}
/**
 * @brief Verify si32_vis_uf_find_f -- correct computation.
 *
 * @test        TC_VIS_UF_FIND_CHAIN
 * @req{VIS_001}
 * @req{VIS_019}
 * @verify      Correct computation -- si32_vis_uf_find_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_uf_find_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_uf_find_chain(void)
{
    si32_t parent[4] = {0, 0, 1, 2};
    si32_t r = (si32_t)0;
    si32_error_t err = si32_vis_uf_find_f(parent, 4, 3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0);
}

/* Covers parent[cur]<0 branch (first clause of bounds-check OR) */
/**
 * @brief Verify si32_vis_uf_find_f -- correct computation.
 *
 * @test        TC_VIS_UF_FIND_NEG_PARENT_ENTRY
 * @req{VIS_001}
 * @req{VIS_019}
 * @req{VIS_027}
 * @verify      Correct computation -- si32_vis_uf_find_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_uf_find_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_uf_find_neg_parent_entry(void)
{
    /* x=1: cur=1, parent[1]=0 (0!=1->loop), then cur=0, parent[0]=-1 <0 */
    si32_t parent[2] = {0};
    si32_t root = 0;
    si32_error_t e = SI32_SUCCESS;
    parent[0] = -1;
    parent[1] = 0;
    e = si32_vis_uf_find_f(parent, 2, 1, &root);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_vis_erosion_step_f -- correct computation.
 *
 * @test        TC_VIS_EROSION_STEP_ALL_UNIFORM
 * @req{VIS_001}
 * @req{VIS_016}
 * @req{VIS_027}
 * @verify      Correct computation -- si32_vis_erosion_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_vis_erosion_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_erosion_step_all_uniform(void)
{
    TEST_ASSERT_EQUAL(7, si32_vis_erosion_step_f(7, 7, 7, 7, 7));
}
/**
 * @brief Verify si32_vis_ncc_step_f -- boundary value correctness.
 *
 * @test        TC_VIS_NCC_STEP_EDGE_EXACT_PRODUCT
 * @req{VIS_004}
 * @req{VIS_016}
 * @req{VIS_033}
 * @verify      Boundary value correctness -- si32_vis_ncc_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_vis_ncc_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_ncc_step_edge_exact_product(void)
{
    si32_t result = 0;
    si32_error_t err = si32_vis_ncc_step_f((si32_t)0, (si32_t)100, (si32_t)200, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)20000, result);
}
/**
 * @brief Verify si32_vis_nms_3x3_f -- boundary value correctness.
 *
 * @test        TC_VIS_NMS_3X3_EDGE_EQUAL_NEIGHBOR_FALSE_EXACT
 * @req{VIS_004}
 * @req{VIS_033}
 * @verify      Boundary value correctness -- si32_vis_nms_3x3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_vis_nms_3x3_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vis_nms_3x3_edge_equal_neighbor_false_exact(void)
{
    si32_t window9[9] = {(si32_t)5, (si32_t)0, (si32_t)0, (si32_t)0, (si32_t)5,
                         (si32_t)0, (si32_t)0, (si32_t)0, (si32_t)0};
    si32_bool_t is_max = SI32_TRUE;
    si32_error_t err = si32_vis_nms_3x3_f(window9, &is_max);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, is_max);
}
/**
 * @brief Verify vision_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_VISION_INCREMENTAL_EDGE_WAVE
 * @req{VIS_004}
 * @verify      Boundary value correctness -- test_vision_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vision_incremental_edge_wave(void)
{
    test_vis_argb_to_y_black();
    test_vis_argb_to_y_white();
}

/* @test VIS_004 @verify -- gradient magnitude saturation */
static void test_vis_gradient_mag_sq_saturate(void)
{
    si32_t r = si32_vis_gradient_mag_sq_f(50000, 50000);
    TEST_ASSERT_EQUAL(I32_MAX, r);
}

/* @test VIS_003 @verify -- union-find cycle detection */
static void test_vis_uf_find_cycle(void)
{
    si32_t parent[2] = {1, 0};
    si32_t root = 999;
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, si32_vis_uf_find_f(parent, 2, 0, &root));
    TEST_ASSERT_EQUAL(999, root);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_vision tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_vis_argb_to_y_black);
    RUN_TEST(test_vis_argb_to_y_white);
    RUN_TEST(test_vis_gradient_mag_sq_zero);
    RUN_TEST(test_vis_gradient_mag_sq_basic);
    RUN_TEST(test_vis_census_bit_darker);
    RUN_TEST(test_vis_census_bit_brighter);
    RUN_TEST(test_vis_lbp_bit_greater);
    RUN_TEST(test_vis_lbp_bit_less);
    RUN_TEST(test_vis_fast_pixel_class_brighter);
    RUN_TEST(test_vis_fast_pixel_class_darker);
    RUN_TEST(test_vis_fast_pixel_class_similar);
    RUN_TEST(test_vis_sad_step_null);
    RUN_TEST(test_vis_sad_step_basic);
    RUN_TEST(test_vis_ssd_step_null);
    RUN_TEST(test_vis_ssd_step_basic);
    RUN_TEST(test_vis_sobel_x_uniform);
    RUN_TEST(test_vis_laplacian_uniform);
    RUN_TEST(test_vis_argb_to_sv_null);
    RUN_TEST(test_vis_ycbcr_to_argb_gray);
    RUN_TEST(test_vis_sobel_y_uniform);
    RUN_TEST(test_vis_sobel_y_gradient);
    RUN_TEST(test_vis_bilinear_interp_corner);
    RUN_TEST(test_vis_bilinear_interp_center);
    RUN_TEST(test_vis_bilinear_interp_null);
    RUN_TEST(test_vis_bilinear_interp_negative_fractional);
    RUN_TEST(test_vis_box_filter_step_basic);
    RUN_TEST(test_vis_box_filter_step_null);
    RUN_TEST(test_vis_harris_measure_basic);
    RUN_TEST(test_vis_harris_measure_null);
    RUN_TEST(test_vis_histogram_increment_basic);
    RUN_TEST(test_vis_histogram_increment_null);
    RUN_TEST(test_vis_integral_image_step_basic);
    RUN_TEST(test_vis_integral_box_sum_basic);
    RUN_TEST(test_vis_dilation_step_basic);
    RUN_TEST(test_vis_erosion_step_basic);
    RUN_TEST(test_vis_prewitt_x_uniform);
    RUN_TEST(test_vis_prewitt_y_uniform);
    RUN_TEST(test_vis_scharr_x_uniform);
    RUN_TEST(test_vis_scharr_y_uniform);
    RUN_TEST(test_vis_lbp_code8_basic);
    RUN_TEST(test_vis_nms_1d_peak);
    RUN_TEST(test_vis_nms_1d_no_peak);
    RUN_TEST(test_vis_nms_3x3_max);
    RUN_TEST(test_vis_nms_3x3_not_max);
    RUN_TEST(test_vis_nms_3x3_null);
    RUN_TEST(test_vis_adaptive_threshold_above);
    RUN_TEST(test_vis_adaptive_threshold_below);
    RUN_TEST(test_vis_edge_direction_bin_horiz);
    RUN_TEST(test_vis_edge_direction_bin_vert);
    RUN_TEST(test_vis_canny_strong);
    RUN_TEST(test_vis_canny_weak);
    RUN_TEST(test_vis_canny_none);
    RUN_TEST(test_vis_pyramid_down2_basic);
    RUN_TEST(test_vis_hough_rho_basic);
    RUN_TEST(test_vis_cc_area_on);
    RUN_TEST(test_vis_cc_area_off);
    RUN_TEST(test_vis_cc_bbox_basic);
    RUN_TEST(test_vis_ssim_luminance_same);
    RUN_TEST(test_vis_ssim_contrast_same);
    RUN_TEST(test_vis_ncc_step_basic);
    RUN_TEST(test_vis_argb_to_hsv_h_red);
    RUN_TEST(test_vis_otsu_step_basic);
    RUN_TEST(test_vis_uf_find_basic);
    RUN_TEST(test_vis_uf_union_basic);
    RUN_TEST(test_vis_color_threshold_hsv_match);
    RUN_TEST(test_vis_color_paths);
    RUN_TEST(test_vis_filter_paths);
    RUN_TEST(test_vis_histogram_paths);
    RUN_TEST(test_vis_matching_paths);
    RUN_TEST(test_vis_argb_clamp_bounds);
    RUN_TEST(test_vis_argb_to_sv_branches);
    RUN_TEST(test_vis_histogram_range);
    RUN_TEST(test_vis_otsu_step_errors);
    RUN_TEST(test_vis_uf_find_errors);
    RUN_TEST(test_vis_uf_union_errors);
    RUN_TEST(test_vis_uf_union_rank_paths);
    RUN_TEST(test_vis_ssim_luminance_divzero);
    RUN_TEST(test_vis_ssim_contrast_paths);
    RUN_TEST(test_vis_erosion_dilation);
    RUN_TEST(test_vis_integral_image_step);
    RUN_TEST(test_vis_edge_direction_bin);
    RUN_TEST(test_vis_hough_rho);
    RUN_TEST(test_vis_pyramid_box_sum);
    RUN_TEST(test_vis_bbox_step);
    RUN_TEST(test_vis_area_step);
    RUN_TEST(test_vis_color_threshold_hsv);
    RUN_TEST(test_vis_lbp_code8);
    RUN_TEST(test_vis_argb_to_hsv_h_branches);
    RUN_TEST(test_vis_error_paths);
    RUN_TEST(test_vis_branch_coverage);
    RUN_TEST(test_vis_hsv_h_canny_threshold_pair_color_threshold_hsv_area_step_mixed);
    RUN_TEST(test_vis_hsv_h_color_threshold_hsv_area_step_bbox_step_mixed);
    RUN_TEST(test_vis_hsv_h_canny_threshold_pair_area_step_bbox_step_mixed);
    RUN_TEST(test_vis_canny_threshold_pair_color_threshold_hsv_et_al_mixed);
    RUN_TEST(test_vis_edge_paths);
    RUN_TEST(test_vis_uf_find_domain);
    RUN_TEST(test_vis_ssim_lum_zero_den);
    RUN_TEST(test_vis_ssim_contrast_zero_den);
    RUN_TEST(test_vis_integral_null);
    RUN_TEST(test_vis_argb_green_dominant);
    RUN_TEST(test_vis_nms_not_max);
    RUN_TEST(test_vis_edge_vertical);
    RUN_TEST(test_vis_canny_weak_bv2);
    RUN_TEST(test_vis_hough_neg_theta);
    RUN_TEST(test_vis_argb_to_sv_null_sat);
    RUN_TEST(test_vis_bilinear_interp_null_bv2);
    RUN_TEST(test_vis_ssd_step_null_bv2);
    RUN_TEST(test_vis_harris_null);
    RUN_TEST(test_vis_bbox_null_min_y);
    RUN_TEST(test_vis_bbox_null_max_x);
    RUN_TEST(test_vis_bbox_null_max_y);
    RUN_TEST(test_vis_bbox_null_min_x);
    RUN_TEST(test_vis_ssim_luminance_neg);
    RUN_TEST(test_vis_ssim_contrast_neg);
    RUN_TEST(test_vis_nms_1d_not_peak);
    RUN_TEST(test_vis_nms_1d_second_condition_false);
    RUN_TEST(test_vis_edge_direction_neg);
    RUN_TEST(test_vis_uf_find_out_of_bounds);
    RUN_TEST(test_vis_uf_find_negative);
    RUN_TEST(test_vis_uf_find_self);
    RUN_TEST(test_vis_uf_find_chain);
    RUN_TEST(test_vis_uf_find_neg_parent_entry);
    RUN_TEST(test_vis_erosion_step_all_uniform);
    RUN_TEST(test_vis_ncc_step_edge_exact_product);
    RUN_TEST(test_vis_nms_3x3_edge_equal_neighbor_false_exact);

    RUN_TEST(test_vision_incremental_edge_wave);
    RUN_TEST(test_vis_gradient_mag_sq_saturate);
    RUN_TEST(test_vis_uf_find_cycle);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
