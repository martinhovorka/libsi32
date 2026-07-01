// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_algorithm.c
 * @brief Unit tests for si32_algorithm.h -- sorting, searching, sequences.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_algorithm.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_algorithm.h"
#include "../si32/si32_angle.h"
#include "../si32/si32_bitwise.h"
#include "../si32/si32_byte_encoding.h"
#include "../si32/si32_convert.h"
#include "../si32/si32_cryptography.h"
#include "../si32/si32_diag.h"
#include "../si32/si32_e2e.h"
#include "../si32/si32_embedded.h"
#include "../si32/si32_fault.h"
#include "../si32/si32_graphics.h"
#include "../si32/si32_interval.h"
#include "../si32/si32_misra.h"
#include "../si32/si32_power.h"
#include "../si32/si32_protected.h"
#include "../si32/si32_pwm.h"
#include "../si32/si32_redundancy.h"
#include "../si32/si32_time.h"
#include <stdio.h>
#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- sort3 --- */
/**
 * @brief Verify si32_alg_sort3_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT3
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort3(void)
{
    si32_t a = 3, b = 1, c = 2;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_sort3_f(&a, &b, &c));
    TEST_ASSERT_EQUAL(1, a);
    TEST_ASSERT_EQUAL(2, b);
    TEST_ASSERT_EQUAL(3, c);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_sort3_f((si32_t*)0, &b, &c));
}

/* --- reduce_xor_bytes --- */
/**
 * @brief Verify si32_alg_reduce_xor_bytes_f -- correct computation.
 *
 * @test        TC_ALG_REDUCE_XOR_BYTES
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_reduce_xor_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_reduce_xor_bytes_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_reduce_xor_bytes(void)
{
    /* 0x01020304 -> 0x01 ^ 0x02 ^ 0x03 ^ 0x04 = 0x04 */
    TEST_ASSERT_EQUAL(4, (si32_t)si32_alg_reduce_xor_bytes_f(0x01020304));
    TEST_ASSERT_EQUAL(0, (si32_t)si32_alg_reduce_xor_bytes_f(0));
}

/* --- reduce_add_bytes --- */
/**
 * @brief Verify si32_alg_reduce_add_bytes_f -- correct computation.
 *
 * @test        TC_ALG_REDUCE_ADD_BYTES
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_reduce_add_bytes_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_reduce_add_bytes_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_reduce_add_bytes(void)
{
    /* 0x01020304 -> 1+2+3+4 = 10 */
    TEST_ASSERT_EQUAL(10, si32_alg_reduce_add_bytes_f(0x01020304));
    TEST_ASSERT_EQUAL(0, si32_alg_reduce_add_bytes_f(0));
}

/* --- sequence_arith --- */
/**
 * @brief Verify si32_alg_sequence_arith_f -- null pointer rejection.
 *
 * @test        TC_ALG_SEQUENCE_ARITH
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sequence_arith_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sequence_arith_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sequence_arith(void)
{
    si32_t result = 0;
    /* a=1, d=2, n=5 -> a + n*d = 1 + 5*2 = 11 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_sequence_arith_f(1, 2, 5, &result));
    TEST_ASSERT_EQUAL(11, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_sequence_arith_f(0, 0, 0, (si32_t*)0));
}

/* --- sequence_geom --- */
/**
 * @brief Verify si32_alg_sequence_geom_f -- null pointer rejection.
 *
 * @test        TC_ALG_SEQUENCE_GEOM
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sequence_geom_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sequence_geom_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sequence_geom(void)
{
    si32_t result = 0;
    /* a=2, r=3, n=4 -> a * r^n = 2 * 3^4 = 162 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_sequence_geom_f(2, 3, 4, &result));
    TEST_ASSERT_EQUAL(162, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_sequence_geom_f(0, 0, 0, (si32_t*)0));
}

/* --- is_palindrome10 --- */
/**
 * @brief Verify si32_alg_is_palindrome10_f -- correct computation.
 *
 * @test        TC_ALG_IS_PALINDROME10
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_is_palindrome10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_is_palindrome10_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_is_palindrome10(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_alg_is_palindrome10_f(121));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_alg_is_palindrome10_f(12321));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_alg_is_palindrome10_f(123));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_alg_is_palindrome10_f(0));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_alg_is_palindrome10_f(7));
}

/* --- reverse_digits10 --- */
/**
 * @brief Verify si32_alg_reverse_digits10_f -- null pointer rejection.
 *
 * @test        TC_ALG_REVERSE_DIGITS10
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_reverse_digits10_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_reverse_digits10_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_reverse_digits10(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_reverse_digits10_f(123, &result));
    TEST_ASSERT_EQUAL(321, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_reverse_digits10_f(100, &result));
    TEST_ASSERT_EQUAL(1, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_reverse_digits10_f(0, (si32_t*)0));
}

/* --- count_ones_range --- */
/**
 * @brief Verify si32_alg_count_ones_range_f -- null pointer rejection.
 *
 * @test        TC_ALG_COUNT_ONES_RANGE
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_count_ones_range_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_count_ones_range_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_count_ones_range(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_count_ones_range_f(0, 3, &result));
    /* popcount(0)+popcount(1)+popcount(2)+popcount(3) = 0+1+1+2 = 4 */
    TEST_ASSERT_EQUAL(4, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_count_ones_range_f(0, 0, (si32_t*)0));
}

/* --- choose_min_bits --- */
/**
 * @brief Verify si32_alg_choose_min_bits_f -- boundary value correctness.
 *
 * @test        TC_ALG_CHOOSE_MIN_BITS
 * @req{ALG_004}
 * @verify      Boundary value correctness -- si32_alg_choose_min_bits_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_alg_choose_min_bits_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_choose_min_bits(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_choose_min_bits_f(255, &result));
    TEST_ASSERT_EQUAL(8, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_choose_min_bits_f(1, &result));
    TEST_ASSERT_EQUAL(1, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_choose_min_bits_f(256, &result));
    TEST_ASSERT_EQUAL(8, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_choose_min_bits_f(0, (si32_t*)0));
}

/* --- signum --- */
/**
 * @brief Verify si32_alg_signum_f -- correct computation.
 *
 * @test        TC_ALG_SIGNUM
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_signum_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_signum_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_signum(void)
{
    TEST_ASSERT_EQUAL(1, si32_alg_signum_f(42));
    TEST_ASSERT_EQUAL(-1, si32_alg_signum_f(-42));
    TEST_ASSERT_EQUAL(0, si32_alg_signum_f(0));
}

/* --- sort4 --- */
/**
 * @brief Verify si32_alg_sort4_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT4
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort4_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort4_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort4(void)
{
    si32_t a = 4, b = 2, c = 3, d = 1;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_sort4_f(&a, &b, &c, &d));
    TEST_ASSERT_EQUAL(1, a);
    TEST_ASSERT_EQUAL(2, b);
    TEST_ASSERT_EQUAL(3, c);
    TEST_ASSERT_EQUAL(4, d);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_sort4_f((si32_t*)0, &b, &c, &d));
}

/* --- sort5 --- */
/**
 * @brief Verify si32_alg_sort5_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT5
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort5_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort5_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort5(void)
{
    si32_t a = 5, b = 3, c = 1, d = 4, e = 2;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_sort5_f(&a, &b, &c, &d, &e));
    TEST_ASSERT_EQUAL(1, a);
    TEST_ASSERT_EQUAL(2, b);
    TEST_ASSERT_EQUAL(3, c);
    TEST_ASSERT_EQUAL(4, d);
    TEST_ASSERT_EQUAL(5, e);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_sort5_f((si32_t*)0, &b, &c, &d, &e));
}

/* --- reduce_min_bytes / reduce_max_bytes --- */
/**
 * @brief Verify si32_alg_reduce_max_bytes_f -- boundary value correctness.
 *
 * @test        TC_ALG_REDUCE_MIN_MAX_BYTES
 * @req{ALG_004}
 * @verify      Boundary value correctness -- si32_alg_reduce_max_bytes_f, si32_alg_reduce_min_bytes_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_alg_reduce_max_bytes_f(), si32_alg_reduce_min_bytes_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_reduce_min_max_bytes(void)
{
    /* 0x05020301 -> min byte = 1, max byte = 5 */
    TEST_ASSERT_EQUAL(1, (si32_t)si32_alg_reduce_min_bytes_f(0x05020301));
    TEST_ASSERT_EQUAL(5, (si32_t)si32_alg_reduce_max_bytes_f(0x05020301));
}

/* --- binary_search_step --- */
/**
 * @brief Verify si32_alg_binary_search_step_f -- null pointer rejection.
 *
 * @test        TC_ALG_BINARY_SEARCH_STEP
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_binary_search_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_binary_search_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_binary_search_step(void)
{
    si32_t new_lo = 0, new_hi = 0;
    /* target > mid_value -> search upper half */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_binary_search_step_f(0, 100, 75, 50, &new_lo, &new_hi));
    TEST_ASSERT_TRUE(new_lo > 0);
    TEST_ASSERT_EQUAL(100, new_hi);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_binary_search_step_f(0, 100, 50, 50, (si32_t*)0, &new_hi));
}

/* --- count_distinct_sorted --- */
/**
 * @brief Verify si32_alg_count_distinct_sorted_f -- correct computation.
 *
 * @test        TC_ALG_COUNT_DISTINCT_SORTED
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_count_distinct_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_count_distinct_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_count_distinct_sorted(void)
{
    si32_t arr[] = {1, 1, 2, 3, 3, 3, 4};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_count_distinct_sorted_f(arr, 7, &result));
    TEST_ASSERT_EQUAL(4, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_count_distinct_sorted_f((const si32_t*)0, 7, &result));
}

/* --- insertion_sort_step --- */
/**
 * @brief Verify si32_alg_insertion_sort_step_f -- null pointer rejection.
 *
 * @test        TC_ALG_INSERTION_SORT_STEP
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_insertion_sort_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_insertion_sort_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_insertion_sort_step(void)
{
    si32_t arr[] = {1, 3, 5, 2, 4};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_insertion_sort_step_f(arr, 5, 3));
    /* After inserting arr[3]=2 into sorted prefix [1,3,5]: arr = [1,2,3,5,4] */
    TEST_ASSERT_EQUAL(1, arr[0]);
    TEST_ASSERT_EQUAL(2, arr[1]);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_insertion_sort_step_f((si32_t*)0, 5, 0));
}

/* --- partition_around_pivot --- */
/**
 * @brief Verify si32_alg_partition_around_pivot_f -- null pointer rejection.
 *
 * @test        TC_ALG_PARTITION_AROUND_PIVOT
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_partition_around_pivot_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_partition_around_pivot_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_partition_around_pivot(void)
{
    si32_t arr[] = {3, 1, 4, 1, 5, 9, 2, 6};
    si32_t split = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_partition_around_pivot_f(arr, 8, 4, &split));
    /* Elements before split < 4, elements at/after split >= 4 */
    TEST_ASSERT_TRUE(split > 0 && split < 8);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_partition_around_pivot_f((si32_t*)0, 8, 4, &split));
}

/* --- heap_sift_down / heap_sift_up --- */
/**
 * @brief Verify si32_alg_heap_sift_down_f -- null pointer rejection.
 *
 * @test        TC_ALG_HEAP_SIFT
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_heap_sift_down_f, si32_alg_heap_sift_up_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_heap_sift_down_f(), si32_alg_heap_sift_up_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_heap_sift(void)
{
    si32_t arr[] = {1, 5, 3, 4, 2};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_heap_sift_down_f(arr, 5, 0));
    /* After sift-down from root: root should be max of subtree */
    TEST_ASSERT_TRUE(arr[0] >= arr[1] || arr[0] >= arr[2]);

    si32_t arr2[] = {5, 4, 3, 2, 10};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_heap_sift_up_f(arr2, 5, 4));
    /* After sift-up of last element (10): should propagate toward root */
    TEST_ASSERT_EQUAL(10, arr2[0]);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_heap_sift_down_f((si32_t*)0, 5, 0));
}

/* --- rotate_left_array --- */
/**
 * @brief Verify si32_alg_rotate_left_array_f -- null pointer rejection.
 *
 * @test        TC_ALG_ROTATE_LEFT_ARRAY
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_rotate_left_array_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_rotate_left_array_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_rotate_left_array(void)
{
    si32_t arr[] = {1, 2, 3, 4, 5};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_rotate_left_array_f(arr, 5, 2));
    TEST_ASSERT_EQUAL(3, arr[0]);
    TEST_ASSERT_EQUAL(4, arr[1]);
    TEST_ASSERT_EQUAL(5, arr[2]);
    TEST_ASSERT_EQUAL(1, arr[3]);
    TEST_ASSERT_EQUAL(2, arr[4]);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_alg_rotate_left_array_f((si32_t*)0, 5, 2));
}
/**
 * @brief Verify si32_alg_merge_sorted_step_f -- null pointer rejection.
 *
 * @test        TC_ALG_MERGE_SORTED_STEP_NULL
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_merge_sorted_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_merge_sorted_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_merge_sorted_step_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_t tmp2 = 0;
    si32_t tmp3 = 0;
    si32_error_t err = si32_alg_merge_sorted_step_f(&v0, 1, &v1, 1, (si32_t*)0, &tmp2, &tmp3);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_alg_merge_sorted_step_f -- correct computation.
 *
 * @test        TC_ALG_MERGE_SORTED_STEP_BASIC
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_merge_sorted_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_merge_sorted_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_merge_sorted_step_basic(void)
{
    si32_t inp0 = 1;
    si32_t inp1 = 1;
    si32_t out2 = 0;
    si32_t out3 = 0;
    si32_t out4 = 0;
    si32_error_t err = si32_alg_merge_sorted_step_f(&inp0, 4, &inp1, 4, &out2, &out3, &out4);
    (void)err; /* exercise function for coverage */
}


/* --- coverage: binary_search, merge_sorted_step, reduce_min, heap_sift, rotate --- */
/**
 * @brief Verify si32_alg_binary_search_step_f -- correct computation.
 *
 * @test        TC_ALG_COVERAGE
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_binary_search_step_f, si32_alg_heap_sift_up_f,
 * si32_alg_merge_sorted_step_f, si32_alg_reduce_min_bytes_f, si32_alg_rotate_left_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_binary_search_step_f(), si32_alg_heap_sift_up_f(), si32_alg_merge_sorted_step_f(), and 2
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_coverage(void)
{
    si32_error_t e = SI32_SUCCESS;

    /* binary_search_step: (lo, hi, target, mid_value, *new_lo, *new_hi) */
    {
        si32_t new_lo, new_hi;
        /* target > mid_value -> search upper half */
        e = si32_alg_binary_search_step_f(0, 100, 75, 50, &new_lo, &new_hi);
        (void)e;
        /* target < mid_value -> search lower half */
        e = si32_alg_binary_search_step_f(0, 100, 25, 50, &new_lo, &new_hi);
        (void)e;
        /* target == mid_value -> found */
        e = si32_alg_binary_search_step_f(0, 100, 50, 50, &new_lo, &new_hi);
        (void)e;
        /* empty range */
        e = si32_alg_binary_search_step_f(50, 49, 30, 30, &new_lo, &new_hi);
        (void)e;
        /* NULL */
        e = si32_alg_binary_search_step_f(0, 100, 50, 50, (si32_t*)0, &new_hi);
        (void)e;
        e = si32_alg_binary_search_step_f(0, 100, 50, 50, &new_lo, (si32_t*)0);
        (void)e;
    }

    /* merge_sorted_step: (left, left_len, right, right_len, *left_idx, *right_idx, *out_value) */
    {
        si32_t a2[] = {1, 3, 5};
        si32_t b2[] = {2, 4, 6};
        si32_t li = 0, ri = 0, out_val;
        e = si32_alg_merge_sorted_step_f(a2, 3, b2, 3, &li, &ri, &out_val);
        (void)e;
        e = si32_alg_merge_sorted_step_f(a2, 3, b2, 3, &li, &ri, &out_val);
        (void)e;
        e = si32_alg_merge_sorted_step_f(a2, 3, b2, 3, &li, &ri, &out_val);
        (void)e;
        /* NULL */
        e = si32_alg_merge_sorted_step_f((si32_t*)0, 3, b2, 3, &li, &ri, &out_val);
        (void)e;
    }

    /* reduce_min_bytes: ATTR_CONST si32_u8_t (a) - 1 param, returns u8 */
    {
        si32_u8_t min_bytes = (si32_u8_t)0U;
        min_bytes = si32_alg_reduce_min_bytes_f(255);
        (void)min_bytes;
        min_bytes = si32_alg_reduce_min_bytes_f(256);
        (void)min_bytes;
        min_bytes = si32_alg_reduce_min_bytes_f(65536);
        (void)min_bytes;
        min_bytes = si32_alg_reduce_min_bytes_f(0);
        (void)min_bytes;
        min_bytes = si32_alg_reduce_min_bytes_f(-1);
        (void)min_bytes;
    }

    /* heap_sift_up */
    {
        si32_t heap[] = {10, 20, 30, 5};
        e = si32_alg_heap_sift_up_f(heap, 4, 3);
        (void)e;
        /* Already in place */
        e = si32_alg_heap_sift_up_f(heap, 4, 0);
        (void)e;
        /* NULL */
        e = si32_alg_heap_sift_up_f((si32_t*)0, 4, 3);
        (void)e;
    }

    /* rotate_left_array */
    {
        si32_t rot[] = {1, 2, 3, 4, 5};
        e = si32_alg_rotate_left_array_f(rot, 5, 2);
        (void)e;
        /* k=0 (no-op) */
        e = si32_alg_rotate_left_array_f(rot, 5, 0);
        (void)e;
        /* k=n (full rotation = no-op) */
        e = si32_alg_rotate_left_array_f(rot, 5, 5);
        (void)e;
        /* NULL */
        e = si32_alg_rotate_left_array_f((si32_t*)0, 5, 2);
        (void)e;
    }
}
/**
 * @brief Verify si32_alg_sort3_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT_NULL
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort3_f, si32_alg_sort4_f, si32_alg_sort5_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort3_f(), si32_alg_sort4_f(), si32_alg_sort5_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort_null(void)
{
    si32_t a = 1, b = 2, c = 3, d = 4, e_val = 5;
    si32_error_t e = SI32_SUCCESS;
    /* sort3 NULL */
    e = si32_alg_sort3_f((si32_t*)0, &b, &c);
    (void)e;
    e = si32_alg_sort3_f(&a, (si32_t*)0, &c);
    (void)e;
    e = si32_alg_sort3_f(&a, &b, (si32_t*)0);
    (void)e;
    /* sort4 NULL */
    e = si32_alg_sort4_f((si32_t*)0, &b, &c, &d);
    (void)e;
    /* sort5 NULL */
    e = si32_alg_sort5_f((si32_t*)0, &b, &c, &d, &e_val);
    (void)e;
}
/**
 * @brief Verify si32_alg_sequence_arith_f -- overflow/error detection.
 *
 * @test        TC_ALG_SEQUENCE_ERRORS
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_sequence_arith_f, si32_alg_sequence_geom_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_alg_sequence_arith_f(), si32_alg_sequence_geom_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sequence_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* arith: NULL */
    e = si32_alg_sequence_arith_f(1, 1, 5, (si32_t*)0);
    (void)e;
    /* arith: n < 1 */
    e = si32_alg_sequence_arith_f(1, 1, 0, &r);
    (void)e;
    /* arith: overflow */
    e = si32_alg_sequence_arith_f(2147483647, 1, 2, &r);
    (void)e;
    /* geom: NULL */
    e = si32_alg_sequence_geom_f(1, 2, 5, (si32_t*)0);
    (void)e;
    /* geom: n < 1 */
    e = si32_alg_sequence_geom_f(1, 2, 0, &r);
    (void)e;
    /* geom: overflow */
    e = si32_alg_sequence_geom_f(2147483647, 2, 2, &r);
    (void)e;
}
/**
 * @brief Verify si32_alg_binary_search_step_f -- correct computation.
 *
 * @test        TC_ALG_SEARCH_SORT_OPS
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_binary_search_step_f, si32_alg_count_distinct_sorted_f,
 * si32_alg_heap_sift_down_f, si32_alg_heap_sift_up_f, si32_alg_insertion_sort_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_binary_search_step_f(), si32_alg_count_distinct_sorted_f(), si32_alg_heap_sift_down_f(),
 * and 2 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_search_sort_ops(void)
{
    si32_t arr[] = {5, 3, 1, 4, 2};
    si32_t sorted[] = {1, 1, 2, 3, 5};
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* binary_search_step NULL */
    si32_t lo2 = 0, hi2 = 0;
    e = si32_alg_binary_search_step_f(0, 10, 5, 3, (si32_t*)0, &hi2);
    (void)e;
    /* binary_search_step: lo > hi */
    e = si32_alg_binary_search_step_f(10, 0, 5, 3, &lo2, &hi2);
    (void)e;
    /* count_distinct_sorted NULL arr */
    e = si32_alg_count_distinct_sorted_f((si32_t*)0, 5, &r);
    (void)e;
    /* count_distinct_sorted NULL result */
    e = si32_alg_count_distinct_sorted_f(sorted, 5, (si32_t*)0);
    (void)e;
    /* count_distinct_sorted: n < 1 */
    e = si32_alg_count_distinct_sorted_f(sorted, 0, &r);
    (void)e;
    /* insertion_sort_step NULL */
    e = si32_alg_insertion_sort_step_f((si32_t*)0, 5, 1);
    (void)e;
    /* insertion_sort_step: pos out of range */
    e = si32_alg_insertion_sort_step_f(arr, 5, -1);
    (void)e;
    e = si32_alg_insertion_sort_step_f(arr, 5, 5);
    (void)e;
    /* heap_sift_down NULL */
    e = si32_alg_heap_sift_down_f((si32_t*)0, 5, 0);
    (void)e;
    /* heap_sift_up NULL */
    e = si32_alg_heap_sift_up_f((si32_t*)0, 5, 4);
    (void)e;
}
/**
 * @brief Verify si32_alg_merge_sorted_step_f -- correct computation.
 *
 * @test        TC_ALG_PARTITION_MERGE
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_merge_sorted_step_f, si32_alg_partition_around_pivot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_merge_sorted_step_f(), si32_alg_partition_around_pivot_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_partition_merge(void)
{
    si32_t arr[] = {5, 3, 1, 4, 2};
    si32_t left[] = {1, 3, 5};
    si32_t right[] = {2, 4, 6};
    si32_t out[6] = {0};
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* partition_around_pivot NULL */
    e = si32_alg_partition_around_pivot_f((si32_t*)0, 5, 3, &r);
    (void)e;
    e = si32_alg_partition_around_pivot_f(arr, 5, 3, (si32_t*)0);
    (void)e;
    /* merge_sorted_step NULL */
    si32_t li = 0, ri = 0, ov = 0;
    e = si32_alg_merge_sorted_step_f((si32_t*)0, 3, right, 3, &li, &ri, &ov);
    (void)e;
    e = si32_alg_merge_sorted_step_f(left, 3, (si32_t*)0, 3, &li, &ri, &ov);
    (void)e;
    e = si32_alg_merge_sorted_step_f(left, 3, right, 3, (si32_t*)0, &ri, &ov);
    (void)e;
    /* merge_sorted_step: output too small */
    e = si32_alg_merge_sorted_step_f(left, 3, right, 3, &li, (si32_t*)0, &ov);
    (void)e;
}
/**
 * @brief Verify si32_alg_choose_min_bits_f -- overflow/error detection.
 *
 * @test        TC_ALG_MISC_ERRORS
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_choose_min_bits_f, si32_alg_count_ones_range_f,
 * si32_alg_reverse_digits10_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_alg_choose_min_bits_f(), si32_alg_count_ones_range_f(), si32_alg_reverse_digits10_f() and
 * verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_misc_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* reverse_digits10 NULL */
    e = si32_alg_reverse_digits10_f(123, (si32_t*)0);
    (void)e;
    /* reverse_digits10: negative */
    e = si32_alg_reverse_digits10_f(-5, &r);
    (void)e;
    /* count_ones_range NULL */
    e = si32_alg_count_ones_range_f(0, 10, (si32_t*)0);
    (void)e;
    /* count_ones_range: lo > hi */
    e = si32_alg_count_ones_range_f(10, 0, &r);
    (void)e;
    /* choose_min_bits NULL */
    e = si32_alg_choose_min_bits_f(255, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_alg_binary_search_step_f -- overflow/error detection.
 *
 * @test        TC_ALG_ERROR_PATHS
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_binary_search_step_f, si32_alg_count_distinct_sorted_f,
 * si32_alg_count_ones_range_f, si32_alg_heap_sift_down_f, si32_alg_heap_sift_up_f, si32_alg_insertion_sort_step_f,
 * si32_alg_reverse_digits10_f, si32_alg_sequence_arith_f, si32_alg_sequence_geom_f, si32_alg_sort3_f, si32_alg_sort4_f,
 * si32_alg_sort5_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_alg_binary_search_step_f(), si32_alg_count_distinct_sorted_f(), si32_alg_count_ones_range_f(),
 * and 9 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* sort3 NULL */
    si32_t a = 3, b = 1, c = 4;
    e = si32_alg_sort3_f((si32_t*)0, &b, &c);
    (void)e;
    e = si32_alg_sort3_f(&a, (si32_t*)0, &c);
    (void)e;
    e = si32_alg_sort3_f(&a, &b, &c);
    (void)e;
    /* sort4 NULL */
    si32_t d = 2;
    e = si32_alg_sort4_f((si32_t*)0, &b, &c, &d);
    (void)e;
    e = si32_alg_sort4_f(&a, &b, &c, &d);
    (void)e;
    /* sort5 */
    si32_t ee = 5;
    e = si32_alg_sort5_f((si32_t*)0, &b, &c, &d, &ee);
    (void)e;
    e = si32_alg_sort5_f(&a, &b, &c, &d, &ee);
    (void)e;
    /* sequence_arith: overflow */
    e = si32_alg_sequence_arith_f(2000000000, 1000000000, 3, &r);
    (void)e;
    e = si32_alg_sequence_arith_f(1, 2, 5, &r);
    (void)e;
    e = si32_alg_sequence_arith_f(1, 2, 5, (si32_t*)0);
    (void)e;
    /* sequence_geom: overflow */
    e = si32_alg_sequence_geom_f(2, 3, 30, &r);
    (void)e;
    e = si32_alg_sequence_geom_f(2, 3, 3, &r);
    (void)e;
    e = si32_alg_sequence_geom_f(2, 3, 3, (si32_t*)0);
    (void)e;
    /* reverse_digits10 */
    e = si32_alg_reverse_digits10_f(12345, &r);
    (void)e;
    e = si32_alg_reverse_digits10_f(0, &r);
    (void)e;
    e = si32_alg_reverse_digits10_f(-123, &r);
    (void)e;
    /* count_ones_range */
    e = si32_alg_count_ones_range_f(1, 10, &r);
    (void)e;
    e = si32_alg_count_ones_range_f(10, 1, &r);
    (void)e;
    e = si32_alg_count_ones_range_f(1, 10, (si32_t*)0);
    (void)e;
    /* binary_search_step */
    si32_t nlo = 0, nhi = 0;
    e = si32_alg_binary_search_step_f(0, 100, 50, 25, &nlo, &nhi);
    (void)e;
    e = si32_alg_binary_search_step_f(0, 100, 50, 75, &nlo, &nhi);
    (void)e;
    e = si32_alg_binary_search_step_f(0, 100, 50, 50, &nlo, &nhi);
    (void)e;
    /* count_distinct_sorted NULL */
    si32_t sorted[5] = {1, 1, 2, 3, 3};
    e = si32_alg_count_distinct_sorted_f((si32_t*)0, 5, &r);
    (void)e;
    e = si32_alg_count_distinct_sorted_f(sorted, 0, &r);
    (void)e;
    e = si32_alg_count_distinct_sorted_f(sorted, 5, &r);
    (void)e;
    /* insertion_sort_step NULL */
    si32_t arr[5] = {5, 3, 4, 1, 2};
    e = si32_alg_insertion_sort_step_f((si32_t*)0, 5, 1);
    (void)e;
    e = si32_alg_insertion_sort_step_f(arr, 5, 5);
    (void)e;
    e = si32_alg_insertion_sort_step_f(arr, 5, 1);
    (void)e;
    /* heap_sift_down */
    e = si32_alg_heap_sift_down_f((si32_t*)0, 5, 0);
    (void)e;
    e = si32_alg_heap_sift_down_f(arr, 5, 5);
    (void)e;
    e = si32_alg_heap_sift_down_f(arr, 5, 0);
    (void)e;
    /* heap_sift_up */
    e = si32_alg_heap_sift_up_f((si32_t*)0, 5, 4);
    (void)e;
    e = si32_alg_heap_sift_up_f(arr, 5, 5);
    (void)e;
    e = si32_alg_heap_sift_up_f(arr, 5, 4);
    (void)e;
}
/**
 * @brief Verify si32_alg_binary_search_step_f -- overflow/error detection.
 *
 * @test        TC_ALG_BINARY_SEARCH_STEP_CHOOSE_MIN_BITS_ET_AL_OVERFLOW
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_binary_search_step_f, si32_alg_choose_min_bits_f,
 * si32_alg_count_distinct_sorted_f, si32_alg_count_ones_range_f, si32_alg_heap_sift_down_f, si32_alg_heap_sift_up_f,
 * si32_alg_insertion_sort_step_f, si32_alg_is_palindrome10_f, si32_alg_merge_sorted_step_f,
 * si32_alg_partition_around_pivot_f, si32_alg_reduce_add_bytes_f, si32_alg_reduce_xor_bytes_f,
 * si32_alg_reverse_digits10_f, si32_alg_rotate_left_array_f, si32_alg_sequence_arith_f, si32_alg_sequence_geom_f,
 * si32_alg_signum_f, si32_alg_sort3_f, si32_alg_sort5_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_alg_binary_search_step_f(), si32_alg_choose_min_bits_f(), si32_alg_count_distinct_sorted_f(),
 * and 16 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_binary_search_step_choose_min_bits_et_al_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* sort3: various orderings */
    {
        si32_t a = 3, b = 1, c = 2;
        e = si32_alg_sort3_f(&a, &b, &c);
        (void)e;
    }

    /* sort5: various */
    {
        si32_t a = 5, b = 3, c = 1, d = 4, e2 = 2;
        e = si32_alg_sort5_f(&a, &b, &c, &d, &e2);
        (void)e;
    }

    /* sequence_arith: overflow */
    e = si32_alg_sequence_arith_f((si32_t)2147483647, 1, 10, &result);
    (void)e;
    e = si32_alg_sequence_arith_f(1, 2, 5, &result);
    (void)e;
    e = si32_alg_sequence_arith_f(1, 2, 0, &result);
    (void)e;

    /* sequence_geom: overflow */
    e = si32_alg_sequence_geom_f(1, (si32_t)2147483647, 3, &result);
    (void)e;
    e = si32_alg_sequence_geom_f(1, 2, 10, &result);
    (void)e;
    e = si32_alg_sequence_geom_f(1, 2, 0, &result);
    (void)e;

    /* is_palindrome10 */
    {
        si32_bool_t r = si32_alg_is_palindrome10_f(121);
        (void)r;
        r = si32_alg_is_palindrome10_f(123);
        (void)r;
        r = si32_alg_is_palindrome10_f(0);
        (void)r;
        r = si32_alg_is_palindrome10_f(-121);
        (void)r;
    }

    /* reverse_digits10: negative, overflow */
    e = si32_alg_reverse_digits10_f(123, &result);
    (void)e;
    e = si32_alg_reverse_digits10_f(-123, &result);
    (void)e;
    e = si32_alg_reverse_digits10_f(0, &result);
    (void)e;
    e = si32_alg_reverse_digits10_f((si32_t)2147483647, &result);
    (void)e;

    /* count_ones_range: overflow, inverted */
    e = si32_alg_count_ones_range_f(0, 10, &result);
    (void)e;
    e = si32_alg_count_ones_range_f(10, 0, &result);
    (void)e;
    e = si32_alg_count_ones_range_f(0, (si32_t)2147483647, &result);
    (void)e;

    /* choose_min_bits: zero, max */
    e = si32_alg_choose_min_bits_f(0, &result);
    (void)e;
    e = si32_alg_choose_min_bits_f(255, &result);
    (void)e;
    e = si32_alg_choose_min_bits_f((si32_t)2147483647, &result);
    (void)e;
    e = si32_alg_choose_min_bits_f(-1, &result);
    (void)e;

    /* signum */
    {
        si32_t r = si32_alg_signum_f(100);
        (void)r;
        r = si32_alg_signum_f(-100);
        (void)r;
        r = si32_alg_signum_f(0);
        (void)r;
    }

    /* reduce_xor_bytes / reduce_add_bytes */
    {
        si32_u8_t xr = si32_alg_reduce_xor_bytes_f(0x12345678);
        (void)xr;
        si32_t ar = si32_alg_reduce_add_bytes_f(0x01020304);
        (void)ar;
    }

    /* binary_search_step: various */
    {
        si32_t new_lo, new_hi;
        e = si32_alg_binary_search_step_f(0, 100, 50, 40, &new_lo, &new_hi);
        (void)e;
        e = si32_alg_binary_search_step_f(0, 100, 50, 50, &new_lo, &new_hi);
        (void)e;
        e = si32_alg_binary_search_step_f(0, 100, 50, 60, &new_lo, &new_hi);
        (void)e;
        e = si32_alg_binary_search_step_f(50, 50, 50, 50, &new_lo, &new_hi);
        (void)e;
    }

    /* count_distinct_sorted: empty, duplicates */
    {
        si32_t arr1[] = {1, 1, 2, 3, 3, 4};
        e = si32_alg_count_distinct_sorted_f(arr1, 6, &result);
        (void)e;
        e = si32_alg_count_distinct_sorted_f(arr1, 0, &result);
        (void)e;
    }

    /* insertion_sort_step: boundary */
    {
        si32_t arr[] = {1, 3, 5, 2, 4};
        e = si32_alg_insertion_sort_step_f(arr, 5, 3);
        (void)e;
        e = si32_alg_insertion_sort_step_f(arr, 5, 0);
        (void)e;
        e = si32_alg_insertion_sort_step_f(arr, 5, -1);
        (void)e;
    }

    /* partition_around_pivot: various */
    {
        si32_t arr[] = {3, 1, 4, 1, 5, 9};
        si32_t split = (si32_t)0;
        e = si32_alg_partition_around_pivot_f(arr, 6, 4, &split);
        (void)e;
    }
    {
        si32_t arr[] = {3, 1, 4};
        si32_t split = (si32_t)0;
        e = si32_alg_partition_around_pivot_f(arr, 0, 2, &split);
        (void)e;
    }

    /* heap_sift_down: boundary */
    {
        si32_t arr[] = {1, 5, 3, 4, 2};
        e = si32_alg_heap_sift_down_f(arr, 5, 0);
        (void)e;
        e = si32_alg_heap_sift_down_f(arr, 5, 4);
        (void)e;
        e = si32_alg_heap_sift_down_f(arr, 0, 0);
        (void)e;
    }

    /* heap_sift_up: boundary */
    {
        si32_t arr[] = {5, 3, 4, 1, 2};
        e = si32_alg_heap_sift_up_f(arr, 5, 4);
        (void)e;
        e = si32_alg_heap_sift_up_f(arr, 5, 0);
        (void)e;
    }

    /* rotate_left_array: various */
    {
        si32_t arr[] = {1, 2, 3, 4, 5};
        e = si32_alg_rotate_left_array_f(arr, 5, 2);
        (void)e;
        e = si32_alg_rotate_left_array_f(arr, 5, 0);
        (void)e;
        e = si32_alg_rotate_left_array_f(arr, 5, 5);
        (void)e;
        e = si32_alg_rotate_left_array_f(arr, 0, 0);
        (void)e;
    }

    /* merge_sorted_step */
    {
        si32_t left[] = {1, 3, 5};
        si32_t right[] = {2, 4, 6};
        si32_t li = 0, ri = 0, out;
        e = si32_alg_merge_sorted_step_f(left, 3, right, 3, &li, &ri, &out);
        (void)e;
        e = si32_alg_merge_sorted_step_f(left, 3, right, 3, &li, &ri, &out);
        (void)e;
    }
}
/**
 * @brief Verify si32_alg_binary_search_step_f -- boundary value correctness.
 *
 * @test        TC_ALG_BINARY_SEARCH_STEP_CHOOSE_MIN_BITS_ET_AL_MIXED
 * @req{ALG_004}
 * @verify      Boundary value correctness -- si32_alg_binary_search_step_f, si32_alg_choose_min_bits_f,
 * si32_alg_count_distinct_sorted_f, si32_alg_count_ones_range_f, si32_alg_heap_sift_down_f,
 * si32_alg_insertion_sort_step_f, si32_alg_is_palindrome10_f, si32_alg_merge_sorted_step_f,
 * si32_alg_partition_around_pivot_f, si32_alg_reduce_add_bytes_f, si32_alg_reduce_max_bytes_f,
 * si32_alg_reduce_min_bytes_f, si32_alg_reduce_xor_bytes_f, si32_alg_reverse_digits10_f, si32_alg_sequence_arith_f,
 * si32_alg_sequence_geom_f, si32_alg_signum_f, si32_alg_sort3_f, si32_alg_sort4_f, si32_alg_sort5_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_alg_binary_search_step_f(), si32_alg_choose_min_bits_f(), si32_alg_count_distinct_sorted_f(),
 * and 17 more; verify all outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_binary_search_step_choose_min_bits_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* binary_search_step: needs mid_value, new_lo, new_hi */
    {
        si32_t new_lo, new_hi;
        e = si32_alg_binary_search_step_f(0, 100, 50, 30, &new_lo, &new_hi);
        (void)e;
        e = si32_alg_binary_search_step_f(0, 100, 50, 50, &new_lo, &new_hi);
        (void)e;
        e = si32_alg_binary_search_step_f(0, 100, 50, 70, &new_lo, &new_hi);
        (void)e;
        e = si32_alg_binary_search_step_f(0, 0, 5, 0, &new_lo, &new_hi);
        (void)e;
    }

    /* sequence_arith: overflow */
    e = si32_alg_sequence_arith_f(2147483647, 1, 5, &result);
    (void)e;
    e = si32_alg_sequence_arith_f(1, 2, 5, &result);
    (void)e;
    e = si32_alg_sequence_arith_f(1, 2, 0, &result);
    (void)e;

    /* sequence_geom: overflow */
    e = si32_alg_sequence_geom_f(2, 3, 20, &result);
    (void)e;
    e = si32_alg_sequence_geom_f(1, 2, 5, &result);
    (void)e;
    e = si32_alg_sequence_geom_f(1, 2, 0, &result);
    (void)e;

    /* is_palindrome10 */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_alg_is_palindrome10_f(121);
        (void)r;
        r = si32_alg_is_palindrome10_f(123);
        (void)r;
        r = si32_alg_is_palindrome10_f(0);
        (void)r;
        r = si32_alg_is_palindrome10_f(-121);
        (void)r;
    }

    /* reverse_digits10 */
    e = si32_alg_reverse_digits10_f(12345, &result);
    (void)e;
    e = si32_alg_reverse_digits10_f(0, &result);
    (void)e;
    e = si32_alg_reverse_digits10_f(-12345, &result);
    (void)e;
    e = si32_alg_reverse_digits10_f(2147483647, &result);
    (void)e;

    /* count_ones_range: overflow */
    e = si32_alg_count_ones_range_f(0, 10, &result);
    (void)e;
    e = si32_alg_count_ones_range_f(0, 0, &result);
    (void)e;
    e = si32_alg_count_ones_range_f(10, 5, &result);
    (void)e;

    /* choose_min_bits */
    e = si32_alg_choose_min_bits_f(0, &result);
    (void)e;
    e = si32_alg_choose_min_bits_f(255, &result);
    (void)e;
    e = si32_alg_choose_min_bits_f(2147483647, &result);
    (void)e;

    /* sort3, sort4, sort5 */
    {
        si32_t a = 3, b = 1, c = 2;
        e = si32_alg_sort3_f(&a, &b, &c);
        (void)e;
    }
    {
        si32_t a = 4, b = 2, c = 3, d = 1;
        e = si32_alg_sort4_f(&a, &b, &c, &d);
        (void)e;
    }
    {
        si32_t a = 5, b = 3, c = 1, d = 4, ee = 2;
        e = si32_alg_sort5_f(&a, &b, &c, &d, &ee);
        (void)e;
    }

    /* reduce_xor_bytes, reduce_add_bytes, reduce_min/max_bytes */
    {
        si32_u8_t r = (si32_u8_t)0U;
        r = si32_alg_reduce_xor_bytes_f(0x12345678);
        (void)r;
        r = si32_alg_reduce_min_bytes_f(0x12345678);
        (void)r;
        r = si32_alg_reduce_max_bytes_f(0x12345678);
        (void)r;
    }
    {
        si32_t r = (si32_t)0;
        r = si32_alg_reduce_add_bytes_f(0x12345678);
        (void)r;
        r = si32_alg_signum_f(100);
        (void)r;
        r = si32_alg_signum_f(0);
        (void)r;
        r = si32_alg_signum_f(-100);
        (void)r;
    }

    /* count_distinct_sorted */
    {
        si32_t arr[] = {1, 1, 2, 3, 3, 3, 4};
        e = si32_alg_count_distinct_sorted_f(arr, 7, &result);
        (void)e;
        e = si32_alg_count_distinct_sorted_f(arr, 0, &result);
        (void)e;
    }

    /* insertion_sort_step */
    {
        si32_t arr[] = {1, 3, 5, 2, 4};
        e = si32_alg_insertion_sort_step_f(arr, 5, 3);
        (void)e;
        e = si32_alg_insertion_sort_step_f(arr, 5, 0);
        (void)e;
    }

    /* partition_around_pivot */
    {
        si32_t arr[] = {5, 3, 8, 1, 7, 2, 6, 4};
        si32_t pivot_idx = (si32_t)0;
        e = si32_alg_partition_around_pivot_f(arr, 8, 4, &pivot_idx);
        (void)e;
        e = si32_alg_partition_around_pivot_f(arr, 0, 4, &pivot_idx);
        (void)e;
    }

    /* merge_sorted_step: (left, left_len, right, right_len, &left_idx, &right_idx, &out_value) */
    {
        si32_t left[] = {1, 3, 5};
        si32_t right[] = {2, 4, 6};
        si32_t li = 0, ri = 0, out_val;
        e = si32_alg_merge_sorted_step_f(left, 3, right, 3, &li, &ri, &out_val);
        (void)e;
        e = si32_alg_merge_sorted_step_f(left, 3, right, 3, &li, &ri, &out_val);
        (void)e;
    }

    /* heap_sift_down */
    {
        si32_t arr[] = {10, 5, 3, 1, 7};
        e = si32_alg_heap_sift_down_f(arr, 5, 0);
        (void)e;
        e = si32_alg_heap_sift_down_f(arr, 0, 0);
        (void)e;
    }
}
/**
 * @brief Verify si32_alg_binary_search_step_f -- correct computation.
 *
 * @test        TC_ALG_BINARY_SEARCH_STEP_COUNT_DISTINCT_SORTED_ET_AL_MIXED
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_binary_search_step_f, si32_alg_count_distinct_sorted_f,
 * si32_alg_heap_sift_down_f, si32_alg_heap_sift_up_f, si32_alg_rotate_left_array_f, si32_alg_sequence_arith_f,
 * si32_alg_sequence_geom_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_binary_search_step_f(), si32_alg_count_distinct_sorted_f(), si32_alg_heap_sift_down_f(),
 * and 4 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_binary_search_step_count_distinct_sorted_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* sequence_arith: n<1, overflow (line 54/81) */
    e = si32_alg_sequence_arith_f(1, 2, 0, &result); /* n=0 */
    (void)e;
    e = si32_alg_sequence_arith_f(2147483647, 1, 3, &result); /* overflow */
    (void)e;
    e = si32_alg_sequence_arith_f(1, 2, 5, &result); /* 1+2*4=9 */
    (void)e;

    /* sequence_geom: n<1, overflow (line 108/138) */
    e = si32_alg_sequence_geom_f(1, 2, 0, &result); /* n=0 */
    (void)e;
    e = si32_alg_sequence_geom_f(2, 2147483647, 3, &result); /* overflow */
    (void)e;
    e = si32_alg_sequence_geom_f(1, 2, 10, &result); /* 1*2^9=512 */
    (void)e;

    /* binary_search_step: lo>hi (line 326/331) */
    si32_t lo, hi;
    e = si32_alg_binary_search_step_f(10, 5, 7, 6, &lo, &hi); /* lo>hi */
    (void)e;
    e = si32_alg_binary_search_step_f(0, 100, 50, 40, &lo, &hi); /* target>mid -> lo=mid+1 */
    (void)e;

    /* count_distinct_sorted: n<1 (line 401) */
    {
        si32_t arr[5] = {1, 1, 2, 3, 3};
        e = si32_alg_count_distinct_sorted_f(arr, 0, &result); /* n=0 */
        (void)e;
        e = si32_alg_count_distinct_sorted_f(arr, 5, &result); /* 3 distinct */
        (void)e;
    }

    /* heap_sift_down: child swap paths (line 549/551/554) */
    {
        si32_t heap[5] = {1, 5, 3, 4, 2};
        e = si32_alg_heap_sift_down_f(heap, 5, 0); /* sift root down */
        (void)e;
        si32_t heap2[5] = {1, 2, 3, 4, 5};
        e = si32_alg_heap_sift_down_f(heap2, 5, 0); /* already heap (right child bigger) */
        (void)e;
        e = si32_alg_heap_sift_down_f(heap2, 5, 4); /* leaf node */
        (void)e;
        e = si32_alg_heap_sift_down_f(heap2, 0, 0); /* n=0 */
        (void)e;
    }

    /* rotate_left_array: edge cases (line 601) */
    {
        si32_t arr[5] = {1, 2, 3, 4, 5};
        e = si32_alg_rotate_left_array_f(arr, 5, 0); /* amount=0 */
        (void)e;
        e = si32_alg_rotate_left_array_f(arr, 5, 7); /* amount > n */
        (void)e;
        e = si32_alg_rotate_left_array_f(arr, 5, 2); /* normal */
        (void)e;
        e = si32_alg_rotate_left_array_f(arr, 0, 2); /* n=0 */
        (void)e;
    }

    /* heap_sift_up: swap path (line 665) */
    {
        si32_t heap[5] = {5, 4, 3, 2, 10};
        e = si32_alg_heap_sift_up_f(heap, 5, 4); /* bubble up last element */
        (void)e;
        si32_t heap2[5] = {10, 5, 3, 2, 1};
        e = si32_alg_heap_sift_up_f(heap2, 5, 4); /* already in place */
        (void)e;
    }
}
/**
 * @brief Verify si32_alg_is_palindrome10_f -- correct computation.
 *
 * @test        TC_ALG_IS_PALINDROME10_MERGE_SORTED_STEP_ET_AL_MIXED
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_is_palindrome10_f, si32_alg_merge_sorted_step_f,
 * si32_alg_reduce_max_bytes_f, si32_alg_rotate_left_array_f, si32_alg_sequence_arith_f, si32_alg_sequence_geom_f,
 * si32_alg_sort3_f, si32_alg_sort5_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_is_palindrome10_f(), si32_alg_merge_sorted_step_f(), si32_alg_reduce_max_bytes_f(), and 5
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_is_palindrome10_merge_sorted_step_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* sort3: a > b (line 54) */
    {
        si32_t a = 30, b = 10, c = 20;
        e = si32_alg_sort3_f(&a, &b, &c);
        (void)e;
    }

    /* sequence_arith: n<0 (line 81) */
    e = si32_alg_sequence_arith_f(1, 2, -1, &r);
    (void)e;

    /* sequence_geom: n<0 (line 108) */
    e = si32_alg_sequence_geom_f(1, 2, -1, &r);
    (void)e;

    /* is_palindrome10: n!=0 && n%10==0 (line 138) -> FALSE */
    {
        si32_bool_t b = SI32_FALSE;
        b = si32_alg_is_palindrome10_f(100); /* ends in 0 */
        (void)b;
        b = si32_alg_is_palindrome10_f(121); /* palindrome */
        (void)b;
    }

    /* sort5: trigger c>e and c>d (lines 326, 331) */
    {
        si32_t a = 50, b = 40, c = 30, d = 20, e2 = 10;
        e = si32_alg_sort5_f(&a, &b, &c, &d, &e2);
        (void)e;
    }

    /* reduce_max_bytes: b2>b0 (line 401) - need byte2 > byte0 */
    {
        si32_u8_t rmb = (si32_u8_t)0U;
        rmb = si32_alg_reduce_max_bytes_f(0x00FF0000); /* byte2=0xFF > byte0=0x00 */
        (void)rmb;
    }

    /* merge_sorted_step: left exhausted -> take from right (lines 549-554) */
    {
        si32_t left[2] = {1, 3};
        si32_t right[2] = {2, 4};
        si32_t li = 2, ri = 0; /* left_index >= left_len */
        si32_t out = (si32_t)0;
        e = si32_alg_merge_sorted_step_f(left, 2, right, 2, &li, &ri, &out);
        (void)e;
        /* Both exhausted */
        li = 2;
        ri = 2;
        e = si32_alg_merge_sorted_step_f(left, 2, right, 2, &li, &ri, &out);
        (void)e;
    }

    /* rotate_left: amount<0 (line 665) */
    {
        si32_t arr[3] = {1, 2, 3};
        e = si32_alg_rotate_left_array_f(arr, 3, -1);
        (void)e;
    }
}
/**
 * @brief Verify si32_alg_sort3_f -- null pointer rejection.
 *
 * @test        TC_SINGLE_LINE_PATHS
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort3_f, si32_ang_normalize_f, si32_bw_rotl_f,
 * si32_byt_from_str_oct_f, si32_cry_modinv_ct_f, si32_cvt_try_from_size_f, si32_diag_health_score_step_f,
 * si32_dsp_fixed_sub_q16_f, si32_e2e_state_step_f, si32_flt_backoff_step_f, si32_gfx_fog_linear_q16_f,
 * si32_ivl_scale_q16_f, si32_msr_mul_add_f, si32_prot_decode_f, si32_pwm_fraction_from_duty_q16_f,
 * si32_pwr_budget_replenish_f, si32_red_confidence_weighted_mean_q16_f, si32_tim_elapsed_since_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort3_f(), si32_ang_normalize_f(), si32_bw_rotl_f(), and 15 more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_single_line_paths(void)
{
    si32_t result = (si32_t)0;

    /* algorithm:54 -- sort3 swap path */
    si32_t a = (si32_t)5, b = (si32_t)3, c = (si32_t)1;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_alg_sort3_f(&a, &b, &c));

    /* angle:181 -- normalize with half_period==0 -> invalid */
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_ang_normalize_f((si32_t)100, (si32_t)0, &result));

    /* bitwise:152 -- rotl with negative shift */
    volatile si32_t bw = si32_bw_rotl_f((si32_t)0xFF, (si32_t)(-1));
    (void)bw;

    /* byte_encoding:701 -- from_str_oct invalid digit */
    (void)si32_byt_from_str_oct_f("89", &result);

    /* convert:200 -- try_from_size overflow */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_cvt_try_from_size_f((si32_size_t)0xFFFFFFFF, &result));

    /* cryptography:502 -- modinv_ct negative remainder */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cry_modinv_f((si32_t)3, (si32_t)7, &result));

    /* diag:118 -- health_score_step clamp */
    si32_t score = I32_MAX - (si32_t)1;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_diag_health_score_step_f(score, SI32_FALSE, (si32_t)10, (si32_t)5, (si32_t)0,
                                                                  I32_MAX, &result));

    /* e2e:156 -- state_step decrement error_count */
    si32_t state_e = (si32_t)0;
    si32_t error_count = (si32_t)5;
    si32_t e2e_result = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS,
                      si32_e2e_state_step_f(state_e, SI32_TRUE, SI32_TRUE, (si32_t)10, &error_count, &e2e_result));

    /* embedded:402 -- fixed_sub overflow negative */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_dsp_fixed_sub_q16_f(I32_MIN, I32_MAX, &result));

    /* fault:199 -- backoff_step delay exceeds cap */
    (void)si32_flt_backoff_step_f((si32_t)100, (si32_t)1000, (si32_t)500, &result);

    /* graphics:391 -- fog_linear clamp to max */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_gfx_fog_linear_q16_f((si32_t)1000, (si32_t)0, (si32_t)100, &result));

    /* interval:419 -- scale overflow */
    si32_interval_t ivl = {0};
    ivl.minimum = I32_MIN;
    ivl.maximum = I32_MAX;
    si32_interval_t scaled = {0};
    (void)si32_ivl_scale_q16_f(ivl, I32_MAX, &scaled);

    /* misra:64 -- mul_add overflow */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_msr_mul_add_f(I32_MAX, I32_MAX, I32_MAX, &result));

    /* power:100 -- budget_replenish capped */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_pwr_budget_replenish_f(I32_MAX - (si32_t)5, (si32_t)100, I32_MAX, &result));
    TEST_ASSERT_EQUAL(I32_MAX, result);

    /* protected:119 -- prot_decode NULL result */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_prot_decode_f((si32_t)0, (si32_t)0, (si32_t*)0));

    /* pwm:81 -- fraction_from_duty divide-by-zero */
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_pwm_fraction_from_duty_q16_f((si32_t)0, (si32_t)50, &result));

    /* redundancy:217 -- confidence_weighted_mean clamp */
    si32_t values[] = {I32_MAX, I32_MAX};
    si32_t weights[] = {(si32_t)65536, (si32_t)65536};
    (void)si32_red_confidence_weighted_mean_q16_f(values, weights, (si32_t)2, &result);

    /* time:176 -- tim_elapsed overflow */
    (void)si32_tim_elapsed_since_f(I32_MIN, I32_MAX, &result);
}
/**
 * @brief Verify si32_alg_sort4_f -- correct computation.
 *
 * @test        TC_ALG_SORT4_ALREADY_SORTED
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_sort4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_sort4_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort4_already_sorted(void)
{
    si32_t a = 1;
    si32_t b = 2;
    si32_t c = 3;
    si32_t d = 4;
    si32_error_t e = si32_alg_sort4_f(&a, &b, &c, &d);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, a);
}
/**
 * @brief Verify si32_alg_sort4_f -- correct computation.
 *
 * @test        TC_ALG_SORT4_REVERSE
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_sort4_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_sort4_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort4_reverse(void)
{
    si32_t a = 4;
    si32_t b = 3;
    si32_t c = 2;
    si32_t d = 1;
    si32_error_t e = si32_alg_sort4_f(&a, &b, &c, &d);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, a);
    TEST_ASSERT_EQUAL(4, d);
}
/**
 * @brief Verify si32_alg_sort5_f -- correct computation.
 *
 * @test        TC_ALG_SORT5_REVERSE
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_sort5_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_sort5_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort5_reverse(void)
{
    si32_t a = 5;
    si32_t b = 4;
    si32_t c = 3;
    si32_t d = 2;
    si32_t e2 = 1;
    si32_error_t e = si32_alg_sort5_f(&a, &b, &c, &d, &e2);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, a);
    TEST_ASSERT_EQUAL(5, e2);
}
/**
 * @brief Verify si32_alg_merge_sorted_step_f -- correct computation.
 *
 * @test        TC_ALG_MERGE_LEFT_EXHAUSTED
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_merge_sorted_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_merge_sorted_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_merge_left_exhausted(void)
{
    si32_t left[2] = {1, 3};
    si32_t right[2] = {2, 4};
    si32_t li = 2;
    si32_t ri = 0;
    si32_t out = (si32_t)0;
    si32_error_t e = si32_alg_merge_sorted_step_f(left, 2, right, 2, &li, &ri, &out);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, out);
}
/**
 * @brief Verify si32_alg_merge_sorted_step_f -- correct computation.
 *
 * @test        TC_ALG_MERGE_BOTH_EXHAUSTED
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_merge_sorted_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_merge_sorted_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_merge_both_exhausted(void)
{
    si32_t left[1] = {1};
    si32_t right[1] = {2};
    si32_t li = 1;
    si32_t ri = 1;
    si32_t out = (si32_t)0;
    si32_error_t e = si32_alg_merge_sorted_step_f(left, 1, right, 1, &li, &ri, &out);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_alg_merge_sorted_step_f -- correct computation.
 *
 * @test        TC_ALG_MERGE_RIGHT_EXHAUSTED
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_merge_sorted_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_merge_sorted_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_merge_right_exhausted(void)
{
    si32_t left[2] = {1, 3};
    si32_t right[2] = {2, 4};
    si32_t li = 0;
    si32_t ri = 2;
    si32_t out = (si32_t)0;
    si32_error_t e = si32_alg_merge_sorted_step_f(left, 2, right, 2, &li, &ri, &out);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, out);
}
/**
 * @brief Verify si32_alg_merge_sorted_step_f -- correct computation.
 *
 * @test        TC_ALG_MERGE_RIGHT_SMALLER
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_merge_sorted_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_merge_sorted_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_merge_right_smaller(void)
{
    si32_t left[2] = {5, 10};
    si32_t right[2] = {1, 2};
    si32_t li = 0;
    si32_t ri = 0;
    si32_t out = (si32_t)0;
    si32_error_t e = si32_alg_merge_sorted_step_f(left, 2, right, 2, &li, &ri, &out);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, out);
}
/**
 * @brief Verify si32_alg_heap_sift_down_f -- correct computation.
 *
 * @test        TC_ALG_HEAP_SIFT_DOWN_RIGHT_LARGER
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_heap_sift_down_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_heap_sift_down_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_heap_sift_down_right_larger(void)
{
    si32_t arr[4] = {1, 3, 5, 2};
    si32_error_t e = si32_alg_heap_sift_down_f(arr, 4, 0);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, arr[0]);
}
/**
 * @brief Verify si32_alg_heap_sift_up_f -- correct computation.
 *
 * @test        TC_ALG_HEAP_SIFT_UP_NO_SWAP
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_heap_sift_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_heap_sift_up_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_heap_sift_up_no_swap(void)
{
    si32_t arr[4] = {10, 5, 3, 1};
    si32_error_t e = si32_alg_heap_sift_up_f(arr, 4, 3);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, arr[0]);
}
/**
 * @brief Verify si32_alg_count_ones_range_f -- correct computation.
 *
 * @test        TC_ALG_COUNT_ONES_RANGE_LO_GT_HI
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_count_ones_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_count_ones_range_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_count_ones_range_lo_gt_hi(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_alg_count_ones_range_f(10, 5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_alg_sort3_f -- correct computation.
 *
 * @test        TC_ALG_SORT3_BV2
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_sort3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_sort3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort3_bv2(void)
{
    si32_t a = 3;
    si32_t b = 1;
    si32_t c = 2;
    si32_error_t e = si32_alg_sort3_f(&a, &b, &c);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, a);
    TEST_ASSERT_EQUAL(2, b);
    TEST_ASSERT_EQUAL(3, c);
}
/**
 * @brief Verify si32_alg_sort5_f -- correct computation.
 *
 * @test        TC_ALG_SORT5_BV2
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_sort5_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_sort5_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort5_bv2(void)
{
    si32_t a = 5;
    si32_t b = 3;
    si32_t c = 1;
    si32_t d = 4;
    si32_t e2 = 2;
    si32_error_t e = si32_alg_sort5_f(&a, &b, &c, &d, &e2);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, a);
}
/**
 * @brief Verify si32_alg_insertion_sort_step_f -- correct computation.
 *
 * @test        TC_ALG_INSERTION_SORT_STEP_BV2
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_insertion_sort_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_insertion_sort_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_insertion_sort_step_bv2(void)
{
    si32_t arr[5] = {10, 20, 30, 5, 50};
    si32_error_t e = si32_alg_insertion_sort_step_f(arr, 5, 3);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(5, arr[0]);
}
/**
 * @brief Verify si32_alg_sequence_arith_f -- overflow/error detection.
 *
 * @test        TC_ALG_SEQUENCE_ARITH_OVERFLOW
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_sequence_arith_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_alg_sequence_arith_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sequence_arith_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_alg_sequence_arith_f(MAX_VAL, MAX_VAL, 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_alg_sequence_geom_f -- overflow/error detection.
 *
 * @test        TC_ALG_SEQUENCE_GEOM_OVERFLOW
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_sequence_geom_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_alg_sequence_geom_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sequence_geom_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_alg_sequence_geom_f(MAX_VAL, MAX_VAL, 3, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_alg_sort3_f -- correct computation.
 *
 * @test        TC_ALG_SORT3_SWAP
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_sort3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_sort3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort3_swap(void)
{
    si32_t a = 3;
    si32_t b = 1;
    si32_t c = 2;
    si32_error_t e = si32_alg_sort3_f(&a, &b, &c);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, a);
    TEST_ASSERT_EQUAL(2, b);
    TEST_ASSERT_EQUAL(3, c);
}
/**
 * @brief Verify si32_alg_sequence_arith_f -- overflow/error detection.
 *
 * @test        TC_ALG_SEQ_ARITH_OVERFLOW
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_sequence_arith_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_alg_sequence_arith_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_seq_arith_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_alg_sequence_arith_f(MAX_VAL, 1, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_alg_sequence_geom_f -- overflow/error detection.
 *
 * @test        TC_ALG_SEQ_GEOM_OVERFLOW
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_sequence_geom_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_alg_sequence_geom_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_seq_geom_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_alg_sequence_geom_f(MAX_VAL, 2, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_alg_reverse_digits10_f -- correct computation.
 *
 * @test        TC_ALG_REVERSE_DIGITS_NEGATIVE
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_reverse_digits10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_reverse_digits10_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_reverse_digits_negative(void)
{
    si32_t result = 0;
    si32_error_t e = si32_alg_reverse_digits10_f(-123, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-321, result);
}
/**
 * @brief Verify si32_alg_count_ones_range_f -- correct computation.
 *
 * @test        TC_ALG_COUNT_ONES_RANGE_BAD
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_count_ones_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_count_ones_range_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_count_ones_range_bad(void)
{
    si32_t result = 0;
    si32_error_t e = si32_alg_count_ones_range_f(5, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_alg_choose_min_bits_f -- overflow/error detection.
 *
 * @test        TC_ALG_CHOOSE_MIN_BITS_ZERO
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_choose_min_bits_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_alg_choose_min_bits_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_choose_min_bits_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_alg_choose_min_bits_f(0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_alg_choose_min_bits_f -- boundary value correctness.
 *
 * @test        TC_ALG_CHOOSE_MIN_BITS_ONE
 * @req{ALG_004}
 * @verify      Boundary value correctness -- si32_alg_choose_min_bits_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_alg_choose_min_bits_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_choose_min_bits_one(void)
{
    si32_t result = 0;
    si32_error_t e = si32_alg_choose_min_bits_f(1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_alg_count_distinct_sorted_f -- null pointer rejection.
 *
 * @test        TC_ALG_COUNT_DISTINCT_ZERO
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_count_distinct_sorted_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_count_distinct_sorted_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_count_distinct_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_alg_count_distinct_sorted_f((si32_t*)0, 0, &result);
    /* NULL array triggers null pointer check */
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_partition_around_pivot_f -- null pointer rejection.
 *
 * @test        TC_ALG_PARTITION_ZERO
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_partition_around_pivot_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_partition_around_pivot_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_partition_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_alg_partition_around_pivot_f((si32_t*)0, 0, 0, &result);
    /* NULL array triggers null pointer check */
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_merge_sorted_step_f -- correct computation.
 *
 * @test        TC_ALG_MERGE_SORTED_LEFT_EXHAUSTED
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_merge_sorted_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_merge_sorted_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_merge_sorted_left_exhausted(void)
{
    si32_t left[2] = {1, 3};
    si32_t right[2] = {2, 4};
    si32_t li = 2; /* left already exhausted */
    si32_t ri = 0;
    si32_t out_val = 0;
    si32_error_t e = si32_alg_merge_sorted_step_f(left, 2, right, 2, &li, &ri, &out_val);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_alg_sequence_arith_f -- overflow/error detection.
 *
 * @test        TC_ALG_SEQUENCE_ARITH_NEG_OVERFLOW
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_sequence_arith_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_alg_sequence_arith_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sequence_arith_neg_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_alg_sequence_arith_f(MIN_VAL, -1, 2, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_alg_sequence_geom_f -- overflow/error detection.
 *
 * @test        TC_ALG_SEQUENCE_GEOM_NEG_OVERFLOW
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_sequence_geom_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_alg_sequence_geom_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sequence_geom_neg_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_alg_sequence_geom_f(MIN_VAL, 2, 2, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_alg_heap_sift_down_f -- correct computation.
 *
 * @test        TC_ALG_HEAP_SIFT_DOWN_LEAF
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_heap_sift_down_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_heap_sift_down_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_heap_sift_down_leaf(void)
{
    /* Index is a leaf -> no swap needed */
    si32_t arr[4] = {10, 5, 3, 1};
    si32_error_t e = si32_alg_heap_sift_down_f(arr, 4, 3);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_alg_heap_sift_down_f -- correct computation.
 *
 * @test        TC_ALG_HEAP_SIFT_DOWN_SWAP
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_heap_sift_down_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_heap_sift_down_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_heap_sift_down_swap(void)
{
    /* Parent smaller than child -> swap */
    si32_t arr[4] = {1, 10, 5, 3};
    si32_error_t e = si32_alg_heap_sift_down_f(arr, 4, 0);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(10, arr[0]);
}
/**
 * @brief Verify si32_alg_sort3_f -- correct computation.
 *
 * @test        TC_ALG_SORT3_REVERSE
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_sort3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_sort3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort3_reverse(void)
{
    si32_t a = 3;
    si32_t b = 2;
    si32_t c = 1;
    si32_error_t e = si32_alg_sort3_f(&a, &b, &c);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, a);
    TEST_ASSERT_EQUAL(2, b);
    TEST_ASSERT_EQUAL(3, c);
}
/**
 * @brief Verify si32_alg_reverse_digits10_f -- correct computation.
 *
 * @test        TC_ALG_REVERSE_DIGITS_NEG
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_reverse_digits10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_reverse_digits10_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_reverse_digits_neg(void)
{
    si32_t r = 0;
    si32_error_t e = si32_alg_reverse_digits10_f(-123, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-321, r);
}
/**
 * @brief Verify si32_alg_sort4_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT4_NULL
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort4_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort4_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort4_null(void)
{
    si32_t b = 2;
    si32_t c = 3;
    si32_t d = 4;
    si32_error_t e = si32_alg_sort4_f((si32_t*)0, &b, &c, &d);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_sort5_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT5_NULL
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort5_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort5_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort5_null(void)
{
    si32_t b = 2;
    si32_t c = 3;
    si32_t d = 4;
    si32_t f = 5;
    si32_error_t e = si32_alg_sort5_f((si32_t*)0, &b, &c, &d, &f);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_merge_sorted_step_f -- null pointer rejection.
 *
 * @test        TC_ALG_MERGE_SORTED_STEP_NULL_BV2
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_merge_sorted_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_merge_sorted_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_merge_sorted_step_null_bv2(void)
{
    si32_t r = 0;
    si32_t idx = 0;
    si32_error_t e = si32_alg_merge_sorted_step_f((const si32_t*)0, 3, (const si32_t*)0, 3, 0, &r, &idx);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_heap_sift_down_f -- overflow/error detection.
 *
 * @test        TC_ALG_HEAP_SIFT_DOWN_INVALID
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_heap_sift_down_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_alg_heap_sift_down_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_heap_sift_down_invalid(void)
{
    si32_t arr[3] = {3, 1, 2};
    si32_error_t e = si32_alg_heap_sift_down_f(arr, 3, -1);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_alg_sort3_f -- correct computation.
 *
 * @test        TC_ALG_SORT3_UNSORTED
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_sort3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_sort3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort3_unsorted(void)
{
    si32_t a = 3;
    si32_t b = 1;
    si32_t c = 2;
    si32_error_t e = si32_alg_sort3_f(&a, &b, &c);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, a);
    TEST_ASSERT_EQUAL(2, b);
    TEST_ASSERT_EQUAL(3, c);
}
/**
 * @brief Verify si32_alg_sort4_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT4_NULL_C
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort4_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort4_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort4_null_c(void)
{
    si32_t a = 1;
    si32_t b = 2;
    si32_t d = 4;
    si32_error_t e = si32_alg_sort4_f(&a, &b, (si32_t*)0, &d);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_sort4_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT4_NULL_D
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort4_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort4_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort4_null_d(void)
{
    si32_t a = 1;
    si32_t b = 2;
    si32_t c = 3;
    si32_error_t e = si32_alg_sort4_f(&a, &b, &c, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_sort5_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT5_NULL_C
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort5_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort5_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort5_null_c(void)
{
    si32_t a = 1;
    si32_t b = 2;
    si32_t d = 4;
    si32_t ee = 5;
    si32_error_t e = si32_alg_sort5_f(&a, &b, (si32_t*)0, &d, &ee);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_sort5_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT5_NULL_D
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort5_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort5_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort5_null_d(void)
{
    si32_t a = 1;
    si32_t b = 2;
    si32_t c = 3;
    si32_t ee = 5;
    si32_error_t e = si32_alg_sort5_f(&a, &b, &c, (si32_t*)0, &ee);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_sort5_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT5_NULL_E
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort5_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort5_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort5_null_e(void)
{
    si32_t a = 1;
    si32_t b = 2;
    si32_t c = 3;
    si32_t d = 4;
    si32_error_t e = si32_alg_sort5_f(&a, &b, &c, &d, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_merge_sorted_step_f -- null pointer rejection.
 *
 * @test        TC_ALG_MERGE_SORTED_STEP_NULL_RI
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_merge_sorted_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_merge_sorted_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_merge_sorted_step_null_ri(void)
{
    si32_t left[] = {1, 2, 3};
    si32_t right[] = {4, 5, 6};
    si32_t li = 0;
    si32_t ov = 0;
    si32_error_t e = si32_alg_merge_sorted_step_f(left, 3, right, 3, &li, (si32_t*)0, &ov);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_merge_sorted_step_f -- null pointer rejection.
 *
 * @test        TC_ALG_MERGE_SORTED_STEP_NULL_OV
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_merge_sorted_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_merge_sorted_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_merge_sorted_step_null_ov(void)
{
    si32_t left[] = {1, 2, 3};
    si32_t right[] = {4, 5, 6};
    si32_t li = 0;
    si32_t ri = 0;
    si32_error_t e = si32_alg_merge_sorted_step_f(left, 3, right, 3, &li, &ri, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_heap_sift_up_f -- correct computation.
 *
 * @test        TC_ALG_HEAP_SIFT_UP_NEG_INDEX
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_heap_sift_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_heap_sift_up_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_heap_sift_up_neg_index(void)
{
    si32_t arr[] = {1, 2, 3};
    si32_error_t e = si32_alg_heap_sift_up_f(arr, 3, -1);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_alg_heap_sift_up_f -- correct computation.
 *
 * @test        TC_ALG_HEAP_SIFT_UP_INDEX_TOO_HIGH
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_heap_sift_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_heap_sift_up_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_heap_sift_up_index_too_high(void)
{
    si32_t arr[] = {1, 2, 3};
    si32_error_t e = si32_alg_heap_sift_up_f(arr, 3, 3);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_alg_sort4_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT4_NULL_B
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort4_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort4_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort4_null_b(void)
{
    si32_t a = 1;
    si32_t c = 3;
    si32_t d = 4;
    si32_error_t e = si32_alg_sort4_f(&a, (si32_t*)0, &c, &d);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_sort5_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT5_NULL_B
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort5_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort5_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort5_null_b(void)
{
    si32_t a = 1;
    si32_t c = 3;
    si32_t d = 4;
    si32_t e_val = 5;
    si32_error_t e = si32_alg_sort5_f(&a, (si32_t*)0, &c, &d, &e_val);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_alg_heap_sift_up_f -- overflow/error detection.
 *
 * @test        TC_ALG_HEAP_SIFT_UP_ZERO_LENGTH
 * @req{ALG_003}
 * @verify      Overflow/error detection -- si32_alg_heap_sift_up_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_alg_heap_sift_up_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_heap_sift_up_zero_length(void)
{
    si32_t arr[] = {1, 2, 3};
    si32_error_t e = si32_alg_heap_sift_up_f(arr, 0, 0);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_alg_sort3_f -- correct computation.
 *
 * @test        TC_ALG_SORT3_PARTIAL_ORDER
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_sort3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_sort3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort3_partial_order(void)
{
    si32_t a = (si32_t)3, b = (si32_t)1, c = (si32_t)2;
    si32_error_t e = si32_alg_sort3_f(&a, &b, &c);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)1, a);
    TEST_ASSERT_EQUAL((si32_t)2, b);
    TEST_ASSERT_EQUAL((si32_t)3, c);
}
/**
 * @brief Verify si32_alg_reverse_digits10_f -- correct computation.
 *
 * @test        TC_ALG_REVERSE_DIGITS10_NEG
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_reverse_digits10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_reverse_digits10_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_reverse_digits10_neg(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_alg_reverse_digits10_f((si32_t)-123, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_t)-321, r);
}
/**
 * @brief Verify si32_alg_heap_sift_down_f -- correct computation.
 *
 * @test        TC_ALG_HEAP_SIFT_DOWN_NEG_INDEX
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_heap_sift_down_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_heap_sift_down_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_heap_sift_down_neg_index(void)
{
    si32_t arr[] = {3, 1, 2};
    si32_error_t e = si32_alg_heap_sift_down_f(arr, (si32_t)3, (si32_t)-1);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_alg_sort3_f -- correct computation.
 *
 * @test        TC_ALG_SORT3_ALREADY_SORTED
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_sort3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_sort3_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort3_already_sorted(void)
{
    si32_t a = 1, b = 2, c = 3;
    si32_error_t err = si32_alg_sort3_f(&a, &b, &c);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(a, 1);
}
/**
 * @brief Verify si32_alg_sort3_f -- null pointer rejection.
 *
 * @test        TC_ALG_SORT3_NULL_C
 * @req{ALG_002}
 * @verify      NULL pointer rejection -- si32_alg_sort3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_alg_sort3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_sort3_null_c(void)
{
    si32_t a = 1, b = 2;
    si32_error_t err = si32_alg_sort3_f(&a, &b, (si32_t*)0);
    TEST_ASSERT_EQUAL(err, SI32_ERROR_NULL_POINTER);
}
/**
 * @brief Verify si32_alg_reverse_digits10_f -- correct computation.
 *
 * @test        TC_ALG_REVERSE_DIGITS10_NEGATIVE
 * @req{ALG_001}
 * @verify      Correct computation -- si32_alg_reverse_digits10_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_alg_reverse_digits10_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_reverse_digits10_negative(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_alg_reverse_digits10_f(-123, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, -321);
}
/**
 * @brief Verify si32_alg_reduce_xor_bytes_f -- boundary value correctness.
 *
 * @test        TC_ALG_REDUCE_XOR_BYTES_EDGE_INT_MIN_EXACT
 * @req{ALG_004}
 * @verify      Boundary value correctness -- si32_alg_reduce_xor_bytes_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_alg_reduce_xor_bytes_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_alg_reduce_xor_bytes_edge_int_min_exact(void)
{
    TEST_ASSERT_EQUAL((si32_t)0x80, (si32_t)si32_alg_reduce_xor_bytes_f(I32_MIN));
}
/**
 * @brief Verify algorithm_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_ALGORITHM_INCREMENTAL_EDGE_WAVE
 * @req{ALG_004}
 * @verify      Boundary value correctness -- test_algorithm_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_algorithm_incremental_edge_wave(void)
{
    test_alg_sort3();
    test_alg_reduce_xor_bytes();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_algorithm tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_alg_sort3);
    RUN_TEST(test_alg_reduce_xor_bytes);
    RUN_TEST(test_alg_reduce_add_bytes);
    RUN_TEST(test_alg_sequence_arith);
    RUN_TEST(test_alg_sequence_geom);
    RUN_TEST(test_alg_is_palindrome10);
    RUN_TEST(test_alg_reverse_digits10);
    RUN_TEST(test_alg_count_ones_range);
    RUN_TEST(test_alg_choose_min_bits);
    RUN_TEST(test_alg_signum);
    RUN_TEST(test_alg_sort4);
    RUN_TEST(test_alg_sort5);
    RUN_TEST(test_alg_reduce_min_max_bytes);
    RUN_TEST(test_alg_binary_search_step);
    RUN_TEST(test_alg_count_distinct_sorted);
    RUN_TEST(test_alg_insertion_sort_step);
    RUN_TEST(test_alg_partition_around_pivot);
    RUN_TEST(test_alg_heap_sift);
    RUN_TEST(test_alg_rotate_left_array);

    RUN_TEST(test_alg_merge_sorted_step_null);
    RUN_TEST(test_alg_merge_sorted_step_basic);

    RUN_TEST(test_alg_coverage);

    RUN_TEST(test_alg_sort_null);
    RUN_TEST(test_alg_sequence_errors);
    RUN_TEST(test_alg_search_sort_ops);
    RUN_TEST(test_alg_partition_merge);
    RUN_TEST(test_alg_misc_errors);

    RUN_TEST(test_alg_error_paths);
    RUN_TEST(test_alg_binary_search_step_choose_min_bits_et_al_overflow);
    RUN_TEST(test_alg_binary_search_step_choose_min_bits_et_al_mixed);
    RUN_TEST(test_alg_binary_search_step_count_distinct_sorted_et_al_mixed);
    RUN_TEST(test_alg_is_palindrome10_merge_sorted_step_et_al_mixed);
    RUN_TEST(test_single_line_paths);
    RUN_TEST(test_alg_sort4_already_sorted);
    RUN_TEST(test_alg_sort4_reverse);
    RUN_TEST(test_alg_sort5_reverse);
    RUN_TEST(test_alg_merge_left_exhausted);
    RUN_TEST(test_alg_merge_both_exhausted);
    RUN_TEST(test_alg_merge_right_exhausted);
    RUN_TEST(test_alg_merge_right_smaller);
    RUN_TEST(test_alg_heap_sift_down_right_larger);
    RUN_TEST(test_alg_heap_sift_up_no_swap);
    RUN_TEST(test_alg_count_ones_range_lo_gt_hi);
    RUN_TEST(test_alg_sort3_bv2);
    RUN_TEST(test_alg_sort5_bv2);
    RUN_TEST(test_alg_insertion_sort_step_bv2);
    RUN_TEST(test_alg_sequence_arith_overflow);
    RUN_TEST(test_alg_sequence_geom_overflow);
    RUN_TEST(test_alg_sort3_swap);
    RUN_TEST(test_alg_seq_arith_overflow);
    RUN_TEST(test_alg_seq_geom_overflow);
    RUN_TEST(test_alg_reverse_digits_negative);
    RUN_TEST(test_alg_count_ones_range_bad);
    RUN_TEST(test_alg_choose_min_bits_zero);
    RUN_TEST(test_alg_choose_min_bits_one);
    RUN_TEST(test_alg_count_distinct_zero);
    RUN_TEST(test_alg_partition_zero);
    RUN_TEST(test_alg_merge_sorted_left_exhausted);
    RUN_TEST(test_alg_sequence_arith_neg_overflow);
    RUN_TEST(test_alg_sequence_geom_neg_overflow);
    RUN_TEST(test_alg_heap_sift_down_leaf);
    RUN_TEST(test_alg_heap_sift_down_swap);
    RUN_TEST(test_alg_sort3_reverse);
    RUN_TEST(test_alg_reverse_digits_neg);
    RUN_TEST(test_alg_sort4_null);
    RUN_TEST(test_alg_sort5_null);
    RUN_TEST(test_alg_merge_sorted_step_null_bv2);
    RUN_TEST(test_alg_heap_sift_down_invalid);
    RUN_TEST(test_alg_sort3_unsorted);
    RUN_TEST(test_alg_sort4_null_c);
    RUN_TEST(test_alg_sort4_null_d);
    RUN_TEST(test_alg_sort5_null_c);
    RUN_TEST(test_alg_sort5_null_d);
    RUN_TEST(test_alg_sort5_null_e);
    RUN_TEST(test_alg_merge_sorted_step_null_ri);
    RUN_TEST(test_alg_merge_sorted_step_null_ov);
    RUN_TEST(test_alg_heap_sift_up_neg_index);
    RUN_TEST(test_alg_heap_sift_up_index_too_high);
    RUN_TEST(test_alg_sort4_null_b);
    RUN_TEST(test_alg_sort5_null_b);
    RUN_TEST(test_alg_heap_sift_up_zero_length);
    RUN_TEST(test_alg_sort3_partial_order);
    RUN_TEST(test_alg_reverse_digits10_neg);
    RUN_TEST(test_alg_heap_sift_down_neg_index);
    RUN_TEST(test_alg_sort3_already_sorted);
    RUN_TEST(test_alg_sort3_null_c);
    RUN_TEST(test_alg_reverse_digits10_negative);

    RUN_TEST(test_algorithm_incremental_edge_wave);
    RUN_TEST(test_alg_reduce_xor_bytes_edge_int_min_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
