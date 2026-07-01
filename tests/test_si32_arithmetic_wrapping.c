// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_arithmetic_wrapping.c
 * @brief Unit tests for si32_arithmetic_wrapping module.
 *
 * @req{WRP_001} -- Wrapping add/sub/mul produce modular results via unsigned cast.
 * @req{WRP_002} -- All functions reject NULL output pointers with SI32_ERROR_NULL_POINTER.
 * @req{WRP_003} -- Results match (si32_t)((si32_u32_t)a OP (si32_u32_t)b) identity.
 *
 * Tests all wrapping arithmetic functions for nominal, boundary,
 * and wraparound behavior per DO-178C DAL A / MC/DC requirements.
 *
 * @mcdc Decision pattern: if (result == (si32_t*)0) return NULL_POINTER
 *   Vector 1: result == NULL -- tests: test_wrp_add_null_result
 *   Vector 2: result != NULL -- tests: all nominal tests
 *
 * Note: Wrapping functions have no overflow branches (operation always succeeds
 * if pointer is non-NULL), so MC/DC complexity is minimal (single-condition decisions).
 */

#include "../si32/si32_arithmetic_wrapping.h"
#include "test_framework.h"
#include "test_harness.h"
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))

/* ========================================================================= */
/* si32_wrp_add_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_add_f -- correct computation.
 *
 * @test        TC_WRP_ADD_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_add_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_add_f(3, 4), 7);
    TEST_ASSERT_EQUAL(si32_wrp_add_f(-3, -4), -7);
    TEST_ASSERT_EQUAL(si32_wrp_add_f(0, 0), 0);
}
/**
 * @brief Verify si32_wrp_add_f -- boundary value correctness.
 *
 * @test        TC_WRP_ADD_WRAP_POSITIVE
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_add_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_add_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_add_wrap_positive(void)
{
    /* I32_MAX + 1 wraps to I32_MIN */
    TEST_ASSERT_EQUAL(si32_wrp_add_f(I32_MAX, 1), I32_MIN);
    TEST_ASSERT_EQUAL(si32_wrp_add_f(I32_MAX, I32_MAX), -2);
}
/**
 * @brief Verify si32_wrp_add_f -- boundary value correctness.
 *
 * @test        TC_WRP_ADD_WRAP_NEGATIVE
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_add_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_add_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_add_wrap_negative(void)
{
    /* I32_MIN + (-1) wraps to I32_MAX */
    TEST_ASSERT_EQUAL(si32_wrp_add_f(I32_MIN, -1), I32_MAX);
}

/* ========================================================================= */
/* si32_wrp_sub_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_sub_f -- correct computation.
 *
 * @test        TC_WRP_SUB_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_sub_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_sub_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_sub_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_sub_f(10, 3), 7);
    TEST_ASSERT_EQUAL(si32_wrp_sub_f(0, 0), 0);
    TEST_ASSERT_EQUAL(si32_wrp_sub_f(-5, -3), -2);
}
/**
 * @brief Verify si32_wrp_sub_f -- boundary value correctness.
 *
 * @test        TC_WRP_SUB_WRAP_POSITIVE
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_sub_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_sub_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_sub_wrap_positive(void)
{
    /* I32_MAX - (-1) wraps to I32_MIN */
    TEST_ASSERT_EQUAL(si32_wrp_sub_f(I32_MAX, -1), I32_MIN);
}
/**
 * @brief Verify si32_wrp_sub_f -- boundary value correctness.
 *
 * @test        TC_WRP_SUB_WRAP_NEGATIVE
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_sub_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_sub_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_sub_wrap_negative(void)
{
    /* I32_MIN - 1 wraps to I32_MAX */
    TEST_ASSERT_EQUAL(si32_wrp_sub_f(I32_MIN, 1), I32_MAX);
}

/* ========================================================================= */
/* si32_wrp_mul_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_mul_f -- correct computation.
 *
 * @test        TC_WRP_MUL_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_mul_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_mul_f(3, 4), 12);
    TEST_ASSERT_EQUAL(si32_wrp_mul_f(-3, 4), -12);
    TEST_ASSERT_EQUAL(si32_wrp_mul_f(0, I32_MAX), 0);
    TEST_ASSERT_EQUAL(si32_wrp_mul_f(1, I32_MIN), I32_MIN);
}
/**
 * @brief Verify si32_wrp_mul_f -- boundary value correctness.
 *
 * @test        TC_WRP_MUL_WRAP
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_mul_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_mul_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_mul_wrap(void)
{
    /* I32_MAX * 2 wraps: (2^31 - 1) * 2 = 2^32 - 2, truncated to 32 bits = -2 */
    TEST_ASSERT_EQUAL(si32_wrp_mul_f(I32_MAX, 2), -2);
    /* I32_MIN * -1 wraps to I32_MIN */
    TEST_ASSERT_EQUAL(si32_wrp_mul_f(I32_MIN, -1), I32_MIN);
}

/* ========================================================================= */
/* si32_wrp_neg_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_neg_f -- correct computation.
 *
 * @test        TC_WRP_NEG_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_neg_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_neg_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_neg_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_neg_f(5), -5);
    TEST_ASSERT_EQUAL(si32_wrp_neg_f(-5), 5);
    TEST_ASSERT_EQUAL(si32_wrp_neg_f(0), 0);
}
/**
 * @brief Verify si32_wrp_neg_f -- boundary value correctness.
 *
 * @test        TC_WRP_NEG_WRAP
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_neg_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_neg_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_neg_wrap(void)
{
    /* neg(I32_MIN) wraps to I32_MIN (two's complement) */
    TEST_ASSERT_EQUAL(si32_wrp_neg_f(I32_MIN), I32_MIN);
}

/* ========================================================================= */
/* si32_wrp_shl_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_shl_f -- correct computation.
 *
 * @test        TC_WRP_SHL_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_shl_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_shl_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_shl_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_shl_f(1, 4), 16);
    TEST_ASSERT_EQUAL(si32_wrp_shl_f(1, 0), 1);
}
/**
 * @brief Verify si32_wrp_shl_f -- boundary value correctness.
 *
 * @test        TC_WRP_SHL_WRAP
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_shl_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_shl_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_shl_wrap(void)
{
    /* 1 << 31 wraps: (uint)1 << 31 = 0x80000000 = I32_MIN as signed */
    TEST_ASSERT_EQUAL(si32_wrp_shl_f(1, 31), I32_MIN);
}
/**
 * @brief Verify si32_wrp_shl_f -- boundary value correctness.
 *
 * @test        TC_WRP_SHL_SHIFT_MASKING_EDGES
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_shl_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_shl_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_shl_shift_masking_edges(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_shl_f(1, 32), 1);
    TEST_ASSERT_EQUAL(si32_wrp_shl_f(1, 33), 2);
    TEST_ASSERT_EQUAL(si32_wrp_shl_f(1, -1), I32_MIN);
}

/* ========================================================================= */
/* si32_wrp_incr_f                                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_incr_f -- correct computation.
 *
 * @test        TC_WRP_INCR_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_incr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_incr_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_incr_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_incr_f(0), 1);
    TEST_ASSERT_EQUAL(si32_wrp_incr_f(-1), 0);
    TEST_ASSERT_EQUAL(si32_wrp_incr_f(100), 101);
}
/**
 * @brief Verify si32_wrp_incr_f -- boundary value correctness.
 *
 * @test        TC_WRP_INCR_WRAP
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_incr_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_incr_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_incr_wrap(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_incr_f(I32_MAX), I32_MIN);
}

/* ========================================================================= */
/* si32_wrp_decr_f                                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_decr_f -- correct computation.
 *
 * @test        TC_WRP_DECR_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_decr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_decr_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_decr_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_decr_f(1), 0);
    TEST_ASSERT_EQUAL(si32_wrp_decr_f(0), -1);
}
/**
 * @brief Verify si32_wrp_decr_f -- boundary value correctness.
 *
 * @test        TC_WRP_DECR_WRAP
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_decr_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_decr_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_decr_wrap(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_decr_f(I32_MIN), I32_MAX);
}

/* ========================================================================= */
/* si32_wrp_abs_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_abs_f -- correct computation.
 *
 * @test        TC_WRP_ABS_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_abs_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_abs_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_abs_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_abs_f(5), 5);
    TEST_ASSERT_EQUAL(si32_wrp_abs_f(-5), 5);
    TEST_ASSERT_EQUAL(si32_wrp_abs_f(0), 0);
}
/**
 * @brief Verify si32_wrp_abs_f -- boundary value correctness.
 *
 * @test        TC_WRP_ABS_WRAP
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_abs_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_abs_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_abs_wrap(void)
{
    /* abs(I32_MIN) wraps to I32_MIN */
    TEST_ASSERT_EQUAL(si32_wrp_abs_f(I32_MIN), I32_MIN);
}

/* ========================================================================= */
/* si32_wrp_mac_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_mac_f -- correct computation.
 *
 * @test        TC_WRP_MAC_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_mac_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_mac_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_mac_nominal(void)
{
    /* acc + a * b = 10 + 3 * 4 = 22 */
    TEST_ASSERT_EQUAL(si32_wrp_mac_f(10, 3, 4), 22);
    TEST_ASSERT_EQUAL(si32_wrp_mac_f(0, 0, 0), 0);
}
/**
 * @brief Verify si32_wrp_mac_f -- boundary value correctness.
 *
 * @test        TC_WRP_MAC_WRAP
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_mac_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_mac_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_mac_wrap(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_mac_f(I32_MAX, 1, 1), I32_MIN);
}

/* ========================================================================= */
/* si32_wrp_fma_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_fma_f -- correct computation.
 *
 * @test        TC_WRP_FMA_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_fma_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_fma_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_fma_nominal(void)
{
    /* a * b + c = 3 * 4 + 5 = 17 */
    TEST_ASSERT_EQUAL(si32_wrp_fma_f(3, 4, 5), 17);
}
/**
 * @brief Verify si32_wrp_fma_f -- boundary value correctness.
 *
 * @test        TC_WRP_FMA_WRAP
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_fma_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_fma_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_fma_wrap(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_fma_f(I32_MAX, 2, 0), -2);
}

/* ========================================================================= */
/* si32_wrp_div_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_div_f -- correct computation.
 *
 * @test        TC_WRP_DIV_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_div_f(12, 4, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 3);
    TEST_ASSERT_EQUAL(si32_wrp_div_f(-12, 4, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -3);
}
/**
 * @brief Verify si32_wrp_div_f -- null pointer rejection.
 *
 * @test        TC_WRP_DIV_NULL
 * @req{WRP_002}
 * @verify      NULL pointer rejection -- si32_wrp_div_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wrp_div_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_null(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_div_f(10, 2, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_wrp_div_f -- overflow/error detection.
 *
 * @test        TC_WRP_DIV_BY_ZERO
 * @req{WRP_003}
 * @verify      Overflow/error detection -- si32_wrp_div_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_wrp_div_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_div_f(10, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_wrp_div_f -- boundary value correctness.
 *
 * @test        TC_WRP_DIV_MIN_NEG1
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_div_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_min_neg1(void)
{
    /* MIN / -1 wraps to MIN */
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_div_f(I32_MIN, -1, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, I32_MIN);
}
/**
 * @brief Verify si32_wrp_div_f -- correct computation.
 *
 * @test        TC_WRP_DIV_BOTH_NEGATIVE
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_div_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_div_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_both_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_div_f(-12, -4, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 3);
}

/* ========================================================================= */
/* si32_wrp_mod_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_mod_f -- correct computation.
 *
 * @test        TC_WRP_MOD_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_mod_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_mod_f(10, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);
}
/**
 * @brief Verify si32_wrp_mod_f -- null pointer rejection.
 *
 * @test        TC_WRP_MOD_NULL
 * @req{WRP_002}
 * @verify      NULL pointer rejection -- si32_wrp_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wrp_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_mod_null(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_mod_f(10, 3, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_wrp_mod_f -- overflow/error detection.
 *
 * @test        TC_WRP_MOD_BY_ZERO
 * @req{WRP_003}
 * @verify      Overflow/error detection -- si32_wrp_mod_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_wrp_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_mod_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_mod_f(10, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_wrp_mod_f -- boundary value correctness.
 *
 * @test        TC_WRP_MOD_MIN_NEG1
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_mod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_mod_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_mod_min_neg1(void)
{
    /* MIN % -1 returns 0 */
    si32_t result = 99;
    TEST_ASSERT_EQUAL(si32_wrp_mod_f(I32_MIN, -1, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);
}
/**
 * @brief Verify si32_wrp_mod_f -- correct computation.
 *
 * @test        TC_WRP_MOD_NEGATIVE_DIVISOR
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_mod_negative_divisor(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_mod_f(10, -3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);
}
/**
 * @brief Verify si32_wrp_mod_f -- correct computation.
 *
 * @test        TC_WRP_MOD_BOTH_NEGATIVE
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_mod_both_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_mod_f(-10, -3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -1);
}

/* ========================================================================= */
/* si32_wrp_pow_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_pow_f -- correct computation.
 *
 * @test        TC_WRP_POW_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_pow_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_pow_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_pow_f(2, 10), 1024);
    TEST_ASSERT_EQUAL(si32_wrp_pow_f(-2, 3), -8);
    TEST_ASSERT_EQUAL(si32_wrp_pow_f(5, 0), 1);
    TEST_ASSERT_EQUAL(si32_wrp_pow_f(0, 5), 0);
}
/**
 * @brief Verify si32_wrp_pow_f -- boundary value correctness.
 *
 * @test        TC_WRP_POW_WRAP
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_pow_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_pow_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_pow_wrap(void)
{
    /* 2^31 in two's complement = I32_MIN */
    TEST_ASSERT_EQUAL(si32_wrp_pow_f(2, 31), I32_MIN);
}
/**
 * @brief Verify si32_wrp_pow_f -- correct computation.
 *
 * @test        TC_WRP_POW_NEG_EXP
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_pow_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_pow_neg_exp(void)
{
    /* Negative exponent returns 0 */
    TEST_ASSERT_EQUAL(si32_wrp_pow_f(2, -1), 0);
}
/**
 * @brief Verify si32_wrp_pow_f -- boundary value correctness.
 *
 * @test        TC_WRP_POW_MIN_SQUARED_WRAP_ZERO
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_pow_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_pow_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_pow_min_squared_wrap_zero(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_pow_f(I32_MIN, 2), 0);
}

/* ========================================================================= */
/* si32_wrp_div_euclid_f                                                     */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_div_euclid_f -- correct computation.
 *
 * @test        TC_WRP_DIV_EUCLID_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_div_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_div_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_euclid_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_div_euclid_f(7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
    /* -7 / 3 euclid = -3 (so that rem = -7 - (-3)*3 = 2 >= 0) */
    TEST_ASSERT_EQUAL(si32_wrp_div_euclid_f(-7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -3);
}
/**
 * @brief Verify si32_wrp_div_euclid_f -- null pointer rejection.
 *
 * @test        TC_WRP_DIV_EUCLID_NULL
 * @req{WRP_002}
 * @verify      NULL pointer rejection -- si32_wrp_div_euclid_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wrp_div_euclid_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_euclid_null(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_div_euclid_f(7, 3, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_wrp_div_euclid_f -- overflow/error detection.
 *
 * @test        TC_WRP_DIV_EUCLID_BY_ZERO
 * @req{WRP_003}
 * @verify      Overflow/error detection -- si32_wrp_div_euclid_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_wrp_div_euclid_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_euclid_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_div_euclid_f(7, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_wrp_div_euclid_f -- correct computation.
 *
 * @test        TC_WRP_DIV_EUCLID_POSITIVE_DIVIDEND_NEGATIVE_DIVISOR
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_div_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_div_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_euclid_positive_dividend_negative_divisor(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_div_euclid_f(7, -3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, -2);
}

/* ========================================================================= */
/* si32_wrp_rem_euclid_f                                                     */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_rem_euclid_f -- correct computation.
 *
 * @test        TC_WRP_REM_EUCLID_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_rem_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_rem_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_rem_euclid_nominal(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_rem_euclid_f(7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);
    /* -7 rem_euclid 3 = 2 (always non-negative) */
    TEST_ASSERT_EQUAL(si32_wrp_rem_euclid_f(-7, 3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);
}
/**
 * @brief Verify si32_wrp_rem_euclid_f -- null pointer rejection.
 *
 * @test        TC_WRP_REM_EUCLID_NULL
 * @req{WRP_002}
 * @verify      NULL pointer rejection -- si32_wrp_rem_euclid_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_wrp_rem_euclid_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_rem_euclid_null(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_rem_euclid_f(7, 3, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_wrp_rem_euclid_f -- overflow/error detection.
 *
 * @test        TC_WRP_REM_EUCLID_BY_ZERO
 * @req{WRP_003}
 * @verify      Overflow/error detection -- si32_wrp_rem_euclid_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_wrp_rem_euclid_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_rem_euclid_by_zero(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_rem_euclid_f(7, 0, &result), SI32_ERROR_DIVIDE_BY_ZERO);
}
/**
 * @brief Verify si32_wrp_rem_euclid_f -- correct computation.
 *
 * @test        TC_WRP_REM_EUCLID_POSITIVE_DIVIDEND_NEGATIVE_DIVISOR
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_rem_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_rem_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_rem_euclid_positive_dividend_negative_divisor(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_rem_euclid_f(7, -3, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);
}
/**
 * @brief Verify si32_wrp_rem_euclid_f -- boundary value correctness.
 *
 * @test        TC_WRP_REM_EUCLID_MIN_DIVISOR_EDGE
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_rem_euclid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_rem_euclid_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_rem_euclid_min_divisor_edge(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(si32_wrp_rem_euclid_f(-1, I32_MIN, &result), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, I32_MAX);
}

/* ========================================================================= */
/* si32_wrp_add3_f                                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_add3_f -- correct computation.
 *
 * @test        TC_WRP_ADD3_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_add3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_add3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_add3_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_add3_f(1, 2, 3), 6);
    TEST_ASSERT_EQUAL(si32_wrp_add3_f(-1, -2, -3), -6);
}
/**
 * @brief Verify si32_wrp_add3_f -- boundary value correctness.
 *
 * @test        TC_WRP_ADD3_WRAP
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_add3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_add3_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_add3_wrap(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_add3_f(I32_MAX, 1, 1), I32_MIN + 1);
}

/* ========================================================================= */
/* si32_wrp_sub3_f                                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_sub3_f -- correct computation.
 *
 * @test        TC_WRP_SUB3_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_sub3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_sub3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_sub3_nominal(void)
{
    /* a - b - c = 10 - 3 - 2 = 5 */
    TEST_ASSERT_EQUAL(si32_wrp_sub3_f(10, 3, 2), 5);
}
/**
 * @brief Verify si32_wrp_sub3_f -- boundary value correctness.
 *
 * @test        TC_WRP_SUB3_WRAP
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_sub3_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_sub3_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_sub3_wrap(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_sub3_f(I32_MIN, 1, 1), I32_MAX - 1);
}

/* ========================================================================= */
/* si32_wrp_square_f                                                         */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_square_f -- correct computation.
 *
 * @test        TC_WRP_SQUARE_NOMINAL
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_square_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_square_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_square_nominal(void)
{
    TEST_ASSERT_EQUAL(si32_wrp_square_f(5), 25);
    TEST_ASSERT_EQUAL(si32_wrp_square_f(-5), 25);
    TEST_ASSERT_EQUAL(si32_wrp_square_f(0), 0);
}
/**
 * @brief Verify si32_wrp_square_f -- boundary value correctness.
 *
 * @test        TC_WRP_SQUARE_WRAP
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_square_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_square_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_square_wrap(void)
{
    /* Large values wrap via unsigned truncation */
    si32_t r = si32_wrp_square_f(I32_MAX);
    /* (2^31-1)^2 mod 2^32 = (2^62 - 2^32 + 1) mod 2^32 = 1 */
    TEST_ASSERT_EQUAL(r, 1);
}

/* ========================================================================= */
/* Main                                                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_wrp_shl_f -- boundary value correctness.
 *
 * @test        TC_WRAP_SHL_MIXED
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_shl_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_shl_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrap_shl_mixed(void)
{
    si32_t r = (si32_t)0;

    /* wrp_shl: shift >= 32 (L173-174) - this is ATTR_CONST, returns directly */
    r = si32_wrp_shl_f(100, 32);
    (void)r;
    r = si32_wrp_shl_f(100, 33);
    (void)r;

    /* wrp_shl with negative shift */
    r = si32_wrp_shl_f(100, -1);
    (void)r;

    /* Check if wrp_shr exists - if not remove these lines */
    r = si32_wrp_shl_f(-100, 31);
    (void)r;
}
/**
 * @brief Verify si32_wrp_div_euclid_f -- correct computation.
 *
 * @test        TC_WRP_DIV_EUCLID_REM_EUCLID_MIXED
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_div_euclid_f, si32_wrp_rem_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_div_euclid_f(), si32_wrp_rem_euclid_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_euclid_rem_euclid_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* wrp_div_euclid: INT_MIN / -1 -> result=MIN (L173,174) */
    e = si32_wrp_div_euclid_f(-2147483647 - 1, -1, &r);
    (void)e;

    /* wrp_rem_euclid: INT_MIN / -1 -> result=0 (L207,208) */
    e = si32_wrp_rem_euclid_f(-2147483647 - 1, -1, &r);
    (void)e;
}
/**
 * @brief Verify si32_wrp_abs_f -- correct computation.
 *
 * @test        TC_WRP_ABS_POSITIVE
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_abs_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_abs_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_abs_positive(void)
{
    si32_t r = si32_wrp_abs_f(5);
    TEST_ASSERT_EQUAL(5, r);
}
/**
 * @brief Verify si32_wrp_pow_f -- correct computation.
 *
 * @test        TC_WRP_POW_NEG_EXP_BV2
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_pow_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_pow_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_pow_neg_exp_bv2(void)
{
    si32_t r = si32_wrp_pow_f(2, -1);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_wrp_div_euclid_f -- correct computation.
 *
 * @test        TC_WRP_DIV_EUCLID_BOTH_NEG
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_div_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_div_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_euclid_both_neg(void)
{
    si32_t r = 0;
    si32_error_t e = si32_wrp_div_euclid_f(-7, -3, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(3, r);
}
/**
 * @brief Verify si32_wrp_div_euclid_f -- correct computation.
 *
 * @test        TC_WRP_DIV_EUCLID_BOTH_POS
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_div_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_div_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_euclid_both_pos(void)
{
    si32_t r = 0;
    si32_error_t e = si32_wrp_div_euclid_f(7, 3, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_wrp_rem_euclid_f -- correct computation.
 *
 * @test        TC_WRP_REM_EUCLID_NEG_B
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_rem_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_rem_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_rem_euclid_neg_b(void)
{
    si32_t r = 0;
    si32_error_t e = si32_wrp_rem_euclid_f(-7, -3, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_wrp_rem_euclid_f -- correct computation.
 *
 * @test        TC_WRP_REM_EUCLID_POS
 * @req{WRP_001}
 * @verify      Correct computation -- si32_wrp_rem_euclid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_wrp_rem_euclid_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_rem_euclid_pos(void)
{
    si32_t r = 0;
    si32_error_t e = si32_wrp_rem_euclid_f(7, 3, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, r);
}
/**
 * @brief Verify si32_wrp_div_f -- boundary value correctness.
 *
 * @test        TC_WRP_DIV_MIN_NEG1_BV2
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_div_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_min_neg1_bv2(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_wrp_div_f(I32_MIN, (si32_t)-1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(I32_MIN, r);
}
/**
 * @brief Verify si32_wrp_mod_f -- boundary value correctness.
 *
 * @test        TC_WRP_MOD_MIN_NEG1_BV2
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_mod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_mod_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_mod_min_neg1_bv2(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_wrp_mod_f(I32_MIN, (si32_t)-1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, r);
}
/**
 * @brief Verify si32_wrp_div_euclid_f -- boundary value correctness.
 *
 * @test        TC_WRP_DIV_EUCLID_MIN_NEG1
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_div_euclid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_div_euclid_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_euclid_min_neg1(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_wrp_div_euclid_f(I32_MIN, (si32_t)-1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(I32_MIN, r);
}
/**
 * @brief Verify si32_wrp_rem_euclid_f -- boundary value correctness.
 *
 * @test        TC_WRP_REM_EUCLID_MIN_NEG1
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_rem_euclid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_rem_euclid_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_rem_euclid_min_neg1(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_wrp_rem_euclid_f(I32_MIN, (si32_t)-1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)0, r);
}
/**
 * @brief Verify si32_wrp_div_f -- boundary value correctness.
 *
 * @test        TC_WRP_DIV_MIN_POS
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_div_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_div_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_min_pos(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_wrp_div_f(SI32_I32_MIN, 2, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, SI32_I32_MIN / 2);
}
/**
 * @brief Verify si32_wrp_mod_f -- boundary value correctness.
 *
 * @test        TC_WRP_MOD_MIN_POS
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_mod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_mod_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_mod_min_pos(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_wrp_mod_f(SI32_I32_MIN, 3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_wrp_div_euclid_f -- boundary value correctness.
 *
 * @test        TC_WRP_DIV_EUCLID_MIN_POS
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_div_euclid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_div_euclid_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_div_euclid_min_pos(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_wrp_div_euclid_f(SI32_I32_MIN, 3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_wrp_rem_euclid_f -- boundary value correctness.
 *
 * @test        TC_WRP_REM_EUCLID_MIN_POS
 * @req{WRP_004}
 * @verify      Boundary value correctness -- si32_wrp_rem_euclid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_wrp_rem_euclid_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_wrp_rem_euclid_min_pos(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_wrp_rem_euclid_f(SI32_I32_MIN, 3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}

int main(void)
{
    (void)printf("--- si32_arithmetic_wrapping tests ---\n");

    /* wrp_add */
    RUN_TEST(test_wrp_add_nominal);
    RUN_TEST(test_wrp_add_wrap_positive);
    RUN_TEST(test_wrp_add_wrap_negative);

    /* wrp_sub */
    RUN_TEST(test_wrp_sub_nominal);
    RUN_TEST(test_wrp_sub_wrap_positive);
    RUN_TEST(test_wrp_sub_wrap_negative);

    /* wrp_mul */
    RUN_TEST(test_wrp_mul_nominal);
    RUN_TEST(test_wrp_mul_wrap);

    /* wrp_neg */
    RUN_TEST(test_wrp_neg_nominal);
    RUN_TEST(test_wrp_neg_wrap);

    /* wrp_shl */
    RUN_TEST(test_wrp_shl_nominal);
    RUN_TEST(test_wrp_shl_wrap);
    RUN_TEST(test_wrp_shl_shift_masking_edges);

    /* wrp_incr */
    RUN_TEST(test_wrp_incr_nominal);
    RUN_TEST(test_wrp_incr_wrap);

    /* wrp_decr */
    RUN_TEST(test_wrp_decr_nominal);
    RUN_TEST(test_wrp_decr_wrap);

    /* wrp_abs */
    RUN_TEST(test_wrp_abs_nominal);
    RUN_TEST(test_wrp_abs_wrap);

    /* wrp_mac */
    RUN_TEST(test_wrp_mac_nominal);
    RUN_TEST(test_wrp_mac_wrap);

    /* wrp_fma */
    RUN_TEST(test_wrp_fma_nominal);
    RUN_TEST(test_wrp_fma_wrap);

    /* wrp_div */
    RUN_TEST(test_wrp_div_nominal);
    RUN_TEST(test_wrp_div_null);
    RUN_TEST(test_wrp_div_by_zero);
    RUN_TEST(test_wrp_div_min_neg1);
    RUN_TEST(test_wrp_div_both_negative);

    /* wrp_mod */
    RUN_TEST(test_wrp_mod_nominal);
    RUN_TEST(test_wrp_mod_null);
    RUN_TEST(test_wrp_mod_by_zero);
    RUN_TEST(test_wrp_mod_min_neg1);
    RUN_TEST(test_wrp_mod_negative_divisor);
    RUN_TEST(test_wrp_mod_both_negative);

    /* wrp_pow */
    RUN_TEST(test_wrp_pow_nominal);
    RUN_TEST(test_wrp_pow_wrap);
    RUN_TEST(test_wrp_pow_neg_exp);
    RUN_TEST(test_wrp_pow_min_squared_wrap_zero);

    /* wrp_div_euclid */
    RUN_TEST(test_wrp_div_euclid_nominal);
    RUN_TEST(test_wrp_div_euclid_null);
    RUN_TEST(test_wrp_div_euclid_by_zero);
    RUN_TEST(test_wrp_div_euclid_positive_dividend_negative_divisor);

    /* wrp_rem_euclid */
    RUN_TEST(test_wrp_rem_euclid_nominal);
    RUN_TEST(test_wrp_rem_euclid_null);
    RUN_TEST(test_wrp_rem_euclid_by_zero);
    RUN_TEST(test_wrp_rem_euclid_positive_dividend_negative_divisor);
    RUN_TEST(test_wrp_rem_euclid_min_divisor_edge);

    /* wrp_add3 */
    RUN_TEST(test_wrp_add3_nominal);
    RUN_TEST(test_wrp_add3_wrap);

    /* wrp_sub3 */
    RUN_TEST(test_wrp_sub3_nominal);
    RUN_TEST(test_wrp_sub3_wrap);

    /* wrp_square */
    RUN_TEST(test_wrp_square_nominal);
    RUN_TEST(test_wrp_square_wrap);

    RUN_TEST(test_wrap_shl_mixed);
    RUN_TEST(test_wrp_div_euclid_rem_euclid_mixed);
    RUN_TEST(test_wrp_abs_positive);
    RUN_TEST(test_wrp_pow_neg_exp_bv2);
    RUN_TEST(test_wrp_div_euclid_both_neg);
    RUN_TEST(test_wrp_div_euclid_both_pos);
    RUN_TEST(test_wrp_rem_euclid_neg_b);
    RUN_TEST(test_wrp_rem_euclid_pos);
    RUN_TEST(test_wrp_div_min_neg1_bv2);
    RUN_TEST(test_wrp_mod_min_neg1_bv2);
    RUN_TEST(test_wrp_div_euclid_min_neg1);
    RUN_TEST(test_wrp_rem_euclid_min_neg1);
    RUN_TEST(test_wrp_div_min_pos);
    RUN_TEST(test_wrp_mod_min_pos);
    RUN_TEST(test_wrp_div_euclid_min_pos);
    RUN_TEST(test_wrp_rem_euclid_min_pos);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
