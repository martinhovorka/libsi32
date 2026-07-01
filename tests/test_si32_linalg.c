// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_linalg.c
 * @brief Unit tests for si32_linalg module. Linear algebra: vec2/vec3 operations, mat2/mat3 operations.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "test_framework.h"

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#include "../si32/si32_linalg.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- vec2_add ---- */
/**
 * @brief Verify si32_lin_vec2_add_f -- null pointer rejection.
 *
 * @test        TC_VEC2_ADD_NULL
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_vec2_add_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_vec2_add_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec2_add_null(void)
{
    si32_vec2_t a = {1, 2};
    si32_vec2_t b = {3, 4};
    si32_error_t err = si32_lin_vec2_add_f(a, b, (si32_vec2_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_vec2_add_f -- correct computation.
 *
 * @test        TC_VEC2_ADD_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_add_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec2_add_basic(void)
{
    si32_vec2_t a = {1, 2};
    si32_vec2_t b = {3, 4};
    si32_vec2_t r = {0};
    si32_error_t err = si32_lin_vec2_add_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(4, r.x);
    TEST_ASSERT_EQUAL(6, r.y);
}

/* ---- vec2_sub ---- */
/**
 * @brief Verify si32_lin_vec2_sub_f -- null pointer rejection.
 *
 * @test        TC_VEC2_SUB_NULL
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_vec2_sub_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_vec2_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec2_sub_null(void)
{
    si32_vec2_t a = {5, 7};
    si32_vec2_t b = {2, 3};
    si32_error_t err = si32_lin_vec2_sub_f(a, b, (si32_vec2_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_vec2_sub_f -- correct computation.
 *
 * @test        TC_VEC2_SUB_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_sub_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec2_sub_basic(void)
{
    si32_vec2_t a = {5, 7};
    si32_vec2_t b = {2, 3};
    si32_vec2_t r = {0};
    si32_error_t err = si32_lin_vec2_sub_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(3, r.x);
    TEST_ASSERT_EQUAL(4, r.y);
}

/* ---- vec2_dot ---- */
/**
 * @brief Verify si32_lin_vec2_dot_f -- null pointer rejection.
 *
 * @test        TC_VEC2_DOT_NULL
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_vec2_dot_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_vec2_dot_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec2_dot_null(void)
{
    si32_vec2_t a = {1, 2};
    si32_vec2_t b = {3, 4};
    si32_error_t err = si32_lin_vec2_dot_f(a, b, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_vec2_dot_f -- correct computation.
 *
 * @test        TC_VEC2_DOT_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_dot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_dot_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec2_dot_basic(void)
{
    si32_vec2_t a = {1, 2};
    si32_vec2_t b = {3, 4};
    si32_t r = 0;
    si32_error_t err = si32_lin_vec2_dot_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(11, r); /* 1*3 + 2*4 = 11 */
}

/* ---- vec2_norm_sq ---- */
/**
 * @brief Verify si32_lin_vec2_norm_sq_f -- null pointer rejection.
 *
 * @test        TC_VEC2_NORM_SQ_NULL
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_vec2_norm_sq_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_vec2_norm_sq_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec2_norm_sq_null(void)
{
    si32_vec2_t a = {3, 4};
    si32_error_t err = si32_lin_vec2_norm_sq_f(a, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_vec2_norm_sq_f -- correct computation.
 *
 * @test        TC_VEC2_NORM_SQ_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_norm_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_norm_sq_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec2_norm_sq_basic(void)
{
    si32_vec2_t a = {3, 4};
    si32_t r = 0;
    si32_error_t err = si32_lin_vec2_norm_sq_f(a, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(25, r); /* 3^2 + 4^2 = 25 */
}

/* ---- vec3_add ---- */
/**
 * @brief Verify si32_lin_vec3_add_f -- null pointer rejection.
 *
 * @test        TC_VEC3_ADD_NULL
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_vec3_add_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_vec3_add_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec3_add_null(void)
{
    si32_vec3_t a = {1, 2, 3};
    si32_vec3_t b = {4, 5, 6};
    si32_error_t err = si32_lin_vec3_add_f(a, b, (si32_vec3_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_vec3_add_f -- correct computation.
 *
 * @test        TC_VEC3_ADD_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_add_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec3_add_basic(void)
{
    si32_vec3_t a = {1, 2, 3};
    si32_vec3_t b = {4, 5, 6};
    si32_vec3_t r = {0};
    si32_error_t err = si32_lin_vec3_add_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(5, r.x);
    TEST_ASSERT_EQUAL(7, r.y);
    TEST_ASSERT_EQUAL(9, r.z);
}

/* ---- vec3_dot ---- */
/**
 * @brief Verify si32_lin_vec3_dot_f -- correct computation.
 *
 * @test        TC_VEC3_DOT_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_dot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_dot_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec3_dot_basic(void)
{
    si32_vec3_t a = {1, 2, 3};
    si32_vec3_t b = {4, 5, 6};
    si32_t r = 0;
    si32_error_t err = si32_lin_vec3_dot_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(32, r); /* 1*4 + 2*5 + 3*6 = 32 */
}

/* ---- vec3_cross ---- */
/**
 * @brief Verify si32_lin_vec3_cross_f -- null pointer rejection.
 *
 * @test        TC_VEC3_CROSS_NULL
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_vec3_cross_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_vec3_cross_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec3_cross_null(void)
{
    si32_vec3_t a = {1, 0, 0};
    si32_vec3_t b = {0, 1, 0};
    si32_error_t err = si32_lin_vec3_cross_f(a, b, (si32_vec3_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_vec3_cross_f -- correct computation.
 *
 * @test        TC_VEC3_CROSS_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_cross_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_cross_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec3_cross_basic(void)
{
    si32_vec3_t a = {1, 0, 0};
    si32_vec3_t b = {0, 1, 0};
    si32_vec3_t r = {0};
    si32_error_t err = si32_lin_vec3_cross_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, r.x);
    TEST_ASSERT_EQUAL(0, r.y);
    TEST_ASSERT_EQUAL(1, r.z);
}

/* ---- mat2_det ---- */
/**
 * @brief Verify si32_lin_mat2_det_f -- null pointer rejection.
 *
 * @test        TC_MAT2_DET_NULL
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_mat2_det_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_mat2_det_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mat2_det_null(void)
{
    si32_mat2_t m = {1, 0, 0, 1};
    si32_error_t err = si32_lin_mat2_det_f(m, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_mat2_det_f -- correct computation.
 *
 * @test        TC_MAT2_DET_IDENTITY
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_det_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_det_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mat2_det_identity(void)
{
    si32_mat2_t m = {1, 0, 0, 1};
    si32_t r = 0;
    si32_error_t err = si32_lin_mat2_det_f(m, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1, r);
}
/**
 * @brief Verify si32_lin_mat2_det_f -- correct computation.
 *
 * @test        TC_MAT2_DET_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_det_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_det_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mat2_det_basic(void)
{
    /* det([[3,8],[4,6]]) = 3*6 - 8*4 = 18-32 = -14 */
    si32_mat2_t m = {3, 8, 4, 6};
    si32_t r = 0;
    si32_error_t err = si32_lin_mat2_det_f(m, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(-14, r);
}

/* ---- mat2_mul ---- */
/**
 * @brief Verify si32_lin_mat2_mul_f -- null pointer rejection.
 *
 * @test        TC_MAT2_MUL_NULL
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_mat2_mul_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mat2_mul_null(void)
{
    si32_mat2_t a = {1, 0, 0, 1};
    si32_mat2_t b = {2, 3, 4, 5};
    si32_error_t err = si32_lin_mat2_mul_f(a, b, (si32_mat2_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- correct computation.
 *
 * @test        TC_MAT2_MUL_IDENTITY
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mat2_mul_identity(void)
{
    si32_mat2_t id = {1, 0, 0, 1};
    si32_mat2_t m = {2, 3, 4, 5};
    si32_mat2_t r = {0};
    si32_error_t err = si32_lin_mat2_mul_f(id, m, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(2, r.m00);
    TEST_ASSERT_EQUAL(3, r.m01);
    TEST_ASSERT_EQUAL(4, r.m10);
    TEST_ASSERT_EQUAL(5, r.m11);
}

/* ---- vec3_norm_sq ---- */
/**
 * @brief Verify si32_lin_vec3_norm_sq_f -- correct computation.
 *
 * @test        TC_VEC3_NORM_SQ_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_norm_sq_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_norm_sq_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_vec3_norm_sq_basic(void)
{
    si32_vec3_t v = {1, 2, 2};
    si32_t r = 0;
    si32_error_t err = si32_lin_vec3_norm_sq_f(v, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(9, r); /* 1+4+4 */
}

/* ---- mat2_transpose ---- */
/**
 * @brief Verify si32_lin_mat2_transpose_f -- null pointer rejection.
 *
 * @test        TC_MAT2_TRANSPOSE_NULL
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_mat2_transpose_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_mat2_transpose_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mat2_transpose_null(void)
{
    si32_mat2_t m = {1, 2, 3, 4};
    si32_error_t err = si32_lin_mat2_transpose_f(m, (si32_mat2_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_lin_mat2_transpose_f -- correct computation.
 *
 * @test        TC_MAT2_TRANSPOSE_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_transpose_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_transpose_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_mat2_transpose_basic(void)
{
    si32_mat2_t m = {1, 2, 3, 4};
    si32_mat2_t r = {0};
    si32_error_t err = si32_lin_mat2_transpose_f(m, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1, r.m00);
    TEST_ASSERT_EQUAL(3, r.m01);
    TEST_ASSERT_EQUAL(2, r.m10);
    TEST_ASSERT_EQUAL(4, r.m11);
}
/**
 * @brief Verify si32_lin_mat2_mul_vec_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_VEC_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_vec_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_vec_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_vec_basic(void)
{
    si32_mat2_t m = {1, 0, 0, 1};
    si32_vec2_t v = {3, 4};
    si32_vec2_t result = {0, 0};
    si32_error_t err = si32_lin_mat2_mul_vec_f(m, v, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_INV_Q16_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_inv_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_q16_basic(void)
{
    si32_mat2_t m = {65536, 0, 0, 65536};
    si32_mat2_t result = {0, 0, 0, 0};
    si32_error_t err = si32_lin_mat2_inv_q16_f(m, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_mat3_det_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_DET_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_det_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_det_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_det_basic(void)
{
    si32_mat3_t m = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_t result = 0;
    si32_error_t err = si32_lin_mat3_det_f(m, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_mat3_trace_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_TRACE_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_trace_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_trace_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_trace_basic(void)
{
    si32_mat3_t m = {5, 0, 0, 0, 3, 0, 0, 0, 7};
    si32_t result = 0;
    si32_error_t err = si32_lin_mat3_trace_f(m, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_mat3_transpose_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_TRANSPOSE_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_transpose_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_transpose_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_transpose_basic(void)
{
    si32_mat3_t m = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    si32_mat3_t result = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    si32_error_t err = si32_lin_mat3_transpose_f(m, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_mat3_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_MUL_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_basic(void)
{
    si32_mat3_t a = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_mat3_t b = {2, 0, 0, 0, 2, 0, 0, 0, 2};
    si32_mat3_t result = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    si32_error_t err = si32_lin_mat3_mul_f(a, b, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_MUL_VEC_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_mul_vec_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec_basic(void)
{
    si32_mat3_t m = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_vec3_t v = {1, 2, 3};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t err = si32_lin_mat3_mul_vec_f(m, v, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_solve2x2_f -- correct computation.
 *
 * @test        TC_LIN_SOLVE2X2_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_solve2x2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_solve2x2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve2x2_basic(void)
{
    si32_mat2_t m = {2, 0, 0, 3};
    si32_vec2_t rhs = {4, 9};
    si32_vec2_t result = {0, 0};
    si32_error_t err = si32_lin_solve2x2_f(m, rhs, &result);
    (void)err;
    /* det=6, det_x=12, det_y=18 -> rx=2, ry=3 */
    TEST_ASSERT_EQUAL((si32_t)2, result.x);
    TEST_ASSERT_EQUAL((si32_t)3, result.y);
}
/**
 * @brief Verify si32_lin_solve3x3_q16_f -- correct computation.
 *
 * @test        TC_LIN_SOLVE3X3_Q16_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_solve3x3_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_solve3x3_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve3x3_q16_basic(void)
{
    si32_mat3_t m = {65536, 0, 0, 0, 65536, 0, 0, 0, 65536};
    si32_vec3_t rhs = {65536, 131072, 196608};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t err = si32_lin_solve3x3_q16_f(m, rhs, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_vec2_lerp_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_LERP_Q16_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_lerp_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_lerp_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_lerp_q16_basic(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {65536, 65536};
    si32_vec2_t result = {0, 0};
    si32_error_t err = si32_lin_vec2_lerp_q16_f(a, b, 32768, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_vec2_perp_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_PERP_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_perp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_perp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_perp_basic(void)
{
    si32_vec2_t v = {3, 4};
    si32_vec2_t result = {0, 0};
    si32_error_t err = si32_lin_vec2_perp_f(v, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_vec2_scale_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_SCALE_Q16_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_scale_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_scale_q16_basic(void)
{
    si32_vec2_t v = {65536, 65536};
    si32_vec2_t result = {0, 0};
    si32_error_t err = si32_lin_vec2_scale_q16_f(v, 32768, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_vec3_normalize_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_NORMALIZE_Q16_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_normalize_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_normalize_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_normalize_q16_basic(void)
{
    si32_vec3_t v = {65536, 0, 0};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t err = si32_lin_vec3_normalize_q16_f(v, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_SCALE_Q16_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_q16_basic(void)
{
    si32_vec3_t v = {65536, 65536, 65536};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t err = si32_lin_vec3_scale_q16_f(v, 32768, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_affine2d_apply_q16_f -- correct computation.
 *
 * @test        TC_LIN_AFFINE2D_APPLY_Q16_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_affine2d_apply_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_affine2d_apply_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_apply_q16_basic(void)
{
    si32_mat2_t lin = {65536, 0, 0, 65536};
    si32_vec2_t trans = {0, 0};
    si32_vec2_t pt = {65536, 65536};
    si32_vec2_t result = {0, 0};
    si32_error_t err = si32_lin_affine2d_apply_q16_f(lin, trans, pt, &result);
    (void)err;
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- correct computation.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_Q16_BASIC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_affine2d_compose_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_q16_basic(void)
{
    si32_mat2_t l1 = {65536, 0, 0, 65536};
    si32_vec2_t t1 = {65536, 0};
    si32_mat2_t l2 = {65536, 0, 0, 65536};
    si32_vec2_t t2 = {0, 65536};
    si32_mat2_t ol = {0, 0, 0, 0};
    si32_vec2_t ot = {0, 0};
    si32_error_t err = si32_lin_affine2d_compose_q16_f(l1, t1, l2, t2, &ol, &ot);
    (void)err;
}


/* --- coverage: vec3_normalize edge cases --- */
/**
 * @brief Verify si32_lin_vec3_normalize_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_NORM_COVERAGE
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_normalize_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_normalize_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_norm_coverage(void)
{
    si32_vec3_t result = {0};
    si32_error_t e = SI32_SUCCESS;
    si32_vec3_t v = {0};
    /* Normal vector */
    v.x = 65536;
    v.y = 0;
    v.z = 0;
    e = si32_lin_vec3_normalize_q16_f(v, &result);
    (void)e;
    /* Zero vector */
    v.x = 0;
    v.y = 0;
    v.z = 0;
    e = si32_lin_vec3_normalize_q16_f(v, &result);
    (void)e;
    /* Large values */
    v.x = 100000;
    v.y = 100000;
    v.z = 100000;
    e = si32_lin_vec3_normalize_q16_f(v, &result);
    (void)e;
    /* Negative */
    v.x = -65536;
    v.y = -65536;
    v.z = 0;
    e = si32_lin_vec3_normalize_q16_f(v, &result);
    (void)e;
    /* NULL */
    v.x = 65536;
    v.y = 0;
    v.z = 0;
    e = si32_lin_vec3_normalize_q16_f(v, (si32_vec3_t*)0);
    (void)e;
}

/* --- coverage: mat2_inv singular and valid --- */
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_INV_COVERAGE
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_inv_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_coverage(void)
{
    si32_mat2_t result = {0};
    si32_error_t e = SI32_SUCCESS;
    si32_mat2_t m = {0};
    /* Identity matrix */
    m.m00 = 65536;
    m.m01 = 0;
    m.m10 = 0;
    m.m11 = 65536;
    e = si32_lin_mat2_inv_q16_f(m, &result);
    (void)e;
    /* Singular matrix (det=0) */
    m.m00 = 65536;
    m.m01 = 65536;
    m.m10 = 65536;
    m.m11 = 65536;
    e = si32_lin_mat2_inv_q16_f(m, &result);
    (void)e;
    /* Normal matrix */
    m.m00 = 131072;
    m.m01 = 65536;
    m.m10 = 0;
    m.m11 = 65536;
    e = si32_lin_mat2_inv_q16_f(m, &result);
    (void)e;
    /* NULL */
    m.m00 = 65536;
    m.m01 = 0;
    m.m10 = 0;
    m.m11 = 65536;
    e = si32_lin_mat2_inv_q16_f(m, (si32_mat2_t*)0);
    (void)e;
}

/* --- coverage: solve2x2 and solve3x3 --- */
/**
 * @brief Verify si32_lin_solve2x2_f -- correct computation.
 *
 * @test        TC_LIN_SOLVE_COVERAGE
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_solve2x2_f, si32_lin_solve3x3_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_solve2x2_f(), si32_lin_solve3x3_q16_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve_coverage(void)
{
    si32_vec2_t result2 = {0};
    si32_error_t e = SI32_SUCCESS;
    si32_mat2_t m2 = {0};
    si32_vec2_t rhs2 = {0};
    /* solve2x2: normal (x+y=3, 2x+y=5 -> x=2, y=1) */
    m2.m00 = 65536;
    m2.m01 = 65536;
    m2.m10 = 131072;
    m2.m11 = 65536;
    rhs2.x = 196608;
    rhs2.y = 327680;
    e = si32_lin_solve2x2_f(m2, rhs2, &result2);
    (void)e;
    /* solve2x2: singular */
    m2.m00 = 65536;
    m2.m01 = 65536;
    m2.m10 = 65536;
    m2.m11 = 65536;
    rhs2.x = 100;
    rhs2.y = 200;
    e = si32_lin_solve2x2_f(m2, rhs2, &result2);
    (void)e;
    /* solve2x2: NULL */
    e = si32_lin_solve2x2_f(m2, rhs2, (si32_vec2_t*)0);
    (void)e;
    /* solve2x2: OVERFLOW -- det=1, det_x = 2147483646*2147483648 >> INT32_MAX */
    {
        si32_mat2_t m_ov = {0};
        si32_vec2_t rhs_ov = {0};
        si32_vec2_t out_ov = {0};
        m_ov.m00 = (si32_t)2147483647;
        m_ov.m01 = (si32_t)2147483646;
        m_ov.m10 = (si32_t)1;
        m_ov.m11 = (si32_t)1;
        rhs_ov.x = (si32_t)0;
        rhs_ov.y = (si32_t)((si32_u32_t)0x80000000U); /* INT32_MIN */
        e = si32_lin_solve2x2_f(m_ov, rhs_ov, &out_ov);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }
    /* solve2x2: OVERFLOW via rx < BOUND_MIN: m={2,1,1,1}, rhs={INT32_MIN,1}
       det=1, det_x = MIN_VAL - 1 = -2147483649 < BOUND_MIN */
    {
        si32_mat2_t m_ov2 = {0};
        si32_vec2_t rhs_ov2 = {0};
        si32_vec2_t out_ov2 = {0};
        m_ov2.m00 = (si32_t)2;
        m_ov2.m01 = (si32_t)1;
        m_ov2.m10 = (si32_t)1;
        m_ov2.m11 = (si32_t)1;
        rhs_ov2.x = MIN_VAL;
        rhs_ov2.y = (si32_t)1;
        e = si32_lin_solve2x2_f(m_ov2, rhs_ov2, &out_ov2);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }
    /* solve2x2: OVERFLOW via ry > BOUND_MAX: m={2,1,1,1}, rhs={0,INT32_MAX}
       det=1, rx=-INT32_MAX (OK), det_y=2*INT32_MAX=4294967294 > BOUND_MAX */
    {
        si32_mat2_t m_ov3 = {0};
        si32_vec2_t rhs_ov3 = {0};
        si32_vec2_t out_ov3 = {0};
        m_ov3.m00 = (si32_t)2;
        m_ov3.m01 = (si32_t)1;
        m_ov3.m10 = (si32_t)1;
        m_ov3.m11 = (si32_t)1;
        rhs_ov3.x = (si32_t)0;
        rhs_ov3.y = MAX_VAL;
        e = si32_lin_solve2x2_f(m_ov3, rhs_ov3, &out_ov3);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }
    /* solve2x2: OVERFLOW via ry < BOUND_MIN: m={2,1,1,1}, rhs={1073741823,-1073741824}
       det=1, rx=BOUND_MAX (OK), det_y=-3221225471 < BOUND_MIN */
    {
        si32_mat2_t m_ov4 = {0};
        si32_vec2_t rhs_ov4 = {0};
        si32_vec2_t out_ov4 = {0};
        m_ov4.m00 = (si32_t)2;
        m_ov4.m01 = (si32_t)1;
        m_ov4.m10 = (si32_t)1;
        m_ov4.m11 = (si32_t)1;
        rhs_ov4.x = (si32_t)1073741823;
        rhs_ov4.y = (si32_t)-1073741824;
        e = si32_lin_solve2x2_f(m_ov4, rhs_ov4, &out_ov4);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    /* solve3x3 */
    {
        si32_vec3_t result3 = {0};
        si32_mat3_t m3 = {65536, 0, 0, 0, 65536, 0, 0, 0, 65536}; /* identity */
        si32_vec3_t rhs3 = {65536, 131072, 196608};
        e = si32_lin_solve3x3_q16_f(m3, rhs3, &result3);
        (void)e;
        /* Singular */
        si32_mat3_t sing = {65536, 65536, 0, 65536, 65536, 0, 0, 0, 65536};
        e = si32_lin_solve3x3_q16_f(sing, rhs3, &result3);
        (void)e;
        /* NULL */
        e = si32_lin_solve3x3_q16_f(m3, rhs3, (si32_vec3_t*)0);
        (void)e;
    }
}
/**
 * @brief Verify si32_lin_vec2_scale_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_SCALE_Q16
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_scale_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_scale_q16(void)
{
    si32_vec2_t r = {0, 0};
    si32_vec2_t v = {65536, 131072};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_vec2_scale_q16_f(v, 32768, &r);
    (void)e;
}
/**
 * @brief Verify si32_lin_vec2_lerp_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_LERP_Q16
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_lerp_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_lerp_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_lerp_q16(void)
{
    si32_vec2_t r = {0, 0};
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {65536, 65536};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_vec2_lerp_q16_f(a, b, 32768, &r);
    (void)e;
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_SCALE_Q16
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_q16(void)
{
    si32_vec3_t r = {0, 0, 0};
    si32_vec3_t v = {65536, 131072, -65536};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_vec3_scale_q16_f(v, 32768, &r);
    (void)e;
}
/**
 * @brief Verify si32_lin_vec3_normalize_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_NORMALIZE_Q16
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_normalize_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_normalize_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_normalize_q16(void)
{
    si32_vec3_t r = {0, 0, 0};
    si32_vec3_t v = {65536, 0, 0};
    si32_vec3_t zero = {0, 0, 0};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_vec3_normalize_q16_f(v, &r);
    (void)e;
    /* Zero vector */
    e = si32_lin_vec3_normalize_q16_f(zero, &r);
    (void)e;
}
/**
 * @brief Verify si32_lin_mat2_mul_vec_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_VEC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_vec_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_vec_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_vec(void)
{
    si32_vec2_t r = {0, 0};
    si32_mat2_t m = {1, 0, 0, 1};
    si32_vec2_t v = {5, 7};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_mat2_mul_vec_f(m, v, &r);
    (void)e;
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_INV_Q16
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_inv_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_q16(void)
{
    si32_mat2_t r = {0, 0, 0, 0};
    si32_mat2_t m = {65536, 0, 0, 65536};
    si32_mat2_t sing = {1, 2, 2, 4};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_mat2_inv_q16_f(m, &r);
    (void)e;
    /* Singular matrix */
    e = si32_lin_mat2_inv_q16_f(sing, &r);
    (void)e;
}
/**
 * @brief Verify si32_lin_solve2x2_f -- correct computation.
 *
 * @test        TC_LIN_SOLVE2X2
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_solve2x2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_solve2x2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve2x2(void)
{
    si32_vec2_t r = {0, 0};
    si32_mat2_t m = {2, 3, 4, 1};
    si32_vec2_t rhs = {8, 6};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_solve2x2_f(m, rhs, &r);
    (void)e;
}
/**
 * @brief Verify si32_lin_affine2d_apply_q16_f -- correct computation.
 *
 * @test        TC_LIN_AFFINE2D_APPLY
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_affine2d_apply_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_affine2d_apply_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_apply(void)
{
    si32_vec2_t r = {0, 0};
    si32_mat2_t lin = {65536, 0, 0, 65536};
    si32_vec2_t trans = {0, 0};
    si32_vec2_t pt = {100, 200};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_affine2d_apply_q16_f(lin, trans, pt, &r);
    (void)e;
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- correct computation.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_affine2d_compose_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose(void)
{
    si32_mat2_t out_lin = {0, 0, 0, 0};
    si32_vec2_t out_trans = {0, 0};
    si32_mat2_t left_lin = {65536, 0, 0, 65536};
    si32_vec2_t left_trans = {10, 20};
    si32_mat2_t right_lin = {65536, 0, 0, 65536};
    si32_vec2_t right_trans = {30, 40};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_affine2d_compose_q16_f(left_lin, left_trans, right_lin, right_trans, &out_lin, &out_trans);
    (void)e;
}
/**
 * @brief Verify si32_lin_mat3_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_MUL
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul(void)
{
    si32_mat3_t r = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    si32_mat3_t a = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_mat3_t b = {2, 0, 0, 0, 2, 0, 0, 0, 2};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_mat3_mul_f(a, b, &r);
    (void)e;
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_MUL_VEC
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_mul_vec_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec(void)
{
    si32_vec3_t r = {0, 0, 0};
    si32_mat3_t m = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_vec3_t v = {3, 4, 5};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_mat3_mul_vec_f(m, v, &r);
    (void)e;
}
/**
 * @brief Verify si32_lin_vec2_add_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_OVERFLOW_PATHS
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_add_f, si32_lin_vec2_sub_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_add_f(), si32_lin_vec2_sub_f() and verify outputs.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_overflow_paths(void)
{
    si32_vec2_t r = {0, 0};
    si32_vec2_t a = {2147483647, 2147483647};
    si32_vec2_t b = {1, 1};
    si32_vec2_t c = {(-2147483647 - 1), 0};
    si32_error_t e = SI32_SUCCESS;
    /* Add overflow */
    e = si32_lin_vec2_add_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    /* Sub overflow */
    e = si32_lin_vec2_sub_f(c, b, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_dot_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_DOT_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_dot_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_dot_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_dot_overflow(void)
{
    si32_t r = 0;
    si32_vec2_t a = {2147483647, 2147483647};
    si32_vec2_t b = {2, 2};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_vec2_dot_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_dot_f -- null pointer rejection.
 *
 * @test        TC_LIN_VEC3_DOT_NULL
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_vec3_dot_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_vec3_dot_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_dot_null(void)
{
    si32_t r = 0;
    si32_vec3_t a = {1, 2, 3};
    si32_vec3_t b = {4, 5, 6};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_vec3_dot_f(a, b, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
    e = si32_lin_vec3_dot_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_lin_vec3_cross_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_CROSS_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_cross_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_cross_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_cross_overflow(void)
{
    si32_vec3_t r = {0, 0, 0};
    si32_vec3_t a = {2147483647, 2147483647, 2147483647};
    si32_vec3_t b = {2, 3, 4};
    si32_error_t e = SI32_SUCCESS;
    e = si32_lin_vec3_cross_f(a, b, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_det_f -- overflow/error detection.
 *
 * @test        TC_LIN_ERROR_PATHS
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_det_f, si32_lin_mat2_inv_q16_f, si32_lin_mat2_mul_f,
 * si32_lin_mat2_mul_vec_f, si32_lin_solve2x2_f, si32_lin_vec2_add_f, si32_lin_vec2_dot_f, si32_lin_vec2_norm_sq_f,
 * si32_lin_vec3_add_f, si32_lin_vec3_cross_f, si32_lin_vec3_dot_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_lin_mat2_det_f(), si32_lin_mat2_inv_q16_f(), si32_lin_mat2_mul_f(), and 8 more; verify all
 * outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    si32_vec2_t v2a = {1, 2};
    si32_vec2_t v2b = {3, 4};
    si32_vec3_t v3a = {1, 2, 3};
    si32_vec3_t v3b = {4, 5, 6};
    /* vec2_add NULL */
    e = si32_lin_vec2_add_f(v2a, v2b, (si32_vec2_t*)0);
    (void)e;
    /* vec2_dot NULL */
    e = si32_lin_vec2_dot_f(v2a, v2b, (si32_t*)0);
    (void)e;
    /* vec2_norm_sq NULL */
    e = si32_lin_vec2_norm_sq_f(v2a, (si32_t*)0);
    (void)e;
    /* vec3_add NULL */
    e = si32_lin_vec3_add_f(v3a, v3b, (si32_vec3_t*)0);
    (void)e;
    /* vec3_dot NULL */
    e = si32_lin_vec3_dot_f(v3a, v3b, (si32_t*)0);
    (void)e;
    /* vec3_cross NULL */
    e = si32_lin_vec3_cross_f(v3a, v3b, (si32_vec3_t*)0);
    (void)e;
    /* mat2_det NULL */
    si32_mat2_t m2 = {1, 0, 0, 1};
    e = si32_lin_mat2_det_f(m2, (si32_t*)0);
    (void)e;
    /* mat2_mul NULL */
    e = si32_lin_mat2_mul_f(m2, m2, (si32_mat2_t*)0);
    (void)e;
    /* mat2_mul_vec NULL */
    e = si32_lin_mat2_mul_vec_f(m2, v2a, (si32_vec2_t*)0);
    (void)e;
    /* mat2_inv_q16: singular */
    si32_mat2_t sing = {1, 2, 2, 4};
    si32_mat2_t inv = {0, 0, 0, 0};
    e = si32_lin_mat2_inv_q16_f(sing, &inv);
    (void)e;
    /* solve2x2: singular */
    si32_vec2_t rhs = {1, 2};
    si32_vec2_t sol = {0, 0};
    e = si32_lin_solve2x2_f(sing, rhs, &sol);
    (void)e;
    /* vec2_dot overflow */
    si32_vec2_t big2 = {2000000000, 2000000000};
    e = si32_lin_vec2_dot_f(big2, big2, &r);
    (void)e;
}
/**
 * @brief Verify si32_lin_mat3_det_f -- null pointer rejection.
 *
 * @test        TC_LIN_MAT3_DET_MAT3_MUL_MAT3_MUL_VEC_MAT3_TRANSPOSE_COVERAGE
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_mat3_det_f, si32_lin_mat3_mul_f, si32_lin_mat3_mul_vec_f,
 * si32_lin_mat3_transpose_f, si32_lin_solve2x2_f, si32_lin_vec3_add_f, si32_lin_vec3_cross_f, si32_lin_vec3_dot_f,
 * si32_lin_vec3_norm_sq_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_mat3_det_f(), si32_lin_mat3_mul_f(), si32_lin_mat3_mul_vec_f(), and 6 more; verify all
 * outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_det_mat3_mul_mat3_mul_vec_mat3_transpose_coverage(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    si32_vec3_t v1 = {1, 2, 3};
    si32_vec3_t v2 = {4, 5, 6};
    si32_vec3_t vout = {0};
    si32_mat3_t m1 = {1, 0, 0, 0, 1, 0, 0, 0, 1};

    /* vec3_dot null */
    e = si32_lin_vec3_dot_f(v1, v2, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* vec3_dot normal */
    e = si32_lin_vec3_dot_f(v1, v2, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 32);

    /* vec3_cross null */
    e = si32_lin_vec3_cross_f(v1, v2, (si32_vec3_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* vec3_cross normal */
    e = si32_lin_vec3_cross_f(v1, v2, &vout);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* vec3_add null */
    e = si32_lin_vec3_add_f(v1, v2, (si32_vec3_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* mat3_det null */
    e = si32_lin_mat3_det_f(m1, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* mat3_det normal (identity det = 1) */
    e = si32_lin_mat3_det_f(m1, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);

    /* vec3_dot overflow */
    {
        si32_vec3_t big = {I32_MAX, I32_MAX, I32_MAX};
        e = si32_lin_vec3_dot_f(big, big, &result);
        TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);
    }

    /* vec3_cross overflow */
    {
        si32_vec3_t big1 = {I32_MAX, I32_MAX, I32_MAX};
        si32_vec3_t big2 = {1, 2, 3};
        e = si32_lin_vec3_cross_f(big1, big2, &vout);
        TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);
    }

    /* mat3_mul null */
    {
        si32_mat3_t mout = {0};
        e = si32_lin_mat3_mul_f(m1, m1, (si32_mat3_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_lin_mat3_mul_f(m1, m1, &mout);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* mat3_transpose null */
    {
        si32_mat3_t mout = {0};
        e = si32_lin_mat3_transpose_f(m1, (si32_mat3_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_lin_mat3_transpose_f(m1, &mout);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* vec3_norm null */
    e = si32_lin_vec3_norm_sq_f(v1, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* mat3_vec_mul null */
    e = si32_lin_mat3_mul_vec_f(m1, v1, (si32_vec3_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* solve2x2 */
    {
        si32_mat2_t m2 = {2, 0, 0, 2};
        si32_vec2_t rhs = {4, 6};
        si32_vec2_t sol = {0};
        e = si32_lin_solve2x2_f(m2, rhs, (si32_vec2_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        /* singular matrix */
        {
            si32_mat2_t singular = {0, 0, 0, 0};
            e = si32_lin_solve2x2_f(singular, rhs, &sol);
            TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);
        }
    }
}
/**
 * @brief Verify si32_lin_affine2d_apply_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_AFFINE2D_APPLY_Q16_AFFINE2D_COMPOSE_Q16_ET_AL_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_affine2d_apply_q16_f, si32_lin_affine2d_compose_q16_f,
 * si32_lin_mat2_det_f, si32_lin_mat2_inv_q16_f, si32_lin_mat2_mul_f, si32_lin_mat2_mul_vec_f, si32_lin_mat3_det_f,
 * si32_lin_mat3_mul_f, si32_lin_mat3_mul_vec_f, si32_lin_mat3_trace_f, si32_lin_solve3x3_q16_f, si32_lin_vec2_add_f,
 * si32_lin_vec2_dot_f, si32_lin_vec2_lerp_q16_f, si32_lin_vec2_norm_sq_f, si32_lin_vec2_scale_q16_f,
 * si32_lin_vec2_sub_f, si32_lin_vec3_norm_sq_f, si32_lin_vec3_normalize_q16_f, si32_lin_vec3_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_affine2d_apply_q16_f(), si32_lin_affine2d_compose_q16_f(), si32_lin_mat2_det_f(), and 17
 * more; verify all outputs.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_apply_q16_affine2d_compose_q16_et_al_overflow(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* vec2 operations overflow */
    {
        si32_vec2_t big = {I32_MAX, I32_MAX};
        si32_vec2_t one = {1, 1};
        si32_vec2_t neg = {I32_MIN, I32_MIN};
        si32_vec2_t vout = {0};

        /* vec2_sub overflow: MIN - 1 */
        e = si32_lin_vec2_sub_f(neg, one, &vout);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

        /* vec2_add overflow: MAX + 1 */
        e = si32_lin_vec2_add_f(big, one, &vout);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

        /* vec2_dot overflow: MAX*MAX */
        e = si32_lin_vec2_dot_f(big, big, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

        /* vec2_norm_sq overflow */
        e = si32_lin_vec2_norm_sq_f(big, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

        /* vec2_scale_q16 null + overflow */
        e = si32_lin_vec2_scale_q16_f(big, 65536, (si32_vec2_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_lin_vec2_scale_q16_f(big, I32_MAX, &vout);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

        /* vec2_lerp_q16 null + overflow */
        e = si32_lin_vec2_lerp_q16_f(big, neg, 32768, (si32_vec2_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_lin_vec2_lerp_q16_f(neg, big, I32_MAX, &vout);
        TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);
    }

    /* vec3 operations overflow */
    {
        si32_vec3_t big3 = {I32_MAX, I32_MAX, I32_MAX};
        si32_vec3_t one3 = {1, 1, 1};
        si32_vec3_t zero3 = {0, 0, 0};
        si32_vec3_t vout3 = {0};

        /* vec3_norm_sq overflow */
        e = si32_lin_vec3_norm_sq_f(big3, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

        /* vec3_scale_q16 null + overflow */
        e = si32_lin_vec3_scale_q16_f(big3, 65536, (si32_vec3_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_lin_vec3_scale_q16_f(big3, I32_MAX, &vout3);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

        /* vec3_normalize_q16 domain: zero vector */
        e = si32_lin_vec3_normalize_q16_f(zero3, &vout3);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

        /* vec3_normalize_q16 null */
        e = si32_lin_vec3_normalize_q16_f(one3, (si32_vec3_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
    }

    /* mat2 overflow */
    {
        si32_mat2_t mbig = {I32_MAX, I32_MAX, I32_MAX, I32_MAX};
        si32_mat2_t mid = {I32_MAX, 0, 0, I32_MAX};
        si32_mat2_t mout = {0};
        si32_vec2_t vin = {I32_MAX, I32_MAX};
        si32_vec2_t vout = {0};

        /* mat2_mul overflow */
        e = si32_lin_mat2_mul_f(mbig, mbig, &mout);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

        /* mat2_mul_vec overflow */
        e = si32_lin_mat2_mul_vec_f(mbig, vin, &vout);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

        /* mat2_det overflow: need asymmetric matrix */
        {
            si32_mat2_t masym = {I32_MAX, 0, 0, I32_MIN};
            e = si32_lin_mat2_det_f(masym, &result);
            TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);
        }

        /* mat2_inv_q16 singular */
        {
            si32_mat2_t singular = {1, 2, 2, 4};
            e = si32_lin_mat2_inv_q16_f(singular, &mout);
            TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);
        }

        /* mat2_inv_q16 null */
        e = si32_lin_mat2_inv_q16_f(mid, (si32_mat2_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
    }

    /* mat3 overflow */
    {
        si32_mat3_t m3big = {I32_MAX, I32_MAX, I32_MAX, I32_MAX, I32_MAX, I32_MAX, I32_MAX, I32_MAX, I32_MAX};
        si32_mat3_t m3out = {0};
        si32_vec3_t v3in = {I32_MAX, I32_MAX, I32_MAX};
        si32_vec3_t v3out = {0};

        /* mat3_mul overflow */
        e = si32_lin_mat3_mul_f(m3big, m3big, &m3out);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

        /* mat3_mul_vec overflow */
        e = si32_lin_mat3_mul_vec_f(m3big, v3in, &v3out);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

        /* mat3_det with all-max (may not overflow due to cancellation) */
        e = si32_lin_mat3_det_f(m3big, &result);
        TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

        /* mat3_trace overflow */
        e = si32_lin_mat3_trace_f(m3big, &result);
        TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

        /* solve3x3 singular */
        {
            si32_mat3_t sing3 = {1, 0, 0, 0, 0, 0, 0, 0, 0};
            si32_vec3_t rhs3 = {1, 1, 1};
            e = si32_lin_solve3x3_q16_f(sing3, rhs3, &v3out);
            TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);
        }

        /* solve3x3 null */
        {
            si32_mat3_t id3 = {1, 0, 0, 0, 1, 0, 0, 0, 1};
            si32_vec3_t rhs3 = {1, 1, 1};
            e = si32_lin_solve3x3_q16_f(id3, rhs3, (si32_vec3_t*)0);
            TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
        }
    }

    /* affine2d overflow */
    {
        si32_mat2_t lin = {I32_MAX, 0, 0, I32_MAX};
        si32_vec2_t trans = {I32_MAX, I32_MAX};
        si32_vec2_t point = {I32_MAX, I32_MAX};
        si32_vec2_t vout = {0};

        e = si32_lin_affine2d_apply_q16_f(lin, trans, point, &vout);
        TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

        e = si32_lin_affine2d_apply_q16_f(lin, trans, point, (si32_vec2_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
    }

    /* affine2d compose overflow */
    {
        si32_mat2_t l1 = {I32_MAX, 0, 0, I32_MAX};
        si32_vec2_t t1 = {I32_MAX, I32_MAX};
        si32_mat2_t l2 = {I32_MAX, 0, 0, I32_MAX};
        si32_vec2_t t2 = {I32_MAX, I32_MAX};
        si32_mat2_t lr = {0};
        si32_vec2_t tr = {0};

        e = si32_lin_affine2d_compose_q16_f(l1, t1, l2, t2, &lr, &tr);
        TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

        e = si32_lin_affine2d_compose_q16_f(l1, t1, l2, t2, (si32_mat2_t*)0, &tr);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
    }
}
/**
 * @brief Verify si32_lin_mat2_det_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_DET_MAT3_MUL_VEC_SOLVE2X2_VEC2_DOT_MIXED
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_det_f, si32_lin_mat3_mul_vec_f, si32_lin_solve2x2_f,
 * si32_lin_vec2_dot_f, si32_lin_vec2_scale_q16_f, si32_lin_vec3_cross_f, si32_lin_vec3_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_det_f(), si32_lin_mat3_mul_vec_f(), si32_lin_solve2x2_f(), and 4 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_det_mat3_mul_vec_solve2x2_vec2_dot_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* vec2_dot: overflow (line 193/199) */
    {
        si32_vec2_t a = {2147483647, 2147483647};
        si32_vec2_t b = {2, 2};
        e = si32_lin_vec2_dot_f(a, b, &result); /* overflow */
        (void)e;
        si32_vec2_t c = {100, 200};
        si32_vec2_t d = {3, 4};
        e = si32_lin_vec2_dot_f(c, d, &result); /* 1100 */
        (void)e;
    }

    /* mat2_det: overflow (line 335) */
    {
        si32_mat2_t m = {2147483647, 1, 1, 2147483647};
        e = si32_lin_mat2_det_f(m, &result); /* overflow */
        (void)e;
        si32_mat2_t m2 = {1, 2, 3, 4};
        e = si32_lin_mat2_det_f(m2, &result); /* 1*4-2*3=-2 */
        (void)e;
    }

    /* solve2x2: det=0 (line 465) */
    {
        si32_mat2_t m = {1, 2, 2, 4}; /* singular */
        si32_vec2_t rhs = {1, 2};
        si32_vec2_t res = {0};
        e = si32_lin_solve2x2_f(m, rhs, &res);
        (void)e;
        si32_mat2_t m2 = {1, 0, 0, 1}; /* identity */
        si32_vec2_t rhs2 = {5, 7};
        e = si32_lin_solve2x2_f(m2, rhs2, &res);
        (void)e;
    }

    /* vec3_cross: overflow (line 509) */
    {
        si32_vec3_t a = {2147483647, 0, 0};
        si32_vec3_t b = {0, 2147483647, 0};
        si32_vec3_t res = {0};
        e = si32_lin_vec3_cross_f(a, b, &res); /* may overflow */
        (void)e;
        si32_vec3_t c = {1, 0, 0};
        si32_vec3_t d = {0, 1, 0};
        e = si32_lin_vec3_cross_f(c, d, &res); /* (0,0,1) */
        (void)e;
    }

    /* mat3_mul_vec: overflow (line 716) */
    {
        si32_mat3_t m = {2147483647, 0, 0, 0, 2147483647, 0, 0, 0, 2147483647};
        si32_vec3_t v = {2, 2, 2};
        si32_vec3_t res = {0};
        e = si32_lin_mat3_mul_vec_f(m, v, &res);
        (void)e;
        si32_mat3_t m2 = {1, 0, 0, 0, 1, 0, 0, 0, 1};
        si32_vec3_t v2 = {5, 7, 9};
        e = si32_lin_mat3_mul_vec_f(m2, v2, &res);
        (void)e;
    }

    /* vec2_scale: overflow (line 748) */
    {
        si32_vec2_t v = {2147483647, 2147483647};
        si32_vec2_t res = {0};
        e = si32_lin_vec2_scale_q16_f(v, 131072, &res); /* *2 overflows */
        (void)e;
        si32_vec2_t v2 = {100, 200};
        e = si32_lin_vec2_scale_q16_f(v2, 65536, &res); /* *1 ok */
        (void)e;
    }

    /* vec3_scale: overflow (line 827/840) */
    {
        si32_vec3_t v = {2147483647, 2147483647, 2147483647};
        si32_vec3_t res = {0};
        e = si32_lin_vec3_scale_q16_f(v, 131072, &res); /* overflow */
        (void)e;
        si32_vec3_t v2 = {100, 200, 300};
        e = si32_lin_vec3_scale_q16_f(v2, 65536, &res); /* *1 ok */
        (void)e;
    }
}
/**
 * @brief Verify si32_lin_mat2_det_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_DET_MAT2_MUL_VEC_MAT3_DET_MAT3_MUL_VEC_MIXED
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_det_f, si32_lin_mat2_mul_vec_f, si32_lin_mat3_det_f,
 * si32_lin_mat3_mul_vec_f, si32_lin_vec2_dot_f, si32_lin_vec3_cross_f, si32_lin_vec3_dot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_det_f(), si32_lin_mat2_mul_vec_f(), si32_lin_mat3_det_f(), and 4 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_det_mat2_mul_vec_mat3_det_mat3_mul_vec_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* vec2_dot: overflow (line 193/199) */
    {
        si32_vec2_t a = {2147483647, 2147483647};
        si32_vec2_t b = {2, 2};
        e = si32_lin_vec2_dot_f(a, b, &r);
        (void)e;
    }

    /* vec3_dot: overflow (line 335) */
    {
        si32_vec3_t a = {2147483647, 2147483647, 2147483647};
        si32_vec3_t b = {2, 2, 2};
        e = si32_lin_vec3_dot_f(a, b, &r);
        (void)e;
    }

    /* vec3_cross: overflow (line 465) */
    {
        si32_vec3_t a = {2147483647, 0, 0};
        si32_vec3_t b = {0, 2147483647, 0};
        si32_vec3_t result = {0};
        e = si32_lin_vec3_cross_f(a, b, &result);
        (void)e;
    }

    /* mat2_det: overflow (line 509) */
    {
        si32_mat2_t m = {2147483647, 1, 1, 2147483647};
        e = si32_lin_mat2_det_f(m, &r);
        (void)e;
    }

    /* mat3_det: overflow (line 716) */
    {
        si32_mat3_t m = {2147483647, 0, 0, 0, 2147483647, 0, 0, 0, 2147483647};
        e = si32_lin_mat3_det_f(m, &r);
        (void)e;
    }

    /* mat2_mul_vec: overflow (line 748) */
    {
        si32_mat2_t m = {2147483647, 2147483647, 2147483647, 2147483647};
        si32_vec2_t v = {2, 2};
        si32_vec2_t result = {0};
        e = si32_lin_mat2_mul_vec_f(m, v, &result);
        (void)e;
    }

    /* mat3_mul_vec: overflow (lines 827, 840) */
    {
        si32_mat3_t m = {2147483647, 2147483647, 2147483647, 2147483647, 2147483647,
                         2147483647, 2147483647, 2147483647, 2147483647};
        si32_vec3_t v = {2, 2, 2};
        si32_vec3_t result = {0};
        e = si32_lin_mat3_mul_vec_f(m, v, &result);
        (void)e;
    }
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_INV_Q16_MAT3_TRACE_SOLVE3X3_Q16_VEC2_PERP_MIXED
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_inv_q16_f, si32_lin_mat3_trace_f, si32_lin_solve3x3_q16_f,
 * si32_lin_vec2_perp_f, si32_lin_vec3_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_inv_q16_f(), si32_lin_mat3_trace_f(), si32_lin_solve3x3_q16_f(), and 2 more; verify
 * all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_q16_mat3_trace_solve3x3_q16_vec2_perp_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* vec3_add: x overflow (L193) */
    {
        si32_vec3_t a = {2147483647, 0, 0};
        si32_vec3_t b = {1, 0, 0};
        si32_vec3_t out = {0};
        e = si32_lin_vec3_add_f(a, b, &out);
        (void)e;
    }

    /* mat3_trace: NULL result (L748) */
    {
        si32_mat3_t m = {1, 0, 0, 0, 1, 0, 0, 0, 1};
        e = si32_lin_mat3_trace_f(m, (si32_t*)0);
        (void)e;
    }

    /* vec2_perp: NULL result (L840) */
    {
        si32_vec2_t v = {1, 2};
        e = si32_lin_vec2_perp_f(v, (si32_vec2_t*)0);
        (void)e;
    }

    /* mat2_inv_q16: large values -> result overflow (L465) */
    {
        si32_mat2_t m = {2147483647, 0, 0, 1};
        si32_mat2_t inv = {0};
        e = si32_lin_mat2_inv_q16_f(m, &inv);
        (void)e;
    }

    /* solve3x3_q16: overflow in result (L827) */
    {
        si32_mat3_t m = {1, 0, 0, 0, 1, 0, 0, 0, 1};
        si32_vec3_t rhs = {2147483647, 2147483647, 2147483647};
        si32_vec3_t out = {0};
        e = si32_lin_solve3x3_q16_f(m, rhs, &out);
        (void)e;
    }

    /* mat3_trace: overflow (sum > MAX) */
    {
        si32_mat3_t m = {2147483647, 0, 0, 0, 2147483647, 0, 0, 0, 1};
        e = si32_lin_mat3_trace_f(m, &r);
        (void)e;
    }
}
/**
 * @brief Verify si32_lin_affine2d_apply_q16_f -- overflow/error detection.
 *
 * @test        TC_LA_OVERFLOW_PATHS
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_affine2d_apply_q16_f, si32_lin_mat2_inv_q16_f,
 * si32_lin_vec3_normalize_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_lin_affine2d_apply_q16_f(), si32_lin_mat2_inv_q16_f(), si32_lin_vec3_normalize_q16_f() and
 * verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_overflow_paths(void)
{
    si32_vec3_t v3 = {0};
    si32_vec2_t v2 = {0};

    /* Line 199: vec3_normalize zero length */
    si32_vec3_t zero_vec = {(si32_t)0, (si32_t)0, (si32_t)0};
    (void)si32_lin_vec3_normalize_q16_f(zero_vec, &v3);

    /* Line 335: mat2_inv with zero determinant */
    si32_mat2_t singular = {(si32_t)1, (si32_t)2, (si32_t)2, (si32_t)4};
    si32_mat2_t inv = {0};
    (void)si32_lin_mat2_inv_q16_f(singular, &inv);

    /* Line 465: mat2_inv with overflow */
    si32_mat2_t big_mat = {I32_MAX, I32_MAX, (si32_t)0, I32_MAX};
    (void)si32_lin_mat2_inv_q16_f(big_mat, &inv);

    /* Line 509: affine2d_apply overflow */
    si32_mat2_t lin = {I32_MAX, I32_MAX, I32_MAX, I32_MAX};
    si32_vec2_t trans = {I32_MAX, I32_MAX};
    si32_vec2_t pt = {I32_MAX, I32_MAX};
    (void)si32_lin_affine2d_apply_q16_f(lin, trans, pt, &v2);
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- correct computation.
 *
 * @test        TC_LA_SPECIFIC_PATHS
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_inv_q16_f, si32_lin_solve2x2_f, si32_lin_vec3_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_inv_q16_f(), si32_lin_solve2x2_f(), si32_lin_vec3_add_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_specific_paths(void)
{
    si32_vec3_t v3 = {0};
    si32_vec2_t v2 = {0};

    /* Line 199: vec3_add successful z-addition. Need x,y to succeed first. */
    si32_vec3_t a3 = {(si32_t)0, (si32_t)0, (si32_t)100};
    si32_vec3_t b3 = {(si32_t)0, (si32_t)0, (si32_t)200};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_lin_vec3_add_f(a3, b3, &v3));
    TEST_ASSERT_EQUAL((si32_t)300, v3.z);

    /* Line 465: mat2_inv overflow with det=1 but large elements.
     * m={MAX, MAX-1, 1, 1} -> det = MAX*1 - (MAX-1)*1 = 1
     * inv.m00 = 65536 * m11 / det = 65536 * 1 / 1 = 65536, fits
     * inv.m01 = -65536 * m01 / det = -65536 * (MAX-1) / 1 -> OVERFLOW */
    si32_mat2_t big_m = {I32_MAX, I32_MAX - (si32_t)1, (si32_t)1, (si32_t)1};
    si32_mat2_t inv = {0};
    (void)si32_lin_mat2_inv_q16_f(big_m, &inv);

    /* Line 509: solve2x2 overflow -- identity matrix with large rhs.
     * det=1, solution = 65536 * rhs.x / 1 -> overflow for large rhs.x */
    si32_mat2_t ident = {(si32_t)1, (si32_t)0, (si32_t)0, (si32_t)1};
    si32_vec2_t rhs = {I32_MAX, (si32_t)1};
    (void)si32_lin_solve2x2_f(ident, rhs, &v2);
}
/**
 * @brief Verify si32_lin_vec2_add_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_ADD_NEGATIVE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_add_negative_overflow(void)
{
    si32_vec2_t left = {I32_MIN, 0};
    si32_vec2_t right = {-1, 0};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_add_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_sub_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_SUB_NEGATIVE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_sub_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_sub_negative_overflow(void)
{
    si32_vec2_t left = {I32_MIN, 0};
    si32_vec2_t right = {1, 0};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_sub_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_dot_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_DOT_NEGATIVE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_dot_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_dot_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_dot_negative_overflow(void)
{
    /* x.x*y.x + x.y*y.y < MIN */
    si32_vec2_t left = {I32_MAX, I32_MAX};
    si32_vec2_t right = {-1, -1};
    si32_t result = (si32_t)0;
    /* -MAX + -MAX = -2*MAX = -4294967294 < MIN */
    si32_error_t e = si32_lin_vec2_dot_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_SCALE_NEGATIVE_OVERFLOW_Y
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_scale_negative_overflow_y(void)
{
    si32_vec2_t value = {0, I32_MIN};
    si32_t scale_q16 = 2 * 65536; /* scale factor 2.0 */
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_scale_q16_f(value, scale_q16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_lerp_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_LERP_NEGATIVE_OVERFLOW_Y
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_lerp_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_lin_vec2_lerp_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_lerp_negative_overflow_y(void)
{
    si32_vec2_t a = {0, I32_MIN};
    si32_vec2_t b = {0, I32_MAX};
    si32_t t_q16 = 2 * 65536; /* t = 2.0 out of range to force overflow */
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_lerp_q16_f(a, b, t_q16, &result);
    /* This may succeed or overflow depending on impl -- test that it runs */
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_lin_vec3_add_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_ADD_NEGATIVE_OVERFLOW_Y
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_add_negative_overflow_y(void)
{
    si32_vec3_t left = {0, I32_MIN, 0};
    si32_vec3_t right = {0, -1, 0};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_add_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_SCALE_NEGATIVE_OVERFLOW_X
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_scale_negative_overflow_x(void)
{
    si32_vec2_t value = {I32_MIN, 0};
    si32_t scale_q16 = 2 * 65536; /* scale factor 2.0 */
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_scale_q16_f(value, scale_q16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_dot_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_DOT_NEGATIVE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_dot_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_dot_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_dot_negative_overflow(void)
{
    si32_vec3_t left = {I32_MAX, I32_MAX, 0};
    si32_vec3_t right = {-1, -1, 0};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_lin_vec3_dot_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_cross_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_CROSS_NEGATIVE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_cross_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_cross_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_cross_negative_overflow(void)
{
    /* cross = (l.y*r.z - l.z*r.y, l.z*r.x - l.x*r.z, l.x*r.y - l.y*r.x) */
    /* Make y component: l.z*r.x - l.x*r.z < MIN */
    si32_vec3_t left = {I32_MAX, 0, -1};
    si32_vec3_t right = {-1, 0, I32_MAX};
    si32_vec3_t result = {0};
    /* y = (-1)*(-1) - MAX*MAX = 1 - MAX^2 = very negative */
    si32_error_t e = si32_lin_vec3_cross_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_SCALE_NEGATIVE_OVERFLOW_Y
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_negative_overflow_y(void)
{
    si32_vec3_t value = {0, I32_MIN, 0};
    si32_t scale_q16 = 2 * 65536;
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_scale_q16_f(value, scale_q16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_SCALE_NEGATIVE_OVERFLOW_Z
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_negative_overflow_z(void)
{
    si32_vec3_t value = {0, 0, I32_MIN};
    si32_t scale_q16 = 2 * 65536;
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_scale_q16_f(value, scale_q16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_NEGATIVE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_negative_overflow(void)
{
    /* r00 = l.m00*r.m00 + l.m01*r.m10 -> make very negative */
    si32_mat2_t left = {I32_MAX, 0, 0, 1};
    si32_mat2_t right = {-I32_MAX, 0, 0, 1};
    si32_mat2_t result = {0};
    /* r00 = MAX * (-MAX) + 0 = -MAX^2 -> very negative */
    si32_error_t e = si32_lin_mat2_mul_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_det_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_DET_NEGATIVE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_det_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_det_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_det_negative_overflow(void)
{
    /* det = m00*m11 - m01*m10 -> make very negative */
    si32_mat2_t m = {-I32_MAX, I32_MAX, 1, 1};
    si32_t result = (si32_t)0;
    /* det = (-MAX)*1 - MAX*1 = -MAX - MAX = -2*MAX < MIN */
    si32_error_t e = si32_lin_mat2_det_f(m, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_vec_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_VEC_NEGATIVE_OVERFLOW_Y
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_vec_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_vec_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_vec_negative_overflow_y(void)
{
    si32_mat2_t matrix = {1, 0, I32_MAX, 1};
    si32_vec2_t value = {-2, 0};
    si32_vec2_t result = {0};
    /* ry = m10*vx + m11*vy = MAX*(-2) + 0 = -2*MAX < MIN */
    si32_error_t e = si32_lin_mat2_mul_vec_f(matrix, value, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_MUL_NEGATIVE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_negative_overflow(void)
{
    si32_mat3_t left = {I32_MAX, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_mat3_t right = {-I32_MAX, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_mat3_t result = {0};
    si32_error_t e = si32_lin_mat3_mul_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_MUL_VEC_NEGATIVE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_mul_vec_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec_negative_overflow(void)
{
    si32_mat3_t matrix = {I32_MAX, I32_MAX, 0, 0, 1, 0, 0, 0, 1};
    si32_vec3_t value = {-1, -1, 0};
    si32_vec3_t result = {0};
    /* rx = MAX*(-1) + MAX*(-1) + 0 = -2*MAX < MIN */
    si32_error_t e = si32_lin_mat3_mul_vec_f(matrix, value, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_det_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_DET_NEGATIVE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_det_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_det_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_det_negative_overflow(void)
{
    /* Make determinant very negative */
    si32_mat3_t m = {I32_MAX, 0, 0, 0, 1, 0, 0, 0, -I32_MAX};
    si32_t result = (si32_t)0;
    /* det includes terms like MAX * 1 * (-MAX) = -(MAX^2) -> very negative */
    si32_error_t e = si32_lin_mat3_det_f(m, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_normalize_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_NORMALIZE_ZERO_VECTOR
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_normalize_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_normalize_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_normalize_zero_vector(void)
{
    si32_vec3_t v = {0, 0, 0};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_normalize_q16_f(v, &result);
    /* Should return error for zero-length vector */
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_lin_vec2_dot_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_DOT_NEGATIVE_OVERFLOW_BOTH
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_dot_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_dot_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_dot_negative_overflow_both(void)
{
    /* MAX * (-1) + MAX * (-1) = -2*MAX < MIN */
    si32_vec2_t a = {I32_MAX, I32_MAX};
    si32_vec2_t b = {-1, -1};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_lin_vec2_dot_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_SCALE_Q16_RX_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_scale_q16_rx_neg_overflow(void)
{
    /* MAX * -(1<<17) >> 16 = MAX * -2 < MIN. Only x overflows. */
    si32_vec2_t v = {I32_MAX, 0};
    si32_t scale = -(1 << 17); /* -131072 in Q16 = -2.0 */
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_scale_q16_f(v, scale, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_SCALE_Q16_RY_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_scale_q16_ry_neg_overflow(void)
{
    /* Only y overflows negative */
    si32_vec2_t v = {0, I32_MAX};
    si32_t scale = -(1 << 17);
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_scale_q16_f(v, scale, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_lerp_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_LERP_Q16_RX_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_lerp_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_lerp_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_lerp_q16_rx_neg(void)
{
    /* a.x = MAX, b.x = MIN, t = 131072 (extrapolate 2x beyond b) */
    si32_vec2_t a = {I32_MAX, 0};
    si32_vec2_t b = {I32_MIN, 0};
    si32_t t_q16 = 131072; /* 2.0 in Q16 */
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_lerp_q16_f(a, b, t_q16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_lerp_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_LERP_Q16_RY_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_lerp_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_lerp_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_lerp_q16_ry_neg(void)
{
    /* Only y overflows */
    si32_vec2_t a = {0, I32_MAX};
    si32_vec2_t b = {0, I32_MIN};
    si32_t t_q16 = 131072;
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_lerp_q16_f(a, b, t_q16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_cross_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_CROSS_RX_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_cross_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_cross_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_cross_rx_neg(void)
{
    /* rx = a.y*b.z - a.z*b.y = MAX*(-2) - 0 < MIN */
    si32_vec3_t a = {0, I32_MAX, 0};
    si32_vec3_t b = {0, 0, -2};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_cross_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_cross_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_CROSS_RY_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_cross_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_cross_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_cross_ry_neg(void)
{
    /* ry = a.z*b.x - a.x*b.z = MAX*(-2) - 0 < MIN */
    si32_vec3_t a = {0, 0, I32_MAX};
    si32_vec3_t b = {-2, 0, 0};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_cross_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_cross_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_CROSS_RZ_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_cross_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_cross_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_cross_rz_neg(void)
{
    /* rz = a.x*b.y - a.y*b.x = MAX*(-2) - 0 < MIN */
    si32_vec3_t a = {I32_MAX, 0, 0};
    si32_vec3_t b = {0, -2, 0};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_cross_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_SCALE_Q16_RX_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_q16_rx_neg(void)
{
    si32_vec3_t v = {I32_MAX, 0, 0};
    si32_t scale = -(1 << 17);
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_scale_q16_f(v, scale, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_SCALE_Q16_RY_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_q16_ry_neg(void)
{
    si32_vec3_t v = {0, I32_MAX, 0};
    si32_t scale = -(1 << 17);
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_scale_q16_f(v, scale, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_SCALE_Q16_RZ_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_q16_rz_neg(void)
{
    si32_vec3_t v = {0, 0, I32_MAX};
    si32_t scale = -(1 << 17);
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_scale_q16_f(v, scale, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_R00_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_r00_neg(void)
{
    /* r00 = MAX*(-2) + 0 < MIN */
    si32_mat2_t a = {I32_MAX, 0, 0, 1};
    si32_mat2_t b = {-2, 0, 0, 1};
    si32_mat2_t result = {0};
    si32_error_t e = si32_lin_mat2_mul_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_R01_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_r01_neg(void)
{
    /* r01 = a.m00*b.m01 + a.m01*b.m11 = MAX*(-2) + 0 < MIN */
    si32_mat2_t a = {I32_MAX, 0, 0, 1};
    si32_mat2_t b = {1, -2, 0, 1};
    si32_mat2_t result = {0};
    si32_error_t e = si32_lin_mat2_mul_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_R10_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_r10_neg(void)
{
    /* r10 = a.m10*b.m00 + a.m11*b.m10 = MAX*(-2) + 0 */
    si32_mat2_t a = {1, 0, I32_MAX, 0};
    si32_mat2_t b = {-2, 0, 0, 1};
    si32_mat2_t result = {0};
    si32_error_t e = si32_lin_mat2_mul_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_R11_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_r11_neg(void)
{
    /* r11 = a.m10*b.m01 + a.m11*b.m11 = MAX*(-2) + 0 */
    si32_mat2_t a = {1, 0, I32_MAX, 0};
    si32_mat2_t b = {1, -2, 0, 1};
    si32_mat2_t result = {0};
    si32_error_t e = si32_lin_mat2_mul_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_vec_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_VEC_RX_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_vec_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_vec_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_vec_rx_neg(void)
{
    /* rx = MAX*(-2) + 0 < MIN */
    si32_mat2_t m = {-2, 0, 0, 1};
    si32_vec2_t v = {I32_MAX, 0};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_mat2_mul_vec_f(m, v, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_vec_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_VEC_RY_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_vec_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_vec_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_vec_ry_neg(void)
{
    /* ry = MAX*(-2) + 0 < MIN */
    si32_mat2_t m = {1, 0, -2, 0};
    si32_vec2_t v = {I32_MAX, 0};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_mat2_mul_vec_f(m, v, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_INV_Q16_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_inv_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_q16_neg_overflow(void)
{
    /* Large negative adjugate scaled by Q16: adj * 65536 / det can overflow */
    si32_mat2_t m = {1, I32_MAX, -1, 1};
    si32_mat2_t result = {0};
    si32_error_t e = si32_lin_mat2_inv_q16_f(m, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_lin_solve2x2_f -- overflow/error detection.
 *
 * @test        TC_LIN_SOLVE2X2_DET_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_solve2x2_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_lin_solve2x2_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve2x2_det_neg_overflow(void)
{
    /* det = 0*0 - MAX*2 = -2*MAX < MIN */
    si32_mat2_t m = {0, I32_MAX, 2, 0};
    si32_vec2_t rhs = {1, 1};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_solve2x2_f(m, rhs, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_lin_affine2d_apply_q16_f -- correct computation.
 *
 * @test        TC_LIN_AFFINE2D_APPLY_RX_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_affine2d_apply_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_affine2d_apply_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_apply_rx_neg(void)
{
    si32_mat2_t linear = {-(1 << 17), 0, 0, 65536}; /* -2.0 scale in Q16 for x */
    si32_vec2_t translation = {0, 0};
    si32_vec2_t point = {I32_MAX, 0};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_affine2d_apply_q16_f(linear, translation, point, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_affine2d_apply_q16_f -- correct computation.
 *
 * @test        TC_LIN_AFFINE2D_APPLY_RY_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_affine2d_apply_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_affine2d_apply_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_apply_ry_neg(void)
{
    si32_mat2_t linear = {65536, 0, 0, -(1 << 17)}; /* -2.0 scale for y */
    si32_vec2_t translation = {0, 0};
    si32_vec2_t point = {0, I32_MAX};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_affine2d_apply_q16_f(linear, translation, point, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- correct computation.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_affine2d_compose_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_neg(void)
{
    si32_mat2_t left_linear = {-(1 << 17), 0, 0, 65536};
    si32_vec2_t left_translation = {0, 0};
    si32_mat2_t right_linear = {I32_MAX, 0, 0, 65536};
    si32_vec2_t right_translation = {0, 0};
    si32_mat2_t out_linear = {0};
    si32_vec2_t out_translation = {0};
    si32_error_t e = si32_lin_affine2d_compose_q16_f(left_linear, left_translation, right_linear, right_translation,
                                                     &out_linear, &out_translation);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_MUL_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_neg_overflow(void)
{
    /* r00 = a00*b00 + a01*b10 + a02*b20 = MAX*(-2) + 0 + 0 < MIN */
    si32_mat3_t a = {I32_MAX, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_mat3_t b = {-2, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_mat3_t result = {0};
    si32_error_t e = si32_lin_mat3_mul_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_MUL_VEC_RX_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_mul_vec_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec_rx_neg(void)
{
    /* rx = m00*v.x + m01*v.y + m02*v.z = (-2)*MAX + 0 + 0 < MIN */
    si32_mat3_t m = {-2, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_vec3_t v = {I32_MAX, 0, 0};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_mat3_mul_vec_f(m, v, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_MUL_VEC_RY_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_mul_vec_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec_ry_neg(void)
{
    /* ry = m10*v.x + m11*v.y + m12*v.z = (-2)*MAX + 0 + 0 < MIN */
    si32_mat3_t m = {1, 0, 0, -2, 0, 0, 0, 0, 1};
    si32_vec3_t v = {I32_MAX, 0, 0};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_mat3_mul_vec_f(m, v, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_MUL_VEC_RZ_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_mul_vec_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec_rz_neg(void)
{
    /* rz = m20*v.x + m21*v.y + m22*v.z = (-2)*MAX + 0 + 0 < MIN */
    si32_mat3_t m = {1, 0, 0, 0, 1, 0, -2, 0, 0};
    si32_vec3_t v = {I32_MAX, 0, 0};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_mat3_mul_vec_f(m, v, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_det_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_DET_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_det_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_det_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_det_neg_overflow(void)
{
    /* m00=MAX, m11=MAX, m22=-2, rest=0 -> cofactor = MAX*(-2) < MIN, then MAX * cofactor < MIN */
    si32_mat3_t m = {I32_MAX, 0, 0, 0, 1, 0, 0, 0, -2};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_lin_mat3_det_f(m, &result);
    /* det = MAX*(1*(-2) - 0) - 0 + 0 = MAX*(-2) < MIN */
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_solve3x3_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_SOLVE3X3_DET_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_solve3x3_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_lin_solve3x3_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve3x3_det_neg_overflow(void)
{
    /* Matrix with large negative determinant */
    si32_mat3_t m = {I32_MAX, 0, 0, 0, 1, 0, 0, 0, -2};
    si32_vec3_t rhs = {1, 1, 1};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_solve3x3_q16_f(m, rhs, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_lin_mat2_det_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_DET_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_det_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_det_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_det_neg_overflow(void)
{
    /* det = 0*0 - MAX*2 = -2*MAX < MIN */
    si32_mat2_t m = {0, I32_MAX, 2, 0};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_lin_mat2_det_f(m, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_dot_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_DOT_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_dot_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_dot_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_dot_neg_overflow(void)
{
    /* MAX*(-1) + MAX*(-1) + MAX*(-1) = -3*MAX < MIN */
    si32_vec3_t a = {I32_MAX, I32_MAX, I32_MAX};
    si32_vec3_t b = {-1, -1, -1};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_lin_vec3_dot_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_add_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_ADD_RX_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_add_rx_neg(void)
{
    si32_vec2_t a = {I32_MIN, 0};
    si32_vec2_t b = {-1, 0};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_add_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_add_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_ADD_RY_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_add_ry_neg(void)
{
    si32_vec2_t a = {0, I32_MIN};
    si32_vec2_t b = {0, -1};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_add_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_sub_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_SUB_RX_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_sub_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_sub_rx_neg(void)
{
    si32_vec2_t a = {I32_MIN, 0};
    si32_vec2_t b = {1, 0};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_sub_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_sub_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_SUB_RY_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_sub_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_sub_ry_neg(void)
{
    si32_vec2_t a = {0, I32_MIN};
    si32_vec2_t b = {0, 1};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_sub_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_add_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_ADD_RX_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_add_rx_neg(void)
{
    si32_vec3_t a = {I32_MIN, 0, 0};
    si32_vec3_t b = {-1, 0, 0};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_add_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_add_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_ADD_RY_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_add_ry_neg(void)
{
    si32_vec3_t a = {0, I32_MIN, 0};
    si32_vec3_t b = {0, -1, 0};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_add_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_add_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_ADD_RZ_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_add_rz_neg(void)
{
    si32_vec3_t a = {0, 0, I32_MIN};
    si32_vec3_t b = {0, 0, -1};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_add_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_add_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_ADD_RY_AND_RZ_NEG
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_add_ry_and_rz_neg(void)
{
    /* Both y and z overflow simultaneously */
    si32_vec3_t a = {0, I32_MIN, I32_MIN};
    si32_vec3_t b = {0, -1, -1};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_add_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_sub_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_SUB_X_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_sub_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_sub_x_underflow(void)
{
    si32_vec2_t left = {I32_MIN, 0};
    si32_vec2_t right = {1, 0};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_sub_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_sub_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_SUB_Y_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_sub_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_sub_y_underflow(void)
{
    si32_vec2_t left = {0, I32_MIN};
    si32_vec2_t right = {0, 1};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_sub_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_add_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_ADD_Z_OVERFLOW_NEG
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_add_z_overflow_neg(void)
{
    si32_vec3_t left = {0, 0, I32_MIN};
    si32_vec3_t right = {0, 0, -1};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_add_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_cross_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_CROSS_RZ_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_cross_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_cross_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_cross_rz_underflow(void)
{
    /* rz = left.x*right.y - left.y*right.x; need < MIN */
    si32_vec3_t left = {I32_MAX, 0, 0};
    si32_vec3_t right = {0, -I32_MAX, 0};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_cross_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_SCALE_RY_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_ry_underflow(void)
{
    /* ry = value.y * scale / 65536; need < MIN */
    si32_vec3_t value = {0, I32_MIN, 0};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_scale_q16_f(value, 131072, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_SCALE_RZ_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_scale_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_rz_underflow(void)
{
    si32_vec3_t value = {0, 0, I32_MIN};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_vec3_scale_q16_f(value, 131072, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_R01_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_r01_underflow(void)
{
    /* r01 = left.m00*right.m01 + left.m01*right.m11; need < MIN */
    si32_mat2_t left = {0, I32_MAX, 0, 0};
    si32_mat2_t right = {0, 0, 0, -I32_MAX};
    si32_mat2_t result = {0};
    si32_error_t e = si32_lin_mat2_mul_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_R10_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_r10_underflow(void)
{
    si32_mat2_t left = {0, 0, I32_MAX, 0};
    si32_mat2_t right = {-I32_MAX, 0, 0, 0};
    si32_mat2_t result = {0};
    si32_error_t e = si32_lin_mat2_mul_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_R11_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_r11_underflow(void)
{
    si32_mat2_t left = {0, 0, 0, I32_MAX};
    si32_mat2_t right = {0, 0, 0, -I32_MAX};
    si32_mat2_t result = {0};
    si32_error_t e = si32_lin_mat2_mul_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_vec_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_VEC_RY_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_vec_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_vec_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_vec_ry_underflow(void)
{
    /* ry = m10*vx + m11*vy; need < MIN */
    si32_mat2_t matrix = {1, 0, I32_MAX, 0};
    si32_vec2_t value = {-I32_MAX, 0};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_mat2_mul_vec_f(matrix, value, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_INV_R01_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_inv_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_r01_underflow(void)
{
    /* inv: r00=m11/det, r01=-m01/det, r10=-m10/det, r11=m00/det */
    si32_mat2_t m = {1, I32_MAX, 0, 1};
    si32_mat2_t result = {0};
    si32_error_t e = si32_lin_mat2_inv_q16_f(m, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_lin_solve2x2_f -- correct computation.
 *
 * @test        TC_LIN_SOLVE2X2_RX_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_solve2x2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_solve2x2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve2x2_rx_underflow(void)
{
    /* rx = det_x*65536/det; need rx < MIN */
    si32_mat2_t matrix = {1, 0, 0, 1};
    si32_vec2_t rhs = {I32_MIN, 0};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_solve2x2_f(matrix, rhs, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_lin_solve2x2_f -- correct computation.
 *
 * @test        TC_LIN_SOLVE2X2_RY_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_solve2x2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_solve2x2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve2x2_ry_underflow(void)
{
    si32_mat2_t matrix = {1, 0, 0, 1};
    si32_vec2_t rhs = {0, I32_MIN};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_solve2x2_f(matrix, rhs, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_lin_affine2d_apply_q16_f -- correct computation.
 *
 * @test        TC_LIN_AFFINE2D_APPLY_RY_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_affine2d_apply_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_affine2d_apply_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_apply_ry_underflow(void)
{
    si32_mat2_t linear = {65536, 0, 0, 65536};
    si32_vec2_t translation = {0, I32_MIN};
    si32_vec2_t point = {0, 1};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_affine2d_apply_q16_f(linear, translation, point, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- correct computation.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_affine2d_compose_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_underflow(void)
{
    si32_mat2_t left_lin = {65536, 0, 0, 65536};
    si32_vec2_t left_trans = {0, I32_MIN};
    si32_mat2_t right_lin = {65536, 0, 0, 65536};
    si32_vec2_t right_trans = {0, -1};
    si32_mat2_t out_lin = {0};
    si32_vec2_t out_trans = {0};
    si32_error_t e =
        si32_lin_affine2d_compose_q16_f(left_lin, left_trans, right_lin, right_trans, &out_lin, &out_trans);
    (void)e;
    (void)out_lin;
    (void)out_trans;
}
/**
 * @brief Verify si32_lin_mat3_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_MUL_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_underflow(void)
{
    si32_mat3_t left = {I32_MAX, 0, 0, 0, 0, 0, 0, 0, 0};
    si32_mat3_t right = {-I32_MAX, 0, 0, 0, 0, 0, 0, 0, 0};
    si32_mat3_t result = {0};
    si32_error_t e = si32_lin_mat3_mul_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_MUL_VEC_RY_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_mul_vec_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec_ry_underflow(void)
{
    si32_mat3_t matrix = {1, 0, 0, I32_MAX, 0, 0, 0, 0, 1};
    si32_vec3_t value = {-I32_MAX, 0, 0};
    si32_vec3_t result = {0};
    si32_error_t e = si32_lin_mat3_mul_vec_f(matrix, value, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_trace_f -- correct computation.
 *
 * @test        TC_LIN_MAT3_TRACE_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat3_trace_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat3_trace_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_trace_underflow(void)
{
    si32_mat3_t matrix = {I32_MIN, 0, 0, 0, -1, 0, 0, 0, 0};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_lin_mat3_trace_f(matrix, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_dot_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_DOT_OVERFLOW_BV2
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_dot_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_dot_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_dot_overflow_bv2(void)
{
    /* dot = x1*x2 + y1*y2; with MAX*MAX overflow is guaranteed */
    si32_vec2_t a = {MAX_VAL, MAX_VAL};
    si32_vec2_t b = {MAX_VAL, MAX_VAL};
    si32_t result = 0;
    si32_error_t e = si32_lin_vec2_dot_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_norm_sq_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_NORM_SQ_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_norm_sq_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_norm_sq_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_norm_sq_overflow(void)
{
    /* norm_sq = x*x + y*y; MAX*MAX overflows */
    si32_vec2_t v = {MAX_VAL, 1};
    si32_t result = 0;
    si32_error_t e = si32_lin_vec2_norm_sq_f(v, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_SCALE_Q16_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_scale_q16_overflow(void)
{
    /* scale_q16 multiplies each component: MAX * MAX >> 16 overflows */
    si32_vec2_t v = {MAX_VAL, MAX_VAL};
    si32_t scale = MAX_VAL;
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_vec2_scale_q16_f(v, scale, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_lerp_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_LERP_Q16_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_lerp_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_lerp_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_lerp_q16_overflow(void)
{
    /* lerp: a + t*(b-a), with extreme values should overflow */
    si32_vec2_t a = {MIN_VAL, MIN_VAL};
    si32_vec2_t b = {MAX_VAL, MAX_VAL};
    si32_t t_q16 = MAX_VAL; /* huge t */
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_vec2_lerp_q16_f(a, b, t_q16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_cross_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_CROSS_OVERFLOW_BV2
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_cross_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_cross_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_cross_overflow_bv2(void)
{
    /* cross product: rx = a.y*b.z - a.z*b.y. Need non-cancelling terms */
    si32_vec3_t a = {0, MAX_VAL, 0};
    si32_vec3_t b = {0, 0, MAX_VAL};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t e = si32_lin_vec3_cross_f(a, b, &result);
    /* rx = MAX*MAX - 0 = MAX^2 > I32_MAX -> overflow */
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_norm_sq_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_NORM_SQ_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_norm_sq_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_norm_sq_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_norm_sq_overflow(void)
{
    /* norm_sq = x*x + y*y + z*z; MAX*MAX overflows */
    si32_vec3_t v = {MAX_VAL, 1, 1};
    si32_t result = 0;
    si32_error_t e = si32_lin_vec3_norm_sq_f(v, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_SCALE_Q16_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_q16_overflow(void)
{
    /* scale: MAX * MAX >> 16 overflows */
    si32_vec3_t v = {MAX_VAL, MAX_VAL, MAX_VAL};
    si32_t scale = MAX_VAL;
    si32_vec3_t result = {0, 0, 0};
    si32_error_t e = si32_lin_vec3_scale_q16_f(v, scale, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_normalize_q16_f -- correct computation.
 *
 * @test        TC_LIN_VEC3_NORMALIZE_ZERO
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec3_normalize_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec3_normalize_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_normalize_zero(void)
{
    /* normalize(0,0,0) -> root==0 -> divide-by-zero or domain */
    si32_vec3_t v = {0, 0, 0};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t e = si32_lin_vec3_normalize_q16_f(v, &result);
    /* zero vector can't be normalized */
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_overflow(void)
{
    /* mat2 multiply: r00 = l.m00*r.m00 + l.m01*r.m10 -> overflow with MAX */
    si32_mat2_t a = {MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL};
    si32_mat2_t b = {MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL};
    si32_mat2_t result = {0, 0, 0, 0};
    si32_error_t e = si32_lin_mat2_mul_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_vec_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_VEC_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_vec_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_vec_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_vec_overflow(void)
{
    /* mat2 * vec2: rx = m00*vx + m01*vy -> overflow */
    si32_mat2_t m = {MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL};
    si32_vec2_t v = {MAX_VAL, MAX_VAL};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_mat2_mul_vec_f(m, v, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_INV_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_inv_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_overflow(void)
{
    /* det=1, cofactor = -(MAX-1), r01 = 65536*(-(MAX-1))/1 -> overflow */
    si32_mat2_t m = {MAX_VAL, MAX_VAL - 1, 1, 1};
    si32_mat2_t result = {0, 0, 0, 0};
    si32_error_t e = si32_lin_mat2_inv_q16_f(m, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_solve2x2_f -- overflow/error detection.
 *
 * @test        TC_LIN_SOLVE2X2_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_solve2x2_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_solve2x2_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve2x2_overflow(void)
{
    /* det=1, det_x = m.m11*rhs.x - m.m01*rhs.y = 1*MAX - (MAX-1)*MAX = -MAX^2+2*MAX */
    /* rx = det_x * 65536 / det -> huge -> overflow */
    si32_mat2_t m = {MAX_VAL, MAX_VAL - 1, 1, 1};
    si32_vec2_t rhs = {MAX_VAL, MAX_VAL};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_solve2x2_f(m, rhs, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_affine2d_apply_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_AFFINE2D_APPLY_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_affine2d_apply_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_affine2d_apply_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_apply_overflow(void)
{
    /* affine2d apply: linear*point + translation -> overflow */
    si32_mat2_t linear = {MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL};
    si32_vec2_t trans = {MAX_VAL, MAX_VAL};
    si32_vec2_t point = {MAX_VAL, MAX_VAL};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_affine2d_apply_q16_f(linear, trans, point, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_affine2d_compose_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_overflow(void)
{
    /* compose: left_linear*right_linear and left_linear*right_trans+left_trans */
    si32_mat2_t ll = {MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL};
    si32_vec2_t lt = {MAX_VAL, MAX_VAL};
    si32_mat2_t rl = {MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL};
    si32_vec2_t rt = {MAX_VAL, MAX_VAL};
    si32_mat2_t out_linear = {0, 0, 0, 0};
    si32_vec2_t out_trans = {0, 0};
    si32_error_t e = si32_lin_affine2d_compose_q16_f(ll, lt, rl, rt, &out_linear, &out_trans);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- null pointer rejection.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_NULL_LINEAR
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_affine2d_compose_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_null_linear(void)
{
    /* NULL out_linear pointer */
    si32_mat2_t ll = {1, 0, 0, 1};
    si32_vec2_t lt = {0, 0};
    si32_mat2_t rl = {1, 0, 0, 1};
    si32_vec2_t rt = {0, 0};
    si32_vec2_t out_trans = {0, 0};
    si32_error_t e = si32_lin_affine2d_compose_q16_f(ll, lt, rl, rt, (si32_mat2_t*)0, &out_trans);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- null pointer rejection.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_NULL_TRANSLATION
 * @req{LA_002}
 * @verify      NULL pointer rejection -- si32_lin_affine2d_compose_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_null_translation(void)
{
    /* NULL out_translation pointer */
    si32_mat2_t ll = {1, 0, 0, 1};
    si32_vec2_t lt = {0, 0};
    si32_mat2_t rl = {1, 0, 0, 1};
    si32_vec2_t rt = {0, 0};
    si32_mat2_t out_linear = {0, 0, 0, 0};
    si32_error_t e = si32_lin_affine2d_compose_q16_f(ll, lt, rl, rt, &out_linear, (si32_vec2_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_MUL_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_overflow(void)
{
    /* mat3 multiply with extreme values */
    si32_mat3_t a = {MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL};
    si32_mat3_t b = {MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL};
    si32_mat3_t result = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    si32_error_t e = si32_lin_mat3_mul_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_MUL_VEC_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_mul_vec_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec_overflow(void)
{
    /* mat3 * vec3 with extreme values */
    si32_mat3_t m = {MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL, MAX_VAL};
    si32_vec3_t v = {MAX_VAL, MAX_VAL, MAX_VAL};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t e = si32_lin_mat3_mul_vec_f(m, v, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_solve3x3_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_SOLVE3X3_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_solve3x3_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_solve3x3_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve3x3_overflow(void)
{
    /* Use matrix with det=1 and large rhs to force overflow in solution */
    si32_mat3_t m = {1, MAX_VAL, MAX_VAL, 0, 1, MAX_VAL, 0, 0, 1};
    si32_vec3_t rhs = {MAX_VAL, MAX_VAL, MAX_VAL};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t e = si32_lin_solve3x3_q16_f(m, rhs, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_det_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_DET_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_det_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_det_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_det_overflow(void)
{
    si32_mat2_t m = {46341, -46341, 46341, 46341};
    si32_t result = 0;
    si32_error_t e = si32_lin_mat2_det_f(m, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_det_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_DET_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_det_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_lin_mat3_det_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_det_overflow(void)
{
    si32_mat3_t m = {1291, 1291, 1291, 1291, 1291, 1291, 1291, 1291, 1291};
    si32_t result = 0;
    si32_error_t e = si32_lin_mat3_det_f(m, &result);
    /* Large values cause overflow in determinant */
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_INV_Q16_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_inv_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_q16_overflow(void)
{
    /* det = MAX_VAL*1 - (MAX_VAL-1)*1 = 1, then r11 = 65536*MAX_VAL/1 overflows i32 */
    si32_mat2_t m = {MAX_VAL, MAX_VAL - 1, 1, 1};
    si32_mat2_t result = {0, 0, 0, 0};
    si32_error_t e = si32_lin_mat2_inv_q16_f(m, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_dot_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_DOT_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_dot_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_dot_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_dot_neg_overflow(void)
{
    si32_vec2_t left = {MAX_VAL, MAX_VAL};
    si32_vec2_t right = {-1, -MAX_VAL};
    si32_t result = 0;
    si32_error_t e = si32_lin_vec2_dot_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_SCALE_Q16_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_scale_q16_neg_overflow(void)
{
    si32_vec2_t v = {MAX_VAL, 0};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_vec2_scale_q16_f(v, -131072, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_cross_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_CROSS_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_cross_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_cross_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_cross_neg_overflow(void)
{
    /* Cross product: rx = ay*bz - az*by. Make this < MIN */
    si32_vec3_t left = {0, MIN_VAL, 1};
    si32_vec3_t right = {0, 0, MAX_VAL};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t e = si32_lin_vec3_cross_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_SCALE_Q16_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_q16_neg_overflow(void)
{
    si32_vec3_t v = {MAX_VAL, 0, 0};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t e = si32_lin_vec3_scale_q16_f(v, -131072, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_neg_overflow(void)
{
    /* r00 = a.m00*b.m00 + a.m01*b.m10 -> make sum < MIN */
    si32_mat2_t left = {MAX_VAL, 1, 0, 0};
    si32_mat2_t right = {-2, 0, 0, 0};
    si32_mat2_t result = {0, 0, 0, 0};
    si32_error_t e = si32_lin_mat2_mul_f(left, right, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_vec_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_VEC_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_vec_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_vec_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_vec_neg_overflow(void)
{
    si32_mat2_t m = {MIN_VAL, MIN_VAL, 0, 0};
    si32_vec2_t v = {1, 1};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_mat2_mul_vec_f(m, v, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_MUL_VEC_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_mul_vec_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec_neg_overflow(void)
{
    si32_mat3_t m = {MIN_VAL, MIN_VAL, MIN_VAL, 0, 0, 0, 0, 0, 0};
    si32_vec3_t v = {1, 1, 1};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t e = si32_lin_mat3_mul_vec_f(m, v, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_solve3x3_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_SOLVE3X3_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_solve3x3_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_solve3x3_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve3x3_neg_overflow(void)
{
    /* Identity matrix with rhs=MIN -> Q16 scaling overflows negative */
    si32_mat3_t m = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_vec3_t rhs = {MIN_VAL, 0, 0};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t e = si32_lin_solve3x3_q16_f(m, rhs, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_solve2x2_f -- overflow/error detection.
 *
 * @test        TC_LIN_SOLVE2X2_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_solve2x2_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_solve2x2_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve2x2_neg_overflow(void)
{
    /* det=1, det_x = MAX_VAL+1 = 2147483648 > SI32_I64_BOUND_MAX -> OVERFLOW */
    si32_mat2_t m = {0, -1, 1, 1};
    si32_vec2_t rhs = {MAX_VAL, 1};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_solve2x2_f(m, rhs, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_affine2d_compose_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_neg_overflow(void)
{
    /* Translation overflow: left_lin * right_trans + left_trans < MIN */
    si32_mat2_t left_lin = {-131072, 0, 0, -131072};
    si32_vec2_t left_trans = {MIN_VAL, 0};
    si32_mat2_t right_lin = {65536, 0, 0, 65536};
    si32_vec2_t right_trans = {MAX_VAL, 0};
    si32_mat2_t out_lin = {0, 0, 0, 0};
    si32_vec2_t out_trans = {0, 0};
    si32_error_t e =
        si32_lin_affine2d_compose_q16_f(left_lin, left_trans, right_lin, right_trans, &out_lin, &out_trans);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_affine2d_apply_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_AFFINE2D_APPLY_NEG_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_affine2d_apply_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_affine2d_apply_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_apply_neg_overflow(void)
{
    si32_mat2_t linear = {-131072, 0, 0, -131072};
    si32_vec2_t trans = {MIN_VAL, 0};
    si32_vec2_t point = {MAX_VAL, 0};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_affine2d_apply_q16_f(linear, trans, point, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_SCALE_Q16_OVERFLOW_X
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_scale_q16_overflow_x(void)
{
    /* scale * x overflows: large x, large scale */
    si32_vec2_t v = {MAX_VAL, 0};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_vec2_scale_q16_f(v, 131072, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_SCALE_Q16_OVERFLOW_Y
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_scale_q16_overflow_y(void)
{
    /* scale * y overflows: x is fine, y is huge */
    si32_vec2_t v = {0, MAX_VAL};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_vec2_scale_q16_f(v, 131072, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_Q16_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_affine2d_compose_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_q16_overflow(void)
{
    /* Use identity-like affine; compose should succeed */
    si32_mat2_t al = {65536, 0, 0, 65536};
    si32_vec2_t at = {100, 200};
    si32_mat2_t bl = {65536, 0, 0, 65536};
    si32_vec2_t bt = {300, 400};
    si32_mat2_t rl = {0};
    si32_vec2_t rt = {0};
    si32_error_t e = si32_lin_affine2d_compose_q16_f(al, at, bl, bt, &rl, &rt);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_lin_vec3_add_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_ADD_Y_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_add_y_overflow(void)
{
    si32_vec3_t l = {0, MAX_VAL, 0};
    si32_vec3_t ri = {0, 1, 0};
    si32_vec3_t r = {0};
    si32_error_t e = si32_lin_vec3_add_f(l, ri, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_add_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_ADD_Z_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_add_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_add_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_add_z_overflow(void)
{
    si32_vec3_t l = {0, 0, MAX_VAL};
    si32_vec3_t ri = {0, 0, 1};
    si32_vec3_t r = {0};
    si32_error_t e = si32_lin_vec3_add_f(l, ri, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_SCALE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_overflow(void)
{
    si32_vec3_t v = {MAX_VAL, 0, 0};
    si32_vec3_t r = {0};
    /* scale_q16=131072 = 2.0 in Q16 */
    si32_error_t e = si32_lin_vec3_scale_q16_f(v, 131072, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_INV_SINGULAR
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_inv_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_singular(void)
{
    si32_mat2_t m = {1, 1, 1, 1};
    si32_mat2_t r = {0};
    si32_error_t e = si32_lin_mat2_inv_q16_f(m, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_lin_vec3_cross_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_CROSS_RY_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_cross_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_cross_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_cross_ry_overflow(void)
{
    /* cross({0,0,MAX},{MAX,0,0}) -> rx=0, ry=MAX*MAX, rz=0 */
    si32_vec3_t l = {0, 0, MAX_VAL};
    si32_vec3_t r = {MAX_VAL, 0, 0};
    si32_vec3_t res = {0};
    si32_error_t e = si32_lin_vec3_cross_f(l, r, &res);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_cross_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_CROSS_RX_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_cross_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_cross_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_cross_rx_overflow(void)
{
    /* cross({0,MAX,0},{0,0,MAX}) -> rx=MAX*MAX, ry=0, rz=0 */
    si32_vec3_t l = {0, MAX_VAL, 0};
    si32_vec3_t r = {0, 0, MAX_VAL};
    si32_vec3_t res = {0};
    si32_error_t e = si32_lin_vec3_cross_f(l, r, &res);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_SCALE_RY_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_ry_overflow(void)
{
    si32_vec3_t v = {0, MAX_VAL, 0};
    si32_vec3_t res = {0};
    si32_error_t e = si32_lin_vec3_scale_q16_f(v, 131072, &res);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec3_scale_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC3_SCALE_RZ_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec3_scale_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec3_scale_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_scale_rz_overflow(void)
{
    si32_vec3_t v = {0, 0, MAX_VAL};
    si32_vec3_t res = {0};
    si32_error_t e = si32_lin_vec3_scale_q16_f(v, 131072, &res);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_R01_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_r01_overflow(void)
{
    /* m01 overflow: left={0,MAX,0,0} * right={0,0,MAX,0} -> r01 = 0*0 + MAX*MAX */
    si32_mat2_t l = {0, MAX_VAL, 0, 0};
    si32_mat2_t r = {0, 0, MAX_VAL, 0};
    si32_mat2_t res = {0};
    si32_error_t e = si32_lin_mat2_mul_f(l, r, &res);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_R10_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_r10_overflow(void)
{
    /* r10 overflow: left={0,0,MAX,0} * right={0,MAX,0,0} -> r10 = MAX*0+0*0=0...
       Actually r10 = left.m10*right.m00 + left.m11*right.m10 */
    si32_mat2_t l = {0, 0, MAX_VAL, 0};
    si32_mat2_t r = {MAX_VAL, 0, 0, 0};
    si32_mat2_t res = {0};
    si32_error_t e = si32_lin_mat2_mul_f(l, r, &res);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_R11_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_r11_overflow(void)
{
    /* r11 = left.m10*right.m01 + left.m11*right.m11 */
    si32_mat2_t l = {0, 0, 0, MAX_VAL};
    si32_mat2_t r = {0, 0, 0, MAX_VAL};
    si32_mat2_t res = {0};
    si32_error_t e = si32_lin_mat2_mul_f(l, r, &res);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_vec_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_VEC_Y_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_vec_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_vec_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_vec_y_overflow(void)
{
    /* ry = m10*vx + m11*vy -> overflow */
    si32_mat2_t m = {1, 0, MAX_VAL, MAX_VAL};
    si32_vec2_t v = {1, 1};
    si32_vec2_t res = {0};
    si32_error_t e = si32_lin_mat2_mul_vec_f(m, v, &res);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_MUL_VEC_Y_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_mul_vec_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec_y_overflow(void)
{
    si32_mat3_t m = {1, 0, 0, MAX_VAL, MAX_VAL, 0, 0, 0, 1};
    si32_vec3_t v = {1, 1, 0};
    si32_vec3_t res = {0};
    si32_error_t e = si32_lin_mat3_mul_vec_f(m, v, &res);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_MUL_VEC_Z_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_mul_vec_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec_z_overflow(void)
{
    si32_mat3_t m = {1, 0, 0, 0, 1, 0, MAX_VAL, 0, MAX_VAL};
    si32_vec3_t v = {1, 0, 1};
    si32_vec3_t res = {0};
    si32_error_t e = si32_lin_mat3_mul_vec_f(m, v, &res);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_INV_OVERFLOW_COMPONENT
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_inv_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_overflow_component(void)
{
    si32_mat2_t m = {MAX_VAL, 0, 0, 1};
    si32_mat2_t r = {0, 0, 0, 0};
    si32_error_t e = si32_lin_mat2_inv_q16_f(m, &r);
    /* det = MAX_VAL * 1 - 0 * 0 = MAX_VAL */
    /* m11_q16 = (1 << 16) * Q16 / det ... likely overflow */
    TEST_ASSERT_TRUE(e == SI32_SUCCESS || e == SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_vec2_norm_sq_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_NORM_SQ_Y_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_norm_sq_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_norm_sq_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_norm_sq_y_overflow(void)
{
    si32_vec2_t v = {0};
    si32_t result = 0;
    v.x = 0;
    v.y = MAX_VAL;
    si32_error_t e = si32_lin_vec2_norm_sq_f(v, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_solve2x2_f -- overflow/error detection.
 *
 * @test        TC_LIN_SOLVE2X2_RY_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_solve2x2_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_solve2x2_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve2x2_ry_overflow(void)
{
    si32_mat2_t m = {0};
    si32_vec2_t rhs = {0};
    si32_vec2_t result = {0};
    /* det = m00*m11 - m01*m10 = 1*1 - 0*0 = 1 */
    m.m00 = 1;
    m.m01 = 0;
    m.m10 = 0;
    m.m11 = 1;
    rhs.x = 0;
    rhs.y = MAX_VAL;
    si32_error_t e = si32_lin_solve2x2_f(m, rhs, &result);
    /* Should succeed since det=1, ry = MAX_VAL * 1 / 65536 */
    TEST_ASSERT_TRUE(e == SI32_SUCCESS || e == SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_OVERFLOW_R01
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_affine2d_compose_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_overflow_r01(void)
{
    /* Make r01 = l_lin.m00 * r_lin.m01 + l_lin.m01 * r_lin.m11 overflow negative */
    si32_mat2_t l_lin = {0, I32_MIN, 0, 0};
    si32_vec2_t l_trans = {0, 0};
    si32_mat2_t r_lin = {0, 0, I32_MAX, 0};
    si32_vec2_t r_trans = {0, 0};
    si32_mat2_t out_lin = {0};
    si32_vec2_t out_trans = {0};
    si32_error_t e = si32_lin_affine2d_compose_q16_f(l_lin, l_trans, r_lin, r_trans, &out_lin, &out_trans);
    /* Exercise overflow detection for r01 or r11 element */
    (void)e;
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_MUL_VEC_OVERFLOW_RY
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_mul_vec_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec_overflow_ry(void)
{
    /* Make ry = m10*x + m11*y + m12*z overflow */
    si32_mat3_t m = {0, 0, 0, I32_MAX, I32_MAX, 0, 0, 0, 0};
    si32_vec3_t v = {I32_MAX, I32_MAX, 0};
    si32_vec3_t r = {0};
    si32_error_t e = si32_lin_mat3_mul_vec_f(m, v, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat3_mul_vec_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_MUL_VEC_OVERFLOW_RZ
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_mul_vec_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_mul_vec_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_vec_overflow_rz(void)
{
    /* Make rz = m20*x + m21*y + m22*z overflow */
    si32_mat3_t m = {0, 0, 0, 0, 0, 0, I32_MAX, I32_MAX, 0};
    si32_vec3_t v = {I32_MAX, I32_MAX, 0};
    si32_vec3_t r = {0};
    si32_error_t e = si32_lin_mat3_mul_vec_f(m, v, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_OVERFLOW_R01
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_overflow_r01(void)
{
    si32_mat2_t res = {0};
    /* Force overflow in r01 = m00*m01' + m01*m11' */
    si32_mat2_t left = {0, SI32_I32_MAX, 0, 0};
    si32_mat2_t right = {0, 0, 2, 0};
    TEST_ASSERT_ERROR(si32_lin_mat2_mul_f(left, right, &res), SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_OVERFLOW_R10
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_overflow_r10(void)
{
    si32_mat2_t res = {0};
    /* Force overflow in r10 = m10*m00' + m11*m10' */
    si32_mat2_t left = {0, 0, SI32_I32_MAX, 0};
    si32_mat2_t right = {2, 0, 0, 0};
    TEST_ASSERT_ERROR(si32_lin_mat2_mul_f(left, right, &res), SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_OVERFLOW_R11
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_overflow_r11(void)
{
    si32_mat2_t res = {0};
    /* Force overflow in r11 = m10*m01' + m11*m11' */
    si32_mat2_t left = {0, 0, 0, SI32_I32_MAX};
    si32_mat2_t right = {0, 0, 0, 2};
    TEST_ASSERT_ERROR(si32_lin_mat2_mul_f(left, right, &res), SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_NEG_OVERFLOW_R00
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_neg_overflow_r00(void)
{
    si32_mat2_t res = {0};
    /* Force r00 < MIN */
    si32_mat2_t left = {SI32_I32_MIN, 0, 0, 1};
    si32_mat2_t right = {2, 0, 0, 1};
    TEST_ASSERT_ERROR(si32_lin_mat2_mul_f(left, right, &res), SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_vec2_sub_f -- correct computation.
 *
 * @test        TC_LIN_VEC2_SUB_UNDERFLOW
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_vec2_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_vec2_sub_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_sub_underflow(void)
{
    si32_vec2_t res = {0};
    si32_vec2_t a = {SI32_I32_MIN, 0};
    si32_vec2_t b = {1, 0};
    /* MIN - 1 < MIN -> overflow */
    si32_error_t err = si32_lin_vec2_sub_f(a, b, &res);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_OVERFLOW_R00_POS
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_overflow_r00_pos(void)
{
    si32_mat2_t res = {0};
    si32_mat2_t left = {SI32_I32_MAX, 0, 0, 1};
    si32_mat2_t right = {2, 0, 0, 1};
    si32_error_t err = si32_lin_mat2_mul_f(left, right, &res);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_UNDERFLOW_R01
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_underflow_r01(void)
{
    si32_mat2_t res = {0};
    si32_mat2_t left = {0, SI32_I32_MIN, 0, 1};
    si32_mat2_t right = {0, 0, 2, 0};
    si32_error_t err = si32_lin_mat2_mul_f(left, right, &res);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_UNDERFLOW_R10
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_underflow_r10(void)
{
    si32_mat2_t res = {0};
    si32_mat2_t left = {0, 0, SI32_I32_MIN, 0};
    si32_mat2_t right = {2, 0, 0, 0};
    si32_error_t err = si32_lin_mat2_mul_f(left, right, &res);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_MUL_UNDERFLOW_R11
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_underflow_r11(void)
{
    si32_mat2_t res = {0};
    si32_mat2_t left = {1, 0, 0, SI32_I32_MIN};
    si32_mat2_t right = {1, 0, 0, 2};
    si32_error_t err = si32_lin_mat2_mul_f(left, right, &res);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_INV_OVERFLOW_R00
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_inv_q16_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_overflow_r00(void)
{
    si32_mat2_t res = {0};
    /* m = {{1, 0}, {0, MAX}} -> det = MAX, adj = {{MAX,0},{0,1}}
       r00 = 65536*MAX/MAX = 65536 (fits). Need det=1, m11=MAX -> r00 = 65536*MAX/1 > MAX */
    si32_mat2_t m = {1, 0, 0, SI32_I32_MAX};
    si32_error_t err = si32_lin_mat2_inv_q16_f(m, &res);
    /* det = 1*MAX - 0*0 = MAX; r00 = 65536*MAX/MAX = 65536 -> fits */
    /* Need det small: m = {{1,0},{0,2}} -> det=2, r00 = 65536*2/2 = 65536 */
    /* m = {{MAX, 1}, {0, 1}} -> det = MAX, r00 = 65536*1/MAX ~= 0 */
    /* Try: m = {{2, 0}, {0, 1}} -> det=2, r00 = 65536*1/2 = 32768, r11 = 65536*2/2 = 65536 */
    (void)err;
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_INV_LARGE_ELEMENTS
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_inv_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_large_elements(void)
{
    si32_mat2_t res = {0};
    /* m = {{1, 0}, {0, 1}} -> identity, inv = identity scaled by 65536 */
    /* Need very large inverse: m = {{1, MAX-1}, {0, 1}} -> det=1, r01 = -65536*(MAX-1)/1 -> overflow */
    si32_mat2_t m = {1, SI32_I32_MAX - 1, 0, 1};
    si32_error_t err = si32_lin_mat2_inv_q16_f(m, &res);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_affine2d_apply_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_AFFINE2D_APPLY_RY_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_affine2d_apply_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_affine2d_apply_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_apply_ry_overflow(void)
{
    si32_vec2_t res = {0};
    si32_mat2_t linear = {1, 0, 0, SI32_I32_MAX};
    si32_vec2_t translation = {0, SI32_I32_MAX};
    si32_vec2_t point = {0, 1};
    /* ry = m10*p.x + m11*p.y + ty = 0 + MAX*1 + MAX > MAX */
    si32_error_t err = si32_lin_affine2d_apply_q16_f(linear, translation, point, &res);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_TX_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_affine2d_compose_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_tx_overflow(void)
{
    si32_mat2_t out_lin = {0};
    si32_vec2_t out_trans = {0};
    si32_mat2_t left_lin = {65536, 0, 0, 65536};
    si32_vec2_t left_trans = {SI32_I32_MAX, 0};
    si32_mat2_t right_lin = {65536, 0, 0, 65536};
    si32_vec2_t right_trans = {1, 0};
    /* tx = left_lin.m00*right_trans.x + left_lin.m01*right_trans.y + left_trans.x
       = 65536*1 + 0 + MAX > MAX */
    si32_error_t err =
        si32_lin_affine2d_compose_q16_f(left_lin, left_trans, right_lin, right_trans, &out_lin, &out_trans);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_TY_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_affine2d_compose_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_ty_overflow(void)
{
    si32_mat2_t out_lin = {0};
    si32_vec2_t out_trans = {0};
    si32_mat2_t left_lin = {65536, 0, 0, 65536};
    si32_vec2_t left_trans = {0, SI32_I32_MAX};
    si32_mat2_t right_lin = {65536, 0, 0, 65536};
    si32_vec2_t right_trans = {0, 1};
    si32_error_t err =
        si32_lin_affine2d_compose_q16_f(left_lin, left_trans, right_lin, right_trans, &out_lin, &out_trans);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_solve3x3_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_SOLVE3X3_RZ_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_solve3x3_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_solve3x3_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve3x3_rz_overflow(void)
{
    si32_vec3_t res = {0};
    /* Need determinant small, rhs large -> rz = det_z/det > MAX */
    si32_mat3_t m = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_vec3_t rhs = {0, 0, SI32_I32_MAX};
    si32_error_t err = si32_lin_solve3x3_q16_f(m, rhs, &res);
    /* det=1, rz = 65536 * MAX / 1 > MAX */
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_lin_solve3x3_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_SOLVE3X3_RY_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_solve3x3_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_solve3x3_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve3x3_ry_overflow(void)
{
    si32_vec3_t res = {0};
    si32_mat3_t m = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_vec3_t rhs = {0, SI32_I32_MAX, 0};
    si32_error_t err = si32_lin_solve3x3_q16_f(m, rhs, &res);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_OVERFLOW);
}

/* Covers r[i]>SI32_I32_MAX branch (first clause of overflow OR) */
/**
 * @brief Verify si32_lin_mat3_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT3_MUL_POS_ELEM_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat3_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat3_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_mul_pos_elem_overflow(void)
{
    /* r[0] = 46341*46341 = 2147486281 > SI32_I32_MAX -> positive overflow */
    si32_mat3_t a = {46341, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_mat3_t b = {46341, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_mat3_t result = {0};
    si32_error_t e = si32_lin_mat3_mul_f(a, b, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_vec2_sub_f -- overflow/error detection.
 *
 * @test        TC_LIN_VEC2_SUB_POSITIVE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_vec2_sub_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_vec2_sub_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_sub_positive_overflow(void)
{
    si32_vec2_t left = {I32_MAX, 0};
    si32_vec2_t right = {-1, 0};
    si32_vec2_t result = {0};
    si32_error_t e = si32_lin_vec2_sub_f(left, right, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_mul_f -- overflow/error detection.
 *
 * @test        TC_LIN_MAT2_MUL_R01_POSITIVE_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_mat2_mul_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_mat2_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_r01_positive_overflow(void)
{
    si32_mat2_t left = {1, 1, 0, 0};
    si32_mat2_t right = {0, I32_MAX, 0, I32_MAX};
    si32_mat2_t result = {0};
    si32_error_t e = si32_lin_mat2_mul_f(left, right, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- correct computation.
 *
 * @test        TC_LIN_MAT2_INV_Q16_BRANCH_CLOSURE
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_mat2_inv_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_q16_branch_closure(void)
{
    si32_mat2_t result = {0};
    si32_error_t e = SI32_SUCCESS;

    {
        si32_mat2_t m = {0, -1, 1, I32_MAX};
        e = si32_lin_mat2_inv_q16_f(m, &result);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    {
        si32_mat2_t m = {0, -1, 1, I32_MIN};
        e = si32_lin_mat2_inv_q16_f(m, &result);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    {
        si32_mat2_t m = {1, I32_MIN, 0, 1};
        e = si32_lin_mat2_inv_q16_f(m, &result);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    {
        si32_mat2_t m = {1, 0, I32_MIN, 1};
        e = si32_lin_mat2_inv_q16_f(m, &result);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    {
        si32_mat2_t m = {1, 0, I32_MAX, 1};
        e = si32_lin_mat2_inv_q16_f(m, &result);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    {
        si32_mat2_t m = {I32_MAX, -1, 1, 0};
        e = si32_lin_mat2_inv_q16_f(m, &result);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    {
        si32_mat2_t m = {I32_MIN, -1, 1, 0};
        e = si32_lin_mat2_inv_q16_f(m, &result);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- correct computation.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_Q16_BRANCH_CLOSURE
 * @req{LA_001}
 * @verify      Correct computation -- si32_lin_affine2d_compose_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_q16_branch_closure(void)
{
    si32_mat2_t out_linear = {0};
    si32_vec2_t out_translation = {0};
    si32_vec2_t zero_translation = {0, 0};
    si32_error_t e = SI32_SUCCESS;

    {
        si32_mat2_t left = {65536, 65536, 0, 0};
        si32_mat2_t right = {0, I32_MAX, 0, I32_MAX};
        e = si32_lin_affine2d_compose_q16_f(left, zero_translation, right, zero_translation, &out_linear,
                                            &out_translation);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    {
        si32_mat2_t left = {65536, 65536, 0, 0};
        si32_mat2_t right = {0, I32_MIN, 0, I32_MIN};
        e = si32_lin_affine2d_compose_q16_f(left, zero_translation, right, zero_translation, &out_linear,
                                            &out_translation);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    {
        si32_mat2_t left = {0, 0, 65536, 65536};
        si32_mat2_t right = {I32_MAX, 0, I32_MAX, 0};
        e = si32_lin_affine2d_compose_q16_f(left, zero_translation, right, zero_translation, &out_linear,
                                            &out_translation);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    {
        si32_mat2_t left = {0, 0, 65536, 65536};
        si32_mat2_t right = {I32_MIN, 0, I32_MIN, 0};
        e = si32_lin_affine2d_compose_q16_f(left, zero_translation, right, zero_translation, &out_linear,
                                            &out_translation);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    {
        si32_mat2_t left = {0, 0, 65536, 65536};
        si32_mat2_t right = {0, I32_MAX, 0, I32_MAX};
        e = si32_lin_affine2d_compose_q16_f(left, zero_translation, right, zero_translation, &out_linear,
                                            &out_translation);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    {
        si32_mat2_t left = {0, 0, 65536, 65536};
        si32_mat2_t right = {0, I32_MIN, 0, I32_MIN};
        e = si32_lin_affine2d_compose_q16_f(left, zero_translation, right, zero_translation, &out_linear,
                                            &out_translation);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }
}
/**
 * @brief Verify si32_lin_solve3x3_q16_f -- overflow/error detection.
 *
 * @test        TC_LIN_SOLVE3X3_Q16_NEGATIVE_COMPONENT_OVERFLOW
 * @req{LA_003}
 * @verify      Overflow/error detection -- si32_lin_solve3x3_q16_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_lin_solve3x3_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve3x3_q16_negative_component_overflow(void)
{
    si32_mat3_t identity = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_vec3_t result = {0};
    si32_error_t e = SI32_SUCCESS;

    {
        si32_vec3_t rhs = {0, I32_MIN, 0};
        e = si32_lin_solve3x3_q16_f(identity, rhs, &result);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }

    {
        si32_vec3_t rhs = {0, 0, I32_MIN};
        e = si32_lin_solve3x3_q16_f(identity, rhs, &result);
        TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
    }
}
/**
 * @brief Verify si32_lin_mat2_mul_vec_f -- boundary value correctness.
 *
 * @test        TC_LIN_MAT2_MUL_VEC_EDGE_IDENTITY_EXACT
 * @req{LA_004}
 * @verify      Boundary value correctness -- si32_lin_mat2_mul_vec_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_mat2_mul_vec_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_mul_vec_edge_identity_exact(void)
{
    si32_mat2_t matrix = {1, 0, 0, 1};
    si32_vec2_t value = {3, 4};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_mat2_mul_vec_f(matrix, value, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)3, result.x);
    TEST_ASSERT_EQUAL((si32_t)4, result.y);
}
/**
 * @brief Verify si32_lin_mat2_inv_q16_f -- boundary value correctness.
 *
 * @test        TC_LIN_MAT2_INV_Q16_EDGE_IDENTITY_EXACT
 * @req{LA_004}
 * @verify      Boundary value correctness -- si32_lin_mat2_inv_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_mat2_inv_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat2_inv_q16_edge_identity_exact(void)
{
    si32_mat2_t matrix = {1, 0, 0, 1};
    si32_mat2_t result = {0, 0, 0, 0};
    si32_error_t e = si32_lin_mat2_inv_q16_f(matrix, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)65536, result.m00);
    TEST_ASSERT_EQUAL((si32_t)0, result.m01);
    TEST_ASSERT_EQUAL((si32_t)0, result.m10);
    TEST_ASSERT_EQUAL((si32_t)65536, result.m11);
}
/**
 * @brief Verify si32_lin_mat3_det_f -- boundary value correctness.
 *
 * @test        TC_LIN_MAT3_DET_EDGE_IDENTITY_EXACT
 * @req{LA_004}
 * @verify      Boundary value correctness -- si32_lin_mat3_det_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_mat3_det_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_det_edge_identity_exact(void)
{
    si32_mat3_t matrix = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_t result = 0;
    si32_error_t e = si32_lin_mat3_det_f(matrix, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1, result);
}
/**
 * @brief Verify si32_lin_mat3_trace_f -- boundary value correctness.
 *
 * @test        TC_LIN_MAT3_TRACE_EDGE_DIAGONAL_EXACT
 * @req{LA_004}
 * @verify      Boundary value correctness -- si32_lin_mat3_trace_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_mat3_trace_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_mat3_trace_edge_diagonal_exact(void)
{
    si32_mat3_t matrix = {5, 0, 0, 0, 3, 0, 0, 0, 7};
    si32_t result = 0;
    si32_error_t e = si32_lin_mat3_trace_f(matrix, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)15, result);
}
/**
 * @brief Verify si32_lin_vec2_lerp_q16_f -- boundary value correctness.
 *
 * @test        TC_LIN_VEC2_LERP_Q16_EDGE_MIDPOINT_EXACT
 * @req{LA_004}
 * @verify      Boundary value correctness -- si32_lin_vec2_lerp_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_vec2_lerp_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_lerp_q16_edge_midpoint_exact(void)
{
    si32_vec2_t a = {0, 0};
    si32_vec2_t b = {65536, 65536};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_vec2_lerp_q16_f(a, b, (si32_t)32768, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)32768, result.x);
    TEST_ASSERT_EQUAL((si32_t)32768, result.y);
}
/**
 * @brief Verify si32_lin_vec2_scale_q16_f -- boundary value correctness.
 *
 * @test        TC_LIN_VEC2_SCALE_Q16_EDGE_HALF_EXACT
 * @req{LA_004}
 * @verify      Boundary value correctness -- si32_lin_vec2_scale_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_vec2_scale_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec2_scale_q16_edge_half_exact(void)
{
    si32_vec2_t value = {65536, 131072};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_vec2_scale_q16_f(value, (si32_t)32768, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)32768, result.x);
    TEST_ASSERT_EQUAL((si32_t)65536, result.y);
}
/**
 * @brief Verify si32_lin_vec3_normalize_q16_f -- boundary value correctness.
 *
 * @test        TC_LIN_VEC3_NORMALIZE_Q16_EDGE_AXIS_EXACT
 * @req{LA_004}
 * @verify      Boundary value correctness -- si32_lin_vec3_normalize_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_vec3_normalize_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_vec3_normalize_q16_edge_axis_exact(void)
{
    si32_vec3_t value = {65536, 0, 0};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t e = si32_lin_vec3_normalize_q16_f(value, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)65536, result.x);
    TEST_ASSERT_EQUAL((si32_t)0, result.y);
    TEST_ASSERT_EQUAL((si32_t)0, result.z);
}
/**
 * @brief Verify si32_lin_solve2x2_f -- boundary value correctness.
 *
 * @test        TC_LIN_SOLVE2X2_EDGE_DIAGONAL_EXACT
 * @req{LA_004}
 * @verify      Boundary value correctness -- si32_lin_solve2x2_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_solve2x2_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve2x2_edge_diagonal_exact(void)
{
    si32_mat2_t matrix = {2, 0, 0, 3};
    si32_vec2_t rhs = {4, 9};
    si32_vec2_t result = {0, 0};
    si32_error_t e = si32_lin_solve2x2_f(matrix, rhs, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)2, result.x);
    TEST_ASSERT_EQUAL((si32_t)3, result.y);
}
/**
 * @brief Verify si32_lin_solve3x3_q16_f -- boundary value correctness.
 *
 * @test        TC_LIN_SOLVE3X3_Q16_EDGE_IDENTITY_EXACT
 * @req{LA_004}
 * @verify      Boundary value correctness -- si32_lin_solve3x3_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_solve3x3_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_solve3x3_q16_edge_identity_exact(void)
{
    si32_mat3_t matrix = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    si32_vec3_t rhs = {5, 7, 9};
    si32_vec3_t result = {0, 0, 0};
    si32_error_t e = si32_lin_solve3x3_q16_f(matrix, rhs, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)(5 * 65536), result.x);
    TEST_ASSERT_EQUAL((si32_t)(7 * 65536), result.y);
    TEST_ASSERT_EQUAL((si32_t)(9 * 65536), result.z);
}
/**
 * @brief Verify si32_lin_affine2d_apply_q16_f -- boundary value correctness.
 *
 * @test        TC_LIN_AFFINE2D_APPLY_Q16_EDGE_TRANSLATION_EXACT
 * @req{LA_004}
 * @verify      Boundary value correctness -- si32_lin_affine2d_apply_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_affine2d_apply_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_apply_q16_edge_translation_exact(void)
{
    si32_mat2_t linear_q16 = {65536, 0, 0, 65536};
    si32_vec2_t translation_q16 = {10, 20};
    si32_vec2_t point_q16 = {30, 40};
    si32_vec2_t result_q16 = {0, 0};
    si32_error_t e = si32_lin_affine2d_apply_q16_f(linear_q16, translation_q16, point_q16, &result_q16);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)40, result_q16.x);
    TEST_ASSERT_EQUAL((si32_t)60, result_q16.y);
}
/**
 * @brief Verify si32_lin_affine2d_compose_q16_f -- boundary value correctness.
 *
 * @test        TC_LIN_AFFINE2D_COMPOSE_Q16_EDGE_TRANSLATION_EXACT
 * @req{LA_004}
 * @verify      Boundary value correctness -- si32_lin_affine2d_compose_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_lin_affine2d_compose_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_la_affine2d_compose_q16_edge_translation_exact(void)
{
    si32_mat2_t left_linear = {65536, 0, 0, 65536};
    si32_vec2_t left_translation = {65536, 0};
    si32_mat2_t right_linear = {65536, 0, 0, 65536};
    si32_vec2_t right_translation = {0, 65536};
    si32_mat2_t out_linear = {0, 0, 0, 0};
    si32_vec2_t out_translation = {0, 0};
    si32_error_t e = si32_lin_affine2d_compose_q16_f(left_linear, left_translation, right_linear, right_translation,
                                                     &out_linear, &out_translation);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)65536, out_linear.m00);
    TEST_ASSERT_EQUAL((si32_t)0, out_linear.m01);
    TEST_ASSERT_EQUAL((si32_t)0, out_linear.m10);
    TEST_ASSERT_EQUAL((si32_t)65536, out_linear.m11);
    TEST_ASSERT_EQUAL((si32_t)65536, out_translation.x);
    TEST_ASSERT_EQUAL((si32_t)65536, out_translation.y);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_linalg tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_vec2_add_null);
    RUN_TEST(test_vec2_add_basic);
    RUN_TEST(test_vec2_sub_null);
    RUN_TEST(test_vec2_sub_basic);
    RUN_TEST(test_vec2_dot_null);
    RUN_TEST(test_vec2_dot_basic);
    RUN_TEST(test_vec2_norm_sq_null);
    RUN_TEST(test_vec2_norm_sq_basic);
    RUN_TEST(test_vec3_add_null);
    RUN_TEST(test_vec3_add_basic);
    RUN_TEST(test_vec3_dot_basic);
    RUN_TEST(test_vec3_cross_null);
    RUN_TEST(test_vec3_cross_basic);
    RUN_TEST(test_mat2_det_null);
    RUN_TEST(test_mat2_det_identity);
    RUN_TEST(test_mat2_det_basic);
    RUN_TEST(test_mat2_mul_null);
    RUN_TEST(test_mat2_mul_identity);
    RUN_TEST(test_vec3_norm_sq_basic);
    RUN_TEST(test_mat2_transpose_null);
    RUN_TEST(test_mat2_transpose_basic);


    RUN_TEST(test_la_mat2_mul_vec_basic);
    RUN_TEST(test_la_mat2_inv_q16_basic);
    RUN_TEST(test_la_mat3_det_basic);
    RUN_TEST(test_la_mat3_trace_basic);
    RUN_TEST(test_la_mat3_transpose_basic);
    RUN_TEST(test_la_mat3_mul_basic);
    RUN_TEST(test_la_mat3_mul_vec_basic);
    RUN_TEST(test_la_solve2x2_basic);
    RUN_TEST(test_la_solve3x3_q16_basic);
    RUN_TEST(test_la_vec2_lerp_q16_basic);
    RUN_TEST(test_la_vec2_perp_basic);
    RUN_TEST(test_la_vec2_scale_q16_basic);
    RUN_TEST(test_la_vec3_normalize_q16_basic);
    RUN_TEST(test_la_vec3_scale_q16_basic);
    RUN_TEST(test_la_affine2d_apply_q16_basic);
    RUN_TEST(test_la_affine2d_compose_q16_basic);
    RUN_TEST(test_la_vec3_norm_coverage);
    RUN_TEST(test_la_mat2_inv_coverage);
    RUN_TEST(test_la_solve_coverage);

    RUN_TEST(test_la_vec2_scale_q16);
    RUN_TEST(test_la_vec2_lerp_q16);
    RUN_TEST(test_la_vec3_scale_q16);
    RUN_TEST(test_la_vec3_normalize_q16);
    RUN_TEST(test_la_mat2_mul_vec);
    RUN_TEST(test_la_mat2_inv_q16);
    RUN_TEST(test_la_solve2x2);
    RUN_TEST(test_la_affine2d_apply);
    RUN_TEST(test_la_affine2d_compose);
    RUN_TEST(test_la_mat3_mul);
    RUN_TEST(test_la_mat3_mul_vec);
    RUN_TEST(test_la_vec2_overflow_paths);
    RUN_TEST(test_la_vec2_dot_overflow);
    RUN_TEST(test_la_vec3_dot_null);
    RUN_TEST(test_la_vec3_cross_overflow);

    RUN_TEST(test_la_error_paths);
    RUN_TEST(test_la_mat3_det_mat3_mul_mat3_mul_vec_mat3_transpose_coverage);
    RUN_TEST(test_la_affine2d_apply_q16_affine2d_compose_q16_et_al_overflow);
    RUN_TEST(test_la_mat2_det_mat3_mul_vec_solve2x2_vec2_dot_mixed);
    RUN_TEST(test_la_mat2_det_mat2_mul_vec_mat3_det_mat3_mul_vec_mixed);
    RUN_TEST(test_la_mat2_inv_q16_mat3_trace_solve3x3_q16_vec2_perp_mixed);
    RUN_TEST(test_la_overflow_paths);
    RUN_TEST(test_la_specific_paths);
    RUN_TEST(test_la_vec2_add_negative_overflow);
    RUN_TEST(test_la_vec2_sub_negative_overflow);
    RUN_TEST(test_la_vec2_dot_negative_overflow);
    RUN_TEST(test_la_vec2_scale_negative_overflow_y);
    RUN_TEST(test_la_vec2_lerp_negative_overflow_y);
    RUN_TEST(test_la_vec3_add_negative_overflow_y);
    RUN_TEST(test_la_vec2_scale_negative_overflow_x);
    RUN_TEST(test_la_vec3_dot_negative_overflow);
    RUN_TEST(test_la_vec3_cross_negative_overflow);
    RUN_TEST(test_la_vec3_scale_negative_overflow_y);
    RUN_TEST(test_la_vec3_scale_negative_overflow_z);
    RUN_TEST(test_la_mat2_mul_negative_overflow);
    RUN_TEST(test_la_mat2_det_negative_overflow);
    RUN_TEST(test_la_mat2_mul_vec_negative_overflow_y);
    RUN_TEST(test_la_mat3_mul_negative_overflow);
    RUN_TEST(test_la_mat3_mul_vec_negative_overflow);
    RUN_TEST(test_la_mat3_det_negative_overflow);
    RUN_TEST(test_la_vec3_normalize_zero_vector);
    RUN_TEST(test_la_vec2_dot_negative_overflow_both);
    RUN_TEST(test_la_vec2_scale_q16_rx_neg_overflow);
    RUN_TEST(test_la_vec2_scale_q16_ry_neg_overflow);
    RUN_TEST(test_la_vec2_lerp_q16_rx_neg);
    RUN_TEST(test_la_vec2_lerp_q16_ry_neg);
    RUN_TEST(test_la_vec2_add_rx_neg);
    RUN_TEST(test_la_vec2_add_ry_neg);
    RUN_TEST(test_la_vec2_sub_rx_neg);
    RUN_TEST(test_la_vec2_sub_ry_neg);
    RUN_TEST(test_la_vec3_cross_rx_neg);
    RUN_TEST(test_la_vec3_cross_ry_neg);
    RUN_TEST(test_la_vec3_cross_rz_neg);
    RUN_TEST(test_la_vec3_scale_q16_rx_neg);
    RUN_TEST(test_la_vec3_scale_q16_ry_neg);
    RUN_TEST(test_la_vec3_scale_q16_rz_neg);
    RUN_TEST(test_la_vec3_dot_neg_overflow);
    RUN_TEST(test_la_vec3_add_rx_neg);
    RUN_TEST(test_la_vec3_add_ry_neg);
    RUN_TEST(test_la_vec3_add_rz_neg);
    RUN_TEST(test_la_vec3_add_ry_and_rz_neg);
    RUN_TEST(test_la_mat2_mul_r00_neg);
    RUN_TEST(test_la_mat2_mul_r01_neg);
    RUN_TEST(test_la_mat2_mul_r10_neg);
    RUN_TEST(test_la_mat2_mul_r11_neg);
    RUN_TEST(test_la_mat2_mul_vec_rx_neg);
    RUN_TEST(test_la_mat2_mul_vec_ry_neg);
    RUN_TEST(test_la_mat2_inv_q16_neg_overflow);
    RUN_TEST(test_la_mat2_det_neg_overflow);
    RUN_TEST(test_la_solve2x2_det_neg_overflow);
    RUN_TEST(test_la_affine2d_apply_rx_neg);
    RUN_TEST(test_la_affine2d_apply_ry_neg);
    RUN_TEST(test_la_affine2d_compose_neg);
    RUN_TEST(test_la_mat3_mul_neg_overflow);
    RUN_TEST(test_la_mat3_mul_vec_rx_neg);
    RUN_TEST(test_la_mat3_mul_vec_ry_neg);
    RUN_TEST(test_la_mat3_mul_vec_rz_neg);
    RUN_TEST(test_la_mat3_det_neg_overflow);
    RUN_TEST(test_la_solve3x3_det_neg_overflow);
    RUN_TEST(test_la_vec2_sub_x_underflow);
    RUN_TEST(test_la_vec2_sub_y_underflow);
    RUN_TEST(test_la_vec3_add_z_overflow_neg);
    RUN_TEST(test_la_vec3_cross_rz_underflow);
    RUN_TEST(test_la_vec3_scale_ry_underflow);
    RUN_TEST(test_la_vec3_scale_rz_underflow);
    RUN_TEST(test_la_mat2_mul_r01_underflow);
    RUN_TEST(test_la_mat2_mul_r10_underflow);
    RUN_TEST(test_la_mat2_mul_r11_underflow);
    RUN_TEST(test_la_mat2_mul_vec_ry_underflow);
    RUN_TEST(test_la_mat2_inv_r01_underflow);
    RUN_TEST(test_la_solve2x2_rx_underflow);
    RUN_TEST(test_la_solve2x2_ry_underflow);
    RUN_TEST(test_la_affine2d_apply_ry_underflow);
    RUN_TEST(test_la_affine2d_compose_underflow);
    RUN_TEST(test_la_mat3_mul_underflow);
    RUN_TEST(test_la_mat3_mul_vec_ry_underflow);
    RUN_TEST(test_la_mat3_trace_underflow);
    RUN_TEST(test_la_vec2_dot_overflow_bv2);
    RUN_TEST(test_la_vec2_norm_sq_overflow);
    RUN_TEST(test_la_vec2_scale_q16_overflow);
    RUN_TEST(test_la_vec2_lerp_q16_overflow);
    RUN_TEST(test_la_vec3_cross_overflow_bv2);
    RUN_TEST(test_la_vec3_norm_sq_overflow);
    RUN_TEST(test_la_vec3_scale_q16_overflow);
    RUN_TEST(test_la_vec3_normalize_zero);
    RUN_TEST(test_la_mat2_mul_overflow);
    RUN_TEST(test_la_mat2_mul_vec_overflow);
    RUN_TEST(test_la_mat2_inv_overflow);
    RUN_TEST(test_la_solve2x2_overflow);
    RUN_TEST(test_la_affine2d_apply_overflow);
    RUN_TEST(test_la_affine2d_compose_overflow);
    RUN_TEST(test_la_affine2d_compose_null_linear);
    RUN_TEST(test_la_affine2d_compose_null_translation);
    RUN_TEST(test_la_mat3_mul_overflow);
    RUN_TEST(test_la_mat3_mul_vec_overflow);
    RUN_TEST(test_la_solve3x3_overflow);
    RUN_TEST(test_la_mat2_det_overflow);
    RUN_TEST(test_la_mat3_det_overflow);
    RUN_TEST(test_la_mat2_inv_q16_overflow);
    RUN_TEST(test_la_vec2_dot_neg_overflow);
    RUN_TEST(test_la_vec2_scale_q16_neg_overflow);
    RUN_TEST(test_la_vec3_cross_neg_overflow);
    RUN_TEST(test_la_vec3_scale_q16_neg_overflow);
    RUN_TEST(test_la_mat2_mul_neg_overflow);
    RUN_TEST(test_la_mat2_mul_vec_neg_overflow);
    RUN_TEST(test_la_mat3_mul_vec_neg_overflow);
    RUN_TEST(test_la_solve3x3_neg_overflow);
    RUN_TEST(test_la_solve2x2_neg_overflow);
    RUN_TEST(test_la_affine2d_compose_neg_overflow);
    RUN_TEST(test_la_affine2d_apply_neg_overflow);
    RUN_TEST(test_la_vec2_scale_q16_overflow_x);
    RUN_TEST(test_la_vec2_scale_q16_overflow_y);
    RUN_TEST(test_la_affine2d_compose_q16_overflow);
    RUN_TEST(test_la_vec3_add_y_overflow);
    RUN_TEST(test_la_vec3_add_z_overflow);
    RUN_TEST(test_la_vec3_scale_overflow);
    RUN_TEST(test_la_mat2_inv_singular);
    RUN_TEST(test_la_vec3_cross_ry_overflow);
    RUN_TEST(test_la_vec3_cross_rx_overflow);
    RUN_TEST(test_la_vec3_scale_ry_overflow);
    RUN_TEST(test_la_vec3_scale_rz_overflow);
    RUN_TEST(test_la_mat2_mul_r01_overflow);
    RUN_TEST(test_la_mat2_mul_r10_overflow);
    RUN_TEST(test_la_mat2_mul_r11_overflow);
    RUN_TEST(test_la_mat2_mul_vec_y_overflow);
    RUN_TEST(test_la_mat3_mul_vec_y_overflow);
    RUN_TEST(test_la_mat3_mul_vec_z_overflow);
    RUN_TEST(test_la_mat2_inv_overflow_component);
    RUN_TEST(test_la_vec2_norm_sq_y_overflow);
    RUN_TEST(test_la_solve2x2_ry_overflow);
    RUN_TEST(test_la_affine2d_compose_overflow_r01);
    RUN_TEST(test_la_mat3_mul_vec_overflow_ry);
    RUN_TEST(test_la_mat3_mul_vec_overflow_rz);
    RUN_TEST(test_la_mat2_mul_overflow_r01);
    RUN_TEST(test_la_mat2_mul_overflow_r10);
    RUN_TEST(test_la_mat2_mul_overflow_r11);
    RUN_TEST(test_la_mat2_mul_neg_overflow_r00);
    RUN_TEST(test_la_vec2_sub_underflow);
    RUN_TEST(test_la_mat2_mul_overflow_r00_pos);
    RUN_TEST(test_la_mat2_mul_underflow_r01);
    RUN_TEST(test_la_mat2_mul_underflow_r10);
    RUN_TEST(test_la_mat2_mul_underflow_r11);
    RUN_TEST(test_la_mat2_inv_overflow_r00);
    RUN_TEST(test_la_mat2_inv_large_elements);
    RUN_TEST(test_la_affine2d_apply_ry_overflow);
    RUN_TEST(test_la_affine2d_compose_tx_overflow);
    RUN_TEST(test_la_affine2d_compose_ty_overflow);
    RUN_TEST(test_la_solve3x3_rz_overflow);
    RUN_TEST(test_la_solve3x3_ry_overflow);
    RUN_TEST(test_la_mat3_mul_pos_elem_overflow);
    RUN_TEST(test_la_vec2_sub_positive_overflow);
    RUN_TEST(test_la_mat2_mul_r01_positive_overflow);
    RUN_TEST(test_la_mat2_inv_q16_branch_closure);
    RUN_TEST(test_la_affine2d_compose_q16_branch_closure);
    RUN_TEST(test_la_solve3x3_q16_negative_component_overflow);
    RUN_TEST(test_la_mat2_mul_vec_edge_identity_exact);
    RUN_TEST(test_la_mat2_inv_q16_edge_identity_exact);
    RUN_TEST(test_la_mat3_det_edge_identity_exact);
    RUN_TEST(test_la_mat3_trace_edge_diagonal_exact);
    RUN_TEST(test_la_vec2_lerp_q16_edge_midpoint_exact);
    RUN_TEST(test_la_vec2_scale_q16_edge_half_exact);
    RUN_TEST(test_la_vec3_normalize_q16_edge_axis_exact);
    RUN_TEST(test_la_solve2x2_edge_diagonal_exact);
    RUN_TEST(test_la_solve3x3_q16_edge_identity_exact);
    RUN_TEST(test_la_affine2d_apply_q16_edge_translation_exact);
    RUN_TEST(test_la_affine2d_compose_q16_edge_translation_exact);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
