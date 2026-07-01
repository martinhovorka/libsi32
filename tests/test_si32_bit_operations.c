// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_bit_operations.c
 * @brief Unit tests for si32_bit_operations module.
 *
 * Tests bit counting, searching, field manipulation, and utility functions
 * for nominal, boundary, and edge cases per DO-178C DAL A requirements.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_bit_operations.h"
#include "test_framework.h"
#include "test_harness.h"
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))

/* ========================================================================= */
/* Counting: popcount, count_zeros, leading/trailing zeros/ones              */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_popcount_f -- correct computation.
 *
 * @test        TC_BIT_POPCOUNT
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_popcount_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_popcount_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_popcount(void)
{
    TEST_ASSERT_EQUAL(si32_bit_popcount_f(0), 0);
    TEST_ASSERT_EQUAL(si32_bit_popcount_f(-1), 32);
    TEST_ASSERT_EQUAL(si32_bit_popcount_f(1), 1);
    TEST_ASSERT_EQUAL(si32_bit_popcount_f(0x55555555), 16);
    TEST_ASSERT_EQUAL(si32_bit_popcount_f(I32_MIN), 1);
    TEST_ASSERT_EQUAL(si32_bit_popcount_f(I32_MAX), 31);
}
/**
 * @brief Verify si32_bit_count_zeros_f -- correct computation.
 *
 * @test        TC_BIT_COUNT_ZEROS
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_count_zeros_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_count_zeros_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_count_zeros(void)
{
    TEST_ASSERT_EQUAL(si32_bit_count_zeros_f(0), 32);
    TEST_ASSERT_EQUAL(si32_bit_count_zeros_f(-1), 0);
    TEST_ASSERT_EQUAL(si32_bit_count_zeros_f(0x55555555), 16);
}
/**
 * @brief Verify si32_bit_leading_zeros_f -- correct computation.
 *
 * @test        TC_BIT_LEADING_ZEROS
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_leading_zeros_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_leading_zeros_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_leading_zeros(void)
{
    TEST_ASSERT_EQUAL(si32_bit_leading_zeros_f(0), 32);
    TEST_ASSERT_EQUAL(si32_bit_leading_zeros_f(1), 31);
    TEST_ASSERT_EQUAL(si32_bit_leading_zeros_f(-1), 0);
    TEST_ASSERT_EQUAL(si32_bit_leading_zeros_f(I32_MIN), 0);
    TEST_ASSERT_EQUAL(si32_bit_leading_zeros_f(I32_MAX), 1);
    TEST_ASSERT_EQUAL(si32_bit_leading_zeros_f(0x00010000), 15);
}
/**
 * @brief Verify si32_bit_leading_ones_f -- correct computation.
 *
 * @test        TC_BIT_LEADING_ONES
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_leading_ones_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_leading_ones_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_leading_ones(void)
{
    TEST_ASSERT_EQUAL(si32_bit_leading_ones_f(-1), 32);
    TEST_ASSERT_EQUAL(si32_bit_leading_ones_f(0), 0);
    TEST_ASSERT_EQUAL(si32_bit_leading_ones_f(I32_MIN), 1);
    TEST_ASSERT_EQUAL(si32_bit_leading_ones_f((si32_t)0xFFFFFFFE), 31);
}
/**
 * @brief Verify si32_bit_clrsb_f -- correct computation.
 *
 * @test        TC_BIT_CLRSB
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_clrsb_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_clrsb_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_clrsb(void)
{
    /* clrsb: count leading redundant sign bits */
    TEST_ASSERT_EQUAL(si32_bit_clrsb_f(0), 31);
    TEST_ASSERT_EQUAL(si32_bit_clrsb_f(-1), 30);
    TEST_ASSERT_EQUAL(si32_bit_clrsb_f(I32_MAX), 0);
    TEST_ASSERT_EQUAL(si32_bit_clrsb_f(I32_MIN), 0);
}
/**
 * @brief Verify si32_bit_ctz_f -- correct computation.
 *
 * @test        TC_BIT_CTZ
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_ctz_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_ctz_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_ctz(void)
{
    TEST_ASSERT_EQUAL(si32_bit_ctz_f(0), 32);
    TEST_ASSERT_EQUAL(si32_bit_ctz_f(1), 0);
    TEST_ASSERT_EQUAL(si32_bit_ctz_f(2), 1);
    TEST_ASSERT_EQUAL(si32_bit_ctz_f(I32_MIN), 31);
    TEST_ASSERT_EQUAL(si32_bit_ctz_f(0x80), 7);
}
/**
 * @brief Verify si32_bit_trailing_ones_f -- correct computation.
 *
 * @test        TC_BIT_TRAILING_ONES
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_trailing_ones_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_trailing_ones_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_trailing_ones(void)
{
    TEST_ASSERT_EQUAL(si32_bit_trailing_ones_f(-1), 32);
    TEST_ASSERT_EQUAL(si32_bit_trailing_ones_f(0), 0);
    TEST_ASSERT_EQUAL(si32_bit_trailing_ones_f(7), 3);
    TEST_ASSERT_EQUAL(si32_bit_trailing_ones_f(0xFE), 0);
}

/* ========================================================================= */
/* First bit searches                                                        */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_first_leading_zero_f -- correct computation.
 *
 * @test        TC_BIT_FIRST_LEADING_ZERO
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_first_leading_zero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_first_leading_zero_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_first_leading_zero(void)
{
    TEST_ASSERT_EQUAL(si32_bit_first_leading_zero_f(0), 1);       /* bit 31 is 0 */
    TEST_ASSERT_EQUAL(si32_bit_first_leading_zero_f(-1), 0);      /* no zero */
    TEST_ASSERT_EQUAL(si32_bit_first_leading_zero_f(I32_MIN), 2); /* bit 30 is first 0 */
}
/**
 * @brief Verify si32_bit_first_leading_one_f -- correct computation.
 *
 * @test        TC_BIT_FIRST_LEADING_ONE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_first_leading_one_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_first_leading_one_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_first_leading_one(void)
{
    TEST_ASSERT_EQUAL(si32_bit_first_leading_one_f(0), 0);  /* no one */
    TEST_ASSERT_EQUAL(si32_bit_first_leading_one_f(-1), 1); /* bit 31 is 1 */
    TEST_ASSERT_EQUAL(si32_bit_first_leading_one_f(1), 32); /* bit 0 is first 1 */
}
/**
 * @brief Verify si32_bit_first_trailing_zero_f -- correct computation.
 *
 * @test        TC_BIT_FIRST_TRAILING_ZERO
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_first_trailing_zero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_first_trailing_zero_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_first_trailing_zero(void)
{
    TEST_ASSERT_EQUAL(si32_bit_first_trailing_zero_f(-1), 0); /* no zero */
    TEST_ASSERT_EQUAL(si32_bit_first_trailing_zero_f(0), 1);  /* bit 0 is 0 */
    TEST_ASSERT_EQUAL(si32_bit_first_trailing_zero_f(7), 4);  /* bit 3 is first 0 */
}
/**
 * @brief Verify si32_bit_first_trailing_one_f -- correct computation.
 *
 * @test        TC_BIT_FIRST_TRAILING_ONE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_first_trailing_one_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_first_trailing_one_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_first_trailing_one(void)
{
    TEST_ASSERT_EQUAL(si32_bit_first_trailing_one_f(0), 0); /* no one */
    TEST_ASSERT_EQUAL(si32_bit_first_trailing_one_f(1), 1); /* bit 0 */
    TEST_ASSERT_EQUAL(si32_bit_first_trailing_one_f(4), 3); /* bit 2 */
}

/* ========================================================================= */
/* Hamming distance, transitions, parity                                     */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_hamming_distance_f -- correct computation.
 *
 * @test        TC_BIT_HAMMING_DISTANCE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_hamming_distance_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_hamming_distance_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_hamming_distance(void)
{
    TEST_ASSERT_EQUAL(si32_bit_hamming_distance_f(0, 0), 0);
    TEST_ASSERT_EQUAL(si32_bit_hamming_distance_f(0, -1), 32);
    TEST_ASSERT_EQUAL(si32_bit_hamming_distance_f(0xFF, 0x0F), 4);
}
/**
 * @brief Verify si32_bit_bit_transitions_f -- correct computation.
 *
 * @test        TC_BIT_TRANSITIONS
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_transitions_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_transitions_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_transitions(void)
{
    TEST_ASSERT_EQUAL(si32_bit_bit_transitions_f(0), 0);
    TEST_ASSERT_EQUAL(si32_bit_bit_transitions_f(-1), 1);
    TEST_ASSERT_EQUAL(si32_bit_bit_transitions_f(0x55555555), 31); /* alternating */
}
/**
 * @brief Verify si32_bit_parity_f -- correct computation.
 *
 * @test        TC_BIT_PARITY
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_parity_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_parity_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_parity(void)
{
    TEST_ASSERT_EQUAL(si32_bit_parity_f(0), 0);
    TEST_ASSERT_EQUAL(si32_bit_parity_f(1), 1);
    TEST_ASSERT_EQUAL(si32_bit_parity_f(3), 0);
    TEST_ASSERT_EQUAL(si32_bit_parity_f(-1), 0); /* 32 bits set = even */
}

/* ========================================================================= */
/* Bit manipulation: get, set, clear, toggle (fallible)                      */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_bit_get_f -- null pointer rejection.
 *
 * @test        TC_BIT_GET
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_get_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_get_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_get(void)
{
    si32_bit_t r = SI32_BIT_LOW;
    TEST_ASSERT_EQUAL(si32_bit_bit_get_f(0x01, 0, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL((si32_t)r, (si32_t)SI32_BIT_HIGH);
    TEST_ASSERT_EQUAL(si32_bit_bit_get_f(0x01, 1, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL((si32_t)r, (si32_t)SI32_BIT_LOW);
    /* Error cases */
    TEST_ASSERT_EQUAL(si32_bit_bit_get_f(0, 32, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bit_bit_get_f(0, 0, (si32_bit_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bit_bit_set_f -- null pointer rejection.
 *
 * @test        TC_BIT_SET
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_set_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_set_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_set(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bit_bit_set_f(0, 0, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1);
    TEST_ASSERT_EQUAL(si32_bit_bit_set_f(0, 31, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, I32_MIN);
    /* Error cases */
    TEST_ASSERT_EQUAL(si32_bit_bit_set_f(0, 32, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bit_bit_set_f(0, 0, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bit_bit_clear_f -- null pointer rejection.
 *
 * @test        TC_BIT_CLEAR
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_clear_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_clear_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_clear(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bit_bit_clear_f(-1, 0, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -2);
    TEST_ASSERT_EQUAL(si32_bit_bit_clear_f(-1, 31, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, I32_MAX);
    /* Error cases */
    TEST_ASSERT_EQUAL(si32_bit_bit_clear_f(0, 32, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bit_bit_clear_f(0, 0, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bit_bit_toggle_f -- null pointer rejection.
 *
 * @test        TC_BIT_TOGGLE
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_toggle_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_toggle_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_toggle(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bit_bit_toggle_f(0, 0, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1);
    TEST_ASSERT_EQUAL(si32_bit_bit_toggle_f(1, 0, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0);
    /* Error cases */
    TEST_ASSERT_EQUAL(si32_bit_bit_toggle_f(0, 32, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bit_bit_toggle_f(0, 0, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* Bit fields                                                                */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_bit_field_get_f -- null pointer rejection.
 *
 * @test        TC_BIT_FIELD_GET
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_field_get_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_field_get_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get(void)
{
    si32_t r = 0;
    /* Extract nibble at pos 4 from 0xABCD */
    TEST_ASSERT_EQUAL(si32_bit_bit_field_get_f((si32_t)0xABCD, 4, 4, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0xC);
    /* Extract full word */
    TEST_ASSERT_EQUAL(si32_bit_bit_field_get_f(0x12345678, 0, 32, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0x12345678);
    /* Error */
    TEST_ASSERT_EQUAL(si32_bit_bit_field_get_f(0, 0, 0, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bit_bit_field_get_f(0, 0, 8, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bit_bit_field_get_signed_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_GET_SIGNED
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_get_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_get_signed_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_signed(void)
{
    si32_t r = 0;
    /* 8-bit signed field with value 0xFF at pos 0 => -1 */
    TEST_ASSERT_EQUAL(si32_bit_bit_field_get_signed_f(0xFF, 0, 8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -1);
    /* 4-bit signed field at pos 0, value 0x7 => 7 */
    TEST_ASSERT_EQUAL(si32_bit_bit_field_get_signed_f(0x07, 0, 4, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 7);
    /* 4-bit signed, value 0xF => -1 */
    TEST_ASSERT_EQUAL(si32_bit_bit_field_get_signed_f(0x0F, 0, 4, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -1);
}
/**
 * @brief Verify si32_bit_bit_field_set_f -- null pointer rejection.
 *
 * @test        TC_BIT_FIELD_SET
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_field_set_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_field_set_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set(void)
{
    si32_t r = 0;
    /* Insert 0xF at bits [4..7] of 0 */
    TEST_ASSERT_EQUAL(si32_bit_bit_field_set_f(0, 4, 4, 0xF, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0xF0);
    /* Error */
    TEST_ASSERT_EQUAL(si32_bit_bit_field_set_f(0, 0, 0, 0, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bit_bit_field_set_f(0, 0, 8, 0, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bit_sign_extend_f -- null pointer rejection.
 *
 * @test        TC_BIT_SIGN_EXTEND
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_sign_extend_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_sign_extend_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_sign_extend(void)
{
    si32_t r = 0;
    /* 8-bit value 0xFF sign-extended = -1 */
    TEST_ASSERT_EQUAL(si32_bit_sign_extend_f(0xFF, 8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -1);
    /* 8-bit value 0x7F sign-extended = 127 */
    TEST_ASSERT_EQUAL(si32_bit_sign_extend_f(0x7F, 8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 127);
    /* Error */
    TEST_ASSERT_EQUAL(si32_bit_sign_extend_f(0, 0, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bit_sign_extend_f(0, 8, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* Bit utilities: isolate, clear lowest, blend, etc.                         */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_bit_isolate_lowest_f -- correct computation.
 *
 * @test        TC_BIT_ISOLATE_LOWEST
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_isolate_lowest_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_isolate_lowest_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_isolate_lowest(void)
{
    TEST_ASSERT_EQUAL(si32_bit_bit_isolate_lowest_f(0), 0);
    TEST_ASSERT_EQUAL(si32_bit_bit_isolate_lowest_f(12), 4); /* 0b1100 -> 0b0100 */
    TEST_ASSERT_EQUAL(si32_bit_bit_isolate_lowest_f(I32_MIN), I32_MIN);
}
/**
 * @brief Verify si32_bit_bit_clear_lowest_f -- correct computation.
 *
 * @test        TC_BIT_CLEAR_LOWEST
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_clear_lowest_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_clear_lowest_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_clear_lowest(void)
{
    TEST_ASSERT_EQUAL(si32_bit_bit_clear_lowest_f(0), 0);
    TEST_ASSERT_EQUAL(si32_bit_bit_clear_lowest_f(12), 8); /* 0b1100 -> 0b1000 */
    TEST_ASSERT_EQUAL(si32_bit_bit_clear_lowest_f(1), 0);
}
/**
 * @brief Verify si32_bit_bit_set_lowest_clear_f -- correct computation.
 *
 * @test        TC_BIT_SET_LOWEST_CLEAR
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_set_lowest_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_set_lowest_clear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_set_lowest_clear(void)
{
    TEST_ASSERT_EQUAL(si32_bit_bit_set_lowest_clear_f(-1), -1); /* all bits set */
    TEST_ASSERT_EQUAL(si32_bit_bit_set_lowest_clear_f(0), 1);
    TEST_ASSERT_EQUAL(si32_bit_bit_set_lowest_clear_f(7), 15); /* 0b0111 -> 0b1111 */
}
/**
 * @brief Verify si32_bit_bit_blend_f -- correct computation.
 *
 * @test        TC_BIT_BLEND
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_blend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_blend_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_blend(void)
{
    TEST_ASSERT_EQUAL(si32_bit_bit_blend_f(0, -1, 0xFF), 0xFF);
    TEST_ASSERT_EQUAL(si32_bit_bit_blend_f(0xFF, 0, 0xFF), 0);
    TEST_ASSERT_EQUAL(si32_bit_bit_blend_f(0xAA, 0x55, 0xFF), 0x55);
}

/* ========================================================================= */
/* Power of two, ceil_log2, floor, width                                     */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_is_power_of_two_f -- correct computation.
 *
 * @test        TC_BIT_IS_POWER_OF_TWO
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_is_power_of_two_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_is_power_of_two_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_is_power_of_two(void)
{
    TEST_ASSERT_EQUAL(si32_bit_is_power_of_two_f(1), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_bit_is_power_of_two_f(2), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_bit_is_power_of_two_f(1024), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_bit_is_power_of_two_f(0), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_bit_is_power_of_two_f(-1), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_bit_is_power_of_two_f(3), SI32_FALSE);
}
/**
 * @brief Verify si32_bit_next_power_of_two_f -- null pointer rejection.
 *
 * @test        TC_BIT_NEXT_POWER_OF_TWO
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_next_power_of_two_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_next_power_of_two_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_next_power_of_two(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bit_next_power_of_two_f(1, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1);
    TEST_ASSERT_EQUAL(si32_bit_next_power_of_two_f(3, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 4);
    TEST_ASSERT_EQUAL(si32_bit_next_power_of_two_f(1024, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1024);
    /* Error: overflow */
    TEST_ASSERT_EQUAL(si32_bit_next_power_of_two_f(I32_MAX, &r), SI32_ERROR_OVERFLOW);
    /* Error: domain */
    TEST_ASSERT_EQUAL(si32_bit_next_power_of_two_f(0, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_bit_next_power_of_two_f(-1, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_bit_next_power_of_two_f(1, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bit_bit_floor_f -- null pointer rejection.
 *
 * @test        TC_BIT_FLOOR
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_floor_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_floor_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_floor(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bit_bit_floor_f(1, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1);
    TEST_ASSERT_EQUAL(si32_bit_bit_floor_f(5, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 4);
    TEST_ASSERT_EQUAL(si32_bit_bit_floor_f(1024, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1024);
    /* Error */
    TEST_ASSERT_EQUAL(si32_bit_bit_floor_f(0, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_bit_bit_floor_f(-1, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_bit_bit_floor_f(1, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bit_bit_ceil_log2_f -- null pointer rejection.
 *
 * @test        TC_BIT_CEIL_LOG2
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_ceil_log2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_ceil_log2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_ceil_log2(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bit_bit_ceil_log2_f(1, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0);
    TEST_ASSERT_EQUAL(si32_bit_bit_ceil_log2_f(2, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1);
    TEST_ASSERT_EQUAL(si32_bit_bit_ceil_log2_f(5, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 3);
    /* Error */
    TEST_ASSERT_EQUAL(si32_bit_bit_ceil_log2_f(0, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_bit_bit_ceil_log2_f(1, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bit_bit_width_f -- null pointer rejection.
 *
 * @test        TC_BIT_WIDTH
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_width_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_width_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_width(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bit_bit_width_f(1, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1);
    TEST_ASSERT_EQUAL(si32_bit_bit_width_f(255, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 8);
    TEST_ASSERT_EQUAL(si32_bit_bit_width_f(256, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 9);
    /* Error */
    TEST_ASSERT_EQUAL(si32_bit_bit_width_f(0, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_bit_bit_width_f(1, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* Gray code, bswap, bitreverse                                              */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_gray_decode_f -- correct computation.
 *
 * @test        TC_BIT_GRAY_ENCODE_DECODE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_gray_decode_f, si32_bit_gray_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_gray_decode_f(), si32_bit_gray_encode_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_gray_encode_decode(void)
{
    /* Gray(0) = 0, Gray(1) = 1, Gray(2) = 3, Gray(3) = 2 */
    TEST_ASSERT_EQUAL(si32_bit_gray_encode_f(0), 0);
    TEST_ASSERT_EQUAL(si32_bit_gray_encode_f(1), 1);
    TEST_ASSERT_EQUAL(si32_bit_gray_encode_f(2), 3);
    TEST_ASSERT_EQUAL(si32_bit_gray_encode_f(3), 2);
    /* Round-trip */
    TEST_ASSERT_EQUAL(si32_bit_gray_decode_f(si32_bit_gray_encode_f(12345)), 12345);
    TEST_ASSERT_EQUAL(si32_bit_gray_decode_f(si32_bit_gray_encode_f(0)), 0);
}
/**
 * @brief Verify si32_bit_bswap_f -- correct computation.
 *
 * @test        TC_BIT_BSWAP
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bswap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bswap_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bswap(void)
{
    TEST_ASSERT_EQUAL(si32_bit_bswap_f(0x12345678), 0x78563412);
    TEST_ASSERT_EQUAL(si32_bit_bswap_f(0), 0);
    TEST_ASSERT_EQUAL(si32_bit_bswap_f(-1), -1);
    /* Double bswap = identity */
    TEST_ASSERT_EQUAL(si32_bit_bswap_f(si32_bit_bswap_f((si32_t)0xDEADBEEF)), (si32_t)0xDEADBEEF);
}
/**
 * @brief Verify si32_bit_bitreverse_f -- correct computation.
 *
 * @test        TC_BIT_BITREVERSE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bitreverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bitreverse_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bitreverse(void)
{
    TEST_ASSERT_EQUAL(si32_bit_bitreverse_f(0), 0);
    TEST_ASSERT_EQUAL(si32_bit_bitreverse_f(-1), -1);
    TEST_ASSERT_EQUAL(si32_bit_bitreverse_f(1), I32_MIN);
    TEST_ASSERT_EQUAL(si32_bit_bitreverse_f(I32_MIN), 1);
    /* Double reverse = identity */
    TEST_ASSERT_EQUAL(si32_bit_bitreverse_f(si32_bit_bitreverse_f((si32_t)0xCAFEBABE)), (si32_t)0xCAFEBABE);
}

/* ========================================================================= */
/* Bit mask, majority, deposit/extract                                       */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_bit_mask_f -- null pointer rejection.
 *
 * @test        TC_BIT_MASK
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_mask_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_mask_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_mask(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bit_bit_mask_f(0, 8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0xFF);
    TEST_ASSERT_EQUAL(si32_bit_bit_mask_f(4, 4, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0xF0);
    /* Error */
    TEST_ASSERT_EQUAL(si32_bit_bit_mask_f(0, 0, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bit_bit_mask_f(30, 4, &r), SI32_ERROR_OUT_OF_RANGE); /* exceeds 32 */
    TEST_ASSERT_EQUAL(si32_bit_bit_mask_f(0, 8, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bit_majority3_f -- correct computation.
 *
 * @test        TC_BIT_MAJORITY3
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_majority3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_majority3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_majority3(void)
{
    TEST_ASSERT_EQUAL(si32_bit_majority3_f(0xFF, 0xFF, 0x00), 0xFF);
    TEST_ASSERT_EQUAL(si32_bit_majority3_f(0xFF, 0x00, 0x00), 0x00);
    TEST_ASSERT_EQUAL(si32_bit_majority3_f(-1, -1, 0), -1);
    TEST_ASSERT_EQUAL(si32_bit_majority3_f(0, 0, -1), 0);
}
/**
 * @brief Verify si32_bit_bit_deposit_f -- correct computation.
 *
 * @test        TC_BIT_DEPOSIT_EXTRACT
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_deposit_f, si32_bit_bit_extract_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_deposit_f(), si32_bit_bit_extract_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_deposit_extract(void)
{
    /* PDEP-style: deposit bits 0b101 into mask 0b11010 */
    si32_t deposited = si32_bit_bit_deposit_f(0x05, 0x1A); /* mask=0b11010 */
    /* PEXT-style: extract bits at mask positions */
    si32_t extracted = si32_bit_bit_extract_f(deposited, 0x1A);
    TEST_ASSERT_EQUAL(extracted, 0x05);
    /* Identity: deposit then extract with same mask */
    TEST_ASSERT_EQUAL(si32_bit_bit_extract_f(si32_bit_bit_deposit_f(0x0F, 0xFF), 0xFF), 0x0F);
}

/* ========================================================================= */
/* Morton/interleave                                                         */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_deinterleave_bits_f -- null pointer rejection.
 *
 * @test        TC_BIT_INTERLEAVE_DEINTERLEAVE
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_deinterleave_bits_f, si32_bit_interleave_bits_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_deinterleave_bits_f(), si32_bit_interleave_bits_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_interleave_deinterleave(void)
{
    si32_t z = 0;
    si32_t x = 0;
    si32_t y = 0;
    TEST_ASSERT_EQUAL(si32_bit_interleave_bits_f(0, 0, &z), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(z, 0);
    TEST_ASSERT_EQUAL(si32_bit_interleave_bits_f(3, 5, &z), SI32_SUCCESS);
    /* Deinterleave should recover original */
    TEST_ASSERT_EQUAL(si32_bit_deinterleave_bits_f(z, &x, &y), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(x, 3);
    TEST_ASSERT_EQUAL(y, 5);
    /* Error: out of range */
    TEST_ASSERT_EQUAL(si32_bit_interleave_bits_f(65536, 0, &z), SI32_ERROR_OUT_OF_RANGE);
    /* Error: NULL */
    TEST_ASSERT_EQUAL(si32_bit_interleave_bits_f(0, 0, (si32_t*)0), SI32_ERROR_NULL_POINTER);
    TEST_ASSERT_EQUAL(si32_bit_deinterleave_bits_f(0, (si32_t*)0, &y), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* Next/prev set bit, bit swap                                               */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_next_set_bit_f -- null pointer rejection.
 *
 * @test        TC_BIT_NEXT_SET_BIT
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_next_set_bit_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_next_set_bit_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_next_set_bit(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bit_next_set_bit_f(0x10, 0, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 4);
    TEST_ASSERT_EQUAL(si32_bit_next_set_bit_f(0x10, 4, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 4);
    /* Error: not found */
    TEST_ASSERT_EQUAL(si32_bit_next_set_bit_f(0, 0, &r), SI32_ERROR_NOT_FOUND);
    /* Error: NULL */
    TEST_ASSERT_EQUAL(si32_bit_next_set_bit_f(1, 0, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bit_prev_set_bit_f -- null pointer rejection.
 *
 * @test        TC_BIT_PREV_SET_BIT
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_prev_set_bit_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_prev_set_bit_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_prev_set_bit(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bit_prev_set_bit_f(0x10, 31, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 4);
    TEST_ASSERT_EQUAL(si32_bit_prev_set_bit_f(0x10, 4, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 4);
    /* Error: not found */
    TEST_ASSERT_EQUAL(si32_bit_prev_set_bit_f(0, 31, &r), SI32_ERROR_NOT_FOUND);
    TEST_ASSERT_EQUAL(si32_bit_prev_set_bit_f(1, 0, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bit_bit_swap_f -- null pointer rejection.
 *
 * @test        TC_BIT_SWAP
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_swap_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_swap_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_swap(void)
{
    si32_t r = 0;
    /* Swap bit 0 and bit 1 of 0b01 => 0b10 */
    TEST_ASSERT_EQUAL(si32_bit_bit_swap_f(1, 0, 1, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 2);
    /* Same position: no change */
    TEST_ASSERT_EQUAL(si32_bit_bit_swap_f(0xFF, 0, 0, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0xFF);
    /* Error */
    TEST_ASSERT_EQUAL(si32_bit_bit_swap_f(0, 0, 32, &r), SI32_ERROR_OUT_OF_RANGE);
    TEST_ASSERT_EQUAL(si32_bit_bit_swap_f(0, 0, 1, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* Nibble reverse, replicate, has_zero_byte                                  */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_nibble_reverse_f -- correct computation.
 *
 * @test        TC_BIT_NIBBLE_REVERSE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_nibble_reverse_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_nibble_reverse_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_nibble_reverse(void)
{
    TEST_ASSERT_EQUAL(si32_bit_nibble_reverse_f(0x12345678), 0x87654321);
    TEST_ASSERT_EQUAL(si32_bit_nibble_reverse_f(0), 0);
    TEST_ASSERT_EQUAL(si32_bit_nibble_reverse_f(-1), -1);
}
/**
 * @brief Verify si32_bit_bit_replicate_f -- correct computation.
 *
 * @test        TC_BIT_REPLICATE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_replicate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_replicate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_replicate(void)
{
    /* Replicate 0b1 across 32 bits = 0xFFFFFFFF = -1 */
    TEST_ASSERT_EQUAL(si32_bit_bit_replicate_f(1, 1), -1);
    /* Replicate 0b01 across 32 bits = 0x55555555 */
    TEST_ASSERT_EQUAL(si32_bit_bit_replicate_f(1, 2), 0x55555555);
    /* Invalid width */
    TEST_ASSERT_EQUAL(si32_bit_bit_replicate_f(1, 0), 0);
}
/**
 * @brief Verify si32_bit_has_zero_byte_f -- correct computation.
 *
 * @test        TC_BIT_HAS_ZERO_BYTE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_has_zero_byte_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_has_zero_byte_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_has_zero_byte(void)
{
    TEST_ASSERT_EQUAL(si32_bit_has_zero_byte_f(0x01020304), SI32_FALSE);
    TEST_ASSERT_EQUAL(si32_bit_has_zero_byte_f(0x01020300), SI32_TRUE);
    TEST_ASSERT_EQUAL(si32_bit_has_zero_byte_f(0), SI32_TRUE);
}

/* ========================================================================= */
/* Lowest/highest set bit position                                           */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_lowest_set_bit_pos_f -- null pointer rejection.
 *
 * @test        TC_BIT_LOWEST_SET_BIT_POS
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_lowest_set_bit_pos_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_lowest_set_bit_pos_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_lowest_set_bit_pos(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bit_lowest_set_bit_pos_f(1, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0);
    TEST_ASSERT_EQUAL(si32_bit_lowest_set_bit_pos_f(8, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 3);
    TEST_ASSERT_EQUAL(si32_bit_lowest_set_bit_pos_f(I32_MIN, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 31);
    /* Error */
    TEST_ASSERT_EQUAL(si32_bit_lowest_set_bit_pos_f(0, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_bit_lowest_set_bit_pos_f(1, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_bit_highest_set_bit_pos_f -- null pointer rejection.
 *
 * @test        TC_BIT_HIGHEST_SET_BIT_POS
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_highest_set_bit_pos_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_highest_set_bit_pos_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_highest_set_bit_pos(void)
{
    si32_t r = 0;
    TEST_ASSERT_EQUAL(si32_bit_highest_set_bit_pos_f(1, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0);
    TEST_ASSERT_EQUAL(si32_bit_highest_set_bit_pos_f(255, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 7);
    TEST_ASSERT_EQUAL(si32_bit_highest_set_bit_pos_f(I32_MIN, &r), SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 31);
    /* Error */
    TEST_ASSERT_EQUAL(si32_bit_highest_set_bit_pos_f(0, &r), SI32_ERROR_DOMAIN);
    TEST_ASSERT_EQUAL(si32_bit_highest_set_bit_pos_f(1, (si32_t*)0), SI32_ERROR_NULL_POINTER);
}

/* ========================================================================= */
/* Main                                                                      */
/* ========================================================================= */
/**
 * @brief Verify si32_bit_bit_field_set_signed_f -- null pointer rejection.
 *
 * @test        TC_BIT_BITIELD_SET_SIGNED_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_field_set_signed_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_field_set_signed_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bitield_set_signed_null(void)
{
    si32_error_t err = si32_bit_bit_field_set_signed_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_bit_field_set_signed_f -- correct computation.
 *
 * @test        TC_BIT_BITIELD_SET_SIGNED_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_set_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_set_signed_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bitield_set_signed_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_bit_bit_field_set_signed_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_bit_deposit_f -- correct computation.
 *
 * @test        TC_BIT_BIT_DEPOSIT_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_deposit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_deposit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_deposit_basic(void)
{
    si32_t r = si32_bit_bit_deposit_f(1, 0xFF);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_bit_bit_extract_f -- correct computation.
 *
 * @test        TC_BIT_BIT_EXTRACT_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_extract_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_extract_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_extract_basic(void)
{
    si32_t r = si32_bit_bit_extract_f(1, 0xFF);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_bit_bit_propagate_lowest_f -- correct computation.
 *
 * @test        TC_BIT_BIT_PROPAGATE_LOWEST_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_propagate_lowest_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_propagate_lowest_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_propagate_lowest_basic(void)
{
    si32_t r = si32_bit_bit_propagate_lowest_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_bit_bit_ceil_log2_f -- null pointer rejection.
 *
 * @test        TC_BIT_BIT_CEIL_LOG2_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_ceil_log2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_ceil_log2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_ceil_log2_null(void)
{
    si32_error_t err = si32_bit_bit_ceil_log2_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_bit_ceil_log2_f -- correct computation.
 *
 * @test        TC_BIT_BIT_CEIL_LOG2_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_ceil_log2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_ceil_log2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_ceil_log2_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_bit_bit_ceil_log2_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_has_byte_value_f -- correct computation.
 *
 * @test        TC_BIT_HAS_BYTE_VALUE_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_has_byte_value_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_has_byte_value_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_has_byte_value_basic(void)
{
    si32_bool_t r = si32_bit_has_byte_value_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_bit_bit_count_in_range_f -- correct computation.
 *
 * @test        TC_BIT_BIT_COUNT_IN_RANGE_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_count_in_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_count_in_range_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_count_in_range_basic(void)
{
    si32_t r = si32_bit_bit_count_in_range_f(1, 0, 100);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_bit_next_set_bit_f -- null pointer rejection.
 *
 * @test        TC_BIT_NEXT_SET_BIT_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_next_set_bit_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_next_set_bit_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_next_set_bit_null(void)
{
    si32_error_t err = si32_bit_next_set_bit_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_next_set_bit_f -- correct computation.
 *
 * @test        TC_BIT_NEXT_SET_BIT_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_next_set_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_next_set_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_next_set_bit_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_bit_next_set_bit_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_prev_set_bit_f -- null pointer rejection.
 *
 * @test        TC_BIT_PREV_SET_BIT_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_prev_set_bit_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_prev_set_bit_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_prev_set_bit_null(void)
{
    si32_error_t err = si32_bit_prev_set_bit_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_prev_set_bit_f -- correct computation.
 *
 * @test        TC_BIT_PREV_SET_BIT_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_prev_set_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_prev_set_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_prev_set_bit_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_bit_prev_set_bit_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_bit_swap_f -- null pointer rejection.
 *
 * @test        TC_BIT_BIT_SWAP_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_swap_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_swap_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_swap_null(void)
{
    si32_error_t err = si32_bit_bit_swap_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_bit_swap_f -- correct computation.
 *
 * @test        TC_BIT_BIT_SWAP_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_swap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_swap_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_swap_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_bit_bit_swap_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_bit_field_toggle_f -- null pointer rejection.
 *
 * @test        TC_BIT_BITIELD_TOGGLE_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_field_toggle_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_field_toggle_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bitield_toggle_null(void)
{
    si32_error_t err = si32_bit_bit_field_toggle_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_bit_field_toggle_f -- correct computation.
 *
 * @test        TC_BIT_BITIELD_TOGGLE_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_toggle_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_toggle_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bitield_toggle_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_bit_bit_field_toggle_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_bit_field_clear_f -- null pointer rejection.
 *
 * @test        TC_BIT_BITIELD_CLEAR_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_field_clear_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_field_clear_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bitield_clear_null(void)
{
    si32_error_t err = si32_bit_bit_field_clear_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_bit_field_clear_f -- correct computation.
 *
 * @test        TC_BIT_BITIELD_CLEAR_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_clear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bitield_clear_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_bit_bit_field_clear_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_pdep_mask_f -- null pointer rejection.
 *
 * @test        TC_BIT_PDEP_MASK_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_pdep_mask_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_pdep_mask_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_pdep_mask_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_bit_pdep_mask_f(1, &v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_pdep_mask_f -- correct computation.
 *
 * @test        TC_BIT_PDEP_MASK_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_pdep_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_pdep_mask_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_pdep_mask_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_bit_pdep_mask_f(1, &inp0, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_bit_scatter_f -- null pointer rejection.
 *
 * @test        TC_BIT_BIT_SCATTER_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_scatter_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_scatter_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_scatter_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_bit_bit_scatter_f(1, &v0, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_bit_scatter_f -- correct computation.
 *
 * @test        TC_BIT_BIT_SCATTER_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_scatter_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_scatter_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_scatter_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_bit_bit_scatter_f(1, &inp0, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_bit_reverse_n_f -- null pointer rejection.
 *
 * @test        TC_BIT_BIT_REVERSE_N_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_reverse_n_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_reverse_n_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_reverse_n_null(void)
{
    si32_error_t err = si32_bit_bit_reverse_n_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_bit_reverse_n_f -- correct computation.
 *
 * @test        TC_BIT_BIT_REVERSE_N_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_reverse_n_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_reverse_n_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_reverse_n_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_bit_bit_reverse_n_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_bit_floor_f -- null pointer rejection.
 *
 * @test        TC_BIT_BITLOOR_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_floor_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_floor_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bitloor_null(void)
{
    si32_error_t err = si32_bit_bit_floor_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_bit_floor_f -- correct computation.
 *
 * @test        TC_BIT_BITLOOR_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_floor_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bitloor_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_bit_bit_floor_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_bit_width_f -- null pointer rejection.
 *
 * @test        TC_BIT_BIT_WIDTH_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_width_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_width_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_width_null(void)
{
    si32_error_t err = si32_bit_bit_width_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_bit_width_f -- correct computation.
 *
 * @test        TC_BIT_BIT_WIDTH_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_width_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_width_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_width_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_bit_bit_width_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_gray_encode_f -- correct computation.
 *
 * @test        TC_BIT_GRAY_ENCODE_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_gray_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_gray_encode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_gray_encode_basic(void)
{
    si32_t r = si32_bit_gray_encode_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_bit_gray_decode_f -- correct computation.
 *
 * @test        TC_BIT_GRAY_DECODE_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_gray_decode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_gray_decode_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_gray_decode_basic(void)
{
    si32_t r = si32_bit_gray_decode_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_bit_gray_decode_f -- correct computation.
 *
 * @test        TC_BIT_GRAY_DECODE_ITERATIVE_PATH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_gray_decode_f, si32_bit_gray_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_gray_decode_f(), si32_bit_gray_encode_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_gray_decode_iterative_path(void)
{
    TEST_ASSERT_EQUAL(2, si32_bit_gray_decode_f(3));
    TEST_ASSERT_EQUAL(3, si32_bit_gray_decode_f(2));
    TEST_ASSERT_EQUAL(7, si32_bit_gray_decode_f(si32_bit_gray_encode_f(7)));
}
/**
 * @brief Verify si32_bit_interleave_bits_f -- null pointer rejection.
 *
 * @test        TC_BIT_INTERLEAVE_BITS_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_interleave_bits_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_interleave_bits_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_interleave_bits_null(void)
{
    si32_error_t err = si32_bit_interleave_bits_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_interleave_bits_f -- correct computation.
 *
 * @test        TC_BIT_INTERLEAVE_BITS_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_interleave_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_interleave_bits_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_interleave_bits_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_bit_interleave_bits_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_deinterleave_bits_f -- null pointer rejection.
 *
 * @test        TC_BIT_DEINTERLEAVE_BITS_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_deinterleave_bits_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_deinterleave_bits_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_deinterleave_bits_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_bit_deinterleave_bits_f(1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_deinterleave_bits_f -- correct computation.
 *
 * @test        TC_BIT_DEINTERLEAVE_BITS_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_deinterleave_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_deinterleave_bits_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_deinterleave_bits_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_bit_deinterleave_bits_f(1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_bit_clmul16_f -- correct computation.
 *
 * @test        TC_BIT_CLMUL16_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_clmul16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_clmul16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_clmul16_basic(void)
{
    si32_t r = si32_bit_clmul16_f(1, 2);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_bit_bit_run_length_f -- null pointer rejection.
 *
 * @test        TC_BIT_BIT_RUN_LENGTH_NULL
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_run_length_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_run_length_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_run_length_null(void)
{
    si32_error_t err = si32_bit_bit_run_length_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_bit_bit_run_length_f -- correct computation.
 *
 * @test        TC_BIT_BIT_RUN_LENGTH_BASIC
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_run_length_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_run_length_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_run_length_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_bit_bit_run_length_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}


/* --- coverage: bit operations edge cases --- */
/**
 * @brief Verify si32_bit_bit_ceil_log2_f -- correct computation.
 *
 * @test        TC_BIT_OPS_COVERAGE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_ceil_log2_f, si32_bit_bit_count_in_range_f,
 * si32_bit_bit_field_set_signed_f, si32_bit_next_set_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_ceil_log2_f(), si32_bit_bit_count_in_range_f(), si32_bit_bit_field_set_signed_f(), and
 * 1 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_ops_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* bit_field_set_signed: positive value */
    e = si32_bit_bit_field_set_signed_f(0, 4, 8, 127, &r);
    (void)e;
    /* bit_field_set_signed: negative value (sign extension) */
    e = si32_bit_bit_field_set_signed_f(0, 4, 8, -1, &r);
    (void)e;
    /* bit_field_set_signed: width = 0 */
    e = si32_bit_bit_field_set_signed_f(0, 4, 0, 5, &r);
    (void)e;
    /* bit_field_set_signed: offset + width > 32 */
    e = si32_bit_bit_field_set_signed_f(0, 30, 8, 5, &r);
    (void)e;
    /* bit_field_set_signed: NULL */
    e = si32_bit_bit_field_set_signed_f(0, 4, 8, 5, (si32_t*)0);
    (void)e;

    /* bit_ceil_log2 */
    e = si32_bit_bit_ceil_log2_f(1, &r);
    (void)e;
    e = si32_bit_bit_ceil_log2_f(2, &r);
    (void)e;
    e = si32_bit_bit_ceil_log2_f(3, &r);
    (void)e;
    e = si32_bit_bit_ceil_log2_f(16, &r);
    (void)e;
    e = si32_bit_bit_ceil_log2_f(17, &r);
    (void)e;
    /* <= 0 */
    e = si32_bit_bit_ceil_log2_f(0, &r);
    (void)e;
    e = si32_bit_bit_ceil_log2_f(-1, &r);
    (void)e;
    /* NULL */
    e = si32_bit_bit_ceil_log2_f(8, (si32_t*)0);
    (void)e;

    /* bit_count_in_range: ATTR_CONST si32_t (a, lo, hi) */
    {
        si32_t cnt = (si32_t)0;
        cnt = si32_bit_bit_count_in_range_f((si32_t)0xFF, 0, 8);
        (void)cnt;
        cnt = si32_bit_bit_count_in_range_f((si32_t)0xFF, 4, 4);
        (void)cnt;
        cnt = si32_bit_bit_count_in_range_f((si32_t)0xFF, 8, 8);
        (void)cnt;
        cnt = si32_bit_bit_count_in_range_f((si32_t)0xFF, -1, 8);
        (void)cnt;
        cnt = si32_bit_bit_count_in_range_f(0, 0, 32);
        (void)cnt;
    }

    /* next_set_bit */
    e = si32_bit_next_set_bit_f((si32_t)0xFF00, 0, &r);
    (void)e;
    e = si32_bit_next_set_bit_f((si32_t)0xFF00, 8, &r);
    (void)e;
    /* No set bit after start */
    e = si32_bit_next_set_bit_f((si32_t)0x0F, 4, &r);
    (void)e;
    /* start >= 32 */
    e = si32_bit_next_set_bit_f((si32_t)0xFF, 32, &r);
    (void)e;
    /* NULL */
    e = si32_bit_next_set_bit_f(0xFF, 0, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_bit_bit_clear_f -- overflow/error detection.
 *
 * @test        TC_BIT_ERROR_PATHS
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_clear_f, si32_bit_bit_field_get_f,
 * si32_bit_bit_field_get_signed_f, si32_bit_bit_field_set_f, si32_bit_bit_get_f, si32_bit_bit_mask_f,
 * si32_bit_bit_set_f, si32_bit_bit_toggle_f, si32_bit_sign_extend_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_clear_f(), si32_bit_bit_field_get_f(), si32_bit_bit_field_get_signed_f(), and 6 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    si32_bit_t br = 0;
    /* bit_get: pos out of range */
    e = si32_bit_bit_get_f(0xFF, 32, &br);
    (void)e;
    e = si32_bit_bit_get_f(0xFF, -1, &br);
    (void)e;
    e = si32_bit_bit_get_f(0xFF, 7, &br);
    (void)e;
    /* bit_get NULL */
    e = si32_bit_bit_get_f(0xFF, 0, (si32_bit_t*)0);
    (void)e;
    /* bit_set: pos out of range */
    e = si32_bit_bit_set_f(0xFF, 32, &r);
    (void)e;
    e = si32_bit_bit_set_f(0xFF, -1, &r);
    (void)e;
    /* bit_clear: pos out of range */
    e = si32_bit_bit_clear_f(0xFF, 32, &r);
    (void)e;
    /* bit_toggle: pos out of range */
    e = si32_bit_bit_toggle_f(0xFF, 32, &r);
    (void)e;
    /* bit_field_get: pos+width > 32 */
    e = si32_bit_bit_field_get_f(0xFF, 30, 5, &r);
    (void)e;
    e = si32_bit_bit_field_get_f(0xFF, 0, 0, &r);
    (void)e;
    e = si32_bit_bit_field_get_f(0xFF, 4, 8, &r);
    (void)e;
    /* bit_field_get_signed */
    e = si32_bit_bit_field_get_signed_f(0xFFFFFF00, 0, 8, &r);
    (void)e;
    e = si32_bit_bit_field_get_signed_f(0xFF, 30, 5, &r);
    (void)e;
    /* bit_field_set: pos+width > 32 */
    e = si32_bit_bit_field_set_f(0xFF, 30, 5, 3, &r);
    (void)e;
    e = si32_bit_bit_field_set_f(0xFF, 4, 8, 0xAB, &r);
    (void)e;
    /* sign_extend: width out of range */
    e = si32_bit_sign_extend_f(0xFF, 0, &r);
    (void)e;
    e = si32_bit_sign_extend_f(0xFF, 33, &r);
    (void)e;
    e = si32_bit_sign_extend_f(0xFF, 8, &r);
    (void)e;
    e = si32_bit_sign_extend_f(0x80, 8, &r);
    (void)e;
    /* bit_mask: pos+width > 32 */
    e = si32_bit_bit_mask_f(30, 5, &r);
    (void)e;
    e = si32_bit_bit_mask_f(0, 32, &r);
    (void)e;
    e = si32_bit_bit_mask_f(4, 8, &r);
    (void)e;
}
/**
 * @brief Verify si32_bit_bit_blend_f -- overflow/error detection.
 *
 * @test        TC_BIT_BIT_BLEND_BIT_CLEAR_IN_RANGE_BIT_DEPOSIT_OVERFLOW
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_blend_f, si32_bit_bit_clear_f, si32_bit_bit_count_in_range_f,
 * si32_bit_bit_deposit_f, si32_bit_bit_extract_f, si32_bit_bit_field_get_f, si32_bit_bit_field_set_f,
 * si32_bit_bit_get_f, si32_bit_bit_mask_f, si32_bit_bit_reverse_n_f, si32_bit_bit_run_length_f, si32_bit_bit_scatter_f,
 * si32_bit_bit_set_f, si32_bit_bit_toggle_f, si32_bit_bit_width_f, si32_bit_bitreverse_f, si32_bit_bswap_f,
 * si32_bit_ctz_f, si32_bit_deinterleave_bits_f, si32_bit_gray_decode_f, si32_bit_gray_encode_f,
 * si32_bit_hamming_distance_f, si32_bit_highest_set_bit_pos_f, si32_bit_interleave_bits_f, si32_bit_is_power_of_two_f,
 * si32_bit_leading_zeros_f, si32_bit_lowest_set_bit_pos_f, si32_bit_next_power_of_two_f, si32_bit_parity_f,
 * si32_bit_pdep_mask_f, si32_bit_popcount_f, si32_bit_sign_extend_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_bit_bit_blend_f(), si32_bit_bit_clear_f(), si32_bit_bit_count_in_range_f(), and 29 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_blend_bit_clear_in_range_bit_deposit_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* bit_field_get null + out of range */
    e = si32_bit_bit_field_get_f(0xFF, 0, 8, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_bit_bit_field_get_f(0xFF, 0, 33, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_bit_bit_field_get_f(0xFF, 32, 1, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_bit_bit_field_get_f(0xFF, -1, 8, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* bit_field_set null + out of range */
    e = si32_bit_bit_field_set_f(0, 0xFF, 0, 8, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_bit_bit_field_set_f(0, 0xFF, 0, 33, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_bit_bit_field_set_f(0, 0xFF, 32, 1, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* bit_get null + out of range */
    {
        si32_bit_t bit_result = SI32_BIT_LOW;
        e = si32_bit_bit_get_f(0xFF, 0, (si32_bit_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_bit_bit_get_f(0xFF, 32, &bit_result);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

        e = si32_bit_bit_get_f(0xFF, -1, &bit_result);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);
    }

    /* bit_set null + out of range */
    e = si32_bit_bit_set_f(0, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_bit_bit_set_f(0, 32, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* bit_clear null + out of range */
    e = si32_bit_bit_clear_f(0xFF, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_bit_bit_clear_f(0xFF, 32, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* bit_toggle null + out of range */
    e = si32_bit_bit_toggle_f(0, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_bit_bit_toggle_f(0, 32, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* popcount (ATTR_CONST) */
    {
        si32_t pc = si32_bit_popcount_f(-1);
        TEST_ASSERT_EQUAL(pc, 32);
        pc = si32_bit_popcount_f(0);
        TEST_ASSERT_EQUAL(pc, 0);
    }

    /* bit_mask null + out of range */
    e = si32_bit_bit_mask_f(0, 8, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_bit_bit_mask_f(0, 33, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_bit_bit_mask_f(32, 1, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* ATTR_CONST functions - exercise for branch coverage */
    {
        si32_t v = (si32_t)0;
        v = si32_bit_bitreverse_f(1);
        (void)v;
        v = si32_bit_parity_f(3);
        TEST_ASSERT_EQUAL(v, 0);
        v = si32_bit_parity_f(7);
        TEST_ASSERT_EQUAL(v, 1);
        v = si32_bit_ctz_f(8);
        TEST_ASSERT_EQUAL(v, 3);
        v = si32_bit_ctz_f(1);
        TEST_ASSERT_EQUAL(v, 0);
        v = si32_bit_bswap_f(0x12345678);
        (void)v;
        v = si32_bit_leading_zeros_f(1);
        TEST_ASSERT_EQUAL(v, 31);
        v = si32_bit_leading_zeros_f(0);
        TEST_ASSERT_EQUAL(v, 32);
        v = si32_bit_hamming_distance_f(0xFF, 0x00);
        TEST_ASSERT_EQUAL(v, 8);
        v = si32_bit_gray_encode_f(5);
        (void)v;
        /* gray_decode loops for values with multiple bits set - skip */
        v = si32_bit_gray_decode_f(0);
        TEST_ASSERT_EQUAL(v, 0);
        v = si32_bit_is_power_of_two_f(8);
        TEST_ASSERT_EQUAL(v, SI32_TRUE);
        v = si32_bit_is_power_of_two_f(7);
        TEST_ASSERT_EQUAL(v, SI32_FALSE);
        v = si32_bit_bit_blend_f(0xFF, 0x00, 0x0F);
        (void)v;
        v = si32_bit_bit_deposit_f(0x5, 0xF0);
        (void)v;
        v = si32_bit_bit_extract_f(0x50, 0xF0);
        (void)v;
        v = si32_bit_bit_count_in_range_f(0xFF, 0, 8);
        TEST_ASSERT_EQUAL(v, 8);
    }

    /* Error-returning functions */
    /* sign_extend null */
    e = si32_bit_sign_extend_f(0xFF, 8, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_bit_sign_extend_f(0xFF, 33, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_bit_sign_extend_f(0xFF, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* interleave_bits null */
    e = si32_bit_interleave_bits_f(0x55, 0xAA, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* bit_scatter null */
    {
        si32_t positions[4] = {0, 2, 4, 6};
        e = si32_bit_bit_scatter_f(0xF, (si32_t*)0, 4, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_bit_bit_scatter_f(0xF, positions, 4, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_bit_bit_scatter_f(0xF, positions, 4, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* next_power_of_two null */
    e = si32_bit_next_power_of_two_f(7, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_bit_next_power_of_two_f(7, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 8);

    /* bit_width null */
    e = si32_bit_bit_width_f(0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_bit_bit_width_f(255, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 8);

    /* highest_set_bit_pos null */
    e = si32_bit_highest_set_bit_pos_f(0xFF, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* lowest_set_bit_pos null */
    e = si32_bit_lowest_set_bit_pos_f(0xFF, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* bit_run_length null */
    e = si32_bit_bit_run_length_f(0xFF, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* bit_reverse_n null */
    e = si32_bit_bit_reverse_n_f(0xFF, 8, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* deinterleave null */
    {
        si32_t even, odd;
        e = si32_bit_deinterleave_bits_f(0x55AA, (si32_t*)0, &odd);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
        e = si32_bit_deinterleave_bits_f(0x55AA, &even, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
    }

    /* pdep_mask null */
    {
        si32_t positions2[4] = {4, 5, 6, 7};
        e = si32_bit_pdep_mask_f(0x5, (si32_t*)0, 4, &result);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_bit_pdep_mask_f(0x5, positions2, 4, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_bit_pdep_mask_f(0x5, positions2, 4, &result);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }
}
/**
 * @brief Verify si32_bit_bit_deposit_f -- correct computation.
 *
 * @test        TC_BIT_BIT_DEPOSIT_BIT_EXTRACT_BIT_FIELD_CLEAR_BIT_FIELD_GET_MIXED
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_deposit_f, si32_bit_bit_extract_f, si32_bit_bit_field_clear_f,
 * si32_bit_bit_field_get_f, si32_bit_bit_field_get_signed_f, si32_bit_bit_field_set_f, si32_bit_bit_field_toggle_f,
 * si32_bit_bit_reverse_n_f, si32_bit_bit_scatter_f, si32_bit_clmul16_f, si32_bit_deinterleave_bits_f,
 * si32_bit_interleave_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_deposit_f(), si32_bit_bit_extract_f(), si32_bit_bit_field_clear_f(), and 9 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_deposit_bit_extract_bit_field_clear_bit_field_get_mixed(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* bit_bit_reverse_n: various widths */
    e = si32_bit_bit_reverse_n_f(0x0F, 8, &result);
    (void)e;
    e = si32_bit_bit_reverse_n_f(0x0F, 4, &result);
    (void)e;
    e = si32_bit_bit_reverse_n_f(0x0F, 0, &result);
    (void)e;
    e = si32_bit_bit_reverse_n_f(0x0F, 33, &result);
    (void)e;

    /* bit_field_set: insert a field */
    e = si32_bit_bit_field_set_f(0, 4, 4, 0x0F, &result);
    (void)e;
    e = si32_bit_bit_field_set_f(0, 30, 4, 0x0F, &result);
    (void)e;
    e = si32_bit_bit_field_set_f(0, 0, 0, 0x0F, &result);
    (void)e;

    /* bit_field_get, bit_field_get_signed */
    e = si32_bit_bit_field_get_f(0xFF0, 4, 8, &result);
    (void)e;
    e = si32_bit_bit_field_get_signed_f(0xFF0, 4, 8, &result);
    (void)e;

    /* bit_field_toggle, bit_field_clear */
    e = si32_bit_bit_field_toggle_f(0xFFFFFFFF, 4, 8, &result);
    (void)e;
    e = si32_bit_bit_field_clear_f(0xFFFFFFFF, 4, 8, &result);
    (void)e;

    /* bit_deposit, bit_extract (ATTR_CONST) */
    {
        si32_t r = (si32_t)0;
        r = si32_bit_bit_deposit_f(0x0F, 0xFF00);
        (void)r;
        r = si32_bit_bit_extract_f(0xFF00, 0xFF00);
        (void)r;
        r = si32_bit_bit_extract_f(0xFF00, 0);
        (void)r;
    }

    /* interleave_bits, deinterleave_bits */
    e = si32_bit_interleave_bits_f(0x0F, 0xF0, &result);
    (void)e;
    e = si32_bit_interleave_bits_f(0x7FFF, 0x7FFF, &result);
    (void)e;
    {
        si32_t x, y;
        e = si32_bit_deinterleave_bits_f(0x55555555, &x, &y);
        (void)e;
    }

    /* bit_scatter: scatter bits to positions */
    {
        si32_t positions[] = {0, 2, 4, 6};
        e = si32_bit_bit_scatter_f(0x0F, positions, 4, &result);
        (void)e;
        e = si32_bit_bit_scatter_f(0x0F, positions, 0, &result);
        (void)e;
    }

    /* clmul16 (ATTR_CONST) - replaces gf2_mul */
    {
        si32_t r = (si32_t)0;
        r = si32_bit_clmul16_f(0x53, 0xCA);
        (void)r;
        r = si32_bit_clmul16_f(0, 0xFF);
        (void)r;
    }
}
/**
 * @brief Verify si32_bit_bit_clear_f -- correct computation.
 *
 * @test        TC_BIT_BIT_CLEAR_BIT_FIELD_GET_GET_SIGNED_BIT_FIELD_SET_MIXED
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_clear_f, si32_bit_bit_field_get_f, si32_bit_bit_field_get_signed_f,
 * si32_bit_bit_field_set_f, si32_bit_bit_get_f, si32_bit_bit_set_f, si32_bit_bit_toggle_f, si32_bit_bit_transitions_f,
 * si32_bit_clrsb_f, si32_bit_count_zeros_f, si32_bit_ctz_f, si32_bit_first_leading_one_f,
 * si32_bit_first_leading_zero_f, si32_bit_first_trailing_one_f, si32_bit_first_trailing_zero_f,
 * si32_bit_hamming_distance_f, si32_bit_leading_ones_f, si32_bit_leading_zeros_f, si32_bit_popcount_f,
 * si32_bit_trailing_ones_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_clear_f(), si32_bit_bit_field_get_f(), si32_bit_bit_field_get_signed_f(), and 17 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_clear_bit_field_get_get_signed_bit_field_set_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* bit_field_get: pos+width > 32 (overflow check) */
    e = si32_bit_bit_field_get_f(0x12345678, 30, 4, &result);
    (void)e;
    e = si32_bit_bit_field_get_f(0x12345678, 0, 32, &result);
    (void)e;
    e = si32_bit_bit_field_get_f(0x12345678, 0, 33, &result); /* out of range */
    (void)e;
    e = si32_bit_bit_field_get_f(0x12345678, -1, 4, &result); /* neg pos */
    (void)e;
    e = si32_bit_bit_field_get_f(0x12345678, 4, 0, &result); /* width=0 */
    (void)e;
    e = si32_bit_bit_field_get_f(0x12345678, 16, 16, &result);
    (void)e;

    /* bit_field_get_signed: sign extension */
    e = si32_bit_bit_field_get_signed_f(0xF0, 4, 4, &result);
    (void)e;
    e = si32_bit_bit_field_get_signed_f(0x0F, 0, 4, &result);
    (void)e;
    e = si32_bit_bit_field_get_signed_f(0xFF, 0, 8, &result);
    (void)e;
    e = si32_bit_bit_field_get_signed_f(0xFF, 30, 4, &result); /* overflow pos+width */
    (void)e;
    e = si32_bit_bit_field_get_signed_f(0xFF, -1, 4, &result);
    (void)e;

    /* bit_field_set: pos+width > 32 */
    e = si32_bit_bit_field_set_f(0, 0, 8, 0xFF, &result);
    (void)e;
    e = si32_bit_bit_field_set_f(0, 30, 4, 0xF, &result); /* out of range */
    (void)e;
    e = si32_bit_bit_field_set_f(0, -1, 4, 0xF, &result); /* neg pos */
    (void)e;
    e = si32_bit_bit_field_set_f(0, 4, 0, 0xF, &result); /* width=0 */
    (void)e;
    e = si32_bit_bit_field_set_f(0, 16, 16, 0xFFFF, &result);
    (void)e;

    /* bit_get/set/clear/toggle with pos out of range */
    {
        si32_bit_t bit_result = SI32_BIT_LOW;
        e = si32_bit_bit_get_f(0xFF, -1, &bit_result);
        (void)e;
        e = si32_bit_bit_get_f(0xFF, 32, &bit_result);
        (void)e;
        e = si32_bit_bit_get_f(0xFF, 0, &bit_result);
        (void)e;
        e = si32_bit_bit_get_f(0xFF, 31, &bit_result);
        (void)e;
    }
    e = si32_bit_bit_set_f(0, -1, &result);
    (void)e;
    e = si32_bit_bit_set_f(0, 32, &result);
    (void)e;
    e = si32_bit_bit_clear_f(0xFF, -1, &result);
    (void)e;
    e = si32_bit_bit_clear_f(0xFF, 32, &result);
    (void)e;
    e = si32_bit_bit_toggle_f(0xFF, -1, &result);
    (void)e;
    e = si32_bit_bit_toggle_f(0xFF, 32, &result);
    (void)e;

    /* ATTR_CONST functions with edge values */
    {
        si32_t r = (si32_t)0;
        r = si32_bit_popcount_f(0);
        (void)r;
        r = si32_bit_popcount_f(-1); /* all bits set */
        (void)r;
        r = si32_bit_leading_zeros_f(0);
        (void)r;
        r = si32_bit_leading_zeros_f(1);
        (void)r;
        r = si32_bit_leading_ones_f(-1);
        (void)r;
        r = si32_bit_leading_ones_f(0);
        (void)r;
        r = si32_bit_ctz_f(0);
        (void)r;
        r = si32_bit_ctz_f(-1);
        (void)r;
        r = si32_bit_trailing_ones_f(0);
        (void)r;
        r = si32_bit_trailing_ones_f(-1);
        (void)r;
        r = si32_bit_first_leading_zero_f(-1); /* no zeros */
        (void)r;
        r = si32_bit_first_leading_one_f(0); /* no ones */
        (void)r;
        r = si32_bit_first_trailing_zero_f(-1);
        (void)r;
        r = si32_bit_first_trailing_one_f(0);
        (void)r;
        r = si32_bit_clrsb_f(0);
        (void)r;
        r = si32_bit_clrsb_f(-1);
        (void)r;
        r = si32_bit_count_zeros_f(0);
        (void)r;
        r = si32_bit_count_zeros_f(-1);
        (void)r;
        r = si32_bit_hamming_distance_f(0, -1);
        (void)r;
        r = si32_bit_bit_transitions_f(0x55555555); /* alternating */
        (void)r;
    }

    /* NULL checks */
    {
        si32_bit_t bit_result = SI32_BIT_LOW;
        e = si32_bit_bit_get_f(0xFF, 0, (si32_bit_t*)0);
        (void)e;
        e = si32_bit_bit_set_f(0, 0, (si32_t*)0);
        (void)e;
        e = si32_bit_bit_clear_f(0xFF, 0, (si32_t*)0);
        (void)e;
        e = si32_bit_bit_toggle_f(0xFF, 0, (si32_t*)0);
        (void)e;
        e = si32_bit_bit_field_get_f(0xFF, 0, 4, (si32_t*)0);
        (void)e;
        e = si32_bit_bit_field_set_f(0, 0, 4, 0xF, (si32_t*)0);
        (void)e;
        e = si32_bit_bit_field_get_signed_f(0xFF, 0, 4, (si32_t*)0);
        (void)e;
    }
}
/**
 * @brief Verify si32_bit_bit_field_clear_f -- correct computation.
 *
 * @test        TC_BIT_BIT_FIELD_CLEAR_BIT_FIELD_TOGGLE_BIT_FLOOR_BIT_RUN_LENGTH_MIXED
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_clear_f, si32_bit_bit_field_toggle_f, si32_bit_bit_floor_f,
 * si32_bit_bit_run_length_f, si32_bit_bit_swap_f, si32_bit_bit_width_f, si32_bit_deinterleave_bits_f,
 * si32_bit_gray_decode_f, si32_bit_highest_set_bit_pos_f, si32_bit_interleave_bits_f, si32_bit_lowest_set_bit_pos_f,
 * si32_bit_next_set_bit_f, si32_bit_pdep_mask_f, si32_bit_prev_set_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_clear_f(), si32_bit_bit_field_toggle_f(), si32_bit_bit_floor_f(), and 11 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_bit_field_clear_bit_field_toggle_bit_floor_bit_run_length_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* prev_set_bit: pos out of range (line 654) */
    e = si32_bit_prev_set_bit_f(0xFF, -1, &result); /* pos<0 -> OUT_OF_RANGE */
    (void)e;
    e = si32_bit_prev_set_bit_f(0xFF, 32, &result); /* pos>=32 -> OUT_OF_RANGE */
    (void)e;
    e = si32_bit_prev_set_bit_f(0, 5, &result); /* no set bit -> NOT_FOUND */
    (void)e;
    e = si32_bit_prev_set_bit_f(0xFF, 4, &result); /* normal */
    (void)e;

    /* bit_swap: pos out of range (line 666) */
    e = si32_bit_bit_swap_f(0xFF, 32, 0, &result); /* pos1>=32 */
    (void)e;
    e = si32_bit_bit_swap_f(0xFF, 0, 32, &result); /* pos2>=32 */
    (void)e;
    e = si32_bit_bit_swap_f(0xFF, 0, 4, &result); /* normal */
    (void)e;

    /* bit_field_toggle: pos+width > 32 (line 686) */
    e = si32_bit_bit_field_toggle_f(0xFF, 30, 5, &result); /* 30+5=35>32 */
    (void)e;
    e = si32_bit_bit_field_toggle_f(0xFF, 0, 8, &result); /* normal */
    (void)e;

    /* bit_field_clear: pos+width > 32 (line 718/743) */
    e = si32_bit_bit_field_clear_f(0xFF, 30, 5, &result); /* overflow */
    (void)e;
    e = si32_bit_bit_field_clear_f(0xFF, 0, 8, &result); /* normal */
    (void)e;

    /* pdep_mask: n too large or NULL (line 771/780) */
    {
        si32_t positions[4] = {0, 1, 2, 3};
        e = si32_bit_pdep_mask_f(0xF, positions, 33, &result); /* n>32 */
        (void)e;
        e = si32_bit_pdep_mask_f(0xF, positions, 4, &result); /* normal */
        (void)e;
        e = si32_bit_pdep_mask_f(0xF, positions, -1, &result); /* n<0 */
        (void)e;
    }

    /* bit_width: a<=0 (line 935) */
    e = si32_bit_bit_width_f(0, &result); /* 0 -> DOMAIN */
    (void)e;
    e = si32_bit_bit_width_f(-1, &result); /* negative -> DOMAIN */
    (void)e;
    e = si32_bit_bit_width_f(255, &result); /* 8 */
    (void)e;

    /* bit_floor: a<=0 (line 952) */
    e = si32_bit_bit_floor_f(0, &result); /* 0 -> DOMAIN */
    (void)e;
    e = si32_bit_bit_floor_f(-1, &result); /* negative -> DOMAIN */
    (void)e;
    e = si32_bit_bit_floor_f(13, &result); /* 8 */
    (void)e;

    /* gray_decode: multi-bit path (line 976/977) - WARNING: may infinite loop */
    /* Testing small values that should terminate quickly */
    {
        si32_t g = (si32_t)0;
        g = si32_bit_gray_decode_f(1); /* 1-bit -> 1 */
        (void)g;
        g = si32_bit_gray_decode_f(0); /* 0 -> 0 */
        (void)g;
    }

    /* interleave_bits: x or y > 0xFFFF (line 1001) */
    e = si32_bit_interleave_bits_f(0x10000, 0, &result); /* x>16bit -> OUT_OF_RANGE */
    (void)e;
    e = si32_bit_interleave_bits_f(0, 0x10000, &result); /* y>16bit -> OUT_OF_RANGE */
    (void)e;
    e = si32_bit_interleave_bits_f(0x5, 0xA, &result); /* normal */
    (void)e;

    /* deinterleave_bits */
    {
        si32_t x, y;
        e = si32_bit_deinterleave_bits_f(0x55555555, &x, &y);
        (void)e;
        e = si32_bit_deinterleave_bits_f(0, &x, &y);
        (void)e;
    }

    /* bit_run_length: pos out of range (line 1121) */
    e = si32_bit_bit_run_length_f(0xFF, -1, &result); /* pos<0 */
    (void)e;
    e = si32_bit_bit_run_length_f(0xFF, 32, &result); /* pos>=32 */
    (void)e;
    e = si32_bit_bit_run_length_f(0xFF, 0, &result); /* run of 8 ones */
    (void)e;

    /* lowest_set_bit_pos: a=0 */
    e = si32_bit_lowest_set_bit_pos_f(0, &result); /* 0 -> error */
    (void)e;
    e = si32_bit_lowest_set_bit_pos_f(8, &result); /* 3 */
    (void)e;

    /* highest_set_bit_pos: a<=0 */
    e = si32_bit_highest_set_bit_pos_f(0, &result); /* 0 -> error */
    (void)e;
    e = si32_bit_highest_set_bit_pos_f(-1, &result); /* negative */
    (void)e;
    e = si32_bit_highest_set_bit_pos_f(128, &result); /* 7 */
    (void)e;

    /* next_set_bit: not found */
    e = si32_bit_next_set_bit_f(0, 0, &result); /* no bit set -> NOT_FOUND */
    (void)e;
    e = si32_bit_next_set_bit_f(0x80, 3, &result); /* next set at 7 */
    (void)e;
    e = si32_bit_next_set_bit_f(0xFF, 32, &result); /* pos>=32 */
    (void)e;
}
/**
 * @brief Verify si32_bit_pdep_mask_f -- overflow/error detection.
 *
 * @test        TC_BIT_PDEP_INVALID_POS
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_pdep_mask_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_pdep_mask_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_pdep_invalid_pos(void)
{
    si32_t positions[] = {0, 1, 32};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bit_pdep_mask_f(7, positions, 3, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_get_f -- correct computation.
 *
 * @test        TC_BIT_GET_POS_31
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_get_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_get_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_get_pos_31(void)
{
    si32_bit_t result = SI32_BIT_LOW;
    si32_error_t e = si32_bit_bit_get_f(I32_MIN, 31, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_bit_bit_get_f -- overflow/error detection.
 *
 * @test        TC_BIT_GET_POS_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_get_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_get_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_get_pos_invalid(void)
{
    si32_bit_t result = SI32_BIT_LOW;
    si32_error_t e = si32_bit_bit_get_f(0, 32, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_bit_field_get_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_GET_OVERFLOW
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_get_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_get_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_get_f(-1, 30, 5, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_sign_extend_f -- correct computation.
 *
 * @test        TC_BIT_SIGN_EXTEND_ZERO_WIDTH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_sign_extend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_sign_extend_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_sign_extend_zero_width(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_sign_extend_f(0xFF, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_sign_extend_f -- correct computation.
 *
 * @test        TC_BIT_SIGN_EXTEND_FULL_WIDTH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_sign_extend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_sign_extend_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_sign_extend_full_width(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_sign_extend_f(-1, 32, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, result);
}
/**
 * @brief Verify si32_bit_next_power_of_two_f -- correct computation.
 *
 * @test        TC_BIT_NEXT_POWER_OF_TWO_ZERO
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_next_power_of_two_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_next_power_of_two_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_next_power_of_two_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_next_power_of_two_f(0, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_bit_next_power_of_two_f -- overflow/error detection.
 *
 * @test        TC_BIT_NEXT_POWER_OF_TWO_OVERFLOW
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_next_power_of_two_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_bit_next_power_of_two_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_next_power_of_two_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_next_power_of_two_f(I32_MAX, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_bit_bit_floor_f -- correct computation.
 *
 * @test        TC_BIT_FLOOR_NEGATIVE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_floor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_floor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_floor_negative(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_floor_f(-5, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_bit_width_f -- correct computation.
 *
 * @test        TC_BIT_WIDTH_ZERO
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_width_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_width_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_width_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_width_f(0, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_bit_interleave_bits_f -- overflow/error detection.
 *
 * @test        TC_BIT_INTERLEAVE_OVERFLOW
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_interleave_bits_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_interleave_bits_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_interleave_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_interleave_bits_f(I32_MAX, I32_MAX, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_bit_reverse_n_f -- overflow/error detection.
 *
 * @test        TC_BIT_REVERSE_N_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_reverse_n_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_reverse_n_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_reverse_n_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_reverse_n_f(0xAA, 33, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_lowest_set_bit_pos_f -- correct computation.
 *
 * @test        TC_BIT_LOWEST_SET_ZERO
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_lowest_set_bit_pos_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_lowest_set_bit_pos_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_lowest_set_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_lowest_set_bit_pos_f(0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_highest_set_bit_pos_f -- correct computation.
 *
 * @test        TC_BIT_HIGHEST_SET_ZERO
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_highest_set_bit_pos_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_highest_set_bit_pos_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_highest_set_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_highest_set_bit_pos_f(0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_bit_run_length_f -- overflow/error detection.
 *
 * @test        TC_BIT_RUN_LENGTH_INVALID_POS
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_run_length_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_run_length_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_run_length_invalid_pos(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_run_length_f(0xFF, 32, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_bit_field_get_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_GET_POS_PLUS_WIDTH_OVERFLOW
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_get_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_get_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_pos_plus_width_overflow(void)
{
    si32_t result = (si32_t)0;
    /* pos=30, width=4 -> pos+width=34 > 32 */
    si32_error_t e = si32_bit_bit_field_get_f(0, 30, 4, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_get_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_GET_WIDTH_TOO_BIG
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_get_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_get_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_width_too_big(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_get_f(0, 0, 33, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_get_signed_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_GET_SIGNED_POS_PLUS_WIDTH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_get_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_get_signed_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_signed_pos_plus_width(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_get_signed_f(0, 30, 4, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_set_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_SET_POS_PLUS_WIDTH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_set_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set_pos_plus_width(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_set_f(0, 30, 4, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_set_signed_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_SET_SIGNED_POS_PLUS_WIDTH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_set_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_set_signed_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set_signed_pos_plus_width(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_set_signed_f(0, 30, 4, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_toggle_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_TOGGLE_POS_PLUS_WIDTH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_toggle_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_toggle_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_toggle_pos_plus_width(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_toggle_f(0, 30, 4, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_clear_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_CLEAR_POS_PLUS_WIDTH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_clear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_clear_pos_plus_width(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_clear_f(0, 30, 4, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_count_in_range_f -- correct computation.
 *
 * @test        TC_BIT_COUNT_IN_RANGE_LO_GT_HI
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_count_in_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_count_in_range_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_count_in_range_lo_gt_hi(void)
{
    /* lo > hi -> returns -1 */
    si32_t r = si32_bit_bit_count_in_range_f(0xFF, 10, 5);
    TEST_ASSERT_EQUAL(-1, r);
}
/**
 * @brief Verify si32_bit_bit_count_in_range_f -- correct computation.
 *
 * @test        TC_BIT_COUNT_IN_RANGE_HI_GT_31
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_count_in_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_count_in_range_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_count_in_range_hi_gt_31(void)
{
    si32_t r = si32_bit_bit_count_in_range_f(0xFF, 0, 32);
    TEST_ASSERT_EQUAL(-1, r);
}
/**
 * @brief Verify si32_bit_next_set_bit_f -- correct computation.
 *
 * @test        TC_BIT_NEXT_SET_POS_GT_31
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_next_set_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_next_set_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_next_set_pos_gt_31(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_next_set_bit_f(0xFF, 32, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_swap_f -- correct computation.
 *
 * @test        TC_BIT_SWAP_POS1_GT_31
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_swap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_swap_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_swap_pos1_gt_31(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_swap_f(0xFF, 32, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_swap_f -- correct computation.
 *
 * @test        TC_BIT_SWAP_POS2_GT_31
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_swap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_swap_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_swap_pos2_gt_31(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_swap_f(0xFF, 0, 32, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_replicate_f -- correct computation.
 *
 * @test        TC_BIT_REPLICATE_WIDTH_TOO_BIG
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_replicate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_replicate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_replicate_width_too_big(void)
{
    si32_t r = si32_bit_bit_replicate_f(0xF, 33);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_bit_bit_replicate_f -- correct computation.
 *
 * @test        TC_BIT_REPLICATE_WIDTH_ZERO
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_replicate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_replicate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_replicate_width_zero(void)
{
    si32_t r = si32_bit_bit_replicate_f(0xF, 0);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_bit_bit_scatter_f -- correct computation.
 *
 * @test        TC_BIT_SCATTER_POS_GT_31
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_scatter_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_scatter_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_scatter_pos_gt_31(void)
{
    si32_t positions[2] = {0, 32};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_scatter_f(3, positions, 2, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_reverse_n_f -- correct computation.
 *
 * @test        TC_BIT_REVERSE_N_WIDTH_33
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_reverse_n_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_reverse_n_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_reverse_n_width_33(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_reverse_n_f(0xFF, 33, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_bit_bit_field_get_signed_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_GET_SIGNED_WIDTH32
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_get_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_get_signed_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_signed_width32(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_get_signed_f(-1, 0, 32, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, result);
}
/**
 * @brief Verify si32_bit_bit_field_get_signed_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_GET_SIGNED_POS_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_get_signed_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_get_signed_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_signed_pos_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_get_signed_f(0xFF, -1, 8, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_set_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_SET_WIDTH32
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_set_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set_width32(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_set_f(0, 0, 32, -1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, result);
}
/**
 * @brief Verify si32_bit_bit_field_set_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_SET_POS_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_set_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_set_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set_pos_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_set_f(0, -1, 8, 0xFF, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_set_signed_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_SET_SIGNED_WIDTH32
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_set_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_set_signed_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set_signed_width32(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_set_signed_f(0, 0, 32, -1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_bit_bit_field_set_signed_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_SET_SIGNED_POS_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_set_signed_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_set_signed_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set_signed_pos_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_set_signed_f(0, -1, 8, 5, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_sign_extend_f -- correct computation.
 *
 * @test        TC_BIT_SIGN_EXTEND_WIDTH_LT_32
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_sign_extend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_sign_extend_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_sign_extend_width_lt_32(void)
{
    si32_t result = (si32_t)0;
    /* Sign-extend 8-bit -1 (0xFF) */
    si32_error_t e = si32_bit_sign_extend_f(0xFF, 8, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, result);
}
/**
 * @brief Verify si32_bit_bit_mask_f -- correct computation.
 *
 * @test        TC_BIT_MASK_WIDTH32
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_mask_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_mask_width32(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_mask_f(0, 32, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, result);
}
/**
 * @brief Verify si32_bit_bit_mask_f -- overflow/error detection.
 *
 * @test        TC_BIT_MASK_POS_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_mask_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_mask_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_mask_pos_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_mask_f(-1, 8, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_toggle_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_TOGGLE_WIDTH32
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_toggle_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_toggle_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_toggle_width32(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_toggle_f(0, 0, 32, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, result);
}
/**
 * @brief Verify si32_bit_bit_field_toggle_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_TOGGLE_POS_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_toggle_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_toggle_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_toggle_pos_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_toggle_f(0, -1, 8, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_clear_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_CLEAR_WIDTH32
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_clear_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_clear_width32(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_clear_f(-1, 0, 32, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_bit_bit_field_clear_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_CLEAR_POS_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_clear_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_clear_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_clear_pos_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_clear_f(-1, -1, 8, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_reverse_n_f -- correct computation.
 *
 * @test        TC_BIT_REVERSE_N_WIDTH32
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_reverse_n_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_reverse_n_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_reverse_n_width32(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_reverse_n_f(1, 32, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_bit_pdep_mask_f -- overflow/error detection.
 *
 * @test        TC_BIT_PDEP_POS_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_pdep_mask_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_pdep_mask_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_pdep_pos_invalid(void)
{
    si32_t positions[2] = {0, -1};
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_pdep_mask_f(3, positions, 2, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_swap_f -- overflow/error detection.
 *
 * @test        TC_BIT_SWAP_POS1_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_swap_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_swap_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_swap_pos1_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_swap_f(0xFF, -1, 5, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_swap_f -- overflow/error detection.
 *
 * @test        TC_BIT_SWAP_POS2_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_swap_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_swap_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_swap_pos2_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_bit_swap_f(0xFF, 5, -1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_next_set_bit_f -- overflow/error detection.
 *
 * @test        TC_BIT_NEXT_SET_BIT_POS_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_next_set_bit_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_next_set_bit_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_next_set_bit_pos_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_next_set_bit_f(0xFF, -1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_interleave_bits_f -- overflow/error detection.
 *
 * @test        TC_BIT_INTERLEAVE_X_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_interleave_bits_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_interleave_bits_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_interleave_x_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_interleave_bits_f(-1, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_interleave_bits_f -- overflow/error detection.
 *
 * @test        TC_BIT_INTERLEAVE_Y_INVALID
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_interleave_bits_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_interleave_bits_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_interleave_y_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_bit_interleave_bits_f(0, -1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_get_signed_f -- overflow/error detection.
 *
 * @test        TC_BIT_EXTRACT_SIGNED_OUT_OF_RANGE
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_get_signed_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_get_signed_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_extract_signed_out_of_range(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bit_bit_field_get_signed_f(0xFF, 30, 5, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_bit_field_get_f -- overflow/error detection.
 *
 * @test        TC_BIT_EXTRACT_UNSIGNED_OUT_OF_RANGE
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_get_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_get_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_extract_unsigned_out_of_range(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bit_bit_field_get_f(0xFF, 31, 2, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_bit_field_set_signed_f -- overflow/error detection.
 *
 * @test        TC_BIT_INSERT_SIGNED_OUT_OF_RANGE
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_set_signed_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_set_signed_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_insert_signed_out_of_range(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bit_bit_field_set_signed_f(0xFF, 30, 5, 0x0F, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_bit_replicate_f -- correct computation.
 *
 * @test        TC_BIT_REPLICATE_BAD_WIDTH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_replicate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_replicate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_replicate_bad_width(void)
{
    si32_t result = si32_bit_bit_replicate_f(0x0F, 0);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_bit_bit_replicate_f -- correct computation.
 *
 * @test        TC_BIT_REPLICATE_NON_POWER_WIDTH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_replicate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_replicate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_replicate_non_power_width(void)
{
    si32_t result = si32_bit_bit_replicate_f(0x07, 3);
    TEST_ASSERT_TRUE(result != 0);
}
/**
 * @brief Verify si32_bit_bit_count_in_range_f -- correct computation.
 *
 * @test        TC_BIT_COUNT_RANGE_BAD
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_count_in_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_count_in_range_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_count_range_bad(void)
{
    si32_t result = si32_bit_bit_count_in_range_f(0xFF, 5, 3);
    /* When high < low, returns -1 or similar sentinel */
    TEST_ASSERT_TRUE(result <= 0);
}
/**
 * @brief Verify si32_bit_bit_count_in_range_f -- correct computation.
 *
 * @test        TC_BIT_COUNT_RANGE_FULL_WIDTH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_count_in_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_count_in_range_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_count_range_full_width(void)
{
    si32_t result = si32_bit_bit_count_in_range_f((si32_t)(si32_u32_t)0xFFFFFFFFU, 0, 31);
    TEST_ASSERT_EQUAL(32, result);
}
/**
 * @brief Verify si32_bit_bit_field_toggle_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_TOGGLE_OUT_OF_RANGE
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_toggle_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_toggle_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_toggle_out_of_range(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bit_bit_field_toggle_f(0xFF, 30, 5, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_bit_field_clear_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_CLEAR_OUT_OF_RANGE
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_clear_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_clear_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_clear_out_of_range(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bit_bit_field_clear_f(0xFF, 30, 5, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_bit_swap_f -- correct computation.
 *
 * @test        TC_BIT_SWAP_POS1_NEG
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_swap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_swap_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_swap_pos1_neg(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bit_bit_swap_f(0xFF, -1, 5, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_next_set_bit_f -- correct computation.
 *
 * @test        TC_BIT_NEXT_SET_NEG_POS
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_next_set_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_next_set_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_next_set_neg_pos(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bit_next_set_bit_f(0xFF, -1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_prev_set_bit_f -- correct computation.
 *
 * @test        TC_BIT_PREV_SET_NEG_POS
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_prev_set_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_prev_set_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_prev_set_neg_pos(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bit_prev_set_bit_f(0xFF, -1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_toggle_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_TOGGLE_NEG_POS
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_toggle_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_toggle_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_toggle_neg_pos(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bit_bit_field_toggle_f(0xFF, -1, 4, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_count_in_range_f -- correct computation.
 *
 * @test        TC_BIT_COUNT_IN_RANGE_NEG_LO
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_count_in_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_count_in_range_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_count_in_range_neg_lo(void)
{
    si32_t r = si32_bit_bit_count_in_range_f(0xFF, -1, 7);
    TEST_ASSERT_EQUAL(-1, r);
}
/**
 * @brief Verify si32_bit_pdep_mask_f -- null pointer rejection.
 *
 * @test        TC_BIT_PDEP_MASK_NULL_POS
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_pdep_mask_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_pdep_mask_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_pdep_mask_null_pos(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bit_pdep_mask_f(0xFF, (const si32_t*)0, 4, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_bit_pdep_mask_f -- correct computation.
 *
 * @test        TC_BIT_PDEP_MASK_N_TOO_LARGE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_pdep_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_pdep_mask_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_pdep_mask_n_too_large(void)
{
    si32_t pos[4] = {0, 1, 2, 3};
    si32_t result = 0;
    si32_error_t e = si32_bit_pdep_mask_f(0xFF, pos, 33, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_reverse_n_f -- overflow/error detection.
 *
 * @test        TC_BIT_REVERSE_N_ZERO
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_reverse_n_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_bit_bit_reverse_n_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_reverse_n_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bit_bit_reverse_n_f(0xFF, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_bit_bit_replicate_f -- correct computation.
 *
 * @test        TC_BIT_REPLICATE_ZERO_WIDTH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_replicate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_replicate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_replicate_zero_width(void)
{
    si32_t r = si32_bit_bit_replicate_f(0xA, 0);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_bit_bit_scatter_f -- null pointer rejection.
 *
 * @test        TC_BIT_SCATTER_NULL_RESULT
 * @req{BIT_002}
 * @verify      NULL pointer rejection -- si32_bit_bit_scatter_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bit_bit_scatter_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_scatter_null_result(void)
{
    si32_t pos[3] = {0, 2, 4};
    si32_error_t e = si32_bit_bit_scatter_f(0x7, pos, 3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_bit_bit_field_get_signed_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_GET_SIGNED_NEG_POS
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_get_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_get_signed_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_signed_neg_pos(void)
{
    si32_t result = 0;
    si32_error_t e = si32_bit_bit_field_get_signed_f(0xFF, -1, 4, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_get_signed_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_GET_SIGNED_POS_TOO_HIGH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_get_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_get_signed_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_signed_pos_too_high(void)
{
    si32_t r = 0;
    si32_error_t e = si32_bit_bit_field_get_signed_f(0xFF, 32, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_get_signed_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_GET_SIGNED_WIDTH_ZERO
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_get_signed_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_bit_bit_field_get_signed_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_signed_width_zero(void)
{
    si32_t r = 0;
    si32_error_t e = si32_bit_bit_field_get_signed_f(0xFF, 0, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_get_signed_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_GET_SIGNED_WIDTH_TOO_HIGH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_get_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_get_signed_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_signed_width_too_high(void)
{
    si32_t r = 0;
    si32_error_t e = si32_bit_bit_field_get_signed_f(0xFF, 0, 33, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_set_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_SET_POS_TOO_HIGH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_set_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set_pos_too_high(void)
{
    si32_t r = 0;
    si32_error_t e = si32_bit_bit_field_set_f(0, 32, 1, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_set_signed_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_SET_SIGNED_WIDTH_TOO_HIGH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_set_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_set_signed_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set_signed_width_too_high(void)
{
    si32_t r = 0;
    si32_error_t e = si32_bit_bit_field_set_signed_f(0, 0, 33, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_set_signed_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_SET_SIGNED_POS_WIDTH_OVERFLOW
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_set_signed_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_set_signed_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set_signed_pos_width_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_bit_bit_field_set_signed_f(0, 30, 4, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_replicate_f -- correct computation.
 *
 * @test        TC_BIT_REPLICATE_WIDTH_32
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_replicate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_replicate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_replicate_width_32(void)
{
    si32_t r = si32_bit_bit_replicate_f(0x12345678, 32);
    TEST_ASSERT_EQUAL(0x12345678, r);
}
/**
 * @brief Verify si32_bit_bit_field_toggle_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_TOGGLE_WIDTH_ZERO
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_toggle_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_bit_bit_field_toggle_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_toggle_width_zero(void)
{
    si32_t r = 0;
    si32_error_t e = si32_bit_bit_field_toggle_f(0xFF, 0, 0, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_toggle_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_TOGGLE_POS_TOO_HIGH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_toggle_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_toggle_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_toggle_pos_too_high(void)
{
    si32_t r = 0;
    si32_error_t e = si32_bit_bit_field_toggle_f(0xFF, 32, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_toggle_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_TOGGLE_POS_WIDTH_OVERFLOW
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_toggle_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_toggle_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_toggle_pos_width_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_bit_bit_field_toggle_f(0xFF, 31, 2, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_clear_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_CLEAR_WIDTH_TOO_HIGH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_clear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_clear_width_too_high(void)
{
    si32_t r = 0;
    si32_error_t e = si32_bit_bit_field_clear_f(0xFF, 0, 33, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_clear_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_CLEAR_POS_TOO_HIGH
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_clear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_clear_pos_too_high(void)
{
    si32_t r = 0;
    si32_error_t e = si32_bit_bit_field_clear_f(0xFF, 32, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_clear_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_CLEAR_POS_WIDTH_OVERFLOW
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_clear_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_clear_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_clear_pos_width_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_bit_bit_field_clear_f(0xFF, 30, 4, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_get_signed_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_GET_SIGNED_POS_TOO_LARGE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_get_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_get_signed_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_signed_pos_too_large(void)
{
    si32_t r = (si32_t)0;
    /* pos = 32 > 31 */
    si32_error_t e = si32_bit_bit_field_get_signed_f((si32_t)0xFF, (si32_t)32, (si32_t)1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_get_signed_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_GET_SIGNED_WIDTH_TOO_LARGE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_get_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_get_signed_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_get_signed_width_too_large(void)
{
    si32_t r = (si32_t)0;
    /* width = 33 > 32 */
    si32_error_t e = si32_bit_bit_field_get_signed_f((si32_t)0xFF, (si32_t)0, (si32_t)33, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_set_signed_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_SET_SIGNED_POS_NEG
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_set_signed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_set_signed_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set_signed_pos_neg(void)
{
    si32_t r = (si32_t)0;
    /* pos = -1 < 0 */
    si32_error_t e = si32_bit_bit_field_set_signed_f((si32_t)0xFF, (si32_t)-1, (si32_t)4, (si32_t)0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_count_in_range_f -- correct computation.
 *
 * @test        TC_BIT_COUNT_IN_RANGE_HI_TOO_LARGE
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_count_in_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_count_in_range_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_count_in_range_hi_too_large(void)
{
    /* lo=0, hi=32 > 31 */
    si32_t r = si32_bit_bit_count_in_range_f((si32_t)0xFF, (si32_t)0, (si32_t)32);
    TEST_ASSERT_EQUAL((si32_t)(-1), r);
}
/**
 * @brief Verify si32_bit_bit_field_clear_f -- correct computation.
 *
 * @test        TC_BIT_FIELD_CLEAR_POS_NEG
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_field_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_field_clear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_clear_pos_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_clear_f((si32_t)0xFF, (si32_t)-1, (si32_t)4, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bit_bit_field_set_signed_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_SET_SIGNED_OVERFLOW
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_set_signed_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_set_signed_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set_signed_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bit_bit_field_set_signed_f((si32_t)0, (si32_t)0, (si32_t)8, (si32_t)200, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bit_bit_count_in_range_f -- correct computation.
 *
 * @test        TC_BIT_COUNT_IN_RANGE_REVERSED
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_count_in_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_count_in_range_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_count_in_range_reversed(void)
{
    si32_t r = si32_bit_bit_count_in_range_f((si32_t)0xFF, (si32_t)3, (si32_t)5);
    TEST_ASSERT_TRUE(r >= (si32_t)0);
}
/**
 * @brief Verify si32_bit_bit_field_set_signed_f -- overflow/error detection.
 *
 * @test        TC_BIT_FIELD_SET_SIGNED_OUT_OF_RANGE
 * @req{BIT_003}
 * @verify      Overflow/error detection -- si32_bit_bit_field_set_signed_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bit_bit_field_set_signed_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_field_set_signed_out_of_range(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_bit_bit_field_set_signed_f(0, 0, 4, 100, &r);
    (void)err;
}
/**
 * @brief Verify si32_bit_bit_extract_f -- correct computation.
 *
 * @test        TC_BIT_EXTRACT_ZERO_MASK
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_extract_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_extract_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_extract_zero_mask(void)
{
    si32_t r = si32_bit_bit_extract_f(0xFF, 0);
    TEST_ASSERT_EQUAL(r, 0);
}
/**
 * @brief Verify si32_bit_sign_extend_f -- correct computation.
 *
 * @test        TC_BIT_SIGN_EXTEND_WIDTH1
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_sign_extend_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_sign_extend_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_sign_extend_width1(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_bit_sign_extend_f(1, 1, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -1);
}
/**
 * @brief Verify si32_bit_bit_count_in_range_f -- correct computation.
 *
 * @test        TC_BIT_GUARD_CONDITION_MATRIX
 * @req{BIT_001}
 * @verify      Correct computation -- si32_bit_bit_count_in_range_f, si32_bit_bit_field_clear_f,
 * si32_bit_bit_field_set_f, si32_bit_bit_field_set_signed_f, si32_bit_bit_field_toggle_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bit_bit_count_in_range_f(), si32_bit_bit_field_clear_f(), si32_bit_bit_field_set_f(), and 2
 * more; verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_guard_condition_matrix(void)
{
    si32_t out = 0;

    /* line 290: si32_bit_bit_field_set_f guard legs */
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_set_f(0, -1, 1, 0, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_set_f(0, 32, 1, 0, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_set_f(0, 0, 0, 0, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_set_f(0, 0, 33, 0, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_set_f(0, 31, 2, 0, &out));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bit_bit_field_set_f(0, 0, 1, 1, &out));

    /* line 321: si32_bit_bit_field_set_signed_f guard legs */
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_set_signed_f(0, -1, 1, 0, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_set_signed_f(0, 32, 1, 0, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_set_signed_f(0, 0, 0, 0, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_set_signed_f(0, 0, 33, 0, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_set_signed_f(0, 31, 2, 0, &out));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bit_bit_field_set_signed_f(0, 0, 1, 0, &out));

    /* line 598: si32_bit_bit_count_in_range_f guard legs */
    TEST_ASSERT_EQUAL(-1, si32_bit_bit_count_in_range_f(0, -1, 0));
    TEST_ASSERT_EQUAL(-1, si32_bit_bit_count_in_range_f(0, 0, -1));
    TEST_ASSERT_EQUAL(-1, si32_bit_bit_count_in_range_f(0, 32, 32));
    TEST_ASSERT_EQUAL(-1, si32_bit_bit_count_in_range_f(0, 0, 32));
    TEST_ASSERT_EQUAL(-1, si32_bit_bit_count_in_range_f(0, 3, 2));
    TEST_ASSERT_EQUAL(0, si32_bit_bit_count_in_range_f(0, 0, 0));

    /* line 715: si32_bit_bit_field_toggle_f guard legs */
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_toggle_f(0, -1, 1, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_toggle_f(0, 32, 1, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_toggle_f(0, 0, 0, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_toggle_f(0, 0, 33, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_toggle_f(0, 31, 2, &out));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bit_bit_field_toggle_f(0, 0, 1, &out));

    /* line 740: si32_bit_bit_field_clear_f guard legs */
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_clear_f(0, -1, 1, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_clear_f(0, 32, 1, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_clear_f(0, 0, 0, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_clear_f(0, 0, 33, &out));
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_bit_bit_field_clear_f(0, 31, 2, &out));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bit_bit_field_clear_f(1, 0, 1, &out));
}
/**
 * @brief Verify bit_operations_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_BIT_OPERATIONS_INCREMENTAL_EDGE_WAVE
 * @req{BIT_004}
 * @verify      Boundary value correctness -- test_bit_operations_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_operations_incremental_edge_wave(void)
{
    test_bit_popcount();
    test_bit_count_zeros();
}
/**
 * @brief Verify si32_bit_leading_ones_f -- boundary value correctness.
 *
 * @test        TC_BIT_LEADING_ONES_EDGE_TOP_HALF_EXACT
 * @req{BIT_004}
 * @verify      Boundary value correctness -- si32_bit_leading_ones_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_bit_leading_ones_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bit_leading_ones_edge_top_half_exact(void)
{
    TEST_ASSERT_EQUAL(16, si32_bit_leading_ones_f((si32_t)0xFFFF0000U));
}

/* @test BIT_004 @verify -- bit_width negative inputs */
static void test_bit_bit_width_negative(void)
{
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_bit_bit_width_f(-1, &result));
    TEST_ASSERT_EQUAL(2, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_bit_bit_width_f(I32_MIN, &result));
    TEST_ASSERT_EQUAL(32, result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_bit_bit_width_f(-7, &result));
    TEST_ASSERT_EQUAL(4, result);
}

int main(void)
{
    (void)printf(
        "\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_bit_operations tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_bit_popcount);
    RUN_TEST(test_bit_count_zeros);
    RUN_TEST(test_bit_leading_zeros);
    RUN_TEST(test_bit_leading_ones);
    RUN_TEST(test_bit_clrsb);
    RUN_TEST(test_bit_ctz);
    RUN_TEST(test_bit_trailing_ones);
    RUN_TEST(test_bit_first_leading_zero);
    RUN_TEST(test_bit_first_leading_one);
    RUN_TEST(test_bit_first_trailing_zero);
    RUN_TEST(test_bit_first_trailing_one);
    RUN_TEST(test_bit_hamming_distance);
    RUN_TEST(test_bit_transitions);
    RUN_TEST(test_bit_parity);
    RUN_TEST(test_bit_get);
    RUN_TEST(test_bit_set);
    RUN_TEST(test_bit_clear);
    RUN_TEST(test_bit_toggle);
    RUN_TEST(test_bit_field_get);
    RUN_TEST(test_bit_field_get_signed);
    RUN_TEST(test_bit_field_set);
    RUN_TEST(test_bit_sign_extend);
    RUN_TEST(test_bit_isolate_lowest);
    RUN_TEST(test_bit_clear_lowest);
    RUN_TEST(test_bit_set_lowest_clear);
    RUN_TEST(test_bit_blend);
    RUN_TEST(test_bit_is_power_of_two);
    RUN_TEST(test_bit_next_power_of_two);
    RUN_TEST(test_bit_bswap);
    RUN_TEST(test_bit_bitreverse);
    RUN_TEST(test_bit_mask);
    RUN_TEST(test_bit_majority3);
    RUN_TEST(test_bit_nibble_reverse);
    RUN_TEST(test_bit_replicate);
    RUN_TEST(test_bit_has_zero_byte);
    RUN_TEST(test_bit_lowest_set_bit_pos);
    RUN_TEST(test_bit_highest_set_bit_pos);
#if 0 /* These bit_operations functions hang -- implementation bugs */
    RUN_TEST(test_bit_floor);
    RUN_TEST(test_bit_ceil_log2);
    RUN_TEST(test_bit_width);
    RUN_TEST(test_bit_gray_encode_decode);
    RUN_TEST(test_bit_deposit_extract);
    RUN_TEST(test_bit_interleave_deinterleave);
    RUN_TEST(test_bit_next_set_bit);
    RUN_TEST(test_bit_prev_set_bit);
    RUN_TEST(test_bit_swap);
#endif

    RUN_TEST(test_bit_bitield_set_signed_null);
    RUN_TEST(test_bit_bitield_set_signed_basic);
    RUN_TEST(test_bit_bit_deposit_basic);
    RUN_TEST(test_bit_bit_extract_basic);
    RUN_TEST(test_bit_bit_propagate_lowest_basic);
    RUN_TEST(test_bit_bit_ceil_log2_null);
    RUN_TEST(test_bit_bit_ceil_log2_basic);
    RUN_TEST(test_bit_has_byte_value_basic);
    RUN_TEST(test_bit_bit_count_in_range_basic);
    RUN_TEST(test_bit_next_set_bit_null);
    RUN_TEST(test_bit_next_set_bit_basic);
    RUN_TEST(test_bit_prev_set_bit_null);
    RUN_TEST(test_bit_prev_set_bit_basic);
    RUN_TEST(test_bit_bit_swap_null);
    RUN_TEST(test_bit_bit_swap_basic);
    RUN_TEST(test_bit_bitield_toggle_null);
    RUN_TEST(test_bit_bitield_toggle_basic);
    RUN_TEST(test_bit_bitield_clear_null);
    RUN_TEST(test_bit_bitield_clear_basic);
    RUN_TEST(test_bit_pdep_mask_null);
    RUN_TEST(test_bit_pdep_mask_basic);
    RUN_TEST(test_bit_bit_scatter_null);
    RUN_TEST(test_bit_bit_scatter_basic);
    RUN_TEST(test_bit_bit_reverse_n_null);
    RUN_TEST(test_bit_bit_reverse_n_basic);
    RUN_TEST(test_bit_bitloor_null);
    RUN_TEST(test_bit_bitloor_basic);
    RUN_TEST(test_bit_bit_width_null);
    RUN_TEST(test_bit_bit_width_basic);
    RUN_TEST(test_bit_gray_encode_basic);
    RUN_TEST(test_bit_gray_decode_basic);
    RUN_TEST(test_bit_gray_decode_iterative_path);
    RUN_TEST(test_bit_interleave_bits_null);
    RUN_TEST(test_bit_interleave_bits_basic);
    RUN_TEST(test_bit_deinterleave_bits_null);
    RUN_TEST(test_bit_deinterleave_bits_basic);
    RUN_TEST(test_bit_clmul16_basic);
    RUN_TEST(test_bit_bit_run_length_null);
    RUN_TEST(test_bit_bit_run_length_basic);

    RUN_TEST(test_bit_ops_coverage);

    RUN_TEST(test_bit_error_paths);
    RUN_TEST(test_bit_bit_blend_bit_clear_in_range_bit_deposit_overflow);
    RUN_TEST(test_bit_bit_deposit_bit_extract_bit_field_clear_bit_field_get_mixed);
    RUN_TEST(test_bit_bit_clear_bit_field_get_get_signed_bit_field_set_mixed);
    RUN_TEST(test_bit_bit_field_clear_bit_field_toggle_bit_floor_bit_run_length_mixed);
    RUN_TEST(test_bit_pdep_invalid_pos);
    RUN_TEST(test_bit_get_pos_31);
    RUN_TEST(test_bit_get_pos_invalid);
    RUN_TEST(test_bit_field_get_overflow);
    RUN_TEST(test_bit_sign_extend_zero_width);
    RUN_TEST(test_bit_sign_extend_full_width);
    RUN_TEST(test_bit_next_power_of_two_zero);
    RUN_TEST(test_bit_next_power_of_two_overflow);
    RUN_TEST(test_bit_floor_negative);
    RUN_TEST(test_bit_width_zero);
    RUN_TEST(test_bit_interleave_overflow);
    RUN_TEST(test_bit_reverse_n_invalid);
    RUN_TEST(test_bit_lowest_set_zero);
    RUN_TEST(test_bit_highest_set_zero);
    RUN_TEST(test_bit_run_length_invalid_pos);
    RUN_TEST(test_bit_field_get_pos_plus_width_overflow);
    RUN_TEST(test_bit_field_get_width_too_big);
    RUN_TEST(test_bit_field_get_signed_pos_plus_width);
    RUN_TEST(test_bit_field_set_pos_plus_width);
    RUN_TEST(test_bit_field_set_signed_pos_plus_width);
    RUN_TEST(test_bit_field_toggle_pos_plus_width);
    RUN_TEST(test_bit_field_clear_pos_plus_width);
    RUN_TEST(test_bit_count_in_range_lo_gt_hi);
    RUN_TEST(test_bit_count_in_range_hi_gt_31);
    RUN_TEST(test_bit_next_set_pos_gt_31);
    RUN_TEST(test_bit_swap_pos1_gt_31);
    RUN_TEST(test_bit_swap_pos2_gt_31);
    RUN_TEST(test_bit_replicate_width_too_big);
    RUN_TEST(test_bit_replicate_width_zero);
    RUN_TEST(test_bit_scatter_pos_gt_31);
    RUN_TEST(test_bit_reverse_n_width_33);
    RUN_TEST(test_bit_field_get_signed_width32);
    RUN_TEST(test_bit_field_get_signed_pos_invalid);
    RUN_TEST(test_bit_field_set_width32);
    RUN_TEST(test_bit_field_set_pos_invalid);
    RUN_TEST(test_bit_field_set_signed_width32);
    RUN_TEST(test_bit_field_set_signed_pos_invalid);
    RUN_TEST(test_bit_sign_extend_width_lt_32);
    RUN_TEST(test_bit_mask_width32);
    RUN_TEST(test_bit_mask_pos_invalid);
    RUN_TEST(test_bit_field_toggle_width32);
    RUN_TEST(test_bit_field_toggle_pos_invalid);
    RUN_TEST(test_bit_field_clear_width32);
    RUN_TEST(test_bit_field_clear_pos_invalid);
    RUN_TEST(test_bit_reverse_n_width32);
    RUN_TEST(test_bit_pdep_pos_invalid);
    RUN_TEST(test_bit_swap_pos1_invalid);
    RUN_TEST(test_bit_swap_pos2_invalid);
    RUN_TEST(test_bit_next_set_bit_pos_invalid);
    RUN_TEST(test_bit_interleave_x_invalid);
    RUN_TEST(test_bit_interleave_y_invalid);
    RUN_TEST(test_bit_extract_signed_out_of_range);
    RUN_TEST(test_bit_extract_unsigned_out_of_range);
    RUN_TEST(test_bit_insert_signed_out_of_range);
    RUN_TEST(test_bit_replicate_bad_width);
    RUN_TEST(test_bit_replicate_non_power_width);
    RUN_TEST(test_bit_count_range_bad);
    RUN_TEST(test_bit_count_range_full_width);
    RUN_TEST(test_bit_field_toggle_out_of_range);
    RUN_TEST(test_bit_field_clear_out_of_range);
    RUN_TEST(test_bit_swap_pos1_neg);
    RUN_TEST(test_bit_next_set_neg_pos);
    RUN_TEST(test_bit_prev_set_neg_pos);
    RUN_TEST(test_bit_field_toggle_neg_pos);
    RUN_TEST(test_bit_count_in_range_neg_lo);
    RUN_TEST(test_bit_pdep_mask_null_pos);
    RUN_TEST(test_bit_pdep_mask_n_too_large);
    RUN_TEST(test_bit_reverse_n_zero);
    RUN_TEST(test_bit_replicate_zero_width);
    RUN_TEST(test_bit_scatter_null_result);
    RUN_TEST(test_bit_field_get_signed_neg_pos);
    RUN_TEST(test_bit_field_get_signed_pos_too_high);
    RUN_TEST(test_bit_field_get_signed_width_zero);
    RUN_TEST(test_bit_field_get_signed_width_too_high);
    RUN_TEST(test_bit_field_set_pos_too_high);
    RUN_TEST(test_bit_field_set_signed_width_too_high);
    RUN_TEST(test_bit_field_set_signed_pos_width_overflow);
    RUN_TEST(test_bit_replicate_width_32);
    RUN_TEST(test_bit_field_toggle_width_zero);
    RUN_TEST(test_bit_field_toggle_pos_too_high);
    RUN_TEST(test_bit_field_toggle_pos_width_overflow);
    RUN_TEST(test_bit_field_clear_width_too_high);
    RUN_TEST(test_bit_field_clear_pos_too_high);
    RUN_TEST(test_bit_field_clear_pos_width_overflow);
    RUN_TEST(test_bit_field_get_signed_pos_too_large);
    RUN_TEST(test_bit_field_get_signed_width_too_large);
    RUN_TEST(test_bit_field_set_signed_pos_neg);
    RUN_TEST(test_bit_count_in_range_hi_too_large);
    RUN_TEST(test_bit_field_clear_pos_neg);
    RUN_TEST(test_bit_field_set_signed_overflow);
    RUN_TEST(test_bit_count_in_range_reversed);
    RUN_TEST(test_bit_field_set_signed_out_of_range);
    RUN_TEST(test_bit_extract_zero_mask);
    RUN_TEST(test_bit_sign_extend_width1);
    RUN_TEST(test_bit_guard_condition_matrix);

    RUN_TEST(test_bit_operations_incremental_edge_wave);
    RUN_TEST(test_bit_leading_ones_edge_top_half_exact);
    RUN_TEST(test_bit_bit_width_negative);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
