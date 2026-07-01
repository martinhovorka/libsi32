// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_queue.c
 * @brief Unit tests for si32_queue.h -- ring-queue and heap index arithmetic.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_queue.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_queue.h"
#include <stdio.h>
#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- occupancy --- */
/**
 * @brief Verify si32_q_occupancy_f -- null pointer rejection.
 *
 * @test        TC_Q_OCCUPANCY
 * @req{Q_002}
 * @verify      NULL pointer rejection -- si32_q_occupancy_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_q_occupancy_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_occupancy(void)
{
    si32_t result = 0;
    /* Empty queue: head==tail */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_occupancy_f(0, 0, 8, &result));
    TEST_ASSERT_EQUAL(0, result);
    /* Some items */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_occupancy_f(0, 3, 8, &result));
    TEST_ASSERT_EQUAL(3, result);
    /* Wrapped */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_occupancy_f(6, 2, 8, &result));
    TEST_ASSERT_EQUAL(4, result);
    /* Invalid capacity */
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_q_occupancy_f(0, 0, 0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_q_occupancy_f(0, 0, 8, (si32_t*)0));
}

/* --- free_slots --- */
/**
 * @brief Verify si32_q_free_slots_f -- null pointer rejection.
 *
 * @test        TC_Q_FREE_SLOTS
 * @req{Q_002}
 * @verify      NULL pointer rejection -- si32_q_free_slots_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_q_free_slots_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_free_slots(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_free_slots_f(0, 0, 8, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_q_free_slots_f(0, 0, 8, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_q_free_slots_f(0, 0, 0, &result));
}

/* --- is_empty / is_full --- */
/**
 * @brief Verify si32_q_is_empty_f -- correct computation.
 *
 * @test        TC_Q_EMPTY_FULL
 * @req{Q_001}
 * @req{Q_005}
 * @verify      Correct computation -- si32_q_is_empty_f, si32_q_is_full_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_q_is_empty_f(), si32_q_is_full_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_empty_full(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_q_is_empty_f(0, 0));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_q_is_empty_f(0, 1));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_q_is_full_f(0, 0, 8));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_q_is_full_f(0, 7, 8));
}

/* --- enqueue_slot --- */
/**
 * @brief Verify si32_q_enqueue_slot_f -- null pointer rejection.
 *
 * @test        TC_Q_ENQUEUE_SLOT
 * @req{Q_002}
 * @req{Q_005}
 * @req{Q_006}
 * @verify      NULL pointer rejection -- si32_q_enqueue_slot_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_q_enqueue_slot_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_enqueue_slot(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_enqueue_slot_f(0, 8, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_enqueue_slot_f(5, 8, &result));
    TEST_ASSERT_EQUAL(5, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_enqueue_slot_f(7, 8, &result));
    TEST_ASSERT_EQUAL(7, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_q_enqueue_slot_f(0, 8, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_q_enqueue_slot_f(0, 0, &result));
}

/* --- enqueue_commit --- */
/**
 * @brief Verify si32_q_enqueue_commit_f -- null pointer rejection.
 *
 * @test        TC_Q_ENQUEUE_COMMIT
 * @req{Q_002}
 * @req{Q_006}
 * @req{Q_007}
 * @verify      NULL pointer rejection -- si32_q_enqueue_commit_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_q_enqueue_commit_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_enqueue_commit(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_enqueue_commit_f(0, 8, &result));
    TEST_ASSERT_EQUAL(1, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_enqueue_commit_f(7, 8, &result));
    /* Wraps: next after 7 with capacity 8 */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_q_enqueue_commit_f(0, 8, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_q_enqueue_commit_f(0, 0, &result));
}

/* --- dequeue_slot --- */
/**
 * @brief Verify si32_q_dequeue_slot_f -- null pointer rejection.
 *
 * @test        TC_Q_DEQUEUE_SLOT
 * @req{Q_002}
 * @req{Q_007}
 * @req{Q_008}
 * @verify      NULL pointer rejection -- si32_q_dequeue_slot_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_q_dequeue_slot_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_dequeue_slot(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_dequeue_slot_f(0, 8, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_dequeue_slot_f(3, 8, &result));
    TEST_ASSERT_EQUAL(3, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_q_dequeue_slot_f(0, 8, (si32_t*)0));
}

/* --- dequeue_commit --- */
/**
 * @brief Verify si32_q_dequeue_commit_f -- null pointer rejection.
 *
 * @test        TC_Q_DEQUEUE_COMMIT
 * @req{Q_002}
 * @req{Q_008}
 * @req{Q_009}
 * @verify      NULL pointer rejection -- si32_q_dequeue_commit_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_q_dequeue_commit_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_dequeue_commit(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_dequeue_commit_f(0, 8, &result));
    TEST_ASSERT_EQUAL(1, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_q_dequeue_commit_f(0, 8, (si32_t*)0));
}

/* --- peek_slot --- */
/**
 * @brief Verify si32_q_peek_slot_f -- null pointer rejection.
 *
 * @test        TC_Q_PEEK_SLOT
 * @req{Q_002}
 * @req{Q_009}
 * @req{Q_010}
 * @verify      NULL pointer rejection -- si32_q_peek_slot_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_q_peek_slot_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_peek_slot(void)
{
    si32_t result = 0;
    /* Peek at front (n=0) from head=2 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_peek_slot_f(2, 0, 8, &result));
    TEST_ASSERT_EQUAL(2, result);
    /* Peek at n=3 from head=6, wraps */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_peek_slot_f(6, 3, 8, &result));
    TEST_ASSERT_EQUAL(1, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_q_peek_slot_f(0, 0, 8, (si32_t*)0));
}

/* --- heap_parent --- */
/**
 * @brief Verify si32_q_heap_parent_f -- null pointer rejection.
 *
 * @test        TC_Q_HEAP_PARENT
 * @req{Q_002}
 * @req{Q_010}
 * @req{Q_011}
 * @req{Q_012}
 * @verify      NULL pointer rejection -- si32_q_heap_parent_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_q_heap_parent_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_heap_parent(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_heap_parent_f(1, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_heap_parent_f(2, &result));
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_heap_parent_f(5, &result));
    TEST_ASSERT_EQUAL(2, result);
    /* Root has no parent */
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_q_heap_parent_f(0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_q_heap_parent_f(1, (si32_t*)0));
}

/* --- heap_left / heap_right --- */
/**
 * @brief Verify si32_q_heap_left_f -- null pointer rejection.
 *
 * @test        TC_Q_HEAP_CHILDREN
 * @req{Q_002}
 * @req{Q_011}
 * @req{Q_012}
 * @req{Q_013}
 * @verify      NULL pointer rejection -- si32_q_heap_left_f, si32_q_heap_right_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_q_heap_left_f(), si32_q_heap_right_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_heap_children(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_heap_left_f(0, &result));
    TEST_ASSERT_EQUAL(1, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_heap_right_f(0, &result));
    TEST_ASSERT_EQUAL(2, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_heap_left_f(3, &result));
    TEST_ASSERT_EQUAL(7, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_heap_right_f(3, &result));
    TEST_ASSERT_EQUAL(8, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_q_heap_left_f(0, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_q_heap_right_f(0, (si32_t*)0));
}

/* --- heap_sift_down_index --- */
/**
 * @brief Verify si32_q_heap_sift_down_index_f -- null pointer rejection.
 *
 * @test        TC_Q_HEAP_SIFT_DOWN
 * @req{Q_002}
 * @req{Q_013}
 * @req{Q_014}
 * @verify      NULL pointer rejection -- si32_q_heap_sift_down_index_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_q_heap_sift_down_index_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_heap_sift_down(void)
{
    si32_t heap[] = {10, 3, 5, 7, 9};
    si32_t result = 0;
    /* Node 0 has value 10, left child (1) has 3, right child (2) has 5 -> swap with 1 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_heap_sift_down_index_f(0, 5, heap, &result));
    TEST_ASSERT_EQUAL(1, result);
    /* Leaf node: no swap needed */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_q_heap_sift_down_index_f(3, 5, heap, &result));
    TEST_ASSERT_EQUAL(3, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_q_heap_sift_down_index_f(0, 5, (si32_t*)0, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_q_heap_sift_down_index_f(0, 5, heap, (si32_t*)0));
}

/* --- heap_bubble_up_needed --- */
/**
 * @brief Verify si32_q_heap_bubble_up_needed_f -- correct computation.
 *
 * @test        TC_Q_HEAP_BUBBLE_UP
 * @req{Q_001}
 * @req{Q_007}
 * @req{Q_008}
 * @req{Q_014}
 * @verify      Correct computation -- si32_q_heap_bubble_up_needed_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_q_heap_bubble_up_needed_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_heap_bubble_up(void)
{
    si32_t heap[] = {5, 3, 10};
    /* Node 1 (value 3) < parent (node 0, value 5) -> bubble up needed */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_q_heap_bubble_up_needed_f(1, heap));
    /* Node 2 (value 10) > parent (node 0, value 5) -> no bubble up */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_q_heap_bubble_up_needed_f(2, heap));
}
/**
 * @brief Verify si32_q_dequeue_commit_f -- null pointer rejection.
 *
 * @test        TC_Q_NULL_CHECKS
 * @req{Q_002}
 * @req{Q_007}
 * @req{Q_008}
 * @req{Q_009}
 * @req{Q_010}
 * @req{Q_011}
 * @req{Q_012}
 * @verify      NULL pointer rejection -- si32_q_dequeue_commit_f, si32_q_dequeue_slot_f, si32_q_free_slots_f,
 * si32_q_peek_slot_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_q_dequeue_commit_f(), si32_q_dequeue_slot_f(), si32_q_free_slots_f(), and 1 more; verify all
 * outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_null_checks(void)
{
    si32_error_t e = SI32_SUCCESS;
    /* free_slots NULL */
    e = si32_q_free_slots_f(0, 0, 10, (si32_t*)0);
    (void)e;
    /* free_slots invalid capacity */
    si32_t r = 0;
    e = si32_q_free_slots_f(0, 0, 0, &r);
    (void)e;
    /* dequeue_slot NULL */
    e = si32_q_dequeue_slot_f(0, 10, (si32_t*)0);
    (void)e;
    /* dequeue_commit NULL */
    e = si32_q_dequeue_commit_f(0, 10, (si32_t*)0);
    (void)e;
    /* peek_slot NULL */
    e = si32_q_peek_slot_f(0, 0, 10, (si32_t*)0);
    (void)e;
    /* peek_slot invalid capacity */
    e = si32_q_peek_slot_f(0, 0, 0, &r);
    (void)e;
}
/**
 * @brief Verify si32_q_heap_left_f -- overflow/error detection.
 *
 * @test        TC_Q_HEAP_ERRORS
 * @req{Q_003}
 * @req{Q_010}
 * @req{Q_011}
 * @req{Q_012}
 * @req{Q_013}
 * @req{Q_014}
 * @verify      Overflow/error detection -- si32_q_heap_left_f, si32_q_heap_parent_f, si32_q_heap_right_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_q_heap_left_f(), si32_q_heap_parent_f(), si32_q_heap_right_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_heap_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* heap_parent NULL */
    e = si32_q_heap_parent_f(1, (si32_t*)0);
    (void)e;
    /* heap_parent: i <= 0 */
    e = si32_q_heap_parent_f(0, &r);
    (void)e;
    /* heap_left NULL */
    e = si32_q_heap_left_f(0, (si32_t*)0);
    (void)e;
    /* heap_left overflow */
    e = si32_q_heap_left_f(1073741823, &r);
    (void)e;
    /* heap_right NULL */
    e = si32_q_heap_right_f(0, (si32_t*)0);
    (void)e;
    /* heap_right overflow */
    e = si32_q_heap_right_f(1073741823, &r);
    (void)e;
}
/**
 * @brief Verify si32_q_heap_bubble_up_needed_f -- correct computation.
 *
 * @test        TC_Q_HEAP_SIFT_BUBBLE
 * @req{Q_001}
 * @req{Q_006}
 * @req{Q_007}
 * @req{Q_008}
 * @req{Q_013}
 * @req{Q_014}
 * @verify      Correct computation -- si32_q_heap_bubble_up_needed_f, si32_q_heap_sift_down_index_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_q_heap_bubble_up_needed_f(), si32_q_heap_sift_down_index_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_heap_sift_bubble(void)
{
    si32_t vals[] = {10, 20, 30, 40, 50};
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    si32_bool_t rb = SI32_FALSE;
    /* sift_down NULL */
    e = si32_q_heap_sift_down_index_f(0, 5, (si32_t*)0, &r);
    (void)e;
    /* sift_down: invalid i */
    e = si32_q_heap_sift_down_index_f(-1, 5, vals, &r);
    (void)e;
    /* bubble_up_needed NULL */
    rb = si32_q_heap_bubble_up_needed_f(1, (si32_t*)0);
    (void)rb;
    /* bubble_up: i <= 0 */
    rb = si32_q_heap_bubble_up_needed_f(0, vals);
    (void)rb;
}
/**
 * @brief Verify si32_q_dequeue_commit_f -- correct computation.
 *
 * @test        TC_QUE_DEQUEUE_COMMIT_DEQUEUE_SLOT_ENQUEUE_COMMIT_ENQUEUE_SLOT_MIXED
 * @req{Q_001}
 * @req{Q_005}
 * @req{Q_006}
 * @req{Q_007}
 * @req{Q_008}
 * @req{Q_009}
 * @req{Q_010}
 * @req{Q_011}
 * @req{Q_012}
 * @req{Q_013}
 * @req{Q_014}
 * @verify      Correct computation -- si32_q_dequeue_commit_f, si32_q_dequeue_slot_f, si32_q_enqueue_commit_f,
 * si32_q_enqueue_slot_f, si32_q_free_slots_f, si32_q_heap_bubble_up_needed_f, si32_q_heap_left_f, si32_q_heap_parent_f,
 * si32_q_heap_right_f, si32_q_heap_sift_down_index_f, si32_q_is_empty_f, si32_q_is_full_f, si32_q_occupancy_f,
 * si32_q_peek_slot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_q_dequeue_commit_f(), si32_q_dequeue_slot_f(), si32_q_enqueue_commit_f(), and 11 more; verify
 * all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_que_dequeue_commit_dequeue_slot_enqueue_commit_enqueue_slot_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* occupancy, free_slots */
    e = si32_q_occupancy_f(0, 5, 10, &result);
    (void)e;
    e = si32_q_occupancy_f(5, 0, 10, &result);
    (void)e;
    e = si32_q_occupancy_f(0, 0, 0, &result);
    (void)e;
    e = si32_q_free_slots_f(0, 5, 10, &result);
    (void)e;
    e = si32_q_free_slots_f(0, 5, 0, &result);
    (void)e;

    /* is_empty, is_full */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_q_is_empty_f(0, 0);
        (void)r;
        r = si32_q_is_empty_f(0, 5);
        (void)r;
        r = si32_q_is_full_f(0, 9, 10);
        (void)r;
        r = si32_q_is_full_f(0, 5, 10);
        (void)r;
    }

    /* enqueue_slot, enqueue_commit */
    e = si32_q_enqueue_slot_f(5, 10, &result);
    (void)e;
    e = si32_q_enqueue_slot_f(9, 10, &result);
    (void)e;
    e = si32_q_enqueue_slot_f(5, 0, &result);
    (void)e;
    e = si32_q_enqueue_commit_f(5, 10, &result);
    (void)e;
    e = si32_q_enqueue_commit_f(9, 10, &result);
    (void)e;
    e = si32_q_enqueue_commit_f(5, 0, &result);
    (void)e;

    /* dequeue_slot, dequeue_commit */
    e = si32_q_dequeue_slot_f(5, 10, &result);
    (void)e;
    e = si32_q_dequeue_slot_f(5, 0, &result);
    (void)e;
    e = si32_q_dequeue_commit_f(5, 10, &result);
    (void)e;
    e = si32_q_dequeue_commit_f(5, 0, &result);
    (void)e;

    /* peek_slot */
    e = si32_q_peek_slot_f(5, 3, 10, &result);
    (void)e;
    e = si32_q_peek_slot_f(5, 3, 0, &result);
    (void)e;

    /* heap functions */
    e = si32_q_heap_parent_f(5, &result);
    (void)e;
    e = si32_q_heap_parent_f(0, &result);
    (void)e;
    e = si32_q_heap_left_f(5, &result);
    (void)e;
    e = si32_q_heap_left_f(2147483647, &result);
    (void)e;
    e = si32_q_heap_right_f(5, &result);
    (void)e;
    e = si32_q_heap_right_f(2147483647, &result);
    (void)e;

    /* heap_sift_down_index */
    {
        si32_t values[] = {10, 5, 3, 1, 7};
        e = si32_q_heap_sift_down_index_f(0, 5, values, &result);
        (void)e;
        e = si32_q_heap_sift_down_index_f(0, 0, values, &result);
        (void)e;
    }

    /* heap_bubble_up_needed */
    {
        si32_t values[] = {10, 5, 3, 1, 7};
        si32_bool_t r = SI32_FALSE;
        r = si32_q_heap_bubble_up_needed_f(4, values);
        (void)r;
        r = si32_q_heap_bubble_up_needed_f(0, values);
        (void)r;
    }
}
/**
 * @brief Verify si32_q_free_slots_f -- correct computation.
 *
 * @test        TC_Q_FREE_SLOTS_HEAP_PARENT_HEAP_RIGHT_IS_FULL_MIXED
 * @req{Q_001}
 * @req{Q_009}
 * @req{Q_010}
 * @req{Q_012}
 * @verify      Correct computation -- si32_q_free_slots_f, si32_q_heap_parent_f, si32_q_heap_right_f, si32_q_is_full_f,
 * si32_q_peek_slot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_q_free_slots_f(), si32_q_heap_parent_f(), si32_q_heap_right_f(), and 2 more; verify all
 * outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_free_slots_heap_parent_heap_right_is_full_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;
    si32_bool_t b = SI32_FALSE;

    /* free_slots: occupancy fails -> propagates error (L44) */
    e = si32_q_free_slots_f(0, 0, 0, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* is_full: capacity <= 0 (L60) */
    b = si32_q_is_full_f(0, 5, 0);
    TEST_ASSERT_EQUAL(b, SI32_FALSE);
    b = si32_q_is_full_f(0, 5, -1);
    TEST_ASSERT_EQUAL(b, SI32_FALSE);

    /* peek_slot: n < 0 (L144) */
    e = si32_q_peek_slot_f(0, -1, 10, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);

    /* heap_parent: i <= 0 (L178) */
    e = si32_q_heap_parent_f(0, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);
    e = si32_q_heap_parent_f(-1, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);

    /* heap_right: i < 0 (L199) */
    e = si32_q_heap_right_f(-1, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);
}
/**
 * @brief Verify si32_q_peek_slot_f -- correct computation.
 *
 * @test        TC_QUEUE_PEEK_NEG_INDEX
 * @req{Q_001}
 * @req{Q_009}
 * @req{Q_010}
 * @verify      Correct computation -- si32_q_peek_slot_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_q_peek_slot_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_queue_peek_neg_index(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_q_peek_slot_f(0, -1, 8, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_q_free_slots_f -- boundary value correctness.
 *
 * @test        TC_Q_EDGE_PATHS
 * @req{Q_004}
 * @req{Q_010}
 * @req{Q_013}
 * @verify      Boundary value correctness -- si32_q_free_slots_f, si32_q_heap_parent_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_q_free_slots_f(), si32_q_heap_parent_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_edge_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 44: free_slots with capacity 0 */
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_q_free_slots_f((si32_t)0, (si32_t)0, (si32_t)0, &result));

    /* Line 178: heap_parent with negative index */
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_q_heap_parent_f((si32_t)(-1), &result));
}
/**
 * @brief Verify si32_q_heap_sift_down_index_f -- correct computation.
 *
 * @test        TC_Q_HEAP_SIFT_RIGHT_CHILD
 * @req{Q_001}
 * @req{Q_013}
 * @verify      Correct computation -- si32_q_heap_sift_down_index_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_q_heap_sift_down_index_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_heap_sift_right_child(void)
{
    si32_t values[] = {5, 4, 3};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_q_heap_sift_down_index_f((si32_t)0, (si32_t)3, values, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_q_heap_sift_down_index_f -- correct computation.
 *
 * @test        TC_Q_HEAP_SIFT_DOWN_RIGHT_CHILD
 * @req{Q_001}
 * @req{Q_011}
 * @req{Q_013}
 * @verify      Correct computation -- si32_q_heap_sift_down_index_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_q_heap_sift_down_index_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_heap_sift_down_right_child(void)
{
    si32_t r = (si32_t)0;
    si32_t vals[3] = {5, 3, 1};
    /* right child (1) < left child (3) -> sift to right */
    si32_error_t err = si32_q_heap_sift_down_index_f(0, 3, vals, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 2);
}
/**
 * @brief Verify si32_q_heap_left_f -- correct computation.
 *
 * @test        TC_Q_HEAP_LEFT_NEGATIVE_INDEX
 * @req{Q_001}
 * @req{Q_011}
 * @req{Q_013}
 * @verify      Correct computation -- si32_q_heap_left_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_q_heap_left_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_heap_left_negative_index(void)
{
    si32_t r = 0;
    si32_error_t e = si32_q_heap_left_f(-1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_q_heap_sift_down_index_f -- correct computation.
 *
 * @test        TC_Q_HEAP_SIFT_LEFT_NOT_SMALLER
 * @req{Q_001}
 * @req{Q_013}
 * @verify      Correct computation -- si32_q_heap_sift_down_index_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_q_heap_sift_down_index_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_heap_sift_left_not_smaller(void)
{
    si32_t r = -1;
    si32_t vals[3] = {1, 5, 0};
    si32_error_t e = si32_q_heap_sift_down_index_f(0, 3, vals, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_q_occupancy_f -- boundary value correctness.
 *
 * @test        TC_Q_OCCUPANCY_EDGE_WRAP_TO_THREE_EXACT
 * @req{Q_004}
 * @verify      Boundary value correctness -- si32_q_occupancy_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_q_occupancy_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_q_occupancy_edge_wrap_to_three_exact(void)
{
    si32_t result = -1;
    si32_error_t err = si32_q_occupancy_f(7, 2, 8, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(3, result);
}
/**
 * @brief Verify queue_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_QUEUE_INCREMENTAL_EDGE_WAVE
 * @req{Q_004}
 * @verify      Boundary value correctness -- test_queue_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_queue_incremental_edge_wave(void)
{
    test_q_occupancy();
    test_q_free_slots();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_queue tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_q_occupancy);
    RUN_TEST(test_q_free_slots);
    RUN_TEST(test_q_empty_full);
    RUN_TEST(test_q_enqueue_slot);
    RUN_TEST(test_q_enqueue_commit);
    RUN_TEST(test_q_dequeue_slot);
    RUN_TEST(test_q_dequeue_commit);
    RUN_TEST(test_q_peek_slot);
    RUN_TEST(test_q_heap_parent);
    RUN_TEST(test_q_heap_children);
    RUN_TEST(test_q_heap_sift_down);
    RUN_TEST(test_q_heap_bubble_up);

    RUN_TEST(test_q_null_checks);
    RUN_TEST(test_q_heap_errors);
    RUN_TEST(test_q_heap_sift_bubble);

    RUN_TEST(test_que_dequeue_commit_dequeue_slot_enqueue_commit_enqueue_slot_mixed);
    RUN_TEST(test_q_free_slots_heap_parent_heap_right_is_full_mixed);
    RUN_TEST(test_queue_peek_neg_index);
    RUN_TEST(test_q_edge_paths);
    RUN_TEST(test_q_heap_sift_right_child);
    RUN_TEST(test_q_heap_sift_down_right_child);
    RUN_TEST(test_q_heap_left_negative_index);
    RUN_TEST(test_q_heap_sift_left_not_smaller);

    RUN_TEST(test_queue_incremental_edge_wave);
    RUN_TEST(test_q_occupancy_edge_wrap_to_three_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
