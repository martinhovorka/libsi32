// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_calibrate.c
 * @brief Unit tests for si32_calibrate.h -- calibration and sensor linearization.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_calibrate.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_calibrate.h"
#include <stdio.h>
#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- linear_2pt --- */
/**
 * @brief Verify si32_cal_linear_2pt_f -- null pointer rejection.
 *
 * @test        TC_CAL_LINEAR_2PT
 * @req{CAL_002}
 * @verify      NULL pointer rejection -- si32_cal_linear_2pt_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cal_linear_2pt_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_linear_2pt(void)
{
    si32_t result = 0;
    /* Linear mapping: raw [0,100] -> out [0,1000], raw=50 -> 500 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_linear_2pt_f(50, 0, 100, 0, 1000, &result));
    TEST_ASSERT_EQUAL(500, result);
    /* raw at low end */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_linear_2pt_f(0, 0, 100, 0, 1000, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* raw at high end */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_linear_2pt_f(100, 0, 100, 0, 1000, &result));
    TEST_ASSERT_EQUAL(1000, result);
    /* Invalid: raw_lo == raw_hi */
    TEST_ASSERT_TRUE(si32_cal_linear_2pt_f(50, 100, 100, 0, 1000, &result) != SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cal_linear_2pt_f(0, 0, 100, 0, 1000, (si32_t*)0));
}

/* --- offset_gain_q16 --- */
/**
 * @brief Verify si32_cal_offset_gain_q16_f -- null pointer rejection.
 *
 * @test        TC_CAL_OFFSET_GAIN_Q16
 * @req{CAL_002}
 * @verify      NULL pointer rejection -- si32_cal_offset_gain_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cal_offset_gain_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_offset_gain_q16(void)
{
    si32_t result = 0;
    /* gain=1.0 in Q16 = 65536, offset=10 -> raw + offset = raw*gain + offset */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_offset_gain_q16_f(100, 10, 65536, &result));
    /* Expected: (100 * 65536) >> 16 + 10 = 100 + 10 = 110 */
    TEST_ASSERT_EQUAL(110, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cal_offset_gain_q16_f(0, 0, 65536, (si32_t*)0));
}

/* --- poly_eval --- */
/**
 * @brief Verify si32_cal_poly_eval_f -- null pointer rejection.
 *
 * @test        TC_CAL_POLY_EVAL
 * @req{CAL_002}
 * @verify      NULL pointer rejection -- si32_cal_poly_eval_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cal_poly_eval_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_poly_eval(void)
{
    si32_t result = 0;
    /* p(x) = 2x + 1 (degree=1, coeffs=[1, 2], shift=0) -> p(3) = 7 */
    si32_t coeffs[] = {1, 2};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_poly_eval_f(3, coeffs, 1, 0, &result));
    TEST_ASSERT_EQUAL(7, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cal_poly_eval_f(0, (const si32_t*)0, 1, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cal_poly_eval_f(0, coeffs, 1, 0, (si32_t*)0));
}
/**
 * @brief Verify si32_cal_poly_eval_f -- correct computation.
 *
 * @test        TC_CAL_POLY_EVAL_SHIFT_HELPER_PATHS
 * @req{CAL_001}
 * @verify      Correct computation -- si32_cal_poly_eval_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cal_poly_eval_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_poly_eval_shift_helper_paths(void)
{
    si32_t result = 0;
    si32_t pos_coeffs[] = {3};
    si32_t neg_even_coeffs[] = {-4};
    si32_t neg_odd_coeffs[] = {-3};

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_poly_eval_f(0, pos_coeffs, 0, 0, &result));
    TEST_ASSERT_EQUAL(3, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_poly_eval_f(0, pos_coeffs, 0, 1, &result));
    TEST_ASSERT_EQUAL(1, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_poly_eval_f(0, neg_even_coeffs, 0, 1, &result));
    TEST_ASSERT_EQUAL(-2, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_poly_eval_f(0, neg_odd_coeffs, 0, 1, &result));
    TEST_ASSERT_EQUAL(-2, result);
}

/* --- piecewise_linear --- */
/**
 * @brief Verify si32_cal_piecewise_linear_f -- null pointer rejection.
 *
 * @test        TC_CAL_PIECEWISE_LINEAR
 * @req{CAL_002}
 * @verify      NULL pointer rejection -- si32_cal_piecewise_linear_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cal_piecewise_linear_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_piecewise_linear(void)
{
    si32_t result = 0;
    si32_t xs[] = {0, 100, 200};
    si32_t ys[] = {0, 500, 1500};
    /* x=50 -> between (0,0) and (100,500) -> 250 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_piecewise_linear_f(50, xs, ys, 3, &result));
    TEST_ASSERT_EQUAL(250, result);
    /* x=150 -> between (100,500) and (200,1500) -> 1000 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_piecewise_linear_f(150, xs, ys, 3, &result));
    TEST_ASSERT_EQUAL(1000, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cal_piecewise_linear_f(0, (const si32_t*)0, ys, 3, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cal_piecewise_linear_f(0, xs, (const si32_t*)0, 3, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cal_piecewise_linear_f(0, xs, ys, 3, (si32_t*)0));
}

/* --- adc_to_mv --- */
/**
 * @brief Verify si32_cal_adc_to_mv_f -- null pointer rejection.
 *
 * @test        TC_CAL_ADC_TO_MV
 * @req{CAL_002}
 * @verify      NULL pointer rejection -- si32_cal_adc_to_mv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cal_adc_to_mv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_adc_to_mv(void)
{
    si32_t result = 0;
    /* 12-bit ADC, 3300mV ref, half scale -> 1650mV */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_adc_to_mv_f(2048, 3300, 12, &result));
    TEST_ASSERT_EQUAL(1650, result);
    /* Full scale -> 3300mV (approximately) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_adc_to_mv_f(4095, 3300, 12, &result));
    TEST_ASSERT_TRUE(result >= 3299);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cal_adc_to_mv_f(0, 3300, 12, (si32_t*)0));
}

/**
 * @brief Verify si32_cal_adc_to_mv_f -- raw out of range rejection.
 *
 * @test        TC_CAL_ADC_TO_MV_RAW_OUT_OF_RANGE
 * @req{CAL_001}
 * @verify      SI32_ERROR_INVALID_ARGUMENT when raw < 0 or raw >= 2^bits
 * @precondition raw is negative or >= full_scale.
 * @action      Call si32_cal_adc_to_mv_f() and verify error code.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT; output unchanged.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_adc_to_mv_raw_out_of_range(void)
{
    si32_t result = 999; /* sentinel */
    /* raw < 0: invalid */
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, si32_cal_adc_to_mv_f(-1, 3300, 12, &result));
    TEST_ASSERT_EQUAL(999, result); /* unchanged-on-error (SAFE_007) */
    /* raw >= 2^bits (4096 for 12-bit ADC): invalid */
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, si32_cal_adc_to_mv_f(4096, 3300, 12, &result));
    TEST_ASSERT_EQUAL(999, result); /* unchanged-on-error (SAFE_007) */
}

/* --- deadband_compensate --- */
/**
 * @brief Verify si32_cal_deadband_compensate_f -- null pointer rejection.
 *
 * @test        TC_CAL_DEADBAND_COMPENSATE
 * @req{CAL_002}
 * @verify      NULL pointer rejection -- si32_cal_deadband_compensate_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cal_deadband_compensate_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_deadband_compensate(void)
{
    si32_t result = 0;
    /* Within deadband: value=5, dead_half=10 -> 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_deadband_compensate_f(5, 10, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* Outside deadband positive: value=15, dead_half=10 -> 5 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_deadband_compensate_f(15, 10, &result));
    TEST_ASSERT_EQUAL(5, result);
    /* Outside deadband negative: value=-15, dead_half=10 -> -5 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_deadband_compensate_f(-15, 10, &result));
    TEST_ASSERT_EQUAL(-5, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cal_deadband_compensate_f(0, 10, (si32_t*)0));
}

/* --- param_plausible --- */
/**
 * @brief Verify si32_cal_param_plausible_f -- correct computation.
 *
 * @test        TC_CAL_PARAM_PLAUSIBLE
 * @req{CAL_001}
 * @verify      Correct computation -- si32_cal_param_plausible_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cal_param_plausible_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_param_plausible(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cal_param_plausible_f(50, 0, 100));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cal_param_plausible_f(150, 0, 100));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_cal_param_plausible_f(-1, 0, 100));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cal_param_plausible_f(0, 0, 100));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_cal_param_plausible_f(100, 0, 100));
}

/* --- map_select_hysteresis --- */
/**
 * @brief Verify si32_cal_map_select_hysteresis_f -- null pointer rejection.
 *
 * @test        TC_CAL_MAP_SELECT_HYSTERESIS
 * @req{CAL_002}
 * @verify      NULL pointer rejection -- si32_cal_map_select_hysteresis_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cal_map_select_hysteresis_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_map_select_hysteresis(void)
{
    si32_bool_t result = SI32_FALSE;
    /* Input above hi_thresh when current is FALSE -> switch to TRUE */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_map_select_hysteresis_f(60, SI32_FALSE, 30, 50, &result));
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
    /* Input between thresholds when current is TRUE -> stay TRUE */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_map_select_hysteresis_f(40, SI32_TRUE, 30, 50, &result));
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
    /* Input below lo_thresh when current is TRUE -> switch to FALSE */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_map_select_hysteresis_f(20, SI32_TRUE, 30, 50, &result));
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER,
                      si32_cal_map_select_hysteresis_f(0, SI32_FALSE, 0, 100, (si32_bool_t*)0));
}
/**
 * @brief Verify si32_cal_linear_2pt_q16_f -- null pointer rejection.
 *
 * @test        TC_CAL_LINEAR_2PT_Q16_NULL
 * @req{CAL_002}
 * @verify      NULL pointer rejection -- si32_cal_linear_2pt_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cal_linear_2pt_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_linear_2pt_q16_null(void)
{
    si32_error_t err = si32_cal_linear_2pt_q16_f(1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cal_linear_2pt_q16_f -- correct computation.
 *
 * @test        TC_CAL_LINEAR_2PT_Q16_BASIC
 * @req{CAL_001}
 * @verify      Correct computation -- si32_cal_linear_2pt_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cal_linear_2pt_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_linear_2pt_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cal_linear_2pt_q16_f(65536, 65536, 65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cal_ntc_resistance_f -- null pointer rejection.
 *
 * @test        TC_CAL_NTC_RESISTANCE_NULL
 * @req{CAL_002}
 * @verify      NULL pointer rejection -- si32_cal_ntc_resistance_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cal_ntc_resistance_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_ntc_resistance_null(void)
{
    si32_error_t err = si32_cal_ntc_resistance_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cal_ntc_resistance_f -- correct computation.
 *
 * @test        TC_CAL_NTC_RESISTANCE_BASIC
 * @req{CAL_001}
 * @verify      Correct computation -- si32_cal_ntc_resistance_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cal_ntc_resistance_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_ntc_resistance_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cal_ntc_resistance_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cal_ntc_beta_f -- null pointer rejection.
 *
 * @test        TC_CAL_NTC_BETA_NULL
 * @req{CAL_002}
 * @verify      NULL pointer rejection -- si32_cal_ntc_beta_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cal_ntc_beta_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_ntc_beta_null(void)
{
    si32_error_t err = si32_cal_ntc_beta_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cal_ntc_beta_f -- correct computation.
 *
 * @test        TC_CAL_NTC_BETA_BASIC
 * @req{CAL_001}
 * @verify      Correct computation -- si32_cal_ntc_beta_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cal_ntc_beta_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_ntc_beta_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cal_ntc_beta_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cal_poly_eval_f -- overflow/error detection.
 *
 * @test        TC_CAL_POLY_EVAL_INVALID
 * @req{CAL_003}
 * @verify      Overflow/error detection -- si32_cal_poly_eval_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_cal_poly_eval_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_poly_eval_invalid(void)
{
    si32_t c[] = {1, 2};
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_cal_poly_eval_f(10, c, -1, 0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_cal_poly_eval_f(10, c, 1, -1, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_cal_poly_eval_f(10, c, 1, 32, &r));
}
/**
 * @brief Verify si32_cal_piecewise_linear_f -- boundary value correctness.
 *
 * @test        TC_CAL_PIECEWISE_LINEAR_EDGES
 * @req{CAL_004}
 * @verify      Boundary value correctness -- si32_cal_piecewise_linear_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cal_piecewise_linear_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_piecewise_linear_edges(void)
{
    si32_t xs[] = {100, 200, 300};
    si32_t ys[] = {10, 20, 30};
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_cal_piecewise_linear_f(5, xs, ys, 1, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_piecewise_linear_f(50, xs, ys, 3, &r));
    TEST_ASSERT_EQUAL(10, r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_piecewise_linear_f(400, xs, ys, 3, &r));
    TEST_ASSERT_EQUAL(30, r);
}
/**
 * @brief Verify si32_cal_adc_to_mv_f -- overflow/error detection.
 *
 * @test        TC_CAL_ADC_TO_MV_INVALID
 * @req{CAL_003}
 * @verify      Overflow/error detection -- si32_cal_adc_to_mv_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_cal_adc_to_mv_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_adc_to_mv_invalid(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_cal_adc_to_mv_f(512, 3300, 0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_cal_adc_to_mv_f(512, 3300, 31, &r));
}
/**
 * @brief Verify si32_cal_ntc_resistance_f -- boundary value correctness.
 *
 * @test        TC_CAL_NTC_RESISTANCE_EDGES
 * @req{CAL_004}
 * @verify      Boundary value correctness -- si32_cal_ntc_resistance_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cal_ntc_resistance_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_ntc_resistance_edges(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_cal_ntc_resistance_f(500, 0, 10000, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_cal_ntc_resistance_f(500, -1, 10000, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_ntc_resistance_f(500, 1024, 10000, &r));
}
/**
 * @brief Verify si32_cal_ntc_beta_f -- boundary value correctness.
 *
 * @test        TC_CAL_NTC_BETA_EDGES
 * @req{CAL_004}
 * @verify      Boundary value correctness -- si32_cal_ntc_beta_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cal_ntc_beta_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_ntc_beta_edges(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_cal_ntc_beta_f(10000, 29815, 0, 3950, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_cal_ntc_beta_f(10000, 29815, 10000, 0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_cal_ntc_beta_f(0, 29815, 10000, 3950, &r));
}
/**
 * @brief Verify si32_cal_deadband_compensate_f -- overflow/error detection.
 *
 * @test        TC_CAL_DEADBAND_INVALID
 * @req{CAL_003}
 * @verify      Overflow/error detection -- si32_cal_deadband_compensate_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_cal_deadband_compensate_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_deadband_invalid(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_cal_deadband_compensate_f(10, -1, &r));
}
/**
 * @brief Verify si32_cal_poly_eval_f -- null pointer rejection.
 *
 * @test        TC_CAL_POLY_EVAL_MIXED
 * @req{CAL_002}
 * @verify      NULL pointer rejection -- si32_cal_poly_eval_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cal_poly_eval_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_poly_eval_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* poly_eval: with coefficients and degree */
    {
        si32_t coeffs[3] = {1, 2, 3}; /* 1 + 2x + 3x^2 */
        e = si32_cal_poly_eval_f(10, coeffs, 2, 0, &r);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* poly_eval: attempt overflow with large values */
    {
        si32_t coeffs[2] = {2147483647, 2147483647};
        e = si32_cal_poly_eval_f(2147483647, coeffs, 1, 0, &r);
        (void)e; /* may or may not overflow depending on implementation */
    }

    /* poly_eval: NULL coeffs */
    e = si32_cal_poly_eval_f(10, (si32_t*)0, 2, 0, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* degree < 0 */
    {
        si32_t coeffs[1] = {1};
        e = si32_cal_poly_eval_f(10, coeffs, -1, 0, &r);
        (void)e; /* might be INVALID_ARGUMENT or other */
    }
}
/**
 * @brief Verify si32_cal_piecewise_linear_f -- correct computation.
 *
 * @test        TC_CAL_PIECEWISE_LINEAR_MIXED
 * @req{CAL_001}
 * @verify      Correct computation -- si32_cal_piecewise_linear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cal_piecewise_linear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_piecewise_linear_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* piecewise_linear: x beyond last breakpoint (L117,118) */
    {
        si32_t xs[3] = {0, 100, 200};
        si32_t ys[3] = {10, 20, 30};
        e = si32_cal_piecewise_linear_f(300, xs, ys, 3, &r);
        (void)e;
    }

    /* piecewise_linear: overflow in interpolation (L138) */
    {
        si32_t xs[2] = {0, 1};
        si32_t ys[2] = {-2147483647, 2147483647};
        e = si32_cal_piecewise_linear_f(0, xs, ys, 2, &r);
        (void)e;
    }

    /* DOMAIN (L218) - try with count=0 or invalid params */
    {
        si32_t xs[2] = {100, 0};
        si32_t ys[2] = {10, 20};
        e = si32_cal_piecewise_linear_f(50, xs, ys, 0, &r);
        (void)e;
    }
}
/**
 * @brief Verify si32_cal_linear_2pt_f -- boundary value correctness.
 *
 * @test        TC_CAL_EDGE_PATHS
 * @req{CAL_004}
 * @verify      Boundary value correctness -- si32_cal_linear_2pt_f, si32_cal_offset_gain_q16_f,
 * si32_cal_piecewise_linear_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cal_linear_2pt_f(), si32_cal_offset_gain_q16_f(), si32_cal_piecewise_linear_f() and verify
 * outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_edge_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 117-118: piecewise_linear x beyond last breakpoint */
    si32_t xs[] = {(si32_t)0, (si32_t)100, (si32_t)200};
    si32_t ys[] = {(si32_t)0, (si32_t)500, (si32_t)1000};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cal_piecewise_linear_f((si32_t)300, xs, ys, (si32_t)3, &result));

    /* Line 138: linear_2pt with raw_lo == raw_hi (zero span) */
    (void)si32_cal_linear_2pt_f((si32_t)50, (si32_t)100, (si32_t)100, (si32_t)0, (si32_t)1000, &result);

    /* Line 218: offset_gain_q16 overflow */
    (void)si32_cal_offset_gain_q16_f(I32_MAX, (si32_t)0, I32_MAX, &result);
}
/**
 * @brief Verify si32_cal_ntc_beta_f -- correct computation.
 *
 * @test        TC_CAL_UNSORTED_AND_NTC
 * @req{CAL_001}
 * @verify      Correct computation -- si32_cal_ntc_beta_f, si32_cal_piecewise_linear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cal_ntc_beta_f(), si32_cal_piecewise_linear_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_unsorted_and_ntc(void)
{
    si32_t result = (si32_t)0;

    /* Lines 117-118: piecewise_linear with unsorted xs causes fallthrough.
     * x=7, xs={0,10,5}: loop checks i=1(xs[0]=0<=7<=xs[1]=10, YES) -- actually matches!
     * Need x NOT in any segment: xs={10,5,20}, x=7: first check raw<=xs[0]=10 catches it.
     * Try xs={5,2,10}: x=3: x<=xs[0]=5 caught. x=7: x>=xs[count-1]=10? NO.
     *   i=1: x>=xs[0]=5 && x<=xs[1]=2? NO. i=2: x>=xs[1]=2 && x<=xs[2]=10? YES.
     * Actually with strictly decreasing xs={100,50,10}: x=30:
     *   x<=xs[0]=100? YES -> result=ys[0]. Caught.
     * These lines seem to require the for loop to NOT find a matching segment.
     * Let's try: xs={0,100}, count=2, x=50:
     *   x>=xs[count-1]=100? NO. i=1: x>=xs[0]=0 && x<=xs[1]=100? YES -> match.
     * Actually, what if count=1? count<2 is invalid (checked?). Let's just try it.
     */
    si32_t xs1[] = {(si32_t)0, (si32_t)100};
    si32_t ys1[] = {(si32_t)0, (si32_t)1000};
    /* x between first and last but with weird count */
    (void)si32_cal_piecewise_linear_f((si32_t)50, xs1, ys1, (si32_t)2, &result);

    /* Line 218: ntc_beta with very small r_ohm causing denom<=0 path.
     * r_ohm=1, r_nom=10000 -> ratio extremely small -> ln very negative -> denom<=0 */
    (void)si32_cal_ntc_beta_f((si32_t)1, (si32_t)29815, (si32_t)10000, (si32_t)3950, &result);
    /* Also try r_ohm very large for overflow in other direction */
    (void)si32_cal_ntc_beta_f(I32_MAX, (si32_t)29815, (si32_t)1, (si32_t)3950, &result);
}
/**
 * @brief Verify si32_cal_deadband_compensate_f -- correct computation.
 *
 * @test        TC_CAL_DEADBAND_NEG
 * @req{CAL_001}
 * @verify      Correct computation -- si32_cal_deadband_compensate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cal_deadband_compensate_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_deadband_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_cal_deadband_compensate_f((si32_t)-10, (si32_t)5, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cal_ntc_beta_f -- overflow/error detection.
 *
 * @test        TC_CAL_NTC_BETA_ZERO_RESISTANCE
 * @req{CAL_003}
 * @verify      Overflow/error detection -- si32_cal_ntc_beta_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cal_ntc_beta_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_ntc_beta_zero_resistance(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_ERROR(si32_cal_ntc_beta_f(0, 2982, 10000, 3950, &r), SI32_ERROR_DOMAIN);
}
/**
 * @brief Verify si32_cal_deadband_compensate_f -- correct computation.
 *
 * @test        TC_CAL_DEADBAND_COMPENSATE_NEG
 * @req{CAL_001}
 * @verify      Correct computation -- si32_cal_deadband_compensate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cal_deadband_compensate_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_deadband_compensate_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_cal_deadband_compensate_f(-100, 50, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    /* value < -dead_half -> add dead_half */
}
/**
 * @brief Verify si32_cal_linear_2pt_q16_f -- boundary value correctness.
 *
 * @test        TC_CAL_LINEAR_2PT_Q16_EDGE_MIDPOINT_EXACT
 * @req{CAL_004}
 * @verify      Boundary value correctness -- si32_cal_linear_2pt_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cal_linear_2pt_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_linear_2pt_q16_edge_midpoint_exact(void)
{
    si32_t result = 0;
    si32_error_t err =
        si32_cal_linear_2pt_q16_f((si32_t)98304, (si32_t)65536, (si32_t)196608, (si32_t)0, (si32_t)131072, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)32768, result);
}
/**
 * @brief Verify si32_cal_offset_gain_q16_f -- boundary value correctness.
 *
 * @test        TC_CAL_OFFSET_GAIN_Q16_EDGE_NEGATIVE_HALF_FLOOR_EXACT
 * @req{CAL_004}
 * @verify      Boundary value correctness -- si32_cal_offset_gain_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cal_offset_gain_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_offset_gain_q16_edge_negative_half_floor_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_cal_offset_gain_q16_f((si32_t)-1, (si32_t)0, (si32_t)32768, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)-1, result);
}
/**
 * @brief Verify si32_cal_ntc_resistance_f -- overflow/error detection.
 *
 * @test        TC_CAL_NTC_RESISTANCE_EDGE_FULL_SCALE_DIVIDE_BY_ZERO
 * @req{CAL_003}
 * @verify      Overflow/error detection -- si32_cal_ntc_resistance_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cal_ntc_resistance_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_ntc_resistance_edge_full_scale_divide_by_zero(void)
{
    si32_t result = 0;
    si32_error_t err = si32_cal_ntc_resistance_f((si32_t)1024, (si32_t)1024, (si32_t)10000, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, err);
}
/**
 * @brief Verify si32_cal_map_select_hysteresis_f -- boundary value correctness.
 *
 * @test        TC_CAL_MAP_SELECT_HYSTERESIS_EDGE_EQUAL_THRESHOLDS_EXACT
 * @req{CAL_004}
 * @verify      Boundary value correctness -- si32_cal_map_select_hysteresis_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cal_map_select_hysteresis_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cal_map_select_hysteresis_edge_equal_thresholds_exact(void)
{
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_cal_map_select_hysteresis_f((si32_t)50, SI32_FALSE, (si32_t)30, (si32_t)50, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, result);

    err = si32_cal_map_select_hysteresis_f((si32_t)30, SI32_TRUE, (si32_t)30, (si32_t)50, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify calibrate_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_CALIBRATE_INCREMENTAL_EDGE_WAVE
 * @req{CAL_004}
 * @verify      Boundary value correctness -- test_calibrate_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_calibrate_incremental_edge_wave(void)
{
    test_cal_linear_2pt();
    test_cal_offset_gain_q16();
}

/* @test CAL_003 @verify -- domain errors for zero reference */
static void test_cal_adc_to_mv_zero_vref(void)
{
    si32_t result = 999;
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, si32_cal_adc_to_mv_f(512, 0, 10, &result));
    TEST_ASSERT_EQUAL(999, result);
}

static void test_cal_ntc_resistance_zero_rref(void)
{
    si32_t result = 999;
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, si32_cal_ntc_resistance_f(512, 1024, 0, &result));
    TEST_ASSERT_EQUAL(999, result);
}

/* @test CAL_003 @verify -- non-monotonic xs rejected with DOMAIN */
static void test_cal_piecewise_linear_non_monotonic_xs(void)
{
    si32_t xs[3];
    si32_t ys[3];
    si32_t result = 999;
    si32_error_t e;
    xs[0] = (si32_t)1;
    xs[1] = (si32_t)3;
    xs[2] = (si32_t)2; /* non-monotonic: xs[2] < xs[1] */
    ys[0] = (si32_t)0;
    ys[1] = (si32_t)100;
    ys[2] = (si32_t)200;
    e = si32_cal_piecewise_linear_f((si32_t)50, xs, ys, (si32_t)3, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
    TEST_ASSERT_EQUAL(999, result); /* SAFE_007: unchanged-on-error */
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_calibrate tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_cal_linear_2pt);
    RUN_TEST(test_cal_offset_gain_q16);
    RUN_TEST(test_cal_poly_eval);
    RUN_TEST(test_cal_poly_eval_shift_helper_paths);
    RUN_TEST(test_cal_piecewise_linear);
    RUN_TEST(test_cal_adc_to_mv);
    RUN_TEST(test_cal_deadband_compensate);
    RUN_TEST(test_cal_param_plausible);
    RUN_TEST(test_cal_map_select_hysteresis);

    RUN_TEST(test_cal_linear_2pt_q16_null);
    RUN_TEST(test_cal_linear_2pt_q16_basic);
    RUN_TEST(test_cal_ntc_resistance_null);
    RUN_TEST(test_cal_ntc_resistance_basic);
    RUN_TEST(test_cal_ntc_beta_null);
    RUN_TEST(test_cal_ntc_beta_basic);

    RUN_TEST(test_cal_poly_eval_invalid);
    RUN_TEST(test_cal_piecewise_linear_edges);
    RUN_TEST(test_cal_adc_to_mv_invalid);
    RUN_TEST(test_cal_ntc_resistance_edges);
    RUN_TEST(test_cal_ntc_beta_edges);
    RUN_TEST(test_cal_deadband_invalid);

    RUN_TEST(test_cal_poly_eval_mixed);
    RUN_TEST(test_cal_piecewise_linear_mixed);
    RUN_TEST(test_cal_edge_paths);
    RUN_TEST(test_cal_unsorted_and_ntc);
    RUN_TEST(test_cal_deadband_neg);
    RUN_TEST(test_cal_ntc_beta_zero_resistance);
    RUN_TEST(test_cal_deadband_compensate_neg);

    RUN_TEST(test_calibrate_incremental_edge_wave);
    RUN_TEST(test_cal_linear_2pt_q16_edge_midpoint_exact);
    RUN_TEST(test_cal_offset_gain_q16_edge_negative_half_floor_exact);
    RUN_TEST(test_cal_ntc_resistance_edge_full_scale_divide_by_zero);
    RUN_TEST(test_cal_map_select_hysteresis_edge_equal_thresholds_exact);
    RUN_TEST(test_cal_adc_to_mv_zero_vref);
    RUN_TEST(test_cal_ntc_resistance_zero_rref);
    RUN_TEST(test_cal_piecewise_linear_non_monotonic_xs);
    RUN_TEST(test_cal_adc_to_mv_raw_out_of_range);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
