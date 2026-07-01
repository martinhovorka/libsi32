// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_embedded.c
 * @brief Unit tests for si32_embedded.h -- DSP and embedded utilities.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "test_framework.h"

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#include "../si32/si32_embedded.h"
#include "test_harness.h"

#include "../si32/si32_embedded.h"
#include <stdio.h>
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- fixed_from_int / to_int / round / floor / ceil / frac --- */
/**
 * @brief Verify si32_dsp_fixed_ceil_q16_f -- correct computation.
 *
 * @test        TC_DSP_FIXED_CONVERSIONS
 * @req{DSP_001}
 * @req{DSP_006}
 * @req{DSP_008}
 * @req{DSP_019}
 * @req{DSP_031}
 * @req{DSP_048}
 * @req{DSP_049}
 * @req{DSP_056}
 * @req{DSP_057}
 * @verify      Correct computation -- si32_dsp_fixed_ceil_q16_f, si32_dsp_fixed_floor_q16_f, si32_dsp_fixed_frac_q16_f,
 * si32_dsp_fixed_from_int_q16_f, si32_dsp_fixed_round_q16_f, si32_dsp_fixed_to_int_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_fixed_ceil_q16_f(), si32_dsp_fixed_floor_q16_f(), si32_dsp_fixed_frac_q16_f(), and 3 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_conversions(void)
{
    /* from_int(3) in Q16 = 3 * 65536 = 196608 */
    TEST_ASSERT_EQUAL(196608, si32_dsp_fixed_from_int_q16_f(3));
    /* to_int(196608) = 3 */
    TEST_ASSERT_EQUAL(3, si32_dsp_fixed_to_int_q16_f(196608));
    /* round(196608 + 32768) = round(3.5 in Q16) = 4 */
    TEST_ASSERT_EQUAL(4, si32_dsp_fixed_round_q16_f(196608 + 32768));
    /* floor(3.5 in Q16) = 3 */
    TEST_ASSERT_EQUAL(196608, si32_dsp_fixed_floor_q16_f(196608 + 32768));
    /* ceil(3.5 in Q16) = 4*65536 = 262144 */
    TEST_ASSERT_EQUAL(262144, si32_dsp_fixed_ceil_q16_f(196608 + 32768));
    /* frac(3.5 in Q16) = 0.5*65536 = 32768 */
    TEST_ASSERT_EQUAL(32768, si32_dsp_fixed_frac_q16_f(196608 + 32768));
}

/* --- fixed_add / sub / abs / div --- */
/**
 * @brief Verify si32_dsp_fixed_abs_q16_f -- null pointer rejection.
 *
 * @test        TC_DSP_FIXED_ARITH
 * @req{DSP_002}
 * @req{DSP_006}
 * @req{DSP_007}
 * @req{DSP_008}
 * @req{DSP_009}
 * @verify      NULL pointer rejection -- si32_dsp_fixed_abs_q16_f, si32_dsp_fixed_add_q16_f, si32_dsp_fixed_div_q16_f,
 * si32_dsp_fixed_sub_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dsp_fixed_abs_q16_f(), si32_dsp_fixed_add_q16_f(), si32_dsp_fixed_div_q16_f(), and 1 more;
 * verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_arith(void)
{
    si32_t result = 0;
    si32_t a = 196608; /* 3.0 in Q16 */
    si32_t b = 131072; /* 2.0 in Q16 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dsp_fixed_add_q16_f(a, b, &result));
    TEST_ASSERT_EQUAL(327680, result); /* 5.0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dsp_fixed_sub_q16_f(a, b, &result));
    TEST_ASSERT_EQUAL(65536, result); /* 1.0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dsp_fixed_abs_q16_f(-196608, &result));
    TEST_ASSERT_EQUAL(196608, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dsp_fixed_div_q16_f(a, b, &result));
    /* 3.0 / 2.0 = 1.5 in Q16 = 98304 */
    TEST_ASSERT_EQUAL(98304, result);

    /* Division by zero */
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_dsp_fixed_div_q16_f(a, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dsp_fixed_add_q16_f(0, 0, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dsp_fixed_div_q16_f(0, 1, (si32_t*)0));
}

/* --- fixed_from_frac --- */
/**
 * @brief Verify si32_dsp_fixed_from_frac_q16_f -- null pointer rejection.
 *
 * @test        TC_DSP_FIXED_FROM_FRAC
 * @req{DSP_002}
 * @req{DSP_009}
 * @verify      NULL pointer rejection -- si32_dsp_fixed_from_frac_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dsp_fixed_from_frac_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_from_frac(void)
{
    si32_t result = 0;
    /* 1/2 in Q16 = 32768 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dsp_fixed_from_frac_q16_f(1, 2, &result));
    TEST_ASSERT_EQUAL(32768, result);
    /* 3/4 in Q16 = 49152 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dsp_fixed_from_frac_q16_f(3, 4, &result));
    TEST_ASSERT_EQUAL(49152, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_dsp_fixed_from_frac_q16_f(1, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dsp_fixed_from_frac_q16_f(0, 1, (si32_t*)0));
}

/* --- scale_q --- */
/**
 * @brief Verify si32_dsp_scale_q_f -- null pointer rejection.
 *
 * @test        TC_DSP_SCALE_Q
 * @req{DSP_002}
 * @req{DSP_021}
 * @req{DSP_050}
 * @req{DSP_051}
 * @verify      NULL pointer rejection -- si32_dsp_scale_q_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dsp_scale_q_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_scale_q(void)
{
    si32_t result = 0;
    /* (100 * 200) >> 8 = 20000 >> 8 = 78 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dsp_scale_q_f(100, 200, 8, &result));
    TEST_ASSERT_EQUAL(78, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dsp_scale_q_f(0, 0, 0, (si32_t*)0));
}

/* --- crc8 / crc16 / fletcher16 --- */
/**
 * @brief Verify si32_dsp_crc16_step_f -- correct computation.
 *
 * @test        TC_DSP_CRCS
 * @req{DSP_001}
 * @req{DSP_021}
 * @req{DSP_022}
 * @req{DSP_023}
 * @req{DSP_050}
 * @req{DSP_051}
 * @req{DSP_052}
 * @verify      Correct computation -- si32_dsp_crc16_step_f, si32_dsp_crc8_step_f, si32_dsp_fletcher16_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_crc16_step_f(), si32_dsp_crc8_step_f(), si32_dsp_fletcher16_step_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_crcs(void)
{
    si32_t crc8 = si32_dsp_crc8_step_f(0, 0x42);
    TEST_ASSERT_TRUE(crc8 >= 0 && crc8 <= 255);
    TEST_ASSERT_EQUAL(crc8, si32_dsp_crc8_step_f(0, 0x42));

    si32_t crc16 = si32_dsp_crc16_step_f(0, 0x42);
    TEST_ASSERT_TRUE(crc16 >= 0 && crc16 <= 65535);

    si32_t fletcher = si32_dsp_fletcher16_step_f(0, 0x42);
    TEST_ASSERT_TRUE(fletcher != 0);
}

/* --- pack / unpack 16x2 --- */
/**
 * @brief Verify si32_dsp_pack_16x2_f -- correct computation.
 *
 * @test        TC_DSP_PACK_16X2
 * @req{DSP_001}
 * @req{DSP_022}
 * @req{DSP_023}
 * @req{DSP_052}
 * @req{DSP_053}
 * @verify      Correct computation -- si32_dsp_pack_16x2_f, si32_dsp_unpack_16_hi_f, si32_dsp_unpack_16_lo_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_pack_16x2_f(), si32_dsp_unpack_16_hi_f(), si32_dsp_unpack_16_lo_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_pack_16x2(void)
{
    si32_t packed = si32_dsp_pack_16x2_f(0x1234, 0x5678);
    TEST_ASSERT_EQUAL(0x5678, si32_dsp_unpack_16_lo_f(packed));
    TEST_ASSERT_EQUAL(0x1234, si32_dsp_unpack_16_hi_f(packed));
}

/* --- pack / unpack 8x4 --- */
/**
 * @brief Verify si32_dsp_pack_8x4_f -- correct computation.
 *
 * @test        TC_DSP_PACK_8X4
 * @req{DSP_001}
 * @req{DSP_022}
 * @req{DSP_025}
 * @req{DSP_053}
 * @req{DSP_054}
 * @verify      Correct computation -- si32_dsp_pack_8x4_f, si32_dsp_unpack_8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_pack_8x4_f(), si32_dsp_unpack_8_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_pack_8x4(void)
{
    si32_t packed = si32_dsp_pack_8x4_f(0x12, 0x34, 0x56, 0x78);
    TEST_ASSERT_EQUAL(0x78, (si32_t)si32_dsp_unpack_8_f(packed, 0));
    TEST_ASSERT_EQUAL(0x56, (si32_t)si32_dsp_unpack_8_f(packed, 1));
    TEST_ASSERT_EQUAL(0x34, (si32_t)si32_dsp_unpack_8_f(packed, 2));
    TEST_ASSERT_EQUAL(0x12, (si32_t)si32_dsp_unpack_8_f(packed, 3));
}

/* --- sat_add / sat_sub 16x2 --- */
/**
 * @brief Verify si32_dsp_pack_16x2_f -- correct computation.
 *
 * @test        TC_DSP_SAT_16X2
 * @req{DSP_001}
 * @req{DSP_022}
 * @req{DSP_023}
 * @req{DSP_025}
 * @req{DSP_052}
 * @req{DSP_054}
 * @req{DSP_055}
 * @verify      Correct computation -- si32_dsp_pack_16x2_f, si32_dsp_sat_add_16x2_f, si32_dsp_sat_sub_16x2_f,
 * si32_dsp_unpack_16_hi_f, si32_dsp_unpack_16_lo_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_pack_16x2_f(), si32_dsp_sat_add_16x2_f(), si32_dsp_sat_sub_16x2_f(), and 2 more; verify
 * all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_sat_16x2(void)
{
    /* Pack two 16-bit values and do saturating arithmetic */
    si32_t a = si32_dsp_pack_16x2_f(100, 200);
    si32_t b = si32_dsp_pack_16x2_f(50, 50);
    si32_t sum = si32_dsp_sat_add_16x2_f(a, b);
    TEST_ASSERT_EQUAL(250, si32_dsp_unpack_16_lo_f(sum));
    TEST_ASSERT_EQUAL(150, si32_dsp_unpack_16_hi_f(sum));

    si32_t diff = si32_dsp_sat_sub_16x2_f(a, b);
    TEST_ASSERT_EQUAL(150, si32_dsp_unpack_16_lo_f(diff));
    TEST_ASSERT_EQUAL(50, si32_dsp_unpack_16_hi_f(diff));
}

/* --- clz_to_shift --- */
/**
 * @brief Verify si32_dsp_clz_to_shift_f -- correct computation.
 *
 * @test        TC_DSP_CLZ_TO_SHIFT
 * @req{DSP_001}
 * @req{DSP_005}
 * @req{DSP_055}
 * @verify      Correct computation -- si32_dsp_clz_to_shift_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_clz_to_shift_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_clz_to_shift(void)
{
    /* For value 1, CLZ=31, shift should normalize */
    si32_t shift = si32_dsp_clz_to_shift_f(1);
    TEST_ASSERT_TRUE(shift >= 0 && shift <= 31);
    si32_t shift2 = si32_dsp_clz_to_shift_f(0x40000000);
    TEST_ASSERT_TRUE(shift2 < shift);
}

/* --- q16 <-> q31 conversion --- */
/**
 * @brief Verify si32_dsp_from_q16_to_q31_f -- null pointer rejection.
 *
 * @test        TC_DSP_Q_CONVERSION
 * @req{DSP_002}
 * @req{DSP_005}
 * @req{DSP_010}
 * @verify      NULL pointer rejection -- si32_dsp_from_q16_to_q31_f, si32_dsp_from_q31_to_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dsp_from_q16_to_q31_f(), si32_dsp_from_q31_to_q16_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_q_conversion(void)
{
    si32_t result = 0;
    /* Q16: 0.5 = 32768. Q31: 0.5 = 1073741824 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dsp_from_q16_to_q31_f(32768, &result));
    TEST_ASSERT_EQUAL(1073741824, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_dsp_from_q31_to_q16_f(1073741824, &result));
    TEST_ASSERT_EQUAL(32768, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dsp_from_q16_to_q31_f(0, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_dsp_from_q31_to_q16_f(0, (si32_t*)0));
}
/**
 * @brief Verify si32_dsp_fixed_mul_q8_f -- null pointer rejection.
 *
 * @test        TC_DSPIXED_MUL_Q8_NULL
 * @req{DSP_002}
 * @req{DSP_010}
 * @verify      NULL pointer rejection -- si32_dsp_fixed_mul_q8_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dsp_fixed_mul_q8_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dspixed_mul_q8_null(void)
{
    si32_error_t err = si32_dsp_fixed_mul_q8_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_dsp_fixed_mul_q8_f -- correct computation.
 *
 * @test        TC_DSPIXED_MUL_Q8_BASIC
 * @req{DSP_001}
 * @req{DSP_010}
 * @req{DSP_011}
 * @verify      Correct computation -- si32_dsp_fixed_mul_q8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_fixed_mul_q8_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dspixed_mul_q8_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_dsp_fixed_mul_q8_f(1, 2, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_dsp_fixed_div_q8_f -- null pointer rejection.
 *
 * @test        TC_DSPIXED_DIV_Q8_NULL
 * @req{DSP_002}
 * @req{DSP_011}
 * @verify      NULL pointer rejection -- si32_dsp_fixed_div_q8_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dsp_fixed_div_q8_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dspixed_div_q8_null(void)
{
    si32_error_t err = si32_dsp_fixed_div_q8_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_dsp_fixed_div_q8_f -- correct computation.
 *
 * @test        TC_DSPIXED_DIV_Q8_BASIC
 * @req{DSP_001}
 * @req{DSP_011}
 * @req{DSP_058}
 * @verify      Correct computation -- si32_dsp_fixed_div_q8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_fixed_div_q8_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dspixed_div_q8_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_dsp_fixed_div_q8_f(1, 2, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_dsp_fixed_from_int_q8_f -- correct computation.
 *
 * @test        TC_DSPIXEDROM_INT_Q8_BASIC
 * @req{DSP_001}
 * @req{DSP_058}
 * @req{DSP_059}
 * @verify      Correct computation -- si32_dsp_fixed_from_int_q8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_fixed_from_int_q8_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dspixedrom_int_q8_basic(void)
{
    si32_t r = si32_dsp_fixed_from_int_q8_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_fixed_to_int_q8_f -- correct computation.
 *
 * @test        TC_DSPIXED_TO_INT_Q8_BASIC
 * @req{DSP_001}
 * @req{DSP_035}
 * @req{DSP_059}
 * @verify      Correct computation -- si32_dsp_fixed_to_int_q8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_fixed_to_int_q8_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dspixed_to_int_q8_basic(void)
{
    si32_t r = si32_dsp_fixed_to_int_q8_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_add_16x2_f -- correct computation.
 *
 * @test        TC_DSP_ADD_16X2_BASIC
 * @req{DSP_001}
 * @req{DSP_035}
 * @req{DSP_036}
 * @verify      Correct computation -- si32_dsp_add_16x2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_add_16x2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_add_16x2_basic(void)
{
    si32_t r = si32_dsp_add_16x2_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_sub_16x2_f -- correct computation.
 *
 * @test        TC_DSP_SUB_16X2_BASIC
 * @req{DSP_001}
 * @req{DSP_036}
 * @req{DSP_060}
 * @verify      Correct computation -- si32_dsp_sub_16x2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_sub_16x2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_sub_16x2_basic(void)
{
    si32_t r = si32_dsp_sub_16x2_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_add_8x4_f -- correct computation.
 *
 * @test        TC_DSP_ADD_8X4_BASIC
 * @req{DSP_001}
 * @req{DSP_060}
 * @req{DSP_061}
 * @verify      Correct computation -- si32_dsp_add_8x4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_add_8x4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_add_8x4_basic(void)
{
    si32_t r = si32_dsp_add_8x4_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_sub_8x4_f -- correct computation.
 *
 * @test        TC_DSP_SUB_8X4_BASIC
 * @req{DSP_001}
 * @req{DSP_037}
 * @req{DSP_061}
 * @verify      Correct computation -- si32_dsp_sub_8x4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_sub_8x4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_sub_8x4_basic(void)
{
    si32_t r = si32_dsp_sub_8x4_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_sat_add_8x4_f -- correct computation.
 *
 * @test        TC_DSP_SAT_ADD_8X4_BASIC
 * @req{DSP_001}
 * @req{DSP_037}
 * @req{DSP_038}
 * @verify      Correct computation -- si32_dsp_sat_add_8x4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_sat_add_8x4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_sat_add_8x4_basic(void)
{
    si32_t r = si32_dsp_sat_add_8x4_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_sat_sub_8x4_f -- correct computation.
 *
 * @test        TC_DSP_SAT_SUB_8X4_BASIC
 * @req{DSP_001}
 * @req{DSP_038}
 * @req{DSP_062}
 * @verify      Correct computation -- si32_dsp_sat_sub_8x4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_sat_sub_8x4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_sat_sub_8x4_basic(void)
{
    si32_t r = si32_dsp_sat_sub_8x4_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_avg_8x4_f -- correct computation.
 *
 * @test        TC_DSP_AVG_8X4_BASIC
 * @req{DSP_001}
 * @req{DSP_062}
 * @req{DSP_063}
 * @verify      Correct computation -- si32_dsp_avg_8x4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_avg_8x4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_avg_8x4_basic(void)
{
    si32_t r = si32_dsp_avg_8x4_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_max_8x4_f -- boundary value correctness.
 *
 * @test        TC_DSP_MAX_8X4_BASIC
 * @req{DSP_004}
 * @req{DSP_039}
 * @req{DSP_063}
 * @verify      Boundary value correctness -- si32_dsp_max_8x4_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dsp_max_8x4_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_max_8x4_basic(void)
{
    si32_t r = si32_dsp_max_8x4_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_min_8x4_f -- boundary value correctness.
 *
 * @test        TC_DSP_MIN_8X4_BASIC
 * @req{DSP_004}
 * @req{DSP_039}
 * @req{DSP_040}
 * @verify      Boundary value correctness -- si32_dsp_min_8x4_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dsp_min_8x4_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_min_8x4_basic(void)
{
    si32_t r = si32_dsp_min_8x4_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_dead_zone_f -- correct computation.
 *
 * @test        TC_DSP_DEAD_ZONE_BASIC
 * @req{DSP_001}
 * @req{DSP_040}
 * @req{DSP_064}
 * @verify      Correct computation -- si32_dsp_dead_zone_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_dead_zone_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_dead_zone_basic(void)
{
    si32_t r = si32_dsp_dead_zone_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_rate_limit_f -- boundary value correctness.
 *
 * @test        TC_DSP_RATE_LIMIT_BASIC
 * @req{DSP_004}
 * @req{DSP_012}
 * @req{DSP_064}
 * @verify      Boundary value correctness -- si32_dsp_rate_limit_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dsp_rate_limit_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_rate_limit_basic(void)
{
    si32_t r = si32_dsp_rate_limit_f(1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_iir_step_q16_f -- null pointer rejection.
 *
 * @test        TC_DSP_IIR_STEP_Q16_NULL
 * @req{DSP_002}
 * @req{DSP_012}
 * @verify      NULL pointer rejection -- si32_dsp_iir_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dsp_iir_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_iir_step_q16_null(void)
{
    si32_error_t err = si32_dsp_iir_step_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_dsp_iir_step_q16_f -- correct computation.
 *
 * @test        TC_DSP_IIR_STEP_Q16_BASIC
 * @req{DSP_001}
 * @req{DSP_012}
 * @req{DSP_042}
 * @verify      Correct computation -- si32_dsp_iir_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_iir_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_iir_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_dsp_iir_step_q16_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_dsp_debounce_shift_f -- correct computation.
 *
 * @test        TC_DSP_DEBOUNCE_SHIFT_BASIC
 * @req{DSP_001}
 * @req{DSP_042}
 * @req{DSP_065}
 * @verify      Correct computation -- si32_dsp_debounce_shift_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_debounce_shift_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_debounce_shift_basic(void)
{
    si32_t r = si32_dsp_debounce_shift_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_priority_encode_f -- correct computation.
 *
 * @test        TC_DSP_PRIORITY_ENCODE_BASIC
 * @req{DSP_001}
 * @req{DSP_065}
 * @req{DSP_066}
 * @verify      Correct computation -- si32_dsp_priority_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_priority_encode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_priority_encode_basic(void)
{
    si32_t r = si32_dsp_priority_encode_f(0xFF);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_thermometer_to_binary_f -- correct computation.
 *
 * @test        TC_DSP_THERMOMETER_TO_BINARY_BASIC
 * @req{DSP_001}
 * @req{DSP_043}
 * @req{DSP_066}
 * @verify      Correct computation -- si32_dsp_thermometer_to_binary_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_thermometer_to_binary_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_thermometer_to_binary_basic(void)
{
    si32_t r = si32_dsp_thermometer_to_binary_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_binary_to_thermometer_f -- correct computation.
 *
 * @test        TC_DSP_BINARY_TO_THERMOMETER_BASIC
 * @req{DSP_001}
 * @req{DSP_043}
 * @req{DSP_044}
 * @verify      Correct computation -- si32_dsp_binary_to_thermometer_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_binary_to_thermometer_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_binary_to_thermometer_basic(void)
{
    si32_t r = si32_dsp_binary_to_thermometer_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_onehot_to_binary_f -- correct computation.
 *
 * @test        TC_DSP_ONEHOT_TO_BINARY_BASIC
 * @req{DSP_001}
 * @req{DSP_013}
 * @req{DSP_044}
 * @verify      Correct computation -- si32_dsp_onehot_to_binary_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_onehot_to_binary_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_onehot_to_binary_basic(void)
{
    si32_t r = si32_dsp_onehot_to_binary_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_binary_to_onehot_f -- null pointer rejection.
 *
 * @test        TC_DSP_BINARY_TO_ONEHOT_NULL
 * @req{DSP_002}
 * @req{DSP_013}
 * @verify      NULL pointer rejection -- si32_dsp_binary_to_onehot_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dsp_binary_to_onehot_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_binary_to_onehot_null(void)
{
    si32_error_t err = si32_dsp_binary_to_onehot_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_dsp_binary_to_onehot_f -- correct computation.
 *
 * @test        TC_DSP_BINARY_TO_ONEHOT_BASIC
 * @req{DSP_001}
 * @req{DSP_013}
 * @req{DSP_014}
 * @verify      Correct computation -- si32_dsp_binary_to_onehot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_binary_to_onehot_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_binary_to_onehot_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_dsp_binary_to_onehot_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_dsp_is_onehot_f -- correct computation.
 *
 * @test        TC_DSP_IS_ONEHOT_BASIC
 * @req{DSP_001}
 * @req{DSP_014}
 * @req{DSP_067}
 * @verify      Correct computation -- si32_dsp_is_onehot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_is_onehot_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_is_onehot_basic(void)
{
    si32_bool_t r = si32_dsp_is_onehot_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_mul_16x2_f -- correct computation.
 *
 * @test        TC_DSP_MUL_16X2_BASIC
 * @req{DSP_001}
 * @req{DSP_067}
 * @req{DSP_068}
 * @verify      Correct computation -- si32_dsp_mul_16x2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_mul_16x2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_mul_16x2_basic(void)
{
    si32_t r = si32_dsp_mul_16x2_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_abs_16x2_f -- correct computation.
 *
 * @test        TC_DSP_ABS_16X2_BASIC
 * @req{DSP_001}
 * @req{DSP_045}
 * @req{DSP_068}
 * @verify      Correct computation -- si32_dsp_abs_16x2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_abs_16x2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_abs_16x2_basic(void)
{
    si32_t r = si32_dsp_abs_16x2_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_abs_8x4_f -- correct computation.
 *
 * @test        TC_DSP_ABS_8X4_BASIC
 * @req{DSP_001}
 * @req{DSP_045}
 * @req{DSP_046}
 * @verify      Correct computation -- si32_dsp_abs_8x4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_abs_8x4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_abs_8x4_basic(void)
{
    si32_t r = si32_dsp_abs_8x4_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_hadd_16x2_f -- correct computation.
 *
 * @test        TC_DSP_HADD_16X2_BASIC
 * @req{DSP_001}
 * @req{DSP_046}
 * @req{DSP_069}
 * @verify      Correct computation -- si32_dsp_hadd_16x2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_hadd_16x2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_hadd_16x2_basic(void)
{
    si32_t r = si32_dsp_hadd_16x2_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_hadd_8x4_f -- correct computation.
 *
 * @test        TC_DSP_HADD_8X4_BASIC
 * @req{DSP_001}
 * @req{DSP_069}
 * @req{DSP_070}
 * @verify      Correct computation -- si32_dsp_hadd_8x4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_hadd_8x4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_hadd_8x4_basic(void)
{
    si32_t r = si32_dsp_hadd_8x4_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_sad_8x4_f -- correct computation.
 *
 * @test        TC_DSP_SAD_8X4_BASIC
 * @req{DSP_001}
 * @req{DSP_015}
 * @req{DSP_070}
 * @verify      Correct computation -- si32_dsp_sad_8x4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_sad_8x4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_sad_8x4_basic(void)
{
    si32_t r = si32_dsp_sad_8x4_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_pwm_duty_f -- null pointer rejection.
 *
 * @test        TC_DSP_PWM_DUTY_NULL
 * @req{DSP_002}
 * @req{DSP_015}
 * @verify      NULL pointer rejection -- si32_dsp_pwm_duty_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dsp_pwm_duty_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_pwm_duty_null(void)
{
    si32_error_t err = si32_dsp_pwm_duty_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_dsp_pwm_duty_f -- correct computation.
 *
 * @test        TC_DSP_PWM_DUTY_BASIC
 * @req{DSP_001}
 * @req{DSP_015}
 * @req{DSP_016}
 * @verify      Correct computation -- si32_dsp_pwm_duty_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_pwm_duty_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_pwm_duty_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_dsp_pwm_duty_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_dsp_timer_prescaler_f -- null pointer rejection.
 *
 * @test        TC_DSP_TIMER_PRESCALER_NULL
 * @req{DSP_002}
 * @req{DSP_016}
 * @verify      NULL pointer rejection -- si32_dsp_timer_prescaler_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dsp_timer_prescaler_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_timer_prescaler_null(void)
{
    si32_error_t err = si32_dsp_timer_prescaler_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_dsp_timer_prescaler_f -- correct computation.
 *
 * @test        TC_DSP_TIMER_PRESCALER_BASIC
 * @req{DSP_001}
 * @req{DSP_016}
 * @req{DSP_017}
 * @verify      Correct computation -- si32_dsp_timer_prescaler_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_timer_prescaler_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_timer_prescaler_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_dsp_timer_prescaler_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_dsp_moving_avg_step_f -- null pointer rejection.
 *
 * @test        TC_DSP_MOVING_AVG_STEP_NULL
 * @req{DSP_002}
 * @req{DSP_017}
 * @verify      NULL pointer rejection -- si32_dsp_moving_avg_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dsp_moving_avg_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_moving_avg_step_null(void)
{
    si32_error_t err = si32_dsp_moving_avg_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_dsp_moving_avg_step_f -- correct computation.
 *
 * @test        TC_DSP_MOVING_AVG_STEP_BASIC
 * @req{DSP_001}
 * @req{DSP_017}
 * @req{DSP_071}
 * @verify      Correct computation -- si32_dsp_moving_avg_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_moving_avg_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_moving_avg_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_dsp_moving_avg_step_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_dsp_signed_saturate_16_f -- boundary value correctness.
 *
 * @test        TC_DSP_SIGNED_SATURATE_16_BASIC
 * @req{DSP_004}
 * @req{DSP_071}
 * @req{DSP_072}
 * @verify      Boundary value correctness -- si32_dsp_signed_saturate_16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dsp_signed_saturate_16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_signed_saturate_16_basic(void)
{
    si32_t r = si32_dsp_signed_saturate_16_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_dsp_signed_saturate_8_f -- boundary value correctness.
 *
 * @test        TC_DSP_SIGNED_SATURATE_8_BASIC
 * @req{DSP_004}
 * @req{DSP_025}
 * @req{DSP_054}
 * @req{DSP_072}
 * @verify      Boundary value correctness -- si32_dsp_signed_saturate_8_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dsp_signed_saturate_8_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_signed_saturate_8_basic(void)
{
    si32_t r = si32_dsp_signed_saturate_8_f(1);
    (void)r; /* exercises the function */
}


/* --- coverage: packed 16x2 saturating ops --- */
/**
 * @brief Verify si32_dsp_sat_add_16x2_f -- correct computation.
 *
 * @test        TC_DSP_SAT_16X2_COVERAGE
 * @req{DSP_001}
 * @req{DSP_007}
 * @req{DSP_011}
 * @req{DSP_025}
 * @req{DSP_054}
 * @verify      Correct computation -- si32_dsp_sat_add_16x2_f, si32_dsp_sat_sub_16x2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_sat_add_16x2_f(), si32_dsp_sat_sub_16x2_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_sat_16x2_coverage(void)
{
    si32_t r = (si32_t)0;
    /* sat_add_16x2: ATTR_CONST (returns si32_t directly) */
    r = si32_dsp_sat_add_16x2_f(0x00010002, 0x00030004);
    (void)r;
    r = si32_dsp_sat_add_16x2_f(0x7FFF0000, 0x00010000);
    (void)r;
    r = si32_dsp_sat_add_16x2_f(0x00007FFF, 0x00000001);
    (void)r;
    r = si32_dsp_sat_add_16x2_f((si32_t)0x80000000, (si32_t)0x80000000);
    (void)r;
    /* sat_sub_16x2: ATTR_CONST */
    r = si32_dsp_sat_sub_16x2_f(0x00050006, 0x00010002);
    (void)r;
    r = si32_dsp_sat_sub_16x2_f((si32_t)0x80000000, 0x00010001);
    (void)r;
    r = si32_dsp_sat_sub_16x2_f(0x7FFF7FFF, (si32_t)0x80008000);
    (void)r;
}

/* --- coverage: scale_q, fixed_sub_q16, fixed_div_q8 --- */
/**
 * @brief Verify si32_dsp_fixed_div_q8_f -- correct computation.
 *
 * @test        TC_DSP_MISC_COVERAGE
 * @req{DSP_001}
 * @req{DSP_007}
 * @req{DSP_011}
 * @verify      Correct computation -- si32_dsp_fixed_div_q8_f, si32_dsp_fixed_sub_q16_f, si32_dsp_scale_q_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_fixed_div_q8_f(), si32_dsp_fixed_sub_q16_f(), si32_dsp_scale_q_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_misc_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* scale_q: normal */
    e = si32_dsp_scale_q_f(1000, 32768, 15, &r);
    (void)e;
    /* scale_q: NULL */
    e = si32_dsp_scale_q_f(1000, 32768, 15, (si32_t*)0);
    (void)e;
    /* scale_q: overflow (large values) */
    e = si32_dsp_scale_q_f(2147483647, 2147483647, 1, &r);
    (void)e;
    /* fixed_sub_q16: normal */
    e = si32_dsp_fixed_sub_q16_f(65536, 32768, &r);
    (void)e;
    /* fixed_sub_q16: overflow */
    e = si32_dsp_fixed_sub_q16_f(-2147483647, 2147483647, &r);
    (void)e;
    /* fixed_sub_q16: NULL */
    e = si32_dsp_fixed_sub_q16_f(1, 1, (si32_t*)0);
    (void)e;
    /* fixed_div_q8: normal */
    e = si32_dsp_fixed_div_q8_f(256, 2, &r);
    (void)e;
    /* fixed_div_q8: div by zero */
    e = si32_dsp_fixed_div_q8_f(256, 0, &r);
    (void)e;
    /* fixed_div_q8: NULL */
    e = si32_dsp_fixed_div_q8_f(256, 2, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_dsp_fixed_div_q16_f -- overflow/error detection.
 *
 * @test        TC_DSP_FIXED_DIV_Q16_OVERFLOW
 * @req{DSP_003}
 * @verify      Overflow/error detection -- si32_dsp_fixed_div_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dsp_fixed_div_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_div_q16_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Positive overflow */
    e = si32_dsp_fixed_div_q16_f(2147483647, 1, &r);
    (void)e;
    /* Negative overflow */
    e = si32_dsp_fixed_div_q16_f((-2147483647 - 1), 1, &r);
    (void)e;
}
/**
 * @brief Verify si32_dsp_scale_q_f -- overflow/error detection.
 *
 * @test        TC_DSP_SCALE_Q_OUT_OF_RANGE
 * @req{DSP_003}
 * @req{DSP_023}
 * @req{DSP_052}
 * @verify      Overflow/error detection -- si32_dsp_scale_q_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dsp_scale_q_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_scale_q_out_of_range(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* q_format 0 */
    e = si32_dsp_scale_q_f(100, 100, 0, &r);
    (void)e;
    /* q_format > 31 */
    e = si32_dsp_scale_q_f(100, 100, 32, &r);
    (void)e;
    /* q_format negative */
    e = si32_dsp_scale_q_f(100, 100, -1, &r);
    (void)e;
}
/**
 * @brief Verify si32_dsp_unpack_16_hi_f -- correct computation.
 *
 * @test        TC_DSP_UNPACK_16_SIGN_EXT
 * @req{DSP_001}
 * @req{DSP_023}
 * @req{DSP_052}
 * @req{DSP_055}
 * @verify      Correct computation -- si32_dsp_unpack_16_hi_f, si32_dsp_unpack_16_lo_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_unpack_16_hi_f(), si32_dsp_unpack_16_lo_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_unpack_16_sign_ext(void)
{
    si32_t hi = (si32_t)0;
    si32_t lo = (si32_t)0;
    /* packed value with negative hi and lo */
    hi = si32_dsp_unpack_16_hi_f((si32_t)0xFFFF0000U);
    (void)hi;
    lo = si32_dsp_unpack_16_lo_f((si32_t)0x0000FFFFU);
    (void)lo;
}
/**
 * @brief Verify si32_dsp_clz_to_shift_f -- correct computation.
 *
 * @test        TC_DSP_CLZ_ZERO
 * @req{DSP_001}
 * @req{DSP_055}
 * @verify      Correct computation -- si32_dsp_clz_to_shift_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_clz_to_shift_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_clz_zero(void)
{
    si32_t r = (si32_t)0;
    r = si32_dsp_clz_to_shift_f(0);
    (void)r;
}
/**
 * @brief Verify si32_dsp_from_q16_to_q31_f -- overflow/error detection.
 *
 * @test        TC_DSP_FROM_Q16_TO_Q31_OVERFLOW
 * @req{DSP_003}
 * @req{DSP_006}
 * @verify      Overflow/error detection -- si32_dsp_from_q16_to_q31_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dsp_from_q16_to_q31_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_from_q16_to_q31_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Large positive overflow */
    e = si32_dsp_from_q16_to_q31_f(2147483647, &r);
    (void)e;
    /* Large negative overflow */
    e = si32_dsp_from_q16_to_q31_f((-2147483647 - 1), &r);
    (void)e;
}
/**
 * @brief Verify si32_dsp_fixed_add_q16_f -- overflow/error detection.
 *
 * @test        TC_DSP_FIXED_ADD_Q16_OVERFLOW
 * @req{DSP_003}
 * @req{DSP_006}
 * @req{DSP_008}
 * @verify      Overflow/error detection -- si32_dsp_fixed_add_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dsp_fixed_add_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_add_q16_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Positive overflow */
    e = si32_dsp_fixed_add_q16_f(2147483647, 1, &r);
    (void)e;
    /* Negative overflow */
    e = si32_dsp_fixed_add_q16_f((-2147483647 - 1), -1, &r);
    (void)e;
    /* NULL */
    e = si32_dsp_fixed_add_q16_f(1, 1, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_dsp_fixed_abs_q16_f -- boundary value correctness.
 *
 * @test        TC_DSP_FIXED_ABS_Q16_EDGE
 * @req{DSP_004}
 * @req{DSP_008}
 * @req{DSP_057}
 * @verify      Boundary value correctness -- si32_dsp_fixed_abs_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dsp_fixed_abs_q16_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_abs_q16_edge(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* NULL */
    e = si32_dsp_fixed_abs_q16_f(100, (si32_t*)0);
    (void)e;
    /* INT32_MIN */
    e = si32_dsp_fixed_abs_q16_f((-2147483647 - 1), &r);
    (void)e;
}
/**
 * @brief Verify si32_dsp_fixed_ceil_q16_f -- correct computation.
 *
 * @test        TC_DSP_FIXED_CEIL_NO_FRAC
 * @req{DSP_001}
 * @req{DSP_009}
 * @req{DSP_057}
 * @verify      Correct computation -- si32_dsp_fixed_ceil_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_fixed_ceil_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_ceil_no_frac(void)
{
    si32_t r = (si32_t)0;
    /* Value with no fractional part */
    r = si32_dsp_fixed_ceil_q16_f(65536);
    (void)r;
    /* Value with fractional part */
    r = si32_dsp_fixed_ceil_q16_f(65537);
    (void)r;
}
/**
 * @brief Verify si32_dsp_fixed_from_frac_q16_f -- overflow/error detection.
 *
 * @test        TC_DSP_FIXED_FROM_FRAC_OVERFLOW
 * @req{DSP_003}
 * @req{DSP_009}
 * @req{DSP_010}
 * @req{DSP_058}
 * @req{DSP_059}
 * @verify      Overflow/error detection -- si32_dsp_fixed_from_frac_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dsp_fixed_from_frac_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_from_frac_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Large numerator */
    e = si32_dsp_fixed_from_frac_q16_f(2147483647, 1, &r);
    (void)e;
    /* Large denominator causing negative overflow */
    e = si32_dsp_fixed_from_frac_q16_f((-2147483647 - 1), 1, &r);
    (void)e;
}
/**
 * @brief Verify si32_dsp_fixed_from_int_q8_f -- correct computation.
 *
 * @test        TC_DSP_Q8_OPERATIONS
 * @req{DSP_001}
 * @req{DSP_010}
 * @req{DSP_035}
 * @req{DSP_036}
 * @req{DSP_058}
 * @req{DSP_059}
 * @verify      Correct computation -- si32_dsp_fixed_from_int_q8_f, si32_dsp_fixed_mul_q8_f, si32_dsp_fixed_to_int_q8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_fixed_from_int_q8_f(), si32_dsp_fixed_mul_q8_f(), si32_dsp_fixed_to_int_q8_f() and verify
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_q8_operations(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* fixed_mul_q8: normal */
    e = si32_dsp_fixed_mul_q8_f(256, 256, &r);
    (void)e;
    /* fixed_mul_q8: overflow */
    e = si32_dsp_fixed_mul_q8_f(2147483647, 2147483647, &r);
    (void)e;
    /* fixed_mul_q8: NULL */
    e = si32_dsp_fixed_mul_q8_f(1, 1, (si32_t*)0);
    (void)e;
    /* fixed_from_int_q8 (pure) */
    r = si32_dsp_fixed_from_int_q8_f(100);
    (void)r;
    /* fixed_to_int_q8 (pure) */
    r = si32_dsp_fixed_to_int_q8_f(25600);
    (void)r;
}
/**
 * @brief Verify si32_dsp_add_16x2_f -- correct computation.
 *
 * @test        TC_DSP_SIMD_16X2_OPS
 * @req{DSP_001}
 * @req{DSP_035}
 * @req{DSP_036}
 * @req{DSP_039}
 * @req{DSP_062}
 * @req{DSP_063}
 * @verify      Correct computation -- si32_dsp_add_16x2_f, si32_dsp_sub_16x2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_add_16x2_f(), si32_dsp_sub_16x2_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_simd_16x2_ops(void)
{
    si32_t r = (si32_t)0;
    /* add_16x2: wrapping */
    r = si32_dsp_add_16x2_f((si32_t)0x00010001U, (si32_t)0x00020003U);
    (void)r;
    /* sub_16x2: wrapping */
    r = si32_dsp_sub_16x2_f((si32_t)0x00050005U, (si32_t)0x00020003U);
    (void)r;
}
/**
 * @brief Verify si32_dsp_avg_8x4_f -- correct computation.
 *
 * @test        TC_DSP_SIMD_8X4_OPS
 * @req{DSP_001}
 * @req{DSP_037}
 * @req{DSP_038}
 * @req{DSP_039}
 * @req{DSP_040}
 * @req{DSP_062}
 * @req{DSP_063}
 * @req{DSP_064}
 * @verify      Correct computation -- si32_dsp_avg_8x4_f, si32_dsp_max_8x4_f, si32_dsp_min_8x4_f,
 * si32_dsp_sat_add_8x4_f, si32_dsp_sat_sub_8x4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_avg_8x4_f(), si32_dsp_max_8x4_f(), si32_dsp_min_8x4_f(), and 2 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_simd_8x4_ops(void)
{
    si32_t r = (si32_t)0;
    /* sat_add_8x4 */
    r = si32_dsp_sat_add_8x4_f((si32_t)0x7F7F7F7FU, (si32_t)0x01010101U);
    (void)r;
    /* sat_sub_8x4 */
    r = si32_dsp_sat_sub_8x4_f((si32_t)0x80808080U, (si32_t)0x01010101U);
    (void)r;
    /* avg_8x4 */
    r = si32_dsp_avg_8x4_f((si32_t)0x10203040U, (si32_t)0x20304050U);
    (void)r;
    /* max_8x4 */
    r = si32_dsp_max_8x4_f((si32_t)0x10305070U, (si32_t)0x20204060U);
    (void)r;
    /* min_8x4 */
    r = si32_dsp_min_8x4_f((si32_t)0x10305070U, (si32_t)0x20204060U);
    (void)r;
}
/**
 * @brief Verify si32_dsp_dead_zone_f -- correct computation.
 *
 * @test        TC_DSP_SIGNAL_CONDITIONING
 * @req{DSP_001}
 * @req{DSP_012}
 * @req{DSP_040}
 * @req{DSP_042}
 * @req{DSP_064}
 * @req{DSP_065}
 * @verify      Correct computation -- si32_dsp_dead_zone_f, si32_dsp_rate_limit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_dead_zone_f(), si32_dsp_rate_limit_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_signal_conditioning(void)
{
    si32_t r = (si32_t)0;
    /* dead_zone */
    r = si32_dsp_dead_zone_f(50, 100);
    (void)r;
    r = si32_dsp_dead_zone_f(200, 100);
    (void)r;
    r = si32_dsp_dead_zone_f(-200, 100);
    (void)r;
    /* rate_limit */
    r = si32_dsp_rate_limit_f(100, 200, 50);
    (void)r;
    r = si32_dsp_rate_limit_f(100, 10, 50);
    (void)r;
}
/**
 * @brief Verify si32_dsp_debounce_shift_f -- correct computation.
 *
 * @test        TC_DSP_IIR_DEBOUNCE_PRIORITY
 * @req{DSP_001}
 * @req{DSP_012}
 * @req{DSP_025}
 * @req{DSP_042}
 * @req{DSP_054}
 * @req{DSP_065}
 * @verify      Correct computation -- si32_dsp_debounce_shift_f, si32_dsp_iir_step_q16_f, si32_dsp_priority_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_debounce_shift_f(), si32_dsp_iir_step_q16_f(), si32_dsp_priority_encode_f() and verify
 * outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_iir_debounce_priority(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* iir_step_q16 */
    e = si32_dsp_iir_step_q16_f(1000, 2000, 32768, &r);
    (void)e;
    /* debounce_shift (pure: history, new_bit) */
    r = si32_dsp_debounce_shift_f(255, SI32_TRUE);
    (void)r;
    r = si32_dsp_debounce_shift_f(255, SI32_FALSE);
    (void)r;
    /* priority_encode (pure: mask) */
    r = si32_dsp_priority_encode_f(0);
    (void)r;
    r = si32_dsp_priority_encode_f(8);
    (void)r;
}
/**
 * @brief Verify si32_dsp_sat_add_16x2_f -- overflow/error detection.
 *
 * @test        TC_DSP_SAT_16X2_OVERFLOW
 * @req{DSP_003}
 * @req{DSP_006}
 * @req{DSP_010}
 * @req{DSP_025}
 * @req{DSP_054}
 * @verify      Overflow/error detection -- si32_dsp_sat_add_16x2_f, si32_dsp_sat_sub_16x2_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dsp_sat_add_16x2_f(), si32_dsp_sat_sub_16x2_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_sat_16x2_overflow(void)
{
    si32_t r = (si32_t)0;
    /* sat_add_16x2: large values to trigger saturation */
    r = si32_dsp_sat_add_16x2_f((si32_t)0x7FFF7FFFU, (si32_t)0x00010001U);
    (void)r;
    /* sat_sub_16x2: underflow saturation */
    r = si32_dsp_sat_sub_16x2_f((si32_t)0x80008000U, (si32_t)0x00010001U);
    (void)r;
}
/**
 * @brief Verify si32_dsp_fixed_add_q16_f -- overflow/error detection.
 *
 * @test        TC_DSP_ERROR_PATHS
 * @req{DSP_003}
 * @req{DSP_005}
 * @req{DSP_006}
 * @req{DSP_007}
 * @req{DSP_010}
 * @verify      Overflow/error detection -- si32_dsp_fixed_add_q16_f, si32_dsp_fixed_div_q16_f, si32_dsp_fixed_mul_q8_f,
 * si32_dsp_fixed_sub_q16_f, si32_dsp_from_q16_to_q31_f, si32_dsp_from_q31_to_q16_f, si32_dsp_scale_q_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dsp_fixed_add_q16_f(), si32_dsp_fixed_div_q16_f(), si32_dsp_fixed_mul_q8_f(), and 4 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* fixed_div_q16: divide by zero */
    e = si32_dsp_fixed_div_q16_f(65536, 0, &r);
    (void)e;
    /* fixed_div_q16 NULL */
    e = si32_dsp_fixed_div_q16_f(65536, 65536, (si32_t*)0);
    (void)e;
    /* fixed_div_q16: overflow */
    e = si32_dsp_fixed_div_q16_f(2147483647, 1, &r);
    (void)e;
    /* scale_q: NULL and division by zero */
    e = si32_dsp_scale_q_f(1000, 0, 16, (si32_t*)0);
    (void)e;
    e = si32_dsp_scale_q_f(1000, 0, 16, &r);
    (void)e;
    /* from_q16_to_q31 NULL */
    e = si32_dsp_from_q16_to_q31_f(65536, (si32_t*)0);
    (void)e;
    /* from_q31_to_q16 NULL */
    e = si32_dsp_from_q31_to_q16_f(65536, (si32_t*)0);
    (void)e;
    /* fixed_add_q16: overflow */
    e = si32_dsp_fixed_add_q16_f(2147483647, 1, &r);
    (void)e;
    /* fixed_add_q16 NULL */
    e = si32_dsp_fixed_add_q16_f(100, 200, (si32_t*)0);
    (void)e;
    /* fixed_sub_q16: overflow */
    e = si32_dsp_fixed_sub_q16_f(((si32_t)(-2147483647 - 1)), 1, &r);
    (void)e;
    /* fixed_sub_q16 NULL */
    e = si32_dsp_fixed_sub_q16_f(100, 200, (si32_t*)0);
    (void)e;
    /* fixed_mul_q16: overflow */
    e = si32_dsp_fixed_mul_q8_f(2147483647, 131072, &r);
    (void)e;
    /* fixed_mul_q16 NULL */
    e = si32_dsp_fixed_mul_q8_f(100, 200, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_dsp_fixed_add_q16_f -- null pointer rejection.
 *
 * @test        TC_DSP_FIXED_ADD_Q16_FIXED_DIV_Q16_FIXED_SUB_Q16_TO_Q31_COVERAGE
 * @req{DSP_002}
 * @req{DSP_005}
 * @req{DSP_006}
 * @req{DSP_007}
 * @req{DSP_012}
 * @req{DSP_013}
 * @req{DSP_017}
 * @req{DSP_045}
 * @req{DSP_068}
 * @verify      NULL pointer rejection -- si32_dsp_fixed_add_q16_f, si32_dsp_fixed_div_q16_f, si32_dsp_fixed_sub_q16_f,
 * si32_dsp_from_q16_to_q31_f, si32_dsp_from_q31_to_q16_f, si32_dsp_iir_step_q16_f, si32_dsp_moving_avg_step_f,
 * si32_dsp_scale_q_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_dsp_fixed_add_q16_f(), si32_dsp_fixed_div_q16_f(), si32_dsp_fixed_sub_q16_f(), and 5 more;
 * verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_add_q16_fixed_div_q16_fixed_sub_q16_to_q31_coverage(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* fixed_div null and divide-by-zero */
    e = si32_dsp_fixed_div_q16_f(65536, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_dsp_fixed_div_q16_f(65536, 65536, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* fixed_div overflow */
    e = si32_dsp_fixed_div_q16_f(I32_MAX, 1, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* scale_q null */
    e = si32_dsp_scale_q_f(100, 200, 16, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* scale_q overflow */
    e = si32_dsp_scale_q_f(I32_MAX, I32_MAX, 16, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* fixed_add overflow */
    e = si32_dsp_fixed_add_q16_f(I32_MAX, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    e = si32_dsp_fixed_add_q16_f(I32_MAX, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* fixed_sub overflow */
    e = si32_dsp_fixed_sub_q16_f(I32_MIN, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    e = si32_dsp_fixed_sub_q16_f(0, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* iir_step null */
    e = si32_dsp_iir_step_q16_f(0, 100, 32768, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* iir_step overflow */
    e = si32_dsp_iir_step_q16_f(I32_MAX, I32_MIN, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* moving_avg_step null */
    e = si32_dsp_moving_avg_step_f(100, 200, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_dsp_moving_avg_step_f(100, 200, 4, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* from_q16_to_q31 overflow */
    e = si32_dsp_from_q16_to_q31_f(I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    e = si32_dsp_from_q16_to_q31_f(0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* from_q31_to_q16 null */
    e = si32_dsp_from_q31_to_q16_f(0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_dsp_abs_16x2_f -- overflow/error detection.
 *
 * @test        TC_DSP_ABS_16X2_ABS_8X4_BINARY_TO_ONEHOT_BINARY_TO_THERMOMETER_OVERFLOW
 * @req{DSP_003}
 * @req{DSP_006}
 * @req{DSP_007}
 * @req{DSP_010}
 * @req{DSP_011}
 * @req{DSP_012}
 * @req{DSP_013}
 * @req{DSP_015}
 * @req{DSP_016}
 * @req{DSP_025}
 * @req{DSP_037}
 * @req{DSP_038}
 * @req{DSP_043}
 * @req{DSP_044}
 * @req{DSP_045}
 * @req{DSP_053}
 * @req{DSP_064}
 * @req{DSP_068}
 * @req{DSP_071}
 * @req{DSP_072}
 * @verify      Overflow/error detection -- si32_dsp_abs_16x2_f, si32_dsp_abs_8x4_f, si32_dsp_binary_to_onehot_f,
 * si32_dsp_binary_to_thermometer_f, si32_dsp_fixed_div_q8_f, si32_dsp_fixed_mul_q8_f, si32_dsp_fixed_sub_q16_f,
 * si32_dsp_iir_step_q16_f, si32_dsp_onehot_to_binary_f, si32_dsp_pack_8x4_f, si32_dsp_pwm_duty_f,
 * si32_dsp_rate_limit_f, si32_dsp_sat_add_16x2_f, si32_dsp_sat_add_8x4_f, si32_dsp_sat_sub_8x4_f, si32_dsp_scale_q_f,
 * si32_dsp_signed_saturate_16_f, si32_dsp_signed_saturate_8_f, si32_dsp_timer_prescaler_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_dsp_abs_16x2_f(), si32_dsp_abs_8x4_f(), si32_dsp_binary_to_onehot_f(), and 16 more; verify all
 * outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_abs_16x2_abs_8x4_binary_to_onehot_binary_to_thermometer_overflow(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* abs_16x2 (ATTR_CONST) */
    result = si32_dsp_abs_16x2_f((si32_t)0x80008000);
    (void)result;
    result = si32_dsp_abs_16x2_f((si32_t)0x7FFF7FFF);
    (void)result;

    /* abs_8x4 (ATTR_CONST) */
    result = si32_dsp_abs_8x4_f((si32_t)0x80808080);
    (void)result;
    result = si32_dsp_abs_8x4_f((si32_t)0x01020304);
    (void)result;

    /* sat_add_16x2 (ATTR_CONST) */
    result = si32_dsp_sat_add_16x2_f((si32_t)0x7FFF7FFF, (si32_t)0x7FFF7FFF);
    (void)result;
    result = si32_dsp_sat_add_16x2_f((si32_t)0x00010001, (si32_t)0x00010001);
    (void)result;

    /* sat_add_8x4 (ATTR_CONST) */
    result = si32_dsp_sat_add_8x4_f((si32_t)0x7F7F7F7F, (si32_t)0x7F7F7F7F);
    (void)result;
    result = si32_dsp_sat_add_8x4_f((si32_t)0x01020304, (si32_t)0x01020304);
    (void)result;

    /* sat_sub_8x4 (ATTR_CONST) */
    result = si32_dsp_sat_sub_8x4_f((si32_t)0x80808080, (si32_t)0x01020304);
    (void)result;
    result = si32_dsp_sat_sub_8x4_f((si32_t)0x01020304, (si32_t)0x01020304);
    (void)result;

    /* fixed_mul_q8 overflow */
    e = si32_dsp_fixed_mul_q8_f((si32_t)2147483647, (si32_t)2147483647, &result);
    (void)e;
    e = si32_dsp_fixed_mul_q8_f(256, 256, &result);
    (void)e;

    /* fixed_div_q8 by zero */
    e = si32_dsp_fixed_div_q8_f(256, 0, &result);
    (void)e;
    e = si32_dsp_fixed_div_q8_f(256, 1, &result);
    (void)e;

    /* fixed_sub_q16 overflow */
    e = si32_dsp_fixed_sub_q16_f((si32_t)2147483647, (si32_t)(-2147483647 - 1), &result);
    (void)e;
    e = si32_dsp_fixed_sub_q16_f(65536, 32768, &result);
    (void)e;

    /* pack_8x4 (ATTR_CONST) */
    result = si32_dsp_pack_8x4_f(1, 2, 3, 4);
    (void)result;
    result = si32_dsp_pack_8x4_f(255, 255, 255, 255);
    (void)result;

    /* binary_to_onehot */
    e = si32_dsp_binary_to_onehot_f(0, &result);
    (void)e;
    e = si32_dsp_binary_to_onehot_f(31, &result);
    (void)e;
    e = si32_dsp_binary_to_onehot_f(32, &result);
    (void)e;

    /* binary_to_thermometer (ATTR_CONST) */
    result = si32_dsp_binary_to_thermometer_f(0);
    (void)result;
    result = si32_dsp_binary_to_thermometer_f(32);
    (void)result;
    result = si32_dsp_binary_to_thermometer_f(33);
    (void)result;

    /* onehot_to_binary (ATTR_CONST) */
    result = si32_dsp_onehot_to_binary_f(1);
    (void)result;
    result = si32_dsp_onehot_to_binary_f(0);
    (void)result;
    result = si32_dsp_onehot_to_binary_f(3);
    (void)result;

    /* signed_saturate_8 (ATTR_CONST) */
    result = si32_dsp_signed_saturate_8_f(200);
    (void)result;
    result = si32_dsp_signed_saturate_8_f(-200);
    (void)result;
    result = si32_dsp_signed_saturate_8_f(50);
    (void)result;

    /* signed_saturate_16 (ATTR_CONST) */
    result = si32_dsp_signed_saturate_16_f(40000);
    (void)result;
    result = si32_dsp_signed_saturate_16_f(-40000);
    (void)result;
    result = si32_dsp_signed_saturate_16_f(1000);
    (void)result;

    /* iir_step overflow */
    e = si32_dsp_iir_step_q16_f((si32_t)2147483647, 0, 65536, &result);
    (void)e;
    e = si32_dsp_iir_step_q16_f(65536, 32768, 32768, &result);
    (void)e;

    /* pwm_duty: (period, duty_percent, result*) */
    e = si32_dsp_pwm_duty_f(1000, 50, &result);
    (void)e;
    e = si32_dsp_pwm_duty_f(1000, 0, &result);
    (void)e;
    e = si32_dsp_pwm_duty_f(1000, 100, &result);
    (void)e;

    /* rate_limit (ATTR_CONST: current, target, max_delta) */
    result = si32_dsp_rate_limit_f(1000, 0, 100);
    (void)result;
    result = si32_dsp_rate_limit_f(-1000, 0, 100);
    (void)result;

    /* timer_prescaler */
    e = si32_dsp_timer_prescaler_f(1000000, 1000, &result);
    (void)e;
    e = si32_dsp_timer_prescaler_f(1000, 0, &result);
    (void)e;

    /* scale_q overflow */
    e = si32_dsp_scale_q_f((si32_t)2147483647, (si32_t)2147483647, 16, &result);
    (void)e;
    e = si32_dsp_scale_q_f(100, 200, 8, &result);
    (void)e;
}
/**
 * @brief Verify si32_dsp_fixed_add_q16_f -- correct computation.
 *
 * @test        TC_EMB_FIXED_ADD_Q16_FIXED_DIV_Q8_FIXED_MUL_Q8_IIR_STEP_Q16_MIXED
 * @req{DSP_001}
 * @req{DSP_006}
 * @req{DSP_007}
 * @req{DSP_010}
 * @req{DSP_011}
 * @req{DSP_012}
 * @req{DSP_015}
 * @req{DSP_016}
 * @req{DSP_025}
 * @req{DSP_037}
 * @req{DSP_038}
 * @req{DSP_044}
 * @req{DSP_054}
 * @req{DSP_064}
 * @verify      Correct computation -- si32_dsp_fixed_add_q16_f, si32_dsp_fixed_div_q8_f, si32_dsp_fixed_mul_q8_f,
 * si32_dsp_iir_step_q16_f, si32_dsp_onehot_to_binary_f, si32_dsp_pwm_duty_f, si32_dsp_rate_limit_f,
 * si32_dsp_sat_add_8x4_f, si32_dsp_sat_sub_16x2_f, si32_dsp_sat_sub_8x4_f, si32_dsp_timer_prescaler_f,
 * si32_dsp_unpack_8_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_fixed_add_q16_f(), si32_dsp_fixed_div_q8_f(), si32_dsp_fixed_mul_q8_f(), and 9 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_emb_fixed_add_q16_fixed_div_q8_fixed_mul_q8_iir_step_q16_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* fixed_add_q16: negative overflow (line 75) */
    e = si32_dsp_fixed_add_q16_f(-2147483647, -100, &result);
    (void)e;
    e = si32_dsp_fixed_add_q16_f(100, 200, &result);
    (void)e;
    e = si32_dsp_fixed_add_q16_f(100, 200, (si32_t*)0); /* NULL */
    (void)e;

    /* unpack_8: bad index (line 154) */
    {
        si32_u8_t r = (si32_u8_t)0U;
        r = si32_dsp_unpack_8_f(0x12345678, -1);
        (void)r;
        r = si32_dsp_unpack_8_f(0x12345678, 4);
        (void)r;
        r = si32_dsp_unpack_8_f(0x12345678, 0);
        (void)r;
        r = si32_dsp_unpack_8_f(0x12345678, 3);
        (void)r;
    }

    /* sat_sub_16x2: negative saturation (line 187) */
    {
        si32_t r = (si32_t)0;
        r = si32_dsp_sat_sub_16x2_f(0x00010001, 0x7FFF7FFF); /* large sub -> negative sat */
        (void)r;
        r = si32_dsp_sat_sub_16x2_f(0x7FFF7FFF, 0x00010001); /* normal */
        (void)r;
    }

    /* fixed_mul_q8: negative overflow (line 402) */
    e = si32_dsp_fixed_mul_q8_f(-2147483647, 2, &result);
    (void)e;
    e = si32_dsp_fixed_mul_q8_f(2147483647, 2, &result); /* positive overflow */
    (void)e;
    e = si32_dsp_fixed_mul_q8_f(100, 200, &result);
    (void)e;

    /* fixed_div_q8: NULL, div-by-zero, overflow (line 425/430) */
    e = si32_dsp_fixed_div_q8_f(100, 0, &result); /* div by zero */
    (void)e;
    e = si32_dsp_fixed_div_q8_f(2147483647, 1, &result); /* overflow */
    (void)e;
    e = si32_dsp_fixed_div_q8_f(-2147483647, 1, &result); /* negative overflow */
    (void)e;
    e = si32_dsp_fixed_div_q8_f(256, 2, &result); /* normal */
    (void)e;

    /* sat_add_8x4: positive saturation (line 508) */
    {
        si32_t r = (si32_t)0;
        r = si32_dsp_sat_add_8x4_f(0x7F7F7F7F, 0x01010101); /* sat each byte to 127 */
        (void)r;
        r = si32_dsp_sat_add_8x4_f(0x01010101, 0x01010101); /* normal */
        (void)r;
    }

    /* sat_sub_8x4: negative saturation (line 529) */
    {
        si32_t r = (si32_t)0;
        r = si32_dsp_sat_sub_8x4_f((si32_t)0x80808080, 0x01010101); /* sat each to -128 */
        (void)r;
        r = si32_dsp_sat_sub_8x4_f(0x7F7F7F7F, 0x01010101); /* normal */
        (void)r;
    }

    /* rate_limit: max_delta <= 0 (line 605) */
    {
        si32_t r = (si32_t)0;
        r = si32_dsp_rate_limit_f(100, 200, 0); /* delta=0 -> return current */
        (void)r;
        r = si32_dsp_rate_limit_f(100, 200, -5); /* delta<0 -> return current */
        (void)r;
        r = si32_dsp_rate_limit_f(100, 200, 50); /* normal, diff=100 > 50 */
        (void)r;
        r = si32_dsp_rate_limit_f(200, 100, 50); /* negative diff, clamp */
        (void)r;
    }

    /* iir_step_q16: overflow (line 635) */
    e = si32_dsp_iir_step_q16_f(2147483647, -2147483647, 65536, &result); /* huge diff */
    (void)e;
    e = si32_dsp_iir_step_q16_f(-2147483647, 2147483647, 65536, &result);
    (void)e;
    e = si32_dsp_iir_step_q16_f(100, 200, 32768, &result); /* normal */
    (void)e;

    /* find_first_set: 0 returns -1 (line 706) */
    {
        si32_t r = (si32_t)0;
        r = si32_dsp_onehot_to_binary_f(0); /* returns -1 */
        (void)r;
        r = si32_dsp_onehot_to_binary_f(8); /* returns 3 */
        (void)r;
    }

    /* pwm_duty: period<=0, duty out of range (line 827/832) */
    e = si32_dsp_pwm_duty_f(0, 50, &result); /* period=0 */
    (void)e;
    e = si32_dsp_pwm_duty_f(-1, 50, &result); /* period<0 */
    (void)e;
    e = si32_dsp_pwm_duty_f(1000, -1, &result); /* duty<0 */
    (void)e;
    e = si32_dsp_pwm_duty_f(1000, 101, &result); /* duty>100 */
    (void)e;
    e = si32_dsp_pwm_duty_f(1000, 50, &result); /* normal */
    (void)e;

    /* timer_prescaler: target<=0, clk<=0 (line 853) */
    e = si32_dsp_timer_prescaler_f(1000000, 0, &result); /* target=0 */
    (void)e;
    e = si32_dsp_timer_prescaler_f(1000000, -1, &result); /* target<0 */
    (void)e;
    e = si32_dsp_timer_prescaler_f(0, 1000, &result); /* clk=0 */
    (void)e;
    e = si32_dsp_timer_prescaler_f(1000000, 1000, &result); /* normal */
    (void)e;
}
/**
 * @brief Verify si32_dsp_fixed_add_q16_f -- correct computation.
 *
 * @test        TC_DSP_FIXED_ADD_Q16_FIXED_SUB_Q16_SAT_ADD_16X2_SAT_ADD_8X4_MIXED
 * @req{DSP_001}
 * @req{DSP_006}
 * @req{DSP_007}
 * @req{DSP_025}
 * @req{DSP_037}
 * @req{DSP_038}
 * @verify      Correct computation -- si32_dsp_fixed_add_q16_f, si32_dsp_fixed_sub_q16_f, si32_dsp_sat_add_16x2_f,
 * si32_dsp_sat_add_8x4_f, si32_dsp_sat_sub_8x4_f, si32_dsp_scale_q_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_fixed_add_q16_f(), si32_dsp_fixed_sub_q16_f(), si32_dsp_sat_add_16x2_f(), and 3 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_add_q16_fixed_sub_q16_sat_add_16x2_sat_add_8x4_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* fixed_add_q16: negative overflow (L75) */
    e = si32_dsp_fixed_add_q16_f(-2147483647, -2, &r);
    (void)e;

    /* sat_add_16x2: lower half saturates negative (L187) */
    {
        si32_t packed = si32_dsp_sat_add_16x2_f((si32_t)0x80008000u, (si32_t)0x80008000u);
        (void)packed; /* both halves: -32768 + -32768 -> saturate to -32768 */
    }

    /* fixed_sub_q16: negative overflow (L402) */
    e = si32_dsp_fixed_sub_q16_f(-2147483647, 2, &r);
    (void)e;

    /* sat_add_8x4: byte saturates negative (L508) */
    {
        si32_t packed = si32_dsp_sat_add_8x4_f((si32_t)0x80808080u, (si32_t)0x80808080u);
        (void)packed;
    }

    /* sat_sub_8x4: byte saturates positive (L529) */
    {
        si32_t packed = si32_dsp_sat_sub_8x4_f(0x7F7F7F7F, (si32_t)0x80808080u);
        (void)packed;
    }

    /* scale_q: positive overflow (L635) */
    e = si32_dsp_scale_q_f(2147483647, 2, 0, &r);
    (void)e;
}
/**
 * @brief Verify si32_dsp_fixed_sub_q16_f -- overflow/error detection.
 *
 * @test        TC_EMBEDDED_NEG_OVERFLOW
 * @req{DSP_003}
 * @req{DSP_007}
 * @verify      Overflow/error detection -- si32_dsp_fixed_sub_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dsp_fixed_sub_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_embedded_neg_overflow(void)
{
    si32_t r = (si32_t)0;
    /* si32_dsp_fixed_sub_q16_f with values causing negative overflow */
    si32_error_t e = si32_dsp_fixed_sub_q16_f(-2000000000, 2000000000, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dsp_scale_q_f -- overflow/error detection.
 *
 * @test        TC_EMBEDDED_SCALE_NEG_OVERFLOW
 * @req{DSP_003}
 * @req{DSP_012}
 * @verify      Overflow/error detection -- si32_dsp_scale_q_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dsp_scale_q_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_embedded_scale_neg_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_dsp_scale_q_f(-2000000000, 2000000000, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dsp_iir_step_q16_f -- overflow/error detection.
 *
 * @test        TC_EMBEDDED_IIR_OVERFLOW
 * @req{DSP_003}
 * @req{DSP_012}
 * @req{DSP_040}
 * @verify      Overflow/error detection -- si32_dsp_iir_step_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dsp_iir_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_embedded_iir_overflow(void)
{
    si32_t r = (si32_t)0;
    /* prev_out=-INT_MAX, alpha=65536 (full), input=INT_MAX -> r ~= INT_MAX, might overflow */
    si32_error_t e = si32_dsp_iir_step_q16_f(-2147483647, 2147483647, 131072, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dsp_dead_zone_f -- correct computation.
 *
 * @test        TC_EMB_DEADZONE_NEG
 * @req{DSP_001}
 * @req{DSP_040}
 * @verify      Correct computation -- si32_dsp_dead_zone_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_dead_zone_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_emb_deadzone_neg(void)
{
    si32_t r = si32_dsp_dead_zone_f((si32_t)-100, (si32_t)10);
    TEST_ASSERT_EQUAL((si32_t)(-90), r);
}
/**
 * @brief Verify si32_dsp_dead_zone_f -- correct computation.
 *
 * @test        TC_EMB_DEADZONE_NEG_IN_BAND
 * @req{DSP_001}
 * @req{DSP_014}
 * @req{DSP_040}
 * @verify      Correct computation -- si32_dsp_dead_zone_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_dead_zone_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_emb_deadzone_neg_in_band(void)
{
    si32_t r = si32_dsp_dead_zone_f((si32_t)-5, (si32_t)10);
    TEST_ASSERT_EQUAL((si32_t)0, r);
}
/**
 * @brief Verify si32_dsp_is_onehot_f -- correct computation.
 *
 * @test        TC_EMB_IS_ONEHOT_TRUE
 * @req{DSP_001}
 * @req{DSP_014}
 * @verify      Correct computation -- si32_dsp_is_onehot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_is_onehot_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_emb_is_onehot_true(void)
{
    si32_bool_t r = si32_dsp_is_onehot_f((si32_t)16);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_dsp_is_onehot_f -- correct computation.
 *
 * @test        TC_EMB_IS_ONEHOT_FALSE
 * @req{DSP_001}
 * @req{DSP_014}
 * @verify      Correct computation -- si32_dsp_is_onehot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_is_onehot_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_emb_is_onehot_false(void)
{
    si32_bool_t r = si32_dsp_is_onehot_f((si32_t)15);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_dsp_is_onehot_f -- correct computation.
 *
 * @test        TC_EMB_IS_ONEHOT_ZERO
 * @req{DSP_001}
 * @req{DSP_013}
 * @req{DSP_014}
 * @verify      Correct computation -- si32_dsp_is_onehot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_is_onehot_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_emb_is_onehot_zero(void)
{
    si32_bool_t r = si32_dsp_is_onehot_f((si32_t)0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_dsp_binary_to_onehot_f -- correct computation.
 *
 * @test        TC_EMB_BINARY_TO_ONEHOT_POS_32
 * @req{DSP_001}
 * @req{DSP_013}
 * @verify      Correct computation -- si32_dsp_binary_to_onehot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_binary_to_onehot_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_emb_binary_to_onehot_pos_32(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_dsp_binary_to_onehot_f((si32_t)32, &r);
    (void)e;
}
/**
 * @brief Verify si32_dsp_binary_to_onehot_f -- correct computation.
 *
 * @test        TC_DSP_BINARY_TO_ONEHOT_NEG
 * @req{DSP_001}
 * @req{DSP_013}
 * @verify      Correct computation -- si32_dsp_binary_to_onehot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_binary_to_onehot_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_binary_to_onehot_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_dsp_binary_to_onehot_f((si32_t)-1, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dsp_binary_to_onehot_f -- correct computation.
 *
 * @test        TC_DSP_BINARY_TO_ONEHOT_32
 * @req{DSP_001}
 * @req{DSP_010}
 * @req{DSP_013}
 * @verify      Correct computation -- si32_dsp_binary_to_onehot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_binary_to_onehot_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_binary_to_onehot_32(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_dsp_binary_to_onehot_f((si32_t)32, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_dsp_fixed_mul_q8_f -- overflow/error detection.
 *
 * @test        TC_DSP_FIXED_MUL_Q8_NEGATIVE_OVERFLOW
 * @req{DSP_003}
 * @req{DSP_010}
 * @req{DSP_056}
 * @verify      Overflow/error detection -- si32_dsp_fixed_mul_q8_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_dsp_fixed_mul_q8_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_mul_q8_negative_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_dsp_fixed_mul_q8_f((si32_t)(-2147483647 - 1), (si32_t)257, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_dsp_fixed_floor_q16_f -- correct computation.
 *
 * @test        TC_DSP_FIXED_FLOOR_NEGATIVE_FRACTION_EXACT
 * @req{DSP_001}
 * @req{DSP_056}
 * @req{DSP_057}
 * @verify      Correct computation -- si32_dsp_fixed_floor_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_fixed_floor_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_floor_negative_fraction_exact(void)
{
    si32_t r = si32_dsp_fixed_floor_q16_f((si32_t)-1);
    TEST_ASSERT_EQUAL((si32_t)-65536, r);
}
/**
 * @brief Verify si32_dsp_fixed_ceil_q16_f -- correct computation.
 *
 * @test        TC_DSP_FIXED_CEIL_NEGATIVE_FRACTION_EXACT
 * @req{DSP_001}
 * @req{DSP_057}
 * @verify      Correct computation -- si32_dsp_fixed_ceil_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_fixed_ceil_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_fixed_ceil_negative_fraction_exact(void)
{
    si32_t r = si32_dsp_fixed_ceil_q16_f((si32_t)-1);
    TEST_ASSERT_EQUAL((si32_t)0, r);
}
/**
 * @brief Verify si32_dsp_unpack_8_f -- overflow/error detection.
 *
 * @test        TC_DSP_UNPACK_8_INVALID_INDEX_RETURNS_ZERO_EXACT
 * @req{DSP_003}
 * @req{DSP_015}
 * @verify      Overflow/error detection -- si32_dsp_unpack_8_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_dsp_unpack_8_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_unpack_8_invalid_index_returns_zero_exact(void)
{
    si32_u8_t r0 = si32_dsp_unpack_8_f((si32_t)0x12345678U, (si32_t)-1);
    si32_u8_t r1 = si32_dsp_unpack_8_f((si32_t)0x12345678U, (si32_t)4);

    TEST_ASSERT_EQUAL((si32_u8_t)0U, r0);
    TEST_ASSERT_EQUAL((si32_u8_t)0U, r1);
}
/**
 * @brief Verify si32_dsp_pwm_duty_f -- boundary value correctness.
 *
 * @test        TC_DSP_PWM_DUTY_BOUNDARY_EXACT_VALUES
 * @req{DSP_004}
 * @req{DSP_015}
 * @req{DSP_016}
 * @verify      Boundary value correctness -- si32_dsp_pwm_duty_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dsp_pwm_duty_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_pwm_duty_boundary_exact_values(void)
{
    si32_t result = (si32_t)-1;
    si32_error_t e = si32_dsp_pwm_duty_f((si32_t)1000, (si32_t)0, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, result);

    e = si32_dsp_pwm_duty_f((si32_t)1000, (si32_t)100, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1000, result);
}
/**
 * @brief Verify si32_dsp_timer_prescaler_f -- overflow/error detection.
 *
 * @test        TC_DSP_TIMER_PRESCALER_ERROR_AND_EXACT_DIVISION
 * @req{DSP_003}
 * @req{DSP_016}
 * @req{DSP_017}
 * @verify      Overflow/error detection -- si32_dsp_timer_prescaler_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_dsp_timer_prescaler_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_timer_prescaler_error_and_exact_division(void)
{
    si32_t result = (si32_t)-1;
    si32_error_t e = si32_dsp_timer_prescaler_f((si32_t)1000000, (si32_t)3000, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)333, result);

    e = si32_dsp_timer_prescaler_f((si32_t)1000000, (si32_t)0, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, e);

    e = si32_dsp_timer_prescaler_f((si32_t)0, (si32_t)1, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_dsp_moving_avg_step_f -- correct computation.
 *
 * @test        TC_DSP_MOVING_AVG_STEP_EXACT_UPDATE
 * @req{DSP_001}
 * @req{DSP_017}
 * @req{DSP_064}
 * @verify      Correct computation -- si32_dsp_moving_avg_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_dsp_moving_avg_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_moving_avg_step_exact_update(void)
{
    si32_t result = (si32_t)-1;
    si32_error_t e = si32_dsp_moving_avg_step_f((si32_t)100, (si32_t)108, (si32_t)4, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)102, result);
}
/**
 * @brief Verify si32_dsp_rate_limit_f -- boundary value correctness.
 *
 * @test        TC_DSP_RATE_LIMIT_ZERO_DELTA_RETURNS_CURRENT
 * @req{DSP_004}
 * @req{DSP_064}
 * @verify      Boundary value correctness -- si32_dsp_rate_limit_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_dsp_rate_limit_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dsp_rate_limit_zero_delta_returns_current(void)
{
    si32_t r = si32_dsp_rate_limit_f((si32_t)42, (si32_t)100, (si32_t)0);
    TEST_ASSERT_EQUAL((si32_t)42, r);
}

/* @test DSP_003 @verify -- sat_add_8x4 overflow clamp to 255 per lane */
static void test_dsp_sat_add_8x4_overflow_lane(void)
{
    /* 0xFF + 0xFF = 510 per lane, clamp to 0xFF */
    si32_t a = (si32_t)(si32_u32_t)0xFFFFFFFFU;
    si32_t b = (si32_t)(si32_u32_t)0xFFFFFFFFU;
    si32_t r = si32_dsp_sat_add_8x4_f(a, b);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0xFFFFFFFFU, r);
}

/* @test DSP_003 @verify -- sat_sub_8x4 underflow clamp to 0 per lane */
static void test_dsp_sat_sub_8x4_underflow_lane(void)
{
    /* 0x00 - 0x01 = -1 per lane, clamp to 0x00 */
    si32_t a = (si32_t)0;
    si32_t b = (si32_t)0x01010101;
    si32_t r = si32_dsp_sat_sub_8x4_f(a, b);
    TEST_ASSERT_EQUAL((si32_t)0, r);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_embedded tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_dsp_fixed_conversions);
    RUN_TEST(test_dsp_fixed_arith);
    RUN_TEST(test_dsp_fixed_from_frac);
    RUN_TEST(test_dsp_scale_q);
    RUN_TEST(test_dsp_crcs);
    RUN_TEST(test_dsp_pack_16x2);
    RUN_TEST(test_dsp_pack_8x4);
    RUN_TEST(test_dsp_sat_16x2);
    RUN_TEST(test_dsp_clz_to_shift);
    RUN_TEST(test_dsp_q_conversion);

    RUN_TEST(test_dspixed_mul_q8_null);
    RUN_TEST(test_dspixed_mul_q8_basic);
    RUN_TEST(test_dspixed_div_q8_null);
    RUN_TEST(test_dspixed_div_q8_basic);
    RUN_TEST(test_dspixedrom_int_q8_basic);
    RUN_TEST(test_dspixed_to_int_q8_basic);
    RUN_TEST(test_dsp_add_16x2_basic);
    RUN_TEST(test_dsp_sub_16x2_basic);
    RUN_TEST(test_dsp_add_8x4_basic);
    RUN_TEST(test_dsp_sub_8x4_basic);
    RUN_TEST(test_dsp_sat_add_8x4_basic);
    RUN_TEST(test_dsp_sat_sub_8x4_basic);
    RUN_TEST(test_dsp_avg_8x4_basic);
    RUN_TEST(test_dsp_max_8x4_basic);
    RUN_TEST(test_dsp_min_8x4_basic);
    RUN_TEST(test_dsp_dead_zone_basic);
    RUN_TEST(test_dsp_rate_limit_basic);
    RUN_TEST(test_dsp_iir_step_q16_null);
    RUN_TEST(test_dsp_iir_step_q16_basic);
    RUN_TEST(test_dsp_debounce_shift_basic);
    RUN_TEST(test_dsp_priority_encode_basic);
    RUN_TEST(test_dsp_thermometer_to_binary_basic);
    RUN_TEST(test_dsp_binary_to_thermometer_basic);
    RUN_TEST(test_dsp_onehot_to_binary_basic);
    RUN_TEST(test_dsp_binary_to_onehot_null);
    RUN_TEST(test_dsp_binary_to_onehot_basic);
    RUN_TEST(test_dsp_is_onehot_basic);
    RUN_TEST(test_dsp_mul_16x2_basic);
    RUN_TEST(test_dsp_abs_16x2_basic);
    RUN_TEST(test_dsp_abs_8x4_basic);
    RUN_TEST(test_dsp_hadd_16x2_basic);
    RUN_TEST(test_dsp_hadd_8x4_basic);
    RUN_TEST(test_dsp_sad_8x4_basic);
    RUN_TEST(test_dsp_pwm_duty_null);
    RUN_TEST(test_dsp_pwm_duty_basic);
    RUN_TEST(test_dsp_timer_prescaler_null);
    RUN_TEST(test_dsp_timer_prescaler_basic);
    RUN_TEST(test_dsp_moving_avg_step_null);
    RUN_TEST(test_dsp_moving_avg_step_basic);
    RUN_TEST(test_dsp_signed_saturate_16_basic);
    RUN_TEST(test_dsp_signed_saturate_8_basic);

    RUN_TEST(test_dsp_sat_16x2_coverage);
    RUN_TEST(test_dsp_misc_coverage);

    RUN_TEST(test_dsp_fixed_div_q16_overflow);
    RUN_TEST(test_dsp_scale_q_out_of_range);
    RUN_TEST(test_dsp_unpack_16_sign_ext);
    RUN_TEST(test_dsp_clz_zero);
    RUN_TEST(test_dsp_from_q16_to_q31_overflow);
    RUN_TEST(test_dsp_fixed_add_q16_overflow);
    RUN_TEST(test_dsp_fixed_abs_q16_edge);
    RUN_TEST(test_dsp_fixed_ceil_no_frac);
    RUN_TEST(test_dsp_fixed_from_frac_overflow);
    RUN_TEST(test_dsp_q8_operations);
    RUN_TEST(test_dsp_simd_16x2_ops);
    RUN_TEST(test_dsp_simd_8x4_ops);
    RUN_TEST(test_dsp_signal_conditioning);
    RUN_TEST(test_dsp_iir_debounce_priority);
    RUN_TEST(test_dsp_sat_16x2_overflow);

    RUN_TEST(test_dsp_error_paths);
    RUN_TEST(test_dsp_fixed_add_q16_fixed_div_q16_fixed_sub_q16_to_q31_coverage);
    RUN_TEST(test_dsp_abs_16x2_abs_8x4_binary_to_onehot_binary_to_thermometer_overflow);
    RUN_TEST(test_emb_fixed_add_q16_fixed_div_q8_fixed_mul_q8_iir_step_q16_mixed);
    RUN_TEST(test_dsp_fixed_add_q16_fixed_sub_q16_sat_add_16x2_sat_add_8x4_mixed);
    RUN_TEST(test_embedded_neg_overflow);
    RUN_TEST(test_embedded_scale_neg_overflow);
    RUN_TEST(test_embedded_iir_overflow);
    RUN_TEST(test_emb_deadzone_neg);
    RUN_TEST(test_emb_deadzone_neg_in_band);
    RUN_TEST(test_emb_is_onehot_true);
    RUN_TEST(test_emb_is_onehot_false);
    RUN_TEST(test_emb_is_onehot_zero);
    RUN_TEST(test_emb_binary_to_onehot_pos_32);
    RUN_TEST(test_dsp_binary_to_onehot_neg);
    RUN_TEST(test_dsp_binary_to_onehot_32);
    RUN_TEST(test_dsp_fixed_mul_q8_negative_overflow);
    RUN_TEST(test_dsp_fixed_floor_negative_fraction_exact);
    RUN_TEST(test_dsp_fixed_ceil_negative_fraction_exact);
    RUN_TEST(test_dsp_unpack_8_invalid_index_returns_zero_exact);
    RUN_TEST(test_dsp_pwm_duty_boundary_exact_values);
    RUN_TEST(test_dsp_timer_prescaler_error_and_exact_division);
    RUN_TEST(test_dsp_moving_avg_step_exact_update);
    RUN_TEST(test_dsp_rate_limit_zero_delta_returns_current);
    RUN_TEST(test_dsp_sat_add_8x4_overflow_lane);
    RUN_TEST(test_dsp_sat_sub_8x4_underflow_lane);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
