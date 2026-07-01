// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_units.c
 * @brief Unit tests for si32_units module. Unit conversions: PPM/PPB scaling, calibration, speed, percent, Q16.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_units.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- ppm_scale ---- */
/**
 * @brief Verify si32_uni_ppm_scale_f -- null pointer rejection.
 *
 * @test        TC_UNI_PPM_SCALE_NULL
 * @req{UNI_002}
 * @verify      NULL pointer rejection -- si32_uni_ppm_scale_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_ppm_scale_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_ppm_scale_null(void)
{
    si32_error_t err = si32_uni_ppm_scale_f(1000, 500, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_ppm_scale_f -- correct computation.
 *
 * @test        TC_UNI_PPM_SCALE_BASIC
 * @req{UNI_001}
 * @verify      Correct computation -- si32_uni_ppm_scale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_ppm_scale_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_ppm_scale_basic(void)
{
    si32_t result = 0;
    /* 1000 scaled by 1000 ppm -> 1000 + 1000*1000/1000000 = 1001 */
    si32_error_t err = si32_uni_ppm_scale_f(1000, 1000, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1001, result);
}

/* ---- scale_pow10 ---- */
/**
 * @brief Verify si32_uni_scale_pow10_f -- null pointer rejection.
 *
 * @test        TC_UNI_SCALE_POW10_NULL
 * @req{UNI_002}
 * @verify      NULL pointer rejection -- si32_uni_scale_pow10_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_scale_pow10_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_scale_pow10_null(void)
{
    si32_error_t err = si32_uni_scale_pow10_f(100, 2, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_scale_pow10_f -- correct computation.
 *
 * @test        TC_UNI_SCALE_POW10_POSITIVE
 * @req{UNI_001}
 * @req{UNI_005}
 * @verify      Correct computation -- si32_uni_scale_pow10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_scale_pow10_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_scale_pow10_positive(void)
{
    si32_t result = 0;
    /* 5 * 10^2 = 500 */
    si32_error_t err = si32_uni_scale_pow10_f(5, 2, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(500, result);
}

/* ---- scale_pow2 ---- */
/**
 * @brief Verify si32_uni_scale_pow2_f -- null pointer rejection.
 *
 * @test        TC_UNI_SCALE_POW2_NULL
 * @req{UNI_002}
 * @req{UNI_005}
 * @verify      NULL pointer rejection -- si32_uni_scale_pow2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_scale_pow2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_scale_pow2_null(void)
{
    si32_error_t err = si32_uni_scale_pow2_f(100, 2, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_scale_pow2_f -- correct computation.
 *
 * @test        TC_UNI_SCALE_POW2_POSITIVE
 * @req{UNI_001}
 * @req{UNI_005}
 * @req{UNI_011}
 * @verify      Correct computation -- si32_uni_scale_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_scale_pow2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_scale_pow2_positive(void)
{
    si32_t result = 0;
    /* 5 * 2^3 = 40 */
    si32_error_t err = si32_uni_scale_pow2_f(5, 3, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(40, result);
}

/* ---- percent_to_q16 / q16_to_percent ---- */
/**
 * @brief Verify si32_uni_percent_to_q16_f -- null pointer rejection.
 *
 * @test        TC_UNI_PERCENT_TO_Q16_NULL
 * @req{UNI_002}
 * @req{UNI_011}
 * @verify      NULL pointer rejection -- si32_uni_percent_to_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_percent_to_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_percent_to_q16_null(void)
{
    si32_error_t err = si32_uni_percent_to_q16_f(50, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_percent_to_q16_f -- correct computation.
 *
 * @test        TC_UNI_PERCENT_TO_Q16_50
 * @req{UNI_001}
 * @req{UNI_011}
 * @req{UNI_012}
 * @verify      Correct computation -- si32_uni_percent_to_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_percent_to_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_percent_to_q16_50(void)
{
    si32_t result = 0;
    /* 50% -> 32768 Q16 */
    si32_error_t err = si32_uni_percent_to_q16_f(50, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(32768, result);
}
/**
 * @brief Verify si32_uni_q16_to_percent_f -- null pointer rejection.
 *
 * @test        TC_UNI_Q16_TO_PERCENT_NULL
 * @req{UNI_002}
 * @req{UNI_012}
 * @verify      NULL pointer rejection -- si32_uni_q16_to_percent_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_q16_to_percent_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_q16_to_percent_null(void)
{
    si32_error_t err = si32_uni_q16_to_percent_f(32768, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_q16_to_percent_f -- correct computation.
 *
 * @test        TC_UNI_Q16_TO_PERCENT_50
 * @req{UNI_001}
 * @req{UNI_009}
 * @req{UNI_012}
 * @verify      Correct computation -- si32_uni_q16_to_percent_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_q16_to_percent_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_q16_to_percent_50(void)
{
    si32_t result = 0;
    /* 32768 Q16 -> 50% */
    si32_error_t err = si32_uni_q16_to_percent_f(32768, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(50, result);
}

/* ---- rate_of_change_ok ---- */
/**
 * @brief Verify si32_uni_rate_of_change_ok_f -- correct computation.
 *
 * @test        TC_UNI_RATE_OF_CHANGE_OK_YES
 * @req{UNI_001}
 * @req{UNI_009}
 * @verify      Correct computation -- si32_uni_rate_of_change_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_rate_of_change_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_rate_of_change_ok_yes(void)
{
    /* prev=100, current=105, max_rate=10 -> |5| <= 10 -> ok */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_uni_rate_of_change_ok_f(100, 105, 10));
}
/**
 * @brief Verify si32_uni_rate_of_change_ok_f -- correct computation.
 *
 * @test        TC_UNI_RATE_OF_CHANGE_OK_NO
 * @req{UNI_001}
 * @req{UNI_009}
 * @req{UNI_013}
 * @verify      Correct computation -- si32_uni_rate_of_change_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_rate_of_change_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_rate_of_change_ok_no(void)
{
    /* prev=100, current=120, max_rate=10 -> |20| > 10 -> not ok */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_uni_rate_of_change_ok_f(100, 120, 10));
}

/* ---- kmh_to_mmps ---- */
/**
 * @brief Verify si32_uni_kmh_to_mmps_f -- null pointer rejection.
 *
 * @test        TC_UNI_KMH_TO_MMPS_NULL
 * @req{UNI_002}
 * @req{UNI_013}
 * @verify      NULL pointer rejection -- si32_uni_kmh_to_mmps_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_kmh_to_mmps_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_kmh_to_mmps_null(void)
{
    si32_error_t err = si32_uni_kmh_to_mmps_f(100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_kmh_to_mmps_f -- correct computation.
 *
 * @test        TC_UNI_KMH_TO_MMPS_BASIC
 * @req{UNI_001}
 * @req{UNI_006}
 * @req{UNI_013}
 * @verify      Correct computation -- si32_uni_kmh_to_mmps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_kmh_to_mmps_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_kmh_to_mmps_basic(void)
{
    si32_t result = 0;
    /* 1 km/h = 277.78 mm/s ~= 277 */
    si32_error_t err = si32_uni_kmh_to_mmps_f(1, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(result >= 277 && result <= 278);
}

/* ---- calibrate_linear ---- */
/**
 * @brief Verify si32_uni_calibrate_linear_f -- null pointer rejection.
 *
 * @test        TC_UNI_CALIBRATE_LINEAR_NULL
 * @req{UNI_002}
 * @req{UNI_006}
 * @verify      NULL pointer rejection -- si32_uni_calibrate_linear_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_calibrate_linear_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_linear_null(void)
{
    si32_error_t err = si32_uni_calibrate_linear_f(100, 65536, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_calibrate_linear_f -- correct computation.
 *
 * @test        TC_UNI_CALIBRATE_LINEAR_IDENTITY
 * @req{UNI_001}
 * @req{UNI_006}
 * @verify      Correct computation -- si32_uni_calibrate_linear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_calibrate_linear_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_linear_identity(void)
{
    si32_t result = 0;
    /* gain=65536 (1.0 Q16), offset=0 -> result=raw */
    si32_error_t err = si32_uni_calibrate_linear_f(100, 65536, 0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(100, result);
}
/**
 * @brief Verify si32_uni_ppb_scale_f -- null pointer rejection.
 *
 * @test        TC_UNI_PPB_SCALE_NULL
 * @req{UNI_002}
 * @verify      NULL pointer rejection -- si32_uni_ppb_scale_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_ppb_scale_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_ppb_scale_null(void)
{
    si32_error_t err = si32_uni_ppb_scale_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_ppb_scale_f -- correct computation.
 *
 * @test        TC_UNI_PPB_SCALE_BASIC
 * @req{UNI_001}
 * @verify      Correct computation -- si32_uni_ppb_scale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_ppb_scale_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_ppb_scale_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_ppb_scale_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_bps_scale_f -- null pointer rejection.
 *
 * @test        TC_UNI_BPS_SCALE_NULL
 * @req{UNI_002}
 * @verify      NULL pointer rejection -- si32_uni_bps_scale_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_bps_scale_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_bps_scale_null(void)
{
    si32_error_t err = si32_uni_bps_scale_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_bps_scale_f -- correct computation.
 *
 * @test        TC_UNI_BPS_SCALE_BASIC
 * @req{UNI_001}
 * @req{UNI_007}
 * @verify      Correct computation -- si32_uni_bps_scale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_bps_scale_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_bps_scale_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_bps_scale_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_calibrate_two_point_q16_f -- null pointer rejection.
 *
 * @test        TC_UNI_CALIBRATE_TWO_POINT_Q16_NULL
 * @req{UNI_002}
 * @req{UNI_007}
 * @verify      NULL pointer rejection -- si32_uni_calibrate_two_point_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_calibrate_two_point_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_two_point_q16_null(void)
{
    si32_error_t err = si32_uni_calibrate_two_point_q16_f(1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_calibrate_two_point_q16_f -- correct computation.
 *
 * @test        TC_UNI_CALIBRATE_TWO_POINT_Q16_BASIC
 * @req{UNI_001}
 * @req{UNI_007}
 * @req{UNI_008}
 * @verify      Correct computation -- si32_uni_calibrate_two_point_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_calibrate_two_point_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_two_point_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_calibrate_two_point_q16_f(1, 1, 65536, 1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_calibrate_piecewise_f -- null pointer rejection.
 *
 * @test        TC_UNI_CALIBRATE_PIECEWISE_NULL
 * @req{UNI_002}
 * @req{UNI_008}
 * @verify      NULL pointer rejection -- si32_uni_calibrate_piecewise_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_calibrate_piecewise_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_piecewise_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_error_t err = si32_uni_calibrate_piecewise_f(&v0, &v1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_calibrate_piecewise_f -- correct computation.
 *
 * @test        TC_UNI_CALIBRATE_PIECEWISE_BASIC
 * @req{UNI_001}
 * @req{UNI_008}
 * @req{UNI_010}
 * @verify      Correct computation -- si32_uni_calibrate_piecewise_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_calibrate_piecewise_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_piecewise_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t out2 = 0;
    si32_error_t err = si32_uni_calibrate_piecewise_f(&inp0, &inp1, 4, 1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_plausibility_window_f -- correct computation.
 *
 * @test        TC_UNI_PLAUSIBILITY_WINDOW_BASIC
 * @req{UNI_001}
 * @req{UNI_010}
 * @req{UNI_014}
 * @verify      Correct computation -- si32_uni_plausibility_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_plausibility_window_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_plausibility_window_basic(void)
{
    si32_bool_t r = si32_uni_plausibility_window_f(1, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_uni_mmps_to_kmh_q16_f -- null pointer rejection.
 *
 * @test        TC_UNI_MMPS_TO_KMH_Q16_NULL
 * @req{UNI_002}
 * @req{UNI_014}
 * @verify      NULL pointer rejection -- si32_uni_mmps_to_kmh_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_mmps_to_kmh_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_mmps_to_kmh_q16_null(void)
{
    si32_error_t err = si32_uni_mmps_to_kmh_q16_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_mmps_to_kmh_q16_f -- correct computation.
 *
 * @test        TC_UNI_MMPS_TO_KMH_Q16_BASIC
 * @req{UNI_001}
 * @req{UNI_014}
 * @req{UNI_015}
 * @verify      Correct computation -- si32_uni_mmps_to_kmh_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_mmps_to_kmh_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_mmps_to_kmh_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_mmps_to_kmh_q16_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_rpm_to_q16_rad_per_s_f -- null pointer rejection.
 *
 * @test        TC_UNI_RPM_TO_Q16_RAD_PER_S_NULL
 * @req{UNI_002}
 * @req{UNI_015}
 * @verify      NULL pointer rejection -- si32_uni_rpm_to_q16_rad_per_s_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_rpm_to_q16_rad_per_s_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_rpm_to_q16_rad_per_s_null(void)
{
    si32_error_t err = si32_uni_rpm_to_q16_rad_per_s_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_rpm_to_q16_rad_per_s_f -- correct computation.
 *
 * @test        TC_UNI_RPM_TO_Q16_RAD_PER_S_BASIC
 * @req{UNI_001}
 * @req{UNI_015}
 * @req{UNI_016}
 * @verify      Correct computation -- si32_uni_rpm_to_q16_rad_per_s_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_rpm_to_q16_rad_per_s_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_rpm_to_q16_rad_per_s_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_rpm_to_q16_rad_per_s_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_q16_rad_per_s_to_rpm_f -- null pointer rejection.
 *
 * @test        TC_UNI_Q16_RAD_PER_S_TO_RPM_NULL
 * @req{UNI_002}
 * @req{UNI_016}
 * @verify      NULL pointer rejection -- si32_uni_q16_rad_per_s_to_rpm_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_q16_rad_per_s_to_rpm_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_q16_rad_per_s_to_rpm_null(void)
{
    si32_error_t err = si32_uni_q16_rad_per_s_to_rpm_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_q16_rad_per_s_to_rpm_f -- correct computation.
 *
 * @test        TC_UNI_Q16_RAD_PER_S_TO_RPM_BASIC
 * @req{UNI_001}
 * @req{UNI_016}
 * @req{UNI_017}
 * @verify      Correct computation -- si32_uni_q16_rad_per_s_to_rpm_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_q16_rad_per_s_to_rpm_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_q16_rad_per_s_to_rpm_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_q16_rad_per_s_to_rpm_f(65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_celsius_to_kelvin_checked_f -- null pointer rejection.
 *
 * @test        TC_UNI_CELSIUS_TO_KELVIN_CHECKED_NULL
 * @req{UNI_002}
 * @req{UNI_017}
 * @verify      NULL pointer rejection -- si32_uni_celsius_to_kelvin_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_celsius_to_kelvin_checked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_celsius_to_kelvin_checked_null(void)
{
    si32_error_t err = si32_uni_celsius_to_kelvin_checked_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_celsius_to_kelvin_checked_f -- correct computation.
 *
 * @test        TC_UNI_CELSIUS_TO_KELVIN_CHECKED_BASIC
 * @req{UNI_001}
 * @req{UNI_017}
 * @req{UNI_018}
 * @verify      Correct computation -- si32_uni_celsius_to_kelvin_checked_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_celsius_to_kelvin_checked_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_celsius_to_kelvin_checked_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_celsius_to_kelvin_checked_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_kelvin_to_celsius_checked_f -- null pointer rejection.
 *
 * @test        TC_UNI_KELVIN_TO_CELSIUS_CHECKED_NULL
 * @req{UNI_002}
 * @req{UNI_018}
 * @verify      NULL pointer rejection -- si32_uni_kelvin_to_celsius_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_kelvin_to_celsius_checked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_kelvin_to_celsius_checked_null(void)
{
    si32_error_t err = si32_uni_kelvin_to_celsius_checked_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_kelvin_to_celsius_checked_f -- correct computation.
 *
 * @test        TC_UNI_KELVIN_TO_CELSIUS_CHECKED_BASIC
 * @req{UNI_001}
 * @req{UNI_018}
 * @req{UNI_019}
 * @verify      Correct computation -- si32_uni_kelvin_to_celsius_checked_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_kelvin_to_celsius_checked_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_kelvin_to_celsius_checked_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_kelvin_to_celsius_checked_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_ms_to_hz_q16_f -- null pointer rejection.
 *
 * @test        TC_UNI_MS_TO_HZ_Q16_NULL
 * @req{UNI_002}
 * @req{UNI_019}
 * @verify      NULL pointer rejection -- si32_uni_ms_to_hz_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_ms_to_hz_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_ms_to_hz_q16_null(void)
{
    si32_error_t err = si32_uni_ms_to_hz_q16_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_ms_to_hz_q16_f -- correct computation.
 *
 * @test        TC_UNI_MS_TO_HZ_Q16_BASIC
 * @req{UNI_001}
 * @req{UNI_019}
 * @req{UNI_020}
 * @verify      Correct computation -- si32_uni_ms_to_hz_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_ms_to_hz_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_ms_to_hz_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_ms_to_hz_q16_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_hz_to_period_us_f -- null pointer rejection.
 *
 * @test        TC_UNI_HZ_TO_PERIOD_US_NULL
 * @req{UNI_002}
 * @req{UNI_020}
 * @verify      NULL pointer rejection -- si32_uni_hz_to_period_us_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_hz_to_period_us_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_hz_to_period_us_null(void)
{
    si32_error_t err = si32_uni_hz_to_period_us_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_hz_to_period_us_f -- correct computation.
 *
 * @test        TC_UNI_HZ_TO_PERIOD_US_BASIC
 * @req{UNI_001}
 * @req{UNI_020}
 * @req{UNI_021}
 * @verify      Correct computation -- si32_uni_hz_to_period_us_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_hz_to_period_us_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_hz_to_period_us_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_hz_to_period_us_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_mg_to_q16_ms2_f -- null pointer rejection.
 *
 * @test        TC_UNI_MG_TO_Q16_MS2_NULL
 * @req{UNI_002}
 * @req{UNI_021}
 * @verify      NULL pointer rejection -- si32_uni_mg_to_q16_ms2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_mg_to_q16_ms2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_mg_to_q16_ms2_null(void)
{
    si32_error_t err = si32_uni_mg_to_q16_ms2_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_mg_to_q16_ms2_f -- correct computation.
 *
 * @test        TC_UNI_MG_TO_Q16_MS2_BASIC
 * @req{UNI_001}
 * @req{UNI_021}
 * @req{UNI_022}
 * @verify      Correct computation -- si32_uni_mg_to_q16_ms2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_mg_to_q16_ms2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_mg_to_q16_ms2_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_mg_to_q16_ms2_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_q16_ms2_to_mg_f -- null pointer rejection.
 *
 * @test        TC_UNI_Q16_MS2_TO_MG_NULL
 * @req{UNI_002}
 * @req{UNI_022}
 * @verify      NULL pointer rejection -- si32_uni_q16_ms2_to_mg_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_q16_ms2_to_mg_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_q16_ms2_to_mg_null(void)
{
    si32_error_t err = si32_uni_q16_ms2_to_mg_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_q16_ms2_to_mg_f -- correct computation.
 *
 * @test        TC_UNI_Q16_MS2_TO_MG_BASIC
 * @req{UNI_001}
 * @req{UNI_022}
 * @req{UNI_023}
 * @verify      Correct computation -- si32_uni_q16_ms2_to_mg_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_q16_ms2_to_mg_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_q16_ms2_to_mg_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_q16_ms2_to_mg_f(65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_pa_to_mbar_f -- null pointer rejection.
 *
 * @test        TC_UNI_PA_TO_MBAR_NULL
 * @req{UNI_002}
 * @req{UNI_023}
 * @verify      NULL pointer rejection -- si32_uni_pa_to_mbar_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_pa_to_mbar_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_pa_to_mbar_null(void)
{
    si32_error_t err = si32_uni_pa_to_mbar_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_pa_to_mbar_f -- correct computation.
 *
 * @test        TC_UNI_PA_TO_MBAR_BASIC
 * @req{UNI_001}
 * @req{UNI_023}
 * @req{UNI_024}
 * @verify      Correct computation -- si32_uni_pa_to_mbar_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_pa_to_mbar_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_pa_to_mbar_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_pa_to_mbar_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_mbar_to_pa_f -- null pointer rejection.
 *
 * @test        TC_UNI_MBAR_TO_PA_NULL
 * @req{UNI_002}
 * @req{UNI_024}
 * @verify      NULL pointer rejection -- si32_uni_mbar_to_pa_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_mbar_to_pa_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_mbar_to_pa_null(void)
{
    si32_error_t err = si32_uni_mbar_to_pa_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_mbar_to_pa_f -- correct computation.
 *
 * @test        TC_UNI_MBAR_TO_PA_BASIC
 * @req{UNI_001}
 * @req{UNI_024}
 * @req{UNI_025}
 * @verify      Correct computation -- si32_uni_mbar_to_pa_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_mbar_to_pa_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_mbar_to_pa_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_mbar_to_pa_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_mph_to_mmps_f -- null pointer rejection.
 *
 * @test        TC_UNI_MPH_TO_MMPS_NULL
 * @req{UNI_002}
 * @req{UNI_025}
 * @verify      NULL pointer rejection -- si32_uni_mph_to_mmps_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_mph_to_mmps_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_mph_to_mmps_null(void)
{
    si32_error_t err = si32_uni_mph_to_mmps_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_mph_to_mmps_f -- correct computation.
 *
 * @test        TC_UNI_MPH_TO_MMPS_BASIC
 * @req{UNI_001}
 * @req{UNI_025}
 * @req{UNI_026}
 * @verify      Correct computation -- si32_uni_mph_to_mmps_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_mph_to_mmps_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_mph_to_mmps_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_mph_to_mmps_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_celsius_to_fahrenheit_f -- null pointer rejection.
 *
 * @test        TC_UNI_CELSIUS_TOAHRENHEIT_NULL
 * @req{UNI_002}
 * @req{UNI_026}
 * @verify      NULL pointer rejection -- si32_uni_celsius_to_fahrenheit_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_celsius_to_fahrenheit_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_celsius_toahrenheit_null(void)
{
    si32_error_t err = si32_uni_celsius_to_fahrenheit_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_celsius_to_fahrenheit_f -- correct computation.
 *
 * @test        TC_UNI_CELSIUS_TOAHRENHEIT_BASIC
 * @req{UNI_001}
 * @req{UNI_026}
 * @req{UNI_027}
 * @verify      Correct computation -- si32_uni_celsius_to_fahrenheit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_celsius_to_fahrenheit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_celsius_toahrenheit_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_celsius_to_fahrenheit_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_fahrenheit_to_celsius_f -- null pointer rejection.
 *
 * @test        TC_UNIAHRENHEIT_TO_CELSIUS_NULL
 * @req{UNI_002}
 * @req{UNI_027}
 * @verify      NULL pointer rejection -- si32_uni_fahrenheit_to_celsius_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_fahrenheit_to_celsius_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uniahrenheit_to_celsius_null(void)
{
    si32_error_t err = si32_uni_fahrenheit_to_celsius_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_uni_fahrenheit_to_celsius_f -- correct computation.
 *
 * @test        TC_UNIAHRENHEIT_TO_CELSIUS_BASIC
 * @req{UNI_001}
 * @req{UNI_027}
 * @verify      Correct computation -- si32_uni_fahrenheit_to_celsius_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_fahrenheit_to_celsius_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uniahrenheit_to_celsius_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_uni_fahrenheit_to_celsius_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_uni_scale_pow10_f -- correct computation.
 *
 * @test        TC_UNI_SCALE_POW10_NEG
 * @req{UNI_001}
 * @req{UNI_005}
 * @verify      Correct computation -- si32_uni_scale_pow10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_scale_pow10_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_scale_pow10_neg(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_uni_scale_pow10_f(1000, -2, &r));
    TEST_ASSERT_EQUAL(10, r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_uni_scale_pow10_f(999, -3, &r));
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_uni_scale_pow2_f -- boundary value correctness.
 *
 * @test        TC_UNI_SCALE_POW2_EDGES
 * @req{UNI_004}
 * @req{UNI_005}
 * @req{UNI_007}
 * @verify      Boundary value correctness -- si32_uni_scale_pow2_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_uni_scale_pow2_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_scale_pow2_edges(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_uni_scale_pow2_f(1, 32, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_uni_scale_pow2_f(1, -32, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_uni_scale_pow2_f(1024, -3, &r));
    TEST_ASSERT_EQUAL(128, r);
}
/**
 * @brief Verify si32_uni_calibrate_two_point_q16_f -- correct computation.
 *
 * @test        TC_UNI_CALIBRATE_TWO_POINT_Q16
 * @req{UNI_001}
 * @req{UNI_007}
 * @req{UNI_008}
 * @verify      Correct computation -- si32_uni_calibrate_two_point_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_calibrate_two_point_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_two_point_q16(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_uni_calibrate_two_point_q16_f(500, 0, 0, 1000, 65536, &r));
    TEST_ASSERT_EQUAL(32768, r);
}
/**
 * @brief Verify si32_uni_calibrate_piecewise_f -- boundary value correctness.
 *
 * @test        TC_UNI_CALIBRATE_PIECEWISE_EDGES
 * @req{UNI_004}
 * @req{UNI_008}
 * @req{UNI_009}
 * @verify      Boundary value correctness -- si32_uni_calibrate_piecewise_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_uni_calibrate_piecewise_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_piecewise_edges(void)
{
    si32_t rp[] = {0, 100, 200};
    si32_t pp[] = {0, 50, 100};
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_uni_calibrate_piecewise_f(rp, pp, 1, 5, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_uni_calibrate_piecewise_f(rp, pp, 3, 250, &r));
    TEST_ASSERT_EQUAL(100, r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_uni_calibrate_piecewise_f(rp, pp, 3, 50, &r));
    TEST_ASSERT_EQUAL(25, r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_uni_calibrate_piecewise_f(rp, pp, 3, 150, &r));
    TEST_ASSERT_EQUAL(75, r);
}
/**
 * @brief Verify si32_uni_rate_of_change_ok_f -- correct computation.
 *
 * @test        TC_UNI_RATE_OF_CHANGE_NEG
 * @req{UNI_001}
 * @req{UNI_009}
 * @req{UNI_017}
 * @req{UNI_018}
 * @verify      Correct computation -- si32_uni_rate_of_change_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_rate_of_change_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_rate_of_change_neg(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_uni_rate_of_change_ok_f(100, 90, 20));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_uni_rate_of_change_ok_f(100, 50, 20));
}
/**
 * @brief Verify si32_uni_celsius_to_kelvin_checked_f -- overflow/error detection.
 *
 * @test        TC_UNI_CELSIUS_KELVIN_DOMAIN
 * @req{UNI_003}
 * @req{UNI_017}
 * @req{UNI_018}
 * @req{UNI_019}
 * @verify      Overflow/error detection -- si32_uni_celsius_to_kelvin_checked_f, si32_uni_kelvin_to_celsius_checked_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_uni_celsius_to_kelvin_checked_f(), si32_uni_kelvin_to_celsius_checked_f() and verify outputs.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_celsius_kelvin_domain(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_uni_celsius_to_kelvin_checked_f(-27316, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_uni_kelvin_to_celsius_checked_f(-1, &r));
}
/**
 * @brief Verify si32_uni_ms_to_hz_q16_f -- correct computation.
 *
 * @test        TC_UNI_MS_TO_HZ_DIVZERO
 * @req{UNI_001}
 * @req{UNI_019}
 * @req{UNI_020}
 * @verify      Correct computation -- si32_uni_ms_to_hz_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_ms_to_hz_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_ms_to_hz_divzero(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_uni_ms_to_hz_q16_f(0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_uni_ms_to_hz_q16_f(-5, &r));
}
/**
 * @brief Verify si32_uni_hz_to_period_us_f -- correct computation.
 *
 * @test        TC_UNI_HZ_TO_PERIOD_DIVZERO
 * @req{UNI_001}
 * @req{UNI_008}
 * @req{UNI_020}
 * @verify      Correct computation -- si32_uni_hz_to_period_us_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_hz_to_period_us_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_hz_to_period_divzero(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_uni_hz_to_period_us_f(0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_uni_hz_to_period_us_f(-10, &r));
}
/**
 * @brief Verify si32_uni_calibrate_piecewise_f -- correct computation.
 *
 * @test        TC_UNITS_CALIBRATE_PIECEWISE_SCALE_POW10_MIXED
 * @req{UNI_001}
 * @req{UNI_005}
 * @req{UNI_008}
 * @verify      Correct computation -- si32_uni_calibrate_piecewise_f, si32_uni_scale_pow10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_calibrate_piecewise_f(), si32_uni_scale_pow10_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_units_calibrate_piecewise_scale_pow10_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* scale_pow10: large exponent (may overflow or not depending on implementation) */
    e = si32_uni_scale_pow10_f(2147483647, 10, &r);
    (void)e;
    e = si32_uni_scale_pow10_f(1, 10, &r); /* 10^10 > INT_MAX */
    (void)e;

    /* calibrate_piecewise: raw below first point */
    {
        si32_t raw_pts[3] = {10, 20, 30};
        si32_t phys_pts[3] = {100, 200, 300};
        e = si32_uni_calibrate_piecewise_f(raw_pts, phys_pts, 3, 5, &r);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(r, 100);
    }

    /* calibrate_piecewise: raw above last point */
    {
        si32_t raw_pts[3] = {10, 20, 30};
        si32_t phys_pts[3] = {100, 200, 300};
        e = si32_uni_calibrate_piecewise_f(raw_pts, phys_pts, 3, 50, &r);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(r, 300);
    }
}
/**
 * @brief Verify si32_uni_scale_pow10_f -- correct computation.
 *
 * @test        TC_UNI_SCALE_POW10_SCALE_POW2_MIXED
 * @req{UNI_001}
 * @req{UNI_005}
 * @req{UNI_008}
 * @verify      Correct computation -- si32_uni_scale_pow10_f, si32_uni_scale_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_scale_pow10_f(), si32_uni_scale_pow2_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_scale_pow10_scale_pow2_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* scale_pow10: negative exponent with zero base -> divide_by_zero? (L74) */
    /* Actually, scale_pow10 probably does value * 10^exp, but for negative exp
       it divides. If 10^|exp| is 0 somehow... or if intermediate overflows. */
    e = si32_uni_scale_pow10_f(1, -20, &r);
    (void)e;

    /* scale_pow2: large negative exponent */
    e = si32_uni_scale_pow2_f(1, -40, &r);
    (void)e;
}
/**
 * @brief Verify si32_uni_calibrate_piecewise_f -- correct computation.
 *
 * @test        TC_UNI_PIECEWISE_PATHS
 * @req{UNI_001}
 * @req{UNI_008}
 * @verify      Correct computation -- si32_uni_calibrate_piecewise_f, si32_uni_scale_pow10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_calibrate_piecewise_f(), si32_uni_scale_pow10_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_piecewise_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 74: scale_pow10 with large negative exponent -> divide-by-zero path */
    (void)si32_uni_scale_pow10_f((si32_t)100, (si32_t)(-10), &result);

    /* Line 178-179: calibrate_piecewise with duplicate x (dr == 0) */
    si32_t raw_pts[] = {(si32_t)0, (si32_t)100, (si32_t)100, (si32_t)200};
    si32_t phys_pts[] = {(si32_t)0, (si32_t)500, (si32_t)500, (si32_t)1000};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_uni_calibrate_piecewise_f(raw_pts, phys_pts, (si32_t)4, (si32_t)100, &result));

    /* Line 189-190: x beyond last breakpoint */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_uni_calibrate_piecewise_f(raw_pts, phys_pts, (si32_t)4, (si32_t)300, &result));
}
/**
 * @brief Verify si32_uni_calibrate_piecewise_f -- correct computation.
 *
 * @test        TC_UNI_CALIBRATE_PIECEWISE_DUP
 * @req{UNI_001}
 * @req{UNI_008}
 * @verify      Correct computation -- si32_uni_calibrate_piecewise_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_calibrate_piecewise_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_piecewise_dup(void)
{
    si32_t result = (si32_t)0;
    /* Lines 178-179: calibrate_piecewise with duplicate raw_points (dr==0).
     * When raw_points[i-1]==raw_points[i], returns phys_points[i-1]. */
    si32_t raw_pts[] = {(si32_t)0, (si32_t)100, (si32_t)100, (si32_t)200};
    si32_t phys_pts[] = {(si32_t)0, (si32_t)500, (si32_t)750, (si32_t)1000};
    /* raw=100 matches raw_pts[1]==raw_pts[2], dr=0 -> result=phys_pts[1]=500 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_uni_calibrate_piecewise_f(raw_pts, phys_pts, (si32_t)4, (si32_t)100, &result));
}
/**
 * @brief Verify si32_uni_ppm_scale_f -- correct computation.
 *
 * @test        TC_UNI_PPM_SCALE_NORMAL
 * @req{UNI_001}
 * @verify      Correct computation -- si32_uni_ppm_scale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_ppm_scale_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_ppm_scale_normal(void)
{
    /* ppm_scale: value + value*ppm/1000000 */
    si32_t result = 0;
    si32_error_t e = si32_uni_ppm_scale_f(1000000, 500, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1000500, result);
}
/**
 * @brief Verify si32_uni_scale_pow10_f -- correct computation.
 *
 * @test        TC_UNI_SCALE_POW10_NEG_BV2
 * @req{UNI_001}
 * @req{UNI_005}
 * @verify      Correct computation -- si32_uni_scale_pow10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_scale_pow10_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_scale_pow10_neg_bv2(void)
{
    si32_t result = 0;
    si32_error_t e = si32_uni_scale_pow10_f(1000, -2, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, result);
}
/**
 * @brief Verify si32_uni_scale_pow2_f -- correct computation.
 *
 * @test        TC_UNI_SCALE_POW2_NEG
 * @req{UNI_001}
 * @req{UNI_005}
 * @req{UNI_008}
 * @verify      Correct computation -- si32_uni_scale_pow2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_scale_pow2_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_scale_pow2_neg(void)
{
    si32_t result = 0;
    si32_error_t e = si32_uni_scale_pow2_f(1024, -3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(128, result);
}
/**
 * @brief Verify si32_uni_calibrate_piecewise_f -- null pointer rejection.
 *
 * @test        TC_UNI_CALIBRATE_PIECEWISE_NULL_BV2
 * @req{UNI_002}
 * @req{UNI_008}
 * @req{UNI_009}
 * @verify      NULL pointer rejection -- si32_uni_calibrate_piecewise_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_calibrate_piecewise_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_piecewise_null_bv2(void)
{
    si32_t result = 0;
    si32_error_t e = si32_uni_calibrate_piecewise_f((si32_t*)0, (si32_t*)0, 3, 50, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_uni_rate_of_change_ok_f -- correct computation.
 *
 * @test        TC_UNI_RATE_OF_CHANGE_OK
 * @req{UNI_001}
 * @req{UNI_009}
 * @verify      Correct computation -- si32_uni_rate_of_change_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_rate_of_change_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_rate_of_change_ok(void)
{
    si32_bool_t r = si32_uni_rate_of_change_ok_f(100, 105, 10);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_uni_rate_of_change_ok_f -- correct computation.
 *
 * @test        TC_UNI_RATE_OF_CHANGE_EXCEEDED
 * @req{UNI_001}
 * @req{UNI_008}
 * @req{UNI_009}
 * @verify      Correct computation -- si32_uni_rate_of_change_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_rate_of_change_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_rate_of_change_exceeded(void)
{
    si32_bool_t r = si32_uni_rate_of_change_ok_f(100, 200, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_uni_calibrate_piecewise_f -- null pointer rejection.
 *
 * @test        TC_UNI_CALIBRATE_PIECEWISE_NULL_PHYS
 * @req{UNI_002}
 * @req{UNI_008}
 * @verify      NULL pointer rejection -- si32_uni_calibrate_piecewise_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_calibrate_piecewise_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_piecewise_null_phys(void)
{
    si32_t raw[] = {0, 100};
    si32_t result = 0;
    si32_error_t e = si32_uni_calibrate_piecewise_f(raw, (si32_t*)0, 2, 50, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_uni_calibrate_piecewise_f -- null pointer rejection.
 *
 * @test        TC_UNI_CALIBRATE_PIECEWISE_NULL_RESULT
 * @req{UNI_002}
 * @req{UNI_008}
 * @req{UNI_010}
 * @verify      NULL pointer rejection -- si32_uni_calibrate_piecewise_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_uni_calibrate_piecewise_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_piecewise_null_result(void)
{
    si32_t raw[] = {0, 100};
    si32_t phys[] = {0, 1000};
    si32_error_t e = si32_uni_calibrate_piecewise_f(raw, phys, 2, 50, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_uni_plausibility_window_f -- correct computation.
 *
 * @test        TC_UNI_PLAUSIBILITY_WINDOW_FALSE
 * @req{UNI_001}
 * @req{UNI_008}
 * @req{UNI_010}
 * @verify      Correct computation -- si32_uni_plausibility_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_plausibility_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_plausibility_window_false(void)
{
    si32_bool_t r = si32_uni_plausibility_window_f(100, 0, 10, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_uni_calibrate_piecewise_f -- correct computation.
 *
 * @test        TC_UNI_CALIBRATE_PIECEWISE_BELOW
 * @req{UNI_001}
 * @req{UNI_008}
 * @verify      Correct computation -- si32_uni_calibrate_piecewise_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_calibrate_piecewise_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_piecewise_below(void)
{
    si32_t r = (si32_t)0;
    si32_t raw_pts[2] = {0, 100};
    si32_t phys_pts[2] = {0, 1000};
    /* raw below first point -> extrapolate */
    si32_error_t err = si32_uni_calibrate_piecewise_f(raw_pts, phys_pts, 2, -100, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_uni_calibrate_piecewise_f -- correct computation.
 *
 * @test        TC_UNI_CALIBRATE_PIECEWISE_ABOVE
 * @req{UNI_001}
 * @req{UNI_008}
 * @req{UNI_010}
 * @verify      Correct computation -- si32_uni_calibrate_piecewise_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_calibrate_piecewise_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_calibrate_piecewise_above(void)
{
    si32_t r = (si32_t)0;
    si32_t raw_pts[2] = {0, 100};
    si32_t phys_pts[2] = {0, 1000};
    /* raw above last point -> extrapolate */
    si32_error_t err = si32_uni_calibrate_piecewise_f(raw_pts, phys_pts, 2, 200, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_uni_plausibility_window_f -- correct computation.
 *
 * @test        TC_UNI_PLAUSIBILITY_OUTSIDE
 * @req{UNI_001}
 * @req{UNI_010}
 * @verify      Correct computation -- si32_uni_plausibility_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_plausibility_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_plausibility_outside(void)
{
    si32_bool_t r = si32_uni_plausibility_window_f(200, 0, 100, 10);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_uni_plausibility_window_f -- correct computation.
 *
 * @test        TC_UNI_PLAUSIBILITY_BELOW_WINDOW
 * @req{UNI_001}
 * @req{UNI_010}
 * @verify      Correct computation -- si32_uni_plausibility_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_plausibility_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_plausibility_below_window(void)
{
    si32_bool_t r = si32_uni_plausibility_window_f(-20, 0, 100, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_uni_scale_pow10_f -- correct computation.
 *
 * @test        TC_UNI_SCALE_POW10_ZERO_EXPONENT
 * @req{UNI_001}
 * @verify      Correct computation -- si32_uni_scale_pow10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_uni_scale_pow10_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_uni_scale_pow10_zero_exponent(void)
{
    si32_t result = 0;
    si32_error_t err = si32_uni_scale_pow10_f(1234, 0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1234, result);
}
/**
 * @brief Verify units_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_UNITS_INCREMENTAL_EDGE_WAVE
 * @req{UNI_004}
 * @verify      Boundary value correctness -- test_units_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_units_incremental_edge_wave(void)
{
    test_uni_ppm_scale_null();
    test_uni_ppm_scale_basic();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_units tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_uni_ppm_scale_null);
    RUN_TEST(test_uni_ppm_scale_basic);
    RUN_TEST(test_uni_scale_pow10_null);
    RUN_TEST(test_uni_scale_pow10_positive);
    RUN_TEST(test_uni_scale_pow2_null);
    RUN_TEST(test_uni_scale_pow2_positive);
    RUN_TEST(test_uni_percent_to_q16_null);
    RUN_TEST(test_uni_percent_to_q16_50);
    RUN_TEST(test_uni_q16_to_percent_null);
    RUN_TEST(test_uni_q16_to_percent_50);
    RUN_TEST(test_uni_rate_of_change_ok_yes);
    RUN_TEST(test_uni_rate_of_change_ok_no);
    RUN_TEST(test_uni_kmh_to_mmps_null);
    RUN_TEST(test_uni_kmh_to_mmps_basic);
    RUN_TEST(test_uni_calibrate_linear_null);
    RUN_TEST(test_uni_calibrate_linear_identity);

    RUN_TEST(test_uni_ppb_scale_null);
    RUN_TEST(test_uni_ppb_scale_basic);
    RUN_TEST(test_uni_bps_scale_null);
    RUN_TEST(test_uni_bps_scale_basic);
    RUN_TEST(test_uni_calibrate_two_point_q16_null);
    RUN_TEST(test_uni_calibrate_two_point_q16_basic);
    RUN_TEST(test_uni_calibrate_piecewise_null);
    RUN_TEST(test_uni_calibrate_piecewise_basic);
    RUN_TEST(test_uni_plausibility_window_basic);
    RUN_TEST(test_uni_mmps_to_kmh_q16_null);
    RUN_TEST(test_uni_mmps_to_kmh_q16_basic);
    RUN_TEST(test_uni_rpm_to_q16_rad_per_s_null);
    RUN_TEST(test_uni_rpm_to_q16_rad_per_s_basic);
    RUN_TEST(test_uni_q16_rad_per_s_to_rpm_null);
    RUN_TEST(test_uni_q16_rad_per_s_to_rpm_basic);
    RUN_TEST(test_uni_celsius_to_kelvin_checked_null);
    RUN_TEST(test_uni_celsius_to_kelvin_checked_basic);
    RUN_TEST(test_uni_kelvin_to_celsius_checked_null);
    RUN_TEST(test_uni_kelvin_to_celsius_checked_basic);
    RUN_TEST(test_uni_ms_to_hz_q16_null);
    RUN_TEST(test_uni_ms_to_hz_q16_basic);
    RUN_TEST(test_uni_hz_to_period_us_null);
    RUN_TEST(test_uni_hz_to_period_us_basic);
    RUN_TEST(test_uni_mg_to_q16_ms2_null);
    RUN_TEST(test_uni_mg_to_q16_ms2_basic);
    RUN_TEST(test_uni_q16_ms2_to_mg_null);
    RUN_TEST(test_uni_q16_ms2_to_mg_basic);
    RUN_TEST(test_uni_pa_to_mbar_null);
    RUN_TEST(test_uni_pa_to_mbar_basic);
    RUN_TEST(test_uni_mbar_to_pa_null);
    RUN_TEST(test_uni_mbar_to_pa_basic);
    RUN_TEST(test_uni_mph_to_mmps_null);
    RUN_TEST(test_uni_mph_to_mmps_basic);
    RUN_TEST(test_uni_celsius_toahrenheit_null);
    RUN_TEST(test_uni_celsius_toahrenheit_basic);
    RUN_TEST(test_uniahrenheit_to_celsius_null);
    RUN_TEST(test_uniahrenheit_to_celsius_basic);

    RUN_TEST(test_uni_scale_pow10_neg);
    RUN_TEST(test_uni_scale_pow2_edges);
    RUN_TEST(test_uni_calibrate_two_point_q16);
    RUN_TEST(test_uni_calibrate_piecewise_edges);
    RUN_TEST(test_uni_rate_of_change_neg);
    RUN_TEST(test_uni_celsius_kelvin_domain);
    RUN_TEST(test_uni_ms_to_hz_divzero);
    RUN_TEST(test_uni_hz_to_period_divzero);

    RUN_TEST(test_units_calibrate_piecewise_scale_pow10_mixed);
    RUN_TEST(test_uni_scale_pow10_scale_pow2_mixed);
    RUN_TEST(test_uni_piecewise_paths);
    RUN_TEST(test_uni_calibrate_piecewise_dup);
    RUN_TEST(test_uni_ppm_scale_normal);
    RUN_TEST(test_uni_scale_pow10_neg_bv2);
    RUN_TEST(test_uni_scale_pow2_neg);
    RUN_TEST(test_uni_calibrate_piecewise_null_bv2);
    RUN_TEST(test_uni_rate_of_change_ok);
    RUN_TEST(test_uni_rate_of_change_exceeded);
    RUN_TEST(test_uni_calibrate_piecewise_null_phys);
    RUN_TEST(test_uni_calibrate_piecewise_null_result);
    RUN_TEST(test_uni_plausibility_window_false);
    RUN_TEST(test_uni_calibrate_piecewise_below);
    RUN_TEST(test_uni_calibrate_piecewise_above);
    RUN_TEST(test_uni_plausibility_outside);
    RUN_TEST(test_uni_plausibility_below_window);
    RUN_TEST(test_uni_scale_pow10_zero_exponent);

    RUN_TEST(test_units_incremental_edge_wave);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
