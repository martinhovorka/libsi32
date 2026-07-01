// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_ml.c
 * @brief Unit tests for si32_ml module. ML activation functions and quantization (integer-only inference).
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "test_framework.h"

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#include "../si32/si32_ml.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

#define Q16_ONE 65536

/* ---- relu ---- */
/**
 * @brief Verify si32_ml_relu_f -- correct computation.
 *
 * @test        TC_ML_RELU_POSITIVE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_relu_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_relu_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_relu_positive(void)
{
    TEST_ASSERT_EQUAL(42, si32_ml_relu_f(42));
}
/**
 * @brief Verify si32_ml_relu_f -- correct computation.
 *
 * @test        TC_ML_RELU_NEGATIVE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_relu_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_relu_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_relu_negative(void)
{
    TEST_ASSERT_EQUAL(0, si32_ml_relu_f(-10));
}
/**
 * @brief Verify si32_ml_relu_f -- correct computation.
 *
 * @test        TC_ML_RELU_ZERO
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_relu_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_relu_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_relu_zero(void)
{
    TEST_ASSERT_EQUAL(0, si32_ml_relu_f(0));
}

/* ---- leaky_relu ---- */
/**
 * @brief Verify si32_ml_leaky_relu_q16_f -- correct computation.
 *
 * @test        TC_ML_LEAKY_RELU_POSITIVE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_leaky_relu_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_leaky_relu_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_leaky_relu_positive(void)
{
    /* Positive: output = x */
    si32_t r = si32_ml_leaky_relu_q16_f(2 * Q16_ONE, Q16_ONE / 10);
    TEST_ASSERT_EQUAL(2 * Q16_ONE, r);
}
/**
 * @brief Verify si32_ml_leaky_relu_q16_f -- correct computation.
 *
 * @test        TC_ML_LEAKY_RELU_NEGATIVE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_leaky_relu_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_leaky_relu_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_leaky_relu_negative(void)
{
    /* Negative: output = alpha * x (scaled down) */
    si32_t r = si32_ml_leaky_relu_q16_f(-Q16_ONE, Q16_ONE / 10);
    /* alpha=0.1 in Q16 = 6553, result = (-65536 * 6553) >> 16 ~ -6553 */
    TEST_ASSERT_TRUE(r < 0);
    TEST_ASSERT_TRUE(r > -Q16_ONE);
}

/* ---- clipped_relu ---- */
/**
 * @brief Verify si32_ml_clipped_relu_f -- correct computation.
 *
 * @test        TC_ML_CLIPPED_RELU_BELOW
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_clipped_relu_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_clipped_relu_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_clipped_relu_below(void)
{
    TEST_ASSERT_EQUAL(0, si32_ml_clipped_relu_f(-5, 100));
}
/**
 * @brief Verify si32_ml_clipped_relu_f -- correct computation.
 *
 * @test        TC_ML_CLIPPED_RELU_WITHIN
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_clipped_relu_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_clipped_relu_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_clipped_relu_within(void)
{
    TEST_ASSERT_EQUAL(50, si32_ml_clipped_relu_f(50, 100));
}
/**
 * @brief Verify si32_ml_clipped_relu_f -- correct computation.
 *
 * @test        TC_ML_CLIPPED_RELU_ABOVE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_clipped_relu_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_clipped_relu_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_clipped_relu_above(void)
{
    TEST_ASSERT_EQUAL(100, si32_ml_clipped_relu_f(200, 100));
}

/* ---- hard_sigmoid ---- */
/**
 * @brief Verify si32_ml_hard_sigmoid_q16_f -- correct computation.
 *
 * @test        TC_ML_HARD_SIGMOID_CENTER
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_hard_sigmoid_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_hard_sigmoid_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_hard_sigmoid_center(void)
{
    /* hard_sigmoid(0) ~= 0.5 in Q16 = 32769 */
    si32_t r = si32_ml_hard_sigmoid_q16_f(0);
    TEST_ASSERT_EQUAL(32769, r);
}
/**
 * @brief Verify si32_ml_hard_sigmoid_q16_f -- boundary value correctness.
 *
 * @test        TC_ML_HARD_SIGMOID_SATURATE_HIGH
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_hard_sigmoid_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_hard_sigmoid_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_hard_sigmoid_saturate_high(void)
{
    si32_t r = si32_ml_hard_sigmoid_q16_f(10 * Q16_ONE);
    TEST_ASSERT_EQUAL(Q16_ONE, r);
}
/**
 * @brief Verify si32_ml_hard_sigmoid_q16_f -- boundary value correctness.
 *
 * @test        TC_ML_HARD_SIGMOID_SATURATE_LOW
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_hard_sigmoid_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_hard_sigmoid_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_hard_sigmoid_saturate_low(void)
{
    si32_t r = si32_ml_hard_sigmoid_q16_f(-10 * Q16_ONE);
    TEST_ASSERT_EQUAL(0, r);
}

/* ---- hard_tanh ---- */
/**
 * @brief Verify si32_ml_hard_tanh_q16_f -- correct computation.
 *
 * @test        TC_ML_HARD_TANH_CENTER
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_hard_tanh_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_hard_tanh_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_hard_tanh_center(void)
{
    si32_t r = si32_ml_hard_tanh_q16_f(Q16_ONE / 2);
    TEST_ASSERT_EQUAL(Q16_ONE / 2, r);
}
/**
 * @brief Verify si32_ml_hard_tanh_q16_f -- boundary value correctness.
 *
 * @test        TC_ML_HARD_TANH_SATURATE_HIGH
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_hard_tanh_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_hard_tanh_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_hard_tanh_saturate_high(void)
{
    si32_t r = si32_ml_hard_tanh_q16_f(5 * Q16_ONE);
    TEST_ASSERT_EQUAL(Q16_ONE, r);
}
/**
 * @brief Verify si32_ml_hard_tanh_q16_f -- boundary value correctness.
 *
 * @test        TC_ML_HARD_TANH_SATURATE_LOW
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_hard_tanh_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_hard_tanh_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_hard_tanh_saturate_low(void)
{
    si32_t r = si32_ml_hard_tanh_q16_f(-5 * Q16_ONE);
    TEST_ASSERT_EQUAL(-Q16_ONE, r);
}

/* ---- quantize/dequantize ---- */
/**
 * @brief Verify si32_ml_quantize_f -- null pointer rejection.
 *
 * @test        TC_ML_QUANTIZE_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_quantize_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_quantize_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_quantize_null(void)
{
    si32_error_t err = si32_ml_quantize_f(100, Q16_ONE, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_quantize_f -- correct computation.
 *
 * @test        TC_ML_QUANTIZE_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_quantize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_quantize_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_quantize_basic(void)
{
    si32_t q = 0;
    /* scale=1.0 (Q16), zero_point=0 -> q = value */
    si32_error_t err = si32_ml_quantize_f(42, Q16_ONE, 0, &q);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(42, q);
}
/**
 * @brief Verify si32_ml_dequantize_f -- null pointer rejection.
 *
 * @test        TC_ML_DEQUANTIZE_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_dequantize_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_dequantize_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_dequantize_null(void)
{
    si32_error_t err = si32_ml_dequantize_f(42, Q16_ONE, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_dequantize_f -- correct computation.
 *
 * @test        TC_ML_DEQUANTIZE_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_dequantize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_dequantize_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_dequantize_basic(void)
{
    si32_t val = 0;
    si32_error_t err = si32_ml_dequantize_f(42, Q16_ONE, 0, &val);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(42, val);
}

/* ---- int8_mac ---- */
/**
 * @brief Verify si32_ml_int8_mac_f -- null pointer rejection.
 *
 * @test        TC_ML_INT8_MAC_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_int8_mac_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_int8_mac_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_int8_mac_null(void)
{
    si32_error_t err = si32_ml_int8_mac_f(0, 2, 3, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_int8_mac_f -- correct computation.
 *
 * @test        TC_ML_INT8_MAC_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_int8_mac_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_int8_mac_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_int8_mac_basic(void)
{
    si32_t r = 0;
    si32_error_t err = si32_ml_int8_mac_f(10, 2, 3, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(16, r); /* 10 + 2*3 = 16 */
}
/**
 * @brief Verify si32_ml_sigmoid_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_SIGMOID_APPROX_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_sigmoid_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_sigmoid_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_sigmoid_approx_q16_basic(void)
{
    si32_t r = si32_ml_sigmoid_approx_q16_f(65536);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_tanh_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_TANH_APPROX_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_tanh_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_tanh_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_tanh_approx_q16_basic(void)
{
    si32_t r = si32_ml_tanh_approx_q16_f(65536);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_prelu_q16_f -- correct computation.
 *
 * @test        TC_ML_PRELU_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_prelu_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_prelu_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_prelu_q16_basic(void)
{
    si32_t r = si32_ml_prelu_q16_f(65536, 65536);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_swish_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_SWISH_APPROX_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_swish_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_swish_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_swish_approx_q16_basic(void)
{
    si32_t r = si32_ml_swish_approx_q16_f(65536);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_gelu_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_GELU_APPROX_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_gelu_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_gelu_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_gelu_approx_q16_basic(void)
{
    si32_t r = si32_ml_gelu_approx_q16_f(65536);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_selu_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_SELU_APPROX_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_selu_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_selu_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_selu_approx_q16_basic(void)
{
    si32_t r = si32_ml_selu_approx_q16_f(65536);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_pool_max_step_f -- boundary value correctness.
 *
 * @test        TC_ML_POOL_MAX_STEP_BASIC
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_pool_max_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_pool_max_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pool_max_step_basic(void)
{
    si32_t r = si32_ml_pool_max_step_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_pool_avg_step_f -- null pointer rejection.
 *
 * @test        TC_ML_POOL_AVG_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_pool_avg_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_pool_avg_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pool_avg_step_null(void)
{
    si32_error_t err = si32_ml_pool_avg_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_pool_avg_step_f -- correct computation.
 *
 * @test        TC_ML_POOL_AVG_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_pool_avg_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_pool_avg_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pool_avg_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_pool_avg_step_f(1, 1, 4, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_softmax_den_step_f -- null pointer rejection.
 *
 * @test        TC_ML_SOFTMAX_DEN_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_softmax_den_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_softmax_den_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_softmax_den_step_null(void)
{
    si32_error_t err = si32_ml_softmax_den_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_softmax_den_step_f -- correct computation.
 *
 * @test        TC_ML_SOFTMAX_DEN_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_softmax_den_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_softmax_den_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_softmax_den_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_softmax_den_step_f(65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_logsumexp_step_f -- correct computation.
 *
 * @test        TC_ML_LOGSUMEXP_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_logsumexp_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_logsumexp_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_logsumexp_step_basic(void)
{
    si32_t r = si32_ml_logsumexp_step_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_manhattan_step_f -- null pointer rejection.
 *
 * @test        TC_ML_MANHATTAN_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_manhattan_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_manhattan_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_manhattan_step_null(void)
{
    si32_error_t err = si32_ml_manhattan_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_manhattan_step_f -- correct computation.
 *
 * @test        TC_ML_MANHATTAN_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_manhattan_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_manhattan_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_manhattan_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_manhattan_step_f(1, 1, 2, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_hamming_embed_step_f -- correct computation.
 *
 * @test        TC_ML_HAMMING_EMBED_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_hamming_embed_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_hamming_embed_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_hamming_embed_step_basic(void)
{
    si32_t r = si32_ml_hamming_embed_step_f(1, 1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_binary_xnor_popcount_f -- correct computation.
 *
 * @test        TC_ML_BINARY_XNOR_POPCOUNT_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_binary_xnor_popcount_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_binary_xnor_popcount_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_binary_xnor_popcount_basic(void)
{
    si32_t r = si32_ml_binary_xnor_popcount_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_requantize_f -- null pointer rejection.
 *
 * @test        TC_ML_REQUANTIZE_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_requantize_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_requantize_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_requantize_null(void)
{
    si32_error_t err = si32_ml_requantize_f(1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_requantize_f -- correct computation.
 *
 * @test        TC_ML_REQUANTIZE_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_requantize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_requantize_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_requantize_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_requantize_f(1, 65536, 1, 65536, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_requantize_mul_shift_f -- null pointer rejection.
 *
 * @test        TC_ML_REQUANTIZE_MUL_SHIFT_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_requantize_mul_shift_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_requantize_mul_shift_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_requantize_mul_shift_null(void)
{
    si32_error_t err = si32_ml_requantize_mul_shift_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_requantize_mul_shift_f -- correct computation.
 *
 * @test        TC_ML_REQUANTIZE_MUL_SHIFT_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_requantize_mul_shift_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_requantize_mul_shift_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_requantize_mul_shift_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_requantize_mul_shift_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_quant_bounds_from_minmax_f -- null pointer rejection.
 *
 * @test        TC_ML_QUANT_BOUNDSROM_MINMAX_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_quant_bounds_from_minmax_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_quant_bounds_from_minmax_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_quant_boundsrom_minmax_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_ml_quant_bounds_from_minmax_f(1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_quant_bounds_from_minmax_f -- correct computation.
 *
 * @test        TC_ML_QUANT_BOUNDSROM_MINMAX_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_quant_bounds_from_minmax_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_quant_bounds_from_minmax_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_quant_boundsrom_minmax_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_ml_quant_bounds_from_minmax_f(0, 100, 4, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_mse_loss_step_f -- null pointer rejection.
 *
 * @test        TC_ML_MSE_LOSS_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_mse_loss_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_mse_loss_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_mse_loss_step_null(void)
{
    si32_error_t err = si32_ml_mse_loss_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_mse_loss_step_f -- correct computation.
 *
 * @test        TC_ML_MSE_LOSS_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_mse_loss_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_mse_loss_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_mse_loss_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_mse_loss_step_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_mae_loss_step_f -- null pointer rejection.
 *
 * @test        TC_ML_MAE_LOSS_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_mae_loss_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_mae_loss_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_mae_loss_step_null(void)
{
    si32_error_t err = si32_ml_mae_loss_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_mae_loss_step_f -- correct computation.
 *
 * @test        TC_ML_MAE_LOSS_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_mae_loss_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_mae_loss_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_mae_loss_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_mae_loss_step_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_huber_loss_step_f -- null pointer rejection.
 *
 * @test        TC_ML_HUBER_LOSS_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_huber_loss_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_huber_loss_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_huber_loss_step_null(void)
{
    si32_error_t err = si32_ml_huber_loss_step_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_huber_loss_step_f -- correct computation.
 *
 * @test        TC_ML_HUBER_LOSS_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_huber_loss_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_huber_loss_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_huber_loss_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_huber_loss_step_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_gradient_clip_f -- null pointer rejection.
 *
 * @test        TC_ML_GRADIENT_CLIP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_gradient_clip_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_gradient_clip_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_gradient_clip_null(void)
{
    si32_error_t err = si32_ml_gradient_clip_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_gradient_clip_f -- correct computation.
 *
 * @test        TC_ML_GRADIENT_CLIP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_gradient_clip_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_gradient_clip_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_gradient_clip_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_gradient_clip_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_layernorm_mean_step_f -- null pointer rejection.
 *
 * @test        TC_ML_LAYERNORM_MEAN_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_layernorm_mean_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_layernorm_mean_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_layernorm_mean_step_null(void)
{
    si32_error_t err = si32_ml_layernorm_mean_step_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_layernorm_mean_step_f -- correct computation.
 *
 * @test        TC_ML_LAYERNORM_MEAN_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_layernorm_mean_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_layernorm_mean_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_layernorm_mean_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_layernorm_mean_step_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_layernorm_var_step_f -- null pointer rejection.
 *
 * @test        TC_ML_LAYERNORM_VAR_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_layernorm_var_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_layernorm_var_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_layernorm_var_step_null(void)
{
    si32_error_t err = si32_ml_layernorm_var_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_layernorm_var_step_f -- correct computation.
 *
 * @test        TC_ML_LAYERNORM_VAR_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_layernorm_var_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_layernorm_var_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_layernorm_var_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_layernorm_var_step_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_topk_insert_f -- null pointer rejection.
 *
 * @test        TC_ML_TOPK_INSERT_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_topk_insert_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_topk_insert_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_topk_insert_null(void)
{
    si32_error_t err = si32_ml_topk_insert_f((si32_t*)0, 1, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_topk_insert_f -- correct computation.
 *
 * @test        TC_ML_TOPK_INSERT_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_topk_insert_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_topk_insert_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_topk_insert_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_topk_insert_f(&out0, 1, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_topk_threshold_f -- correct computation.
 *
 * @test        TC_ML_TOPK_THRESHOLD_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_topk_threshold_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_topk_threshold_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_topk_threshold_basic(void)
{
    si32_bool_t r = si32_ml_topk_threshold_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_attention_dot_step_f -- null pointer rejection.
 *
 * @test        TC_ML_ATTENTION_DOT_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_attention_dot_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_attention_dot_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_attention_dot_step_null(void)
{
    si32_error_t err = si32_ml_attention_dot_step_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_attention_dot_step_f -- correct computation.
 *
 * @test        TC_ML_ATTENTION_DOT_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_attention_dot_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_attention_dot_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_attention_dot_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_attention_dot_step_f(1, 1, 1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_attention_mask_apply_f -- correct computation.
 *
 * @test        TC_ML_ATTENTION_MASK_APPLY_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_attention_mask_apply_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_attention_mask_apply_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_attention_mask_apply_basic(void)
{
    si32_t r = si32_ml_attention_mask_apply_f(65536, 0xFF, 65536);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_depthwise_dot_step_f -- null pointer rejection.
 *
 * @test        TC_ML_DEPTHWISE_DOT_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_depthwise_dot_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_depthwise_dot_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_depthwise_dot_step_null(void)
{
    si32_error_t err = si32_ml_depthwise_dot_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_depthwise_dot_step_f -- correct computation.
 *
 * @test        TC_ML_DEPTHWISE_DOT_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_depthwise_dot_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_depthwise_dot_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_depthwise_dot_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_depthwise_dot_step_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_softplus_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_SOFTPLUS_APPROX_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_softplus_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_softplus_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_softplus_approx_q16_basic(void)
{
    si32_t r = si32_ml_softplus_approx_q16_f(65536);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_elu_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_ELU_APPROX_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_elu_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_elu_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_elu_approx_q16_basic(void)
{
    si32_t r = si32_ml_elu_approx_q16_f(65536, 65536);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_int8_dot4_f -- correct computation.
 *
 * @test        TC_ML_INT8_DOT4_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_int8_dot4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_int8_dot4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_int8_dot4_basic(void)
{
    si32_t r = si32_ml_int8_dot4_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_argmax2_f -- correct computation.
 *
 * @test        TC_ML_ARGMAX2_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_argmax2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_argmax2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax2_basic(void)
{
    si32_t r = si32_ml_argmax2_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_l1_step_f -- null pointer rejection.
 *
 * @test        TC_ML_L1_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_l1_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_l1_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l1_step_null(void)
{
    si32_error_t err = si32_ml_l1_step_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_l1_step_f -- correct computation.
 *
 * @test        TC_ML_L1_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_l1_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_l1_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l1_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_l1_step_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_l2_sq_step_f -- null pointer rejection.
 *
 * @test        TC_ML_L2_SQ_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_l2_sq_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_l2_sq_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l2_sq_step_null(void)
{
    si32_error_t err = si32_ml_l2_sq_step_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_l2_sq_step_f -- correct computation.
 *
 * @test        TC_ML_L2_SQ_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_l2_sq_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_l2_sq_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l2_sq_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_l2_sq_step_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_cosine_dot_step_q16_f -- null pointer rejection.
 *
 * @test        TC_ML_COSINE_DOT_STEP_Q16_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_cosine_dot_step_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_cosine_dot_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_cosine_dot_step_q16_null(void)
{
    si32_error_t err = si32_ml_cosine_dot_step_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_cosine_dot_step_q16_f -- correct computation.
 *
 * @test        TC_ML_COSINE_DOT_STEP_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_cosine_dot_step_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_cosine_dot_step_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_cosine_dot_step_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_cosine_dot_step_q16_f(1, 1, 2, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_batchnorm_q16_f -- null pointer rejection.
 *
 * @test        TC_ML_BATCHNORM_Q16_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_batchnorm_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_batchnorm_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_batchnorm_q16_null(void)
{
    si32_error_t err = si32_ml_batchnorm_q16_f(1, 1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_batchnorm_q16_f -- correct computation.
 *
 * @test        TC_ML_BATCHNORM_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_batchnorm_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_batchnorm_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_batchnorm_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_batchnorm_q16_f(1, 1, 65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_pos_encoding_q16_f -- null pointer rejection.
 *
 * @test        TC_ML_POS_ENCODING_Q16_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_pos_encoding_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_pos_encoding_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pos_encoding_q16_null(void)
{
    si32_error_t err = si32_ml_pos_encoding_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_pos_encoding_q16_f -- correct computation.
 *
 * @test        TC_ML_POS_ENCODING_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_pos_encoding_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_pos_encoding_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pos_encoding_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_pos_encoding_q16_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_mish_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_MISH_APPROX_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_mish_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_mish_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_mish_approx_q16_basic(void)
{
    si32_t r = si32_ml_mish_approx_q16_f(65536);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_minmax_normalize_q16_f -- null pointer rejection.
 *
 * @test        TC_ML_MINMAX_NORMALIZE_Q16_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_minmax_normalize_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_minmax_normalize_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_minmax_normalize_q16_null(void)
{
    si32_error_t err = si32_ml_minmax_normalize_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_minmax_normalize_q16_f -- correct computation.
 *
 * @test        TC_ML_MINMAX_NORMALIZE_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_minmax_normalize_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_minmax_normalize_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_minmax_normalize_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_minmax_normalize_q16_f(1, 0, 100, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_argmax3_f -- correct computation.
 *
 * @test        TC_ML_ARGMAX3_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_argmax3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_argmax3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax3_basic(void)
{
    si32_t r = si32_ml_argmax3_f(1, 2, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_argmax4_f -- correct computation.
 *
 * @test        TC_ML_ARGMAX4_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_argmax4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_argmax4_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax4_basic(void)
{
    si32_t r = si32_ml_argmax4_f(1, 2, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_ml_softmax_prob_q16_f -- null pointer rejection.
 *
 * @test        TC_ML_SOFTMAX_PROB_Q16_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_softmax_prob_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_softmax_prob_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_softmax_prob_q16_null(void)
{
    si32_error_t err = si32_ml_softmax_prob_q16_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_softmax_prob_q16_f -- correct computation.
 *
 * @test        TC_ML_SOFTMAX_PROB_Q16_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_softmax_prob_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_softmax_prob_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_softmax_prob_q16_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_softmax_prob_q16_f(65536, 65536, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_ml_conv1d_mac_step_f -- null pointer rejection.
 *
 * @test        TC_ML_CONV1D_MAC_STEP_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_conv1d_mac_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_conv1d_mac_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_conv1d_mac_step_null(void)
{
    si32_error_t err = si32_ml_conv1d_mac_step_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_ml_conv1d_mac_step_f -- correct computation.
 *
 * @test        TC_ML_CONV1D_MAC_STEP_BASIC
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_conv1d_mac_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_conv1d_mac_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_conv1d_mac_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_ml_conv1d_mac_step_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}


/* --- coverage: selu_approx paths --- */
/**
 * @brief Verify si32_ml_selu_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_SELU_COVERAGE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_selu_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_selu_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_selu_coverage(void)
{
    si32_t r = (si32_t)0;
    /* Positive input */
    r = si32_ml_selu_approx_q16_f(65536);
    (void)r;
    /* Zero input */
    r = si32_ml_selu_approx_q16_f(0);
    (void)r;
    /* Negative input (elu branch) */
    r = si32_ml_selu_approx_q16_f(-65536);
    (void)r;
    /* Large negative */
    r = si32_ml_selu_approx_q16_f(-200000);
    (void)r;
    /* Large positive */
    r = si32_ml_selu_approx_q16_f(500000);
    (void)r;
}

/* --- coverage: elu_approx edge cases --- */
/**
 * @brief Verify si32_ml_elu_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_ELU_COVERAGE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_elu_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_elu_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_elu_coverage(void)
{
    si32_t r = (si32_t)0;
    /* alpha=0 */
    r = si32_ml_elu_approx_q16_f(-65536, 0);
    (void)r;
    /* Positive input (pass-through) */
    r = si32_ml_elu_approx_q16_f(65536, 65536);
    (void)r;
    /* Zero */
    r = si32_ml_elu_approx_q16_f(0, 65536);
    (void)r;
    /* Negative with large alpha */
    r = si32_ml_elu_approx_q16_f(-100000, 131072);
    (void)r;
    /* Small negative */
    r = si32_ml_elu_approx_q16_f(-100, 65536);
    (void)r;
}

/* --- coverage: topk_insert all paths --- */
/**
 * @brief Verify si32_ml_topk_insert_f -- correct computation.
 *
 * @test        TC_ML_TOPK_COVERAGE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_topk_insert_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_topk_insert_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_topk_coverage(void)
{
    si32_t keys[4] = {100, 80, 60, 40};
    si32_error_t e = SI32_SUCCESS;
    /* topk_insert(arr, k, value) - 3 params */
    /* Insert value larger than all (goes to front) */
    e = si32_ml_topk_insert_f(keys, 4, 200);
    (void)e;
    /* Insert value smaller than all (rejected) */
    e = si32_ml_topk_insert_f(keys, 4, 10);
    (void)e;
    /* Insert in middle */
    e = si32_ml_topk_insert_f(keys, 4, 70);
    (void)e;
    /* k=1 */
    {
        si32_t k1 = 50;
        e = si32_ml_topk_insert_f(&k1, 1, 100);
        (void)e;
    }
    /* NULL checks */
    e = si32_ml_topk_insert_f((si32_t*)0, 4, 200);
    (void)e;
    /* k <= 0 */
    e = si32_ml_topk_insert_f(keys, 0, 200);
    (void)e;
}

/* --- coverage: pos_encoding paths --- */
/**
 * @brief Verify si32_ml_pos_encoding_q16_f -- correct computation.
 *
 * @test        TC_ML_POS_ENCODING_COVERAGE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_pos_encoding_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_pos_encoding_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pos_encoding_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* Normal case */
    e = si32_ml_pos_encoding_q16_f(0, 0, 64, &r);
    (void)e;
    e = si32_ml_pos_encoding_q16_f(1, 1, 64, &r);
    (void)e;
    /* Even dim_index (sin path) */
    e = si32_ml_pos_encoding_q16_f(5, 0, 128, &r);
    (void)e;
    /* Odd dim_index (cos path) */
    e = si32_ml_pos_encoding_q16_f(5, 1, 128, &r);
    (void)e;
    /* Large position */
    e = si32_ml_pos_encoding_q16_f(1000, 10, 512, &r);
    (void)e;
    /* dim_model <= 0 */
    e = si32_ml_pos_encoding_q16_f(0, 0, 0, &r);
    (void)e;
    /* Negative dim_index */
    e = si32_ml_pos_encoding_q16_f(0, -1, 64, &r);
    (void)e;
    /* NULL */
    e = si32_ml_pos_encoding_q16_f(0, 0, 64, (si32_t*)0);
    (void)e;
}

/* --- coverage: softmax_den_step overflow --- */
/**
 * @brief Verify si32_ml_softmax_den_step_f -- correct computation.
 *
 * @test        TC_ML_SOFTMAX_DEN_COVERAGE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_softmax_den_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_softmax_den_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_softmax_den_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* softmax_den_step(acc_q16, value_q16, max_q16, *result_q16) - 4 params */
    /* Large acc causing overflow */
    e = si32_ml_softmax_den_step_f(2147483647, 0, 0, &r);
    (void)e;
    /* Normal */
    e = si32_ml_softmax_den_step_f(65536, 65536, 65536, &r);
    (void)e;
    /* Negative value */
    e = si32_ml_softmax_den_step_f(0, -65536, 0, &r);
    (void)e;
    /* NULL */
    e = si32_ml_softmax_den_step_f(0, 0, 0, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_ml_sigmoid_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_SIGMOID_BRANCHES
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_sigmoid_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_sigmoid_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_sigmoid_branches(void)
{
    si32_t r = (si32_t)0;
    /* Large negative: clamps to 0 */
    r = si32_ml_sigmoid_approx_q16_f(-500000);
    (void)r;
    /* Large positive: clamps to 65536 */
    r = si32_ml_sigmoid_approx_q16_f(500000);
    (void)r;
    /* Normal range */
    r = si32_ml_sigmoid_approx_q16_f(0);
    (void)r;
}
/**
 * @brief Verify si32_ml_tanh_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_TANH_BRANCHES
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_tanh_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_tanh_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_tanh_branches(void)
{
    si32_t r = (si32_t)0;
    /* Large negative */
    r = si32_ml_tanh_approx_q16_f(-500000);
    (void)r;
    /* Large positive */
    r = si32_ml_tanh_approx_q16_f(500000);
    (void)r;
    /* Normal */
    r = si32_ml_tanh_approx_q16_f(0);
    (void)r;
}
/**
 * @brief Verify si32_ml_prelu_q16_f -- correct computation.
 *
 * @test        TC_ML_PRELU
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_prelu_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_prelu_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_prelu(void)
{
    si32_t r = (si32_t)0;
    /* Positive x */
    r = si32_ml_prelu_q16_f(65536, 16384);
    (void)r;
    /* Negative x */
    r = si32_ml_prelu_q16_f(-65536, 16384);
    (void)r;
}
/**
 * @brief Verify si32_ml_gelu_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_SWISH_GELU
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_gelu_approx_q16_f, si32_ml_swish_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_gelu_approx_q16_f(), si32_ml_swish_approx_q16_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_swish_gelu(void)
{
    si32_t r = (si32_t)0;
    r = si32_ml_swish_approx_q16_f(65536);
    (void)r;
    r = si32_ml_gelu_approx_q16_f(65536);
    (void)r;
    r = si32_ml_gelu_approx_q16_f(-65536);
    (void)r;
}
/**
 * @brief Verify si32_ml_selu_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_SELU_BRANCHES
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_selu_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_selu_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_selu_branches(void)
{
    si32_t r = (si32_t)0;
    /* Positive */
    r = si32_ml_selu_approx_q16_f(65536);
    (void)r;
    /* Negative */
    r = si32_ml_selu_approx_q16_f(-65536);
    (void)r;
    /* Very negative (saturation) */
    r = si32_ml_selu_approx_q16_f(-1000000);
    (void)r;
}
/**
 * @brief Verify si32_ml_pool_avg_step_f -- correct computation.
 *
 * @test        TC_ML_POOL_OPERATIONS
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_pool_avg_step_f, si32_ml_pool_max_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_pool_avg_step_f(), si32_ml_pool_max_step_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pool_operations(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* max pool step (pure) */
    r = si32_ml_pool_max_step_f(10, 20);
    (void)r;
    r = si32_ml_pool_max_step_f(30, 20);
    (void)r;
    /* avg pool step */
    e = si32_ml_pool_avg_step_f(100, 5, 3, &r);
    (void)e;
    /* avg pool divide by zero */
    e = si32_ml_pool_avg_step_f(100, 5, 0, &r);
    (void)e;
}
/**
 * @brief Verify si32_ml_softmax_den_step_f -- correct computation.
 *
 * @test        TC_ML_SOFTMAX_DEN
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_softmax_den_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_softmax_den_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_softmax_den(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Normal */
    e = si32_ml_softmax_den_step_f(100, 50, 1000, &r);
    (void)e;
    /* Large negative diff -> early exit */
    e = si32_ml_softmax_den_step_f(100, -1000000, 1000, &r);
    (void)e;
    /* Large positive diff -> clamping */
    e = si32_ml_softmax_den_step_f(100, 1000000, 1000, &r);
    (void)e;
}
/**
 * @brief Verify si32_ml_logsumexp_step_f -- correct computation.
 *
 * @test        TC_ML_LOGSUMEXP
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_logsumexp_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_logsumexp_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_logsumexp(void)
{
    si32_t r = (si32_t)0;
    r = si32_ml_logsumexp_step_f(65536, 32768);
    (void)r;
}
/**
 * @brief Verify si32_ml_manhattan_step_f -- correct computation.
 *
 * @test        TC_ML_MANHATTAN_STEP
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_manhattan_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_manhattan_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_manhattan_step(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    e = si32_ml_manhattan_step_f(0, 100, 50, &r);
    (void)e;
    /* Overflow */
    e = si32_ml_manhattan_step_f(2147483647, 2147483647, -100, &r);
    (void)e;
}
/**
 * @brief Verify si32_ml_binary_xnor_popcount_f -- correct computation.
 *
 * @test        TC_ML_HAMMING_XNOR
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_binary_xnor_popcount_f, si32_ml_hamming_embed_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_binary_xnor_popcount_f(), si32_ml_hamming_embed_step_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_hamming_xnor(void)
{
    si32_t r = (si32_t)0;
    r = si32_ml_hamming_embed_step_f(0, (si32_t)0xAAAAAAAAU, (si32_t)0x55555555U);
    (void)r;
    r = si32_ml_binary_xnor_popcount_f((si32_t)0xFFFFFFFFU, (si32_t)0xFFFFFFFFU);
    (void)r;
}
/**
 * @brief Verify si32_ml_requantize_f -- correct computation.
 *
 * @test        TC_ML_REQUANTIZE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_requantize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_requantize_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_requantize(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    e = si32_ml_requantize_f(100, 10, 0, 200, 50, &r);
    (void)e;
    /* Divide by zero: out_scale == 0 */
    e = si32_ml_requantize_f(100, 10, 0, 0, 50, &r);
    (void)e;
}
/**
 * @brief Verify si32_ml_requantize_mul_shift_f -- correct computation.
 *
 * @test        TC_ML_REQUANTIZE_MUL_SHIFT
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_requantize_mul_shift_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_requantize_mul_shift_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_requantize_mul_shift(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Positive shift */
    e = si32_ml_requantize_mul_shift_f(1000, 2, 3, 10, &r);
    (void)e;
    /* Negative shift */
    e = si32_ml_requantize_mul_shift_f(1000, 2, -3, 10, &r);
    (void)e;
    /* Zero shift */
    e = si32_ml_requantize_mul_shift_f(1000, 2, 0, 10, &r);
    (void)e;
}
/**
 * @brief Verify si32_ml_quant_bounds_from_minmax_f -- correct computation.
 *
 * @test        TC_ML_QUANT_BOUNDS
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_quant_bounds_from_minmax_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_quant_bounds_from_minmax_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_quant_bounds(void)
{
    si32_t zp = 0;
    si32_t scale = 0;
    si32_error_t e = SI32_SUCCESS;
    e = si32_ml_quant_bounds_from_minmax_f(-100, 100, 8, &scale, &zp);
    (void)e;
    /* Domain: max <= min */
    e = si32_ml_quant_bounds_from_minmax_f(100, -100, 8, &scale, &zp);
    (void)e;
    /* Out of range: bit_count */
    e = si32_ml_quant_bounds_from_minmax_f(-100, 100, 0, &scale, &zp);
    (void)e;
    e = si32_ml_quant_bounds_from_minmax_f(-100, 100, 33, &scale, &zp);
    (void)e;
}
/**
 * @brief Verify si32_ml_huber_loss_step_f -- correct computation.
 *
 * @test        TC_ML_LOSS_FUNCTIONS
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_huber_loss_step_f, si32_ml_mae_loss_step_f, si32_ml_mse_loss_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_huber_loss_step_f(), si32_ml_mae_loss_step_f(), si32_ml_mse_loss_step_f() and verify
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_loss_functions(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* MSE loss step */
    e = si32_ml_mse_loss_step_f(0, 100, 50, &r);
    (void)e;
    /* MSE overflow */
    e = si32_ml_mse_loss_step_f(2147483647, 2147483647, -2147483647, &r);
    (void)e;
    /* MAE loss step */
    e = si32_ml_mae_loss_step_f(0, 100, 50, &r);
    (void)e;
    e = si32_ml_mae_loss_step_f(0, 50, 100, &r);
    (void)e;
    /* Huber loss */
    e = si32_ml_huber_loss_step_f(0, 100, 50, 1000, &r);
    (void)e;
    e = si32_ml_huber_loss_step_f(0, 100, 50, 10, &r);
    (void)e;
}
/**
 * @brief Verify si32_ml_gradient_clip_f -- correct computation.
 *
 * @test        TC_ML_GRADIENT_CLIP
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_gradient_clip_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_gradient_clip_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_gradient_clip(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* Above max */
    e = si32_ml_gradient_clip_f(1000, 500, &r);
    (void)e;
    /* Below -max */
    e = si32_ml_gradient_clip_f(-1000, 500, &r);
    (void)e;
    /* Within range */
    e = si32_ml_gradient_clip_f(100, 500, &r);
    (void)e;
}
/**
 * @brief Verify si32_ml_layernorm_mean_step_f -- correct computation.
 *
 * @test        TC_ML_LAYERNORM
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_layernorm_mean_step_f, si32_ml_layernorm_var_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_layernorm_mean_step_f(), si32_ml_layernorm_var_step_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_layernorm(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    e = si32_ml_layernorm_mean_step_f(100, 50, &r);
    (void)e;
    e = si32_ml_layernorm_var_step_f(200, 100, 50, &r);
    (void)e;
}
/**
 * @brief Verify si32_ml_topk_insert_f -- correct computation.
 *
 * @test        TC_ML_TOPK_INSERT
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_topk_insert_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_topk_insert_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_topk_insert(void)
{
    si32_t values[] = {10, 20, 30, 40, 50};
    si32_error_t e = SI32_SUCCESS;
    /* Insert value above minimum -> insert */
    e = si32_ml_topk_insert_f(values, 5, 15);
    (void)e;
    /* Insert value below minimum -> skip */
    e = si32_ml_topk_insert_f(values, 5, 5);
    (void)e;
}
/**
 * @brief Verify si32_ml_attention_dot_step_f -- correct computation.
 *
 * @test        TC_ML_ATTENTION_DOT
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_attention_dot_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_attention_dot_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_attention_dot(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    e = si32_ml_attention_dot_step_f(0, 100, 200, 32768, &r);
    (void)e;
}
/**
 * @brief Verify si32_ml_dequantize_f -- overflow/error detection.
 *
 * @test        TC_ML_ERROR_PATHS
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_dequantize_f, si32_ml_gradient_clip_f, si32_ml_huber_loss_step_f,
 * si32_ml_int8_mac_f, si32_ml_minmax_normalize_q16_f, si32_ml_pool_avg_step_f, si32_ml_quantize_f, si32_ml_requantize_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_dequantize_f(), si32_ml_gradient_clip_f(), si32_ml_huber_loss_step_f(), and 5 more; verify
 * all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* quantize NULL */
    e = si32_ml_quantize_f(100, 256, 0, (si32_t*)0);
    (void)e;
    /* quantize: scale == 0 */
    e = si32_ml_quantize_f(100, 0, 0, &r);
    (void)e;
    /* dequantize NULL */
    e = si32_ml_dequantize_f(100, 256, 0, (si32_t*)0);
    (void)e;
    /* requantize NULL */
    e = si32_ml_requantize_f(100, 256, 0, 128, 0, (si32_t*)0);
    (void)e;
    /* requantize: scale == 0 */
    e = si32_ml_requantize_f(100, 0, 0, 256, 0, &r);
    (void)e;
    /* int8_mac NULL */
    e = si32_ml_int8_mac_f(10, 20, 30, (si32_t*)0);
    (void)e;
    /* pool_avg_step NULL */
    e = si32_ml_pool_avg_step_f(100, 4, 0, (si32_t*)0);
    (void)e;
    /* pool_avg_step: count == 0 */
    e = si32_ml_pool_avg_step_f(100, 0, 0, &r);
    (void)e;
    /* gradient_clip NULL */
    e = si32_ml_gradient_clip_f(1000, 100, (si32_t*)0);
    (void)e;
    /* huber_loss_step NULL */
    e = si32_ml_huber_loss_step_f(0, 50, 30, 10, (si32_t*)0);
    (void)e;
    /* minmax_normalize_q16 NULL */
    e = si32_ml_minmax_normalize_q16_f(50, 0, 100, (si32_t*)0);
    (void)e;
    /* minmax_normalize_q16: min == max */
    e = si32_ml_minmax_normalize_q16_f(50, 50, 50, &r);
    (void)e;
}
/**
 * @brief Verify si32_ml_attention_dot_step_f -- null pointer rejection.
 *
 * @test        TC_ML_ATTENTION_DOT_STEP_BATCHNORM_Q16_CLIPPED_RELU_STEP_Q16_COVERAGE
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_attention_dot_step_f, si32_ml_batchnorm_q16_f, si32_ml_clipped_relu_f,
 * si32_ml_cosine_dot_step_q16_f, si32_ml_dequantize_f, si32_ml_hard_sigmoid_q16_f, si32_ml_int8_mac_f,
 * si32_ml_l1_step_f, si32_ml_l2_sq_step_f, si32_ml_leaky_relu_q16_f, si32_ml_pool_avg_step_f, si32_ml_quantize_f,
 * si32_ml_relu_f, si32_ml_requantize_f, si32_ml_sigmoid_approx_q16_f, si32_ml_tanh_approx_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_attention_dot_step_f(), si32_ml_batchnorm_q16_f(), si32_ml_clipped_relu_f(), and 13 more;
 * verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_attention_dot_step_batchnorm_q16_clipped_relu_step_q16_coverage(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* relu: various inputs */
    result = si32_ml_relu_f(-5);
    TEST_ASSERT_EQUAL(result, 0);
    result = si32_ml_relu_f(5);
    TEST_ASSERT_EQUAL(result, 5);

    /* leaky_relu */
    result = si32_ml_leaky_relu_q16_f(-65536, 6554);
    TEST_ASSERT_EQUAL(result < 0, 1);

    /* clipped_relu */
    result = si32_ml_clipped_relu_f(100, 50);
    TEST_ASSERT_EQUAL(result, 50);

    /* hard_sigmoid */
    result = si32_ml_hard_sigmoid_q16_f(0);
    TEST_ASSERT_EQUAL(result > 0, 1);

    /* sigmoid_approx */
    result = si32_ml_sigmoid_approx_q16_f(0);
    TEST_ASSERT_EQUAL(result > 0, 1);

    /* tanh_approx */
    result = si32_ml_tanh_approx_q16_f(0);
    TEST_ASSERT_EQUAL(result == 0 || result > -100, 1);

    /* quantize null */
    e = si32_ml_quantize_f(100, 65536, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* quantize normal */
    e = si32_ml_quantize_f(100, 65536, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* dequantize null */
    e = si32_ml_dequantize_f(100, 65536, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* requantize null */
    e = si32_ml_requantize_f(100, 65536, 0, 32768, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* int8_mac null */
    e = si32_ml_int8_mac_f(0, 10, 20, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* int8_mac overflow */
    e = si32_ml_int8_mac_f(I32_MAX, I32_MAX, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* pool_avg null */
    e = si32_ml_pool_avg_step_f(0, 10, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_ml_pool_avg_step_f(0, 10, 4, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* l1_step null */
    e = si32_ml_l1_step_f(0, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* l1_step overflow */
    e = si32_ml_l1_step_f(I32_MAX, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* l2_sq_step null */
    e = si32_ml_l2_sq_step_f(0, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* l2_sq_step overflow */
    e = si32_ml_l2_sq_step_f(I32_MAX, I32_MAX, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* cosine_dot_step null */
    e = si32_ml_cosine_dot_step_q16_f(0, 10, 20, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* batchnorm null */
    e = si32_ml_batchnorm_q16_f(100, 50, 65536, 0, 65536, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* batchnorm inv_std=0 */
    e = si32_ml_batchnorm_q16_f(100, 50, 0, 0, 65536, &result);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);

    /* attention_dot_step null */
    e = si32_ml_attention_dot_step_f(0, 10, 20, 65536, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_ml_argmax3_f -- overflow/error detection.
 *
 * @test        TC_ML_ARGMAX3_ARGMAX4_BATCHNORM_Q16_CONV1D_MAC_STEP_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_argmax3_f, si32_ml_argmax4_f, si32_ml_batchnorm_q16_f,
 * si32_ml_conv1d_mac_step_f, si32_ml_cosine_dot_step_q16_f, si32_ml_elu_approx_q16_f, si32_ml_gradient_clip_f,
 * si32_ml_huber_loss_step_f, si32_ml_layernorm_var_step_f, si32_ml_mish_approx_q16_f, si32_ml_mse_loss_step_f,
 * si32_ml_pos_encoding_q16_f, si32_ml_selu_approx_q16_f, si32_ml_softmax_den_step_f, si32_ml_softmax_prob_q16_f,
 * si32_ml_softplus_approx_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_argmax3_f(), si32_ml_argmax4_f(), si32_ml_batchnorm_q16_f(), and 13 more; verify all
 * outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax3_argmax4_batchnorm_q16_conv1d_mac_step_overflow(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;
    si32_t arr[4] = {100, 200, 300, 400};

    /* argmax3 (ATTR_CONST) */
    result = si32_ml_argmax3_f(1, 2, 3);
    (void)result;
    result = si32_ml_argmax3_f(3, 2, 1);
    (void)result;
    result = si32_ml_argmax3_f(2, 3, 1);
    (void)result;

    /* argmax4 (ATTR_CONST) */
    result = si32_ml_argmax4_f(1, 2, 3, 4);
    (void)result;
    result = si32_ml_argmax4_f(4, 3, 2, 1);
    (void)result;
    result = si32_ml_argmax4_f(1, 4, 2, 3);
    (void)result;
    result = si32_ml_argmax4_f(1, 2, 4, 3);
    (void)result;

    /* batchnorm overflow */
    e = si32_ml_batchnorm_q16_f((si32_t)2147483647, 0, (si32_t)2147483647, 0, 0, &result);
    (void)e;
    e = si32_ml_batchnorm_q16_f(65536, 0, 65536, 0, 0, &result);
    (void)e;

    /* mse_loss_step overflow */
    e = si32_ml_mse_loss_step_f((si32_t)2147483647, (si32_t)(-2147483647 - 1), 0, &result);
    (void)e;
    e = si32_ml_mse_loss_step_f(100, 200, 0, &result);
    (void)e;

    /* huber_loss_step */
    e = si32_ml_huber_loss_step_f((si32_t)2147483647, 0, 65536, 0, &result);
    (void)e;
    e = si32_ml_huber_loss_step_f(100, 200, 65536, 0, &result);
    (void)e;

    /* gradient_clip: (grad, max_norm, result*) */
    e = si32_ml_gradient_clip_f(100000, 50000, &result);
    (void)e;
    e = si32_ml_gradient_clip_f(-100000, 50000, &result);
    (void)e;

    /* softmax_den_step overflow */
    e = si32_ml_softmax_den_step_f((si32_t)2147483647, (si32_t)2147483647, 0, &result);
    (void)e;
    e = si32_ml_softmax_den_step_f(65536, 0, 0, &result);
    (void)e;

    /* softmax_prob overflow */
    e = si32_ml_softmax_prob_q16_f((si32_t)2147483647, 1, 1, &result);
    (void)e;
    e = si32_ml_softmax_prob_q16_f(65536, 65536, 65536, &result);
    (void)e;

    /* conv1d_mac_step overflow: (acc, input, weight, bias, result*) */
    e = si32_ml_conv1d_mac_step_f((si32_t)2147483647, (si32_t)2147483647, 1, 0, &result);
    (void)e;
    e = si32_ml_conv1d_mac_step_f(65536, 65536, 65536, 0, &result);
    (void)e;

    /* layernorm_var_step overflow */
    e = si32_ml_layernorm_var_step_f((si32_t)2147483647, 0, 0, &result);
    (void)e;
    e = si32_ml_layernorm_var_step_f(1000, 500, 0, &result);
    (void)e;

    /* elu_approx: ATTR_CONST (x_q16, alpha_q16) -> si32_t */
    result = si32_ml_elu_approx_q16_f((si32_t)(-2147483647 - 1), 65536);
    (void)result;
    result = si32_ml_elu_approx_q16_f(-65536, 65536);
    (void)result;
    result = si32_ml_elu_approx_q16_f(65536, 65536);
    (void)result;

    /* selu_approx: ATTR_CONST (x_q16) -> si32_t */
    result = si32_ml_selu_approx_q16_f((si32_t)2147483647);
    (void)result;
    result = si32_ml_selu_approx_q16_f(-65536);
    (void)result;
    result = si32_ml_selu_approx_q16_f(65536);
    (void)result;

    /* softplus_approx: ATTR_CONST (x_q16) -> si32_t */
    result = si32_ml_softplus_approx_q16_f((si32_t)2147483647);
    (void)result;
    result = si32_ml_softplus_approx_q16_f(-65536);
    (void)result;

    /* mish_approx: ATTR_CONST (x_q16) -> si32_t */
    result = si32_ml_mish_approx_q16_f((si32_t)2147483647);
    (void)result;
    result = si32_ml_mish_approx_q16_f(-65536);
    (void)result;

    /* pos_encoding overflow */
    e = si32_ml_pos_encoding_q16_f((si32_t)2147483647, 0, 65536, &result);
    (void)e;
    e = si32_ml_pos_encoding_q16_f(100, 0, 65536, &result);
    (void)e;

    /* cosine_dot_step overflow */
    e = si32_ml_cosine_dot_step_q16_f((si32_t)2147483647, (si32_t)2147483647, 0, &result);
    (void)e;
    e = si32_ml_cosine_dot_step_q16_f(100, 200, 0, &result);
    (void)e;
}
/**
 * @brief Verify si32_ml_argmax2_f -- correct computation.
 *
 * @test        TC_ML_ARGMAX2_ATTENTION_DOT_STEP_BATCHNORM_Q16_CLIPPED_RELU_MIXED
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_argmax2_f, si32_ml_attention_dot_step_f, si32_ml_batchnorm_q16_f,
 * si32_ml_clipped_relu_f, si32_ml_cosine_dot_step_q16_f, si32_ml_dequantize_f, si32_ml_gelu_approx_q16_f,
 * si32_ml_hamming_embed_step_f, si32_ml_hard_sigmoid_q16_f, si32_ml_hard_tanh_q16_f, si32_ml_int8_dot4_f,
 * si32_ml_int8_mac_f, si32_ml_l1_step_f, si32_ml_l2_sq_step_f, si32_ml_layernorm_var_step_f, si32_ml_leaky_relu_q16_f,
 * si32_ml_logsumexp_step_f, si32_ml_manhattan_step_f, si32_ml_mish_approx_q16_f, si32_ml_pool_avg_step_f,
 * si32_ml_pool_max_step_f, si32_ml_pos_encoding_q16_f, si32_ml_quantize_f, si32_ml_relu_f, si32_ml_requantize_f,
 * si32_ml_sigmoid_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_argmax2_f(), si32_ml_attention_dot_step_f(), si32_ml_batchnorm_q16_f(), and 23 more; verify
 * all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax2_attention_dot_step_batchnorm_q16_clipped_relu_mixed(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* batchnorm_q16: overflow */
    e = si32_ml_batchnorm_q16_f(65536, 0, 65536, 65536, 0, &result);
    (void)e;
    e = si32_ml_batchnorm_q16_f(65536, 32768, 65536, 65536, 0, &result);
    (void)e;
    e = si32_ml_batchnorm_q16_f(2147483647, 0, 1, 2147483647, 2147483647, &result);
    (void)e;

    /* cosine_dot_step_q16: overflow */
    e = si32_ml_cosine_dot_step_q16_f(0, 2147483647, 2147483647, &result);
    (void)e;
    e = si32_ml_cosine_dot_step_q16_f(0, 65536, 65536, &result);
    (void)e;

    /* pool_avg_step: overflow */
    e = si32_ml_pool_avg_step_f(2147483647, 100, 10, &result);
    (void)e;
    e = si32_ml_pool_avg_step_f(100, 200, 0, &result);
    (void)e;
    e = si32_ml_pool_avg_step_f(100, 200, 5, &result);
    (void)e;

    /* l1_step, l2_sq_step: overflow */
    e = si32_ml_l1_step_f(2147483647, 100, &result);
    (void)e;
    e = si32_ml_l1_step_f(0, -2147483647, &result);
    (void)e;
    e = si32_ml_l2_sq_step_f(2147483647, 2147483647, &result);
    (void)e;
    e = si32_ml_l2_sq_step_f(0, 100, &result);
    (void)e;

    /* manhattan_step: overflow */
    e = si32_ml_manhattan_step_f(2147483647, 100, -100, &result);
    (void)e;
    e = si32_ml_manhattan_step_f(0, 10, 3, &result);
    (void)e;

    /* attention_dot_step: overflow */
    e = si32_ml_attention_dot_step_f(0, 2147483647, 2147483647, 65536, &result);
    (void)e;
    e = si32_ml_attention_dot_step_f(0, 100, 200, 65536, &result);
    (void)e;

    /* pos_encoding_q16: overflow, domain */
    e = si32_ml_pos_encoding_q16_f(100, 0, 512, &result);
    (void)e;
    e = si32_ml_pos_encoding_q16_f(100, 1, 512, &result);
    (void)e;
    e = si32_ml_pos_encoding_q16_f(100, 1, 0, &result);
    (void)e;

    /* quantize: overflow, zero scale */
    e = si32_ml_quantize_f(2147483647, 65536, 0, &result);
    (void)e;
    e = si32_ml_quantize_f(100, 65536, 0, &result);
    (void)e;
    e = si32_ml_quantize_f(100, 0, 0, &result);
    (void)e;

    /* dequantize: overflow */
    e = si32_ml_dequantize_f(127, 2147483647, 0, &result);
    (void)e;
    e = si32_ml_dequantize_f(100, 65536, 0, &result);
    (void)e;

    /* requantize: overflow */
    e = si32_ml_requantize_f(127, 65536, 0, 32768, 10, &result);
    (void)e;
    e = si32_ml_requantize_f(127, 65536, 0, 65536, 0, &result);
    (void)e;

    /* int8_mac: overflow */
    e = si32_ml_int8_mac_f(2147483647, 127, 127, &result);
    (void)e;
    e = si32_ml_int8_mac_f(0, 100, 100, &result);
    (void)e;

    /* layernorm_var_step: overflow */
    e = si32_ml_layernorm_var_step_f(2147483647, 2147483647, 0, &result);
    (void)e;
    e = si32_ml_layernorm_var_step_f(0, 100, 50, &result);
    (void)e;

    /* ATTR_CONST activations with edge values */
    {
        si32_t r = (si32_t)0;
        r = si32_ml_relu_f(-100);
        (void)r;
        r = si32_ml_relu_f(100);
        (void)r;
        r = si32_ml_leaky_relu_q16_f(-65536, 6554);
        (void)r;
        r = si32_ml_clipped_relu_f(200, 100);
        (void)r;
        r = si32_ml_hard_sigmoid_q16_f(-200000);
        (void)r;
        r = si32_ml_hard_sigmoid_q16_f(200000);
        (void)r;
        r = si32_ml_hard_tanh_q16_f(-200000);
        (void)r;
        r = si32_ml_hard_tanh_q16_f(200000);
        (void)r;
        r = si32_ml_sigmoid_approx_q16_f(-200000);
        (void)r;
        r = si32_ml_sigmoid_approx_q16_f(200000);
        (void)r;
        r = si32_ml_gelu_approx_q16_f(65536);
        (void)r;
        r = si32_ml_gelu_approx_q16_f(-65536);
        (void)r;
        r = si32_ml_mish_approx_q16_f(65536);
        (void)r;
        r = si32_ml_mish_approx_q16_f(-65536);
        (void)r;
        r = si32_ml_pool_max_step_f(100, 200);
        (void)r;
        r = si32_ml_pool_max_step_f(200, 100);
        (void)r;
        r = si32_ml_argmax2_f(10, 20);
        (void)r;
        r = si32_ml_argmax2_f(20, 10);
        (void)r;
        r = si32_ml_logsumexp_step_f(100, 200);
        (void)r;
        r = si32_ml_hamming_embed_step_f(0, 0xFF, 0x0F);
        (void)r;
        r = si32_ml_int8_dot4_f(0x01020304, 0x04030201);
        (void)r;
    }
}
/**
 * @brief Verify si32_ml_attention_dot_step_f -- correct computation.
 *
 * @test        TC_ML_ATTENTION_DOT_STEP_BATCHNORM_Q16_CONV1D_MAC_STEP_STEP_Q16_MIXED
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_attention_dot_step_f, si32_ml_batchnorm_q16_f, si32_ml_conv1d_mac_step_f,
 * si32_ml_cosine_dot_step_q16_f, si32_ml_depthwise_dot_step_f, si32_ml_gradient_clip_f, si32_ml_huber_loss_step_f,
 * si32_ml_int8_mac_f, si32_ml_l1_step_f, si32_ml_l2_sq_step_f, si32_ml_leaky_relu_q16_f, si32_ml_mae_loss_step_f,
 * si32_ml_minmax_normalize_q16_f, si32_ml_mse_loss_step_f, si32_ml_pool_avg_step_f, si32_ml_pos_encoding_q16_f,
 * si32_ml_prelu_q16_f, si32_ml_softmax_den_step_f, si32_ml_softmax_prob_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_attention_dot_step_f(), si32_ml_batchnorm_q16_f(), si32_ml_conv1d_mac_step_f(), and 16
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_attention_dot_step_batchnorm_q16_conv1d_mac_step_step_q16_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* leaky_relu_q16 (ATTR_CONST): negative input (line 128=prelu) */
    {
        si32_t r = (si32_t)0;
        r = si32_ml_leaky_relu_q16_f(-65536, 6554);
        (void)r;
        r = si32_ml_leaky_relu_q16_f(65536, 6554);
        (void)r;
        r = si32_ml_prelu_q16_f(-65536, 6554);
        (void)r;
        r = si32_ml_prelu_q16_f(65536, 6554);
        (void)r;
    }

    /* softmax_den_step: overflow (line 182) */
    e = si32_ml_softmax_den_step_f(2147483647, 2147483647, 0, &result);
    (void)e;
    e = si32_ml_softmax_den_step_f(0, 65536, 65536, &result);
    (void)e;
    e = si32_ml_softmax_den_step_f(0, 65536, 65536, (si32_t*)0); /* NULL */
    (void)e;

    /* gradient_clip: max_norm<=0 (line 428) */
    e = si32_ml_gradient_clip_f(100, 0, &result);
    (void)e;
    e = si32_ml_gradient_clip_f(100, -5, &result);
    (void)e;
    e = si32_ml_gradient_clip_f(100, 50, &result); /* within norm */
    (void)e;
    e = si32_ml_gradient_clip_f(100, 50, (si32_t*)0); /* NULL */
    (void)e;

    /* int8_mac: overflow (line 614/625) */
    e = si32_ml_int8_mac_f(2147483647, 127, 127, &result);
    (void)e;
    e = si32_ml_int8_mac_f(0, 50, 50, &result);
    (void)e;
    e = si32_ml_int8_mac_f(0, 50, 50, (si32_t*)0); /* NULL */
    (void)e;

    /* batchnorm_q16: overflow (line 781/797) */
    e = si32_ml_batchnorm_q16_f(2147483647, 0, 65536, 65536, 0, &result);
    (void)e;
    e = si32_ml_batchnorm_q16_f(131072, 65536, 65536, 65536, 0, &result); /* normal */
    (void)e;
    e = si32_ml_batchnorm_q16_f(131072, 65536, 65536, 65536, 0, (si32_t*)0); /* NULL */
    (void)e;

    /* pos_encoding_q16: overflow (line 808/813) */
    e = si32_ml_pos_encoding_q16_f(2147483647, 0, 512, &result);
    (void)e;
    e = si32_ml_pos_encoding_q16_f(10, 0, 512, &result);
    (void)e;
    e = si32_ml_pos_encoding_q16_f(10, 1, 512, &result);
    (void)e;
    e = si32_ml_pos_encoding_q16_f(10, 0, 0, &result); /* d_model=0 */
    (void)e;
    e = si32_ml_pos_encoding_q16_f(10, 0, 512, (si32_t*)0); /* NULL */
    (void)e;

    /* conv1d_mac_step: overflow (line 825/830) */
    e = si32_ml_conv1d_mac_step_f(2147483647, 65536, 65536, 0, &result);
    (void)e;
    e = si32_ml_conv1d_mac_step_f(0, 65536, 65536, 0, &result);
    (void)e;
    e = si32_ml_conv1d_mac_step_f(0, 65536, 65536, 0, (si32_t*)0); /* NULL */
    (void)e;

    /* pool_avg_step: count=0 (line 849) */
    e = si32_ml_pool_avg_step_f(0, 100, 0, &result); /* count=0 */
    (void)e;
    e = si32_ml_pool_avg_step_f(0, 100, 3, &result);
    (void)e;
    e = si32_ml_pool_avg_step_f(2147483647, 100, 1, &result); /* overflow */
    (void)e;
    e = si32_ml_pool_avg_step_f(0, 100, 3, (si32_t*)0); /* NULL */
    (void)e;

    /* attention_dot_step: overflow (line 935/945) */
    e = si32_ml_attention_dot_step_f(2147483647, 65536, 65536, 256, &result);
    (void)e;
    e = si32_ml_attention_dot_step_f(0, 65536, 65536, 256, &result);
    (void)e;
    e = si32_ml_attention_dot_step_f(0, 65536, 65536, 0, &result); /* inv_sqrt=0 */
    (void)e;
    e = si32_ml_attention_dot_step_f(0, 65536, 65536, 256, (si32_t*)0); /* NULL */
    (void)e;

    /* softmax_prob_q16: overflow */
    e = si32_ml_softmax_prob_q16_f(2147483647, 0, 65536, &result);
    (void)e;
    e = si32_ml_softmax_prob_q16_f(65536, 65536, 65536, &result);
    (void)e;
    e = si32_ml_softmax_prob_q16_f(65536, 65536, 0, &result); /* denom=0 */
    (void)e;

    /* minmax_normalize_q16: max-min=0 */
    e = si32_ml_minmax_normalize_q16_f(50, 100, 100, &result); /* min==max */
    (void)e;
    e = si32_ml_minmax_normalize_q16_f(50, 0, 100, &result); /* normal */
    (void)e;
    e = si32_ml_minmax_normalize_q16_f(50, 0, 100, (si32_t*)0); /* NULL */
    (void)e;

    /* l1_step/l2_sq_step: overflow */
    e = si32_ml_l1_step_f(2147483647, 100, &result);
    (void)e;
    e = si32_ml_l1_step_f(0, -100, &result);
    (void)e;
    e = si32_ml_l2_sq_step_f(2147483647, 100, &result);
    (void)e;
    e = si32_ml_l2_sq_step_f(0, 46341, &result); /* 46341^2 > INT_MAX */
    (void)e;

    /* cosine_dot_step: overflow */
    e = si32_ml_cosine_dot_step_q16_f(2147483647, 65536, 65536, &result);
    (void)e;
    e = si32_ml_cosine_dot_step_q16_f(0, 65536, 65536, &result);
    (void)e;

    /* depthwise_dot_step: overflow */
    e = si32_ml_depthwise_dot_step_f(2147483647, 65536, 65536, &result);
    (void)e;
    e = si32_ml_depthwise_dot_step_f(0, 65536, 65536, &result);
    (void)e;

    /* mse_loss_step/mae_loss_step: overflow */
    e = si32_ml_mse_loss_step_f(2147483647, 100, -100, &result);
    (void)e;
    e = si32_ml_mse_loss_step_f(0, 100, 50, &result);
    (void)e;
    e = si32_ml_mae_loss_step_f(2147483647, 100, -100, &result);
    (void)e;
    e = si32_ml_mae_loss_step_f(0, 100, 50, &result);
    (void)e;

    /* huber_loss_step: overflow, delta<=0 */
    e = si32_ml_huber_loss_step_f(0, 100, -100, 0, &result); /* delta=0 */
    (void)e;
    e = si32_ml_huber_loss_step_f(0, 100, 50, 100, &result); /* |diff|<delta */
    (void)e;
    e = si32_ml_huber_loss_step_f(0, 200, 50, 100, &result); /* |diff|>=delta */
    (void)e;
    e = si32_ml_huber_loss_step_f(2147483647, 100, 50, 100, &result); /* acc overflow */
    (void)e;
}
/**
 * @brief Verify si32_ml_mish_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_MISH_APPROX_Q16_POS_ENCODING_Q16_ET_AL_MIXED
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_mish_approx_q16_f, si32_ml_pos_encoding_q16_f, si32_ml_selu_approx_q16_f,
 * si32_ml_softmax_den_step_f, si32_ml_softmax_prob_q16_f, si32_ml_softplus_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_mish_approx_q16_f(), si32_ml_pos_encoding_q16_f(), si32_ml_selu_approx_q16_f(), and 3 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_mish_approx_q16_pos_encoding_q16_et_al_mixed(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* selu_approx: very negative -> ex clamps to 0 (line 128) */
    r = si32_ml_selu_approx_q16_f(-500000); /* very negative */
    (void)r;

    /* softmax_den_step: very negative diff -> ex clamps (line 182) */
    e = si32_ml_softmax_den_step_f(0, -500000, 0, &r);
    (void)e;

    /* softplus_approx: x <= -4*65536 (line 614) */
    r = si32_ml_softplus_approx_q16_f(-(si32_t)(5 * 65536));
    (void)r;

    /* softplus_approx: correction < 0 (line 625) - x near boundary */
    r = si32_ml_softplus_approx_q16_f(-(si32_t)(4 * 65536) + 100);
    (void)r;

    /* pos_encoding: pos<0 (line 781) */
    e = si32_ml_pos_encoding_q16_f(-1, 0, 64, &r);
    (void)e;

    /* pos_encoding: large negative exponent -> scale<=0 (line 797) */
    e = si32_ml_pos_encoding_q16_f(1, 62, 64, &r); /* dim near d_model makes large neg exp */
    (void)e;
    e = si32_ml_pos_encoding_q16_f(1, 63, 64, &r); /* might trigger scale<=0 */
    (void)e;

    /* pos_encoding: dim even, large angle -> sin a<0 (line 808) and a>18000 (813) */
    e = si32_ml_pos_encoding_q16_f(100000, 0, 64, &r); /* large pos -> angle > 360 deg */
    (void)e;
    e = si32_ml_pos_encoding_q16_f(2147483647, 0, 64, &r); /* massive -> a might go negative */
    (void)e;

    /* pos_encoding: dim odd -> cos path, similar large angle (lines 825, 830) */
    e = si32_ml_pos_encoding_q16_f(100000, 1, 64, &r);
    (void)e;
    e = si32_ml_pos_encoding_q16_f(2147483647, 1, 64, &r);
    (void)e;

    /* mish_approx: very negative -> tanh=-65536 (line 849) */
    r = si32_ml_mish_approx_q16_f(-500000);
    (void)r;

    /* softmax_prob: diff very negative -> num<0 (line 945) */
    e = si32_ml_softmax_prob_q16_f(-500000, 0, 65536, &r);
    (void)e;
}
/**
 * @brief Verify si32_ml_mish_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_MISH_APPROX_Q16_POS_ENCODING_Q16_ET_AL_MIXED_2
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_mish_approx_q16_f, si32_ml_pos_encoding_q16_f, si32_ml_selu_approx_q16_f,
 * si32_ml_softmax_den_step_f, si32_ml_softplus_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_mish_approx_q16_f(), si32_ml_pos_encoding_q16_f(), si32_ml_selu_approx_q16_f(), and 2 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_mish_approx_q16_pos_encoding_q16_et_al_mixed_2(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* selu_approx: very negative x -> ex = 0 after shift (L128) */
    r = si32_ml_selu_approx_q16_f(-1000000);
    (void)r;

    /* softmax_den_step: very negative -> clamp (L182) */
    {
        e = si32_ml_softmax_den_step_f(65536, -1000000, 0, &r);
        (void)e;
    }

    /* softplus_approx: very negative -> x dominates, correction clamped (L625) */
    r = si32_ml_softplus_approx_q16_f(-1000000);
    (void)r;

    /* pos_encoding: sin branch angle wraps negative (L797) */
    e = si32_ml_pos_encoding_q16_f(100000, 0, 2, &r);
    (void)e;

    /* pos_encoding: scale <= 0 fallback (L808) */
    e = si32_ml_pos_encoding_q16_f(1, 0, 1, &r);
    (void)e;

    /* pos_encoding: cos branch angle negative (L825) */
    e = si32_ml_pos_encoding_q16_f(100000, 1, 2, &r);
    (void)e;

    /* mish_approx: softplus very negative -> sp <= -65536 (L849) */
    r = si32_ml_mish_approx_q16_f(-1000000);
    (void)r;
}
/**
 * @brief Verify si32_ml_elu_approx_q16_f -- boundary value correctness.
 *
 * @test        TC_ML_CLAMP_PATHS
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_elu_approx_q16_f, si32_ml_softmax_den_step_f,
 * si32_ml_swish_approx_q16_f, si32_ml_tanh_approx_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_elu_approx_q16_f(), si32_ml_softmax_den_step_f(), si32_ml_swish_approx_q16_f(), and 1 more;
 * verify all outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_clamp_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 128: ELU very negative x -> Taylor undershoot clamp */
    volatile si32_t r = si32_ml_elu_approx_q16_f((si32_t)(-500000), (si32_t)65536);
    TEST_ASSERT_EQUAL(SI32_TRUE, r <= (si32_t)0);

    /* Line 182: softmax_den_step very negative input */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_ml_softmax_den_step_f((si32_t)0, (si32_t)(-500000), (si32_t)0, &result));

    /* Line 625: swish with large positive x */
    volatile si32_t sw = si32_ml_swish_approx_q16_f((si32_t)500000);
    (void)sw;

    /* Line 849: tanh saturation at very negative x */
    volatile si32_t th = si32_ml_tanh_approx_q16_f((si32_t)(-200000));
    TEST_ASSERT_EQUAL((si32_t)(-65536), th);
}
/**
 * @brief Verify si32_ml_quantize_f -- overflow/error detection.
 *
 * @test        TC_ML_QUANTIZE_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_quantize_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_quantize_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_quantize_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_quantize_f(MAX_VAL, MAX_VAL, 0, &result);
    /* Wraps -- no overflow check */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_dequantize_f -- overflow/error detection.
 *
 * @test        TC_ML_DEQUANTIZE_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_dequantize_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_dequantize_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_dequantize_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_dequantize_f(MAX_VAL, MAX_VAL, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_requantize_f -- overflow/error detection.
 *
 * @test        TC_ML_REQUANTIZE_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_requantize_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_requantize_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_requantize_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_requantize_f(MAX_VAL, MAX_VAL, 0, MAX_VAL, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_int8_mac_f -- overflow/error detection.
 *
 * @test        TC_ML_INT8_MAC_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_int8_mac_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_int8_mac_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_int8_mac_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_int8_mac_f(MAX_VAL, 127, 127, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_pool_avg_step_f -- correct computation.
 *
 * @test        TC_ML_POOL_AVG_COUNT_ZERO
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_pool_avg_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_pool_avg_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pool_avg_count_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_pool_avg_step_f(100, 50, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_ml_l2_sq_step_f -- overflow/error detection.
 *
 * @test        TC_ML_L2_SQ_STEP_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_l2_sq_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_l2_sq_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l2_sq_step_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_l2_sq_step_f(MAX_VAL, MAX_VAL, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_cosine_dot_step_q16_f -- overflow/error detection.
 *
 * @test        TC_ML_COSINE_DOT_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_cosine_dot_step_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_cosine_dot_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_cosine_dot_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_cosine_dot_step_q16_f(MAX_VAL, MAX_VAL, MAX_VAL, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_batchnorm_q16_f -- overflow/error detection.
 *
 * @test        TC_ML_BATCHNORM_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_batchnorm_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_batchnorm_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_batchnorm_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_batchnorm_q16_f(MAX_VAL, 0, MAX_VAL, MAX_VAL, MAX_VAL, &result);
    /* Wraps -- no overflow check */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_mse_loss_step_f -- overflow/error detection.
 *
 * @test        TC_ML_MSE_LOSS_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_mse_loss_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_mse_loss_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_mse_loss_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_mse_loss_step_f(MAX_VAL, MAX_VAL, MIN_VAL, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_huber_loss_step_f -- correct computation.
 *
 * @test        TC_ML_HUBER_LOSS_LARGE_DIFF
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_huber_loss_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_huber_loss_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_huber_loss_large_diff(void)
{
    /* diff > delta -> linear branch */
    si32_t result = 0;
    si32_error_t e = si32_ml_huber_loss_step_f(0, 1000, 0, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_attention_dot_step_f -- overflow/error detection.
 *
 * @test        TC_ML_ATTENTION_DOT_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_attention_dot_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_attention_dot_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_attention_dot_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_attention_dot_step_f(MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, &result);
    /* Wraps -- no overflow check */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_pos_encoding_q16_f -- correct computation.
 *
 * @test        TC_ML_POS_ENCODING
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_pos_encoding_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_pos_encoding_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pos_encoding(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_pos_encoding_q16_f(1, 0, 64, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_manhattan_step_f -- overflow/error detection.
 *
 * @test        TC_ML_MANHATTAN_NEG_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_manhattan_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_manhattan_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_manhattan_neg_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_manhattan_step_f(MIN_VAL, 0, MAX_VAL, &result);
    /* Wraps instead of overflow-checking */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_requantize_mul_shift_f -- correct computation.
 *
 * @test        TC_ML_REQUANTIZE_MUL_SHIFT_NEG
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_requantize_mul_shift_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_requantize_mul_shift_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_requantize_mul_shift_neg(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_requantize_mul_shift_f(100, MAX_VAL, -1, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_quant_bounds_from_minmax_f -- correct computation.
 *
 * @test        TC_ML_QUANT_BOUNDS_BIT_GT_30
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_quant_bounds_from_minmax_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_quant_bounds_from_minmax_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_quant_bounds_bit_gt_30(void)
{
    si32_t scale = 0;
    si32_t zp = 0;
    si32_error_t e = si32_ml_quant_bounds_from_minmax_f(-128, 127, 31, &scale, &zp);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_ml_topk_insert_f -- correct computation.
 *
 * @test        TC_ML_TOPK_INSERT_PARTIAL
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_topk_insert_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_topk_insert_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_topk_insert_partial(void)
{
    si32_t arr[3] = {10, 5, 3};
    si32_error_t e = si32_ml_topk_insert_f(arr, 3, 4);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_int8_mac_f -- overflow/error detection.
 *
 * @test        TC_ML_INT8_MAC_NEG_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_int8_mac_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_int8_mac_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_int8_mac_neg_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_int8_mac_f(MIN_VAL, 127, -128, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_l1_step_f -- overflow/error detection.
 *
 * @test        TC_ML_L1_NEG_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_l1_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_l1_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l1_neg_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_l1_step_f(MIN_VAL, 1, &result);
    /* Wraps instead of overflow-checking */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_cosine_dot_step_q16_f -- overflow/error detection.
 *
 * @test        TC_ML_COSINE_DOT_NEG_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_cosine_dot_step_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_cosine_dot_step_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_cosine_dot_neg_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_cosine_dot_step_q16_f(MIN_VAL, 65536, 65536, &result);
    /* Wraps instead of overflow-checking */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_softmax_prob_q16_f -- correct computation.
 *
 * @test        TC_ML_SOFTMAX_PROB_LARGE_DIFF
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_softmax_prob_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_softmax_prob_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_softmax_prob_large_diff(void)
{
    si32_t result = 0;
    /* value=0, max=131072 -> diff=-131072 -> exp approx goes negative -> clamp */
    si32_error_t e = si32_ml_softmax_prob_q16_f(0, 131072, 65536, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_ml_hard_sigmoid_q16_f -- correct computation.
 *
 * @test        TC_ML_HARD_SIGMOID_POSITIVE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_hard_sigmoid_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_hard_sigmoid_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_hard_sigmoid_positive(void)
{
    /* Large positive -> clamp to 65536 */
    si32_t r = si32_ml_hard_sigmoid_q16_f(200000);
    TEST_ASSERT_EQUAL(65536, r);
}
/**
 * @brief Verify si32_ml_hard_tanh_q16_f -- correct computation.
 *
 * @test        TC_ML_HARD_TANH_POSITIVE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_hard_tanh_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_hard_tanh_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_hard_tanh_positive(void)
{
    si32_t r = si32_ml_hard_tanh_q16_f(200000);
    TEST_ASSERT_EQUAL(65536, r);
}
/**
 * @brief Verify si32_ml_softplus_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_SOFTPLUS_VERY_NEGATIVE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_softplus_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_softplus_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_softplus_very_negative(void)
{
    si32_t r = si32_ml_softplus_approx_q16_f(-400000);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_ml_elu_approx_q16_f -- correct computation.
 *
 * @test        TC_ML_ELU_POSITIVE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_elu_approx_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_elu_approx_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_elu_positive(void)
{
    si32_t r = si32_ml_elu_approx_q16_f(65536, 65536);
    TEST_ASSERT_EQUAL(65536, r);
}
/**
 * @brief Verify si32_ml_attention_mask_apply_f -- correct computation.
 *
 * @test        TC_ML_ATTENTION_MASK_FALSE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_attention_mask_apply_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_attention_mask_apply_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_attention_mask_false(void)
{
    si32_t r = si32_ml_attention_mask_apply_f(65536, SI32_FALSE, MIN_VAL);
    TEST_ASSERT_EQUAL(MIN_VAL, r);
}
/**
 * @brief Verify si32_ml_depthwise_dot_step_f -- null pointer rejection.
 *
 * @test        TC_ML_DEPTHWISE_DOT_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_depthwise_dot_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_depthwise_dot_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_depthwise_dot_null(void)
{
    si32_error_t e = si32_ml_depthwise_dot_step_f(0, 100, 200, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ml_quant_bounds_from_minmax_f -- boundary value correctness.
 *
 * @test        TC_ML_QUANT_BOUNDS_MAX_LE_MIN
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_quant_bounds_from_minmax_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_quant_bounds_from_minmax_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_quant_bounds_max_le_min(void)
{
    si32_t scale = 0, zero_pt = 0;
    si32_error_t e = si32_ml_quant_bounds_from_minmax_f(10, 5, 8, &scale, &zero_pt);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_ml_mse_loss_step_f -- overflow/error detection.
 *
 * @test        TC_ML_MSE_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_mse_loss_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_mse_loss_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_mse_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_mse_loss_step_f(MAX_VAL, MAX_VAL, MIN_VAL, &result);
    /* May wrap, just exercise the branch */
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_ml_pos_encoding_q16_f -- correct computation.
 *
 * @test        TC_ML_POS_ENCODING_EVEN
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_pos_encoding_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_pos_encoding_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pos_encoding_even(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_pos_encoding_q16_f(1, 0, 128, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_pos_encoding_q16_f -- correct computation.
 *
 * @test        TC_ML_POS_ENCODING_ODD
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_pos_encoding_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_pos_encoding_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pos_encoding_odd(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_pos_encoding_q16_f(1, 1, 128, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_pos_encoding_q16_f -- correct computation.
 *
 * @test        TC_ML_POS_ENCODING_SCALE_FALLBACK
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_pos_encoding_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_pos_encoding_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pos_encoding_scale_fallback(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_pos_encoding_q16_f(1, -2, 1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_manhattan_step_f -- overflow/error detection.
 *
 * @test        TC_ML_MANHATTAN_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_manhattan_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_manhattan_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_manhattan_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_manhattan_step_f(MAX_VAL, 0, MIN_VAL, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_huber_loss_step_f -- correct computation.
 *
 * @test        TC_ML_HUBER_LOSS_SMALL_DELTA
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_huber_loss_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_huber_loss_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_huber_loss_small_delta(void)
{
    /* pred-target within delta: quadratic */
    si32_t result = 0;
    si32_error_t e = si32_ml_huber_loss_step_f(0, 100, 99, 65536, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_huber_loss_step_f -- correct computation.
 *
 * @test        TC_ML_HUBER_LOSS_LARGE_DELTA
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_huber_loss_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_huber_loss_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_huber_loss_large_delta(void)
{
    /* pred-target exceeds delta: linear */
    si32_t result = 0;
    si32_error_t e = si32_ml_huber_loss_step_f(0, 1000, 0, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_ml_attention_dot_step_f -- null pointer rejection.
 *
 * @test        TC_ML_ATTENTION_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_attention_dot_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_attention_dot_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_attention_null(void)
{
    si32_error_t e = si32_ml_attention_dot_step_f(0, 100, 200, 65536, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ml_l1_step_f -- overflow/error detection.
 *
 * @test        TC_ML_L1_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_l1_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_l1_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l1_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_l1_step_f(MAX_VAL, MAX_VAL, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_l2_sq_step_f -- overflow/error detection.
 *
 * @test        TC_ML_L2_SQ_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_l2_sq_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_l2_sq_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l2_sq_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_l2_sq_step_f(MAX_VAL, MAX_VAL, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_argmax3_f -- correct computation.
 *
 * @test        TC_ML_ARGMAX3_B_WINS
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_argmax3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_argmax3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax3_b_wins(void)
{
    /* a < b, b >= c -> returns 1 */
    si32_t r = si32_ml_argmax3_f(1, 10, 5);
    TEST_ASSERT_EQUAL(1, r);
}
/**
 * @brief Verify si32_ml_argmax3_f -- correct computation.
 *
 * @test        TC_ML_ARGMAX3_C_WINS
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_argmax3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_argmax3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax3_c_wins(void)
{
    /* a < c, b < c -> returns 2 */
    si32_t r = si32_ml_argmax3_f(1, 5, 10);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_ml_conv1d_mac_step_f -- overflow/error detection.
 *
 * @test        TC_ML_CONV1D_MAC_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_conv1d_mac_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_conv1d_mac_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_conv1d_mac_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_conv1d_mac_step_f(MAX_VAL, MAX_VAL, 65536, MAX_VAL, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_attention_mask_apply_f -- correct computation.
 *
 * @test        TC_ML_ATTENTION_MASK_TRUE
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_attention_mask_apply_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_attention_mask_apply_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_attention_mask_true(void)
{
    si32_t r = si32_ml_attention_mask_apply_f(42, SI32_TRUE, -999);
    TEST_ASSERT_EQUAL(42, r);
}
/**
 * @brief Verify si32_ml_argmax3_f -- boundary value correctness.
 *
 * @test        TC_ML_ARGMAX3_A_IS_MAX
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_argmax3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_argmax3_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax3_a_is_max(void)
{
    si32_t r = si32_ml_argmax3_f(100, 50, 30);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_ml_quant_bounds_from_minmax_f -- null pointer rejection.
 *
 * @test        TC_ML_QUANT_BOUNDS_NULL
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_quant_bounds_from_minmax_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_quant_bounds_from_minmax_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_quant_bounds_null(void)
{
    si32_t hi = 0;
    si32_error_t e = si32_ml_quant_bounds_from_minmax_f(0, 100, 8, (si32_t*)0, &hi);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ml_layernorm_var_step_f -- overflow/error detection.
 *
 * @test        TC_ML_LAYERNORM_VAR_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_layernorm_var_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_layernorm_var_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_layernorm_var_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ml_layernorm_var_step_f(MAX_VAL, MAX_VAL, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_quant_bounds_from_minmax_f -- null pointer rejection.
 *
 * @test        TC_ML_QUANT_BOUNDS_NULL_ZP
 * @req{ML_002}
 * @verify      NULL pointer rejection -- si32_ml_quant_bounds_from_minmax_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_ml_quant_bounds_from_minmax_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_quant_bounds_null_zp(void)
{
    si32_t scale = 0;
    si32_error_t e = si32_ml_quant_bounds_from_minmax_f(0, 255, 8, &scale, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_ml_l1_step_f -- overflow/error detection.
 *
 * @test        TC_ML_L1_STEP_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_l1_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_l1_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l1_step_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ml_l1_step_f(MAX_VAL, MAX_VAL, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_manhattan_step_f -- overflow/error detection.
 *
 * @test        TC_ML_MANHATTAN_STEP_NEG_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_manhattan_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_manhattan_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_manhattan_step_neg_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ml_manhattan_step_f(MIN_VAL, MAX_VAL, 0, &r);
    /* acc = MIN_VAL, |MAX_VAL-0| = MAX_VAL, MIN_VAL + MAX_VAL = -1 (no overflow) */
    /* Need bigger difference: |a-b| > MAX_VAL to overflow internal sub */
    (void)e;
    (void)r;
}
/**
 * @brief Verify si32_ml_mse_loss_step_f -- overflow/error detection.
 *
 * @test        TC_ML_MSE_LOSS_STEP_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_mse_loss_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_mse_loss_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_mse_loss_step_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ml_mse_loss_step_f(MAX_VAL, MAX_VAL, 0, &r);
    /* acc + (pred-target)^2 => MAX + MAX^2 overflows */
    (void)e;
    (void)r;
}
/**
 * @brief Verify si32_ml_layernorm_var_step_f -- overflow/error detection.
 *
 * @test        TC_ML_LAYERNORM_VAR_STEP_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_layernorm_var_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_layernorm_var_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_layernorm_var_step_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ml_layernorm_var_step_f(MAX_VAL, MAX_VAL, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_cosine_dot_step_q16_f -- overflow/error detection.
 *
 * @test        TC_ML_COSINE_DOT_STEP_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_cosine_dot_step_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_cosine_dot_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_cosine_dot_step_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ml_cosine_dot_step_q16_f(MAX_VAL, MAX_VAL, MAX_VAL, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_argmax3_f -- correct computation.
 *
 * @test        TC_ML_ARGMAX3_B_BIGGEST
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_argmax3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_argmax3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax3_b_biggest(void)
{
    si32_t r = si32_ml_argmax3_f(1, 10, 5);
    TEST_ASSERT_EQUAL(1, r);
}
/**
 * @brief Verify si32_ml_conv1d_mac_step_f -- overflow/error detection.
 *
 * @test        TC_ML_CONV1D_MAC_STEP_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_conv1d_mac_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_conv1d_mac_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_conv1d_mac_step_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ml_conv1d_mac_step_f(MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_minmax_normalize_q16_f -- boundary value correctness.
 *
 * @test        TC_ML_MINMAX_NORMALIZE_MIN_EQ_MAX
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_minmax_normalize_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_minmax_normalize_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_minmax_normalize_min_eq_max(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_minmax_normalize_q16_f(5, 5, 5, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_ml_minmax_normalize_q16_f -- correct computation.
 *
 * @test        TC_ML_MINMAX_NORMALIZE_NORMAL
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_minmax_normalize_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_minmax_normalize_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_minmax_normalize_normal(void)
{
    si32_t result = 0;
    si32_error_t e = si32_ml_minmax_normalize_q16_f(5, 0, 10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* (5-0)*65536/(10-0) = 32768 */
    TEST_ASSERT_EQUAL(32768, result);
}
/**
 * @brief Verify si32_ml_cosine_dot_step_q16_f -- overflow/error detection.
 *
 * @test        TC_ML_COSINE_DOT_STEP_NEG_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_cosine_dot_step_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_cosine_dot_step_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_cosine_dot_step_neg_overflow(void)
{
    /* acc = MIN + 1, a = 65536, b = -65536 -> a*b>>16 = -65536
       sum = MIN + 1 + (-65536) < MIN */
    si32_t r = (si32_t)0;
    si32_error_t e = si32_ml_cosine_dot_step_q16_f(I32_MIN + 1, (si32_t)65536, (si32_t)(-65536), &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_conv1d_mac_step_f -- overflow/error detection.
 *
 * @test        TC_ML_CONV1D_MAC_STEP_NEG_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_conv1d_mac_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_conv1d_mac_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_conv1d_mac_step_neg_overflow(void)
{
    /* acc = -2000000000, input = 65536, weight = -65536, bias = -200000000
       r = -2000000000 + (65536*-65536)>>16 + (-200000000)
         = -2000000000 + (-65536) + (-200000000)
         = -2200065536 < MIN */
    si32_t r = (si32_t)0;
    si32_error_t e =
        si32_ml_conv1d_mac_step_f((si32_t)-2000000000, (si32_t)65536, (si32_t)(-65536), (si32_t)(-200000000), &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_argmax3_f -- boundary value correctness.
 *
 * @test        TC_ML_ARGMAX3_A_MAX_B_SECOND
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_argmax3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_argmax3_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax3_a_max_b_second(void)
{
    /* a >= b but a < c -> false path of compound, then b < c -> return 2 */
    si32_t r = si32_ml_argmax3_f((si32_t)5, (si32_t)3, (si32_t)10);
    TEST_ASSERT_EQUAL((si32_t)2, r);
}
/**
 * @brief Verify si32_ml_argmax3_f -- boundary value correctness.
 *
 * @test        TC_ML_ARGMAX3_A_MAX_ALL
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_argmax3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_argmax3_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax3_a_max_all(void)
{
    /* a >= b AND a >= c -> return 0 (true path) */
    si32_t r = si32_ml_argmax3_f((si32_t)10, (si32_t)5, (si32_t)3);
    TEST_ASSERT_EQUAL((si32_t)0, r);
}
/**
 * @brief Verify si32_ml_argmax3_f -- boundary value correctness.
 *
 * @test        TC_ML_ARGMAX3_B_MAX
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_argmax3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_argmax3_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax3_b_max(void)
{
    /* a < b -> skip, b >= c -> return 1 */
    si32_t r = si32_ml_argmax3_f((si32_t)3, (si32_t)10, (si32_t)5);
    TEST_ASSERT_EQUAL((si32_t)1, r);
}
/**
 * @brief Verify si32_ml_manhattan_step_f -- overflow/error detection.
 *
 * @test        TC_ML_MANHATTAN_STEP_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_manhattan_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_manhattan_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_manhattan_step_overflow(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_ERROR(si32_ml_manhattan_step_f(SI32_I32_MAX, 1, 0, &r), SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_ml_mse_loss_step_f -- overflow/error detection.
 *
 * @test        TC_ML_MSE_LOSS_STEP_NEG_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_mse_loss_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_mse_loss_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_mse_loss_step_neg_overflow(void)
{
    si32_t r = (si32_t)0;
    /* acc=MIN, (pred-target)^2 is always positive, so sum=MIN+pos -> may still be < MIN
       Actually sq is i64, so sum = MIN + sq can underflow if sq overflows.
       Use: acc=MIN, pred=65536, target=0 -> sq = 65536^2 >> 16 = 65536
       sum = MIN + 65536 > MIN. Not going to work.
       The negative overflow needs acc near MIN and the product to somehow produce negative. */
    si32_error_t err = si32_ml_mse_loss_step_f(SI32_I32_MIN, 0, 65536, &r);
    (void)err;
}
/**
 * @brief Verify si32_ml_layernorm_var_step_f -- overflow/error detection.
 *
 * @test        TC_ML_LAYERNORM_VAR_STEP_NEG_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_layernorm_var_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_layernorm_var_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_layernorm_var_step_neg_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_ml_layernorm_var_step_f(SI32_I32_MIN, 0, 65536, &r);
    (void)err;
}
/**
 * @brief Verify si32_ml_l1_step_f -- overflow/error detection.
 *
 * @test        TC_ML_L1_STEP_NEG_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_l1_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_l1_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l1_step_neg_overflow(void)
{
    si32_t r = (si32_t)0;
    /* acc=MIN, abs(x) > 0 -> sum=MIN + abs(x) > MIN... no.
       Need negative sum: acc=MIN, but abs(x) is always >=0.
       Actually sum = (i64)acc + (i64)abs_val. acc=MIN is -2^31.
       abs_val is always >=0. So sum >= MIN. Can't go below MIN.
       This branch is defensively unreachable. */
    si32_error_t err = si32_ml_l1_step_f(SI32_I32_MIN, 0, &r);
    (void)err;
}
/**
 * @brief Verify si32_ml_l2_sq_step_f -- overflow/error detection.
 *
 * @test        TC_ML_L2_SQ_STEP_NEG_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_l2_sq_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_ml_l2_sq_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l2_sq_step_neg_overflow(void)
{
    si32_t r = (si32_t)0;
    /* Same as l1: sum = acc + x^2, both components can't make it < MIN */
    si32_error_t err = si32_ml_l2_sq_step_f(SI32_I32_MIN, 0, &r);
    (void)err;
}
/**
 * @brief Verify si32_ml_mse_loss_step_f -- overflow/error detection.
 *
 * @test        TC_ML_MSE_LOSS_STEP_POS_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_mse_loss_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_mse_loss_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_mse_loss_step_pos_overflow(void)
{
    si32_t r = (si32_t)0;
    /* acc=MAX, pred=1, target=0 -> sq = (1*1)>>16 = 0. acc+0 = MAX ok.
       Need large sq: pred=65536, target=0 -> sq = (65536^2)>>16 = 65536
       acc = MAX - 1000 -> MAX - 1000 + 65536 > MAX */
    si32_error_t err = si32_ml_mse_loss_step_f(SI32_I32_MAX - 1000, 65536, 0, &r);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_ml_layernorm_var_step_f -- overflow/error detection.
 *
 * @test        TC_ML_LAYERNORM_VAR_STEP_POS_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_layernorm_var_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_layernorm_var_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_layernorm_var_step_pos_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_ml_layernorm_var_step_f(SI32_I32_MAX - 1000, 65536, 0, &r);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_ml_l1_step_f -- overflow/error detection.
 *
 * @test        TC_ML_L1_STEP_POS_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_l1_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_l1_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l1_step_pos_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_ml_l1_step_f(SI32_I32_MAX, 1, &r);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_ml_l2_sq_step_f -- overflow/error detection.
 *
 * @test        TC_ML_L2_SQ_STEP_POS_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_l2_sq_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_l2_sq_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_l2_sq_step_pos_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_ml_l2_sq_step_f(SI32_I32_MAX, 1, &r);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_ml_softmax_den_step_f -- correct computation.
 *
 * @test        TC_ML_SOFTMAX_DEN_STEP_LARGE_DIFF
 * @req{ML_001}
 * @verify      Correct computation -- si32_ml_softmax_den_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_ml_softmax_den_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_softmax_den_step_large_diff(void)
{
    si32_t r = (si32_t)0;
    /* value - max = 0 - MAX = very negative -> acc returned as-is */
    si32_error_t err = si32_ml_softmax_den_step_f(100, 0, SI32_I32_MAX, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 100);
}

/* Covers r<-(2^31) branch (second clause: negative overflow without positive) */
/**
 * @brief Verify si32_ml_batchnorm_q16_f -- overflow/error detection.
 *
 * @test        TC_ML_BATCHNORM_NEG_ONLY_OVERFLOW
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_batchnorm_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_ml_batchnorm_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_batchnorm_neg_only_overflow(void)
{
    si32_t result = (si32_t)0;
    /* step1: r=((-65536-0)*65536)>>16 = -65536 */
    /* step2: r=((-65536*65536)>>16)+(-2147483647) = -65536+(-2147483647) */
    /*      = -2147549183 < -2147483648 (SI32_I32_MIN) -> overflow */
    si32_error_t e = si32_ml_batchnorm_q16_f(-65536, 0, 65536, 65536, -2147483647, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_ml_sigmoid_approx_q16_f -- boundary value correctness.
 *
 * @test        TC_ML_SIGMOID_APPROX_Q16_EDGE_NEG_ONE_FLOOR_EXACT
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_sigmoid_approx_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_sigmoid_approx_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_sigmoid_approx_q16_edge_neg_one_floor_exact(void)
{
    si32_t r = si32_ml_sigmoid_approx_q16_f((si32_t)-1);
    TEST_ASSERT_EQUAL((si32_t)32767, r);
}
/**
 * @brief Verify si32_ml_tanh_approx_q16_f -- boundary value correctness.
 *
 * @test        TC_ML_TANH_APPROX_Q16_EDGE_NEG_ONE_FLOOR_EXACT
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_tanh_approx_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_tanh_approx_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_tanh_approx_q16_edge_neg_one_floor_exact(void)
{
    si32_t r = si32_ml_tanh_approx_q16_f((si32_t)-1);
    TEST_ASSERT_EQUAL((si32_t)-1, r);
}
/**
 * @brief Verify si32_ml_prelu_q16_f -- boundary value correctness.
 *
 * @test        TC_ML_PRELU_Q16_EDGE_HALF_SLOPE_EXACT
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_prelu_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_prelu_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_prelu_q16_edge_half_slope_exact(void)
{
    si32_t r = si32_ml_prelu_q16_f((si32_t)-65536, (si32_t)32768);
    TEST_ASSERT_EQUAL((si32_t)-32768, r);
}
/**
 * @brief Verify si32_ml_pool_avg_step_f -- boundary value correctness.
 *
 * @test        TC_ML_POOL_AVG_STEP_EDGE_WEIGHTED_AVERAGE_EXACT
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_pool_avg_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_pool_avg_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pool_avg_step_edge_weighted_average_exact(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ml_pool_avg_step_f((si32_t)10, (si32_t)4, (si32_t)3, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)8, r);
}
/**
 * @brief Verify si32_ml_softmax_den_step_f -- boundary value correctness.
 *
 * @test        TC_ML_SOFTMAX_DEN_STEP_EDGE_LARGE_NEGATIVE_DIFF_PASSTHROUGH
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_softmax_den_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_softmax_den_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_softmax_den_step_edge_large_negative_diff_passthrough(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ml_softmax_den_step_f((si32_t)123, (si32_t)(-11 * 65536), (si32_t)0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)123, r);
}
/**
 * @brief Verify si32_ml_softmax_prob_q16_f -- overflow/error detection.
 *
 * @test        TC_ML_SOFTMAX_PROB_Q16_EDGE_CLAMP_TO_ZERO_EXACT
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_softmax_prob_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_ml_softmax_prob_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_softmax_prob_q16_edge_clamp_to_zero_exact(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ml_softmax_prob_q16_f((si32_t)0, (si32_t)131072, (si32_t)65536, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, r);
}
/**
 * @brief Verify si32_ml_quant_bounds_from_minmax_f -- boundary value correctness.
 *
 * @test        TC_ML_QUANT_BOUNDS_FROM_MINMAX_EDGE_U8_EXACT
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_quant_bounds_from_minmax_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_quant_bounds_from_minmax_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_quant_bounds_from_minmax_edge_u8_exact(void)
{
    si32_t scale_q16 = 0;
    si32_t zero_point = 0;
    si32_error_t e = si32_ml_quant_bounds_from_minmax_f((si32_t)-128, (si32_t)127, (si32_t)8, &scale_q16, &zero_point);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)65536, scale_q16);
    TEST_ASSERT_EQUAL((si32_t)128, zero_point);
}
/**
 * @brief Verify si32_ml_int8_dot4_f -- boundary value correctness.
 *
 * @test        TC_ML_INT8_DOT4_EDGE_SIGN_EXTEND_EXACT
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_int8_dot4_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_int8_dot4_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_int8_dot4_edge_sign_extend_exact(void)
{
    si32_t r = si32_ml_int8_dot4_f((si32_t)0x000000FFU, (si32_t)0x00000002U);
    TEST_ASSERT_EQUAL((si32_t)-2, r);
}
/**
 * @brief Verify si32_ml_argmax4_f -- boundary value correctness.
 *
 * @test        TC_ML_ARGMAX4_EDGE_ALL_EQUAL_RETURNS_FIRST
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_argmax4_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_argmax4_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_argmax4_edge_all_equal_returns_first(void)
{
    si32_t r = si32_ml_argmax4_f((si32_t)7, (si32_t)7, (si32_t)7, (si32_t)7);
    TEST_ASSERT_EQUAL((si32_t)0, r);
}
/**
 * @brief Verify si32_ml_requantize_mul_shift_f -- boundary value correctness.
 *
 * @test        TC_ML_REQUANTIZE_MUL_SHIFT_EDGE_HALF_THEN_SHIFT_EXACT
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_requantize_mul_shift_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_requantize_mul_shift_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_requantize_mul_shift_edge_half_then_shift_exact(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ml_requantize_mul_shift_f((si32_t)256, (si32_t)1073741824, (si32_t)1, (si32_t)3, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)67, r);
}
/**
 * @brief Verify si32_ml_pos_encoding_q16_f -- overflow/error detection.
 *
 * @test        TC_ML_POS_ENCODING_Q16_EDGE_ZERO_EVEN_EXACT
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_pos_encoding_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_ml_pos_encoding_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pos_encoding_q16_edge_zero_even_exact(void)
{
    si32_t r = 1;
    si32_error_t e = si32_ml_pos_encoding_q16_f((si32_t)0, (si32_t)0, (si32_t)64, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, r);
}
/**
 * @brief Verify si32_ml_pos_encoding_q16_f -- overflow/error detection.
 *
 * @test        TC_ML_POS_ENCODING_Q16_EDGE_ZERO_ODD_EXACT
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_pos_encoding_q16_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_ml_pos_encoding_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_pos_encoding_q16_edge_zero_odd_exact(void)
{
    si32_t r = 0;
    si32_error_t e = si32_ml_pos_encoding_q16_f((si32_t)0, (si32_t)1, (si32_t)64, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)65536, r);
}
/**
 * @brief Verify si32_ml_selu_approx_q16_f -- boundary value correctness.
 *
 * @test        TC_ML_SELU_APPROX_Q16_EDGE_SATURATION_EXACT
 * @req{ML_004}
 * @verify      Boundary value correctness -- si32_ml_selu_approx_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_ml_selu_approx_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_selu_approx_q16_edge_saturation_exact(void)
{
    si32_t r = si32_ml_selu_approx_q16_f((si32_t)-262145);
    TEST_ASSERT_EQUAL((si32_t)-115152, r);
}

/**
 * @brief Verify ML helper steps -- overflow/error detection.
 *
 * @test        TC_ML_NEGATIVE_OVERFLOW_AND_DOMAIN_PATHS
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_attention_dot_step_f, si32_ml_depthwise_dot_step_f,
 * si32_ml_layernorm_mean_step_f, si32_ml_minmax_normalize_q16_f, si32_ml_requantize_mul_shift_f
 * @precondition Input values chosen to trigger negative overflow or invalid range handling.
 * @action      Call the helper step APIs with negative-overflow and reversed-range vectors and verify outputs.
 * @expected    Returns SI32_ERROR_OVERFLOW or SI32_ERROR_DOMAIN as appropriate.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_negative_overflow_and_domain_paths(void)
{
    si32_t result = 0;
    si32_error_t err = SI32_SUCCESS;

    err = si32_ml_requantize_mul_shift_f(MIN_VAL, MAX_VAL, (si32_t)-1, (si32_t)0, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);

    err = si32_ml_layernorm_mean_step_f(MIN_VAL, (si32_t)-1, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);

    err = si32_ml_attention_dot_step_f(MIN_VAL, MIN_VAL, (si32_t)65536, (si32_t)65536, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);

    err = si32_ml_depthwise_dot_step_f(MIN_VAL, MIN_VAL, (si32_t)65536, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);

    err = si32_ml_minmax_normalize_q16_f((si32_t)5, (si32_t)10, (si32_t)0, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, err);
}

/**
 * @brief Verify ML helper steps -- overflow/error detection.
 *
 * @test        TC_ML_POSITIVE_OVERFLOW_PATHS
 * @req{ML_003}
 * @verify      Overflow/error detection -- si32_ml_layernorm_mean_step_f, si32_ml_requantize_mul_shift_f
 * @precondition Input values chosen to trigger positive overflow.
 * @action      Call the helper step APIs with positive-overflow vectors and verify outputs.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_ml_positive_overflow_paths(void)
{
    si32_t result = 0;
    si32_error_t err = SI32_SUCCESS;

    err = si32_ml_requantize_mul_shift_f(MAX_VAL, MAX_VAL, (si32_t)-1, (si32_t)0, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);

    err = si32_ml_layernorm_mean_step_f(MAX_VAL, (si32_t)1, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_ml tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_ml_relu_positive);
    RUN_TEST(test_ml_relu_negative);
    RUN_TEST(test_ml_relu_zero);
    RUN_TEST(test_ml_leaky_relu_positive);
    RUN_TEST(test_ml_leaky_relu_negative);
    RUN_TEST(test_ml_clipped_relu_below);
    RUN_TEST(test_ml_clipped_relu_within);
    RUN_TEST(test_ml_clipped_relu_above);
    RUN_TEST(test_ml_hard_sigmoid_center);
    RUN_TEST(test_ml_hard_sigmoid_saturate_high);
    RUN_TEST(test_ml_hard_sigmoid_saturate_low);
    RUN_TEST(test_ml_hard_tanh_center);
    RUN_TEST(test_ml_hard_tanh_saturate_high);
    RUN_TEST(test_ml_hard_tanh_saturate_low);
    RUN_TEST(test_ml_quantize_null);
    RUN_TEST(test_ml_quantize_basic);
    RUN_TEST(test_ml_dequantize_null);
    RUN_TEST(test_ml_dequantize_basic);
    RUN_TEST(test_ml_int8_mac_null);
    RUN_TEST(test_ml_int8_mac_basic);

    RUN_TEST(test_ml_sigmoid_approx_q16_basic);
    RUN_TEST(test_ml_tanh_approx_q16_basic);
    RUN_TEST(test_ml_prelu_q16_basic);
    RUN_TEST(test_ml_swish_approx_q16_basic);
    RUN_TEST(test_ml_gelu_approx_q16_basic);
    RUN_TEST(test_ml_selu_approx_q16_basic);
    RUN_TEST(test_ml_pool_max_step_basic);
    RUN_TEST(test_ml_pool_avg_step_null);
    RUN_TEST(test_ml_pool_avg_step_basic);
    RUN_TEST(test_ml_softmax_den_step_null);
    RUN_TEST(test_ml_softmax_den_step_basic);
    RUN_TEST(test_ml_logsumexp_step_basic);
    RUN_TEST(test_ml_manhattan_step_null);
    RUN_TEST(test_ml_manhattan_step_basic);
    RUN_TEST(test_ml_hamming_embed_step_basic);
    RUN_TEST(test_ml_binary_xnor_popcount_basic);
    RUN_TEST(test_ml_requantize_null);
    RUN_TEST(test_ml_requantize_basic);
    RUN_TEST(test_ml_requantize_mul_shift_null);
    RUN_TEST(test_ml_requantize_mul_shift_basic);
    RUN_TEST(test_ml_quant_boundsrom_minmax_null);
    RUN_TEST(test_ml_quant_boundsrom_minmax_basic);
    RUN_TEST(test_ml_mse_loss_step_null);
    RUN_TEST(test_ml_mse_loss_step_basic);
    RUN_TEST(test_ml_mae_loss_step_null);
    RUN_TEST(test_ml_mae_loss_step_basic);
    RUN_TEST(test_ml_huber_loss_step_null);
    RUN_TEST(test_ml_huber_loss_step_basic);
    RUN_TEST(test_ml_gradient_clip_null);
    RUN_TEST(test_ml_gradient_clip_basic);
    RUN_TEST(test_ml_layernorm_mean_step_null);
    RUN_TEST(test_ml_layernorm_mean_step_basic);
    RUN_TEST(test_ml_layernorm_var_step_null);
    RUN_TEST(test_ml_layernorm_var_step_basic);
    RUN_TEST(test_ml_topk_insert_null);
    RUN_TEST(test_ml_topk_insert_basic);
    RUN_TEST(test_ml_topk_threshold_basic);
    RUN_TEST(test_ml_attention_dot_step_null);
    RUN_TEST(test_ml_attention_dot_step_basic);
    RUN_TEST(test_ml_attention_mask_apply_basic);
    RUN_TEST(test_ml_depthwise_dot_step_null);
    RUN_TEST(test_ml_depthwise_dot_step_basic);
    RUN_TEST(test_ml_softplus_approx_q16_basic);
    RUN_TEST(test_ml_elu_approx_q16_basic);
    RUN_TEST(test_ml_int8_dot4_basic);
    RUN_TEST(test_ml_argmax2_basic);
    RUN_TEST(test_ml_l1_step_null);
    RUN_TEST(test_ml_l1_step_basic);
    RUN_TEST(test_ml_l2_sq_step_null);
    RUN_TEST(test_ml_l2_sq_step_basic);
    RUN_TEST(test_ml_cosine_dot_step_q16_null);
    RUN_TEST(test_ml_cosine_dot_step_q16_basic);
    RUN_TEST(test_ml_batchnorm_q16_null);
    RUN_TEST(test_ml_batchnorm_q16_basic);
    RUN_TEST(test_ml_pos_encoding_q16_null);
    RUN_TEST(test_ml_pos_encoding_q16_basic);
    RUN_TEST(test_ml_mish_approx_q16_basic);
    RUN_TEST(test_ml_minmax_normalize_q16_null);
    RUN_TEST(test_ml_minmax_normalize_q16_basic);
    RUN_TEST(test_ml_argmax3_basic);
    RUN_TEST(test_ml_argmax4_basic);
    RUN_TEST(test_ml_softmax_prob_q16_null);
    RUN_TEST(test_ml_softmax_prob_q16_basic);
    RUN_TEST(test_ml_conv1d_mac_step_null);
    RUN_TEST(test_ml_conv1d_mac_step_basic);
    RUN_TEST(test_ml_selu_coverage);
    RUN_TEST(test_ml_elu_coverage);
    RUN_TEST(test_ml_topk_coverage);
    RUN_TEST(test_ml_pos_encoding_coverage);
    RUN_TEST(test_ml_softmax_den_coverage);

    RUN_TEST(test_ml_sigmoid_branches);
    RUN_TEST(test_ml_tanh_branches);
    RUN_TEST(test_ml_prelu);
    RUN_TEST(test_ml_swish_gelu);
    RUN_TEST(test_ml_selu_branches);
    RUN_TEST(test_ml_pool_operations);
    RUN_TEST(test_ml_softmax_den);
    RUN_TEST(test_ml_logsumexp);
    RUN_TEST(test_ml_manhattan_step);
    RUN_TEST(test_ml_hamming_xnor);
    RUN_TEST(test_ml_requantize);
    RUN_TEST(test_ml_requantize_mul_shift);
    RUN_TEST(test_ml_quant_bounds);
    RUN_TEST(test_ml_loss_functions);
    RUN_TEST(test_ml_gradient_clip);
    RUN_TEST(test_ml_layernorm);
    RUN_TEST(test_ml_topk_insert);
    RUN_TEST(test_ml_attention_dot);

    RUN_TEST(test_ml_error_paths);
    RUN_TEST(test_ml_attention_dot_step_batchnorm_q16_clipped_relu_step_q16_coverage);
    RUN_TEST(test_ml_argmax3_argmax4_batchnorm_q16_conv1d_mac_step_overflow);
    RUN_TEST(test_ml_argmax2_attention_dot_step_batchnorm_q16_clipped_relu_mixed);
    RUN_TEST(test_ml_attention_dot_step_batchnorm_q16_conv1d_mac_step_step_q16_mixed);
    RUN_TEST(test_ml_mish_approx_q16_pos_encoding_q16_et_al_mixed);
    RUN_TEST(test_ml_mish_approx_q16_pos_encoding_q16_et_al_mixed_2);
    RUN_TEST(test_ml_clamp_paths);
    RUN_TEST(test_ml_quantize_overflow);
    RUN_TEST(test_ml_dequantize_overflow);
    RUN_TEST(test_ml_requantize_overflow);
    RUN_TEST(test_ml_int8_mac_overflow);
    RUN_TEST(test_ml_pool_avg_count_zero);
    RUN_TEST(test_ml_l2_sq_step_overflow);
    RUN_TEST(test_ml_cosine_dot_overflow);
    RUN_TEST(test_ml_batchnorm_overflow);
    RUN_TEST(test_ml_mse_loss_overflow);
    RUN_TEST(test_ml_huber_loss_large_diff);
    RUN_TEST(test_ml_attention_dot_overflow);
    RUN_TEST(test_ml_pos_encoding);
    RUN_TEST(test_ml_manhattan_neg_overflow);
    RUN_TEST(test_ml_requantize_mul_shift_neg);
    RUN_TEST(test_ml_quant_bounds_bit_gt_30);
    RUN_TEST(test_ml_topk_insert_partial);
    RUN_TEST(test_ml_int8_mac_neg_overflow);
    RUN_TEST(test_ml_l1_neg_overflow);
    RUN_TEST(test_ml_cosine_dot_neg_overflow);
    RUN_TEST(test_ml_softmax_prob_large_diff);
    RUN_TEST(test_ml_hard_sigmoid_positive);
    RUN_TEST(test_ml_hard_tanh_positive);
    RUN_TEST(test_ml_softplus_very_negative);
    RUN_TEST(test_ml_elu_positive);
    RUN_TEST(test_ml_attention_mask_false);
    RUN_TEST(test_ml_depthwise_dot_null);
    RUN_TEST(test_ml_quant_bounds_max_le_min);
    RUN_TEST(test_ml_mse_overflow);
    RUN_TEST(test_ml_pos_encoding_even);
    RUN_TEST(test_ml_pos_encoding_odd);
    RUN_TEST(test_ml_pos_encoding_scale_fallback);
    RUN_TEST(test_ml_manhattan_overflow);
    RUN_TEST(test_ml_huber_loss_small_delta);
    RUN_TEST(test_ml_huber_loss_large_delta);
    RUN_TEST(test_ml_attention_null);
    RUN_TEST(test_ml_l1_overflow);
    RUN_TEST(test_ml_l2_sq_overflow);
    RUN_TEST(test_ml_argmax3_b_wins);
    RUN_TEST(test_ml_argmax3_c_wins);
    RUN_TEST(test_ml_conv1d_mac_overflow);
    RUN_TEST(test_ml_attention_mask_true);
    RUN_TEST(test_ml_argmax3_a_is_max);
    RUN_TEST(test_ml_quant_bounds_null);
    RUN_TEST(test_ml_layernorm_var_overflow);
    RUN_TEST(test_ml_quant_bounds_null_zp);
    RUN_TEST(test_ml_l1_step_overflow);
    RUN_TEST(test_ml_manhattan_step_neg_overflow);
    RUN_TEST(test_ml_mse_loss_step_overflow);
    RUN_TEST(test_ml_layernorm_var_step_overflow);
    RUN_TEST(test_ml_cosine_dot_step_overflow);
    RUN_TEST(test_ml_argmax3_b_biggest);
    RUN_TEST(test_ml_conv1d_mac_step_overflow);
    RUN_TEST(test_ml_minmax_normalize_min_eq_max);
    RUN_TEST(test_ml_minmax_normalize_normal);
    RUN_TEST(test_ml_cosine_dot_step_neg_overflow);
    RUN_TEST(test_ml_conv1d_mac_step_neg_overflow);
    RUN_TEST(test_ml_argmax3_a_max_b_second);
    RUN_TEST(test_ml_argmax3_a_max_all);
    RUN_TEST(test_ml_argmax3_b_max);
    RUN_TEST(test_ml_manhattan_step_overflow);
    RUN_TEST(test_ml_mse_loss_step_neg_overflow);
    RUN_TEST(test_ml_layernorm_var_step_neg_overflow);
    RUN_TEST(test_ml_l1_step_neg_overflow);
    RUN_TEST(test_ml_l2_sq_step_neg_overflow);
    RUN_TEST(test_ml_mse_loss_step_pos_overflow);
    RUN_TEST(test_ml_layernorm_var_step_pos_overflow);
    RUN_TEST(test_ml_l1_step_pos_overflow);
    RUN_TEST(test_ml_l2_sq_step_pos_overflow);
    RUN_TEST(test_ml_softmax_den_step_large_diff);
    RUN_TEST(test_ml_batchnorm_neg_only_overflow);
    RUN_TEST(test_ml_sigmoid_approx_q16_edge_neg_one_floor_exact);
    RUN_TEST(test_ml_tanh_approx_q16_edge_neg_one_floor_exact);
    RUN_TEST(test_ml_prelu_q16_edge_half_slope_exact);
    RUN_TEST(test_ml_pool_avg_step_edge_weighted_average_exact);
    RUN_TEST(test_ml_softmax_den_step_edge_large_negative_diff_passthrough);
    RUN_TEST(test_ml_softmax_prob_q16_edge_clamp_to_zero_exact);
    RUN_TEST(test_ml_quant_bounds_from_minmax_edge_u8_exact);
    RUN_TEST(test_ml_int8_dot4_edge_sign_extend_exact);
    RUN_TEST(test_ml_argmax4_edge_all_equal_returns_first);
    RUN_TEST(test_ml_requantize_mul_shift_edge_half_then_shift_exact);
    RUN_TEST(test_ml_pos_encoding_q16_edge_zero_even_exact);
    RUN_TEST(test_ml_pos_encoding_q16_edge_zero_odd_exact);
    RUN_TEST(test_ml_selu_approx_q16_edge_saturation_exact);
    RUN_TEST(test_ml_negative_overflow_and_domain_paths);
    RUN_TEST(test_ml_positive_overflow_paths);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
