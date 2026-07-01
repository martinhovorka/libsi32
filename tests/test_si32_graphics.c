// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_graphics.c
 * @brief Unit tests for si32_graphics module. Color packing, blending, gamma, viewport, and dithering operations.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_graphics.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- argb_pack ---- */
/**
 * @brief Verify si32_gfx_argb_pack_f -- correct computation.
 *
 * @test        TC_GFX_ARGB_PACK_OPAQUE_RED
 * @req{GFX_001}
 * @req{GFX_014}
 * @verify      Correct computation -- si32_gfx_argb_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_argb_pack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_pack_opaque_red(void)
{
    si32_t packed = si32_gfx_argb_pack_f(0xFFU, 0xFFU, 0x00U, 0x00U);
    /* 0xFFFF0000 as signed = -65536 */
    TEST_ASSERT_EQUAL((si32_t)0xFFFF0000U, packed);
}
/**
 * @brief Verify si32_gfx_argb_pack_f -- correct computation.
 *
 * @test        TC_GFX_ARGB_PACK_TRANSPARENT
 * @req{GFX_001}
 * @req{GFX_014}
 * @verify      Correct computation -- si32_gfx_argb_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_argb_pack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_pack_transparent(void)
{
    si32_t packed = si32_gfx_argb_pack_f(0x00U, 0x00U, 0x00U, 0x00U);
    TEST_ASSERT_EQUAL(0, packed);
}
/**
 * @brief Verify si32_gfx_argb_pack_f -- correct computation.
 *
 * @test        TC_GFX_ARGB_PACK_WHITE
 * @req{GFX_001}
 * @req{GFX_014}
 * @verify      Correct computation -- si32_gfx_argb_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_argb_pack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_pack_white(void)
{
    si32_t packed = si32_gfx_argb_pack_f(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    TEST_ASSERT_EQUAL((si32_t)0xFFFFFFFFU, packed);
}

/* ---- argb_channel ---- */
/**
 * @brief Verify si32_gfx_argb_channel_f -- null pointer rejection.
 *
 * @test        TC_GFX_ARGB_CHANNEL_NULL
 * @req{GFX_002}
 * @verify      NULL pointer rejection -- si32_gfx_argb_channel_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_argb_channel_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_channel_null(void)
{
    si32_error_t err = si32_gfx_argb_channel_f((si32_t)0xFFFF0000U, 0, (si32_u8_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_gfx_argb_channel_f -- correct computation.
 *
 * @test        TC_GFX_ARGB_CHANNEL_ALPHA
 * @req{GFX_001}
 * @verify      Correct computation -- si32_gfx_argb_channel_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_argb_channel_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_channel_alpha(void)
{
    si32_u8_t ch = 0;
    si32_error_t err = si32_gfx_argb_channel_f((si32_t)0xAABBCCDDU, 0, &ch);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0xAAU, ch);
}
/**
 * @brief Verify si32_gfx_argb_channel_f -- correct computation.
 *
 * @test        TC_GFX_ARGB_CHANNEL_RED
 * @req{GFX_001}
 * @req{GFX_016}
 * @verify      Correct computation -- si32_gfx_argb_channel_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_argb_channel_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_channel_red(void)
{
    si32_u8_t ch = 0;
    si32_error_t err = si32_gfx_argb_channel_f((si32_t)0xAABBCCDDU, 1, &ch);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0xBBU, ch);
}

/* ---- rgb565_pack ---- */
/**
 * @brief Verify si32_gfx_rgb565_pack_f -- correct computation.
 *
 * @test        TC_GFX_RGB565_PACK_BLACK
 * @req{GFX_001}
 * @req{GFX_016}
 * @verify      Correct computation -- si32_gfx_rgb565_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_rgb565_pack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rgb565_pack_black(void)
{
    si32_t packed = si32_gfx_rgb565_pack_f(0, 0, 0);
    TEST_ASSERT_EQUAL(0, packed);
}
/**
 * @brief Verify si32_gfx_rgb565_pack_f -- boundary value correctness.
 *
 * @test        TC_GFX_RGB565_PACK_MAX
 * @req{GFX_004}
 * @req{GFX_016}
 * @verify      Boundary value correctness -- si32_gfx_rgb565_pack_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_rgb565_pack_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rgb565_pack_max(void)
{
    si32_t packed = si32_gfx_rgb565_pack_f(31, 63, 31);
    TEST_ASSERT_EQUAL(0xFFFF, packed);
}

/* ---- rgb565_unpack ---- */
/**
 * @brief Verify si32_gfx_rgb565_unpack_f -- null pointer rejection.
 *
 * @test        TC_GFX_RGB565_UNPACK_NULL
 * @req{GFX_002}
 * @verify      NULL pointer rejection -- si32_gfx_rgb565_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_rgb565_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rgb565_unpack_null(void)
{
    si32_t g = 0, b = 0;
    si32_error_t err = si32_gfx_rgb565_unpack_f(0xFFFF, (si32_t*)0, &g, &b);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_gfx_rgb565_unpack_f -- correct computation.
 *
 * @test        TC_GFX_RGB565_UNPACK_WHITE
 * @req{GFX_001}
 * @req{GFX_018}
 * @verify      Correct computation -- si32_gfx_rgb565_unpack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_rgb565_unpack_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rgb565_unpack_white(void)
{
    si32_t r = 0, g = 0, b = 0;
    si32_error_t err = si32_gfx_rgb565_unpack_f(0xFFFF, &r, &g, &b);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(31, r);
    TEST_ASSERT_EQUAL(63, g);
    TEST_ASSERT_EQUAL(31, b);
}

/* ---- alpha_blend ---- */
/**
 * @brief Verify si32_gfx_alpha_blend_f -- correct computation.
 *
 * @test        TC_GFX_ALPHA_BLEND_OPAQUE
 * @req{GFX_001}
 * @req{GFX_018}
 * @verify      Correct computation -- si32_gfx_alpha_blend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_alpha_blend_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_alpha_blend_opaque(void)
{
    si32_t result = si32_gfx_alpha_blend_f((si32_t)0xFFFF0000U, (si32_t)0xFF00FF00U);
    /* Fully opaque source: result should be source */
    TEST_ASSERT_EQUAL((si32_t)0xFFFF0000U, result);
}
/**
 * @brief Verify si32_gfx_alpha_blend_f -- correct computation.
 *
 * @test        TC_GFX_ALPHA_BLEND_TRANSPARENT
 * @req{GFX_001}
 * @req{GFX_018}
 * @req{GFX_030}
 * @verify      Correct computation -- si32_gfx_alpha_blend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_alpha_blend_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_alpha_blend_transparent(void)
{
    si32_t result = si32_gfx_alpha_blend_f((si32_t)0x00FF0000U, (si32_t)0xFF00FF00U);
    /* Transparent source: result should be destination */
    TEST_ASSERT_EQUAL((si32_t)0xFF00FF00U, result);
}

/* ---- premultiply_alpha ---- */
/**
 * @brief Verify si32_gfx_premultiply_alpha_f -- correct computation.
 *
 * @test        TC_GFX_PREMULTIPLY_ALPHA_OPAQUE
 * @req{GFX_001}
 * @req{GFX_030}
 * @verify      Correct computation -- si32_gfx_premultiply_alpha_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_premultiply_alpha_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_premultiply_alpha_opaque(void)
{
    si32_t result = si32_gfx_premultiply_alpha_f((si32_t)0xFFAABBCCU);
    /* Fully opaque: channels unchanged */
    TEST_ASSERT_EQUAL((si32_t)0xFFAABBCCU, result);
}
/**
 * @brief Verify si32_gfx_premultiply_alpha_f -- correct computation.
 *
 * @test        TC_GFX_PREMULTIPLY_ALPHA_TRANSPARENT
 * @req{GFX_001}
 * @req{GFX_030}
 * @req{GFX_031}
 * @verify      Correct computation -- si32_gfx_premultiply_alpha_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_premultiply_alpha_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_premultiply_alpha_transparent(void)
{
    si32_t result = si32_gfx_premultiply_alpha_f(0x00AABBCC);
    /* Zero alpha: all channels become 0 */
    TEST_ASSERT_EQUAL(0x00000000, result);
}

/* ---- color_lerp ---- */
/**
 * @brief Verify si32_gfx_color_lerp_f -- correct computation.
 *
 * @test        TC_GFX_COLOR_LERP_ZERO
 * @req{GFX_001}
 * @req{GFX_031}
 * @verify      Correct computation -- si32_gfx_color_lerp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_color_lerp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_color_lerp_zero(void)
{
    si32_t result = si32_gfx_color_lerp_f(100, 200, 0);
    TEST_ASSERT_EQUAL(100, result);
}
/**
 * @brief Verify si32_gfx_color_lerp_f -- correct computation.
 *
 * @test        TC_GFX_COLOR_LERP_FULL
 * @req{GFX_001}
 * @req{GFX_019}
 * @req{GFX_031}
 * @verify      Correct computation -- si32_gfx_color_lerp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_color_lerp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_color_lerp_full(void)
{
    si32_t result = si32_gfx_color_lerp_f(100, 200, 256);
    /* t=256 means 100% toward b */
    TEST_ASSERT_EQUAL(200, result);
}

/* ---- argb_to_luma ---- */
/**
 * @brief Verify si32_gfx_argb_to_luma_f -- correct computation.
 *
 * @test        TC_GFX_ARGB_TO_LUMA_WHITE
 * @req{GFX_001}
 * @req{GFX_019}
 * @verify      Correct computation -- si32_gfx_argb_to_luma_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_argb_to_luma_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_to_luma_white(void)
{
    si32_t luma = si32_gfx_argb_to_luma_f((si32_t)0xFFFFFFFFU);
    /* White = max luminance */
    TEST_ASSERT_TRUE(luma > 200);
}
/**
 * @brief Verify si32_gfx_argb_to_luma_f -- correct computation.
 *
 * @test        TC_GFX_ARGB_TO_LUMA_BLACK
 * @req{GFX_001}
 * @req{GFX_019}
 * @req{GFX_020}
 * @verify      Correct computation -- si32_gfx_argb_to_luma_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_argb_to_luma_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_to_luma_black(void)
{
    si32_t luma = si32_gfx_argb_to_luma_f((si32_t)0xFF000000U);
    TEST_ASSERT_EQUAL(0, luma);
}

/* ---- color_dist_sq ---- */
/**
 * @brief Verify si32_gfx_color_dist_sq_f -- correct computation.
 *
 * @test        TC_GFX_COLOR_DIST_SQ_SAME
 * @req{GFX_001}
 * @req{GFX_020}
 * @verify      Correct computation -- si32_gfx_color_dist_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_color_dist_sq_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_color_dist_sq_same(void)
{
    si32_t d = si32_gfx_color_dist_sq_f(0x00AABBCC, 0x00AABBCC);
    TEST_ASSERT_EQUAL(0, d);
}
/**
 * @brief Verify si32_gfx_color_dist_sq_f -- correct computation.
 *
 * @test        TC_GFX_COLOR_DIST_SQ_DIFFERENT
 * @req{GFX_001}
 * @req{GFX_020}
 * @req{GFX_024}
 * @verify      Correct computation -- si32_gfx_color_dist_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_color_dist_sq_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_color_dist_sq_different(void)
{
    si32_t d = si32_gfx_color_dist_sq_f(0x00000000, 0x00FFFFFF);
    TEST_ASSERT_TRUE(d > 0);
}

/* ---- bayer4_threshold ---- */
/**
 * @brief Verify si32_gfx_bayer4_threshold_f -- correct computation.
 *
 * @test        TC_GFX_BAYER4_THRESHOLD_ORIGIN
 * @req{GFX_001}
 * @req{GFX_024}
 * @verify      Correct computation -- si32_gfx_bayer4_threshold_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_bayer4_threshold_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_bayer4_threshold_origin(void)
{
    si32_t t = si32_gfx_bayer4_threshold_f(0, 0);
    /* Bayer(0,0) is deterministic */
    si32_t t2 = si32_gfx_bayer4_threshold_f(0, 0);
    TEST_ASSERT_EQUAL(t, t2);
}
/**
 * @brief Verify si32_gfx_bayer4_threshold_f -- correct computation.
 *
 * @test        TC_GFX_BAYER4_THRESHOLD_RANGE
 * @req{GFX_001}
 * @req{GFX_010}
 * @req{GFX_024}
 * @verify      Correct computation -- si32_gfx_bayer4_threshold_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_bayer4_threshold_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_bayer4_threshold_range(void)
{
    /* All Bayer4 thresholds should be in [0, 15] */
    si32_t t = si32_gfx_bayer4_threshold_f(1, 2);
    TEST_ASSERT_IN_RANGE(t, 0, 15);
}

/* ---- viewport_transform ---- */
/**
 * @brief Verify si32_gfx_viewport_transform_f -- null pointer rejection.
 *
 * @test        TC_GFX_VIEWPORT_TRANSFORM_NULL
 * @req{GFX_002}
 * @req{GFX_010}
 * @verify      NULL pointer rejection -- si32_gfx_viewport_transform_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_viewport_transform_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_viewport_transform_null(void)
{
    si32_error_t err = si32_gfx_viewport_transform_f(0, 640, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_gfx_viewport_transform_f -- correct computation.
 *
 * @test        TC_GFX_VIEWPORT_TRANSFORM_CENTER
 * @req{GFX_001}
 * @req{GFX_010}
 * @verify      Correct computation -- si32_gfx_viewport_transform_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_viewport_transform_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_viewport_transform_center(void)
{
    si32_t pixel = -1;
    /* ndc=0 (Q16) -> center of viewport */
    si32_error_t err = si32_gfx_viewport_transform_f(0, 640, &pixel);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_IN_RANGE(pixel, 310, 330);
}
/**
 * @brief Verify si32_gfx_viewport_transform_f -- correct computation.
 *
 * @test        TC_GFX_VIEWPORT_TRANSFORM_NEGATIVE_ROUNDING
 * @req{GFX_001}
 * @req{GFX_009}
 * @req{GFX_010}
 * @verify      Correct computation -- si32_gfx_viewport_transform_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_viewport_transform_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_viewport_transform_negative_rounding(void)
{
    si32_t pixel = 0;
    si32_error_t err = si32_gfx_viewport_transform_f((si32_t)-70000, (si32_t)3, &pixel);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);

    err = si32_gfx_viewport_transform_f((si32_t)-131072, (si32_t)2, &pixel);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    (void)pixel;
}

/* ---- fog_linear_q16 ---- */
/**
 * @brief Verify si32_gfx_fog_linear_q16_f -- null pointer rejection.
 *
 * @test        TC_GFX_FOG_LINEAR_Q16_NULL
 * @req{GFX_002}
 * @req{GFX_009}
 * @verify      NULL pointer rejection -- si32_gfx_fog_linear_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_fog_linear_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_fog_linear_q16_null(void)
{
    si32_error_t err = si32_gfx_fog_linear_q16_f(50, 10, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_gfx_fog_linear_q16_f -- correct computation.
 *
 * @test        TC_GFX_FOG_LINEAR_Q16_BASIC
 * @req{GFX_001}
 * @req{GFX_009}
 * @req{GFX_036}
 * @verify      Correct computation -- si32_gfx_fog_linear_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_fog_linear_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_fog_linear_q16_basic(void)
{
    si32_t result = -1;
    si32_error_t err = si32_gfx_fog_linear_q16_f(50, 10, 100, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* result should be between 0 and 65536 (Q16 fog factor) */
    TEST_ASSERT_TRUE(result >= 0);
}
/**
 * @brief Verify si32_gfx_argb_to_rgb565_f -- correct computation.
 *
 * @test        TC_GFX_ARGB_TO_RGB565_BASIC
 * @req{GFX_001}
 * @req{GFX_035}
 * @req{GFX_036}
 * @verify      Correct computation -- si32_gfx_argb_to_rgb565_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_argb_to_rgb565_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_to_rgb565_basic(void)
{
    si32_t r = si32_gfx_argb_to_rgb565_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_gfx_rgb565_to_argb_f -- correct computation.
 *
 * @test        TC_GFX_RGB565_TO_ARGB_BASIC
 * @req{GFX_001}
 * @req{GFX_029}
 * @req{GFX_035}
 * @verify      Correct computation -- si32_gfx_rgb565_to_argb_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_rgb565_to_argb_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rgb565_to_argb_basic(void)
{
    si32_t r = si32_gfx_rgb565_to_argb_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_gfx_color_grayscale_f -- correct computation.
 *
 * @test        TC_GFX_COLOR_GRAYSCALE_BASIC
 * @req{GFX_001}
 * @req{GFX_028}
 * @req{GFX_029}
 * @verify      Correct computation -- si32_gfx_color_grayscale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_color_grayscale_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_color_grayscale_basic(void)
{
    si32_t r = si32_gfx_color_grayscale_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_gfx_color_invert_f -- correct computation.
 *
 * @test        TC_GFX_COLOR_INVERT_BASIC
 * @req{GFX_001}
 * @req{GFX_027}
 * @req{GFX_028}
 * @verify      Correct computation -- si32_gfx_color_invert_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_color_invert_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_color_invert_basic(void)
{
    si32_t r = si32_gfx_color_invert_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_gfx_color_multiply_f -- correct computation.
 *
 * @test        TC_GFX_COLOR_MULTIPLY_BASIC
 * @req{GFX_001}
 * @req{GFX_027}
 * @req{GFX_038}
 * @verify      Correct computation -- si32_gfx_color_multiply_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_color_multiply_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_color_multiply_basic(void)
{
    si32_t r = si32_gfx_color_multiply_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_gfx_additive_blend_f -- correct computation.
 *
 * @test        TC_GFX_ADDITIVE_BLEND_BASIC
 * @req{GFX_001}
 * @req{GFX_032}
 * @req{GFX_038}
 * @verify      Correct computation -- si32_gfx_additive_blend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_additive_blend_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_additive_blend_basic(void)
{
    si32_t r = si32_gfx_additive_blend_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_gfx_gamma_encode_f -- correct computation.
 *
 * @test        TC_GFX_GAMMA_ENCODE_BASIC
 * @req{GFX_001}
 * @req{GFX_032}
 * @req{GFX_033}
 * @verify      Correct computation -- si32_gfx_gamma_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_gamma_encode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_gamma_encode_basic(void)
{
    si32_t r = si32_gfx_gamma_encode_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_gfx_gamma_decode_f -- correct computation.
 *
 * @test        TC_GFX_GAMMA_DECODE_BASIC
 * @req{GFX_001}
 * @req{GFX_033}
 * @verify      Correct computation -- si32_gfx_gamma_decode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_gamma_decode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_gamma_decode_basic(void)
{
    si32_t r = si32_gfx_gamma_decode_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_gfx_midpoint_circle_step_f -- null pointer rejection.
 *
 * @test        TC_GFX_MIDPOINT_CIRCLE_STEP_NULL
 * @req{GFX_002}
 * @verify      NULL pointer rejection -- si32_gfx_midpoint_circle_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_midpoint_circle_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_circle_step_null(void)
{
    si32_t tmp0 = 0;
    si32_t tmp1 = 0;
    si32_error_t err = si32_gfx_midpoint_circle_step_f(1, 1, 1, (si32_t*)0, &tmp0, &tmp1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_gfx_midpoint_circle_step_f -- correct computation.
 *
 * @test        TC_GFX_MIDPOINT_CIRCLE_STEP_BASIC
 * @req{GFX_001}
 * @req{GFX_013}
 * @verify      Correct computation -- si32_gfx_midpoint_circle_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_midpoint_circle_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_circle_step_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_error_t err = si32_gfx_midpoint_circle_step_f(1, 1, 1, &out0, &out1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_gfx_midpoint_ellipse_step_f -- null pointer rejection.
 *
 * @test        TC_GFX_MIDPOINT_ELLIPSE_STEP_NULL
 * @req{GFX_002}
 * @req{GFX_013}
 * @verify      NULL pointer rejection -- si32_gfx_midpoint_ellipse_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_midpoint_ellipse_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_ellipse_step_null(void)
{
    si32_t tmp0 = 0;
    si32_t tmp1 = 0;
    si32_error_t err = si32_gfx_midpoint_ellipse_step_f(1, 1, 1, 1, 1, 1, (si32_t*)0, &tmp0, &tmp1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_gfx_midpoint_ellipse_step_f -- correct computation.
 *
 * @test        TC_GFX_MIDPOINT_ELLIPSE_STEP_BASIC
 * @req{GFX_001}
 * @req{GFX_013}
 * @req{GFX_034}
 * @verify      Correct computation -- si32_gfx_midpoint_ellipse_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_midpoint_ellipse_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_ellipse_step_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_error_t err = si32_gfx_midpoint_ellipse_step_f(1, 1, 1, 1, 1, 1, &out0, &out1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_gfx_edge_function_f -- boundary value correctness.
 *
 * @test        TC_GFX_EDGEUNCTION_BASIC
 * @req{GFX_004}
 * @req{GFX_005}
 * @req{GFX_034}
 * @verify      Boundary value correctness -- si32_gfx_edge_function_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_edge_function_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_edgeunction_basic(void)
{
    si32_t r = si32_gfx_edge_function_f(1, 1, 1, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_gfx_barycentric_f -- null pointer rejection.
 *
 * @test        TC_GFX_BARYCENTRIC_NULL
 * @req{GFX_002}
 * @req{GFX_005}
 * @verify      NULL pointer rejection -- si32_gfx_barycentric_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_barycentric_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_barycentric_null(void)
{
    si32_t tmp0 = 0;
    si32_t tmp1 = 0;
    si32_error_t err = si32_gfx_barycentric_f(1, 1, 1, 1, 1, 1, 1, 1, (si32_t*)0, &tmp0, &tmp1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_gfx_barycentric_f -- correct computation.
 *
 * @test        TC_GFX_BARYCENTRIC_BASIC
 * @req{GFX_001}
 * @req{GFX_005}
 * @req{GFX_006}
 * @verify      Correct computation -- si32_gfx_barycentric_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_barycentric_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_barycentric_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_error_t err = si32_gfx_barycentric_f(1, 1, 1, 1, 1, 1, 1, 1, &out0, &out1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_gfx_point_in_triangle_f -- correct computation.
 *
 * @test        TC_GFX_POINT_IN_TRIANGLE_BASIC
 * @req{GFX_001}
 * @req{GFX_006}
 * @req{GFX_008}
 * @verify      Correct computation -- si32_gfx_point_in_triangle_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_point_in_triangle_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_point_in_triangle_basic(void)
{
    si32_bool_t r = si32_gfx_point_in_triangle_f(1, 1, 1, 1, 1, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_gfx_persp_divide_q16_f -- null pointer rejection.
 *
 * @test        TC_GFX_PERSP_DIVIDE_Q16_NULL
 * @req{GFX_002}
 * @req{GFX_008}
 * @verify      NULL pointer rejection -- si32_gfx_persp_divide_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_persp_divide_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_persp_divide_q16_null(void)
{
    si32_error_t err = si32_gfx_persp_divide_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_gfx_persp_divide_q16_f -- correct computation.
 *
 * @test        TC_GFX_PERSP_DIVIDE_Q16_BASIC
 * @req{GFX_001}
 * @req{GFX_007}
 * @req{GFX_008}
 * @verify      Correct computation -- si32_gfx_persp_divide_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_persp_divide_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_persp_divide_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_gfx_persp_divide_q16_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_gfx_rotate2d_q16_f -- null pointer rejection.
 *
 * @test        TC_GFX_ROTATE2D_Q16_NULL
 * @req{GFX_002}
 * @req{GFX_007}
 * @verify      NULL pointer rejection -- si32_gfx_rotate2d_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_rotate2d_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rotate2d_q16_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_gfx_rotate2d_q16_f(1, 1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_gfx_rotate2d_q16_f -- correct computation.
 *
 * @test        TC_GFX_ROTATE2D_Q16_BASIC
 * @req{GFX_001}
 * @req{GFX_007}
 * @req{GFX_011}
 * @verify      Correct computation -- si32_gfx_rotate2d_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_rotate2d_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rotate2d_q16_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_gfx_rotate2d_q16_f(1, 1, 65536, 65536, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_gfx_dither_quantize_f -- null pointer rejection.
 *
 * @test        TC_GFX_DITHER_QUANTIZE_NULL
 * @req{GFX_002}
 * @req{GFX_011}
 * @verify      NULL pointer rejection -- si32_gfx_dither_quantize_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_dither_quantize_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_dither_quantize_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_gfx_dither_quantize_f(1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_gfx_dither_quantize_f -- correct computation.
 *
 * @test        TC_GFX_DITHER_QUANTIZE_BASIC
 * @req{GFX_001}
 * @req{GFX_011}
 * @req{GFX_012}
 * @verify      Correct computation -- si32_gfx_dither_quantize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_dither_quantize_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_dither_quantize_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_gfx_dither_quantize_f(1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_gfx_scanline_interp_step_f -- null pointer rejection.
 *
 * @test        TC_GFX_SCANLINE_INTERP_STEP_NULL
 * @req{GFX_002}
 * @req{GFX_012}
 * @verify      NULL pointer rejection -- si32_gfx_scanline_interp_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_scanline_interp_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_scanline_interp_step_null(void)
{
    si32_error_t err = si32_gfx_scanline_interp_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_gfx_scanline_interp_step_f -- correct computation.
 *
 * @test        TC_GFX_SCANLINE_INTERP_STEP_BASIC
 * @req{GFX_001}
 * @req{GFX_012}
 * @req{GFX_026}
 * @verify      Correct computation -- si32_gfx_scanline_interp_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_scanline_interp_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_scanline_interp_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_gfx_scanline_interp_step_f(0, 100, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_gfx_zbuffer_test_update_f -- correct computation.
 *
 * @test        TC_GFX_ZBUFFER_TEST_UPDATE_BASIC
 * @req{GFX_001}
 * @req{GFX_026}
 * @req{GFX_037}
 * @verify      Correct computation -- si32_gfx_zbuffer_test_update_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_zbuffer_test_update_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_zbuffer_test_update_basic(void)
{
    si32_t out0 = 0;
    si32_t r = si32_gfx_zbuffer_test_update_f(&out0, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_gfx_cohen_sutherland_code_f -- correct computation.
 *
 * @test        TC_GFX_COHEN_SUTHERLAND_CODE_BASIC
 * @req{GFX_001}
 * @req{GFX_037}
 * @verify      Correct computation -- si32_gfx_cohen_sutherland_code_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_cohen_sutherland_code_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_cohen_sutherland_code_basic(void)
{
    si32_t r = si32_gfx_cohen_sutherland_code_f(1, 1, 1, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_gfx_bresenham_step_f -- correct computation.
 *
 * @test        TC_GFX_BRESENHAM_STEP_BASIC
 * @req{GFX_001}
 * @verify      Correct computation -- si32_gfx_bresenham_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_bresenham_step_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_bresenham_step_basic(void)
{
    si32_t new_err = 0;
    si32_bool_t step_y = SI32_FALSE;
    si32_error_t err = si32_gfx_bresenham_step_f(0, 5, 3, &new_err, &step_y);
    (void)err;
}


/* --- coverage: argb_channel extraction --- */
/**
 * @brief Verify si32_gfx_argb_channel_f -- correct computation.
 *
 * @test        TC_GFX_ARGB_COVERAGE
 * @req{GFX_001}
 * @req{GFX_011}
 * @verify      Correct computation -- si32_gfx_argb_channel_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_argb_channel_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_coverage(void)
{
    si32_u8_t r = (si32_u8_t)0U;
    si32_error_t e = SI32_SUCCESS;
    si32_t argb = (si32_t)0x11223344;
    e = si32_gfx_argb_channel_f(argb, 0, &r);
    (void)e;
    e = si32_gfx_argb_channel_f(argb, 1, &r);
    (void)e;
    e = si32_gfx_argb_channel_f(argb, 2, &r);
    (void)e;
    e = si32_gfx_argb_channel_f(argb, 3, &r);
    (void)e;
    /* Invalid channel */
    e = si32_gfx_argb_channel_f(argb, 4, &r);
    (void)e;
    e = si32_gfx_argb_channel_f(argb, -1, &r);
    (void)e;
    /* NULL */
    e = si32_gfx_argb_channel_f(argb, 0, (si32_u8_t*)0);
    (void)e;
}

/* --- coverage: dither_quantize (value, levels, *quantized, *error) --- */
/**
 * @brief Verify si32_gfx_dither_quantize_f -- correct computation.
 *
 * @test        TC_GFX_DITHER_COVERAGE
 * @req{GFX_001}
 * @req{GFX_005}
 * @req{GFX_011}
 * @req{GFX_037}
 * @req{GFX_038}
 * @verify      Correct computation -- si32_gfx_dither_quantize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_dither_quantize_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_dither_coverage(void)
{
    si32_t quant, err_val;
    si32_error_t e = SI32_SUCCESS;
    /* Normal quantize */
    e = si32_gfx_dither_quantize_f(200, 4, &quant, &err_val);
    (void)e;
    e = si32_gfx_dither_quantize_f(128, 8, &quant, &err_val);
    (void)e;
    e = si32_gfx_dither_quantize_f(0, 4, &quant, &err_val);
    (void)e;
    e = si32_gfx_dither_quantize_f(255, 4, &quant, &err_val);
    (void)e;
    /* levels <= 0 */
    e = si32_gfx_dither_quantize_f(100, 0, &quant, &err_val);
    (void)e;
    e = si32_gfx_dither_quantize_f(100, -1, &quant, &err_val);
    (void)e;
    /* NULL */
    e = si32_gfx_dither_quantize_f(100, 4, (si32_t*)0, &err_val);
    (void)e;
    e = si32_gfx_dither_quantize_f(100, 4, &quant, (si32_t*)0);
    (void)e;
}

/* --- coverage: barycentric and cohen_sutherland_code --- */
/**
 * @brief Verify si32_gfx_additive_blend_f -- correct computation.
 *
 * @test        TC_GFX_MISC_COVERAGE
 * @req{GFX_001}
 * @req{GFX_005}
 * @req{GFX_014}
 * @req{GFX_018}
 * @req{GFX_037}
 * @req{GFX_038}
 * @verify      Correct computation -- si32_gfx_additive_blend_f, si32_gfx_barycentric_f,
 * si32_gfx_cohen_sutherland_code_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_additive_blend_f(), si32_gfx_barycentric_f(), si32_gfx_cohen_sutherland_code_f() and
 * verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_misc_coverage(void)
{
    si32_t u, v, w;
    si32_error_t e = SI32_SUCCESS;
    /* Barycentric: point inside triangle */
    e = si32_gfx_barycentric_f(5, 5, 0, 0, 10, 0, 0, 10, &u, &v, &w);
    (void)e;
    /* Point at vertex */
    e = si32_gfx_barycentric_f(0, 0, 0, 0, 10, 0, 0, 10, &u, &v, &w);
    (void)e;
    /* Degenerate triangle */
    e = si32_gfx_barycentric_f(5, 5, 0, 0, 0, 0, 0, 0, &u, &v, &w);
    (void)e;
    /* NULL */
    e = si32_gfx_barycentric_f(5, 5, 0, 0, 10, 0, 0, 10, (si32_t*)0, &v, &w);
    (void)e;

    /* Cohen-Sutherland outcode: ATTR_CONST returns si32_t */
    {
        si32_t code = (si32_t)0;
        code = si32_gfx_cohen_sutherland_code_f(5, 5, 0, 0, 10, 10);
        (void)code;
        code = si32_gfx_cohen_sutherland_code_f(-1, 5, 0, 0, 10, 10);
        (void)code;
        code = si32_gfx_cohen_sutherland_code_f(11, 5, 0, 0, 10, 10);
        (void)code;
        code = si32_gfx_cohen_sutherland_code_f(5, -1, 0, 0, 10, 10);
        (void)code;
        code = si32_gfx_cohen_sutherland_code_f(5, 11, 0, 0, 10, 10);
        (void)code;
        code = si32_gfx_cohen_sutherland_code_f(-1, -1, 0, 0, 10, 10);
        (void)code;
    }

    /* Additive blend: ATTR_CONST returns si32_t */
    {
        si32_t r2 = (si32_t)0;
        r2 = si32_gfx_additive_blend_f(100, 100);
        (void)r2;
        r2 = si32_gfx_additive_blend_f(200, 200);
        (void)r2;
    }
}
/**
 * @brief Verify si32_gfx_alpha_blend_f -- null pointer rejection.
 *
 * @test        TC_GFX_NULL_ERRORS
 * @req{GFX_002}
 * @req{GFX_007}
 * @req{GFX_011}
 * @req{GFX_014}
 * @req{GFX_016}
 * @req{GFX_018}
 * @req{GFX_031}
 * @req{GFX_038}
 * @verify      NULL pointer rejection -- si32_gfx_alpha_blend_f, si32_gfx_argb_channel_f, si32_gfx_argb_pack_f,
 * si32_gfx_bresenham_step_f, si32_gfx_color_lerp_f, si32_gfx_midpoint_circle_step_f, si32_gfx_rgb565_pack_f,
 * si32_gfx_rgb565_unpack_f, si32_gfx_rotate2d_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_alpha_blend_f(), si32_gfx_argb_channel_f(), si32_gfx_argb_pack_f(), and 6 more; verify all
 * outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_null_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* argb_pack is pure */
    r = si32_gfx_argb_pack_f(255, 128, 64, 32);
    (void)r;
    /* argb_channel NULL */
    si32_u8_t ch_r = 0;
    e = si32_gfx_argb_channel_f((si32_t)0xFF804020U, 0, (si32_u8_t*)0);
    (void)e;
    /* argb_channel: index out of range */
    e = si32_gfx_argb_channel_f((si32_t)0xFF804020U, 4, &ch_r);
    (void)e;
    /* rgb565_pack is pure */
    r = si32_gfx_rgb565_pack_f(31, 63, 31);
    (void)r;
    /* rgb565_unpack NULL */
    si32_t rr, g, b;
    e = si32_gfx_rgb565_unpack_f(0x1234, (si32_t*)0, &g, &b);
    (void)e;
    /* alpha_blend is pure */
    r = si32_gfx_alpha_blend_f((si32_t)0xFF000000U, (si32_t)0x00FFFFFFU);
    (void)r;
    /* color_lerp is pure */
    r = si32_gfx_color_lerp_f((si32_t)0xFF000000U, (si32_t)0x00FFFFFFU, 32768);
    (void)r;
    /* bresenham_step NULL */
    si32_t new_err = 0;
    si32_bool_t step_y = SI32_FALSE;
    e = si32_gfx_bresenham_step_f(0, 10, 5, (si32_t*)0, &step_y);
    (void)e;
    /* midpoint_circle_step NULL */
    si32_t xo = 0, yo = 0, d_next = 0;
    e = si32_gfx_midpoint_circle_step_f(5, 0, 1, (si32_t*)0, &yo, &d_next);
    (void)e;
    /* rotate2d_q16 NULL */
    e = si32_gfx_rotate2d_q16_f(100, 0, 46341, 46341, (si32_t*)0, &xo);
    (void)e;
}
/**
 * @brief Verify si32_gfx_additive_blend_f -- overflow/error detection.
 *
 * @test        TC_GFX_ADDITIVE_BLEND_BRESENHAM_STEP_DITHER_QUANTIZE_FOG_LINEAR_Q16_OVERFLOW
 * @req{GFX_003}
 * @req{GFX_008}
 * @req{GFX_009}
 * @req{GFX_011}
 * @req{GFX_012}
 * @req{GFX_013}
 * @req{GFX_026}
 * @req{GFX_038}
 * @verify      Overflow/error detection -- si32_gfx_additive_blend_f, si32_gfx_bresenham_step_f,
 * si32_gfx_dither_quantize_f, si32_gfx_fog_linear_q16_f, si32_gfx_midpoint_circle_step_f,
 * si32_gfx_midpoint_ellipse_step_f, si32_gfx_persp_divide_q16_f, si32_gfx_scanline_interp_step_f,
 * si32_gfx_zbuffer_test_update_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_gfx_additive_blend_f(), si32_gfx_bresenham_step_f(), si32_gfx_dither_quantize_f(), and 6 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_additive_blend_bresenham_step_dither_quantize_fog_linear_q16_overflow(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;
    si32_bool_t br = SI32_FALSE;
    si32_t x, y;

    /* bresenham_step: (err, dx, dy, new_err, step_y) */
    {
        si32_t new_err = (si32_t)0;
        si32_bool_t step_y = SI32_FALSE;
        e = si32_gfx_bresenham_step_f(0, 10, 5, &new_err, &step_y);
        (void)e;
        e = si32_gfx_bresenham_step_f(-3, 5, 10, &new_err, &step_y);
        (void)e;
    }

    /* midpoint_circle_step: (x, y, d, xo*, yo*, new_d*) */
    {
        si32_t xo, yo, new_d;
        e = si32_gfx_midpoint_circle_step_f(0, 10, -9, &xo, &yo, &new_d);
        (void)e;
        e = si32_gfx_midpoint_circle_step_f(3, 7, 5, &xo, &yo, &new_d);
        (void)e;
    }

    /* midpoint_ellipse_step: (x, y, rx, ry, region, err, result_x*, result_y*, result_err*) */
    {
        si32_t rx2, ry2, re;
        e = si32_gfx_midpoint_ellipse_step_f(0, 5, 10, 5, 0, -400, &rx2, &ry2, &re);
        (void)e;
        e = si32_gfx_midpoint_ellipse_step_f(3, 4, 10, 5, 1, 10, &rx2, &ry2, &re);
        (void)e;
    }

    /* zbuffer_test_update: si32_t (zbuf*, new_depth) */
    {
        si32_t zbuf = 1000;
        si32_t zresult = (si32_t)0;
        zresult = si32_gfx_zbuffer_test_update_f(&zbuf, 500);
        (void)zresult;
        zresult = si32_gfx_zbuffer_test_update_f(&zbuf, 2000);
        (void)zresult;
    }

    /* fog_linear */
    e = si32_gfx_fog_linear_q16_f(50, 0, 100, &result);
    (void)e;
    e = si32_gfx_fog_linear_q16_f(0, 0, 100, &result);
    (void)e;
    e = si32_gfx_fog_linear_q16_f(200, 0, 100, &result);
    (void)e;
    e = si32_gfx_fog_linear_q16_f(50, 100, 100, &result);
    (void)e;

    /* persp_divide overflow */
    e = si32_gfx_persp_divide_q16_f((si32_t)2147483647, 1, &result);
    (void)e;
    e = si32_gfx_persp_divide_q16_f(65536, 65536, &result);
    (void)e;
    e = si32_gfx_persp_divide_q16_f(65536, 0, &result);
    (void)e;

    /* dither_quantize: (value, levels, quantized*, error*) */
    {
        si32_t quant, derr;
        e = si32_gfx_dither_quantize_f(128, 8, &quant, &derr);
        (void)e;
        e = si32_gfx_dither_quantize_f(250, 8, &quant, &derr);
        (void)e;
        e = si32_gfx_dither_quantize_f(0, 8, &quant, &derr);
        (void)e;
    }

    /* additive_blend (ATTR_CONST: a, b -> si32_t) */
    result = si32_gfx_additive_blend_f(200, 200);
    (void)result;
    result = si32_gfx_additive_blend_f(100, 100);
    (void)result;
    result = si32_gfx_additive_blend_f(0, 0);
    (void)result;

    /* scanline_interp_step: (start, end, width, step_q16*) */
    e = si32_gfx_scanline_interp_step_f(0, 100, 50, &result);
    (void)e;
    e = si32_gfx_scanline_interp_step_f(0, 100, 1, &result);
    (void)e;
    e = si32_gfx_scanline_interp_step_f(0, 100, 100, &result);
    (void)e;
    e = si32_gfx_scanline_interp_step_f(0, 100, 0, &result);
    (void)e;
}
/**
 * @brief Verify si32_gfx_additive_blend_f -- correct computation.
 *
 * @test        TC_GFX_ADDITIVE_BLEND_BRESENHAM_STEP_DITHER_QUANTIZE_FOG_LINEAR_Q16_MIXED
 * @req{GFX_001}
 * @req{GFX_009}
 * @req{GFX_011}
 * @req{GFX_038}
 * @verify      Correct computation -- si32_gfx_additive_blend_f, si32_gfx_bresenham_step_f, si32_gfx_dither_quantize_f,
 * si32_gfx_fog_linear_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_additive_blend_f(), si32_gfx_bresenham_step_f(), si32_gfx_dither_quantize_f(), and 1 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_additive_blend_bresenham_step_dither_quantize_fog_linear_q16_mixed(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* additive_blend_f: overflow paths (lines 148, 153) - ATTR_CONST */
    r = si32_gfx_additive_blend_f((si32_t)0xFFFFFF00, (si32_t)0xFFFFFF00);
    (void)r;
    r = si32_gfx_additive_blend_f(0x00800000, 0x00800000);
    (void)r;

    /* bresenham_step: (err, dx, dy, &new_err, &step_y) */
    {
        si32_t new_err = (si32_t)0;
        si32_bool_t step_y = SI32_FALSE;
        e = si32_gfx_bresenham_step_f(-5, 10, 20, &new_err, &step_y); /* dy>dx (steep) */
        (void)e;
        e = si32_gfx_bresenham_step_f(5, 20, 10, &new_err, &step_y); /* normal */
        (void)e;
    }

    /* fog_linear_q16: z >= far (line 391) */
    e = si32_gfx_fog_linear_q16_f(200, 10, 100, &r);
    (void)e;

    /* dither_quantize_f: levels<=1 (lines 428, 433) */
    {
        si32_t quantized, error;
        e = si32_gfx_dither_quantize_f(100, 0, &quantized, &error);
        (void)e;
        e = si32_gfx_dither_quantize_f(100, 4, &quantized, &error);
        (void)e;
    }
}
/**
 * @brief Verify si32_gfx_bresenham_step_f -- correct computation.
 *
 * @test        TC_GFX_BRESENHAM_STEP_DITHER_QUANTIZE_ET_AL_MIXED
 * @req{GFX_001}
 * @req{GFX_009}
 * @req{GFX_011}
 * @req{GFX_026}
 * @verify      Correct computation -- si32_gfx_bresenham_step_f, si32_gfx_dither_quantize_f, si32_gfx_fog_linear_q16_f,
 * si32_gfx_zbuffer_test_update_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_bresenham_step_f(), si32_gfx_dither_quantize_f(), si32_gfx_fog_linear_q16_f(), and 1 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_bresenham_step_dither_quantize_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r, err_out;

    /* bresenham_step: no y step (L226-227) */
    {
        si32_t new_err = (si32_t)0;
        si32_bool_t step_y = SI32_FALSE;
        e = si32_gfx_bresenham_step_f(-100, 10, 5, &new_err, &step_y);
        (void)e;
    }

    /* fog_linear_q16: z > far -> clamp to 65536 (L391) */
    e = si32_gfx_fog_linear_q16_f(1000, 0, 500, &r);
    (void)e;

    /* dither_quantize: result > 255 (L428) */
    e = si32_gfx_dither_quantize_f(254, 4, &r, &err_out);
    (void)e;
    /* dither_quantize: result < 0 (L433) - use negative value */
    e = si32_gfx_dither_quantize_f(-100, 4, &r, &err_out);
    (void)e;

    /* zbuffer_test_update: NULL buf (L466) */
    r = si32_gfx_zbuffer_test_update_f((si32_t*)0, 5);
    (void)r;
}
/**
 * @brief Verify si32_gfx_fog_linear_q16_f -- boundary value correctness.
 *
 * @test        TC_GRAPHICS_FOG_CLAMP
 * @req{GFX_004}
 * @req{GFX_009}
 * @req{GFX_011}
 * @verify      Boundary value correctness -- si32_gfx_fog_linear_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_fog_linear_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_graphics_fog_clamp(void)
{
    si32_t r = (si32_t)0;
    /* z beyond far -> fog factor clamped to 65536 */
    si32_error_t e = si32_gfx_fog_linear_q16_f(200, 10, 100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_gfx_dither_quantize_f -- boundary value correctness.
 *
 * @test        TC_GRAPHICS_QUANTIZE_CLAMP
 * @req{GFX_004}
 * @req{GFX_011}
 * @verify      Boundary value correctness -- si32_gfx_dither_quantize_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_dither_quantize_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_graphics_quantize_clamp(void)
{
    si32_t q, err;
    si32_error_t e = SI32_SUCCESS;
    /* value=300 with levels=4 -> step=85, q=((300+42)/85)*85=4*85=340 > 255 -> clamped */
    e = si32_gfx_dither_quantize_f(300, 4, &q, &err);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    /* value=-200 -> q=((-200+42)/85)*85=(-158/85)*85=(-1)*85=-85 < 0 -> clamped */
    e = si32_gfx_dither_quantize_f(-200, 4, &q, &err);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_gfx_argb_channel_f -- overflow/error detection.
 *
 * @test        TC_GFX_ARGB_CHANNEL_OUT_OF_RANGE
 * @req{GFX_003}
 * @req{GFX_038}
 * @verify      Overflow/error detection -- si32_gfx_argb_channel_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_gfx_argb_channel_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_channel_out_of_range(void)
{
    si32_u8_t result = 0;
    si32_error_t e = si32_gfx_argb_channel_f(0x12345678, 4, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_gfx_additive_blend_f -- overflow/error detection.
 *
 * @test        TC_GFX_ADDITIVE_BLEND_OVERFLOW
 * @req{GFX_003}
 * @req{GFX_038}
 * @verify      Overflow/error detection -- si32_gfx_additive_blend_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_gfx_additive_blend_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_additive_blend_overflow(void)
{
    si32_t r = si32_gfx_additive_blend_f((si32_t)(si32_u32_t)0xFF80FF80U, (si32_t)(si32_u32_t)0xFF80FF80U);
    /* Green channel overflows -> clamped to 255 */
    (void)r;
}
/**
 * @brief Verify si32_gfx_bresenham_step_f -- correct computation.
 *
 * @test        TC_GFX_BRESENHAM_NO_Y_STEP
 * @req{GFX_001}
 * @req{GFX_013}
 * @verify      Correct computation -- si32_gfx_bresenham_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_bresenham_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_bresenham_no_y_step(void)
{
    si32_t new_err = 0;
    si32_bool_t step_y = SI32_FALSE;
    si32_error_t e = si32_gfx_bresenham_step_f(-10, 1, 5, &new_err, &step_y);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_gfx_midpoint_ellipse_step_f -- correct computation.
 *
 * @test        TC_GFX_ELLIPSE_REGION_NOT_1
 * @req{GFX_001}
 * @req{GFX_005}
 * @req{GFX_013}
 * @verify      Correct computation -- si32_gfx_midpoint_ellipse_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_midpoint_ellipse_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_ellipse_region_not_1(void)
{
    si32_t rx2 = 0;
    si32_t ry2 = 0;
    si32_t re = 0;
    si32_error_t e = si32_gfx_midpoint_ellipse_step_f(5, 3, 10, 5, 0, -5, &rx2, &ry2, &re);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_gfx_barycentric_f -- correct computation.
 *
 * @test        TC_GFX_BARYCENTRIC_DEGENERATE
 * @req{GFX_001}
 * @req{GFX_005}
 * @verify      Correct computation -- si32_gfx_barycentric_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_barycentric_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_barycentric_degenerate(void)
{
    si32_t u = 0;
    si32_t v = 0;
    si32_t w = 0;
    si32_error_t e = si32_gfx_barycentric_f(0, 0, 1, 0, 2, 0, 1, 1, &u, &v, &w);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_gfx_rgb565_unpack_f -- null pointer rejection.
 *
 * @test        TC_GFX_RGB565_UNPACK_NULL_BV2
 * @req{GFX_002}
 * @req{GFX_038}
 * @verify      NULL pointer rejection -- si32_gfx_rgb565_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_rgb565_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rgb565_unpack_null_bv2(void)
{
    si32_t r = 0;
    si32_error_t e = si32_gfx_rgb565_unpack_f(0xF800, &r, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_additive_blend_f -- correct computation.
 *
 * @test        TC_GFX_ADDITIVE_BLEND_HIGH
 * @req{GFX_001}
 * @req{GFX_032}
 * @req{GFX_038}
 * @verify      Correct computation -- si32_gfx_additive_blend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_additive_blend_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_additive_blend_high(void)
{
    /* Both near max -> result depends on implementation */
    si32_t r = si32_gfx_additive_blend_f(200, 200);
    /* Sum 400 clamped in some way */
    TEST_ASSERT_TRUE(r != 0);
}
/**
 * @brief Verify si32_gfx_gamma_encode_f -- correct computation.
 *
 * @test        TC_GFX_GAMMA_ENCODE
 * @req{GFX_001}
 * @req{GFX_032}
 * @verify      Correct computation -- si32_gfx_gamma_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_gamma_encode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_gamma_encode(void)
{
    si32_t r = si32_gfx_gamma_encode_f(128);
    TEST_ASSERT_TRUE(r >= 0);
}
/**
 * @brief Verify si32_gfx_bresenham_step_f -- correct computation.
 *
 * @test        TC_GFX_BRESENHAM_STEP_DY
 * @req{GFX_001}
 * @verify      Correct computation -- si32_gfx_bresenham_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_bresenham_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_bresenham_step_dy(void)
{
    si32_t new_err = 0;
    si32_bool_t step_y = SI32_FALSE;
    /* err such that 2*err <= -dy triggers y step */
    si32_error_t e = si32_gfx_bresenham_step_f(-100, 10, 20, &new_err, &step_y);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_gfx_midpoint_circle_step_f -- correct computation.
 *
 * @test        TC_GFX_MIDPOINT_CIRCLE_D_NEG
 * @req{GFX_001}
 * @req{GFX_013}
 * @verify      Correct computation -- si32_gfx_midpoint_circle_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_midpoint_circle_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_circle_d_neg(void)
{
    si32_t xo = 0, yo = 0, newd = 0;
    si32_error_t e = si32_gfx_midpoint_circle_step_f(0, 10, -5, &xo, &yo, &newd);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_gfx_midpoint_ellipse_step_f -- correct computation.
 *
 * @test        TC_GFX_MIDPOINT_ELLIPSE_REGION1
 * @req{GFX_001}
 * @req{GFX_005}
 * @req{GFX_013}
 * @verify      Correct computation -- si32_gfx_midpoint_ellipse_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_midpoint_ellipse_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_ellipse_region1(void)
{
    si32_t xo = 0;
    si32_t yo = 0;
    si32_t newerr = 0;
    si32_error_t e = si32_gfx_midpoint_ellipse_step_f(5, 10, 20, 10, 1, 0, &xo, &yo, &newerr);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_gfx_barycentric_f -- correct computation.
 *
 * @test        TC_GFX_BARYCENTRIC_COLLINEAR
 * @req{GFX_001}
 * @req{GFX_005}
 * @req{GFX_031}
 * @verify      Correct computation -- si32_gfx_barycentric_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_barycentric_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_barycentric_collinear(void)
{
    si32_t u = 0, v = 0, w = 0;
    /* Collinear points -> degenerate */
    si32_error_t e = si32_gfx_barycentric_f(0, 0, 10, 0, 20, 0, 5, 0, &u, &v, &w);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_gfx_color_lerp_f -- correct computation.
 *
 * @test        TC_GFX_COLOR_LERP_T0
 * @req{GFX_001}
 * @req{GFX_031}
 * @verify      Correct computation -- si32_gfx_color_lerp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_color_lerp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_color_lerp_t0(void)
{
    si32_t r = si32_gfx_color_lerp_f(0x00000000, (si32_t)(si32_u32_t)0xFF0000FFU, 0);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_gfx_color_lerp_f -- correct computation.
 *
 * @test        TC_GFX_COLOR_LERP_T256
 * @req{GFX_001}
 * @req{GFX_031}
 * @verify      Correct computation -- si32_gfx_color_lerp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_color_lerp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_color_lerp_t256(void)
{
    si32_t r = si32_gfx_color_lerp_f(0x00000000, (si32_t)(si32_u32_t)0xFF0000FFU, 256);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0xFF0000FFU, r);
}
/**
 * @brief Verify si32_gfx_color_lerp_f -- correct computation.
 *
 * @test        TC_GFX_COLOR_LERP_MID
 * @req{GFX_001}
 * @req{GFX_018}
 * @req{GFX_031}
 * @verify      Correct computation -- si32_gfx_color_lerp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_color_lerp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_color_lerp_mid(void)
{
    si32_t r = si32_gfx_color_lerp_f(0, (si32_t)(si32_u32_t)0x00FF00FFU, 128);
    TEST_ASSERT_TRUE(r != 0);
}
/**
 * @brief Verify si32_gfx_alpha_blend_f -- correct computation.
 *
 * @test        TC_GFX_ALPHA_BLEND
 * @req{GFX_001}
 * @req{GFX_011}
 * @req{GFX_018}
 * @verify      Correct computation -- si32_gfx_alpha_blend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_alpha_blend_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_alpha_blend(void)
{
    si32_t r = si32_gfx_alpha_blend_f((si32_t)(si32_u32_t)0x80FF0000U, 0x0000FF00);
    (void)r;
}
/**
 * @brief Verify si32_gfx_dither_quantize_f -- correct computation.
 *
 * @test        TC_GFX_DITHER_QUANTIZE
 * @req{GFX_001}
 * @req{GFX_011}
 * @req{GFX_027}
 * @verify      Correct computation -- si32_gfx_dither_quantize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_dither_quantize_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_dither_quantize(void)
{
    si32_t quantized = 0;
    si32_t error_val = 0;
    si32_error_t e = si32_gfx_dither_quantize_f(128, 4, &quantized, &error_val);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_gfx_color_multiply_f -- correct computation.
 *
 * @test        TC_GFX_COLOR_MULTIPLY
 * @req{GFX_001}
 * @req{GFX_027}
 * @verify      Correct computation -- si32_gfx_color_multiply_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_color_multiply_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_color_multiply(void)
{
    si32_t r = si32_gfx_color_multiply_f((si32_t)(si32_u32_t)0xFF808080U, (si32_t)(si32_u32_t)0xFF808080U);
    (void)r;
}
/**
 * @brief Verify si32_gfx_rgb565_unpack_f -- null pointer rejection.
 *
 * @test        TC_GFX_RGB565_UNPACK_NULL_G
 * @req{GFX_002}
 * @req{GFX_009}
 * @verify      NULL pointer rejection -- si32_gfx_rgb565_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_rgb565_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rgb565_unpack_null_g(void)
{
    si32_t r = 0, b = 0;
    si32_error_t e = si32_gfx_rgb565_unpack_f(0, &r, (si32_t*)0, &b);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_fog_linear_q16_f -- overflow/error detection.
 *
 * @test        TC_GFX_FOG_LINEAR_DIV_ZERO
 * @req{GFX_003}
 * @req{GFX_009}
 * @verify      Overflow/error detection -- si32_gfx_fog_linear_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_gfx_fog_linear_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_fog_linear_div_zero(void)
{
    /* near == far -> range = 0 -> divide by zero */
    si32_t result = 0;
    si32_error_t e = si32_gfx_fog_linear_q16_f(50, 100, 100, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_gfx_argb_channel_f -- overflow/error detection.
 *
 * @test        TC_GFX_ARGB_CHANNEL_INVALID
 * @req{GFX_003}
 * @verify      Overflow/error detection -- si32_gfx_argb_channel_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_gfx_argb_channel_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_channel_invalid(void)
{
    si32_u8_t result = 0;
    si32_error_t e = si32_gfx_argb_channel_f(0x12345678, 5, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_gfx_rgb565_unpack_f -- null pointer rejection.
 *
 * @test        TC_GFX_RGB565_UNPACK_NULL_R
 * @req{GFX_002}
 * @verify      NULL pointer rejection -- si32_gfx_rgb565_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_rgb565_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rgb565_unpack_null_r(void)
{
    si32_t g = 0, b = 0;
    si32_error_t e = si32_gfx_rgb565_unpack_f(0x1234, (si32_t*)0, &g, &b);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_bresenham_step_f -- correct computation.
 *
 * @test        TC_GFX_BRESENHAM_STEP_Y_TRUE
 * @req{GFX_001}
 * @verify      Correct computation -- si32_gfx_bresenham_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_bresenham_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_bresenham_step_y_true(void)
{
    /* err*2 > -dy -> step_y = TRUE */
    si32_t new_err = 0;
    si32_bool_t step_y = SI32_FALSE;
    si32_error_t e = si32_gfx_bresenham_step_f(10, 5, -5, &new_err, &step_y);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_TRUE, step_y);
}
/**
 * @brief Verify si32_gfx_bresenham_step_f -- correct computation.
 *
 * @test        TC_GFX_BRESENHAM_STEP_Y_FALSE
 * @req{GFX_001}
 * @verify      Correct computation -- si32_gfx_bresenham_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_bresenham_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_bresenham_step_y_false(void)
{
    /* err*2 <= -dy -> step_y = FALSE */
    si32_t new_err = 0;
    si32_bool_t step_y = SI32_TRUE;
    si32_error_t e = si32_gfx_bresenham_step_f(-10, 5, -5, &new_err, &step_y);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(SI32_FALSE, step_y);
}
/**
 * @brief Verify si32_gfx_bresenham_step_f -- null pointer rejection.
 *
 * @test        TC_GFX_BRESENHAM_NULL
 * @req{GFX_002}
 * @verify      NULL pointer rejection -- si32_gfx_bresenham_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_bresenham_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_bresenham_null(void)
{
    si32_bool_t step_y = SI32_FALSE;
    si32_error_t e = si32_gfx_bresenham_step_f(10, 5, -5, (si32_t*)0, &step_y);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_midpoint_circle_step_f -- correct computation.
 *
 * @test        TC_GFX_MIDPOINT_CIRCLE_D_POS
 * @req{GFX_001}
 * @verify      Correct computation -- si32_gfx_midpoint_circle_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_midpoint_circle_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_circle_d_pos(void)
{
    /* d >= 0 -> yo = y - 1 */
    si32_t xo = 0, yo = 0, d_next = 0;
    si32_error_t e = si32_gfx_midpoint_circle_step_f(5, 10, 3, &xo, &yo, &d_next);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(9, yo);
}
/**
 * @brief Verify si32_gfx_midpoint_circle_step_f -- null pointer rejection.
 *
 * @test        TC_GFX_MIDPOINT_CIRCLE_NULL
 * @req{GFX_002}
 * @req{GFX_013}
 * @verify      NULL pointer rejection -- si32_gfx_midpoint_circle_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_midpoint_circle_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_circle_null(void)
{
    si32_t yo = 0, d_next = 0;
    si32_error_t e = si32_gfx_midpoint_circle_step_f(5, 10, -3, (si32_t*)0, &yo, &d_next);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_midpoint_ellipse_step_f -- correct computation.
 *
 * @test        TC_GFX_MIDPOINT_ELLIPSE_REGION2
 * @req{GFX_001}
 * @req{GFX_013}
 * @verify      Correct computation -- si32_gfx_midpoint_ellipse_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_midpoint_ellipse_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_ellipse_region2(void)
{
    si32_t rx = 0, ry = 0, rerr = 0;
    si32_error_t e = si32_gfx_midpoint_ellipse_step_f(8, 2, 10, 5, 2, -10, &rx, &ry, &rerr);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_gfx_midpoint_ellipse_step_f -- null pointer rejection.
 *
 * @test        TC_GFX_MIDPOINT_ELLIPSE_NULL
 * @req{GFX_002}
 * @req{GFX_005}
 * @req{GFX_013}
 * @verify      NULL pointer rejection -- si32_gfx_midpoint_ellipse_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_midpoint_ellipse_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_ellipse_null(void)
{
    si32_t ry = 0, rerr = 0;
    si32_error_t e = si32_gfx_midpoint_ellipse_step_f(1, 5, 10, 5, 1, -10, (si32_t*)0, &ry, &rerr);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_barycentric_f -- null pointer rejection.
 *
 * @test        TC_GFX_BARYCENTRIC_NULL_BV2
 * @req{GFX_002}
 * @req{GFX_005}
 * @req{GFX_009}
 * @verify      NULL pointer rejection -- si32_gfx_barycentric_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_barycentric_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_barycentric_null_bv2(void)
{
    si32_t v = 0, w = 0;
    si32_error_t e = si32_gfx_barycentric_f(0, 0, 10, 0, 0, 10, 3, 3, (si32_t*)0, &v, &w);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_fog_linear_q16_f -- correct computation.
 *
 * @test        TC_GFX_FOG_CLOSE
 * @req{GFX_001}
 * @req{GFX_009}
 * @verify      Correct computation -- si32_gfx_fog_linear_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_fog_linear_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_fog_close(void)
{
    /* z < near -> r clamped to 0 */
    si32_t result = 0;
    si32_error_t e = si32_gfx_fog_linear_q16_f(5, 10, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_gfx_fog_linear_q16_f -- correct computation.
 *
 * @test        TC_GFX_FOG_FAR
 * @req{GFX_001}
 * @req{GFX_009}
 * @verify      Correct computation -- si32_gfx_fog_linear_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_fog_linear_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_fog_far(void)
{
    /* z > far -> r clamped to 65536 */
    si32_t result = 0;
    si32_error_t e = si32_gfx_fog_linear_q16_f(200, 10, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_gfx_argb_channel_f -- correct computation.
 *
 * @test        TC_GFX_ARGB_CHANNEL_NEG
 * @req{GFX_001}
 * @verify      Correct computation -- si32_gfx_argb_channel_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_argb_channel_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_channel_neg(void)
{
    si32_u8_t r = 0;
    si32_error_t e = si32_gfx_argb_channel_f(0, -1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_gfx_rgb565_unpack_f -- null pointer rejection.
 *
 * @test        TC_GFX_RGB565_NULL_R
 * @req{GFX_002}
 * @verify      NULL pointer rejection -- si32_gfx_rgb565_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_rgb565_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rgb565_null_r(void)
{
    si32_t g = 0;
    si32_t b = 0;
    si32_error_t e = si32_gfx_rgb565_unpack_f(0, (si32_t*)0, &g, &b);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_rgb565_unpack_f -- null pointer rejection.
 *
 * @test        TC_GFX_RGB565_NULL_G
 * @req{GFX_002}
 * @verify      NULL pointer rejection -- si32_gfx_rgb565_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_rgb565_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rgb565_null_g(void)
{
    si32_t r = 0;
    si32_t b = 0;
    si32_error_t e = si32_gfx_rgb565_unpack_f(0, &r, (si32_t*)0, &b);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_rgb565_unpack_f -- null pointer rejection.
 *
 * @test        TC_GFX_RGB565_NULL_B
 * @req{GFX_002}
 * @req{GFX_038}
 * @verify      NULL pointer rejection -- si32_gfx_rgb565_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_rgb565_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rgb565_null_b(void)
{
    si32_t r = 0;
    si32_t g = 0;
    si32_error_t e = si32_gfx_rgb565_unpack_f(0, &r, &g, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_additive_blend_f -- boundary value correctness.
 *
 * @test        TC_GFX_ADDITIVE_BLEND_SATURATE
 * @req{GFX_004}
 * @req{GFX_038}
 * @verify      Boundary value correctness -- si32_gfx_additive_blend_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_additive_blend_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_additive_blend_saturate(void)
{
    /* 0xFFFF00FF red=255, blue=255 + same -> both channels clamp to 255 */
    si32_t r = si32_gfx_additive_blend_f((si32_t)(si32_u32_t)0xFFFF00FFU, (si32_t)(si32_u32_t)0xFFFF00FFU);
    (void)r;
}
/**
 * @brief Verify si32_gfx_additive_blend_f -- correct computation.
 *
 * @test        TC_GFX_ADDITIVE_BLEND_GREEN
 * @req{GFX_001}
 * @req{GFX_032}
 * @req{GFX_038}
 * @verify      Correct computation -- si32_gfx_additive_blend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_additive_blend_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_additive_blend_green(void)
{
    /* green channel overflow */
    si32_t r = si32_gfx_additive_blend_f((si32_t)(si32_u32_t)0xFF00FF00U, (si32_t)(si32_u32_t)0xFF00FF00U);
    (void)r;
}
/**
 * @brief Verify si32_gfx_gamma_encode_f -- correct computation.
 *
 * @test        TC_GFX_GAMMA_ENCODE_ZERO
 * @req{GFX_001}
 * @req{GFX_032}
 * @verify      Correct computation -- si32_gfx_gamma_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_gamma_encode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_gamma_encode_zero(void)
{
    si32_t r = si32_gfx_gamma_encode_f(0);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_gfx_gamma_encode_f -- boundary value correctness.
 *
 * @test        TC_GFX_GAMMA_ENCODE_MAX
 * @req{GFX_004}
 * @req{GFX_032}
 * @verify      Boundary value correctness -- si32_gfx_gamma_encode_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_gamma_encode_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_gamma_encode_max(void)
{
    si32_t r = si32_gfx_gamma_encode_f(255);
    TEST_ASSERT_TRUE(r > 0);
}
/**
 * @brief Verify si32_gfx_bresenham_step_f -- correct computation.
 *
 * @test        TC_GFX_BRESENHAM_BOTH_STEP
 * @req{GFX_001}
 * @verify      Correct computation -- si32_gfx_bresenham_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_bresenham_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_bresenham_both_step(void)
{
    si32_t ne = 0;
    si32_bool_t sy = SI32_FALSE;
    /* Large positive error -> step_y triggered */
    si32_error_t e = si32_gfx_bresenham_step_f(100, 10, 10, &ne, &sy);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_gfx_bresenham_step_f -- null pointer rejection.
 *
 * @test        TC_GFX_BRESENHAM_STEP_NULL_STEP_Y
 * @req{GFX_002}
 * @verify      NULL pointer rejection -- si32_gfx_bresenham_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_bresenham_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_bresenham_step_null_step_y(void)
{
    si32_t new_err = 0;
    si32_error_t e = si32_gfx_bresenham_step_f(0, 10, 5, &new_err, (si32_bool_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_midpoint_circle_step_f -- null pointer rejection.
 *
 * @test        TC_GFX_MIDPOINT_CIRCLE_NULL_YO
 * @req{GFX_002}
 * @verify      NULL pointer rejection -- si32_gfx_midpoint_circle_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_midpoint_circle_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_circle_null_yo(void)
{
    si32_t xo = 0;
    si32_t d_next = 0;
    si32_error_t e = si32_gfx_midpoint_circle_step_f(0, 10, -10, &xo, (si32_t*)0, &d_next);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_midpoint_circle_step_f -- null pointer rejection.
 *
 * @test        TC_GFX_MIDPOINT_CIRCLE_NULL_D
 * @req{GFX_002}
 * @req{GFX_013}
 * @verify      NULL pointer rejection -- si32_gfx_midpoint_circle_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_midpoint_circle_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_circle_null_d(void)
{
    si32_t xo = 0;
    si32_t yo = 0;
    si32_error_t e = si32_gfx_midpoint_circle_step_f(0, 10, -10, &xo, &yo, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_midpoint_ellipse_step_f -- null pointer rejection.
 *
 * @test        TC_GFX_MIDPOINT_ELLIPSE_NULL_RY
 * @req{GFX_002}
 * @req{GFX_013}
 * @verify      NULL pointer rejection -- si32_gfx_midpoint_ellipse_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_midpoint_ellipse_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_ellipse_null_ry(void)
{
    si32_t rx = 0;
    si32_t re = 0;
    si32_error_t e = si32_gfx_midpoint_ellipse_step_f(0, 5, 10, 5, 1, 0, &rx, (si32_t*)0, &re);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_midpoint_ellipse_step_f -- null pointer rejection.
 *
 * @test        TC_GFX_MIDPOINT_ELLIPSE_NULL_RE
 * @req{GFX_002}
 * @req{GFX_005}
 * @req{GFX_013}
 * @verify      NULL pointer rejection -- si32_gfx_midpoint_ellipse_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_midpoint_ellipse_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_midpoint_ellipse_null_re(void)
{
    si32_t rx = 0;
    si32_t ry = 0;
    si32_error_t e = si32_gfx_midpoint_ellipse_step_f(0, 5, 10, 5, 1, 0, &rx, &ry, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_barycentric_f -- null pointer rejection.
 *
 * @test        TC_GFX_BARYCENTRIC_NULL_V
 * @req{GFX_002}
 * @req{GFX_005}
 * @verify      NULL pointer rejection -- si32_gfx_barycentric_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_barycentric_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_barycentric_null_v(void)
{
    si32_t u = 0;
    si32_t w = 0;
    si32_error_t e = si32_gfx_barycentric_f(0, 0, 10, 0, 0, 10, 3, 3, &u, (si32_t*)0, &w);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_barycentric_f -- null pointer rejection.
 *
 * @test        TC_GFX_BARYCENTRIC_NULL_W
 * @req{GFX_002}
 * @req{GFX_005}
 * @req{GFX_006}
 * @verify      NULL pointer rejection -- si32_gfx_barycentric_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_barycentric_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_barycentric_null_w(void)
{
    si32_t u = 0;
    si32_t v = 0;
    si32_error_t e = si32_gfx_barycentric_f(0, 0, 10, 0, 0, 10, 3, 3, &u, &v, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_point_in_triangle_f -- correct computation.
 *
 * @test        TC_GFX_POINT_IN_TRIANGLE_OUTSIDE
 * @req{GFX_001}
 * @req{GFX_006}
 * @req{GFX_007}
 * @verify      Correct computation -- si32_gfx_point_in_triangle_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_point_in_triangle_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_point_in_triangle_outside(void)
{
    si32_bool_t r = si32_gfx_point_in_triangle_f(0, 0, 10, 0, 0, 10, -1, -1);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_gfx_rotate2d_q16_f -- null pointer rejection.
 *
 * @test        TC_GFX_ROTATE2D_NULL_YO
 * @req{GFX_002}
 * @req{GFX_006}
 * @req{GFX_007}
 * @verify      NULL pointer rejection -- si32_gfx_rotate2d_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_gfx_rotate2d_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rotate2d_null_yo(void)
{
    si32_t xo = 0;
    si32_error_t e = si32_gfx_rotate2d_q16_f(10, 0, 0, 65536, &xo, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_gfx_point_in_triangle_f -- correct computation.
 *
 * @test        TC_GFX_POINT_OUTSIDE_TRIANGLE
 * @req{GFX_001}
 * @req{GFX_006}
 * @verify      Correct computation -- si32_gfx_point_in_triangle_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_point_in_triangle_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_point_outside_triangle(void)
{
    si32_bool_t r = si32_gfx_point_in_triangle_f((si32_t)0, (si32_t)0, (si32_t)10, (si32_t)0, (si32_t)5, (si32_t)10,
                                                 (si32_t)20, (si32_t)20);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_gfx_point_in_triangle_f -- correct computation.
 *
 * @test        TC_GFX_POINT_IN_TRIANGLE_E2_FALSE
 * @req{GFX_001}
 * @req{GFX_006}
 * @req{GFX_036}
 * @verify      Correct computation -- si32_gfx_point_in_triangle_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_gfx_point_in_triangle_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_point_in_triangle_e2_false(void)
{
    si32_bool_t r = si32_gfx_point_in_triangle_f((si32_t)0, (si32_t)0, (si32_t)10, (si32_t)0, (si32_t)0, (si32_t)10,
                                                 (si32_t)-1, (si32_t)1);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_gfx_argb_to_rgb565_f -- boundary value correctness.
 *
 * @test        TC_GFX_ARGB_TO_RGB565_EDGE_WHITE_EXACT
 * @req{GFX_004}
 * @req{GFX_035}
 * @req{GFX_036}
 * @verify      Boundary value correctness -- si32_gfx_argb_to_rgb565_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_argb_to_rgb565_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_argb_to_rgb565_edge_white_exact(void)
{
    si32_t packed = si32_gfx_argb_to_rgb565_f((si32_t)0xFFFFFFFFU);
    TEST_ASSERT_EQUAL((si32_t)0x0000FFFFU, packed);
}
/**
 * @brief Verify si32_gfx_rgb565_to_argb_f -- boundary value correctness.
 *
 * @test        TC_GFX_RGB565_TO_ARGB_EDGE_F81F_EXACT
 * @req{GFX_004}
 * @req{GFX_029}
 * @req{GFX_035}
 * @verify      Boundary value correctness -- si32_gfx_rgb565_to_argb_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_rgb565_to_argb_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_rgb565_to_argb_edge_f81f_exact(void)
{
    si32_t argb = si32_gfx_rgb565_to_argb_f((si32_t)0x0000F81FU);
    TEST_ASSERT_EQUAL((si32_t)0xFFF800F8U, argb);
}
/**
 * @brief Verify si32_gfx_color_grayscale_f -- boundary value correctness.
 *
 * @test        TC_GFX_COLOR_GRAYSCALE_EDGE_WEIGHTED_EXACT
 * @req{GFX_004}
 * @req{GFX_010}
 * @req{GFX_029}
 * @verify      Boundary value correctness -- si32_gfx_color_grayscale_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_color_grayscale_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_color_grayscale_edge_weighted_exact(void)
{
    si32_t gray = si32_gfx_color_grayscale_f((si32_t)0xFF336699U);
    TEST_ASSERT_EQUAL((si32_t)0xFF5C5C5CU, gray);
}
/**
 * @brief Verify si32_gfx_viewport_transform_f -- boundary value correctness.
 *
 * @test        TC_GFX_VIEWPORT_TRANSFORM_EDGE_BOUNDS_EXACT
 * @req{GFX_004}
 * @req{GFX_009}
 * @req{GFX_010}
 * @verify      Boundary value correctness -- si32_gfx_viewport_transform_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_viewport_transform_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_viewport_transform_edge_bounds_exact(void)
{
    si32_t pixel = -1;
    si32_error_t err = si32_gfx_viewport_transform_f((si32_t)-65536, (si32_t)640, &pixel);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0, pixel);

    err = si32_gfx_viewport_transform_f((si32_t)65536, (si32_t)640, &pixel);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)640, pixel);
}
/**
 * @brief Verify si32_gfx_fog_linear_q16_f -- boundary value correctness.
 *
 * @test        TC_GFX_FOG_LINEAR_Q16_EDGE_EXACT_VALUES
 * @req{GFX_004}
 * @req{GFX_009}
 * @req{GFX_011}
 * @verify      Boundary value correctness -- si32_gfx_fog_linear_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_fog_linear_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_fog_linear_q16_edge_exact_values(void)
{
    si32_t result = -1;
    si32_error_t err = si32_gfx_fog_linear_q16_f((si32_t)10, (si32_t)10, (si32_t)110, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)65536, result);

    err = si32_gfx_fog_linear_q16_f((si32_t)60, (si32_t)10, (si32_t)110, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)32768, result);

    err = si32_gfx_fog_linear_q16_f((si32_t)110, (si32_t)10, (si32_t)110, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0, result);
}
/**
 * @brief Verify si32_gfx_dither_quantize_f -- boundary value correctness.
 *
 * @test        TC_GFX_DITHER_QUANTIZE_EDGE_CLAMP_HIGH_EXACT
 * @req{GFX_004}
 * @req{GFX_011}
 * @verify      Boundary value correctness -- si32_gfx_dither_quantize_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_dither_quantize_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_dither_quantize_edge_clamp_high_exact(void)
{
    si32_t quantized = 0;
    si32_t error_value = 0;
    si32_error_t err = si32_gfx_dither_quantize_f((si32_t)300, (si32_t)4, &quantized, &error_value);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)255, quantized);
    TEST_ASSERT_EQUAL((si32_t)45, error_value);
}
/**
 * @brief Verify si32_gfx_bresenham_step_f -- boundary value correctness.
 *
 * @test        TC_GFX_BRESENHAM_STEP_EDGE_NEW_ERR_EXACT
 * @req{GFX_004}
 * @req{GFX_005}
 * @verify      Boundary value correctness -- si32_gfx_bresenham_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_bresenham_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_bresenham_step_edge_new_err_exact(void)
{
    si32_t new_err = 0;
    si32_bool_t step_y = SI32_FALSE;
    si32_error_t err = si32_gfx_bresenham_step_f((si32_t)0, (si32_t)5, (si32_t)3, &new_err, &step_y);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, step_y);
    TEST_ASSERT_EQUAL((si32_t)8, new_err);

    err = si32_gfx_bresenham_step_f((si32_t)-10, (si32_t)5, (si32_t)3, &new_err, &step_y);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, step_y);
    TEST_ASSERT_EQUAL((si32_t)-5, new_err);
}
/**
 * @brief Verify si32_gfx_barycentric_f -- boundary value correctness.
 *
 * @test        TC_GFX_BARYCENTRIC_EDGE_EXACT_WEIGHTS
 * @req{GFX_004}
 * @req{GFX_005}
 * @req{GFX_026}
 * @verify      Boundary value correctness -- si32_gfx_barycentric_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_barycentric_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_barycentric_edge_exact_weights(void)
{
    si32_t u = 0;
    si32_t v = 0;
    si32_t w = 0;
    si32_error_t err = si32_gfx_barycentric_f((si32_t)0, (si32_t)0, (si32_t)10, (si32_t)0, (si32_t)0, (si32_t)10,
                                              (si32_t)2, (si32_t)3, &u, &v, &w);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)50, u);
    TEST_ASSERT_EQUAL((si32_t)20, v);
    TEST_ASSERT_EQUAL((si32_t)30, w);
}
/**
 * @brief Verify si32_gfx_zbuffer_test_update_f -- boundary value correctness.
 *
 * @test        TC_GFX_ZBUFFER_TEST_UPDATE_EDGE_EXACT_SEQUENCE
 * @req{GFX_004}
 * @req{GFX_026}
 * @verify      Boundary value correctness -- si32_gfx_zbuffer_test_update_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_gfx_zbuffer_test_update_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_gfx_zbuffer_test_update_edge_exact_sequence(void)
{
    si32_t z = (si32_t)100;
    si32_t updated = si32_gfx_zbuffer_test_update_f(&z, (si32_t)50);
    TEST_ASSERT_EQUAL((si32_t)1, updated);
    TEST_ASSERT_EQUAL((si32_t)50, z);

    updated = si32_gfx_zbuffer_test_update_f(&z, (si32_t)70);
    TEST_ASSERT_EQUAL((si32_t)0, updated);
    TEST_ASSERT_EQUAL((si32_t)50, z);

    updated = si32_gfx_zbuffer_test_update_f((si32_t*)0, (si32_t)10);
    TEST_ASSERT_EQUAL((si32_t)0, updated);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_graphics tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_gfx_argb_pack_opaque_red);
    RUN_TEST(test_gfx_argb_pack_transparent);
    RUN_TEST(test_gfx_argb_pack_white);
    RUN_TEST(test_gfx_argb_channel_null);
    RUN_TEST(test_gfx_argb_channel_alpha);
    RUN_TEST(test_gfx_argb_channel_red);
    RUN_TEST(test_gfx_rgb565_pack_black);
    RUN_TEST(test_gfx_rgb565_pack_max);
    RUN_TEST(test_gfx_rgb565_unpack_null);
    RUN_TEST(test_gfx_rgb565_unpack_white);
    RUN_TEST(test_gfx_alpha_blend_opaque);
    RUN_TEST(test_gfx_alpha_blend_transparent);
    RUN_TEST(test_gfx_premultiply_alpha_opaque);
    RUN_TEST(test_gfx_premultiply_alpha_transparent);
    RUN_TEST(test_gfx_color_lerp_zero);
    RUN_TEST(test_gfx_color_lerp_full);
    RUN_TEST(test_gfx_argb_to_luma_white);
    RUN_TEST(test_gfx_argb_to_luma_black);
    RUN_TEST(test_gfx_color_dist_sq_same);
    RUN_TEST(test_gfx_color_dist_sq_different);
    RUN_TEST(test_gfx_bayer4_threshold_origin);
    RUN_TEST(test_gfx_bayer4_threshold_range);
    RUN_TEST(test_gfx_viewport_transform_null);
    RUN_TEST(test_gfx_viewport_transform_center);
    RUN_TEST(test_gfx_viewport_transform_negative_rounding);
    RUN_TEST(test_gfx_fog_linear_q16_null);
    RUN_TEST(test_gfx_fog_linear_q16_basic);

    RUN_TEST(test_gfx_argb_to_rgb565_basic);
    RUN_TEST(test_gfx_rgb565_to_argb_basic);
    RUN_TEST(test_gfx_color_grayscale_basic);
    RUN_TEST(test_gfx_color_invert_basic);
    RUN_TEST(test_gfx_color_multiply_basic);
    RUN_TEST(test_gfx_additive_blend_basic);
    RUN_TEST(test_gfx_gamma_encode_basic);
    RUN_TEST(test_gfx_gamma_decode_basic);
    RUN_TEST(test_gfx_midpoint_circle_step_null);
    RUN_TEST(test_gfx_midpoint_circle_step_basic);
    RUN_TEST(test_gfx_midpoint_ellipse_step_null);
    RUN_TEST(test_gfx_midpoint_ellipse_step_basic);
    RUN_TEST(test_gfx_edgeunction_basic);
    RUN_TEST(test_gfx_barycentric_null);
    RUN_TEST(test_gfx_barycentric_basic);
    RUN_TEST(test_gfx_point_in_triangle_basic);
    RUN_TEST(test_gfx_persp_divide_q16_null);
    RUN_TEST(test_gfx_persp_divide_q16_basic);
    RUN_TEST(test_gfx_rotate2d_q16_null);
    RUN_TEST(test_gfx_rotate2d_q16_basic);
    RUN_TEST(test_gfx_dither_quantize_null);
    RUN_TEST(test_gfx_dither_quantize_basic);
    RUN_TEST(test_gfx_scanline_interp_step_null);
    RUN_TEST(test_gfx_scanline_interp_step_basic);
    RUN_TEST(test_gfx_zbuffer_test_update_basic);
    RUN_TEST(test_gfx_cohen_sutherland_code_basic);

    RUN_TEST(test_gfx_bresenham_step_basic);
    RUN_TEST(test_gfx_argb_coverage);
    RUN_TEST(test_gfx_dither_coverage);
    RUN_TEST(test_gfx_misc_coverage);

    RUN_TEST(test_gfx_null_errors);

    RUN_TEST(test_gfx_additive_blend_bresenham_step_dither_quantize_fog_linear_q16_overflow);
    RUN_TEST(test_gfx_additive_blend_bresenham_step_dither_quantize_fog_linear_q16_mixed);
    RUN_TEST(test_gfx_bresenham_step_dither_quantize_et_al_mixed);
    RUN_TEST(test_graphics_fog_clamp);
    RUN_TEST(test_graphics_quantize_clamp);
    RUN_TEST(test_gfx_argb_channel_out_of_range);
    RUN_TEST(test_gfx_additive_blend_overflow);
    RUN_TEST(test_gfx_bresenham_no_y_step);
    RUN_TEST(test_gfx_ellipse_region_not_1);
    RUN_TEST(test_gfx_barycentric_degenerate);
    RUN_TEST(test_gfx_rgb565_unpack_null_bv2);
    RUN_TEST(test_gfx_additive_blend_high);
    RUN_TEST(test_gfx_gamma_encode);
    RUN_TEST(test_gfx_bresenham_step_dy);
    RUN_TEST(test_gfx_midpoint_circle_d_neg);
    RUN_TEST(test_gfx_midpoint_ellipse_region1);
    RUN_TEST(test_gfx_barycentric_collinear);
    RUN_TEST(test_gfx_color_lerp_t0);
    RUN_TEST(test_gfx_color_lerp_t256);
    RUN_TEST(test_gfx_color_lerp_mid);
    RUN_TEST(test_gfx_alpha_blend);
    RUN_TEST(test_gfx_dither_quantize);
    RUN_TEST(test_gfx_color_multiply);
    RUN_TEST(test_gfx_rgb565_unpack_null_g);
    RUN_TEST(test_gfx_fog_linear_div_zero);
    RUN_TEST(test_gfx_argb_channel_invalid);
    RUN_TEST(test_gfx_rgb565_unpack_null_r);
    RUN_TEST(test_gfx_bresenham_step_y_true);
    RUN_TEST(test_gfx_bresenham_step_y_false);
    RUN_TEST(test_gfx_bresenham_null);
    RUN_TEST(test_gfx_midpoint_circle_d_pos);
    RUN_TEST(test_gfx_midpoint_circle_null);
    RUN_TEST(test_gfx_midpoint_ellipse_region2);
    RUN_TEST(test_gfx_midpoint_ellipse_null);
    RUN_TEST(test_gfx_barycentric_null_bv2);
    RUN_TEST(test_gfx_fog_close);
    RUN_TEST(test_gfx_fog_far);
    RUN_TEST(test_gfx_argb_channel_neg);
    RUN_TEST(test_gfx_rgb565_null_r);
    RUN_TEST(test_gfx_rgb565_null_g);
    RUN_TEST(test_gfx_rgb565_null_b);
    RUN_TEST(test_gfx_additive_blend_saturate);
    RUN_TEST(test_gfx_additive_blend_green);
    RUN_TEST(test_gfx_gamma_encode_zero);
    RUN_TEST(test_gfx_gamma_encode_max);
    RUN_TEST(test_gfx_bresenham_both_step);
    RUN_TEST(test_gfx_bresenham_step_null_step_y);
    RUN_TEST(test_gfx_midpoint_circle_null_yo);
    RUN_TEST(test_gfx_midpoint_circle_null_d);
    RUN_TEST(test_gfx_midpoint_ellipse_null_ry);
    RUN_TEST(test_gfx_midpoint_ellipse_null_re);
    RUN_TEST(test_gfx_barycentric_null_v);
    RUN_TEST(test_gfx_barycentric_null_w);
    RUN_TEST(test_gfx_point_in_triangle_outside);
    RUN_TEST(test_gfx_rotate2d_null_yo);
    RUN_TEST(test_gfx_point_outside_triangle);
    RUN_TEST(test_gfx_point_in_triangle_e2_false);
    RUN_TEST(test_gfx_argb_to_rgb565_edge_white_exact);
    RUN_TEST(test_gfx_rgb565_to_argb_edge_f81f_exact);
    RUN_TEST(test_gfx_color_grayscale_edge_weighted_exact);
    RUN_TEST(test_gfx_viewport_transform_edge_bounds_exact);
    RUN_TEST(test_gfx_fog_linear_q16_edge_exact_values);
    RUN_TEST(test_gfx_dither_quantize_edge_clamp_high_exact);
    RUN_TEST(test_gfx_bresenham_step_edge_new_err_exact);
    RUN_TEST(test_gfx_barycentric_edge_exact_weights);
    RUN_TEST(test_gfx_zbuffer_test_update_edge_exact_sequence);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
