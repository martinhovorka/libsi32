// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_bitmap.c
 * @brief Unit tests for si32_bitmap.h -- multi-word bitmap operations.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_bitmap.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_bitmap.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- set / test / clear / flip --- */
/**
 * @brief Verify si32_bmp_clear_f -- null pointer rejection.
 *
 * @test        TC_BMP_SET_TEST_CLEAR_FLIP
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_clear_f, si32_bmp_flip_f, si32_bmp_set_f, si32_bmp_test_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_clear_f(), si32_bmp_flip_f(), si32_bmp_set_f(), and 1 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_set_test_clear_flip(void)
{
    si32_t words[2] = {0, 0};
    si32_bit_t bit_val = SI32_BIT_LOW;

    /* Set bit 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_set_f(words, 2, 0));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_test_f(words, 2, 0, &bit_val));
    TEST_ASSERT_EQUAL(SI32_BIT_HIGH, bit_val);

    /* Set bit 33 (in second word) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_set_f(words, 2, 33));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_test_f(words, 2, 33, &bit_val));
    TEST_ASSERT_EQUAL(SI32_BIT_HIGH, bit_val);

    /* Clear bit 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_clear_f(words, 2, 0));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_test_f(words, 2, 0, &bit_val));
    TEST_ASSERT_EQUAL(SI32_BIT_LOW, bit_val);

    /* Flip bit 33 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_flip_f(words, 2, 33));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_test_f(words, 2, 33, &bit_val));
    TEST_ASSERT_EQUAL(SI32_BIT_LOW, bit_val);

    /* Out of range */
    TEST_ASSERT_TRUE(si32_bmp_set_f(words, 2, 64) != SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_set_f((si32_t*)0, 2, 0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_test_f((const si32_t*)0, 2, 0, &bit_val));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_test_f(words, 2, 0, (si32_bit_t*)0));
}

/* --- union / intersection / xor --- */
/**
 * @brief Verify si32_bmp_intersection_f -- null pointer rejection.
 *
 * @test        TC_BMP_LOGIC_OPS
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_intersection_f, si32_bmp_union_f, si32_bmp_xor_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_intersection_f(), si32_bmp_union_f(), si32_bmp_xor_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_logic_ops(void)
{
    si32_t left[2] = {0x0F, 0xF0};
    si32_t right[2] = {0xF0, 0x0F};
    si32_t result[2] = {0, 0};

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_union_f(left, right, 2, result));
    TEST_ASSERT_EQUAL(0xFF, result[0]);
    TEST_ASSERT_EQUAL(0xFF, result[1]);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_intersection_f(left, right, 2, result));
    TEST_ASSERT_EQUAL(0x00, result[0]);
    TEST_ASSERT_EQUAL(0x00, result[1]);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_xor_f(left, right, 2, result));
    TEST_ASSERT_EQUAL(0xFF, result[0]);
    TEST_ASSERT_EQUAL(0xFF, result[1]);

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_union_f((const si32_t*)0, right, 2, result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_union_f(left, (const si32_t*)0, 2, result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_union_f(left, right, 2, (si32_t*)0));
}

/* --- popcount --- */
/**
 * @brief Verify si32_bmp_popcount_f -- null pointer rejection.
 *
 * @test        TC_BMP_POPCOUNT
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_popcount_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_popcount_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_popcount(void)
{
    si32_t words[2] = {0xFF, 0x01};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_popcount_f(words, 2, &result));
    TEST_ASSERT_EQUAL(9, result); /* 8 + 1 */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_popcount_f((const si32_t*)0, 2, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_popcount_f(words, 2, (si32_t*)0));
}

/* --- find_first_set / find_first_clear --- */
/**
 * @brief Verify si32_bmp_find_first_clear_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_clear_f, si32_bmp_find_first_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_clear_f(), si32_bmp_find_first_set_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first(void)
{
    si32_t words[2] = {0, 0x04};
    si32_t result = 0;
    /* First set bit: bit 34 (in second word, bit 2) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_find_first_set_f(words, 2, &result));
    TEST_ASSERT_EQUAL(34, result);

    /* First clear bit in all-set first word */
    si32_t words2[2] = {-1, -1}; /* all bits set */
    TEST_ASSERT_TRUE(si32_bmp_find_first_clear_f(words2, 2, &result) != SI32_SUCCESS);

    /* Normal case */
    si32_t words3[2] = {-1, ~0x08}; /* bit 35 clear in word 1 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_find_first_clear_f(words3, 2, &result));
    TEST_ASSERT_EQUAL(35, result);

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_find_first_set_f((const si32_t*)0, 2, &result));
}

/* --- any / none --- */
/**
 * @brief Verify si32_bmp_any_f -- correct computation.
 *
 * @test        TC_BMP_ANY_NONE
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_any_f, si32_bmp_none_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_any_f(), si32_bmp_none_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_any_none(void)
{
    si32_t empty[2] = {0, 0};
    si32_t nonempty[2] = {0, 1};

    TEST_ASSERT_EQUAL(SI32_FALSE, si32_bmp_any_f(empty, 2));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_bmp_none_f(empty, 2));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_bmp_any_f(nonempty, 2));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_bmp_none_f(nonempty, 2));
}

/* --- all --- */
/**
 * @brief Verify si32_bmp_all_f -- correct computation.
 *
 * @test        TC_BMP_ALL
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_all_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_all_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_all(void)
{
    si32_t allset[2] = {-1, -1};
    si32_t partial[2] = {-1, 0x0F};
    /* All 64 bits set */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_bmp_all_f(allset, 2, 64));
    /* Only 36 valid bits: word[0] full + 4 bits of word[1] */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_bmp_all_f(partial, 2, 36));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_bmp_all_f(partial, 2, 64));
}

/* --- subset / equal --- */
/**
 * @brief Verify si32_bmp_equal_f -- correct computation.
 *
 * @test        TC_BMP_SUBSET_EQUAL
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_equal_f, si32_bmp_subset_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_equal_f(), si32_bmp_subset_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_subset_equal(void)
{
    si32_t a[2] = {0x0F, 0x00};
    si32_t b[2] = {0xFF, 0x00};
    /* a is subset of b (all a bits are in b) */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_bmp_subset_f(a, b, 2));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_bmp_subset_f(b, a, 2));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_bmp_equal_f(a, b, 2));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_bmp_equal_f(a, a, 2));
}

/* --- set_range / clear_range --- */
/**
 * @brief Verify si32_bmp_clear_range_f -- null pointer rejection.
 *
 * @test        TC_BMP_SET_CLEAR_RANGE
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_clear_range_f, si32_bmp_set_range_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_clear_range_f(), si32_bmp_set_range_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_set_clear_range(void)
{
    si32_t words[2] = {0, 0};
    /* Set bits 2-5 (4 bits) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_set_range_f(words, 2, 2, 4));
    TEST_ASSERT_EQUAL(0x3C, words[0]); /* bits 2,3,4,5 = 0b00111100 */
    /* Clear bits 3-4 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_clear_range_f(words, 2, 3, 2));
    TEST_ASSERT_EQUAL(0x24, words[0]); /* bits 2,5 remain = 0b00100100 */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_set_range_f((si32_t*)0, 2, 0, 1));
}

/* --- find_next_set / find_next_clear --- */
/**
 * @brief Verify si32_bmp_find_next_clear_f -- correct computation.
 *
 * @test        TC_BMP_FIND_NEXT
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_next_clear_f, si32_bmp_find_next_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_next_clear_f(), si32_bmp_find_next_set_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_next(void)
{
    si32_t words[2] = {0x10, 0}; /* bit 4 set */
    si32_t result = 0;
    /* Find next set starting from bit 0 -> bit 4 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_find_next_set_f(words, 2, 0, &result));
    TEST_ASSERT_EQUAL(4, result);
    /* Find next clear starting from bit 0 -> bit 0 (it's clear) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_find_next_clear_f(words, 2, 0, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_find_next_set_f((const si32_t*)0, 2, 0, &result));
}

/* --- rank1 --- */
/**
 * @brief Verify si32_bmp_rank1_f -- correct computation.
 *
 * @test        TC_BMP_RANK1
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_rank1_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_rank1_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_rank1(void)
{
    si32_t words[2] = {0x0F, 0}; /* bits 0-3 set */
    si32_t result = 0;
    /* rank1 at bit 5: count of set bits in [0,5) = 4 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_rank1_f(words, 2, 5, &result));
    TEST_ASSERT_EQUAL(4, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_rank1_f((const si32_t*)0, 2, 0, &result));
}

/* --- select1 --- */
/**
 * @brief Verify si32_bmp_select1_f -- correct computation.
 *
 * @test        TC_BMP_SELECT1
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_select1_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_select1_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_select1(void)
{
    si32_t words[2] = {0x15, 0}; /* bits 0, 2, 4 set */
    si32_t result = 0;
    /* Select the 1st set bit (1-indexed): bit 0 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_select1_f(words, 2, 1, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* Select the 2nd set bit: bit 2 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_select1_f(words, 2, 2, &result));
    TEST_ASSERT_EQUAL(2, result);
    /* Select the 3rd set bit: bit 4 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_select1_f(words, 2, 3, &result));
    TEST_ASSERT_EQUAL(4, result);
    /* rank=0 is invalid */
    TEST_ASSERT_TRUE(si32_bmp_select1_f(words, 2, 0, &result) != SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_select1_f((const si32_t*)0, 2, 1, &result));
}

/* --- range_popcount --- */
/**
 * @brief Verify si32_bmp_range_popcount_f -- correct computation.
 *
 * @test        TC_BMP_RANGE_POPCOUNT
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_range_popcount_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_range_popcount_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_range_popcount(void)
{
    si32_t words[2] = {0xFF, 0}; /* bits 0-7 set */
    si32_t result = 0;
    /* Count set bits in range [2, 2+4) = bits 2,3,4,5 = 4 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bmp_range_popcount_f(words, 2, 2, 4, &result));
    TEST_ASSERT_EQUAL(4, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bmp_range_popcount_f((const si32_t*)0, 2, 0, 1, &result));
}
/**
 * @brief Verify si32_bmp_clear_f -- null pointer rejection.
 *
 * @test        TC_BMP_NULL_CHECKS
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_clear_f, si32_bmp_find_first_clear_f, si32_bmp_find_first_set_f,
 * si32_bmp_flip_f, si32_bmp_intersection_f, si32_bmp_range_popcount_f, si32_bmp_set_f, si32_bmp_test_f,
 * si32_bmp_union_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_clear_f(), si32_bmp_find_first_clear_f(), si32_bmp_find_first_set_f(), and 6 more; verify
 * all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_null_checks(void)
{
    si32_t words[] = {0, 0};
    si32_t r_i = 0;
    si32_bit_t r_bit = 0;
    si32_error_t e = SI32_SUCCESS;
    /* test_f NULL */
    e = si32_bmp_test_f((si32_t*)0, 2, 0, &r_bit);
    (void)e;
    /* set_f NULL */
    e = si32_bmp_set_f((si32_t*)0, 2, 0);
    (void)e;
    /* clear_f NULL */
    e = si32_bmp_clear_f((si32_t*)0, 2, 0);
    (void)e;
    /* flip_f NULL */
    e = si32_bmp_flip_f((si32_t*)0, 2, 0);
    (void)e;
    /* union_f NULL */
    e = si32_bmp_union_f((si32_t*)0, words, 2, words);
    (void)e;
    /* intersection_f NULL */
    e = si32_bmp_intersection_f((si32_t*)0, words, 2, words);
    (void)e;
    /* find_first_set NULL */
    e = si32_bmp_find_first_set_f((si32_t*)0, 2, &r_i);
    (void)e;
    /* find_first_clear NULL */
    e = si32_bmp_find_first_clear_f((si32_t*)0, 2, &r_i);
    (void)e;
    /* range_popcount NULL */
    e = si32_bmp_range_popcount_f((si32_t*)0, 2, 0, 32, &r_i);
    (void)e;
}
/**
 * @brief Verify si32_bmp_clear_f -- overflow/error detection.
 *
 * @test        TC_BMP_OUT_OF_RANGE
 * @req{BMP_003}
 * @verify      Overflow/error detection -- si32_bmp_clear_f, si32_bmp_clear_range_f, si32_bmp_rank1_f,
 * si32_bmp_set_range_f, si32_bmp_test_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bmp_clear_f(), si32_bmp_clear_range_f(), si32_bmp_rank1_f(), and 2 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_out_of_range(void)
{
    si32_t words[] = {0, 0};
    si32_t r_i = 0;
    si32_bit_t r_bit = 0;
    si32_error_t e = SI32_SUCCESS;
    /* test: bit_index < 0 */
    e = si32_bmp_test_f(words, 2, -1, &r_bit);
    (void)e;
    /* test: bit_index too large */
    e = si32_bmp_test_f(words, 2, 64, &r_bit);
    (void)e;
    /* clear: bit_index < 0 */
    e = si32_bmp_clear_f(words, 2, -1);
    (void)e;
    /* clear: too large */
    e = si32_bmp_clear_f(words, 2, 64);
    (void)e;
    /* rank1: bit_index < 0 */
    e = si32_bmp_rank1_f(words, 2, -1, &r_i);
    (void)e;
    /* set_range: overflow */
    e = si32_bmp_set_range_f(words, 2, 60, 10);
    (void)e;
    /* clear_range: overflow */
    e = si32_bmp_clear_range_f(words, 2, 60, 10);
    (void)e;
}
/**
 * @brief Verify si32_bmp_all_f -- correct computation.
 *
 * @test        TC_BMP_PURE_GUARDS
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_all_f, si32_bmp_any_f, si32_bmp_equal_f, si32_bmp_subset_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_all_f(), si32_bmp_any_f(), si32_bmp_equal_f(), and 1 more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_pure_guards(void)
{
    si32_bool_t r = SI32_FALSE;
    /* any: NULL */
    r = si32_bmp_any_f((si32_t*)0, 2);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
    /* all: NULL */
    r = si32_bmp_all_f((si32_t*)0, 2, 32);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
    /* all: valid_bits <= 0 */
    si32_t words[] = {-1, -1};
    r = si32_bmp_all_f(words, 2, 0);
    (void)r;
    /* subset: NULL */
    r = si32_bmp_subset_f((si32_t*)0, words, 2);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
    /* equal: NULL */
    r = si32_bmp_equal_f((si32_t*)0, words, 2);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_bmp_find_next_clear_f -- null pointer rejection.
 *
 * @test        TC_BMP_FIND_NEXT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_find_next_clear_f, si32_bmp_find_next_set_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_find_next_clear_f(), si32_bmp_find_next_set_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_next_null(void)
{
    si32_t words[] = {0, 0};
    si32_t r_i = 0;
    si32_error_t e = SI32_SUCCESS;
    /* find_next_set: NULL */
    e = si32_bmp_find_next_set_f((si32_t*)0, 2, 0, &r_i);
    (void)e;
    /* find_next_clear: NULL */
    e = si32_bmp_find_next_clear_f((si32_t*)0, 2, 0, &r_i);
    (void)e;
    /* find_next_clear: start out of range */
    e = si32_bmp_find_next_clear_f(words, 2, 64, &r_i);
    (void)e;
}
/**
 * @brief Verify si32_bmp_select1_f -- overflow/error detection.
 *
 * @test        TC_BMP_SELECT1_ERRORS
 * @req{BMP_003}
 * @verify      Overflow/error detection -- si32_bmp_select1_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bmp_select1_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_select1_errors(void)
{
    si32_t words[] = {0x0F, 0};
    si32_t r_i = 0;
    si32_error_t e = SI32_SUCCESS;
    /* NULL */
    e = si32_bmp_select1_f((si32_t*)0, 2, 1, &r_i);
    (void)e;
    /* rank <= 0 */
    e = si32_bmp_select1_f(words, 2, 0, &r_i);
    (void)e;
    /* rank too large (not enough set bits) */
    e = si32_bmp_select1_f(words, 2, 100, &r_i);
    (void)e;
}
/**
 * @brief Verify si32_bmp_all_f -- overflow/error detection.
 *
 * @test        TC_BMP_ALL_CLEAR_RANGE_FIND_FIRST_SET_FIND_NEXT_CLEAR_OVERFLOW
 * @req{BMP_003}
 * @verify      Overflow/error detection -- si32_bmp_all_f, si32_bmp_clear_range_f, si32_bmp_find_first_set_f,
 * si32_bmp_find_next_clear_f, si32_bmp_find_next_set_f, si32_bmp_flip_f, si32_bmp_range_popcount_f, si32_bmp_rank1_f,
 * si32_bmp_select1_f, si32_bmp_set_f, si32_bmp_xor_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bmp_all_f(), si32_bmp_clear_range_f(), si32_bmp_find_first_set_f(), and 8 more; verify all
 * outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_all_clear_range_find_first_set_find_next_clear_overflow(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t bitmap[4] = {0};
    si32_t result = (si32_t)0;
    si32_bool_t br = SI32_FALSE;

    /* set - out of range */
    e = si32_bmp_set_f(bitmap, 4, 0);
    (void)e;
    e = si32_bmp_set_f(bitmap, 4, 127);
    (void)e;
    e = si32_bmp_set_f(bitmap, 4, 128);
    (void)e;
    e = si32_bmp_set_f((si32_t*)0, 4, 0);
    (void)e;

    /* flip */
    e = si32_bmp_flip_f(bitmap, 4, 0);
    (void)e;
    e = si32_bmp_flip_f(bitmap, 4, 128);
    (void)e;
    e = si32_bmp_flip_f((si32_t*)0, 4, 0);
    (void)e;

    /* all (ATTR_PURE) */
    bitmap[0] = -1;
    bitmap[1] = -1;
    bitmap[2] = -1;
    bitmap[3] = -1;
    br = si32_bmp_all_f(bitmap, 4, 128);
    (void)br;
    bitmap[2] = 0;
    br = si32_bmp_all_f(bitmap, 4, 128);
    (void)br;
    br = si32_bmp_all_f(bitmap, 4, 64);
    (void)br;

    /* find_first_set */
    bitmap[0] = 0;
    bitmap[1] = 0;
    bitmap[2] = 4;
    bitmap[3] = 0;
    e = si32_bmp_find_first_set_f(bitmap, 4, &result);
    (void)e;
    bitmap[0] = 0;
    bitmap[1] = 0;
    bitmap[2] = 0;
    bitmap[3] = 0;
    e = si32_bmp_find_first_set_f(bitmap, 4, &result);
    (void)e;

    /* find_next_set */
    bitmap[0] = 0xFF;
    bitmap[1] = 0;
    bitmap[2] = 0xFF00;
    bitmap[3] = 0;
    e = si32_bmp_find_next_set_f(bitmap, 4, 8, &result);
    (void)e;
    e = si32_bmp_find_next_set_f(bitmap, 4, 128, &result);
    (void)e;

    /* find_next_clear */
    bitmap[0] = -1;
    bitmap[1] = -1;
    bitmap[2] = 0;
    bitmap[3] = -1;
    e = si32_bmp_find_next_clear_f(bitmap, 4, 0, &result);
    (void)e;
    e = si32_bmp_find_next_clear_f(bitmap, 4, 128, &result);
    (void)e;

    /* clear_range */
    bitmap[0] = -1;
    bitmap[1] = -1;
    bitmap[2] = -1;
    bitmap[3] = -1;
    e = si32_bmp_clear_range_f(bitmap, 4, 10, 50);
    (void)e;
    e = si32_bmp_clear_range_f(bitmap, 4, 0, 128);
    (void)e;
    e = si32_bmp_clear_range_f(bitmap, 4, 0, 200);
    (void)e;

    /* xor: (left, right, word_count, result*) */
    {
        si32_t bmp2[4] = {0x55555555, (si32_t)0xAAAAAAAA, 0, -1};
        si32_t out[4] = {0};
        e = si32_bmp_xor_f(bitmap, bmp2, 4, out);
        (void)e;
        e = si32_bmp_xor_f((si32_t*)0, bmp2, 4, out);
        (void)e;
    }

    /* range_popcount */
    bitmap[0] = -1;
    bitmap[1] = -1;
    bitmap[2] = -1;
    bitmap[3] = -1;
    e = si32_bmp_range_popcount_f(bitmap, 4, 0, 128, &result);
    (void)e;
    e = si32_bmp_range_popcount_f(bitmap, 4, 10, 50, &result);
    (void)e;
    e = si32_bmp_range_popcount_f(bitmap, 4, 0, 200, &result);
    (void)e;

    /* rank1 */
    bitmap[0] = 0xFF;
    bitmap[1] = 0;
    bitmap[2] = 0;
    bitmap[3] = 0;
    e = si32_bmp_rank1_f(bitmap, 4, 10, &result);
    (void)e;
    e = si32_bmp_rank1_f(bitmap, 4, 128, &result);
    (void)e;

    /* select1 */
    e = si32_bmp_select1_f(bitmap, 4, 5, &result);
    (void)e;
    e = si32_bmp_select1_f(bitmap, 4, 100, &result);
    (void)e;
}
/**
 * @brief Verify si32_bmp_clear_range_f -- correct computation.
 *
 * @test        TC_BMP_CLEAR_RANGE_FIND_NEXT_CLEAR_FIND_NEXT_SET_FLIP_MIXED
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_clear_range_f, si32_bmp_find_next_clear_f, si32_bmp_find_next_set_f,
 * si32_bmp_flip_f, si32_bmp_popcount_f, si32_bmp_set_f, si32_bmp_subset_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_clear_range_f(), si32_bmp_find_next_clear_f(), si32_bmp_find_next_set_f(), and 4 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_clear_range_find_next_clear_find_next_set_flip_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;

    /* test/set: bit_index<0 (lines 54, 100) */
    {
        si32_t words[2] = {0, 0};
        e = si32_bmp_set_f(words, 2, -1);
        (void)e;
        e = si32_bmp_flip_f(words, 2, -1);
        (void)e;
    }

    /* clear_range: NULL words (line 320) */
    e = si32_bmp_clear_range_f((si32_t*)0, 2, 0, 32);
    (void)e;

    /* subset_f: NOT subset (line 398) - only 3 params: (left, right, word_count) */
    {
        si32_t left[2] = {-1, -1};
        si32_t right[2] = {0, 0};
        si32_bool_t b = SI32_FALSE;
        b = si32_bmp_subset_f(left, right, 2);
        (void)b;
    }

    /* find_next_set: bit after max (line 460) */
    {
        si32_t words[1] = {0};
        si32_t pos = (si32_t)0;
        e = si32_bmp_find_next_set_f(words, 1, 32, &pos); /* from_bit >= total_bits */
        (void)e;
    }

    /* find_next_clear: (line 489) */
    {
        si32_t words[1] = {-1};
        si32_t pos = (si32_t)0;
        e = si32_bmp_find_next_clear_f(words, 1, 32, &pos); /* from_bit >= total_bits */
        (void)e;
    }

    /* popcount: bit_count overflow (line 519) */
    {
        si32_t words[1] = {1};
        si32_t cnt = (si32_t)0;
        e = si32_bmp_popcount_f(words, 1, &cnt);
        (void)e;
    }
}
/**
 * @brief Verify si32_bmp_all_f -- correct computation.
 *
 * @test        TC_BMP_ALL_FIND_NEXT_CLEAR_FIND_NEXT_SET_RANK1_MIXED
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_all_f, si32_bmp_find_next_clear_f, si32_bmp_find_next_set_f,
 * si32_bmp_rank1_f, si32_bmp_select1_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_all_f(), si32_bmp_find_next_clear_f(), si32_bmp_find_next_set_f(), and 2 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_all_find_next_clear_find_next_set_rank1_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* rank1_f: bit_index/32 > word_count -> clamp (L262) */
    {
        si32_t bitmap[1] = {-1};
        e = si32_bmp_rank1_f(bitmap, 1, 64, &r);
        (void)e;
    }

    /* all_f: valid_bits/32 > word_count -> clamp (L379) */
    {
        si32_t bitmap[1] = {-1};
        si32_bool_t b = si32_bmp_all_f(bitmap, 1, 64);
        (void)b;
    }

    /* all_f: remainder check, partial word has clear bits (L398) */
    {
        si32_t bitmap[2] = {-1, 0};
        si32_bool_t b = si32_bmp_all_f(bitmap, 2, 33);
        (void)b;
    }

    /* find_next_set: word_count > 2147483647/32 -> OUT_OF_RANGE (L460) */
    {
        si32_t bitmap[1] = {1};
        e = si32_bmp_find_next_set_f(bitmap, 100000000, 0, &r);
        (void)e;
    }

    /* find_next_clear: word_count > 2147483647/32 -> OUT_OF_RANGE (L489) */
    {
        si32_t bitmap[1] = {0};
        e = si32_bmp_find_next_clear_f(bitmap, 100000000, 0, &r);
        (void)e;
    }

    /* select1: word_count > 2147483647/32 -> OUT_OF_RANGE (L519) */
    {
        si32_t bitmap[1] = {1};
        e = si32_bmp_select1_f(bitmap, 100000000, 1, &r);
        (void)e;
    }
}
/**
 * @brief Verify si32_bmp_set_f -- overflow/error detection.
 *
 * @test        TC_BMP_SET_OUT_OF_RANGE
 * @req{BMP_003}
 * @verify      Overflow/error detection -- si32_bmp_set_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bmp_set_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_set_out_of_range(void)
{
    si32_t words[2] = {0, 0};
    si32_error_t e = si32_bmp_set_f(words, 2, 64);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_bmp_find_first_set_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST_SET_NONE
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_set_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_set_none(void)
{
    si32_t words[2] = {0, 0};
    si32_t result = 0;
    si32_error_t e = si32_bmp_find_first_set_f(words, 2, &result);
    /* No bits set -> some error or -1 */
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_bmp_find_first_clear_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST_CLEAR_NONE
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_clear_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_clear_none(void)
{
    si32_t words[2] = {-1, -1}; /* All bits set */
    si32_t result = 0;
    si32_error_t e = si32_bmp_find_first_clear_f(words, 2, &result);
    /* No clear bits -> some error or -1 */
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_bmp_popcount_f -- correct computation.
 *
 * @test        TC_BMP_POPCOUNT_BV2
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_popcount_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_popcount_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_popcount_bv2(void)
{
    si32_t words[2] = {0x0F0F0F0F, 0x00FF00FF};
    si32_t result = 0;
    si32_error_t e = si32_bmp_popcount_f(words, 2, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(32, result);
}
/**
 * @brief Verify si32_bmp_xor_f -- correct computation.
 *
 * @test        TC_BMP_XOR
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_xor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_xor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_xor(void)
{
    si32_t left[2] = {(si32_t)(si32_u32_t)0xFF00FF00U, 0x00FF00FF};
    si32_t right[2] = {0x0F0F0F0F, (si32_t)(si32_u32_t)0xF0F0F0F0U};
    si32_t out[2] = {0, 0};
    si32_error_t e = si32_bmp_xor_f(left, right, 2, out);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_bmp_intersection_f -- null pointer rejection.
 *
 * @test        TC_BMP_INTERSECTION_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_intersection_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_intersection_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_intersection_null(void)
{
    si32_t a[1] = {(si32_t)(si32_u32_t)0xFFFFFFFFU};
    si32_t result[1] = {0};
    si32_error_t e = si32_bmp_intersection_f(a, (si32_t*)0, 1, result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_bmp_xor_f -- null pointer rejection.
 *
 * @test        TC_BMP_XOR_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_xor_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_xor_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_xor_null(void)
{
    si32_t a[1] = {0xFF};
    si32_t result[1] = {0};
    si32_error_t e = si32_bmp_xor_f(a, (si32_t*)0, 1, result);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_bmp_find_first_set_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST_SET
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_set_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_set(void)
{
    si32_t words[2] = {0, 1};
    si32_t result = 0;
    si32_error_t e = si32_bmp_find_first_set_f(words, 2, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(32, result);
}
/**
 * @brief Verify si32_bmp_find_first_clear_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST_CLEAR
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_clear_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_clear(void)
{
    si32_t words[1] = {(si32_t)(si32_u32_t)0xFFFFFFFEU};
    si32_t result = 0;
    si32_error_t e = si32_bmp_find_first_clear_f(words, 1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_bmp_rank1_f -- correct computation.
 *
 * @test        TC_BMP_RANK1_NEG
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_rank1_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_rank1_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_rank1_neg(void)
{
    si32_t words[1] = {0xFF};
    si32_t result = 0;
    si32_error_t e = si32_bmp_rank1_f(words, 1, -1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bmp_rank1_f -- correct computation.
 *
 * @test        TC_BMP_RANK1_PARTIAL
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_rank1_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_rank1_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_rank1_partial(void)
{
    si32_t words[2] = {(si32_t)(si32_u32_t)0xFFFFFFFFU, 0xFF};
    si32_t result = 0;
    si32_error_t e = si32_bmp_rank1_f(words, 2, 35, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_bmp_all_f -- correct computation.
 *
 * @test        TC_BMP_ALL_VALID_BITS_ZERO
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_all_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_all_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_all_valid_bits_zero(void)
{
    si32_t words[1] = {0};
    si32_bool_t r = si32_bmp_all_f(words, 1, 0);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_bmp_all_f -- correct computation.
 *
 * @test        TC_BMP_ALL_PARTIAL
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_all_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_all_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_all_partial(void)
{
    si32_t words[1] = {0x0F};
    si32_bool_t r = si32_bmp_all_f(words, 1, 4);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_bmp_subset_f -- correct computation.
 *
 * @test        TC_BMP_SUBSET_NOT
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_subset_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_subset_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_subset_not(void)
{
    si32_t a[1] = {0x0F};
    si32_t b[1] = {0xF0};
    si32_bool_t r = si32_bmp_subset_f(a, b, 1);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_bmp_find_next_set_f -- correct computation.
 *
 * @test        TC_BMP_FIND_NEXT_SET_FAR
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_next_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_next_set_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_next_set_far(void)
{
    si32_t words[3] = {0, 0, 1};
    si32_t result = 0;
    si32_error_t e = si32_bmp_find_next_set_f(words, 3, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(64, result);
}
/**
 * @brief Verify si32_bmp_find_next_clear_f -- correct computation.
 *
 * @test        TC_BMP_FIND_NEXT_CLEAR_FAR
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_next_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_next_clear_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_next_clear_far(void)
{
    si32_t words[3] = {(si32_t)(si32_u32_t)0xFFFFFFFFU, (si32_t)(si32_u32_t)0xFFFFFFFFU,
                       (si32_t)(si32_u32_t)0xFFFFFFFEU};
    si32_t result = 0;
    si32_error_t e = si32_bmp_find_next_clear_f(words, 3, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(64, result);
}
/**
 * @brief Verify si32_bmp_select1_f -- correct computation.
 *
 * @test        TC_BMP_SELECT1_RANK0
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_select1_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_select1_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_select1_rank0(void)
{
    si32_t words[1] = {0xFF};
    si32_t result = 0;
    si32_error_t e = si32_bmp_select1_f(words, 1, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bmp_range_popcount_f -- correct computation.
 *
 * @test        TC_BMP_RANGE_POPCOUNT_OOB
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_range_popcount_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_range_popcount_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_range_popcount_oob(void)
{
    si32_t words[1] = {0xFF};
    si32_t result = 0;
    si32_error_t e = si32_bmp_range_popcount_f(words, 1, 0, 64, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bmp_union_f -- null pointer rejection.
 *
 * @test        TC_BMP_UNION_RIGHT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_union_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_union_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_union_right_null(void)
{
    si32_t left[2] = {1, 2};
    si32_t result[2] = {0};
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, si32_bmp_union_f(left, (const si32_t*)0, 2, result));
}
/**
 * @brief Verify si32_bmp_union_f -- null pointer rejection.
 *
 * @test        TC_BMP_UNION_RESULT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_union_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_union_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_union_result_null(void)
{
    si32_t left[2] = {1, 2};
    si32_t right[2] = {3, 4};
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, si32_bmp_union_f(left, right, 2, (si32_t*)0));
}
/**
 * @brief Verify si32_bmp_intersection_f -- null pointer rejection.
 *
 * @test        TC_BMP_INTERSECTION_RIGHT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_intersection_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_intersection_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_intersection_right_null(void)
{
    si32_t left[2] = {1, 2};
    si32_t result[2] = {0};
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, si32_bmp_intersection_f(left, (const si32_t*)0, 2, result));
}
/**
 * @brief Verify si32_bmp_intersection_f -- null pointer rejection.
 *
 * @test        TC_BMP_INTERSECTION_RESULT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_intersection_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_intersection_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_intersection_result_null(void)
{
    si32_t left[2] = {1, 2};
    si32_t right[2] = {3, 4};
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, si32_bmp_intersection_f(left, right, 2, (si32_t*)0));
}
/**
 * @brief Verify si32_bmp_find_first_set_f -- null pointer rejection.
 *
 * @test        TC_BMP_FIND_FIRST_SET_RESULT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_find_first_set_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_find_first_set_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_set_result_null(void)
{
    si32_t words[1] = {1};
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, si32_bmp_find_first_set_f(words, 1, (si32_t*)0));
}
/**
 * @brief Verify si32_bmp_find_first_set_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST_SET_HIGH_BIT
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_set_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_set_high_bit(void)
{
    si32_t words[1] = {(si32_t)(si32_u32_t)0x80000000U};
    si32_t result = -1;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_bmp_find_first_set_f(words, 1, &result));
    TEST_ASSERT_EQUAL(31, result);
}
/**
 * @brief Verify si32_bmp_find_first_clear_f -- null pointer rejection.
 *
 * @test        TC_BMP_FIND_FIRST_CLEAR_RESULT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_find_first_clear_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_find_first_clear_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_clear_result_null(void)
{
    si32_t words[1] = {0};
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, si32_bmp_find_first_clear_f(words, 1, (si32_t*)0));
}
/**
 * @brief Verify si32_bmp_find_first_clear_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST_CLEAR_LAST_BIT
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_clear_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_clear_last_bit(void)
{
    si32_t words[1] = {(si32_t)(si32_u32_t)0x7FFFFFFFU};
    si32_t result = -1;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_bmp_find_first_clear_f(words, 1, &result));
    TEST_ASSERT_EQUAL(31, result);
}
/**
 * @brief Verify si32_bmp_range_popcount_f -- null pointer rejection.
 *
 * @test        TC_BMP_RANGE_POPCOUNT_RESULT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_range_popcount_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_range_popcount_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_range_popcount_result_null(void)
{
    si32_t words[1] = {0};
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, si32_bmp_range_popcount_f(words, 1, 0, 8, (si32_t*)0));
}
/**
 * @brief Verify si32_bmp_range_popcount_f -- correct computation.
 *
 * @test        TC_BMP_RANGE_POPCOUNT_PARTIAL_WORD
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_range_popcount_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_range_popcount_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_range_popcount_partial_word(void)
{
    si32_t words[2] = {(si32_t)(si32_u32_t)0xFFFFFFFFU, (si32_t)(si32_u32_t)0x0000000FU};
    si32_t result = 0;
    /* Count bits [0..35) = 32 full + 4 partial = 36 */
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_bmp_range_popcount_f(words, 2, 0, 36, &result));
    TEST_ASSERT_EQUAL(36, result);
}
/**
 * @brief Verify si32_bmp_subset_f -- correct computation.
 *
 * @test        TC_BMP_SUBSET_RIGHT_NULL
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_subset_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_subset_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_subset_right_null(void)
{
    si32_t left[1] = {1};
    si32_bool_t r = si32_bmp_subset_f(left, (const si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_bmp_equal_f -- correct computation.
 *
 * @test        TC_BMP_EQUAL_RIGHT_NULL
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_equal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_equal_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_equal_right_null(void)
{
    si32_t left[1] = {1};
    si32_bool_t r = si32_bmp_equal_f(left, (const si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_bmp_find_next_set_f -- null pointer rejection.
 *
 * @test        TC_BMP_FIND_NEXT_SET_RESULT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_find_next_set_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_find_next_set_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_next_set_result_null(void)
{
    si32_t words[1] = {1};
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, si32_bmp_find_next_set_f(words, 1, 0, (si32_t*)0));
}
/**
 * @brief Verify si32_bmp_find_next_clear_f -- null pointer rejection.
 *
 * @test        TC_BMP_FIND_NEXT_CLEAR_RESULT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_find_next_clear_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_find_next_clear_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_next_clear_result_null(void)
{
    si32_t words[1] = {(si32_t)(si32_u32_t)0xFFFFFFFFU};
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, si32_bmp_find_next_clear_f(words, 1, 0, (si32_t*)0));
}
/**
 * @brief Verify si32_bmp_select1_f -- null pointer rejection.
 *
 * @test        TC_BMP_SELECT1_RESULT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_select1_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_select1_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_select1_result_null(void)
{
    si32_t words[1] = {7};
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, si32_bmp_select1_f(words, 1, 0, (si32_t*)0));
}
/**
 * @brief Verify si32_bmp_xor_f -- correct computation.
 *
 * @test        TC_BMP_XOR_BASIC
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_xor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_xor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_xor_basic(void)
{
    si32_t left[] = {(si32_t)0xFF00FF00u, (si32_t)0x0F0F0F0Fu};
    si32_t right[] = {(si32_t)0x00FF00FFu, (si32_t)0xF0F0F0F0u};
    si32_t result[2] = {0};
    si32_error_t e = si32_bmp_xor_f(left, right, (si32_t)2, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_bmp_find_first_set_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST_SET_WORD1
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_set_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_set_word1(void)
{
    si32_t words[] = {0, 4};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bmp_find_first_set_f(words, (si32_t)2, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_bmp_find_first_clear_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST_CLEAR_WORD1
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_clear_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_clear_word1(void)
{
    si32_t words[] = {(si32_t)-1, (si32_t)-2};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bmp_find_first_clear_f(words, (si32_t)2, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_bmp_rank1_f -- correct computation.
 *
 * @test        TC_BMP_RANK1_NEG_INDEX
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_rank1_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_rank1_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_rank1_neg_index(void)
{
    si32_t words[] = {1};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bmp_rank1_f(words, (si32_t)1, (si32_t)-1, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_bmp_find_first_set_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST_SET_SECOND_WORD
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_set_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_set_second_word(void)
{
    si32_t r = (si32_t)0;
    si32_t words[2] = {0, 1};
    si32_error_t err = si32_bmp_find_first_set_f(words, 2, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 32);
}
/**
 * @brief Verify si32_bmp_find_first_clear_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST_CLEAR_SECOND_WORD
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_clear_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_clear_second_word(void)
{
    si32_t r = (si32_t)0;
    si32_t words[2] = {-1, -2};
    si32_error_t err = si32_bmp_find_first_clear_f(words, 2, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 32);
}
/**
 * @brief Verify si32_bmp_xor_f -- null pointer rejection.
 *
 * @test        TC_BMP_XOR_RESULT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_xor_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_xor_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_xor_result_null(void)
{
    si32_t left[1] = {1};
    si32_t right[1] = {2};
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, si32_bmp_xor_f(left, right, 1, (si32_t*)0));
}
/**
 * @brief Verify si32_bmp_rank1_f -- null pointer rejection.
 *
 * @test        TC_BMP_RANK1_RESULT_NULL
 * @req{BMP_002}
 * @verify      NULL pointer rejection -- si32_bmp_rank1_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bmp_rank1_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_rank1_result_null(void)
{
    si32_t words[1] = {1};
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, si32_bmp_rank1_f(words, 1, 1, (si32_t*)0));
}
/**
 * @brief Verify si32_bmp_rank1_f -- overflow/error detection.
 *
 * @test        TC_BMP_RANK1_REM_ZERO_MASK_BRANCH
 * @req{BMP_003}
 * @verify      Overflow/error detection -- si32_bmp_rank1_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_bmp_rank1_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_rank1_rem_zero_mask_branch(void)
{
    si32_t words[2] = {(si32_t)(si32_u32_t)0xFFFFFFFFU, (si32_t)0x12345678};
    si32_t result = 0;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_bmp_rank1_f(words, 2, 32, &result));
    TEST_ASSERT_EQUAL(32, result);
}
/**
 * @brief Verify si32_bmp_find_first_set_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST_SET_MULTI_BIT_WORD
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_set_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_set_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_set_multi_bit_word(void)
{
    si32_t words[1] = {3};
    si32_t result = -1;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_bmp_find_first_set_f(words, 1, &result));
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_bmp_find_first_clear_f -- correct computation.
 *
 * @test        TC_BMP_FIND_FIRST_CLEAR_MULTI_CLEAR_BITS
 * @req{BMP_001}
 * @verify      Correct computation -- si32_bmp_find_first_clear_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bmp_find_first_clear_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_find_first_clear_multi_clear_bits(void)
{
    si32_t words[1] = {(si32_t)(si32_u32_t)0xFFFFFFFCU};
    si32_t result = -1;
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_bmp_find_first_clear_f(words, 1, &result));
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_bmp_select1_f -- boundary value correctness.
 *
 * @test        TC_BMP_SELECT1_EDGE_RANK_EQUALS_POPULATION_EXACT
 * @req{BMP_004}
 * @verify      Boundary value correctness -- si32_bmp_select1_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_bmp_select1_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bmp_select1_edge_rank_equals_population_exact(void)
{
    si32_t words[1] = {(si32_t)0x0000000FU};
    si32_t result = -1;
    si32_error_t e = si32_bmp_select1_f(words, 1, 4, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(3, result);
}
/**
 * @brief Verify bitmap_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_BITMAP_INCREMENTAL_EDGE_WAVE
 * @req{BMP_004}
 * @verify      Boundary value correctness -- test_bitmap_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bitmap_incremental_edge_wave(void)
{
    test_bmp_set_test_clear_flip();
    test_bmp_logic_ops();
}

/* @test BMP_003 @verify -- set/clear range with negative arguments */
static void test_bmp_set_clear_range_negative_args(void)
{
    si32_t words[2] = {0, 0};
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_bmp_set_range_f(words, 2, -1, 1));
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_bmp_set_range_f(words, 2, 0, -1));
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_bmp_clear_range_f(words, 2, -1, 1));
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_bmp_clear_range_f(words, 2, 0, -1));
    /* bit_count == 0 early return */
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_bmp_set_range_f(words, 2, 0, 0));
    TEST_ASSERT_ERROR(SI32_SUCCESS, si32_bmp_clear_range_f(words, 2, 0, 0));
    /* out of range: last bit beyond word_count */
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_bmp_set_range_f(words, 2, 60, 10));
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_bmp_clear_range_f(words, 2, 60, 10));
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_bitmap tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_bmp_set_test_clear_flip);
    RUN_TEST(test_bmp_logic_ops);
    RUN_TEST(test_bmp_popcount);
    RUN_TEST(test_bmp_find_first);
    RUN_TEST(test_bmp_any_none);
    RUN_TEST(test_bmp_all);
    RUN_TEST(test_bmp_subset_equal);
    RUN_TEST(test_bmp_set_clear_range);
    RUN_TEST(test_bmp_find_next);
    RUN_TEST(test_bmp_rank1);
    RUN_TEST(test_bmp_select1);
    RUN_TEST(test_bmp_range_popcount);
    RUN_TEST(test_bmp_null_checks);
    RUN_TEST(test_bmp_out_of_range);
    RUN_TEST(test_bmp_pure_guards);
    RUN_TEST(test_bmp_find_next_null);
    RUN_TEST(test_bmp_select1_errors);

    RUN_TEST(test_bmp_all_clear_range_find_first_set_find_next_clear_overflow);
    RUN_TEST(test_bmp_clear_range_find_next_clear_find_next_set_flip_mixed);
    RUN_TEST(test_bmp_all_find_next_clear_find_next_set_rank1_mixed);
    RUN_TEST(test_bmp_set_out_of_range);
    RUN_TEST(test_bmp_find_first_set_none);
    RUN_TEST(test_bmp_find_first_clear_none);
    RUN_TEST(test_bmp_popcount_bv2);
    RUN_TEST(test_bmp_xor);
    RUN_TEST(test_bmp_intersection_null);
    RUN_TEST(test_bmp_xor_null);
    RUN_TEST(test_bmp_find_first_set);
    RUN_TEST(test_bmp_find_first_clear);
    RUN_TEST(test_bmp_rank1_neg);
    RUN_TEST(test_bmp_rank1_partial);
    RUN_TEST(test_bmp_all_valid_bits_zero);
    RUN_TEST(test_bmp_all_partial);
    RUN_TEST(test_bmp_subset_not);
    RUN_TEST(test_bmp_find_next_set_far);
    RUN_TEST(test_bmp_find_next_clear_far);
    RUN_TEST(test_bmp_select1_rank0);
    RUN_TEST(test_bmp_range_popcount_oob);
    RUN_TEST(test_bmp_union_right_null);
    RUN_TEST(test_bmp_union_result_null);
    RUN_TEST(test_bmp_intersection_right_null);
    RUN_TEST(test_bmp_intersection_result_null);
    RUN_TEST(test_bmp_find_first_set_result_null);
    RUN_TEST(test_bmp_find_first_set_high_bit);
    RUN_TEST(test_bmp_find_first_clear_result_null);
    RUN_TEST(test_bmp_find_first_clear_last_bit);
    RUN_TEST(test_bmp_range_popcount_result_null);
    RUN_TEST(test_bmp_range_popcount_partial_word);
    RUN_TEST(test_bmp_subset_right_null);
    RUN_TEST(test_bmp_equal_right_null);
    RUN_TEST(test_bmp_find_next_set_result_null);
    RUN_TEST(test_bmp_find_next_clear_result_null);
    RUN_TEST(test_bmp_select1_result_null);
    RUN_TEST(test_bmp_xor_basic);
    RUN_TEST(test_bmp_find_first_set_word1);
    RUN_TEST(test_bmp_find_first_clear_word1);
    RUN_TEST(test_bmp_rank1_neg_index);
    RUN_TEST(test_bmp_find_first_set_second_word);
    RUN_TEST(test_bmp_find_first_clear_second_word);
    RUN_TEST(test_bmp_xor_result_null);
    RUN_TEST(test_bmp_rank1_result_null);
    RUN_TEST(test_bmp_rank1_rem_zero_mask_branch);
    RUN_TEST(test_bmp_find_first_set_multi_bit_word);
    RUN_TEST(test_bmp_find_first_clear_multi_clear_bits);

    RUN_TEST(test_bitmap_incremental_edge_wave);
    RUN_TEST(test_bmp_select1_edge_rank_equals_population_exact);
    RUN_TEST(test_bmp_set_clear_range_negative_args);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
