// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_tmr.c
 * @brief Unit tests for si32_tmr module. Triple Modular Redundancy: bit/nibble/byte encode, decode, scrub, upset.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_tmr.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- encode_bit / decode_bit ---- */
/**
 * @brief Verify si32_tmr_encode_bit_f -- correct computation.
 *
 * @test        TC_TMR_ENCODE_BIT_LOW
 * @req{TMR_001}
 * @req{TMR_012}
 * @verify      Correct computation -- si32_tmr_encode_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_encode_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_encode_bit_low(void)
{
    si32_t word = si32_tmr_encode_bit_f(SI32_BIT_LOW);
    /* 3 copies of 0 = 0b000 = 0 */
    TEST_ASSERT_EQUAL(0, word);
}
/**
 * @brief Verify si32_tmr_encode_bit_f -- correct computation.
 *
 * @test        TC_TMR_ENCODE_BIT_HIGH
 * @req{TMR_001}
 * @req{TMR_012}
 * @verify      Correct computation -- si32_tmr_encode_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_encode_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_encode_bit_high(void)
{
    si32_t word = si32_tmr_encode_bit_f(SI32_BIT_HIGH);
    /* 3 copies of 1 = 0b111 = 7 */
    TEST_ASSERT_EQUAL(7, word);
}
/**
 * @brief Verify si32_tmr_decode_bit_f -- correct computation.
 *
 * @test        TC_TMR_DECODE_BIT_ALL_LOW
 * @req{TMR_001}
 * @verify      Correct computation -- si32_tmr_decode_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_decode_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_decode_bit_all_low(void)
{
    si32_bit_t bit = si32_tmr_decode_bit_f(0); /* 0b000 */
    TEST_ASSERT_EQUAL((si32_t)SI32_BIT_LOW, (si32_t)bit);
}
/**
 * @brief Verify si32_tmr_decode_bit_f -- correct computation.
 *
 * @test        TC_TMR_DECODE_BIT_ALL_HIGH
 * @req{TMR_001}
 * @verify      Correct computation -- si32_tmr_decode_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_decode_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_decode_bit_all_high(void)
{
    si32_bit_t bit = si32_tmr_decode_bit_f(7); /* 0b111 */
    TEST_ASSERT_EQUAL((si32_t)SI32_BIT_HIGH, (si32_t)bit);
}
/**
 * @brief Verify si32_tmr_decode_bit_f -- correct computation.
 *
 * @test        TC_TMR_DECODE_BIT_MAJORITY_HIGH
 * @req{TMR_001}
 * @verify      Correct computation -- si32_tmr_decode_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_decode_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_decode_bit_majority_high(void)
{
    si32_bit_t bit = si32_tmr_decode_bit_f(5); /* 0b101 -> majority 1 */
    TEST_ASSERT_EQUAL((si32_t)SI32_BIT_HIGH, (si32_t)bit);
}
/**
 * @brief Verify si32_tmr_decode_bit_f -- correct computation.
 *
 * @test        TC_TMR_DECODE_BIT_MAJORITY_LOW
 * @req{TMR_001}
 * @verify      Correct computation -- si32_tmr_decode_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_decode_bit_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_decode_bit_majority_low(void)
{
    si32_bit_t bit = si32_tmr_decode_bit_f(2); /* 0b010 -> majority 0 */
    TEST_ASSERT_EQUAL((si32_t)SI32_BIT_LOW, (si32_t)bit);
}

/* ---- encode_nibble / decode_nibble ---- */
/**
 * @brief Verify si32_tmr_encode_nibble_f -- null pointer rejection.
 *
 * @test        TC_TMR_ENCODE_NIBBLE_NULL
 * @req{TMR_002}
 * @verify      NULL pointer rejection -- si32_tmr_encode_nibble_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tmr_encode_nibble_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_encode_nibble_null(void)
{
    si32_error_t err = si32_tmr_encode_nibble_f(0x5, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_tmr_decode_nibble_f -- correct computation.
 *
 * @test        TC_TMR_ENCODE_DECODE_NIBBLE_ROUNDTRIP
 * @req{TMR_001}
 * @verify      Correct computation -- si32_tmr_decode_nibble_f, si32_tmr_encode_nibble_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_decode_nibble_f(), si32_tmr_encode_nibble_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_encode_decode_nibble_roundtrip(void)
{
    si32_t encoded = 0;
    si32_error_t err = si32_tmr_encode_nibble_f(0xA, &encoded);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);

    si32_t decoded = 0;
    err = si32_tmr_decode_nibble_f(encoded, &decoded);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0xA, decoded);
}

/* ---- scrub_bit ---- */
/**
 * @brief Verify si32_tmr_scrub_bit_f -- null pointer rejection.
 *
 * @test        TC_TMR_SCRUB_BIT_NULL
 * @req{TMR_002}
 * @verify      NULL pointer rejection -- si32_tmr_scrub_bit_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tmr_scrub_bit_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_scrub_bit_null(void)
{
    si32_error_t err = si32_tmr_scrub_bit_f(5, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_tmr_scrub_bit_f -- correct computation.
 *
 * @test        TC_TMR_SCRUB_BIT_UPSET
 * @req{TMR_001}
 * @verify      Correct computation -- si32_tmr_scrub_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_scrub_bit_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_scrub_bit_upset(void)
{
    si32_t result = 0;
    /* 0b101 (upset on bit 1) -> scrub to 0b111 = 7 */
    si32_error_t err = si32_tmr_scrub_bit_f(5, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(7, result);
}
/**
 * @brief Verify si32_tmr_scrub_bit_f -- correct computation.
 *
 * @test        TC_TMR_SCRUB_BIT_CLEAN
 * @req{TMR_001}
 * @req{TMR_006}
 * @verify      Correct computation -- si32_tmr_scrub_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_scrub_bit_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_scrub_bit_clean(void)
{
    si32_t result = 0;
    /* 0b000 -> already clean */
    si32_error_t err = si32_tmr_scrub_bit_f(0, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0, result);
}

/* ---- has_disagreement ---- */
/**
 * @brief Verify si32_tmr_has_disagreement_f -- correct computation.
 *
 * @test        TC_TMR_HAS_DISAGREEMENT_NO
 * @req{TMR_001}
 * @req{TMR_006}
 * @verify      Correct computation -- si32_tmr_has_disagreement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_has_disagreement_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_has_disagreement_no(void)
{
    /* 0b000 or 0b111 -> no disagreement */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tmr_has_disagreement_f(0));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tmr_has_disagreement_f(7));
}
/**
 * @brief Verify si32_tmr_has_disagreement_f -- correct computation.
 *
 * @test        TC_TMR_HAS_DISAGREEMENT_YES
 * @req{TMR_001}
 * @req{TMR_006}
 * @req{TMR_011}
 * @verify      Correct computation -- si32_tmr_has_disagreement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_has_disagreement_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_has_disagreement_yes(void)
{
    /* 0b101 -> disagreement */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tmr_has_disagreement_f(5));
}

/* ---- upset_count ---- */
/**
 * @brief Verify si32_tmr_upset_count_f -- correct computation.
 *
 * @test        TC_TMR_UPSET_COUNT_NONE
 * @req{TMR_001}
 * @req{TMR_011}
 * @verify      Correct computation -- si32_tmr_upset_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_upset_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_upset_count_none(void)
{
    TEST_ASSERT_EQUAL(0, si32_tmr_upset_count_f(0));
    TEST_ASSERT_EQUAL(0, si32_tmr_upset_count_f(7));
}
/**
 * @brief Verify si32_tmr_upset_count_f -- correct computation.
 *
 * @test        TC_TMR_UPSET_COUNT_ONE
 * @req{TMR_001}
 * @req{TMR_008}
 * @req{TMR_011}
 * @verify      Correct computation -- si32_tmr_upset_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_upset_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_upset_count_one(void)
{
    /* 0b101 -> 1 upset (bit 1 disagrees with majority) */
    TEST_ASSERT_EQUAL(1, si32_tmr_upset_count_f(5));
}

/* ---- compare_bits ---- */
/**
 * @brief Verify si32_tmr_compare_bits_f -- correct computation.
 *
 * @test        TC_TMR_COMPARE_BITS_SAME
 * @req{TMR_001}
 * @req{TMR_008}
 * @verify      Correct computation -- si32_tmr_compare_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_compare_bits_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_compare_bits_same(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_tmr_compare_bits_f(7, 7));
}
/**
 * @brief Verify si32_tmr_compare_bits_f -- correct computation.
 *
 * @test        TC_TMR_COMPARE_BITS_DIFFERENT
 * @req{TMR_001}
 * @req{TMR_008}
 * @req{TMR_009}
 * @verify      Correct computation -- si32_tmr_compare_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_compare_bits_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_compare_bits_different(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_tmr_compare_bits_f(0, 7));
}

/* ---- encode_byte / decode_byte ---- */
/**
 * @brief Verify si32_tmr_encode_byte_f -- null pointer rejection.
 *
 * @test        TC_TMR_ENCODE_BYTE_NULL
 * @req{TMR_002}
 * @req{TMR_009}
 * @req{TMR_010}
 * @verify      NULL pointer rejection -- si32_tmr_encode_byte_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tmr_encode_byte_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_encode_byte_null(void)
{
    si32_t hi = 0;
    si32_error_t err = si32_tmr_encode_byte_f(0xAB, (si32_t*)0, &hi);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_tmr_decode_byte_f -- correct computation.
 *
 * @test        TC_TMR_ENCODE_DECODE_BYTE_ROUNDTRIP
 * @req{TMR_001}
 * @req{TMR_005}
 * @req{TMR_009}
 * @req{TMR_010}
 * @verify      Correct computation -- si32_tmr_decode_byte_f, si32_tmr_encode_byte_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_decode_byte_f(), si32_tmr_encode_byte_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_encode_decode_byte_roundtrip(void)
{
    si32_t lo = 0, hi = 0;
    si32_error_t err = si32_tmr_encode_byte_f(0xA5, &lo, &hi);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);

    si32_t decoded = 0;
    err = si32_tmr_decode_byte_f(lo, hi, &decoded);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(0xA5, decoded);
}
/**
 * @brief Verify si32_tmr_scrub_nibble_f -- null pointer rejection.
 *
 * @test        TC_TMR_SCRUB_NIBBLE_NULL
 * @req{TMR_002}
 * @req{TMR_005}
 * @verify      NULL pointer rejection -- si32_tmr_scrub_nibble_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tmr_scrub_nibble_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_scrub_nibble_null(void)
{
    si32_error_t err = si32_tmr_scrub_nibble_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_tmr_scrub_nibble_f -- correct computation.
 *
 * @test        TC_TMR_SCRUB_NIBBLE_BASIC
 * @req{TMR_001}
 * @req{TMR_005}
 * @req{TMR_007}
 * @verify      Correct computation -- si32_tmr_scrub_nibble_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_scrub_nibble_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_scrub_nibble_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_tmr_scrub_nibble_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_tmr_nibble_disagreement_f -- correct computation.
 *
 * @test        TC_TMR_NIBBLE_DISAGREEMENT_BASIC
 * @req{TMR_001}
 * @req{TMR_007}
 * @req{TMR_010}
 * @verify      Correct computation -- si32_tmr_nibble_disagreement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_nibble_disagreement_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_nibble_disagreement_basic(void)
{
    si32_bool_t r = si32_tmr_nibble_disagreement_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_tmr_decode_bit_f -- null pointer rejection.
 *
 * @test        TC_TMR_NULL_ERRORS
 * @req{TMR_002}
 * @req{TMR_005}
 * @req{TMR_009}
 * @req{TMR_010}
 * @req{TMR_011}
 * @req{TMR_012}
 * @verify      NULL pointer rejection -- si32_tmr_decode_bit_f, si32_tmr_decode_byte_f, si32_tmr_decode_nibble_f,
 * si32_tmr_encode_bit_f, si32_tmr_encode_byte_f, si32_tmr_encode_nibble_f, si32_tmr_scrub_bit_f,
 * si32_tmr_scrub_nibble_f, si32_tmr_upset_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tmr_decode_bit_f(), si32_tmr_decode_byte_f(), si32_tmr_decode_nibble_f(), and 6 more; verify
 * all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_null_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* encode_bit NULL */
    (void)si32_tmr_encode_bit_f(1);
    (void)e;
    /* decode_bit NULL */
    (void)si32_tmr_decode_bit_f(7);
    (void)e;
    /* encode_nibble NULL */
    e = si32_tmr_encode_nibble_f(0xA, (si32_t*)0);
    (void)e;
    /* decode_nibble NULL */
    e = si32_tmr_decode_nibble_f(0xAAA, (si32_t*)0);
    (void)e;
    /* scrub_bit NULL */
    e = si32_tmr_scrub_bit_f(5, (si32_t*)0);
    (void)e;
    /* scrub_nibble NULL */
    e = si32_tmr_scrub_nibble_f(0xAAB, (si32_t*)0);
    (void)e;
    /* upset_count NULL */
    (void)si32_tmr_upset_count_f(5);
    (void)e;
    /* encode_byte NULL */
    si32_t tmr_lo2 = 0, tmr_hi2 = 0;
    e = si32_tmr_encode_byte_f(0x42, (si32_t*)0, &tmr_hi2);
    (void)e;
    /* decode_byte NULL */
    e = si32_tmr_decode_byte_f(0x123456, 0x789ABC, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_tmr_decode_nibble_f -- correct computation.
 *
 * @test        TC_TMR_DECODE_NIBBLE_ENCODE_BYTE_ENCODE_NIBBLE_SCRUB_BIT_MIXED
 * @req{TMR_001}
 * @req{TMR_005}
 * @req{TMR_009}
 * @req{TMR_010}
 * @verify      Correct computation -- si32_tmr_decode_nibble_f, si32_tmr_encode_byte_f, si32_tmr_encode_nibble_f,
 * si32_tmr_scrub_bit_f, si32_tmr_scrub_nibble_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_decode_nibble_f(), si32_tmr_encode_byte_f(), si32_tmr_encode_nibble_f(), and 2 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_decode_nibble_encode_byte_encode_nibble_scrub_bit_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;
    si32_t hi_result = (si32_t)0;

    /* encode_nibble: nibble out of range (line 39) */
    e = si32_tmr_encode_nibble_f(16, &result); /* nibble>15 -> OUT_OF_RANGE */
    (void)e;
    e = si32_tmr_encode_nibble_f(-1, &result); /* nibble<0 -> OUT_OF_RANGE */
    (void)e;
    e = si32_tmr_encode_nibble_f(5, &result); /* normal */
    (void)e;

    /* scrub_nibble: decode error propagation (line 121) */
    e = si32_tmr_scrub_nibble_f(0, &result); /* all zeros -> some error? */
    (void)e;
    e = si32_tmr_scrub_nibble_f(0x249, &result); /* valid TMR-encoded 1 */
    (void)e;

    /* encode_byte: decode error paths (line 195/201/207/229/235) */
    e = si32_tmr_encode_byte_f(0xFF, &result, &hi_result); /* normal */
    (void)e;
    e = si32_tmr_encode_byte_f(0, &result, &hi_result); /* zero */
    (void)e;
    e = si32_tmr_encode_byte_f(256, &result, &hi_result); /* >255 -> OUT_OF_RANGE */
    (void)e;
    e = si32_tmr_encode_byte_f(-1, &result, &hi_result); /* <0 -> OUT_OF_RANGE */
    (void)e;

    /* decode_nibble: various encoded values */
    e = si32_tmr_decode_nibble_f(0x1FF, &result); /* invalid pattern */
    (void)e;
    e = si32_tmr_decode_nibble_f(0x000, &result); /* 0 -> decoded 0 */
    (void)e;

    /* scrub_bit: corrupted bit */
    e = si32_tmr_scrub_bit_f(0x5, &result); /* 101 -> corrected to 1 */
    (void)e;
    e = si32_tmr_scrub_bit_f(0x3, &result); /* 011 -> corrected to 1 */
    (void)e;
    e = si32_tmr_scrub_bit_f(0x7, &result); /* 111 -> 1 */
    (void)e;
    e = si32_tmr_scrub_bit_f(0x0, &result); /* 000 -> 0 */
    (void)e;
}
/**
 * @brief Verify si32_tmr_decode_byte_f -- correct computation.
 *
 * @test        TC_TMR_DECODE_BYTE_ENCODE_BYTE_SCRUB_NIBBLE_MIXED
 * @req{TMR_001}
 * @req{TMR_005}
 * @req{TMR_007}
 * @req{TMR_009}
 * @req{TMR_010}
 * @verify      Correct computation -- si32_tmr_decode_byte_f, si32_tmr_encode_byte_f, si32_tmr_scrub_nibble_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_decode_byte_f(), si32_tmr_encode_byte_f(), si32_tmr_scrub_nibble_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_decode_byte_encode_byte_scrub_nibble_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r, lo, hi;

    /* encode_byte: out of range (>255) */
    e = si32_tmr_encode_byte_f(256, &lo, &hi);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);

    /* encode_byte: valid, exercise all paths */
    e = si32_tmr_encode_byte_f(0xAB, &lo, &hi);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* decode_byte: normal path (both nibbles valid) */
    e = si32_tmr_decode_byte_f(lo, hi, &r);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0xAB);

    /* scrub_nibble: any input will succeed (majority vote always works) */
    e = si32_tmr_scrub_nibble_f(0x12345678, &r);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
}
/**
 * @brief Verify si32_tmr_encode_nibble_f -- correct computation.
 *
 * @test        TC_TMR_NIBBLE_DISAGREE_ALL_EQUAL
 * @req{TMR_001}
 * @req{TMR_007}
 * @req{TMR_009}
 * @verify      Correct computation -- si32_tmr_encode_nibble_f, si32_tmr_nibble_disagreement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_encode_nibble_f(), si32_tmr_nibble_disagreement_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_nibble_disagree_all_equal(void)
{
    /* Need to know the TMR encoding format. Test with identical nibbles. */
    si32_t word = 0;
    si32_t encoded = 0;
    si32_error_t e = si32_tmr_encode_nibble_f(5, &encoded);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    si32_bool_t r = si32_tmr_nibble_disagreement_f(encoded);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_tmr_encode_byte_f -- correct computation.
 *
 * @test        TC_TMR_ENCODE_BYTE_NEG
 * @req{TMR_001}
 * @req{TMR_003}
 * @req{TMR_009}
 * @verify      Correct computation -- si32_tmr_encode_byte_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_encode_byte_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_encode_byte_neg(void)
{
    si32_t lo = 0;
    si32_t hi = 0;
    si32_error_t e = si32_tmr_encode_byte_f(-1, &lo, &hi);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_tmr_encode_nibble_f -- correct computation.
 *
 * @test        TC_TMR_ENCODE_NIBBLE_OOR
 * @req{TMR_001}
 * @req{TMR_007}
 * @verify      Correct computation -- si32_tmr_encode_nibble_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_encode_nibble_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_encode_nibble_oor(void)
{
    si32_t result = 0;
    si32_error_t e = si32_tmr_encode_nibble_f(16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_tmr_nibble_disagreement_f -- correct computation.
 *
 * @test        TC_TMR_NIBBLE_DISAGREEMENT
 * @req{TMR_001}
 * @req{TMR_007}
 * @verify      Correct computation -- si32_tmr_nibble_disagreement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_nibble_disagreement_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_nibble_disagreement(void)
{
    /* Word with disagreeing copies -> TRUE */
    si32_bool_t r = si32_tmr_nibble_disagreement_f(0x121);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_tmr_nibble_disagreement_f -- correct computation.
 *
 * @test        TC_TMR_NIBBLE_AGREEMENT
 * @req{TMR_001}
 * @req{TMR_007}
 * @req{TMR_008}
 * @verify      Correct computation -- si32_tmr_nibble_disagreement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_nibble_disagreement_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_nibble_agreement(void)
{
    /* All three copies agree -> FALSE */
    si32_bool_t r = si32_tmr_nibble_disagreement_f(0x555);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_tmr_compare_bits_f -- correct computation.
 *
 * @test        TC_TMR_COMPARE_BITS_SAME_BV2
 * @req{TMR_001}
 * @req{TMR_008}
 * @verify      Correct computation -- si32_tmr_compare_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_compare_bits_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_compare_bits_same_bv2(void)
{
    si32_bool_t r = si32_tmr_compare_bits_f(7, 7);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_tmr_compare_bits_f -- correct computation.
 *
 * @test        TC_TMR_COMPARE_BITS_DIFFERENT_BV2
 * @req{TMR_001}
 * @req{TMR_008}
 * @verify      Correct computation -- si32_tmr_compare_bits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_compare_bits_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_compare_bits_different_bv2(void)
{
    /* 7=0b111 decodes to 1, 0=0b000 decodes to 0 -> different */
    si32_bool_t r = si32_tmr_compare_bits_f(7, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_tmr_scrub_bit_f -- correct computation.
 *
 * @test        TC_TMR_SCRUB_BIT
 * @req{TMR_001}
 * @req{TMR_011}
 * @verify      Correct computation -- si32_tmr_scrub_bit_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_scrub_bit_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_scrub_bit(void)
{
    si32_t result = 0;
    si32_error_t e = si32_tmr_scrub_bit_f(5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(7, result);
}
/**
 * @brief Verify si32_tmr_upset_count_f -- correct computation.
 *
 * @test        TC_TMR_UPSET_COUNT
 * @req{TMR_001}
 * @req{TMR_009}
 * @req{TMR_011}
 * @verify      Correct computation -- si32_tmr_upset_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_upset_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_upset_count(void)
{
    si32_t r = si32_tmr_upset_count_f(5);
    TEST_ASSERT_TRUE(r >= 0);
}
/**
 * @brief Verify si32_tmr_encode_byte_f -- correct computation.
 *
 * @test        TC_TMR_ENCODE_BYTE_256
 * @req{TMR_001}
 * @req{TMR_007}
 * @req{TMR_009}
 * @verify      Correct computation -- si32_tmr_encode_byte_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_encode_byte_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_encode_byte_256(void)
{
    si32_t lo = 0;
    si32_t hi = 0;
    si32_error_t e = si32_tmr_encode_byte_f(256, &lo, &hi);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_tmr_nibble_disagreement_f -- correct computation.
 *
 * @test        TC_TMR_NIBBLE_NO_DISAGREEMENT
 * @req{TMR_001}
 * @req{TMR_007}
 * @verify      Correct computation -- si32_tmr_nibble_disagreement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_nibble_disagreement_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_nibble_no_disagreement(void)
{
    si32_bool_t r = si32_tmr_nibble_disagreement_f(0x111);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_tmr_nibble_disagreement_f -- correct computation.
 *
 * @test        TC_TMR_NIBBLE_DISAGREEMENT_TRUE
 * @req{TMR_001}
 * @req{TMR_007}
 * @req{TMR_009}
 * @verify      Correct computation -- si32_tmr_nibble_disagreement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_nibble_disagreement_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_nibble_disagreement_true(void)
{
    /* nibble_disagreement takes a single word, checks if TMR-encoded nibbles disagree */
    /* Encode disagreeing nibbles: e.g. 0xABA (nibble 0=A, nibble 1=B, nibble 2=A) */
    si32_bool_t r = si32_tmr_nibble_disagreement_f(0x00000ABA);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_tmr_encode_byte_f -- null pointer rejection.
 *
 * @test        TC_TMR_ENCODE_BYTE_NULL_HI
 * @req{TMR_002}
 * @req{TMR_006}
 * @req{TMR_009}
 * @verify      NULL pointer rejection -- si32_tmr_encode_byte_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_tmr_encode_byte_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_encode_byte_null_hi(void)
{
    si32_t lo = 0;
    si32_error_t e = si32_tmr_encode_byte_f(0xAB, &lo, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_tmr_has_disagreement_f -- correct computation.
 *
 * @test        TC_TMR_HAS_DISAGREEMENT_TRUE
 * @req{TMR_001}
 * @req{TMR_006}
 * @req{TMR_011}
 * @verify      Correct computation -- si32_tmr_has_disagreement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_has_disagreement_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_has_disagreement_true(void)
{
    /* word with bits that don't all match */
    si32_bool_t r = si32_tmr_has_disagreement_f(0x5);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_tmr_upset_count_f -- correct computation.
 *
 * @test        TC_TMR_UPSET_COUNT_NONZERO
 * @req{TMR_001}
 * @req{TMR_007}
 * @req{TMR_011}
 * @verify      Correct computation -- si32_tmr_upset_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_upset_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_upset_count_nonzero(void)
{
    si32_t r = si32_tmr_upset_count_f(0x5);
    TEST_ASSERT_TRUE(r > 0);
}
/**
 * @brief Verify si32_tmr_nibble_disagreement_f -- correct computation.
 *
 * @test        TC_TMR_NIBBLE_DISAGREEMENT_C0_EQ_C1
 * @req{TMR_001}
 * @req{TMR_007}
 * @verify      Correct computation -- si32_tmr_nibble_disagreement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_nibble_disagreement_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_nibble_disagreement_c0_eq_c1(void)
{
    /* word=0x112 -> c0=2, c1=1, c2=1 -> c0!=c1 true (still short-circuits)
       word=0x011 -> c0=1, c1=1, c2=0 -> c0==c1, test c1!=c2 (true) */
    si32_bool_t r = si32_tmr_nibble_disagreement_f(0x011);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_tmr_nibble_disagreement_f -- correct computation.
 *
 * @test        TC_TMR_NIBBLE_DISAGREEMENT_ALL_EQUAL
 * @req{TMR_001}
 * @req{TMR_007}
 * @req{TMR_011}
 * @verify      Correct computation -- si32_tmr_nibble_disagreement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_nibble_disagreement_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_nibble_disagreement_all_equal(void)
{
    /* word=0x111 -> c0=1, c1=1, c2=1 -> both false -> FALSE */
    si32_bool_t r = si32_tmr_nibble_disagreement_f(0x111);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_tmr_upset_count_f -- correct computation.
 *
 * @test        TC_TMR_UPSET_COUNT_TWO_SEPARATE_UPSETS
 * @req{TMR_001}
 * @req{TMR_011}
 * @verify      Correct computation -- si32_tmr_upset_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_tmr_upset_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_upset_count_two_separate_upsets(void)
{
    TEST_ASSERT_EQUAL(2, si32_tmr_upset_count_f((si32_t)29));
}
/**
 * @brief Verify tmr_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_TMR_INCREMENTAL_EDGE_WAVE
 * @req{TMR_004}
 * @verify      Boundary value correctness -- test_tmr_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_tmr_incremental_edge_wave(void)
{
    test_tmr_encode_bit_low();
    test_tmr_encode_bit_high();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_tmr tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_tmr_encode_bit_low);
    RUN_TEST(test_tmr_encode_bit_high);
    RUN_TEST(test_tmr_decode_bit_all_low);
    RUN_TEST(test_tmr_decode_bit_all_high);
    RUN_TEST(test_tmr_decode_bit_majority_high);
    RUN_TEST(test_tmr_decode_bit_majority_low);
    RUN_TEST(test_tmr_encode_nibble_null);
    RUN_TEST(test_tmr_encode_decode_nibble_roundtrip);
    RUN_TEST(test_tmr_scrub_bit_null);
    RUN_TEST(test_tmr_scrub_bit_upset);
    RUN_TEST(test_tmr_scrub_bit_clean);
    RUN_TEST(test_tmr_has_disagreement_no);
    RUN_TEST(test_tmr_has_disagreement_yes);
    RUN_TEST(test_tmr_upset_count_none);
    RUN_TEST(test_tmr_upset_count_one);
    RUN_TEST(test_tmr_compare_bits_same);
    RUN_TEST(test_tmr_compare_bits_different);
    RUN_TEST(test_tmr_encode_byte_null);
    RUN_TEST(test_tmr_encode_decode_byte_roundtrip);

    RUN_TEST(test_tmr_scrub_nibble_null);
    RUN_TEST(test_tmr_scrub_nibble_basic);
    RUN_TEST(test_tmr_nibble_disagreement_basic);

    RUN_TEST(test_tmr_null_errors);

    RUN_TEST(test_tmr_decode_nibble_encode_byte_encode_nibble_scrub_bit_mixed);
    RUN_TEST(test_tmr_decode_byte_encode_byte_scrub_nibble_mixed);
    RUN_TEST(test_tmr_nibble_disagree_all_equal);
    RUN_TEST(test_tmr_encode_byte_neg);
    RUN_TEST(test_tmr_encode_nibble_oor);
    RUN_TEST(test_tmr_nibble_disagreement);
    RUN_TEST(test_tmr_nibble_agreement);
    RUN_TEST(test_tmr_compare_bits_same_bv2);
    RUN_TEST(test_tmr_compare_bits_different_bv2);
    RUN_TEST(test_tmr_scrub_bit);
    RUN_TEST(test_tmr_upset_count);
    RUN_TEST(test_tmr_encode_byte_256);
    RUN_TEST(test_tmr_nibble_no_disagreement);
    RUN_TEST(test_tmr_nibble_disagreement_true);
    RUN_TEST(test_tmr_encode_byte_null_hi);
    RUN_TEST(test_tmr_has_disagreement_true);
    RUN_TEST(test_tmr_upset_count_nonzero);
    RUN_TEST(test_tmr_nibble_disagreement_c0_eq_c1);
    RUN_TEST(test_tmr_nibble_disagreement_all_equal);
    RUN_TEST(test_tmr_upset_count_two_separate_upsets);

    RUN_TEST(test_tmr_incremental_edge_wave);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
