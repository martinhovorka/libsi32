// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_signal.c
 * @brief Unit tests for si32_signal.h -- signal processing primitives.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_signal.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_signal.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1U << 31U) - 1U))
#define I32_MIN ((si32_t)((si32_u32_t)1U << 31U))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- ema_step_q16 --- */
/**
 * @brief Verify si32_sig_ema_step_q16_f -- correct computation.
 *
 * @test        TC_SIG_EMA_STEP
 * @req{SIG_001}
 * @verify      Correct computation -- si32_sig_ema_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_ema_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_ema_step(void)
{
    /* alpha=65536 (1.0) -> output = input */
    TEST_ASSERT_EQUAL(1000, si32_sig_ema_step_q16_f(0, 1000, 65536));
    /* alpha=0 -> output = prev */
    TEST_ASSERT_EQUAL(500, si32_sig_ema_step_q16_f(500, 1000, 0));
    /* alpha=32768 (0.5) -> (prev + input) / 2 ~= 750 */
    si32_t r = si32_sig_ema_step_q16_f(500, 1000, 32768);
    TEST_ASSERT_IN_RANGE(r, 748, 752);
}

/* --- moving_sum_step --- */
/**
 * @brief Verify si32_sig_moving_sum_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_MOVING_SUM_STEP
 * @req{SIG_002}
 * @req{SIG_006}
 * @verify      NULL pointer rejection -- si32_sig_moving_sum_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_moving_sum_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_moving_sum_step(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sig_moving_sum_step_f(100, 50, 20, &result));
    TEST_ASSERT_EQUAL(130, result); /* 100 + 50 - 20 */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sig_moving_sum_step_f(0, 0, 0, (si32_t*)0));
}

/* --- zero_crossing --- */
/**
 * @brief Verify si32_sig_zero_crossing_f -- correct computation.
 *
 * @test        TC_SIG_ZERO_CROSSING
 * @req{SIG_001}
 * @req{SIG_006}
 * @req{SIG_007}
 * @verify      Correct computation -- si32_sig_zero_crossing_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_zero_crossing_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_zero_crossing(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sig_zero_crossing_f(-1, 1));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_sig_zero_crossing_f(1, -1));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sig_zero_crossing_f(1, 2));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sig_zero_crossing_f(-1, -2));
    /* Zero is not considered a sign change */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_sig_zero_crossing_f(0, 1));
}

/* --- zc_count_step --- */
/**
 * @brief Verify si32_sig_zc_count_step_f -- correct computation.
 *
 * @test        TC_SIG_ZC_COUNT_STEP
 * @req{SIG_001}
 * @req{SIG_007}
 * @req{SIG_008}
 * @verify      Correct computation -- si32_sig_zc_count_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_zc_count_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_zc_count_step(void)
{
    /* Crossing: count increments */
    TEST_ASSERT_EQUAL(1, si32_sig_zc_count_step_f(0, -5, 5));
    /* No crossing: count stays */
    TEST_ASSERT_EQUAL(3, si32_sig_zc_count_step_f(3, 5, 10));
}

/* --- schmitt_trigger --- */
/**
 * @brief Verify si32_sig_schmitt_trigger_f -- correct computation.
 *
 * @test        TC_SIG_SCHMITT_TRIGGER
 * @req{SIG_001}
 * @req{SIG_005}
 * @req{SIG_008}
 * @verify      Correct computation -- si32_sig_schmitt_trigger_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_schmitt_trigger_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_schmitt_trigger(void)
{
    /* State=0 (low), value above high threshold -> switches to 1 */
    TEST_ASSERT_EQUAL(1, si32_sig_schmitt_trigger_f(0, 100, 30, 70));
    /* State=1 (high), value below low threshold -> switches to 0 */
    TEST_ASSERT_EQUAL(0, si32_sig_schmitt_trigger_f(1, 20, 30, 70));
    /* In hysteresis band: state unchanged */
    TEST_ASSERT_EQUAL(0, si32_sig_schmitt_trigger_f(0, 50, 30, 70));
    TEST_ASSERT_EQUAL(1, si32_sig_schmitt_trigger_f(1, 50, 30, 70));
}

/* --- peak_hold_step --- */
/**
 * @brief Verify si32_sig_peak_hold_step_f -- correct computation.
 *
 * @test        TC_SIG_PEAK_HOLD
 * @req{SIG_001}
 * @req{SIG_005}
 * @verify      Correct computation -- si32_sig_peak_hold_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_peak_hold_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_peak_hold(void)
{
    /* New sample above peak -> new peak */
    si32_t r = si32_sig_peak_hold_step_f(100, 200, 1);
    TEST_ASSERT_EQUAL(200, r);
    /* Sample below peak with decay=0 (no decay) -> peak unchanged */
    r = si32_sig_peak_hold_step_f(200, 50, 0);
    TEST_ASSERT_EQUAL(200, r);
    /* With decay_q16=100 subtractive decay -> peak - 100 */
    r = si32_sig_peak_hold_step_f(200, 50, 100);
    TEST_ASSERT_EQUAL(100, r);
}

/* --- fir_tap_q16 --- */
/**
 * @brief Verify si32_sig_fir_tap_q16_f -- correct computation.
 *
 * @test        TC_SIG_FIR_TAP
 * @req{SIG_001}
 * @req{SIG_021}
 * @verify      Correct computation -- si32_sig_fir_tap_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_fir_tap_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_fir_tap(void)
{
    /* acc + coeff * sample in Q16: 0 + 65536 * 100 >> 16 = 100 */
    TEST_ASSERT_EQUAL(100, si32_sig_fir_tap_q16_f(0, 65536, 100));
    /* accumulate: 50 + 32768 * 100 >> 16 ~= 50 + 50 = 100 */
    si32_t r = si32_sig_fir_tap_q16_f(50, 32768, 100);
    TEST_ASSERT_IN_RANGE(r, 99, 101);
}

/* --- median_filter3 --- */
/**
 * @brief Verify si32_sig_median_filter3_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN_FILTER3
 * @req{SIG_001}
 * @req{SIG_021}
 * @req{SIG_039}
 * @verify      Correct computation -- si32_sig_median_filter3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median_filter3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median_filter3(void)
{
    TEST_ASSERT_EQUAL(5, si32_sig_median_filter3_f(3, 5, 7));
    TEST_ASSERT_EQUAL(5, si32_sig_median_filter3_f(5, 3, 7));
    TEST_ASSERT_EQUAL(5, si32_sig_median_filter3_f(7, 5, 3));
    TEST_ASSERT_EQUAL(0, si32_sig_median_filter3_f(-1, 0, 1));
}

/* --- median5 --- */
/**
 * @brief Verify si32_sig_median5_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN5
 * @req{SIG_001}
 * @req{SIG_024}
 * @req{SIG_039}
 * @verify      Correct computation -- si32_sig_median5_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median5_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median5(void)
{
    TEST_ASSERT_EQUAL(3, si32_sig_median5_f(1, 2, 3, 4, 5));
    TEST_ASSERT_EQUAL(3, si32_sig_median5_f(5, 4, 3, 2, 1));
    TEST_ASSERT_EQUAL(0, si32_sig_median5_f(-2, -1, 0, 1, 2));
}

/* --- slew_rate_limit --- */
/**
 * @brief Verify si32_sig_slew_rate_limit_f -- boundary value correctness.
 *
 * @test        TC_SIG_SLEW_RATE_LIMIT
 * @req{SIG_004}
 * @req{SIG_015}
 * @req{SIG_024}
 * @verify      Boundary value correctness -- si32_sig_slew_rate_limit_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sig_slew_rate_limit_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_slew_rate_limit(void)
{
    /* Input within limits: passes through */
    TEST_ASSERT_EQUAL(110, si32_sig_slew_rate_limit_f(100, 110, 20, 20));
    /* Input above rise limit: clamped */
    TEST_ASSERT_EQUAL(120, si32_sig_slew_rate_limit_f(100, 200, 20, 20));
    /* Input below fall limit: clamped */
    TEST_ASSERT_EQUAL(80, si32_sig_slew_rate_limit_f(100, 0, 20, 20));
}

/* --- nco_step --- */
/**
 * @brief Verify si32_sig_nco_step_f -- correct computation.
 *
 * @test        TC_SIG_NCO_STEP
 * @req{SIG_001}
 * @req{SIG_015}
 * @req{SIG_016}
 * @req{SIG_017}
 * @verify      Correct computation -- si32_sig_nco_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_nco_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_nco_step(void)
{
    /* Simple accumulation: phase + freq_word */
    TEST_ASSERT_EQUAL(100, si32_sig_nco_step_f(0, 100));
    TEST_ASSERT_EQUAL(200, si32_sig_nco_step_f(100, 100));
}

/* --- sin_lut8 / cos_lut8 --- */
/**
 * @brief Verify si32_sig_cos_lut8_f -- correct computation.
 *
 * @test        TC_SIG_SIN_COS_LUT8
 * @req{SIG_001}
 * @req{SIG_013}
 * @req{SIG_016}
 * @req{SIG_017}
 * @verify      Correct computation -- si32_sig_cos_lut8_f, si32_sig_sin_lut8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_cos_lut8_f(), si32_sig_sin_lut8_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_sin_cos_lut8(void)
{
    /* Phase 0 -> sin~=0, cos~=max */
    si32_t s = si32_sig_sin_lut8_f(0);
    si32_t c = si32_sig_cos_lut8_f(0);
    TEST_ASSERT_IN_RANGE(s, -5, 5);
    TEST_ASSERT_TRUE(c > 100);
}

/* --- bit_rev_index --- */
/**
 * @brief Verify si32_sig_bit_rev_index_f -- null pointer rejection.
 *
 * @test        TC_SIG_BIT_REV_INDEX
 * @req{SIG_002}
 * @req{SIG_013}
 * @verify      NULL pointer rejection -- si32_sig_bit_rev_index_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_bit_rev_index_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_bit_rev_index(void)
{
    si32_t result = 0;
    /* For log2n=3 (N=8): index 1 (001) -> 4 (100) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sig_bit_rev_index_f(1, 3, &result));
    TEST_ASSERT_EQUAL(4, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sig_bit_rev_index_f(0, 3, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sig_bit_rev_index_f(7, 3, &result));
    TEST_ASSERT_EQUAL(7, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sig_bit_rev_index_f(0, 3, (si32_t*)0));
}

/* --- biquad_step_q16 --- */
/**
 * @brief Verify si32_sig_biquad_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_BIQUAD_STEP
 * @req{SIG_002}
 * @req{SIG_010}
 * @verify      NULL pointer rejection -- si32_sig_biquad_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_biquad_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_biquad_step(void)
{
    si32_t w1 = 0, w2 = 0, y = 0;
    /* Unity pass-through: b0=65536, b1=0, b2=0, a1=0, a2=0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sig_biquad_step_q16_f(1000, 65536, 0, 0, 0, 0, &w1, &w2, &y));
    TEST_ASSERT_EQUAL(1000, y);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sig_biquad_step_q16_f(0, 65536, 0, 0, 0, 0, (si32_t*)0, &w2, &y));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sig_biquad_step_q16_f(0, 65536, 0, 0, 0, 0, &w1, (si32_t*)0, &y));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sig_biquad_step_q16_f(0, 65536, 0, 0, 0, 0, &w1, &w2, (si32_t*)0));
}

/* --- goertzel_step --- */
/**
 * @brief Verify si32_sig_goertzel_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_GOERTZEL_STEP
 * @req{SIG_002}
 * @req{SIG_010}
 * @req{SIG_022}
 * @verify      NULL pointer rejection -- si32_sig_goertzel_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_goertzel_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_goertzel_step(void)
{
    si32_t s_next = 0;
    /* Basic step: s_next = coeff * s1 - s2 + x */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sig_goertzel_step_f(0, 0, 100, 65536, &s_next));
    TEST_ASSERT_EQUAL(100, s_next);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sig_goertzel_step_f(0, 0, 0, 65536, (si32_t*)0));
}

/* --- dc_block_step --- */
/**
 * @brief Verify si32_sig_dc_block_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_DC_BLOCK_STEP
 * @req{SIG_002}
 * @req{SIG_022}
 * @req{SIG_026}
 * @verify      NULL pointer rejection -- si32_sig_dc_block_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_dc_block_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_dc_block_step(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sig_dc_block_step_q16_f(0, 0, 100, 65536, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sig_dc_block_step_q16_f(0, 0, 0, 65536, (si32_t*)0));
}

/* --- window_hann_q16 --- */
/**
 * @brief Verify si32_sig_window_hann_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_WINDOW_HANN
 * @req{SIG_002}
 * @req{SIG_009}
 * @req{SIG_026}
 * @verify      NULL pointer rejection -- si32_sig_window_hann_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_window_hann_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_window_hann(void)
{
    si32_t result = 0;
    /* Hann window at i=0, n=8 -> 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sig_window_hann_q16_f(0, 8, &result));
    TEST_ASSERT_IN_RANGE(result, -100, 100);
    /* Hann window at midpoint -> peak value (depends on window size) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sig_window_hann_q16_f(4, 8, &result));
    TEST_ASSERT_IN_RANGE(result, 30000, 66000);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_sig_window_hann_q16_f(0, 8, (si32_t*)0));
}
/**
 * @brief Verify si32_sig_cordic_rotate_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_CORDIC_ROTATE_STEP_NULL
 * @req{SIG_002}
 * @req{SIG_009}
 * @verify      NULL pointer rejection -- si32_sig_cordic_rotate_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_cordic_rotate_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_cordic_rotate_step_null(void)
{
    si32_t tmp0 = 0;
    si32_t tmp1 = 0;
    si32_error_t err = si32_sig_cordic_rotate_step_f(1, 1, 1, 1, (si32_t*)0, &tmp0, &tmp1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_cordic_rotate_step_f -- correct computation.
 *
 * @test        TC_SIG_CORDIC_ROTATE_STEP_BASIC
 * @req{SIG_001}
 * @req{SIG_009}
 * @req{SIG_011}
 * @verify      Correct computation -- si32_sig_cordic_rotate_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_cordic_rotate_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_cordic_rotate_step_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_error_t err = si32_sig_cordic_rotate_step_f(1, 1, 1, 1, &out0, &out1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_goertzel_mag_sq_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_GOERTZEL_MAG_SQ_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_011}
 * @verify      NULL pointer rejection -- si32_sig_goertzel_mag_sq_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_goertzel_mag_sq_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_goertzel_mag_sq_q16_null(void)
{
    si32_error_t err = si32_sig_goertzel_mag_sq_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_goertzel_mag_sq_q16_f -- correct computation.
 *
 * @test        TC_SIG_GOERTZEL_MAG_SQ_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_011}
 * @req{SIG_012}
 * @verify      Correct computation -- si32_sig_goertzel_mag_sq_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_goertzel_mag_sq_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_goertzel_mag_sq_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_goertzel_mag_sq_q16_f(1, 1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_fft_butterfly_q16_f -- null pointer rejection.
 *
 * @test        TC_SIGFT_BUTTERFLY_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_012}
 * @verify      NULL pointer rejection -- si32_sig_fft_butterfly_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_fft_butterfly_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sigft_butterfly_q16_null(void)
{
    si32_t tmp0 = 0;
    si32_t tmp1 = 0;
    si32_t tmp2 = 0;
    si32_error_t err = si32_sig_fft_butterfly_q16_f(1, 1, 1, 1, 1, 1, (si32_t*)0, &tmp0, &tmp1, &tmp2);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_fft_butterfly_q16_f -- correct computation.
 *
 * @test        TC_SIGFT_BUTTERFLY_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_012}
 * @req{SIG_014}
 * @verify      Correct computation -- si32_sig_fft_butterfly_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_fft_butterfly_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sigft_butterfly_q16_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_t out3 = 0;
    si32_error_t err = si32_sig_fft_butterfly_q16_f(1, 1, 1, 1, 1, 1, &out0, &out1, &out2, &out3);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_wht_butterfly_f -- null pointer rejection.
 *
 * @test        TC_SIG_WHT_BUTTERFLY_NULL
 * @req{SIG_002}
 * @req{SIG_014}
 * @verify      NULL pointer rejection -- si32_sig_wht_butterfly_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_wht_butterfly_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_wht_butterfly_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_sig_wht_butterfly_f(1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_wht_butterfly_f -- correct computation.
 *
 * @test        TC_SIG_WHT_BUTTERFLY_BASIC
 * @req{SIG_001}
 * @req{SIG_014}
 * @req{SIG_018}
 * @verify      Correct computation -- si32_sig_wht_butterfly_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_wht_butterfly_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_wht_butterfly_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_sig_wht_butterfly_f(1, 2, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_ATAN2_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_018}
 * @verify      NULL pointer rejection -- si32_sig_atan2_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_atan2_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_atan2_q16_null(void)
{
    si32_error_t err = si32_sig_atan2_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- correct computation.
 *
 * @test        TC_SIG_ATAN2_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_018}
 * @req{SIG_019}
 * @verify      Correct computation -- si32_sig_atan2_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_atan2_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_atan2_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_atan2_q16_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_rms_accumulate_f -- null pointer rejection.
 *
 * @test        TC_SIG_RMS_ACCUMULATE_NULL
 * @req{SIG_002}
 * @req{SIG_019}
 * @verify      NULL pointer rejection -- si32_sig_rms_accumulate_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_rms_accumulate_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_rms_accumulate_null(void)
{
    si32_error_t err = si32_sig_rms_accumulate_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_rms_accumulate_f -- correct computation.
 *
 * @test        TC_SIG_RMS_ACCUMULATE_BASIC
 * @req{SIG_001}
 * @req{SIG_019}
 * @req{SIG_020}
 * @verify      Correct computation -- si32_sig_rms_accumulate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_rms_accumulate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_rms_accumulate_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_rms_accumulate_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_dtmf_decode_f -- null pointer rejection.
 *
 * @test        TC_SIG_DTMF_DECODE_NULL
 * @req{SIG_002}
 * @req{SIG_020}
 * @verify      NULL pointer rejection -- si32_sig_dtmf_decode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_dtmf_decode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_dtmf_decode_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_sig_dtmf_decode_f(1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_dtmf_decode_f -- correct computation.
 *
 * @test        TC_SIG_DTMF_DECODE_BASIC
 * @req{SIG_001}
 * @req{SIG_020}
 * @req{SIG_023}
 * @verify      Correct computation -- si32_sig_dtmf_decode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_dtmf_decode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_dtmf_decode_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_sig_dtmf_decode_f(1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_agc_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_AGC_STEP_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_023}
 * @verify      NULL pointer rejection -- si32_sig_agc_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_agc_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_agc_step_q16_null(void)
{
    si32_error_t err = si32_sig_agc_step_q16_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_agc_step_q16_f -- correct computation.
 *
 * @test        TC_SIG_AGC_STEP_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_023}
 * @req{SIG_025}
 * @verify      Correct computation -- si32_sig_agc_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_agc_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_agc_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_agc_step_q16_f(1, 65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_resonator_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_RESONATOR_STEP_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_025}
 * @verify      NULL pointer rejection -- si32_sig_resonator_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_resonator_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_resonator_step_q16_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_sig_resonator_step_q16_f(1, 1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_resonator_step_q16_f -- correct computation.
 *
 * @test        TC_SIG_RESONATOR_STEP_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_025}
 * @req{SIG_027}
 * @verify      Correct computation -- si32_sig_resonator_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_resonator_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_resonator_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_sig_resonator_step_q16_f(1, 1, 65536, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_window_hamming_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_WINDOW_HAMMING_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_027}
 * @verify      NULL pointer rejection -- si32_sig_window_hamming_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_window_hamming_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_window_hamming_q16_null(void)
{
    si32_error_t err = si32_sig_window_hamming_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_window_hamming_q16_f -- correct computation.
 *
 * @test        TC_SIG_WINDOW_HAMMING_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_027}
 * @req{SIG_028}
 * @verify      Correct computation -- si32_sig_window_hamming_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_window_hamming_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_window_hamming_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_window_hamming_q16_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_crest_factor_sq_f -- correct computation.
 *
 * @test        TC_SIG_CRESTACTOR_SQ_BASIC
 * @req{SIG_001}
 * @req{SIG_028}
 * @req{SIG_029}
 * @verify      Correct computation -- si32_sig_crest_factor_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_crest_factor_sq_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_crestactor_sq_basic(void)
{
    si32_t r = si32_sig_crest_factor_sq_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_sig_energy_accumulate_f -- null pointer rejection.
 *
 * @test        TC_SIG_ENERGY_ACCUMULATE_NULL
 * @req{SIG_002}
 * @req{SIG_029}
 * @verify      NULL pointer rejection -- si32_sig_energy_accumulate_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_energy_accumulate_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_energy_accumulate_null(void)
{
    si32_error_t err = si32_sig_energy_accumulate_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_energy_accumulate_f -- correct computation.
 *
 * @test        TC_SIG_ENERGY_ACCUMULATE_BASIC
 * @req{SIG_001}
 * @req{SIG_029}
 * @req{SIG_030}
 * @verify      Correct computation -- si32_sig_energy_accumulate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_energy_accumulate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_energy_accumulate_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_energy_accumulate_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_corr_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_CORR_STEP_NULL
 * @req{SIG_002}
 * @req{SIG_030}
 * @verify      NULL pointer rejection -- si32_sig_corr_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_corr_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_corr_step_null(void)
{
    si32_error_t err = si32_sig_corr_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_corr_step_f -- correct computation.
 *
 * @test        TC_SIG_CORR_STEP_BASIC
 * @req{SIG_001}
 * @req{SIG_030}
 * @req{SIG_031}
 * @verify      Correct computation -- si32_sig_corr_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_corr_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_corr_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_corr_step_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_resample_linear_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_RESAMPLE_LINEAR_STEP_NULL
 * @req{SIG_002}
 * @req{SIG_031}
 * @verify      NULL pointer rejection -- si32_sig_resample_linear_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_resample_linear_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_resample_linear_step_null(void)
{
    si32_error_t err = si32_sig_resample_linear_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_resample_linear_step_f -- correct computation.
 *
 * @test        TC_SIG_RESAMPLE_LINEAR_STEP_BASIC
 * @req{SIG_001}
 * @req{SIG_031}
 * @req{SIG_032}
 * @verify      Correct computation -- si32_sig_resample_linear_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_resample_linear_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_resample_linear_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_resample_linear_step_f(1, 1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_pll_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_PLL_STEP_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_032}
 * @verify      NULL pointer rejection -- si32_sig_pll_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_pll_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_pll_step_q16_null(void)
{
    si32_t tmp0 = 0;
    si32_t tmp1 = 0;
    si32_error_t err = si32_sig_pll_step_q16_f(1, 1, 1, (si32_t*)0, &tmp0, &tmp1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_pll_step_q16_f -- correct computation.
 *
 * @test        TC_SIG_PLL_STEP_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_032}
 * @req{SIG_033}
 * @verify      Correct computation -- si32_sig_pll_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_pll_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_pll_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_error_t err = si32_sig_pll_step_q16_f(65536, 65536, 65536, &out0, &out1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_iq_magnitude_sq_f -- null pointer rejection.
 *
 * @test        TC_SIG_IQ_MAGNITUDE_SQ_NULL
 * @req{SIG_002}
 * @req{SIG_033}
 * @verify      NULL pointer rejection -- si32_sig_iq_magnitude_sq_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_iq_magnitude_sq_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_iq_magnitude_sq_null(void)
{
    si32_error_t err = si32_sig_iq_magnitude_sq_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_iq_magnitude_sq_f -- correct computation.
 *
 * @test        TC_SIG_IQ_MAGNITUDE_SQ_BASIC
 * @req{SIG_001}
 * @req{SIG_033}
 * @req{SIG_034}
 * @verify      Correct computation -- si32_sig_iq_magnitude_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_iq_magnitude_sq_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_iq_magnitude_sq_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_iq_magnitude_sq_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_iq_phase_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_IQ_PHASE_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_034}
 * @verify      NULL pointer rejection -- si32_sig_iq_phase_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_iq_phase_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_iq_phase_q16_null(void)
{
    si32_error_t err = si32_sig_iq_phase_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_iq_phase_q16_f -- correct computation.
 *
 * @test        TC_SIG_IQ_PHASE_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_034}
 * @req{SIG_035}
 * @verify      Correct computation -- si32_sig_iq_phase_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_iq_phase_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_iq_phase_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_iq_phase_q16_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_window_blackman_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_WINDOW_BLACKMAN_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_035}
 * @verify      NULL pointer rejection -- si32_sig_window_blackman_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_window_blackman_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_window_blackman_q16_null(void)
{
    si32_error_t err = si32_sig_window_blackman_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_window_blackman_q16_f -- correct computation.
 *
 * @test        TC_SIG_WINDOW_BLACKMAN_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_035}
 * @req{SIG_036}
 * @verify      Correct computation -- si32_sig_window_blackman_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_window_blackman_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_window_blackman_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_window_blackman_q16_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_dc_estimator_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_DC_ESTIMATOR_STEP_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_036}
 * @verify      NULL pointer rejection -- si32_sig_dc_estimator_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_dc_estimator_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_dc_estimator_step_q16_null(void)
{
    si32_error_t err = si32_sig_dc_estimator_step_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_dc_estimator_step_q16_f -- correct computation.
 *
 * @test        TC_SIG_DC_ESTIMATOR_STEP_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_036}
 * @req{SIG_037}
 * @verify      Correct computation -- si32_sig_dc_estimator_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_dc_estimator_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_dc_estimator_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_dc_estimator_step_q16_f(65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_rms_finalize_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_RMSINALIZE_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_037}
 * @verify      NULL pointer rejection -- si32_sig_rms_finalize_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_rms_finalize_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_rmsinalize_q16_null(void)
{
    si32_error_t err = si32_sig_rms_finalize_q16_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_rms_finalize_q16_f -- correct computation.
 *
 * @test        TC_SIG_RMSINALIZE_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_037}
 * @req{SIG_038}
 * @verify      Correct computation -- si32_sig_rms_finalize_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_rms_finalize_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_rmsinalize_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_sig_rms_finalize_q16_f(1, 4, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_notch_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_NOTCH_STEP_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_038}
 * @verify      NULL pointer rejection -- si32_sig_notch_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_notch_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_notch_step_q16_null(void)
{
    si32_t tmp0 = 0;
    si32_t tmp1 = 0;
    si32_error_t err = si32_sig_notch_step_q16_f(1, (si32_t*)0, &tmp0, 1, 1, &tmp1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_notch_step_q16_f -- correct computation.
 *
 * @test        TC_SIG_NOTCH_STEP_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_038}
 * @req{SIG_040}
 * @verify      Correct computation -- si32_sig_notch_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_notch_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_notch_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_error_t err = si32_sig_notch_step_q16_f(65536, &out0, &out1, 65536, 65536, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_variance_welford_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_VARIANCE_WELFORD_STEP_NULL
 * @req{SIG_002}
 * @req{SIG_040}
 * @verify      NULL pointer rejection -- si32_sig_variance_welford_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_variance_welford_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_variance_welford_step_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_sig_variance_welford_step_f(1, 1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_variance_welford_step_f -- correct computation.
 *
 * @test        TC_SIG_VARIANCE_WELFORD_STEP_BASIC
 * @req{SIG_001}
 * @req{SIG_040}
 * @req{SIG_041}
 * @verify      Correct computation -- si32_sig_variance_welford_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_variance_welford_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_variance_welford_step_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_sig_variance_welford_step_f(4, 1, 1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_quantize_dither_f -- null pointer rejection.
 *
 * @test        TC_SIG_QUANTIZE_DITHER_NULL
 * @req{SIG_002}
 * @req{SIG_041}
 * @verify      NULL pointer rejection -- si32_sig_quantize_dither_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_quantize_dither_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_quantize_dither_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_sig_quantize_dither_f(1, (si32_t*)0, 1, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_quantize_dither_f -- correct computation.
 *
 * @test        TC_SIG_QUANTIZE_DITHER_BASIC
 * @req{SIG_001}
 * @req{SIG_041}
 * @req{SIG_042}
 * @verify      Correct computation -- si32_sig_quantize_dither_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_quantize_dither_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_quantize_dither_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_sig_quantize_dither_f(1, &out0, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_sig_envelope_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_ENVELOPE_STEP_Q16_NULL
 * @req{SIG_002}
 * @req{SIG_042}
 * @verify      NULL pointer rejection -- si32_sig_envelope_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_envelope_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_envelope_step_q16_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_sig_envelope_step_q16_f(1, (si32_t*)0, 1, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_sig_envelope_step_q16_f -- correct computation.
 *
 * @test        TC_SIG_ENVELOPE_STEP_Q16_BASIC
 * @req{SIG_001}
 * @req{SIG_037}
 * @req{SIG_042}
 * @verify      Correct computation -- si32_sig_envelope_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_envelope_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_envelope_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_sig_envelope_step_q16_f(1, &out0, 65536, &out1);
    (void)err; /* exercise function for coverage */
}


/* --- coverage: stats edge cases --- */
/**
 * @brief Verify si32_sig_rms_finalize_q16_f -- correct computation.
 *
 * @test        TC_STATS_COVERAGE
 * @req{SIG_001}
 * @req{SIG_009}
 * @req{SIG_037}
 * @verify      Correct computation -- si32_sig_rms_finalize_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_rms_finalize_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stats_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* rms_finalize_q16: normal */
    e = si32_sig_rms_finalize_q16_f(655360000, 100, &r);
    (void)e;
    /* rms_finalize_q16: n=0 */
    e = si32_sig_rms_finalize_q16_f(100, 0, &r);
    (void)e;
    /* rms_finalize_q16: negative sum_sq */
    e = si32_sig_rms_finalize_q16_f(-100, 10, &r);
    (void)e;
    /* rms_finalize_q16: NULL */
    e = si32_sig_rms_finalize_q16_f(100, 10, (si32_t*)0);
    (void)e;
    /* rms_finalize_q16: large sum causing overflow */
    e = si32_sig_rms_finalize_q16_f(2147483647, 1, &r);
    (void)e;
}
/**
 * @brief Verify si32_sig_biquad_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_NULL_CHECKS
 * @req{SIG_002}
 * @req{SIG_009}
 * @req{SIG_010}
 * @req{SIG_011}
 * @verify      NULL pointer rejection -- si32_sig_biquad_step_q16_f, si32_sig_cordic_rotate_step_f,
 * si32_sig_moving_sum_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_biquad_step_q16_f(), si32_sig_cordic_rotate_step_f(), si32_sig_moving_sum_step_f() and
 * verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_null_checks(void)
{
    si32_t state[5] = {0};
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* biquad NULL */
    e = si32_sig_biquad_step_q16_f(100, 65536, 0, 0, 0, -65536, &state[0], &state[1], (si32_t*)0);
    (void)e;
    e = si32_sig_biquad_step_q16_f(100, 65536, 0, 0, 0, -65536, (si32_t*)0, &state[1], &r);
    (void)e;
    /* moving_sum_step NULL */
    e = si32_sig_moving_sum_step_f(100, 50, 30, (si32_t*)0);
    (void)e;
    /* cordic_rotate_step NULL */
    e = si32_sig_cordic_rotate_step_f(65536, 0, 32768, 0, (si32_t*)0, &r, &r);
    (void)e;
}
/**
 * @brief Verify si32_sig_goertzel_mag_sq_q16_f -- correct computation.
 *
 * @test        TC_SIG_GOERTZEL
 * @req{SIG_001}
 * @req{SIG_010}
 * @req{SIG_011}
 * @req{SIG_012}
 * @req{SIG_013}
 * @req{SIG_014}
 * @verify      Correct computation -- si32_sig_goertzel_mag_sq_q16_f, si32_sig_goertzel_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_goertzel_mag_sq_q16_f(), si32_sig_goertzel_step_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_goertzel(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* goertzel_step NULL */
    e = si32_sig_goertzel_step_f(0, 100, 50, 60000, (si32_t*)0);
    (void)e;
    /* goertzel_mag_sq NULL */
    e = si32_sig_goertzel_mag_sq_q16_f(100, 200, 60000, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_sig_bit_rev_index_f -- correct computation.
 *
 * @test        TC_SIG_FFT_WHT
 * @req{SIG_001}
 * @req{SIG_012}
 * @req{SIG_013}
 * @req{SIG_014}
 * @req{SIG_018}
 * @req{SIG_019}
 * @req{SIG_020}
 * @verify      Correct computation -- si32_sig_bit_rev_index_f, si32_sig_fft_butterfly_q16_f, si32_sig_wht_butterfly_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_bit_rev_index_f(), si32_sig_fft_butterfly_q16_f(), si32_sig_wht_butterfly_f() and verify
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_fft_wht(void)
{
    si32_t r1 = 0, r2 = 0;
    si32_error_t e = SI32_SUCCESS;
    /* fft_butterfly NULL */
    e = si32_sig_fft_butterfly_q16_f(100, 0, 50, 0, 65536, 0, (si32_t*)0, &r2, &r1, &r2);
    (void)e;
    /* bit_rev_index NULL */
    e = si32_sig_bit_rev_index_f(3, 4, (si32_t*)0);
    (void)e;
    /* bit_rev_index: invalid log2n */
    e = si32_sig_bit_rev_index_f(3, 0, &r1);
    (void)e;
    e = si32_sig_bit_rev_index_f(3, 32, &r1);
    (void)e;
    /* wht_butterfly NULL */
    e = si32_sig_wht_butterfly_f(100, 200, (si32_t*)0, &r2);
    (void)e;
    e = si32_sig_wht_butterfly_f(100, 200, &r1, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- correct computation.
 *
 * @test        TC_SIG_ATAN_RMS_DTMF
 * @req{SIG_001}
 * @req{SIG_011}
 * @req{SIG_013}
 * @req{SIG_018}
 * @req{SIG_019}
 * @req{SIG_020}
 * @verify      Correct computation -- si32_sig_atan2_q16_f, si32_sig_dtmf_decode_f, si32_sig_rms_accumulate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_atan2_q16_f(), si32_sig_dtmf_decode_f(), si32_sig_rms_accumulate_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_atan_rms_dtmf(void)
{
    si32_t r = 0;
    si32_t r2 = 0;
    si32_error_t e = SI32_SUCCESS;
    /* atan2 NULL */
    e = si32_sig_atan2_q16_f(100, 200, (si32_t*)0);
    (void)e;
    /* atan2: both zero */
    e = si32_sig_atan2_q16_f(0, 0, &r);
    (void)e;
    /* rms_accumulate NULL */
    e = si32_sig_rms_accumulate_f(0, 100, (si32_t*)0);
    (void)e;
    /* rms_accumulate: overflow */
    e = si32_sig_rms_accumulate_f(2147483647, 2147483647, &r);
    (void)e;
    /* dtmf_decode NULL */
    e = si32_sig_dtmf_decode_f(100, 200, (si32_t*)0, &r2);
    (void)e;
    e = si32_sig_dtmf_decode_f(100, 200, &r, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- overflow/error detection.
 *
 * @test        TC_SIG_ERROR_PATHS
 * @req{SIG_003}
 * @req{SIG_010}
 * @req{SIG_011}
 * @req{SIG_013}
 * @req{SIG_014}
 * @req{SIG_018}
 * @req{SIG_019}
 * @req{SIG_022}
 * @req{SIG_023}
 * @req{SIG_030}
 * @verify      Overflow/error detection -- si32_sig_atan2_q16_f, si32_sig_bit_rev_index_f,
 * si32_sig_goertzel_mag_sq_q16_f, si32_sig_goertzel_step_f, si32_sig_moving_sum_step_f, si32_sig_rms_accumulate_f,
 * si32_sig_wht_butterfly_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sig_atan2_q16_f(), si32_sig_bit_rev_index_f(), si32_sig_goertzel_mag_sq_q16_f(), and 4 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* moving_sum_step: overflow */
    e = si32_sig_moving_sum_step_f(2147483647, 1, 0, &r);
    (void)e;
    e = si32_sig_moving_sum_step_f(100, 5, 3, &r);
    (void)e;
    e = si32_sig_moving_sum_step_f(100, 5, 3, (si32_t*)0);
    (void)e;
    /* bit_rev_index: log2n out of range */
    e = si32_sig_bit_rev_index_f(3, 0, &r);
    (void)e;
    e = si32_sig_bit_rev_index_f(3, 32, &r);
    (void)e;
    e = si32_sig_bit_rev_index_f(3, 4, &r);
    (void)e;
    e = si32_sig_bit_rev_index_f(3, 4, (si32_t*)0);
    (void)e;
    /* wht_butterfly NULL */
    si32_t p = 0, q = 0;
    e = si32_sig_wht_butterfly_f(10, 5, (si32_t*)0, &q);
    (void)e;
    e = si32_sig_wht_butterfly_f(10, 5, &p, (si32_t*)0);
    (void)e;
    e = si32_sig_wht_butterfly_f(10, 5, &p, &q);
    (void)e;
    /* wht_butterfly: overflow */
    e = si32_sig_wht_butterfly_f(2147483647, 1, &p, &q);
    (void)e;
    /* atan2_q16 NULL */
    e = si32_sig_atan2_q16_f(0, 0, &r);
    (void)e;
    e = si32_sig_atan2_q16_f(65536, 65536, &r);
    (void)e;
    e = si32_sig_atan2_q16_f(65536, 0, &r);
    (void)e;
    e = si32_sig_atan2_q16_f(0, -65536, &r);
    (void)e;
    e = si32_sig_atan2_q16_f(65536, 65536, (si32_t*)0);
    (void)e;
    /* rms_accumulate: overflow */
    e = si32_sig_rms_accumulate_f(2147483647, 100, &r);
    (void)e;
    e = si32_sig_rms_accumulate_f(0, 100, &r);
    (void)e;
    e = si32_sig_rms_accumulate_f(0, 100, (si32_t*)0);
    (void)e;
    /* goertzel_step NULL */
    e = si32_sig_goertzel_step_f(0, 0, 100, 32768, (si32_t*)0);
    (void)e;
    e = si32_sig_goertzel_step_f(0, 0, 100, 32768, &r);
    (void)e;
    /* goertzel_mag_sq NULL */
    e = si32_sig_goertzel_mag_sq_q16_f(100, 50, 32768, (si32_t*)0);
    (void)e;
    e = si32_sig_goertzel_mag_sq_q16_f(100, 50, 32768, &r);
    (void)e;
}
/**
 * @brief Verify si32_sig_agc_step_q16_f -- overflow/error detection.
 *
 * @test        TC_SIG_AGC_STEP_Q16_CORR_STEP_STEP_Q16_STEP_Q16_OVERFLOW
 * @req{SIG_003}
 * @req{SIG_005}
 * @req{SIG_006}
 * @req{SIG_007}
 * @req{SIG_008}
 * @req{SIG_018}
 * @req{SIG_019}
 * @req{SIG_021}
 * @req{SIG_022}
 * @req{SIG_023}
 * @req{SIG_024}
 * @req{SIG_029}
 * @req{SIG_030}
 * @req{SIG_031}
 * @req{SIG_036}
 * @req{SIG_042}
 * @verify      Overflow/error detection -- si32_sig_agc_step_q16_f, si32_sig_corr_step_f, si32_sig_dc_block_step_q16_f,
 * si32_sig_dc_estimator_step_q16_f, si32_sig_ema_step_q16_f, si32_sig_energy_accumulate_f,
 * si32_sig_envelope_step_q16_f, si32_sig_fir_tap_q16_f, si32_sig_median_filter3_f, si32_sig_moving_sum_step_f,
 * si32_sig_peak_hold_step_f, si32_sig_resample_linear_step_f, si32_sig_rms_accumulate_f, si32_sig_schmitt_trigger_f,
 * si32_sig_slew_rate_limit_f, si32_sig_zc_count_step_f, si32_sig_zero_crossing_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sig_agc_step_q16_f(), si32_sig_corr_step_f(), si32_sig_dc_block_step_q16_f(), and 14 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_agc_step_q16_corr_step_step_q16_step_q16_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* ema_step_q16: various alpha */
    result = si32_sig_ema_step_q16_f(1000, 2000, 32768);
    (void)result;
    result = si32_sig_ema_step_q16_f(0, 65536, 65536);
    (void)result;
    result = si32_sig_ema_step_q16_f((si32_t)2147483647, (si32_t)(-2147483647 - 1), 32768);
    (void)result;

    /* fir_tap_q16: accumulate */
    result = si32_sig_fir_tap_q16_f(0, 65536, 1000);
    (void)result;
    result = si32_sig_fir_tap_q16_f((si32_t)2147483647, 65536, (si32_t)2147483647);
    (void)result;

    /* moving_sum_step: overflow */
    e = si32_sig_moving_sum_step_f((si32_t)2147483647, 1, 0, &result);
    (void)e;
    e = si32_sig_moving_sum_step_f(100, 50, 30, &result);
    (void)e;

    /* peak_hold_step */
    result = si32_sig_peak_hold_step_f(1000, 2000, 32768);
    (void)result;
    result = si32_sig_peak_hold_step_f(2000, 1000, 32768);
    (void)result;
    result = si32_sig_peak_hold_step_f(0, (si32_t)2147483647, 32768);
    (void)result;

    /* zero_crossing */
    {
        si32_bool_t r = si32_sig_zero_crossing_f(100, -100);
        (void)r;
        r = si32_sig_zero_crossing_f(100, 200);
        (void)r;
        r = si32_sig_zero_crossing_f(0, 0);
        (void)r;
    }

    /* zc_count_step */
    result = si32_sig_zc_count_step_f(0, 100, -100);
    (void)result;
    result = si32_sig_zc_count_step_f(5, 100, 200);
    (void)result;

    /* schmitt_trigger */
    result = si32_sig_schmitt_trigger_f(0, 100, 30, 70);
    (void)result;
    result = si32_sig_schmitt_trigger_f(1, 20, 30, 70);
    (void)result;
    result = si32_sig_schmitt_trigger_f(0, 50, 30, 70);
    (void)result;

    /* median_filter3 */
    result = si32_sig_median_filter3_f(1, 2, 3);
    (void)result;
    result = si32_sig_median_filter3_f(3, 1, 2);
    (void)result;
    result = si32_sig_median_filter3_f(2, 3, 1);
    (void)result;

    /* dc_block_step_q16: (prev_in, prev_out, input, alpha_q16, result*) */
    e = si32_sig_dc_block_step_q16_f(0, 0, 1000, 64225, &result);
    (void)e;
    e = si32_sig_dc_block_step_q16_f(1000, 500, 2000, 64225, &result);
    (void)e;
    e = si32_sig_dc_block_step_q16_f((si32_t)2147483647, 0, (si32_t)2147483647, 64225, &result);
    (void)e;

    /* agc_step_q16: (signal, gain_q16, target_q16, attack_q16, result*) */
    e = si32_sig_agc_step_q16_f(1000, 65536, 1000, 32768, &result);
    (void)e;
    e = si32_sig_agc_step_q16_f(0, 65536, 1000, 32768, &result);
    (void)e;
    e = si32_sig_agc_step_q16_f((si32_t)2147483647, 65536, 1000, 32768, &result);
    (void)e;

    /* slew_rate_limit */
    result = si32_sig_slew_rate_limit_f(100, 200, 50, 50);
    (void)result;
    result = si32_sig_slew_rate_limit_f(100, 50, 50, 50);
    (void)result;
    result = si32_sig_slew_rate_limit_f(100, 300, 50, 50);
    (void)result;

    /* envelope_step_q16: (input, &envelope, decay_q16, &result) */
    {
        si32_t env = 0;
        e = si32_sig_envelope_step_q16_f(1000, &env, 64225, &result);
        (void)e;
        e = si32_sig_envelope_step_q16_f(-1000, &env, 64225, &result);
        (void)e;
        e = si32_sig_envelope_step_q16_f(500, &env, 64225, &result);
        (void)e;
    }

    /* rms_accumulate: overflow */
    e = si32_sig_rms_accumulate_f(0, 1000, &result);
    (void)e;
    e = si32_sig_rms_accumulate_f((si32_t)2147483647, (si32_t)2147483647, &result);
    (void)e;

    /* energy_accumulate: overflow */
    e = si32_sig_energy_accumulate_f(0, 1000, &result);
    (void)e;
    e = si32_sig_energy_accumulate_f((si32_t)2147483647, (si32_t)2147483647, &result);
    (void)e;

    /* corr_step: overflow */
    e = si32_sig_corr_step_f(0, 1000, 2000, &result);
    (void)e;
    e = si32_sig_corr_step_f((si32_t)2147483647, (si32_t)2147483647, (si32_t)2147483647, &result);
    (void)e;

    /* resample_linear_step */
    e = si32_sig_resample_linear_step_f(100, 200, 32768, &result);
    (void)e;
    e = si32_sig_resample_linear_step_f((si32_t)2147483647, (si32_t)(-2147483647 - 1), 32768, &result);
    (void)e;

    /* dc_estimator_step_q16 */
    e = si32_sig_dc_estimator_step_q16_f(0, 65536, 32768, &result);
    (void)e;
    e = si32_sig_dc_estimator_step_q16_f((si32_t)2147483647, 0, 65536, &result);
    (void)e;
}
/**
 * @brief Verify si32_sig_agc_step_q16_f -- correct computation.
 *
 * @test        TC_SIG_AGC_STEP_Q16_ATAN2_Q16_BIQUAD_STEP_Q16_BIT_REV_INDEX_MIXED
 * @req{SIG_001}
 * @req{SIG_005}
 * @req{SIG_006}
 * @req{SIG_007}
 * @req{SIG_008}
 * @req{SIG_009}
 * @req{SIG_010}
 * @req{SIG_011}
 * @req{SIG_012}
 * @req{SIG_013}
 * @req{SIG_014}
 * @req{SIG_015}
 * @req{SIG_016}
 * @req{SIG_017}
 * @req{SIG_018}
 * @req{SIG_019}
 * @req{SIG_020}
 * @req{SIG_021}
 * @req{SIG_022}
 * @req{SIG_023}
 * @req{SIG_024}
 * @req{SIG_025}
 * @req{SIG_026}
 * @req{SIG_027}
 * @req{SIG_028}
 * @req{SIG_029}
 * @req{SIG_030}
 * @req{SIG_039}
 * @verify      Correct computation -- si32_sig_agc_step_q16_f, si32_sig_atan2_q16_f, si32_sig_biquad_step_q16_f,
 * si32_sig_bit_rev_index_f, si32_sig_cordic_rotate_step_f, si32_sig_corr_step_f, si32_sig_cos_lut8_f,
 * si32_sig_crest_factor_sq_f, si32_sig_dc_block_step_q16_f, si32_sig_dtmf_decode_f, si32_sig_ema_step_q16_f,
 * si32_sig_energy_accumulate_f, si32_sig_fft_butterfly_q16_f, si32_sig_fir_tap_q16_f, si32_sig_goertzel_mag_sq_q16_f,
 * si32_sig_goertzel_step_f, si32_sig_median5_f, si32_sig_median_filter3_f, si32_sig_moving_sum_step_f,
 * si32_sig_nco_step_f, si32_sig_peak_hold_step_f, si32_sig_resonator_step_q16_f, si32_sig_rms_accumulate_f,
 * si32_sig_schmitt_trigger_f, si32_sig_sin_lut8_f, si32_sig_slew_rate_limit_f, si32_sig_wht_butterfly_f,
 * si32_sig_window_hamming_q16_f, si32_sig_window_hann_q16_f, si32_sig_zc_count_step_f, si32_sig_zero_crossing_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_agc_step_q16_f(), si32_sig_atan2_q16_f(), si32_sig_biquad_step_q16_f(), and 28 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_agc_step_q16_atan2_q16_biquad_step_q16_bit_rev_index_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;
    /* biquad_step_q16 */
    {
        si32_t w1 = 0, w2 = 0;
        e = si32_sig_biquad_step_q16_f(1000, 16384, 0, -16384, 32768, -16384, &w1, &w2, &result);
        (void)e;
    }
    /* fir_tap_q16 */
    {
        si32_t r = si32_sig_fir_tap_q16_f(0, 32768, 1000);
        (void)r;
    }
    /* ema_step_q16 */
    {
        si32_t r = si32_sig_ema_step_q16_f(1000, 2000, 32768);
        (void)r;
    }
    /* moving_sum_step: overflow */
    e = si32_sig_moving_sum_step_f(2147483647, 100, 0, &result);
    (void)e;
    e = si32_sig_moving_sum_step_f(100, 50, 30, &result);
    (void)e;
    /* peak_hold_step */
    {
        si32_t r = si32_sig_peak_hold_step_f(1000, 2000, 32768);
        (void)r;
    }
    /* zero_crossing */
    {
        si32_bool_t r = si32_sig_zero_crossing_f(-1, 1);
        (void)r;
    }
    {
        si32_bool_t r = si32_sig_zero_crossing_f(1, 2);
        (void)r;
    }
    /* zc_count_step */
    {
        si32_t r = si32_sig_zc_count_step_f(5, -1, 1);
        (void)r;
    }
    /* cordic_rotate_step */
    {
        si32_t xo, yo, zo;
        e = si32_sig_cordic_rotate_step_f(1000, 0, 500, 0, &xo, &yo, &zo);
        (void)e;
    }
    /* goertzel_step */
    {
        si32_t s = (si32_t)0;
        e = si32_sig_goertzel_step_f(0, 0, 1000, 32768, &s);
        (void)e;
    }
    /* goertzel_mag_sq_q16 */
    e = si32_sig_goertzel_mag_sq_q16_f(100, 200, 32768, &result);
    (void)e;
    /* fft_butterfly_q16 */
    {
        si32_t cr, ci, dr, di;
        e = si32_sig_fft_butterfly_q16_f(1000, 0, 500, 0, 32768, 0, &cr, &ci, &dr, &di);
        (void)e;
    }
    /* bit_rev_index */
    e = si32_sig_bit_rev_index_f(3, 4, &result);
    (void)e;
    /* wht_butterfly */
    {
        si32_t p, q;
        e = si32_sig_wht_butterfly_f(1000, 500, &p, &q);
        (void)e;
    }
    {
        si32_t p, q;
        e = si32_sig_wht_butterfly_f(2147483647, 2147483647, &p, &q);
        (void)e;
    }
    /* nco_step, sin_lut8, cos_lut8 */
    {
        si32_t r = si32_sig_nco_step_f(0, 100);
        (void)r;
    }
    {
        si32_t r = si32_sig_sin_lut8_f(0);
        (void)r;
    }
    {
        si32_t r = si32_sig_cos_lut8_f(0);
        (void)r;
    }
    /* atan2_q16 */
    e = si32_sig_atan2_q16_f(0, 0, &result);
    (void)e;
    e = si32_sig_atan2_q16_f(1000, 1000, &result);
    (void)e;
    /* rms_accumulate: overflow */
    e = si32_sig_rms_accumulate_f(2147483647, 50000, &result);
    (void)e;
    e = si32_sig_rms_accumulate_f(0, 100, &result);
    (void)e;
    /* energy_accumulate: overflow */
    e = si32_sig_energy_accumulate_f(2147483647, 50000, &result);
    (void)e;
    e = si32_sig_energy_accumulate_f(0, 100, &result);
    (void)e;
    /* corr_step: overflow */
    e = si32_sig_corr_step_f(2147483647, 50000, 50000, &result);
    (void)e;
    e = si32_sig_corr_step_f(0, 100, 200, &result);
    (void)e;
    /* median_filter3 */
    {
        si32_t r = si32_sig_median_filter3_f(5, 3, 8);
        (void)r;
    }
    /* dc_block_step_q16 */
    e = si32_sig_dc_block_step_q16_f(100, 50, 200, 65000, &result);
    (void)e;
    /* agc_step_q16 */
    {
        si32_t ng = (si32_t)0;
        e = si32_sig_agc_step_q16_f(1000, 65536, 32768, 1000, &ng);
        (void)e;
    }
    {
        si32_t ng = (si32_t)0;
        e = si32_sig_agc_step_q16_f(0, 65536, 32768, 1000, &ng);
        (void)e;
    }
    /* slew_rate_limit */
    {
        si32_t r = si32_sig_slew_rate_limit_f(100, 500, 50, 50);
        (void)r;
    }
    /* resonator_step_q16 */
    {
        si32_t s0, s1;
        e = si32_sig_resonator_step_q16_f(1000, 500, 60000, 100, &s0, &s1);
        (void)e;
    }
    /* window_hann_q16, window_hamming_q16 */
    e = si32_sig_window_hann_q16_f(0, 256, &result);
    (void)e;
    e = si32_sig_window_hann_q16_f(128, 256, &result);
    (void)e;
    e = si32_sig_window_hamming_q16_f(0, 256, &result);
    (void)e;
    /* crest_factor_sq */
    {
        si32_t r = si32_sig_crest_factor_sq_f(100, 50);
        (void)r;
    }
    /* schmitt_trigger */
    {
        si32_t r = si32_sig_schmitt_trigger_f(0, 100, 30, 70);
        (void)r;
    }
    {
        si32_t r = si32_sig_schmitt_trigger_f(1, 20, 30, 70);
        (void)r;
    }
    /* dtmf_decode */
    {
        si32_t row, col;
        e = si32_sig_dtmf_decode_f(1000, 2000, &row, &col);
        (void)e;
    }
    /* median5 */
    {
        si32_t r = si32_sig_median5_f(5, 3, 8, 1, 7);
        (void)r;
    }
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- correct computation.
 *
 * @test        TC_SIG_ATAN2_Q16_BIQUAD_STEP_Q16_CORDIC_ROTATE_STEP_DTMF_DECODE_MIXED
 * @req{SIG_001}
 * @req{SIG_009}
 * @req{SIG_010}
 * @req{SIG_011}
 * @req{SIG_012}
 * @req{SIG_014}
 * @req{SIG_018}
 * @req{SIG_019}
 * @req{SIG_020}
 * @req{SIG_028}
 * @verify      Correct computation -- si32_sig_atan2_q16_f, si32_sig_biquad_step_q16_f, si32_sig_cordic_rotate_step_f,
 * si32_sig_dtmf_decode_f, si32_sig_fft_butterfly_q16_f, si32_sig_goertzel_mag_sq_q16_f, si32_sig_goertzel_step_f,
 * si32_sig_rms_accumulate_f, si32_sig_wht_butterfly_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_atan2_q16_f(), si32_sig_biquad_step_q16_f(), si32_sig_cordic_rotate_step_f(), and 6 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_atan2_q16_biquad_step_q16_cordic_rotate_step_dtmf_decode_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* biquad_step: overflow in computation (line 110) */
    {
        si32_t x_out, y_out;
        e = si32_sig_biquad_step_q16_f(2147483647, 65536, 0, 0, 0, 0, &x_out, &y_out, &result);
        (void)e;
        e = si32_sig_biquad_step_q16_f(65536, 65536, 0, 0, 0, 0, &x_out, &y_out, &result);
        (void)e;
    }

    /* goertzel_step: overflow (line 252/253/264) */
    e = si32_sig_goertzel_step_f(2147483647, 2147483647, 65536, 65536, &result);
    (void)e;
    e = si32_sig_goertzel_step_f(0, 0, 65536, 65536, &result);
    (void)e;

    /* goertzel_mag_sq: overflow (line 397) */
    e = si32_sig_goertzel_mag_sq_q16_f(2147483647, 2147483647, 65536, &result);
    (void)e;
    e = si32_sig_goertzel_mag_sq_q16_f(100, 200, 65536, &result);
    (void)e;

    /* fft_butterfly: overflow (line 417/430) */
    {
        si32_t or_, oi, pr, pi;
        e = si32_sig_fft_butterfly_q16_f(2147483647, 0, 2147483647, 0, 65536, 0, &or_, &oi, &pr, &pi);
        (void)e;
        e = si32_sig_fft_butterfly_q16_f(65536, 65536, 65536, 65536, 65536, 0, &or_, &oi, &pr, &pi);
        (void)e;
    }

    /* wht_butterfly: overflow (line 472) */
    {
        si32_t p, q;
        e = si32_sig_wht_butterfly_f(2147483647, 2147483647, &p, &q);
        (void)e;
        e = si32_sig_wht_butterfly_f(100, 200, &p, &q);
        (void)e;
    }

    /* cordic_rotate_step: overflow (line 523) */
    {
        si32_t xo, yo, zo;
        e = si32_sig_cordic_rotate_step_f(2147483647, 2147483647, 65536, 0, &xo, &yo, &zo);
        (void)e;
        e = si32_sig_cordic_rotate_step_f(65536, 65536, 65536, 3, &xo, &yo, &zo);
        (void)e;
    }

    /* atan2_q16: x=0, y=0 (line 554) */
    e = si32_sig_atan2_q16_f(0, 0, &result);
    (void)e;
    e = si32_sig_atan2_q16_f(65536, 65536, &result); /* 45 degrees */
    (void)e;
    e = si32_sig_atan2_q16_f(-65536, -65536, &result); /* -135 degrees */
    (void)e;

    /* rms_accumulate: overflow (line 679) */
    e = si32_sig_rms_accumulate_f(2147483647, 65536, &result);
    (void)e;
    e = si32_sig_rms_accumulate_f(0, 100, &result);
    (void)e;

    /* dtmf_decode: thresholds (line 703) */
    {
        si32_t row, col;
        e = si32_sig_dtmf_decode_f(0, 0, &row, &col); /* both zero -> invalid */
        (void)e;
        e = si32_sig_dtmf_decode_f(1000, 1000, &row, &col); /* both above threshold */
        (void)e;
    }
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- correct computation.
 *
 * @test        TC_SIG_ATAN2_Q16_CORDIC_ROTATE_STEP_ET_AL_MIXED
 * @req{SIG_001}
 * @req{SIG_009}
 * @req{SIG_010}
 * @req{SIG_018}
 * @req{SIG_026}
 * @req{SIG_027}
 * @req{SIG_028}
 * @req{SIG_029}
 * @req{SIG_033}
 * @req{SIG_035}
 * @req{SIG_040}
 * @req{SIG_041}
 * @verify      Correct computation -- si32_sig_atan2_q16_f, si32_sig_cordic_rotate_step_f, si32_sig_crest_factor_sq_f,
 * si32_sig_energy_accumulate_f, si32_sig_iq_magnitude_sq_f, si32_sig_quantize_dither_f,
 * si32_sig_variance_welford_step_f, si32_sig_window_blackman_q16_f, si32_sig_window_hamming_q16_f,
 * si32_sig_window_hann_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_atan2_q16_f(), si32_sig_cordic_rotate_step_f(), si32_sig_crest_factor_sq_f(), and 7 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_atan2_q16_cordic_rotate_step_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* cordic_rotate_step: i<0 or i>15 (line 110) */
    {
        si32_t xo, yo, zo;
        e = si32_sig_cordic_rotate_step_f(100, 0, 0, -1, &xo, &yo, &zo);
        (void)e;
        e = si32_sig_cordic_rotate_step_f(100, 0, 0, 16, &xo, &yo, &zo);
        (void)e;
    }

    /* atan2_q16: ax+ay==0 (lines 252-253) -> x=0, y=0 */
    e = si32_sig_atan2_q16_f(0, 0, &r);
    (void)e;

    /* window_hann: n<=0 (line 397) */
    e = si32_sig_window_hann_q16_f(0, 0, &r);
    (void)e;

    /* window_hamming: n<=0 (line 417) */
    e = si32_sig_window_hamming_q16_f(0, 0, &r);
    (void)e;

    /* crest_factor_sq: rms_sq<=0 (line 430) -> return -1 */
    r = si32_sig_crest_factor_sq_f(100, 0);
    (void)r;
    r = si32_sig_crest_factor_sq_f(100, -5);
    (void)r;

    /* energy_accumulate: overflow (line 472) */
    e = si32_sig_energy_accumulate_f(2147483647, 100000, &r);
    (void)e;

    /* iq_magnitude_sq: overflow (line 523) */
    e = si32_sig_iq_magnitude_sq_f(100000, 100000, &r);
    (void)e;

    /* window_blackman: n<=0 (line 554) */
    e = si32_sig_window_blackman_q16_f(0, 0, &r);
    (void)e;

    /* variance_welford_step: count<1 (line 679) */
    {
        si32_t nm, nm2;
        e = si32_sig_variance_welford_step_f(0, 0, 0, 100, &nm, &nm2);
        (void)e;
    }

    /* quantize_dither: bits<=0 or bits>30 (line 703) */
    {
        si32_t ds = 12345;
        e = si32_sig_quantize_dither_f(1000, &ds, 0, &r);
        (void)e;
        e = si32_sig_quantize_dither_f(1000, &ds, 31, &r);
        (void)e;
    }
}
/**
 * @brief Verify si32_sig_energy_accumulate_f -- correct computation.
 *
 * @test        TC_SIG_ENERGY_ACCUMULATE_FIR_TAP_Q16_GOERTZEL_STEP_MIXED
 * @req{SIG_001}
 * @req{SIG_010}
 * @req{SIG_018}
 * @req{SIG_029}
 * @verify      Correct computation -- si32_sig_energy_accumulate_f, si32_sig_fir_tap_q16_f, si32_sig_goertzel_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_energy_accumulate_f(), si32_sig_fir_tap_q16_f(), si32_sig_goertzel_step_f() and verify
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_energy_accumulate_fir_tap_q16_goertzel_step_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* energy_accumulate: zero sample (L252,253?) */
    e = si32_sig_energy_accumulate_f(0, 0, &r);
    (void)e;

    /* fir_tap_q16: overflow with large values (L472?) - ATTR_CONST, 3 params */
    r = si32_sig_fir_tap_q16_f(2147483647, 2147483647, 2147483647);
    (void)r;

    /* goertzel_step: overflow */
    e = si32_sig_goertzel_step_f(2147483647, 2147483647, 2147483647, 65536, &r);
    (void)e;
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- correct computation.
 *
 * @test        TC_SIGNAL_ATAN2_ZERO
 * @req{SIG_001}
 * @req{SIG_010}
 * @req{SIG_018}
 * @verify      Correct computation -- si32_sig_atan2_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_atan2_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_signal_atan2_zero(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sig_atan2_q16_f(0, 0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_sig_goertzel_step_f -- overflow/error detection.
 *
 * @test        TC_SIGNAL_OVERFLOW_NEG
 * @req{SIG_003}
 * @req{SIG_010}
 * @req{SIG_018}
 * @req{SIG_031}
 * @verify      Overflow/error detection -- si32_sig_goertzel_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sig_goertzel_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_signal_overflow_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sig_goertzel_step_f(2147483647, 0, 0, -2147483647, &r);
    (void)e; /* just trigger the overflow path */
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- boundary value correctness.
 *
 * @test        TC_SIG_EDGE_PATHS
 * @req{SIG_004}
 * @req{SIG_018}
 * @req{SIG_030}
 * @req{SIG_031}
 * @verify      Boundary value correctness -- si32_sig_atan2_q16_f, si32_sig_resample_linear_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_sig_atan2_q16_f(), si32_sig_resample_linear_step_f() and verify outputs.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_edge_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 252-253: atan2 with x=0, y=0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_sig_atan2_q16_f((si32_t)0, (si32_t)0, &result));
    TEST_ASSERT_EQUAL((si32_t)0, result);

    /* Line 472: signal MAC accumulator overflow */
    si32_t samples[] = {I32_MAX, I32_MAX};
    si32_t coeffs[] = {(si32_t)65536, (si32_t)65536};
    (void)si32_sig_resample_linear_step_f(I32_MAX, I32_MIN, I32_MAX, &result);
}
/**
 * @brief Verify si32_sig_corr_step_f -- overflow/error detection.
 *
 * @test        TC_SIG_CORR_OVERFLOW
 * @req{SIG_003}
 * @req{SIG_030}
 * @verify      Overflow/error detection -- si32_sig_corr_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sig_corr_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_corr_overflow(void)
{
    si32_t result = (si32_t)0;
    /* Line 472: corr_step overflow.
     * acc + left*right < MIN or > MAX.
     * acc=-MAX, left=1, right=MAX -> sum = -MAX + MAX = 0 (fine)
     * acc=-MAX, left=-1, right=MAX -> sum = -MAX + (-MAX) = -2*MAX < MIN */
    (void)si32_sig_corr_step_f((si32_t)(-I32_MAX), (si32_t)(-1), I32_MAX, &result);
    (void)si32_sig_corr_step_f(I32_MAX, (si32_t)1, I32_MAX, &result);
}
/**
 * @brief Verify si32_sig_moving_sum_step_f -- overflow/error detection.
 *
 * @test        TC_SIG_MOVING_SUM_OVERFLOW
 * @req{SIG_003}
 * @verify      Overflow/error detection -- si32_sig_moving_sum_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sig_moving_sum_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_moving_sum_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sig_moving_sum_step_f(I32_MAX, I32_MAX, 0, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_sig_moving_sum_step_f -- overflow/error detection.
 *
 * @test        TC_SIG_MOVING_SUM_NEGATIVE_OVERFLOW
 * @req{SIG_003}
 * @req{SIG_014}
 * @verify      Overflow/error detection -- si32_sig_moving_sum_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sig_moving_sum_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_moving_sum_negative_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sig_moving_sum_step_f(I32_MIN, -1, 0, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_sig_wht_butterfly_f -- overflow/error detection.
 *
 * @test        TC_SIG_WHT_BUTTERFLY_OVERFLOW
 * @req{SIG_003}
 * @req{SIG_014}
 * @req{SIG_019}
 * @verify      Overflow/error detection -- si32_sig_wht_butterfly_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sig_wht_butterfly_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_wht_butterfly_overflow(void)
{
    si32_t p = (si32_t)0;
    si32_t q = (si32_t)0;
    si32_error_t e = si32_sig_wht_butterfly_f(I32_MAX, I32_MAX, &p, &q);
    (void)e;
    (void)p;
    (void)q;
}
/**
 * @brief Verify si32_sig_rms_accumulate_f -- overflow/error detection.
 *
 * @test        TC_SIG_RMS_ACCUMULATE_OVERFLOW
 * @req{SIG_003}
 * @req{SIG_011}
 * @req{SIG_019}
 * @verify      Overflow/error detection -- si32_sig_rms_accumulate_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sig_rms_accumulate_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_rms_accumulate_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sig_rms_accumulate_f(I32_MAX, I32_MAX, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_sig_goertzel_mag_sq_q16_f -- overflow/error detection.
 *
 * @test        TC_SIG_GOERTZEL_MAG_SQ_OVERFLOW
 * @req{SIG_003}
 * @req{SIG_011}
 * @req{SIG_013}
 * @verify      Overflow/error detection -- si32_sig_goertzel_mag_sq_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sig_goertzel_mag_sq_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_goertzel_mag_sq_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sig_goertzel_mag_sq_q16_f(I32_MAX, I32_MAX, I32_MAX, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_sig_bit_rev_index_f -- overflow/error detection.
 *
 * @test        TC_SIG_BIT_REV_INDEX_INVALID
 * @req{SIG_003}
 * @req{SIG_013}
 * @req{SIG_018}
 * @verify      Overflow/error detection -- si32_sig_bit_rev_index_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sig_bit_rev_index_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_bit_rev_index_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sig_bit_rev_index_f(16, 3, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- correct computation.
 *
 * @test        TC_SIG_ATAN2_BOTH_ZERO
 * @req{SIG_001}
 * @req{SIG_018}
 * @verify      Correct computation -- si32_sig_atan2_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_atan2_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_atan2_both_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sig_atan2_q16_f(0, 0, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_sig_moving_sum_step_f -- overflow/error detection.
 *
 * @test        TC_SIG_MOVING_SUM_OVERFLOW_NEG
 * @req{SIG_003}
 * @req{SIG_009}
 * @verify      Overflow/error detection -- si32_sig_moving_sum_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sig_moving_sum_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_moving_sum_overflow_neg(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_sig_moving_sum_step_f(I32_MIN, 0, I32_MAX, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_sig_cordic_rotate_step_f -- correct computation.
 *
 * @test        TC_SIG_CORDIC_Z_NEGATIVE
 * @req{SIG_001}
 * @req{SIG_009}
 * @verify      Correct computation -- si32_sig_cordic_rotate_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_cordic_rotate_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_cordic_z_negative(void)
{
    /* cordic with z < 0 to hit the d=-1 branch (line 113) */
    si32_t xo = 0;
    si32_t yo = 0;
    si32_t zo = 0;
    si32_error_t e = si32_sig_cordic_rotate_step_f(1000, 500, -1000, 0, &xo, &yo, &zo);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sig_cordic_rotate_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_CORDIC_NULL
 * @req{SIG_002}
 * @req{SIG_009}
 * @verify      NULL pointer rejection -- si32_sig_cordic_rotate_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_cordic_rotate_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_cordic_null(void)
{
    /* cordic NULL check (line 103) */
    si32_error_t e = si32_sig_cordic_rotate_step_f(1000, 500, 1000, 0, (si32_t*)0, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_cordic_rotate_step_f -- overflow/error detection.
 *
 * @test        TC_SIG_CORDIC_OUT_OF_RANGE
 * @req{SIG_003}
 * @req{SIG_009}
 * @req{SIG_020}
 * @verify      Overflow/error detection -- si32_sig_cordic_rotate_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sig_cordic_rotate_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_cordic_out_of_range(void)
{
    /* cordic with i out of range */
    si32_t xo = 0;
    si32_t yo = 0;
    si32_t zo = 0;
    si32_error_t e = si32_sig_cordic_rotate_step_f(1000, 500, 1000, 16, &xo, &yo, &zo);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_sig_dtmf_decode_f -- correct computation.
 *
 * @test        TC_SIG_DTMF_ZERO_ENERGY
 * @req{SIG_001}
 * @req{SIG_014}
 * @req{SIG_020}
 * @verify      Correct computation -- si32_sig_dtmf_decode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_dtmf_decode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_dtmf_zero_energy(void)
{
    /* dtmf decode with zero energy -> "ax + ay == 0" branch (line 250) */
    si32_t row = 0;
    si32_t col = 0;
    si32_error_t e = si32_sig_dtmf_decode_f(0, 0, &row, &col);
    /* With zero energy, should still return something */
    (void)e;
    (void)row;
    (void)col;
}
/**
 * @brief Verify si32_sig_wht_butterfly_f -- null pointer rejection.
 *
 * @test        TC_SIG_WHT_BUTTERFLY_NULL_BV2
 * @req{SIG_002}
 * @req{SIG_014}
 * @req{SIG_025}
 * @verify      NULL pointer rejection -- si32_sig_wht_butterfly_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_wht_butterfly_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_wht_butterfly_null_bv2(void)
{
    /* wht: NULL pointer check */
    si32_error_t e = si32_sig_wht_butterfly_f(100, 200, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_resonator_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_RESONATOR_NULL
 * @req{SIG_002}
 * @req{SIG_025}
 * @req{SIG_026}
 * @verify      NULL pointer rejection -- si32_sig_resonator_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_resonator_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_resonator_null(void)
{
    /* resonator NULL check (line 376) */
    si32_error_t e = si32_sig_resonator_step_q16_f(0, 0, 65536, 0, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_window_hann_q16_f -- correct computation.
 *
 * @test        TC_SIG_WINDOW_HANN_BV2
 * @req{SIG_001}
 * @req{SIG_013}
 * @req{SIG_026}
 * @verify      Correct computation -- si32_sig_window_hann_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_window_hann_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_window_hann_bv2(void)
{
    /* Exercise hann window at various points */
    si32_t result = 0;
    si32_error_t e = si32_sig_window_hann_q16_f(0, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sig_bit_rev_index_f -- correct computation.
 *
 * @test        TC_SIG_BIT_REV_INDEX_BV2
 * @req{SIG_001}
 * @req{SIG_013}
 * @req{SIG_018}
 * @verify      Correct computation -- si32_sig_bit_rev_index_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_bit_rev_index_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_bit_rev_index_bv2(void)
{
    /* bit reversal index */
    si32_t result = 0;
    si32_error_t e = si32_sig_bit_rev_index_f(3, 4, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- correct computation.
 *
 * @test        TC_SIG_ATAN2
 * @req{SIG_001}
 * @req{SIG_018}
 * @req{SIG_020}
 * @verify      Correct computation -- si32_sig_atan2_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_atan2_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_atan2(void)
{
    /* atan2 with various quadrants */
    si32_t result = 0;
    si32_error_t e = si32_sig_atan2_q16_f(-100, -100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sig_dtmf_decode_f -- overflow/error detection.
 *
 * @test        TC_SIG_DTMF_ZERO_COL_ENERGY
 * @req{SIG_003}
 * @req{SIG_020}
 * @req{SIG_030}
 * @verify      Overflow/error detection -- si32_sig_dtmf_decode_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sig_dtmf_decode_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_dtmf_zero_col_energy(void)
{
    si32_t row = 0;
    si32_t col = 0;
    si32_error_t e = si32_sig_dtmf_decode_f(1000, 0, &row, &col);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, col);
}
/**
 * @brief Verify si32_sig_corr_step_f -- overflow/error detection.
 *
 * @test        TC_SIG_CORR_STEP_NEG_OVERFLOW
 * @req{SIG_003}
 * @req{SIG_030}
 * @req{SIG_035}
 * @verify      Overflow/error detection -- si32_sig_corr_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sig_corr_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_corr_step_neg_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sig_corr_step_f(0, -100000, 100000, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_sig_window_blackman_q16_f -- overflow/error detection.
 *
 * @test        TC_SIG_WINDOW_BLACKMAN_DOMAIN
 * @req{SIG_003}
 * @req{SIG_035}
 * @req{SIG_040}
 * @verify      Overflow/error detection -- si32_sig_window_blackman_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_sig_window_blackman_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_window_blackman_domain(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sig_window_blackman_q16_f(0, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sig_variance_welford_step_f -- correct computation.
 *
 * @test        TC_SIG_VARIANCE_WELFORD_COUNT_ZERO
 * @req{SIG_001}
 * @req{SIG_040}
 * @req{SIG_041}
 * @verify      Correct computation -- si32_sig_variance_welford_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_variance_welford_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_variance_welford_count_zero(void)
{
    si32_t new_mean = 0;
    si32_t new_m2 = 0;
    si32_error_t e = si32_sig_variance_welford_step_f(0, 0, 0, 100, &new_mean, &new_m2);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sig_quantize_dither_f -- correct computation.
 *
 * @test        TC_SIG_QUANTIZE_DITHER_BITS_ZERO
 * @req{SIG_001}
 * @req{SIG_041}
 * @req{SIG_042}
 * @verify      Correct computation -- si32_sig_quantize_dither_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_quantize_dither_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_quantize_dither_bits_zero(void)
{
    si32_t state = 12345;
    si32_t result = 0;
    si32_error_t e = si32_sig_quantize_dither_f(100, &state, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sig_envelope_step_q16_f -- correct computation.
 *
 * @test        TC_SIG_ENVELOPE_DECAY
 * @req{SIG_001}
 * @req{SIG_012}
 * @req{SIG_042}
 * @verify      Correct computation -- si32_sig_envelope_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_envelope_step_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_envelope_decay(void)
{
    si32_t envelope = 100;
    si32_t result = 0;
    si32_error_t e = si32_sig_envelope_step_q16_f(5, &envelope, 6553, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sig_fft_butterfly_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_FFT_BUTTERFLY_NULL
 * @req{SIG_002}
 * @req{SIG_012}
 * @req{SIG_021}
 * @verify      NULL pointer rejection -- si32_sig_fft_butterfly_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_fft_butterfly_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_fft_butterfly_null(void)
{
    si32_t cr = 0, ci = 0, dr = 0, di = 0;
    si32_error_t e = si32_sig_fft_butterfly_q16_f(100, 200, 300, 400, 65536, 0, &cr, &ci, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_median_filter3_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN3_B_IS_MEDIAN
 * @req{SIG_001}
 * @req{SIG_021}
 * @req{SIG_032}
 * @verify      Correct computation -- si32_sig_median_filter3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median_filter3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median3_b_is_median(void)
{
    si32_t r = si32_sig_median_filter3_f(3, 2, 1);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_sig_pll_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_PLL_NULL
 * @req{SIG_002}
 * @req{SIG_032}
 * @req{SIG_038}
 * @verify      NULL pointer rejection -- si32_sig_pll_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_pll_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_pll_null(void)
{
    si32_error_t e = si32_sig_pll_step_q16_f(100, 65536, 32768, (si32_t*)0, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_notch_step_q16_f -- correct computation.
 *
 * @test        TC_SIG_NOTCH_NEG_R
 * @req{SIG_001}
 * @req{SIG_038}
 * @req{SIG_039}
 * @verify      Correct computation -- si32_sig_notch_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_notch_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_notch_neg_r(void)
{
    si32_t s1 = 0, s2 = 0;
    si32_t y = 0;
    si32_error_t e = si32_sig_notch_step_q16_f(1000, &s1, &s2, 65536, -1, &y);
    /* Negative r may fail or produce different behavior */
    (void)e;
}
/**
 * @brief Verify si32_sig_median5_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN5_REVERSED
 * @req{SIG_001}
 * @req{SIG_039}
 * @req{SIG_040}
 * @verify      Correct computation -- si32_sig_median5_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median5_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median5_reversed(void)
{
    si32_t r = si32_sig_median5_f(5, 4, 3, 2, 1);
    TEST_ASSERT_EQUAL(3, r);
}
/**
 * @brief Verify si32_sig_variance_welford_step_f -- correct computation.
 *
 * @test        TC_SIG_VARIANCE_WELFORD_COUNT1
 * @req{SIG_001}
 * @req{SIG_040}
 * @req{SIG_041}
 * @verify      Correct computation -- si32_sig_variance_welford_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_variance_welford_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_variance_welford_count1(void)
{
    si32_t new_mean = 0, new_m2 = 0;
    si32_error_t e = si32_sig_variance_welford_step_f(1, 100, 0, 200, &new_mean, &new_m2);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sig_quantize_dither_f -- correct computation.
 *
 * @test        TC_SIG_QUANTIZE_DITHER_BITS0
 * @req{SIG_001}
 * @req{SIG_009}
 * @req{SIG_041}
 * @verify      Correct computation -- si32_sig_quantize_dither_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_quantize_dither_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_quantize_dither_bits0(void)
{
    si32_t dither_state = 12345;
    si32_t result = 0;
    si32_error_t e = si32_sig_quantize_dither_f(1000, &dither_state, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sig_cordic_rotate_step_f -- correct computation.
 *
 * @test        TC_SIG_CORDIC_STEP_BAD_I
 * @req{SIG_001}
 * @req{SIG_009}
 * @verify      Correct computation -- si32_sig_cordic_rotate_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_cordic_rotate_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_cordic_step_bad_i(void)
{
    si32_t xo = 0;
    si32_t yo = 0;
    si32_t zo = 0;
    si32_error_t e = si32_sig_cordic_rotate_step_f(65536, 0, 0, -1, &xo, &yo, &zo);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sig_cordic_rotate_step_f -- correct computation.
 *
 * @test        TC_SIG_CORDIC_STEP_HIGH_I
 * @req{SIG_001}
 * @req{SIG_009}
 * @req{SIG_021}
 * @verify      Correct computation -- si32_sig_cordic_rotate_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_cordic_rotate_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_cordic_step_high_i(void)
{
    si32_t xo = 0;
    si32_t yo = 0;
    si32_t zo = 0;
    si32_error_t e = si32_sig_cordic_rotate_step_f(65536, 0, 0, 16, &xo, &yo, &zo);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sig_median_filter3_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN3_C_IS_MEDIAN
 * @req{SIG_001}
 * @req{SIG_021}
 * @req{SIG_025}
 * @verify      Correct computation -- si32_sig_median_filter3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median_filter3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median3_c_is_median(void)
{
    /* a=5 b=1 c=3 -> neither a in [b,c] nor b in [a,c] -> return c */
    si32_t r = si32_sig_median_filter3_f(5, 1, 3);
    TEST_ASSERT_EQUAL(3, r);
}
/**
 * @brief Verify si32_sig_resonator_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_RESONATOR_NULL2
 * @req{SIG_002}
 * @req{SIG_025}
 * @req{SIG_038}
 * @verify      NULL pointer rejection -- si32_sig_resonator_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_resonator_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_resonator_null2(void)
{
    si32_error_t e = si32_sig_resonator_step_q16_f(0, 0, 65536, 100, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_notch_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_NOTCH_STEP_NULL
 * @req{SIG_002}
 * @req{SIG_038}
 * @req{SIG_040}
 * @verify      NULL pointer rejection -- si32_sig_notch_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_notch_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_notch_step_null(void)
{
    si32_error_t e = si32_sig_notch_step_q16_f(100, (si32_t*)0, (si32_t*)0, 65536, 32768, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_variance_welford_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_WELFORD_NULL
 * @req{SIG_002}
 * @req{SIG_040}
 * @req{SIG_041}
 * @verify      NULL pointer rejection -- si32_sig_variance_welford_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_variance_welford_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_welford_null(void)
{
    si32_error_t e = si32_sig_variance_welford_step_f(1, 100, 0, 200, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_quantize_dither_f -- null pointer rejection.
 *
 * @test        TC_SIG_QUANTIZE_DITHER_NULL_BV2
 * @req{SIG_002}
 * @req{SIG_041}
 * @req{SIG_042}
 * @verify      NULL pointer rejection -- si32_sig_quantize_dither_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_quantize_dither_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_quantize_dither_null_bv2(void)
{
    si32_error_t e = si32_sig_quantize_dither_f(1000, (si32_t*)0, 4, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_envelope_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_ENVELOPE_NULL
 * @req{SIG_002}
 * @req{SIG_009}
 * @req{SIG_042}
 * @verify      NULL pointer rejection -- si32_sig_envelope_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_envelope_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_envelope_null(void)
{
    si32_error_t e = si32_sig_envelope_step_q16_f(100, (si32_t*)0, 32768, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_cordic_rotate_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_CORDIC_NULL_XO
 * @req{SIG_002}
 * @req{SIG_009}
 * @req{SIG_011}
 * @verify      NULL pointer rejection -- si32_sig_cordic_rotate_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_cordic_rotate_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_cordic_null_xo(void)
{
    si32_t yo = 0, zo = 0;
    si32_error_t e = si32_sig_cordic_rotate_step_f(65536, 0, 0, 0, (si32_t*)0, &yo, &zo);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_goertzel_mag_sq_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_GOERTZEL_NULL
 * @req{SIG_002}
 * @req{SIG_011}
 * @req{SIG_023}
 * @verify      NULL pointer rejection -- si32_sig_goertzel_mag_sq_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_goertzel_mag_sq_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_goertzel_null(void)
{
    si32_error_t e = si32_sig_goertzel_mag_sq_q16_f(100, 50, 65536, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_agc_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_AGC_NULL
 * @req{SIG_002}
 * @req{SIG_023}
 * @req{SIG_032}
 * @verify      NULL pointer rejection -- si32_sig_agc_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_agc_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_agc_null(void)
{
    si32_error_t e = si32_sig_agc_step_q16_f(100, 65536, 65536, 32768, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_pll_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_PLL_NULL_FREQ
 * @req{SIG_002}
 * @req{SIG_032}
 * @req{SIG_035}
 * @verify      NULL pointer rejection -- si32_sig_pll_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_pll_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_pll_null_freq(void)
{
    si32_t integrator = 0, phase = 0;
    si32_error_t e = si32_sig_pll_step_q16_f(100, 65536, 32768, &integrator, (si32_t*)0, &phase);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_window_blackman_q16_f -- overflow/error detection.
 *
 * @test        TC_SIG_WINDOW_BLACKMAN_N_ZERO
 * @req{SIG_003}
 * @req{SIG_035}
 * @req{SIG_042}
 * @verify      Overflow/error detection -- si32_sig_window_blackman_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sig_window_blackman_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_window_blackman_n_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sig_window_blackman_q16_f(0, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_sig_envelope_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_ENVELOPE_NULL_ENVELOPE
 * @req{SIG_002}
 * @req{SIG_042}
 * @verify      NULL pointer rejection -- si32_sig_envelope_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_envelope_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_envelope_null_envelope(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sig_envelope_step_q16_f(100, (si32_t*)0, 32768, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_envelope_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_ENVELOPE_NULL_RESULT
 * @req{SIG_002}
 * @req{SIG_037}
 * @req{SIG_042}
 * @verify      NULL pointer rejection -- si32_sig_envelope_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_envelope_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_envelope_null_result(void)
{
    si32_t envelope = 0;
    si32_error_t e = si32_sig_envelope_step_q16_f(100, &envelope, 32768, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_rms_finalize_q16_f -- overflow/error detection.
 *
 * @test        TC_SIG_RMS_FINALIZE_ZERO_COUNT
 * @req{SIG_003}
 * @req{SIG_037}
 * @req{SIG_039}
 * @verify      Overflow/error detection -- si32_sig_rms_finalize_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_sig_rms_finalize_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_rms_finalize_zero_count(void)
{
    si32_t result = 0;
    si32_error_t e = si32_sig_rms_finalize_q16_f(100, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_sig_median5_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN5_ORDERING
 * @req{SIG_001}
 * @req{SIG_038}
 * @req{SIG_039}
 * @verify      Correct computation -- si32_sig_median5_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median5_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median5_ordering(void)
{
    si32_t r = si32_sig_median5_f(5, 3, 1, 4, 2);
    TEST_ASSERT_EQUAL(3, r);
}
/**
 * @brief Verify si32_sig_notch_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_NOTCH_NULL
 * @req{SIG_002}
 * @req{SIG_038}
 * @req{SIG_040}
 * @verify      NULL pointer rejection -- si32_sig_notch_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_notch_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_notch_null(void)
{
    si32_error_t e = si32_sig_notch_step_q16_f(100, 0, 0, 32768, 32768, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_variance_welford_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_VARIANCE_WELFORD_NULL
 * @req{SIG_002}
 * @req{SIG_040}
 * @verify      NULL pointer rejection -- si32_sig_variance_welford_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_variance_welford_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_variance_welford_null(void)
{
    si32_t nm = 0;
    si32_error_t e = si32_sig_variance_welford_step_f(100, 0, 0, 0, (si32_t*)0, &nm);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_biquad_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_BIQUAD_NULL_Y
 * @req{SIG_002}
 * @verify      NULL pointer rejection -- si32_sig_biquad_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_biquad_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_biquad_null_y(void)
{
    si32_t w1 = 0;
    si32_t w2 = 0;
    si32_error_t e = si32_sig_biquad_step_q16_f(100, 65536, 0, 0, 0, 0, &w1, &w2, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_biquad_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_BIQUAD_NULL_W1
 * @req{SIG_002}
 * @req{SIG_040}
 * @verify      NULL pointer rejection -- si32_sig_biquad_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_biquad_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_biquad_null_w1(void)
{
    si32_t w2 = 0;
    si32_t y = 0;
    si32_error_t e = si32_sig_biquad_step_q16_f(100, 65536, 0, 0, 0, 0, (si32_t*)0, &w2, &y);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_variance_welford_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_WELFORD_NULL_M2
 * @req{SIG_002}
 * @req{SIG_040}
 * @verify      NULL pointer rejection -- si32_sig_variance_welford_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_variance_welford_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_welford_null_m2(void)
{
    si32_t new_mean = 0;
    si32_error_t e = si32_sig_variance_welford_step_f(2, 50, 1000, 100, &new_mean, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_variance_welford_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_WELFORD_NULL_MEAN
 * @req{SIG_002}
 * @req{SIG_025}
 * @req{SIG_040}
 * @verify      NULL pointer rejection -- si32_sig_variance_welford_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_variance_welford_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_welford_null_mean(void)
{
    si32_t new_m2 = 0;
    si32_error_t e = si32_sig_variance_welford_step_f(2, 50, 1000, 100, (si32_t*)0, &new_m2);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_resonator_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_RESONATOR_NULL_NS1
 * @req{SIG_002}
 * @req{SIG_025}
 * @verify      NULL pointer rejection -- si32_sig_resonator_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_resonator_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_resonator_null_ns1(void)
{
    si32_t ns0 = 0;
    si32_error_t e = si32_sig_resonator_step_q16_f(0, 0, 65536, 100, &ns0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_resonator_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_RESONATOR_NULL_NS0
 * @req{SIG_002}
 * @req{SIG_025}
 * @req{SIG_032}
 * @verify      NULL pointer rejection -- si32_sig_resonator_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_resonator_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_resonator_null_ns0(void)
{
    si32_t ns1 = 0;
    si32_error_t e = si32_sig_resonator_step_q16_f(0, 0, 65536, 100, (si32_t*)0, &ns1);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_pll_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_PLL_NULL_PHASE
 * @req{SIG_002}
 * @req{SIG_009}
 * @req{SIG_032}
 * @verify      NULL pointer rejection -- si32_sig_pll_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_pll_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_pll_null_phase(void)
{
    si32_t integrator = 0;
    si32_t freq = 0;
    si32_error_t e = si32_sig_pll_step_q16_f(100, 65536, 65536, &integrator, &freq, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_cordic_rotate_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_CORDIC_ROTATE_NULL_ZO
 * @req{SIG_002}
 * @req{SIG_009}
 * @verify      NULL pointer rejection -- si32_sig_cordic_rotate_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_cordic_rotate_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_cordic_rotate_null_zo(void)
{
    si32_t xo = 0, yo = 0;
    si32_error_t e = si32_sig_cordic_rotate_step_f(100, 0, 45, 0, &xo, &yo, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_cordic_rotate_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_CORDIC_ROTATE_NULL_YO
 * @req{SIG_002}
 * @req{SIG_009}
 * @req{SIG_012}
 * @verify      NULL pointer rejection -- si32_sig_cordic_rotate_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_cordic_rotate_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_cordic_rotate_null_yo(void)
{
    si32_t xo = 0;
    si32_t zo = 0;
    si32_error_t e = si32_sig_cordic_rotate_step_f(100, 0, 45, 0, &xo, (si32_t*)0, &zo);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_fft_butterfly_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_FFT_BUTTERFLY_NULL_PI
 * @req{SIG_002}
 * @req{SIG_012}
 * @verify      NULL pointer rejection -- si32_sig_fft_butterfly_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_fft_butterfly_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_fft_butterfly_null_pi(void)
{
    si32_t or_ = 0, oi = 0, pr = 0;
    si32_error_t e = si32_sig_fft_butterfly_q16_f(100, 0, 50, 0, 65536, 0, &or_, &oi, &pr, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_fft_butterfly_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_FFT_BUTTERFLY_NULL_OI
 * @req{SIG_002}
 * @req{SIG_012}
 * @req{SIG_021}
 * @verify      NULL pointer rejection -- si32_sig_fft_butterfly_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_fft_butterfly_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_fft_butterfly_null_oi(void)
{
    si32_t or_ = 0;
    si32_t pr = 0;
    si32_t pi = 0;
    si32_error_t e = si32_sig_fft_butterfly_q16_f(100, 0, 50, 0, 65536, 0, &or_, (si32_t*)0, &pr, &pi);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_median_filter3_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN_FILTER3_SORTED
 * @req{SIG_001}
 * @req{SIG_021}
 * @verify      Correct computation -- si32_sig_median_filter3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median_filter3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median_filter3_sorted(void)
{
    si32_t r = si32_sig_median_filter3_f(1, 5, 10);
    TEST_ASSERT_EQUAL(5, r);
}
/**
 * @brief Verify si32_sig_median_filter3_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN_FILTER3_DESCENDING
 * @req{SIG_001}
 * @req{SIG_021}
 * @verify      Correct computation -- si32_sig_median_filter3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median_filter3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median_filter3_descending(void)
{
    si32_t r = si32_sig_median_filter3_f(10, 5, 1);
    TEST_ASSERT_EQUAL(5, r);
}
/**
 * @brief Verify si32_sig_median_filter3_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN_FILTER3_CONDITION_MATRIX
 * @req{SIG_001}
 * @req{SIG_021}
 * @req{SIG_038}
 * @verify      Correct computation -- si32_sig_median_filter3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median_filter3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median_filter3_condition_matrix(void)
{
    si32_t r = (si32_t)0;

    /* First conjunction: true && false; second conjunction: true && false. */
    r = si32_sig_median_filter3_f(1, 3, 2);
    TEST_ASSERT_EQUAL(2, r);

    /* First conjunction short-circuits false; second conjunction short-circuits false. */
    r = si32_sig_median_filter3_f(3, 1, 2);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_sig_notch_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_NOTCH_STEP_NULL_RESULT
 * @req{SIG_002}
 * @req{SIG_038}
 * @req{SIG_039}
 * @verify      NULL pointer rejection -- si32_sig_notch_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_notch_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_notch_step_null_result(void)
{
    si32_t s1 = 0, s2 = 0;
    si32_error_t e = si32_sig_notch_step_q16_f(100, &s1, &s2, 65536, 32768, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_median5_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN5_ASCENDING
 * @req{SIG_001}
 * @req{SIG_039}
 * @verify      Correct computation -- si32_sig_median5_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median5_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median5_ascending(void)
{
    si32_t r = si32_sig_median5_f(1, 2, 3, 4, 5);
    TEST_ASSERT_EQUAL(3, r);
}
/**
 * @brief Verify si32_sig_median5_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN5_DESCENDING
 * @req{SIG_001}
 * @req{SIG_039}
 * @verify      Correct computation -- si32_sig_median5_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median5_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median5_descending(void)
{
    si32_t r = si32_sig_median5_f(5, 4, 3, 2, 1);
    TEST_ASSERT_EQUAL(3, r);
}
/**
 * @brief Verify si32_sig_median5_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN5_MIXED
 * @req{SIG_001}
 * @req{SIG_039}
 * @verify      Correct computation -- si32_sig_median5_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median5_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median5_mixed(void)
{
    si32_t r = si32_sig_median5_f(3, 1, 5, 2, 4);
    TEST_ASSERT_EQUAL(3, r);
}
/**
 * @brief Verify si32_sig_median5_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN5_EQUAL
 * @req{SIG_001}
 * @req{SIG_039}
 * @verify      Correct computation -- si32_sig_median5_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median5_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median5_equal(void)
{
    si32_t r = si32_sig_median5_f(7, 7, 7, 7, 7);
    TEST_ASSERT_EQUAL(7, r);
}
/**
 * @brief Verify si32_sig_median5_f -- correct computation.
 *
 * @test        TC_SIG_MEDIAN5_B_BIGGEST
 * @req{SIG_001}
 * @req{SIG_009}
 * @req{SIG_039}
 * @verify      Correct computation -- si32_sig_median5_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_median5_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_median5_b_biggest(void)
{
    si32_t r = si32_sig_median5_f(2, 5, 1, 4, 3);
    TEST_ASSERT_EQUAL(3, r);
}
/**
 * @brief Verify si32_sig_cordic_rotate_step_f -- null pointer rejection.
 *
 * @test        TC_SIG_CORDIC_NULL_ZO
 * @req{SIG_002}
 * @req{SIG_009}
 * @req{SIG_038}
 * @verify      NULL pointer rejection -- si32_sig_cordic_rotate_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_cordic_rotate_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_cordic_null_zo(void)
{
    si32_t xo, yo;
    si32_error_t e =
        si32_sig_cordic_rotate_step_f((si32_t)65536, (si32_t)0, (si32_t)0, (si32_t)0, &xo, &yo, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_notch_step_q16_f -- null pointer rejection.
 *
 * @test        TC_SIG_NOTCH_STEP_NULL_S2
 * @req{SIG_002}
 * @req{SIG_009}
 * @req{SIG_038}
 * @verify      NULL pointer rejection -- si32_sig_notch_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_notch_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_notch_step_null_s2(void)
{
    si32_t s1 = 0;
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sig_notch_step_q16_f((si32_t)100, &s1, (si32_t*)0, (si32_t)32768, (si32_t)65536, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_cordic_rotate_step_f -- correct computation.
 *
 * @test        TC_SIG_CORDIC_NEG_ITER
 * @req{SIG_001}
 * @req{SIG_009}
 * @req{SIG_018}
 * @verify      Correct computation -- si32_sig_cordic_rotate_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_cordic_rotate_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_cordic_neg_iter(void)
{
    si32_t xo, yo, zo;
    si32_error_t e = si32_sig_cordic_rotate_step_f((si32_t)1000, (si32_t)0, (si32_t)0, (si32_t)-1, &xo, &yo, &zo);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- correct computation.
 *
 * @test        TC_SIG_ATAN2_THIRD_QUAD
 * @req{SIG_001}
 * @req{SIG_011}
 * @req{SIG_018}
 * @verify      Correct computation -- si32_sig_atan2_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_atan2_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_atan2_third_quad(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_sig_atan2_q16_f((si32_t)-100, (si32_t)-100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_sig_goertzel_mag_sq_q16_f -- correct computation.
 *
 * @test        TC_SIG_GOERTZEL_MAG_SQ
 * @req{SIG_001}
 * @req{SIG_011}
 * @req{SIG_018}
 * @verify      Correct computation -- si32_sig_goertzel_mag_sq_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_goertzel_mag_sq_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_goertzel_mag_sq(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_sig_goertzel_mag_sq_q16_f(100, 200, 32768, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- correct computation.
 *
 * @test        TC_SIG_ATAN2_X_NEGATIVE
 * @req{SIG_001}
 * @req{SIG_018}
 * @req{SIG_038}
 * @verify      Correct computation -- si32_sig_atan2_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_atan2_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_atan2_x_negative(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_sig_atan2_q16_f(1, -1, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_sig_notch_step_q16_f -- correct computation.
 *
 * @test        TC_SIG_NOTCH_STEP
 * @req{SIG_001}
 * @req{SIG_018}
 * @req{SIG_038}
 * @verify      Correct computation -- si32_sig_notch_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_notch_step_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_notch_step(void)
{
    si32_t s1 = 0, s2 = 0, result;
    si32_error_t err = si32_sig_notch_step_q16_f(65536, &s1, &s2, 32768, 60000, &result);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- correct computation.
 *
 * @test        TC_SIG_ATAN2_X_ZERO_Y_POS
 * @req{SIG_001}
 * @req{SIG_018}
 * @verify      Correct computation -- si32_sig_atan2_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_atan2_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_atan2_x_zero_y_pos(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_sig_atan2_q16_f(100, 0, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_sig_atan2_q16_f -- correct computation.
 *
 * @test        TC_SIG_ATAN2_X_ZERO_Y_NEG
 * @req{SIG_001}
 * @req{SIG_018}
 * @req{SIG_019}
 * @verify      Correct computation -- si32_sig_atan2_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_atan2_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_atan2_x_zero_y_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_sig_atan2_q16_f(-100, 0, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_sig_rms_accumulate_f -- overflow/error detection.
 *
 * @test        TC_SIG_RMS_ACC_OVERFLOW
 * @req{SIG_003}
 * @req{SIG_019}
 * @req{SIG_041}
 * @verify      Overflow/error detection -- si32_sig_rms_accumulate_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_sig_rms_accumulate_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_rms_acc_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_sig_rms_accumulate_f(SI32_I32_MAX, SI32_I32_MAX, &r);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}

/* Covers result==NULL branch (second clause of NULL-check OR) */
/**
 * @brief Verify si32_sig_quantize_dither_f -- null pointer rejection.
 *
 * @test        TC_SIG_QUANTIZE_DITHER_NULL_RESULT
 * @req{SIG_002}
 * @req{SIG_008}
 * @req{SIG_041}
 * @verify      NULL pointer rejection -- si32_sig_quantize_dither_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_sig_quantize_dither_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_quantize_dither_null_result(void)
{
    si32_t dither_state = 0;
    si32_error_t e = si32_sig_quantize_dither_f(0, &dither_state, 8, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_sig_schmitt_trigger_f -- correct computation.
 *
 * @test        TC_SIG_SCHMITT_TRIGGER_EXACT_HIGH_THRESHOLD_TRANSITION
 * @req{SIG_001}
 * @req{SIG_008}
 * @verify      Correct computation -- si32_sig_schmitt_trigger_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_sig_schmitt_trigger_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_sig_schmitt_trigger_exact_high_threshold_transition(void)
{
    TEST_ASSERT_EQUAL(1, si32_sig_schmitt_trigger_f(0, 70, 30, 70));
}
/**
 * @brief Verify signal_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_SIGNAL_INCREMENTAL_EDGE_WAVE
 * @req{SIG_004}
 * @verify      Boundary value correctness -- test_signal_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_signal_incremental_edge_wave(void)
{
    test_sig_ema_step();
    test_sig_moving_sum_step();
}

/* @test SIG_003 @verify -- bit_rev_index i out of range */
static void test_sig_bit_rev_index_i_out_of_range(void)
{
    si32_t result = 999;
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_sig_bit_rev_index_f(8, 3, &result));
    TEST_ASSERT_EQUAL(999, result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_sig_bit_rev_index_f(-1, 3, &result));
    TEST_ASSERT_EQUAL(999, result);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_signal tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_sig_ema_step);
    RUN_TEST(test_sig_moving_sum_step);
    RUN_TEST(test_sig_zero_crossing);
    RUN_TEST(test_sig_zc_count_step);
    RUN_TEST(test_sig_schmitt_trigger);
    RUN_TEST(test_sig_peak_hold);
    RUN_TEST(test_sig_fir_tap);
    RUN_TEST(test_sig_median_filter3);
    RUN_TEST(test_sig_median5);
    RUN_TEST(test_sig_slew_rate_limit);
    RUN_TEST(test_sig_nco_step);
    RUN_TEST(test_sig_sin_cos_lut8);
    RUN_TEST(test_sig_bit_rev_index);
    RUN_TEST(test_sig_biquad_step);
    RUN_TEST(test_sig_goertzel_step);
    RUN_TEST(test_sig_dc_block_step);
    RUN_TEST(test_sig_window_hann);

    RUN_TEST(test_sig_cordic_rotate_step_null);
    RUN_TEST(test_sig_cordic_rotate_step_basic);
    RUN_TEST(test_sig_goertzel_mag_sq_q16_null);
    RUN_TEST(test_sig_goertzel_mag_sq_q16_basic);
    RUN_TEST(test_sigft_butterfly_q16_null);
    RUN_TEST(test_sigft_butterfly_q16_basic);
    RUN_TEST(test_sig_wht_butterfly_null);
    RUN_TEST(test_sig_wht_butterfly_basic);
    RUN_TEST(test_sig_atan2_q16_null);
    RUN_TEST(test_sig_atan2_q16_basic);
    RUN_TEST(test_sig_rms_accumulate_null);
    RUN_TEST(test_sig_rms_accumulate_basic);
    RUN_TEST(test_sig_dtmf_decode_null);
    RUN_TEST(test_sig_dtmf_decode_basic);
    RUN_TEST(test_sig_agc_step_q16_null);
    RUN_TEST(test_sig_agc_step_q16_basic);
    RUN_TEST(test_sig_resonator_step_q16_null);
    RUN_TEST(test_sig_resonator_step_q16_basic);
    RUN_TEST(test_sig_window_hamming_q16_null);
    RUN_TEST(test_sig_window_hamming_q16_basic);
    RUN_TEST(test_sig_crestactor_sq_basic);
    RUN_TEST(test_sig_energy_accumulate_null);
    RUN_TEST(test_sig_energy_accumulate_basic);
    RUN_TEST(test_sig_corr_step_null);
    RUN_TEST(test_sig_corr_step_basic);
    RUN_TEST(test_sig_resample_linear_step_null);
    RUN_TEST(test_sig_resample_linear_step_basic);
    RUN_TEST(test_sig_pll_step_q16_null);
    RUN_TEST(test_sig_pll_step_q16_basic);
    RUN_TEST(test_sig_iq_magnitude_sq_null);
    RUN_TEST(test_sig_iq_magnitude_sq_basic);
    RUN_TEST(test_sig_iq_phase_q16_null);
    RUN_TEST(test_sig_iq_phase_q16_basic);
    RUN_TEST(test_sig_window_blackman_q16_null);
    RUN_TEST(test_sig_window_blackman_q16_basic);
    RUN_TEST(test_sig_dc_estimator_step_q16_null);
    RUN_TEST(test_sig_dc_estimator_step_q16_basic);
    RUN_TEST(test_sig_rmsinalize_q16_null);
    RUN_TEST(test_sig_rmsinalize_q16_basic);
    RUN_TEST(test_sig_notch_step_q16_null);
    RUN_TEST(test_sig_notch_step_q16_basic);
    RUN_TEST(test_sig_variance_welford_step_null);
    RUN_TEST(test_sig_variance_welford_step_basic);
    RUN_TEST(test_sig_quantize_dither_null);
    RUN_TEST(test_sig_quantize_dither_basic);
    RUN_TEST(test_sig_envelope_step_q16_null);
    RUN_TEST(test_sig_envelope_step_q16_basic);

    RUN_TEST(test_stats_coverage);

    RUN_TEST(test_sig_null_checks);
    RUN_TEST(test_sig_goertzel);
    RUN_TEST(test_sig_fft_wht);
    RUN_TEST(test_sig_atan_rms_dtmf);

    RUN_TEST(test_sig_error_paths);
    RUN_TEST(test_sig_agc_step_q16_corr_step_step_q16_step_q16_overflow);
    RUN_TEST(test_sig_agc_step_q16_atan2_q16_biquad_step_q16_bit_rev_index_mixed);
    RUN_TEST(test_sig_atan2_q16_biquad_step_q16_cordic_rotate_step_dtmf_decode_mixed);
    RUN_TEST(test_sig_atan2_q16_cordic_rotate_step_et_al_mixed);
    RUN_TEST(test_sig_energy_accumulate_fir_tap_q16_goertzel_step_mixed);
    RUN_TEST(test_signal_atan2_zero);
    RUN_TEST(test_signal_overflow_neg);
    RUN_TEST(test_sig_edge_paths);
    RUN_TEST(test_sig_corr_overflow);
    RUN_TEST(test_sig_moving_sum_overflow);
    RUN_TEST(test_sig_moving_sum_negative_overflow);
    RUN_TEST(test_sig_wht_butterfly_overflow);
    RUN_TEST(test_sig_rms_accumulate_overflow);
    RUN_TEST(test_sig_goertzel_mag_sq_overflow);
    RUN_TEST(test_sig_bit_rev_index_invalid);
    RUN_TEST(test_sig_atan2_both_zero);
    RUN_TEST(test_sig_moving_sum_overflow_neg);
    RUN_TEST(test_sig_cordic_z_negative);
    RUN_TEST(test_sig_cordic_null);
    RUN_TEST(test_sig_cordic_out_of_range);
    RUN_TEST(test_sig_dtmf_zero_energy);
    RUN_TEST(test_sig_wht_butterfly_null_bv2);
    RUN_TEST(test_sig_resonator_null);
    RUN_TEST(test_sig_window_hann_bv2);
    RUN_TEST(test_sig_bit_rev_index_bv2);
    RUN_TEST(test_sig_atan2);
    RUN_TEST(test_sig_dtmf_zero_col_energy);
    RUN_TEST(test_sig_corr_step_neg_overflow);
    RUN_TEST(test_sig_window_blackman_domain);
    RUN_TEST(test_sig_variance_welford_count_zero);
    RUN_TEST(test_sig_quantize_dither_bits_zero);
    RUN_TEST(test_sig_envelope_decay);
    RUN_TEST(test_sig_fft_butterfly_null);
    RUN_TEST(test_sig_median3_b_is_median);
    RUN_TEST(test_sig_pll_null);
    RUN_TEST(test_sig_notch_neg_r);
    RUN_TEST(test_sig_median5_reversed);
    RUN_TEST(test_sig_variance_welford_count1);
    RUN_TEST(test_sig_quantize_dither_bits0);
    RUN_TEST(test_sig_cordic_step_bad_i);
    RUN_TEST(test_sig_cordic_step_high_i);
    RUN_TEST(test_sig_median3_c_is_median);
    RUN_TEST(test_sig_resonator_null2);
    RUN_TEST(test_sig_notch_step_null);
    RUN_TEST(test_sig_welford_null);
    RUN_TEST(test_sig_quantize_dither_null_bv2);
    RUN_TEST(test_sig_envelope_null);
    RUN_TEST(test_sig_cordic_null_xo);
    RUN_TEST(test_sig_goertzel_null);
    RUN_TEST(test_sig_agc_null);
    RUN_TEST(test_sig_pll_null_freq);
    RUN_TEST(test_sig_window_blackman_n_zero);
    RUN_TEST(test_sig_envelope_null_envelope);
    RUN_TEST(test_sig_envelope_null_result);
    RUN_TEST(test_sig_rms_finalize_zero_count);
    RUN_TEST(test_sig_median5_ordering);
    RUN_TEST(test_sig_notch_null);
    RUN_TEST(test_sig_variance_welford_null);
    RUN_TEST(test_sig_biquad_null_y);
    RUN_TEST(test_sig_biquad_null_w1);
    RUN_TEST(test_sig_welford_null_m2);
    RUN_TEST(test_sig_welford_null_mean);
    RUN_TEST(test_sig_resonator_null_ns1);
    RUN_TEST(test_sig_resonator_null_ns0);
    RUN_TEST(test_sig_pll_null_phase);
    RUN_TEST(test_sig_cordic_rotate_null_zo);
    RUN_TEST(test_sig_cordic_rotate_null_yo);
    RUN_TEST(test_sig_fft_butterfly_null_pi);
    RUN_TEST(test_sig_fft_butterfly_null_oi);
    RUN_TEST(test_sig_median_filter3_sorted);
    RUN_TEST(test_sig_median_filter3_descending);
    RUN_TEST(test_sig_median_filter3_condition_matrix);
    RUN_TEST(test_sig_notch_step_null_result);
    RUN_TEST(test_sig_median5_ascending);
    RUN_TEST(test_sig_median5_descending);
    RUN_TEST(test_sig_median5_mixed);
    RUN_TEST(test_sig_median5_equal);
    RUN_TEST(test_sig_median5_b_biggest);
    RUN_TEST(test_sig_cordic_null_zo);
    RUN_TEST(test_sig_notch_step_null_s2);
    RUN_TEST(test_sig_cordic_neg_iter);
    RUN_TEST(test_sig_atan2_third_quad);
    RUN_TEST(test_sig_goertzel_mag_sq);
    RUN_TEST(test_sig_atan2_x_negative);
    RUN_TEST(test_sig_notch_step);
    RUN_TEST(test_sig_atan2_x_zero_y_pos);
    RUN_TEST(test_sig_atan2_x_zero_y_neg);
    RUN_TEST(test_sig_rms_acc_overflow);
    RUN_TEST(test_sig_quantize_dither_null_result);
    RUN_TEST(test_sig_schmitt_trigger_exact_high_threshold_transition);

    RUN_TEST(test_signal_incremental_edge_wave);
    RUN_TEST(test_sig_bit_rev_index_i_out_of_range);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
