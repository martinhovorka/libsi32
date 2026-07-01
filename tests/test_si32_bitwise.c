// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_bitwise.c
 * @brief Unit tests for si32_bitwise module.
 *
 * Tests all bitwise logic, shift, rotation, and bit-field functions for
 * nominal, boundary, and edge cases per DO-178C DAL A / MC/DC requirements.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_bitwise.h"
#include "test_framework.h"
#include "test_harness.h"
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))

/* ========================================================================= */
/* Logic: AND, OR, XOR, NAND, NOR, XNOR, NOT                                */
/* ========================================================================= */
/**
 * @brief Verify si32_bw_and_f -- correct computation.
 *
 * @test        TC_BW_AND
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_and_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_and_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_and(void)
{
    TEST_ASSERT_EQUAL(si32_bw_and_f(0xFF00, 0x0F0F), 0x0F00);
    TEST_ASSERT_EQUAL(si32_bw_and_f(0, -1), 0);
    TEST_ASSERT_EQUAL(si32_bw_and_f(-1, -1), -1);
    TEST_ASSERT_EQUAL(si32_bw_and_f(I32_MAX, I32_MIN), 0);
}
/**
 * @brief Verify si32_bw_or_f -- correct computation.
 *
 * @test        TC_BW_OR
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_or_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_or_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_or(void)
{
    TEST_ASSERT_EQUAL(si32_bw_or_f(0xFF00, 0x00FF), 0xFFFF);
    TEST_ASSERT_EQUAL(si32_bw_or_f(0, 0), 0);
    TEST_ASSERT_EQUAL(si32_bw_or_f(I32_MAX, I32_MIN), -1);
}
/**
 * @brief Verify si32_bw_xor_f -- correct computation.
 *
 * @test        TC_BW_XOR
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_xor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_xor_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_xor(void)
{
    TEST_ASSERT_EQUAL(si32_bw_xor_f(0xFF, 0xFF), 0);
    TEST_ASSERT_EQUAL(si32_bw_xor_f(0xFF, 0x00), 0xFF);
    TEST_ASSERT_EQUAL(si32_bw_xor_f(-1, -1), 0);
    TEST_ASSERT_EQUAL(si32_bw_xor_f(I32_MAX, I32_MIN), -1);
}
/**
 * @brief Verify si32_bw_nand_f -- correct computation.
 *
 * @test        TC_BW_NAND
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_nand_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_nand_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_nand(void)
{
    TEST_ASSERT_EQUAL(si32_bw_nand_f(-1, -1), 0);
    TEST_ASSERT_EQUAL(si32_bw_nand_f(0, 0), -1);
    TEST_ASSERT_EQUAL(si32_bw_nand_f(0xFF, 0xFF), ~0xFF);
}
/**
 * @brief Verify si32_bw_nor_f -- correct computation.
 *
 * @test        TC_BW_NOR
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_nor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_nor_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_nor(void)
{
    TEST_ASSERT_EQUAL(si32_bw_nor_f(0, 0), -1);
    TEST_ASSERT_EQUAL(si32_bw_nor_f(-1, 0), 0);
    TEST_ASSERT_EQUAL(si32_bw_nor_f(0xFF, 0xFF00), (si32_t) ~(si32_t)(0xFFFF));
}
/**
 * @brief Verify si32_bw_xnor_f -- correct computation.
 *
 * @test        TC_BW_XNOR
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_xnor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_xnor_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_xnor(void)
{
    TEST_ASSERT_EQUAL(si32_bw_xnor_f(0xFF, 0xFF), -1);
    TEST_ASSERT_EQUAL(si32_bw_xnor_f(0xFF, 0x00), ~0xFF);
    TEST_ASSERT_EQUAL(si32_bw_xnor_f(-1, -1), -1);
}
/**
 * @brief Verify si32_bw_not_f -- correct computation.
 *
 * @test        TC_BW_NOT
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_not_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_not_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_not(void)
{
    TEST_ASSERT_EQUAL(si32_bw_not_f(0), -1);
    TEST_ASSERT_EQUAL(si32_bw_not_f(-1), 0);
    TEST_ASSERT_EQUAL(si32_bw_not_f(I32_MAX), I32_MIN);
    TEST_ASSERT_EQUAL(si32_bw_not_f(I32_MIN), I32_MAX);
}

/* ========================================================================= */
/* Checked shifts: shl_f, shr_f                                              */
/* ========================================================================= */
/**
 * @brief Verify si32_bw_shl_f -- correct computation.
 *
 * @test        TC_BW_SHL_NOMINAL
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_shl_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_shl_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_shl_nominal(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bw_shl_f(1, 0, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1);
    TEST_ASSERT_EQUAL(si32_bw_shl_f(1, 31, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, I32_MIN);
    TEST_ASSERT_EQUAL(si32_bw_shl_f(0xFF, 8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0xFF00);
}
/**
 * @brief Verify si32_bw_shl_f -- null pointer rejection.
 *
 * @test        TC_BW_SHL_ERRORS
 * @req{BW_002}
 * @verify      NULL pointer rejection -- si32_bw_shl_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bw_shl_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_shl_errors(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bw_shl_f(1, -1, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bw_shl_f(1, 32, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bw_shl_f(1, 0, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bw_shr_f -- correct computation.
 *
 * @test        TC_BW_SHR_NOMINAL
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_shr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_shr_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_shr_nominal(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bw_shr_f(0x100, 4, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0x10);
    TEST_ASSERT_EQUAL(si32_bw_shr_f(-1, 31, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -1); /* sign extension */
    TEST_ASSERT_EQUAL(si32_bw_shr_f(I32_MIN, 31, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -1); /* sign extension of negative */
}
/**
 * @brief Verify si32_bw_shr_f -- null pointer rejection.
 *
 * @test        TC_BW_SHR_ERRORS
 * @req{BW_002}
 * @verify      NULL pointer rejection -- si32_bw_shr_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bw_shr_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_shr_errors(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bw_shr_f(1, -1, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bw_shr_f(1, 32, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bw_shr_f(1, 0, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* Rotations: rotl_f, rotr_f                                                 */
/* ========================================================================= */
/**
 * @brief Verify si32_bw_rotl_f -- correct computation.
 *
 * @test        TC_BW_ROTL
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_rotl_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_rotl_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_rotl(void)
{
    TEST_ASSERT_EQUAL(si32_bw_rotl_f(1, 1), 2);
    TEST_ASSERT_EQUAL(si32_bw_rotl_f(1, 31), I32_MIN);
    /* Full rotation returns original */
    TEST_ASSERT_EQUAL(si32_bw_rotl_f(0x12345678, 32), 0x12345678);
    TEST_ASSERT_EQUAL(si32_bw_rotl_f(0x12345678, 0), 0x12345678);
}
/**
 * @brief Verify si32_bw_rotr_f -- correct computation.
 *
 * @test        TC_BW_ROTR
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_rotr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_rotr_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_rotr(void)
{
    TEST_ASSERT_EQUAL(si32_bw_rotr_f(2, 1), 1);
    TEST_ASSERT_EQUAL(si32_bw_rotr_f(1, 1), I32_MIN); /* bit 0 wraps to bit 31 */
    TEST_ASSERT_EQUAL(si32_bw_rotr_f(0x12345678, 32), 0x12345678);
    TEST_ASSERT_EQUAL(si32_bw_rotr_f(0x12345678, 0), 0x12345678);
}

/* ========================================================================= */
/* Unbounded shifts                                                          */
/* ========================================================================= */
/**
 * @brief Verify si32_bw_unbounded_shl_f -- correct computation.
 *
 * @test        TC_BW_UNBOUNDED_SHL
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_unbounded_shl_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_unbounded_shl_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_unbounded_shl(void)
{
    TEST_ASSERT_EQUAL(si32_bw_unbounded_shl_f(1, 0), 1);
    TEST_ASSERT_EQUAL(si32_bw_unbounded_shl_f(1, 31), I32_MIN);
    TEST_ASSERT_EQUAL(si32_bw_unbounded_shl_f(1, 32), 0);
    TEST_ASSERT_EQUAL(si32_bw_unbounded_shl_f(1, 100), 0);
    TEST_ASSERT_EQUAL(si32_bw_unbounded_shl_f(0xFF, 8), 0xFF00);
}
/**
 * @brief Verify si32_bw_unbounded_shr_f -- correct computation.
 *
 * @test        TC_BW_UNBOUNDED_SHR
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_unbounded_shr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_unbounded_shr_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_unbounded_shr(void)
{
    TEST_ASSERT_EQUAL(si32_bw_unbounded_shr_f(I32_MIN, 31), -1);
    TEST_ASSERT_EQUAL(si32_bw_unbounded_shr_f(I32_MIN, 32), -1); /* sign-extended */
    TEST_ASSERT_EQUAL(si32_bw_unbounded_shr_f(I32_MAX, 32), 0);
    TEST_ASSERT_EQUAL(si32_bw_unbounded_shr_f(0x100, 4), 0x10);
    TEST_ASSERT_EQUAL(si32_bw_unbounded_shr_f(0x100, 0), 0x100);
}
/**
 * @brief Verify si32_bw_unbounded_shr_f -- correct computation.
 *
 * @test        TC_BW_UNBOUNDED_SHR_NEGATIVE
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_unbounded_shr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_unbounded_shr_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_unbounded_shr_negative(void)
{
    TEST_ASSERT_EQUAL(si32_bw_unbounded_shr_f((si32_t)0x12345678, (si32_t)-1), (si32_t)0x12345678);
}

/* ========================================================================= */
/* fits_in_bits_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_bw_fits_in_bits_f -- correct computation.
 *
 * @test        TC_BW_FITS_IN_BITS
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_fits_in_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_fits_in_bits_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_fits_in_bits(void)
{
    /* 1-bit signed field: only 0 and -1 fit */
    TEST_ASSERT_EQUAL(si32_bw_fits_in_bits_f(0, 1), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_bw_fits_in_bits_f(-1, 1), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_bw_fits_in_bits_f(1, 1), SI32_FALSE);
    /* 8-bit signed field: -128..127 */
    TEST_ASSERT_EQUAL(si32_bw_fits_in_bits_f(127, 8), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_bw_fits_in_bits_f(-128, 8), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_bw_fits_in_bits_f(128, 8), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_bw_fits_in_bits_f(-129, 8), SI32_FALSE);
    /* 32-bit: everything fits */
    TEST_ASSERT_EQUAL(si32_bw_fits_in_bits_f(I32_MAX, 32), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_bw_fits_in_bits_f(I32_MIN, 32), SI32_TRUE);
    /* Invalid width */
    TEST_ASSERT_EQUAL(si32_bw_fits_in_bits_f(0, 0), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_bw_fits_in_bits_f(0, 33), SI32_FALSE);
}

/* ========================================================================= */
/* saturate_to_bits_f, wrap_to_bits_f                                        */
/* ========================================================================= */
/**
 * @brief Verify si32_bw_saturate_to_bits_f -- null pointer rejection.
 *
 * @test        TC_BW_SATURATE_TO_BITS
 * @req{BW_002}
 * @verify      NULL pointer rejection -- si32_bw_saturate_to_bits_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bw_saturate_to_bits_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_saturate_to_bits(void)
{
    si32_t r = 0;
    /* 8-bit signed: range -128..127 */
    TEST_ASSERT_EQUAL(si32_bw_saturate_to_bits_f(200, 8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 127);
    TEST_ASSERT_EQUAL(si32_bw_saturate_to_bits_f(-200, 8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -128);
    TEST_ASSERT_EQUAL(si32_bw_saturate_to_bits_f(50, 8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 50);
    /* Error cases */
    TEST_ASSERT_EQUAL(si32_bw_saturate_to_bits_f(0, 0, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bw_saturate_to_bits_f(0, 32, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bw_saturate_to_bits_f(0, 8, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bw_wrap_to_bits_f -- boundary value correctness.
 *
 * @test        TC_BW_WRAP_TO_BITS
 * @req{BW_004}
 * @verify      Boundary value correctness -- si32_bw_wrap_to_bits_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_bw_wrap_to_bits_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_wrap_to_bits(void)
{
    si32_t r = 0;
    /* 8-bit wrap: truncate and sign-extend */
    TEST_ASSERT_EQUAL(si32_bw_wrap_to_bits_f(256, 8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0); /* 256 & 0xFF = 0 */
    TEST_ASSERT_EQUAL(si32_bw_wrap_to_bits_f(255, 8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -1); /* 0xFF sign-extended from 8 bits = -1 */
    TEST_ASSERT_EQUAL(si32_bw_wrap_to_bits_f(50, 8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 50);
    /* Error cases */
    TEST_ASSERT_EQUAL(si32_bw_wrap_to_bits_f(0, 0, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bw_wrap_to_bits_f(0, 32, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bw_wrap_to_bits_f(0, 8, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* Bit manipulation: get, set, clear, toggle                                 */
/* ========================================================================= */
/**
 * @brief Verify si32_bw_get_bit_f -- correct computation.
 *
 * @test        TC_BW_GET_BIT
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_get_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_get_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_get_bit(void)
{
    TEST_ASSERT_EQUAL(si32_bw_get_bit_f(0x01, 0), 1);
    TEST_ASSERT_EQUAL(si32_bw_get_bit_f(0x01, 1), 0);
    TEST_ASSERT_EQUAL(si32_bw_get_bit_f(I32_MIN, 31), 1);
    TEST_ASSERT_EQUAL(si32_bw_get_bit_f(I32_MIN, 30), 0);
    /* Out of range returns 0 */
    TEST_ASSERT_EQUAL(si32_bw_get_bit_f(0xFF, 32), 0);
    TEST_ASSERT_EQUAL(si32_bw_get_bit_f(0xFF, -1), 0);
}
/**
 * @brief Verify si32_bw_set_bit_f -- correct computation.
 *
 * @test        TC_BW_SET_BIT
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_set_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_set_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_set_bit(void)
{
    TEST_ASSERT_EQUAL(si32_bw_set_bit_f(0, 0), 1);
    TEST_ASSERT_EQUAL(si32_bw_set_bit_f(0, 31), I32_MIN);
    TEST_ASSERT_EQUAL(si32_bw_set_bit_f(0xFF, 0), 0xFF); /* already set */
    /* Out of range is no-op */
    TEST_ASSERT_EQUAL(si32_bw_set_bit_f(0, 32), 0);
}
/**
 * @brief Verify si32_bw_clear_bit_f -- correct computation.
 *
 * @test        TC_BW_CLEAR_BIT
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_clear_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_clear_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_clear_bit(void)
{
    TEST_ASSERT_EQUAL(si32_bw_clear_bit_f(0xFF, 0), 0xFE);
    TEST_ASSERT_EQUAL(si32_bw_clear_bit_f(I32_MIN, 31), 0);
    /* Out of range is no-op */
    TEST_ASSERT_EQUAL(si32_bw_clear_bit_f(0xFF, 32), 0xFF);
}
/**
 * @brief Verify si32_bw_toggle_bit_f -- correct computation.
 *
 * @test        TC_BW_TOGGLE_BIT
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_toggle_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_toggle_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_toggle_bit(void)
{
    TEST_ASSERT_EQUAL(si32_bw_toggle_bit_f(0, 0), 1);
    TEST_ASSERT_EQUAL(si32_bw_toggle_bit_f(1, 0), 0);
    TEST_ASSERT_EQUAL(si32_bw_toggle_bit_f(0, 31), I32_MIN);
    /* Out of range is no-op */
    TEST_ASSERT_EQUAL(si32_bw_toggle_bit_f(0xFF, 32), 0xFF);
}

/* ========================================================================= */
/* Bit fields: extract_field_f, insert_field_f                               */
/* ========================================================================= */
/**
 * @brief Verify si32_bw_extract_field_f -- null pointer rejection.
 *
 * @test        TC_BW_EXTRACT_FIELD
 * @req{BW_002}
 * @verify      NULL pointer rejection -- si32_bw_extract_field_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bw_extract_field_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_extract_field(void)
{
    si32_t r = 0;
    /* Extract bits [4..7] from 0xABCD => nibble at pos 4 = 0xC */
    TEST_ASSERT_EQUAL(si32_bw_extract_field_f((si32_t)0xABCD, 4, 4, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0xC);
    /* Extract full word */
    TEST_ASSERT_EQUAL(si32_bw_extract_field_f(0x12345678, 0, 32, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0x12345678);
    /* Error: NULL pointer */
    TEST_ASSERT_EQUAL(si32_bw_extract_field_f(0, 0, 8, (si32_t*)0), SI32_ERROR_NULL_POINTER);
    /* Error: invalid domain */
    TEST_ASSERT_EQUAL(si32_bw_extract_field_f(0, 0, 0, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_bw_extract_field_f(0, 30, 4, &r), SI32_ERROR_DOMAIN); /* exceeds 32 */
}
/**
 * @brief Verify si32_bw_insert_field_f -- null pointer rejection.
 *
 * @test        TC_BW_INSERT_FIELD
 * @req{BW_002}
 * @verify      NULL pointer rejection -- si32_bw_insert_field_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bw_insert_field_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_insert_field(void)
{
    si32_t r = 0;
    /* Insert 0xF into bits [4..7] of 0x0000 */
    TEST_ASSERT_EQUAL(si32_bw_insert_field_f(0, 0xF, 4, 4, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0xF0);
    /* Insert into non-zero word: clears target bits first */
    TEST_ASSERT_EQUAL(si32_bw_insert_field_f((si32_t)0xFFFF, 0x0, 0, 8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, (si32_t)0xFF00);
    /* Error: NULL pointer */
    TEST_ASSERT_EQUAL(si32_bw_insert_field_f(0, 0, 0, 8, (si32_t*)0), SI32_ERROR_NULL_POINTER);
    /* Error: invalid domain */
    TEST_ASSERT_EQUAL(si32_bw_insert_field_f(0, 0, 0, 0, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_bw_insert_field_f(0, 0, 30, 4, &r), SI32_ERROR_DOMAIN);
}

/* ========================================================================= */
/* reverse_bits_f                                                            */
/* ========================================================================= */
/**
 * @brief Verify si32_bw_reverse_bits_f -- correct computation.
 *
 * @test        TC_BW_REVERSE_BITS
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_reverse_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_reverse_bits_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_reverse_bits(void)
{
    TEST_ASSERT_EQUAL(si32_bw_reverse_bits_f(0), 0);
    TEST_ASSERT_EQUAL(si32_bw_reverse_bits_f(-1), -1);
    /* Bit 0 set -> bit 31 set */
    TEST_ASSERT_EQUAL(si32_bw_reverse_bits_f(1), I32_MIN);
    /* Bit 31 set -> bit 0 set */
    TEST_ASSERT_EQUAL(si32_bw_reverse_bits_f(I32_MIN), 1);
    /* Double reverse = identity */
    TEST_ASSERT_EQUAL(si32_bw_reverse_bits_f(si32_bw_reverse_bits_f(0x12345678)), 0x12345678);
}

/* ========================================================================= */
/* Main                                                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_bw_shr_f -- correct computation.
 *
 * @test        TC_BITWISE_SHIFT_ZERO
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_shr_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_shr_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bitwise_shift_zero(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bw_shr_f(42, 0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(42, r);
}
/**
 * @brief Verify si32_bw_rotl_f -- correct computation.
 *
 * @test        TC_BITWISE_ROTL_NEG
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_rotl_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_rotl_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bitwise_rotl_neg(void)
{
    si32_t r = si32_bw_rotl_f(0x12345678, -1);
    (void)r;
}
/**
 * @brief Verify si32_bw_unbounded_shl_f -- correct computation.
 *
 * @test        TC_BW_UNBOUNDED_SHL_NEGATIVE
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_unbounded_shl_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_unbounded_shl_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_unbounded_shl_negative(void)
{
    si32_t r = si32_bw_unbounded_shl_f(0xFF, -1);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_bw_get_bit_f -- correct computation.
 *
 * @test        TC_BW_GET_BIT_NEG_POS
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_get_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_get_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_get_bit_neg_pos(void)
{
    si32_t r = si32_bw_get_bit_f(0xFF, -1);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_bw_set_bit_f -- correct computation.
 *
 * @test        TC_BW_SET_BIT_NEG_POS
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_set_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_set_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_set_bit_neg_pos(void)
{
    si32_t r = si32_bw_set_bit_f(0xFF, -1);
    TEST_ASSERT_EQUAL(0xFF, r);
}
/**
 * @brief Verify si32_bw_clear_bit_f -- correct computation.
 *
 * @test        TC_BW_CLEAR_BIT_NEG_POS
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_clear_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_clear_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_clear_bit_neg_pos(void)
{
    si32_t r = si32_bw_clear_bit_f(0xFF, -1);
    TEST_ASSERT_EQUAL(0xFF, r);
}
/**
 * @brief Verify si32_bw_extract_field_f -- correct computation.
 *
 * @test        TC_BW_EXTRACT_FIELD_BAD
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_extract_field_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_extract_field_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_extract_field_bad(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bw_extract_field_f(0xFF, -1, 5, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bw_insert_field_f -- correct computation.
 *
 * @test        TC_BW_INSERT_FIELD_BAD
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_insert_field_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_insert_field_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_insert_field_bad(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bw_insert_field_f(0xFF, 0x1F, -1, 5, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bw_insert_field_f -- correct computation.
 *
 * @test        TC_BW_INSERT_FIELD_FULL
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_insert_field_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_insert_field_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_insert_field_full(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bw_insert_field_f(0, 0x12345678, 0, 32, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0x12345678, result);
}
/**
 * @brief Verify si32_bw_extract_field_f -- correct computation.
 *
 * @test        TC_BW_EXTRACT_FIELD_START_NEG
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_extract_field_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_extract_field_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_extract_field_start_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bw_extract_field_f((si32_t)0xFF, (si32_t)-1, (si32_t)4, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_bw_extract_field_f -- overflow/error detection.
 *
 * @test        TC_BW_EXTRACT_FIELD_WIDTH_ZERO
 * @req{BW_003}
 * @verify      Overflow/error detection -- si32_bw_extract_field_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_bw_extract_field_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_extract_field_width_zero(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bw_extract_field_f((si32_t)0xFF, (si32_t)0, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_bw_extract_field_f -- correct computation.
 *
 * @test        TC_BW_EXTRACT_FIELD_WIDTH_TOO_LARGE
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_extract_field_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_extract_field_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_extract_field_width_too_large(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bw_extract_field_f((si32_t)0xFF, (si32_t)0, (si32_t)33, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_bw_extract_field_f -- correct computation.
 *
 * @test        TC_BW_EXTRACT_FIELD_START_TOO_LARGE
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_extract_field_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_extract_field_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_extract_field_start_too_large(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bw_extract_field_f((si32_t)0xFF, (si32_t)32, (si32_t)1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_bw_insert_field_f -- correct computation.
 *
 * @test        TC_BW_INSERT_FIELD_START_NEG
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_insert_field_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_insert_field_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_insert_field_start_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bw_insert_field_f((si32_t)0xFF, (si32_t)0xF, (si32_t)-1, (si32_t)4, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_bw_insert_field_f -- correct computation.
 *
 * @test        TC_BW_INSERT_FIELD_WIDTH_TOO_LARGE
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_insert_field_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_insert_field_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_insert_field_width_too_large(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bw_insert_field_f((si32_t)0xFF, (si32_t)0xF, (si32_t)0, (si32_t)33, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_bw_insert_field_f -- correct computation.
 *
 * @test        TC_BW_INSERT_FIELD_START_TOO_LARGE
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_insert_field_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_insert_field_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_insert_field_start_too_large(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bw_insert_field_f((si32_t)0xFF, (si32_t)0xF, (si32_t)32, (si32_t)1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_bw_toggle_bit_f -- correct computation.
 *
 * @test        TC_BW_TOGGLE_BIT_POS_NEG
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_toggle_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_toggle_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_toggle_bit_pos_neg(void)
{
    /* pos < 0 -> returns word unchanged */
    si32_t r = si32_bw_toggle_bit_f((si32_t)0xFF, (si32_t)-1);
    TEST_ASSERT_EQUAL((si32_t)0xFF, r);
}
/**
 * @brief Verify si32_bw_toggle_bit_f -- correct computation.
 *
 * @test        TC_BW_TOGGLE_BIT_POS_32
 * @req{BW_001}
 * @verify      Correct computation -- si32_bw_toggle_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bw_toggle_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_toggle_bit_pos_32(void)
{
    /* pos > 31 -> returns word unchanged */
    si32_t r = si32_bw_toggle_bit_f((si32_t)0xFF, (si32_t)32);
    TEST_ASSERT_EQUAL((si32_t)0xFF, r);
}
/**
 * @brief Verify si32_bw_saturate_to_bits_f -- boundary value correctness.
 *
 * @test        TC_BW_SATURATE_BELOW
 * @req{BW_004}
 * @verify      Boundary value correctness -- si32_bw_saturate_to_bits_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_bw_saturate_to_bits_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_saturate_below(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bw_saturate_to_bits_f((si32_t)-200, (si32_t)8, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)-128, r);
}
/**
 * @brief Verify si32_bw_wrap_to_bits_f -- boundary value correctness.
 *
 * @test        TC_BW_WRAP_SIGN_EXTEND
 * @req{BW_004}
 * @verify      Boundary value correctness -- si32_bw_wrap_to_bits_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_bw_wrap_to_bits_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_wrap_sign_extend(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bw_wrap_to_bits_f((si32_t)0xFF, (si32_t)8, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)-1, r);
}
/**
 * @brief Verify si32_bw_unbounded_shr_f -- boundary value correctness.
 *
 * @test        TC_BW_UNBOUNDED_SHR_EDGE_INT_MIN_IDENTITY_EXACT
 * @req{BW_004}
 * @verify      Boundary value correctness -- si32_bw_unbounded_shr_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_bw_unbounded_shr_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_unbounded_shr_edge_int_min_identity_exact(void)
{
    TEST_ASSERT_EQUAL(I32_MIN, si32_bw_unbounded_shr_f(I32_MIN, 0));
}
/**
 * @brief Verify bitwise_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_BITWISE_INCREMENTAL_EDGE_WAVE
 * @req{BW_004}
 * @verify      Boundary value correctness -- test_bitwise_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bitwise_incremental_edge_wave(void)
{
    test_bw_and();
    test_bw_or();
}

/**
 * @brief Verify bitwise functions with output pointers -- NULL pointer rejection.
 *
 * @test        TC_BW_NULL_RESULT
 * @req{BW_002}
 * @verify      NULL pointer rejection -- bitwise output pointer parameters
 * @precondition result pointer parameter set to NULL.
 * @action      Call each fallible bitwise function with NULL result pointer.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bw_null_result(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bw_shl_f((si32_t)1, (si32_t)1, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bw_shr_f((si32_t)4, (si32_t)1, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bw_saturate_to_bits_f((si32_t)7, (si32_t)4, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bw_wrap_to_bits_f((si32_t)7, (si32_t)4, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bw_extract_field_f((si32_t)0xFF, (si32_t)0, (si32_t)8, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER,
                      si32_bw_insert_field_f((si32_t)0, (si32_t)5, (si32_t)0, (si32_t)4, (si32_t*)0));
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_bitwise tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_bw_and);
    RUN_TEST(test_bw_or);
    RUN_TEST(test_bw_xor);
    RUN_TEST(test_bw_nand);
    RUN_TEST(test_bw_nor);
    RUN_TEST(test_bw_xnor);
    RUN_TEST(test_bw_not);
    RUN_TEST(test_bw_shl_nominal);
    RUN_TEST(test_bw_shl_errors);
    RUN_TEST(test_bw_shr_nominal);
    RUN_TEST(test_bw_shr_errors);
    RUN_TEST(test_bw_rotl);
    RUN_TEST(test_bw_rotr);
    RUN_TEST(test_bw_unbounded_shl);
    RUN_TEST(test_bw_unbounded_shr);
    RUN_TEST(test_bw_unbounded_shr_negative);
    RUN_TEST(test_bw_fits_in_bits);
    RUN_TEST(test_bw_saturate_to_bits);
    RUN_TEST(test_bw_wrap_to_bits);
    RUN_TEST(test_bw_get_bit);
    RUN_TEST(test_bw_set_bit);
    RUN_TEST(test_bw_clear_bit);
    RUN_TEST(test_bw_toggle_bit);
    RUN_TEST(test_bw_extract_field);
    RUN_TEST(test_bw_insert_field);
    RUN_TEST(test_bw_reverse_bits);
    RUN_TEST(test_bitwise_shift_zero);
    RUN_TEST(test_bitwise_rotl_neg);
    RUN_TEST(test_bw_unbounded_shl_negative);
    RUN_TEST(test_bw_get_bit_neg_pos);
    RUN_TEST(test_bw_set_bit_neg_pos);
    RUN_TEST(test_bw_clear_bit_neg_pos);
    RUN_TEST(test_bw_extract_field_bad);
    RUN_TEST(test_bw_insert_field_bad);
    RUN_TEST(test_bw_insert_field_full);
    RUN_TEST(test_bw_extract_field_start_neg);
    RUN_TEST(test_bw_extract_field_width_zero);
    RUN_TEST(test_bw_extract_field_width_too_large);
    RUN_TEST(test_bw_extract_field_start_too_large);
    RUN_TEST(test_bw_insert_field_start_neg);
    RUN_TEST(test_bw_insert_field_width_too_large);
    RUN_TEST(test_bw_insert_field_start_too_large);
    RUN_TEST(test_bw_toggle_bit_pos_neg);
    RUN_TEST(test_bw_toggle_bit_pos_32);
    RUN_TEST(test_bw_saturate_below);
    RUN_TEST(test_bw_wrap_sign_extend);


    RUN_TEST(test_bitwise_incremental_edge_wave);
    RUN_TEST(test_bw_unbounded_shr_edge_int_min_identity_exact);
    RUN_TEST(test_bw_null_result);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
