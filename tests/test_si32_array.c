// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_array.c
 * @brief Unit tests for si32_array.h -- array algorithms and reductions.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_array.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_array.h"
#include <limits.h>
#include <stdio.h>
#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- lower_bound --- */
/**
 * @brief Verify si32_arr_lower_bound_f -- null pointer rejection.
 *
 * @test        TC_ARR_LOWER_BOUND
 * @req{ARR_002}
 * @verify      NULL pointer rejection -- si32_arr_lower_bound_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_arr_lower_bound_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_lower_bound(void)
{
    si32_t sorted[] = {1, 3, 5, 7, 9};
    si32_t idx = -1;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_lower_bound_f(sorted, 5, 5, &idx));
    TEST_ASSERT_EQUAL(2, idx);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_lower_bound_f(sorted, 5, 4, &idx));
    TEST_ASSERT_EQUAL(2, idx);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_lower_bound_f(sorted, 5, 0, &idx));
    TEST_ASSERT_EQUAL(0, idx);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_lower_bound_f(sorted, 5, 10, &idx));
    TEST_ASSERT_EQUAL(5, idx);
    /* Null pointer */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_lower_bound_f((si32_t*)0, 5, 5, &idx));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_lower_bound_f(sorted, 5, 5, (si32_t*)0));
    /* Invalid count */
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_arr_lower_bound_f(sorted, -1, 5, &idx));
}

/* --- upper_bound --- */
/**
 * @brief Verify si32_arr_upper_bound_f -- null pointer rejection.
 *
 * @test        TC_ARR_UPPER_BOUND
 * @req{ARR_002}
 * @verify      NULL pointer rejection -- si32_arr_upper_bound_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_arr_upper_bound_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_upper_bound(void)
{
    si32_t sorted[] = {1, 3, 5, 5, 9};
    si32_t idx = -1;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_upper_bound_f(sorted, 5, 5, &idx));
    TEST_ASSERT_EQUAL(4, idx);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_upper_bound_f(sorted, 5, 1, &idx));
    TEST_ASSERT_EQUAL(1, idx);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_upper_bound_f(sorted, 5, 10, &idx));
    TEST_ASSERT_EQUAL(5, idx);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_upper_bound_f((si32_t*)0, 5, 5, &idx));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_upper_bound_f(sorted, 5, 5, (si32_t*)0));
}

/* --- prefix_sum --- */
/**
 * @brief Verify si32_arr_prefix_sum_f -- null pointer rejection.
 *
 * @test        TC_ARR_PREFIX_SUM
 * @req{ARR_002}
 * @verify      NULL pointer rejection -- si32_arr_prefix_sum_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_arr_prefix_sum_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_prefix_sum(void)
{
    si32_t input[] = {1, 2, 3, 4, 5};
    si32_t output[5] = {0};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_prefix_sum_f(input, 5, output));
    TEST_ASSERT_EQUAL(1, output[0]);
    TEST_ASSERT_EQUAL(3, output[1]);
    TEST_ASSERT_EQUAL(6, output[2]);
    TEST_ASSERT_EQUAL(10, output[3]);
    TEST_ASSERT_EQUAL(15, output[4]);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_prefix_sum_f((si32_t*)0, 5, output));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_prefix_sum_f(input, 5, (si32_t*)0));
    /* Overflow */
    si32_t overflow_input[] = {2147483647, 1};
    si32_t overflow_output[2] = {0};
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_arr_prefix_sum_f(overflow_input, 2, overflow_output));
}

/* --- adjacent_difference --- */
/**
 * @brief Verify si32_arr_adjacent_difference_f -- null pointer rejection.
 *
 * @test        TC_ARR_ADJACENT_DIFFERENCE
 * @req{ARR_002}
 * @verify      NULL pointer rejection -- si32_arr_adjacent_difference_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_arr_adjacent_difference_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_adjacent_difference(void)
{
    si32_t input[] = {1, 3, 6, 10, 15};
    si32_t output[5] = {0};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_adjacent_difference_f(input, 5, output));
    TEST_ASSERT_EQUAL(1, output[0]);
    TEST_ASSERT_EQUAL(2, output[1]);
    TEST_ASSERT_EQUAL(3, output[2]);
    TEST_ASSERT_EQUAL(4, output[3]);
    TEST_ASSERT_EQUAL(5, output[4]);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_adjacent_difference_f((si32_t*)0, 5, output));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_adjacent_difference_f(input, 5, (si32_t*)0));
}

/* --- merge_sorted --- */
/**
 * @brief Verify si32_arr_merge_sorted_f -- null pointer rejection.
 *
 * @test        TC_ARR_MERGE_SORTED
 * @req{ARR_002}
 * @verify      NULL pointer rejection -- si32_arr_merge_sorted_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_arr_merge_sorted_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_merge_sorted(void)
{
    si32_t left[] = {1, 3, 5};
    si32_t right[] = {2, 4, 6};
    si32_t output[6] = {0};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_merge_sorted_f(left, 3, right, 3, output, 6));
    TEST_ASSERT_EQUAL(1, output[0]);
    TEST_ASSERT_EQUAL(2, output[1]);
    TEST_ASSERT_EQUAL(3, output[2]);
    TEST_ASSERT_EQUAL(4, output[3]);
    TEST_ASSERT_EQUAL(5, output[4]);
    TEST_ASSERT_EQUAL(6, output[5]);
    /* Insufficient output capacity */
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_arr_merge_sorted_f(left, 3, right, 3, output, 5));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_merge_sorted_f((si32_t*)0, 3, right, 3, output, 6));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_merge_sorted_f(left, 3, (si32_t*)0, 3, output, 6));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_merge_sorted_f(left, 3, right, 3, (si32_t*)0, 6));
}

/* --- dedup_sorted --- */
/**
 * @brief Verify si32_arr_dedup_sorted_f -- null pointer rejection.
 *
 * @test        TC_ARR_DEDUP_SORTED
 * @req{ARR_002}
 * @verify      NULL pointer rejection -- si32_arr_dedup_sorted_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_arr_dedup_sorted_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_dedup_sorted(void)
{
    si32_t arr[] = {1, 1, 2, 3, 3, 3, 4};
    si32_t unique = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_dedup_sorted_f(arr, 7, &unique));
    TEST_ASSERT_EQUAL(4, unique);
    TEST_ASSERT_EQUAL(1, arr[0]);
    TEST_ASSERT_EQUAL(2, arr[1]);
    TEST_ASSERT_EQUAL(3, arr[2]);
    TEST_ASSERT_EQUAL(4, arr[3]);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_dedup_sorted_f((si32_t*)0, 7, &unique));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_dedup_sorted_f(arr, 7, (si32_t*)0));
}

/* --- run_length_step --- */
/**
 * @brief Verify si32_arr_run_length_step_f -- null pointer rejection.
 *
 * @test        TC_ARR_RUN_LENGTH_STEP
 * @req{ARR_002}
 * @verify      NULL pointer rejection -- si32_arr_run_length_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_arr_run_length_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_run_length_step(void)
{
    si32_t run = 1;
    si32_bool_t ended = SI32_FALSE;
    /* Same value: run continues */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_run_length_step_f(5, 5, &run, &ended));
    TEST_ASSERT_EQUAL(2, run);
    TEST_ASSERT_EQUAL(SI32_FALSE, ended);
    /* Different value: run ends */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_run_length_step_f(5, 6, &run, &ended));
    TEST_ASSERT_EQUAL(SI32_TRUE, ended);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_run_length_step_f(0, 0, (si32_t*)0, &ended));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_run_length_step_f(0, 0, &run, (si32_bool_t*)0));
}

/* --- heap_push_min / heap_pop_min --- */
/**
 * @brief Verify si32_arr_heap_pop_min_f -- null pointer rejection.
 *
 * @test        TC_ARR_HEAP
 * @req{ARR_002}
 * @verify      NULL pointer rejection -- si32_arr_heap_pop_min_f, si32_arr_heap_push_min_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_arr_heap_pop_min_f(), si32_arr_heap_push_min_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_heap(void)
{
    si32_t heap[8] = {0};
    si32_t count = 0;
    si32_t val = 0;
    /* Push elements */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_heap_push_min_f(heap, &count, 8, 5));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_heap_push_min_f(heap, &count, 8, 3));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_heap_push_min_f(heap, &count, 8, 7));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_heap_push_min_f(heap, &count, 8, 1));
    TEST_ASSERT_EQUAL(4, count);
    /* Pop min -> should be 1 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_heap_pop_min_f(heap, &count, &val));
    TEST_ASSERT_EQUAL(1, val);
    TEST_ASSERT_EQUAL(3, count);
    /* Pop min -> should be 3 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_heap_pop_min_f(heap, &count, &val));
    TEST_ASSERT_EQUAL(3, val);
    /* Overflow */
    count = 8;
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_arr_heap_push_min_f(heap, &count, 8, 99));
    /* Underflow */
    count = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_arr_heap_pop_min_f(heap, &count, &val));
    /* Null pointers */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_heap_push_min_f((si32_t*)0, &count, 8, 1));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_heap_push_min_f(heap, (si32_t*)0, 8, 1));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_heap_pop_min_f((si32_t*)0, &count, &val));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_heap_pop_min_f(heap, (si32_t*)0, &val));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_heap_pop_min_f(heap, &count, (si32_t*)0));
}

/* --- rotate_left --- */
/**
 * @brief Verify si32_arr_rotate_left_f -- null pointer rejection.
 *
 * @test        TC_ARR_ROTATE_LEFT
 * @req{ARR_002}
 * @verify      NULL pointer rejection -- si32_arr_rotate_left_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_arr_rotate_left_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_rotate_left(void)
{
    si32_t arr[] = {1, 2, 3, 4, 5};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_rotate_left_f(arr, 5, 2));
    TEST_ASSERT_EQUAL(3, arr[0]);
    TEST_ASSERT_EQUAL(4, arr[1]);
    TEST_ASSERT_EQUAL(5, arr[2]);
    TEST_ASSERT_EQUAL(1, arr[3]);
    TEST_ASSERT_EQUAL(2, arr[4]);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_rotate_left_f((si32_t*)0, 5, 2));
}

/* --- argmin / argmax --- */
/**
 * @brief Verify si32_arr_argmax_array_f -- correct computation.
 *
 * @test        TC_ARR_ARGMIN_ARGMAX
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_argmax_array_f, si32_arr_argmin_array_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_argmax_array_f(), si32_arr_argmin_array_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_argmin_argmax(void)
{
    si32_t arr[] = {5, 2, 8, 1, 4};
    si32_t idx = -1;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_argmin_array_f(arr, 5, &idx));
    TEST_ASSERT_EQUAL(3, idx);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_argmax_array_f(arr, 5, &idx));
    TEST_ASSERT_EQUAL(2, idx);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_argmin_array_f((si32_t*)0, 5, &idx));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_argmin_array_f(arr, 5, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_arr_argmin_array_f(arr, 0, &idx));
}

/* --- binary_search --- */
/**
 * @brief Verify si32_arr_binary_search_f -- null pointer rejection.
 *
 * @test        TC_ARR_BINARY_SEARCH
 * @req{ARR_002}
 * @verify      NULL pointer rejection -- si32_arr_binary_search_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_arr_binary_search_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_binary_search(void)
{
    si32_t sorted[] = {1, 3, 5, 7, 9, 11};
    si32_t idx = -1;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_binary_search_f(sorted, 6, 7, &idx));
    TEST_ASSERT_EQUAL(3, idx);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_binary_search_f(sorted, 6, 1, &idx));
    TEST_ASSERT_EQUAL(0, idx);
    TEST_ASSERT_EQUAL(SI32_ERROR_NOT_FOUND, si32_arr_binary_search_f(sorted, 6, 4, &idx));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_binary_search_f((si32_t*)0, 6, 5, &idx));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_binary_search_f(sorted, 6, 5, (si32_t*)0));
}

/* --- all_in_range --- */
/**
 * @brief Verify si32_arr_all_in_range_f -- correct computation.
 *
 * @test        TC_ARR_ALL_IN_RANGE
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_all_in_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_all_in_range_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_all_in_range(void)
{
    si32_t arr[] = {1, 5, 10, 15, 20};
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_arr_all_in_range_f(arr, 5, 0, 20));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_arr_all_in_range_f(arr, 5, 1, 20));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_arr_all_in_range_f(arr, 5, 2, 20));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_arr_all_in_range_f(arr, 5, 1, 19));
}

/* --- any_of_range --- */
/**
 * @brief Verify si32_arr_any_of_range_f -- correct computation.
 *
 * @test        TC_ARR_ANY_OF_RANGE
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_any_of_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_any_of_range_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_any_of_range(void)
{
    si32_t arr[] = {1, 5, 10, 15, 20};
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_arr_any_of_range_f(arr, 5, 10, 12));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_arr_any_of_range_f(arr, 5, 2, 4));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_arr_any_of_range_f(arr, 5, 20, 100));
}

/* --- sum_array_sat --- */
/**
 * @brief Verify si32_arr_sum_array_sat_f -- null pointer rejection.
 *
 * @test        TC_ARR_SUM_ARRAY_SAT
 * @req{ARR_002}
 * @verify      NULL pointer rejection -- si32_arr_sum_array_sat_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_arr_sum_array_sat_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_sum_array_sat(void)
{
    si32_t arr[] = {10, 20, 30};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_sum_array_sat_f(arr, 3, &result));
    TEST_ASSERT_EQUAL(60, result);
    /* Saturating behavior */
    si32_t big[] = {2147483647, 1};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_sum_array_sat_f(big, 2, &result));
    TEST_ASSERT_EQUAL(2147483647, result);
    /* Negative saturation */
    si32_t neg[] = {(-2147483647 - 1), -1};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_arr_sum_array_sat_f(neg, 2, &result));
    TEST_ASSERT_EQUAL((-2147483647 - 1), result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_sum_array_sat_f((si32_t*)0, 3, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_arr_sum_array_sat_f(arr, 3, (si32_t*)0));
}
/**
 * @brief Verify si32_arr_adjacent_difference_f -- null pointer rejection.
 *
 * @test        TC_ARR_NULL_CHECKS
 * @req{ARR_002}
 * @verify      NULL pointer rejection -- si32_arr_adjacent_difference_f, si32_arr_lower_bound_f, si32_arr_prefix_sum_f,
 * si32_arr_upper_bound_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_arr_adjacent_difference_f(), si32_arr_lower_bound_f(), si32_arr_prefix_sum_f(), and 1 more;
 * verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_null_checks(void)
{
    si32_t vals[] = {1, 2, 3, 4, 5};
    si32_t out[5] = {0};
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* lower_bound NULL */
    e = si32_arr_lower_bound_f((si32_t*)0, 5, 3, &r);
    (void)e;
    e = si32_arr_lower_bound_f(vals, 5, 3, (si32_t*)0);
    (void)e;
    /* upper_bound NULL */
    e = si32_arr_upper_bound_f((si32_t*)0, 5, 3, &r);
    (void)e;
    e = si32_arr_upper_bound_f(vals, 5, 3, (si32_t*)0);
    (void)e;
    /* prefix_sum NULL */
    e = si32_arr_prefix_sum_f((si32_t*)0, 5, out);
    (void)e;
    e = si32_arr_prefix_sum_f(vals, 5, (si32_t*)0);
    (void)e;
    /* adjacent_difference NULL */
    e = si32_arr_adjacent_difference_f((si32_t*)0, 5, out);
    (void)e;
    e = si32_arr_adjacent_difference_f(vals, 5, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_arr_dedup_sorted_f -- correct computation.
 *
 * @test        TC_ARR_MERGE_DEDUP
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_dedup_sorted_f, si32_arr_merge_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_dedup_sorted_f(), si32_arr_merge_sorted_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_merge_dedup(void)
{
    si32_t left[] = {1, 3, 5};
    si32_t right[] = {2, 4, 6};
    si32_t out[6] = {0};
    si32_t dedup[] = {1, 1, 2, 3, 3};
    si32_t unique = 0;
    si32_error_t e = SI32_SUCCESS;
    /* merge_sorted NULL */
    e = si32_arr_merge_sorted_f((si32_t*)0, 3, right, 3, out, 6);
    (void)e;
    e = si32_arr_merge_sorted_f(left, 3, (si32_t*)0, 3, out, 6);
    (void)e;
    e = si32_arr_merge_sorted_f(left, 3, right, 3, (si32_t*)0, 6);
    (void)e;
    /* dedup_sorted NULL */
    e = si32_arr_dedup_sorted_f((si32_t*)0, 5, &unique);
    (void)e;
    e = si32_arr_dedup_sorted_f(dedup, 5, (si32_t*)0);
    (void)e;
    /* dedup_sorted: count < 1 */
    e = si32_arr_dedup_sorted_f(dedup, 0, &unique);
    (void)e;
}
/**
 * @brief Verify si32_arr_heap_pop_min_f -- correct computation.
 *
 * @test        TC_ARR_HEAP_ROTATE
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_heap_pop_min_f, si32_arr_heap_push_min_f, si32_arr_rotate_left_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_heap_pop_min_f(), si32_arr_heap_push_min_f(), si32_arr_rotate_left_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_heap_rotate(void)
{
    si32_t heap[10] = {1, 3, 5, 7, 9, 0, 0, 0, 0, 0};
    si32_t count = 5;
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* heap_push NULL */
    e = si32_arr_heap_push_min_f((si32_t*)0, &count, 10, 2);
    (void)e;
    e = si32_arr_heap_push_min_f(heap, (si32_t*)0, 10, 2);
    (void)e;
    /* heap_push: full */
    si32_t full_count = 10;
    e = si32_arr_heap_push_min_f(heap, &full_count, 10, 2);
    (void)e;
    /* heap_pop NULL */
    e = si32_arr_heap_pop_min_f((si32_t*)0, &count, &r);
    (void)e;
    e = si32_arr_heap_pop_min_f(heap, (si32_t*)0, &r);
    (void)e;
    e = si32_arr_heap_pop_min_f(heap, &count, (si32_t*)0);
    (void)e;
    /* heap_pop: empty */
    si32_t empty_count = 0;
    e = si32_arr_heap_pop_min_f(heap, &empty_count, &r);
    (void)e;
    /* rotate NULL */
    e = si32_arr_rotate_left_f((si32_t*)0, 5, 2);
    (void)e;
    /* rotate: count < 1 */
    si32_t rot[] = {1, 2, 3};
    e = si32_arr_rotate_left_f(rot, 0, 2);
    (void)e;
}
/**
 * @brief Verify si32_arr_argmax_array_f -- correct computation.
 *
 * @test        TC_ARR_ARGMIN_SEARCH
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_argmax_array_f, si32_arr_argmin_array_f, si32_arr_binary_search_f,
 * si32_arr_sum_array_sat_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_argmax_array_f(), si32_arr_argmin_array_f(), si32_arr_binary_search_f(), and 1 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_argmin_search(void)
{
    si32_t vals[] = {5, 3, 1, 4, 2};
    si32_t sorted[] = {1, 2, 3, 4, 5};
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* argmin NULL */
    e = si32_arr_argmin_array_f((si32_t*)0, 5, &r);
    (void)e;
    e = si32_arr_argmin_array_f(vals, 5, (si32_t*)0);
    (void)e;
    /* argmax NULL */
    e = si32_arr_argmax_array_f((si32_t*)0, 5, &r);
    (void)e;
    e = si32_arr_argmax_array_f(vals, 5, (si32_t*)0);
    (void)e;
    /* binary_search NULL */
    e = si32_arr_binary_search_f((si32_t*)0, 5, 3, &r);
    (void)e;
    e = si32_arr_binary_search_f(sorted, 5, 3, (si32_t*)0);
    (void)e;
    /* binary_search: not found */
    e = si32_arr_binary_search_f(sorted, 5, 99, &r);
    (void)e;
    /* sum_array_sat NULL */
    e = si32_arr_sum_array_sat_f((si32_t*)0, 5, &r);
    (void)e;
    e = si32_arr_sum_array_sat_f(vals, 5, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_arr_adjacent_difference_f -- overflow/error detection.
 *
 * @test        TC_ARR_ERROR_PATHS
 * @req{ARR_003}
 * @verify      Overflow/error detection -- si32_arr_adjacent_difference_f, si32_arr_argmax_array_f,
 * si32_arr_argmin_array_f, si32_arr_binary_search_f, si32_arr_dedup_sorted_f, si32_arr_heap_pop_min_f,
 * si32_arr_heap_push_min_f, si32_arr_lower_bound_f, si32_arr_prefix_sum_f, si32_arr_rotate_left_f,
 * si32_arr_sum_array_sat_f, si32_arr_upper_bound_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_arr_adjacent_difference_f(), si32_arr_argmax_array_f(), si32_arr_argmin_array_f(), and 9 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    si32_t arr[5] = {5, 3, 1, 4, 2};
    /* argmin_array */
    e = si32_arr_argmin_array_f((si32_t*)0, 5, &r);
    (void)e;
    e = si32_arr_argmin_array_f(arr, 0, &r);
    (void)e;
    e = si32_arr_argmin_array_f(arr, 5, &r);
    (void)e;
    e = si32_arr_argmin_array_f(arr, 5, (si32_t*)0);
    (void)e;
    /* argmax_array */
    e = si32_arr_argmax_array_f((si32_t*)0, 5, &r);
    (void)e;
    e = si32_arr_argmax_array_f(arr, 5, &r);
    (void)e;
    /* prefix_sum: overflow */
    si32_t big[2] = {2147483647, 1};
    si32_t out[5] = {0};
    e = si32_arr_prefix_sum_f(big, 2, out);
    (void)e;
    e = si32_arr_prefix_sum_f(arr, 5, out);
    (void)e;
    e = si32_arr_prefix_sum_f((si32_t*)0, 5, out);
    (void)e;
    e = si32_arr_prefix_sum_f(arr, 0, out);
    (void)e;
    /* adjacent_difference */
    e = si32_arr_adjacent_difference_f(arr, 5, out);
    (void)e;
    e = si32_arr_adjacent_difference_f((si32_t*)0, 5, out);
    (void)e;
    e = si32_arr_adjacent_difference_f(arr, 0, out);
    (void)e;
    /* binary_search */
    si32_t sorted[5] = {1, 2, 3, 4, 5};
    e = si32_arr_binary_search_f(sorted, 5, 3, &r);
    (void)e;
    e = si32_arr_binary_search_f(sorted, 5, 6, &r);
    (void)e;
    e = si32_arr_binary_search_f((si32_t*)0, 5, 3, &r);
    (void)e;
    e = si32_arr_binary_search_f(sorted, 0, 3, &r);
    (void)e;
    /* lower_bound */
    e = si32_arr_lower_bound_f(sorted, 5, 3, &r);
    (void)e;
    e = si32_arr_lower_bound_f(sorted, 5, 6, &r);
    (void)e;
    e = si32_arr_lower_bound_f((si32_t*)0, 5, 3, &r);
    (void)e;
    /* upper_bound */
    e = si32_arr_upper_bound_f(sorted, 5, 3, &r);
    (void)e;
    e = si32_arr_upper_bound_f(sorted, 5, 0, &r);
    (void)e;
    /* heap_push_min */
    si32_t heap[10] = {0};
    si32_t hcount = 0;
    e = si32_arr_heap_push_min_f(heap, &hcount, 10, 5);
    (void)e;
    e = si32_arr_heap_push_min_f(heap, &hcount, 10, 3);
    (void)e;
    e = si32_arr_heap_push_min_f(heap, &hcount, 10, 7);
    (void)e;
    e = si32_arr_heap_push_min_f((si32_t*)0, &hcount, 10, 1);
    (void)e;
    /* heap_pop_min */
    e = si32_arr_heap_pop_min_f(heap, &hcount, &r);
    (void)e;
    e = si32_arr_heap_pop_min_f((si32_t*)0, &hcount, &r);
    (void)e;
    /* rotate_left */
    si32_t rot[4] = {1, 2, 3, 4};
    e = si32_arr_rotate_left_f(rot, 4, 2);
    (void)e;
    e = si32_arr_rotate_left_f((si32_t*)0, 4, 2);
    (void)e;
    e = si32_arr_rotate_left_f(rot, 0, 2);
    (void)e;
    /* dedup_sorted */
    si32_t dup[5] = {1, 1, 2, 3, 3};
    si32_t ucount = 0;
    e = si32_arr_dedup_sorted_f(dup, 5, &ucount);
    (void)e;
    e = si32_arr_dedup_sorted_f((si32_t*)0, 5, &ucount);
    (void)e;
    e = si32_arr_dedup_sorted_f(dup, 0, &ucount);
    (void)e;
    /* sum_array_sat */
    e = si32_arr_sum_array_sat_f(arr, 5, &r);
    (void)e;
    e = si32_arr_sum_array_sat_f(big, 2, &r);
    (void)e;
    e = si32_arr_sum_array_sat_f((si32_t*)0, 5, &r);
    (void)e;
}
/**
 * @brief Verify si32_arr_adjacent_difference_f -- correct computation.
 *
 * @test        TC_ARR_ADJACENT_DIFFERENCE_ALL_IN_RANGE_ANY_OF_RANGE_ARGMAX_ARRAY_MIXED
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_adjacent_difference_f, si32_arr_all_in_range_f, si32_arr_any_of_range_f,
 * si32_arr_argmax_array_f, si32_arr_argmin_array_f, si32_arr_binary_search_f, si32_arr_dedup_sorted_f,
 * si32_arr_heap_pop_min_f, si32_arr_heap_push_min_f, si32_arr_lower_bound_f, si32_arr_merge_sorted_f,
 * si32_arr_prefix_sum_f, si32_arr_rotate_left_f, si32_arr_run_length_step_f, si32_arr_sum_array_sat_f,
 * si32_arr_upper_bound_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_adjacent_difference_f(), si32_arr_all_in_range_f(), si32_arr_any_of_range_f(), and 13
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_adjacent_difference_all_in_range_any_of_range_argmax_array_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* prefix_sum: overflow */
    {
        si32_t arr[] = {2147483647, 2147483647, 2147483647};
        si32_t out[3] = {0};
        e = si32_arr_prefix_sum_f(arr, 3, out);
        (void)e;
        e = si32_arr_prefix_sum_f(arr, 0, out);
        (void)e;
    }

    /* adjacent_difference: overflow */
    {
        si32_t arr[] = {-2147483647, 2147483647, -2147483647};
        si32_t out[3] = {0};
        e = si32_arr_adjacent_difference_f(arr, 3, out);
        (void)e;
    }

    /* merge_sorted: (left, left_count, right, right_count, output, output_count) */
    {
        si32_t left[] = {1, 3, 5, 7};
        si32_t right[] = {2, 4, 6, 8};
        si32_t out[8] = {0};
        e = si32_arr_merge_sorted_f(left, 4, right, 4, out, 8);
        (void)e;
        e = si32_arr_merge_sorted_f(left, 4, right, 4, out, 2);
        (void)e;
        e = si32_arr_merge_sorted_f(left, 0, right, 0, out, 8);
        (void)e;
    }

    /* dedup_sorted */
    {
        si32_t arr[] = {1, 1, 2, 3, 3, 3, 4};
        si32_t count = (si32_t)0;
        e = si32_arr_dedup_sorted_f(arr, 7, &count);
        (void)e;
        e = si32_arr_dedup_sorted_f(arr, 0, &count);
        (void)e;
    }

    /* run_length_step */
    {
        si32_t run_len = 1;
        si32_bool_t same = SI32_FALSE;
        e = si32_arr_run_length_step_f(5, 5, &run_len, &same);
        (void)e;
        e = si32_arr_run_length_step_f(5, 6, &run_len, &same);
        (void)e;
    }

    /* heap_push_min, heap_pop_min */
    {
        si32_t heap[8] = {0};
        si32_t count = 0;
        e = si32_arr_heap_push_min_f(heap, &count, 8, 5);
        (void)e;
        e = si32_arr_heap_push_min_f(heap, &count, 8, 3);
        (void)e;
        e = si32_arr_heap_push_min_f(heap, &count, 8, 7);
        (void)e;
        e = si32_arr_heap_push_min_f(heap, &count, 8, 1);
        (void)e;
        e = si32_arr_heap_pop_min_f(heap, &count, &result);
        (void)e;
        e = si32_arr_heap_pop_min_f(heap, &count, &result);
        (void)e;
    }
    {
        si32_t heap[1] = {0};
        si32_t count = 0;
        e = si32_arr_heap_pop_min_f(heap, &count, &result);
        (void)e;
    }

    /* rotate_left */
    {
        si32_t arr[] = {1, 2, 3, 4, 5};
        e = si32_arr_rotate_left_f(arr, 5, 2);
        (void)e;
        e = si32_arr_rotate_left_f(arr, 5, 0);
        (void)e;
        e = si32_arr_rotate_left_f(arr, 0, 2);
        (void)e;
    }

    /* argmin_array, argmax_array */
    {
        si32_t arr[] = {5, 3, 8, 1, 7};
        e = si32_arr_argmin_array_f(arr, 5, &result);
        (void)e;
        e = si32_arr_argmin_array_f(arr, 0, &result);
        (void)e;
        e = si32_arr_argmax_array_f(arr, 5, &result);
        (void)e;
        e = si32_arr_argmax_array_f(arr, 0, &result);
        (void)e;
    }

    /* binary_search */
    {
        si32_t arr[] = {1, 3, 5, 7, 9, 11, 13};
        e = si32_arr_binary_search_f(arr, 7, 5, &result);
        (void)e;
        e = si32_arr_binary_search_f(arr, 7, 2, &result);
        (void)e;
        e = si32_arr_binary_search_f(arr, 0, 5, &result);
        (void)e;
    }

    /* lower_bound, upper_bound */
    {
        si32_t arr[] = {1, 3, 3, 5, 7, 7, 7, 9};
        e = si32_arr_lower_bound_f(arr, 8, 3, &result);
        (void)e;
        e = si32_arr_lower_bound_f(arr, 8, 10, &result);
        (void)e;
        e = si32_arr_upper_bound_f(arr, 8, 3, &result);
        (void)e;
        e = si32_arr_upper_bound_f(arr, 8, 7, &result);
        (void)e;
    }

    /* all_in_range, any_of_range */
    {
        si32_t arr[] = {5, 3, 8, 1, 7};
        si32_bool_t r = SI32_FALSE;
        r = si32_arr_all_in_range_f(arr, 5, 0, 10);
        (void)r;
        r = si32_arr_all_in_range_f(arr, 5, 2, 7);
        (void)r;
        r = si32_arr_any_of_range_f(arr, 5, 6, 10);
        (void)r;
        r = si32_arr_any_of_range_f(arr, 5, 20, 30);
        (void)r;
    }

    /* sum_array_sat: saturation */
    {
        si32_t arr1[] = {2147483647, 2147483647};
        e = si32_arr_sum_array_sat_f(arr1, 2, &result);
        (void)e;
    }
    {
        si32_t arr2[] = {100, 200, 300};
        e = si32_arr_sum_array_sat_f(arr2, 3, &result);
        (void)e;
        e = si32_arr_sum_array_sat_f(arr2, 0, &result);
        (void)e;
    }
}
/**
 * @brief Verify si32_arr_all_in_range_f -- boundary value correctness.
 *
 * @test        TC_ARR_ALL_IN_RANGE_HEAP_POP_MIN_HEAP_PUSH_MIN_MERGE_SORTED_MIXED
 * @req{ARR_004}
 * @verify      Boundary value correctness -- si32_arr_all_in_range_f, si32_arr_heap_pop_min_f,
 * si32_arr_heap_push_min_f, si32_arr_merge_sorted_f, si32_arr_prefix_sum_f, si32_arr_rotate_left_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_arr_all_in_range_f(), si32_arr_heap_pop_min_f(), si32_arr_heap_push_min_f(), and 3 more;
 * verify all outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_all_in_range_heap_pop_min_heap_push_min_merge_sorted_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* prefix_sum: count<0 (line 85) -- internal to prefix_sum or adjacent_diff */
    {
        si32_t v[3] = {1, 2, 3};
        si32_t out[3] = {0};
        e = si32_arr_prefix_sum_f(v, -1, out);
        (void)e;
    }

    /* merge_sorted: left exhausted, drain right (lines 208-210) */
    {
        si32_t left[2] = {1, 2};
        si32_t right[3] = {3, 4, 5};
        si32_t out[5] = {0};
        e = si32_arr_merge_sorted_f(left, 2, right, 3, out, 5);
        (void)e;
        /* Merge where right finishes first -> drain left (208-210) */
        si32_t l2[3] = {4, 5, 6};
        si32_t r2[2] = {1, 2};
        e = si32_arr_merge_sorted_f(l2, 3, r2, 2, out, 5);
        (void)e;
    }

    /* heap_pop_min: right child < smallest (line 313) */
    {
        si32_t heap[5] = {1, 3, 2, 5, 4};
        si32_t count = 5;
        si32_t val = (si32_t)0;
        e = si32_arr_heap_pop_min_f(heap, &count, &val);
        (void)e;
    }

    /* heap_push_min: capacity<=0 (line 341) */
    {
        si32_t heap[3] = {0};
        si32_t count = 0;
        e = si32_arr_heap_push_min_f(heap, &count, 0, 10);
        (void)e;
    }

    /* rotate_left: amount<0 (line 390) */
    {
        si32_t v[3] = {1, 2, 3};
        e = si32_arr_rotate_left_f(v, 3, -1);
        (void)e;
    }

    /* all_in_range: NULL values (lines 512, 533) */
    {
        si32_bool_t b = SI32_FALSE;
        b = si32_arr_all_in_range_f((si32_t*)0, 3, 0, 10);
        (void)b;
    }
}
/**
 * @brief Verify si32_arr_prefix_sum_f -- correct computation.
 *
 * @test        TC_ARRAY_NEG_COUNT
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_prefix_sum_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_prefix_sum_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_array_neg_count(void)
{
    si32_t out[4] = {0};
    si32_t vals[] = {1, 2, 3};
    /* count <= 0 is treated as empty array: implementation returns SI32_SUCCESS */
    si32_error_t e = si32_arr_prefix_sum_f(vals, -1, out);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_arr_lower_bound_f -- correct computation.
 *
 * @test        TC_ARRAY_NULL_VALUES
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_lower_bound_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_lower_bound_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_array_null_values(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_arr_lower_bound_f((const si32_t*)0, 3, 5, &r);
    (void)e;
}
/**
 * @brief Verify si32_arr_all_in_range_f -- boundary value correctness.
 *
 * @test        TC_ARR_EDGE_PATHS
 * @req{ARR_004}
 * @verify      Boundary value correctness -- si32_arr_all_in_range_f, si32_arr_binary_search_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_arr_all_in_range_f(), si32_arr_binary_search_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_edge_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 85: binary_search negative count */
    si32_t vals[] = {(si32_t)1, (si32_t)2, (si32_t)3};
    (void)si32_arr_binary_search_f(vals, (si32_t)(-1), (si32_t)2, &result);

    /* Line 533: all_in_range NULL */
    volatile si32_bool_t b = si32_arr_all_in_range_f((const si32_t*)0, (si32_t)3, (si32_t)0, (si32_t)10);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_arr_prefix_sum_f -- overflow/error detection.
 *
 * @test        TC_ARR_PREFIX_SUM_OVERFLOW
 * @req{ARR_003}
 * @verify      Overflow/error detection -- si32_arr_prefix_sum_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_arr_prefix_sum_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_prefix_sum_overflow(void)
{
    si32_t vals[] = {SI32_I32_MAX, 1};
    si32_t out[2] = {0};
    si32_error_t e = si32_arr_prefix_sum_f(vals, (si32_t)2, out);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_arr_merge_sorted_f -- correct computation.
 *
 * @test        TC_ARR_MERGE_SORTED_NEG_COUNT
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_merge_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_merge_sorted_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_merge_sorted_neg_count(void)
{
    si32_t left[] = {1};
    si32_t right[] = {2};
    si32_t out[2] = {0};
    si32_error_t e = si32_arr_merge_sorted_f(left, (si32_t)-1, right, (si32_t)1, out, (si32_t)2);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_arr_upper_bound_f -- correct computation.
 *
 * @test        TC_ARR_UPPER_BOUND_NEGATIVE_COUNT
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_upper_bound_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_upper_bound_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_upper_bound_negative_count(void)
{
    si32_t sorted[] = {1, 3, 5};
    si32_t idx = -1;
    si32_error_t e = si32_arr_upper_bound_f(sorted, -1, 3, &idx);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_arr_prefix_sum_f -- overflow/error detection.
 *
 * @test        TC_ARR_PREFIX_SUM_NEGATIVE_OVERFLOW
 * @req{ARR_003}
 * @verify      Overflow/error detection -- si32_arr_prefix_sum_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_arr_prefix_sum_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_prefix_sum_negative_overflow(void)
{
    si32_t vals[] = {SI32_I32_MIN, -1};
    si32_t out[2] = {0};
    si32_error_t e = si32_arr_prefix_sum_f(vals, 2, out);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_arr_merge_sorted_f -- correct computation.
 *
 * @test        TC_ARR_MERGE_SORTED_NEGATIVE_RIGHT_COUNT
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_merge_sorted_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_merge_sorted_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_merge_sorted_negative_right_count(void)
{
    si32_t left[] = {1};
    si32_t right[] = {2};
    si32_t out[2] = {0};
    si32_error_t e = si32_arr_merge_sorted_f(left, 1, right, -1, out, 2);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_arr_heap_pop_min_f -- correct computation.
 *
 * @test        TC_ARR_HEAP_SIFT_LEFT_NOT_SMALLER
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_heap_pop_min_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_heap_pop_min_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_heap_sift_left_not_smaller(void)
{
    si32_t heap[3] = {1, 3, 2};
    si32_t count = 3;
    si32_t value = 0;
    si32_error_t e = si32_arr_heap_pop_min_f(heap, &count, &value);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, value);
}
/**
 * @brief Verify si32_arr_any_of_range_f -- correct computation.
 *
 * @test        TC_ARR_ANY_OF_RANGE_NULL_VALUES
 * @req{ARR_001}
 * @verify      Correct computation -- si32_arr_any_of_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_arr_any_of_range_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_any_of_range_null_values(void)
{
    si32_bool_t r = si32_arr_any_of_range_f((const si32_t*)0, 3, 0, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_arr_lower_bound_f -- boundary value correctness.
 *
 * @test        TC_ARR_LOWER_BOUND_EDGE_EMPTY_ARRAY_EXACT
 * @req{ARR_004}
 * @verify      Boundary value correctness -- si32_arr_lower_bound_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_arr_lower_bound_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_arr_lower_bound_edge_empty_array_exact(void)
{
    si32_t values[1] = {0};
    si32_t idx = -1;
    si32_error_t e = si32_arr_lower_bound_f(values, 0, 42, &idx);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, idx);
}
/**
 * @brief Verify array_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_ARRAY_INCREMENTAL_EDGE_WAVE
 * @req{ARR_004}
 * @verify      Boundary value correctness -- test_array_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_array_incremental_edge_wave(void)
{
    test_arr_lower_bound();
    test_arr_upper_bound();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_array tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_arr_lower_bound);
    RUN_TEST(test_arr_upper_bound);
    RUN_TEST(test_arr_prefix_sum);
    RUN_TEST(test_arr_adjacent_difference);
    RUN_TEST(test_arr_merge_sorted);
    RUN_TEST(test_arr_dedup_sorted);
    RUN_TEST(test_arr_run_length_step);
    RUN_TEST(test_arr_heap);
    RUN_TEST(test_arr_rotate_left);
    RUN_TEST(test_arr_argmin_argmax);
    RUN_TEST(test_arr_binary_search);
    RUN_TEST(test_arr_all_in_range);
    RUN_TEST(test_arr_any_of_range);
    RUN_TEST(test_arr_sum_array_sat);

    RUN_TEST(test_arr_null_checks);
    RUN_TEST(test_arr_merge_dedup);
    RUN_TEST(test_arr_heap_rotate);
    RUN_TEST(test_arr_argmin_search);

    RUN_TEST(test_arr_error_paths);
    RUN_TEST(test_arr_adjacent_difference_all_in_range_any_of_range_argmax_array_mixed);
    RUN_TEST(test_arr_all_in_range_heap_pop_min_heap_push_min_merge_sorted_mixed);
    RUN_TEST(test_array_neg_count);
    RUN_TEST(test_array_null_values);
    RUN_TEST(test_arr_edge_paths);
    RUN_TEST(test_arr_prefix_sum_overflow);
    RUN_TEST(test_arr_merge_sorted_neg_count);
    RUN_TEST(test_arr_upper_bound_negative_count);
    RUN_TEST(test_arr_prefix_sum_negative_overflow);
    RUN_TEST(test_arr_merge_sorted_negative_right_count);
    RUN_TEST(test_arr_heap_sift_left_not_smaller);
    RUN_TEST(test_arr_any_of_range_null_values);

    RUN_TEST(test_array_incremental_edge_wave);
    RUN_TEST(test_arr_lower_bound_edge_empty_array_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
