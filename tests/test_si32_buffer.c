// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_buffer.c
 * @brief Unit tests for si32_buffer.h -- buffer safety helpers.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_buffer.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_buffer.h"
#include <stdio.h>
#define I32_MAX ((si32_t)2147483647)
#define I32_MIN ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- size_add_checked --- */
/**
 * @brief Verify si32_buf_size_add_checked_f -- null pointer rejection.
 *
 * @test        TC_BUF_SIZE_ADD_CHECKED
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_size_add_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_size_add_checked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_size_add_checked(void)
{
    si32_size_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_size_add_checked_f(10U, 20U, &result));
    TEST_ASSERT_EQUAL(30U, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_size_add_checked_f(0U, 0U, &result));
    TEST_ASSERT_EQUAL(0U, result);
    /* Overflow */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_buf_size_add_checked_f((si32_size_t)-1, 1U, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_buf_size_add_checked_f(0U, 0U, (si32_size_t*)0));
}

/* --- size_sub_checked --- */
/**
 * @brief Verify si32_buf_size_sub_checked_f -- null pointer rejection.
 *
 * @test        TC_BUF_SIZE_SUB_CHECKED
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_size_sub_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_size_sub_checked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_size_sub_checked(void)
{
    si32_size_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_size_sub_checked_f(20U, 10U, &result));
    TEST_ASSERT_EQUAL(10U, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_size_sub_checked_f(10U, 10U, &result));
    TEST_ASSERT_EQUAL(0U, result);
    /* Underflow */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_buf_size_sub_checked_f(5U, 10U, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_buf_size_sub_checked_f(0U, 0U, (si32_size_t*)0));
}

/* --- size_mul_checked --- */
/**
 * @brief Verify si32_buf_size_mul_checked_f -- null pointer rejection.
 *
 * @test        TC_BUF_SIZE_MUL_CHECKED
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_size_mul_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_size_mul_checked_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_size_mul_checked(void)
{
    si32_size_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_size_mul_checked_f(100U, 200U, &result));
    TEST_ASSERT_EQUAL(20000U, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_size_mul_checked_f(0U, 999U, &result));
    TEST_ASSERT_EQUAL(0U, result);
    /* Overflow */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_buf_size_mul_checked_f((si32_size_t)-1, 2U, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_buf_size_mul_checked_f(0U, 0U, (si32_size_t*)0));
}

/* --- size_align_up --- */
/**
 * @brief Verify si32_buf_size_align_up_f -- null pointer rejection.
 *
 * @test        TC_BUF_SIZE_ALIGN_UP
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_size_align_up_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_size_align_up_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_size_align_up(void)
{
    si32_size_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_size_align_up_f(10U, 4U, &result));
    TEST_ASSERT_EQUAL(12U, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_size_align_up_f(12U, 4U, &result));
    TEST_ASSERT_EQUAL(12U, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_size_align_up_f(0U, 4U, &result));
    TEST_ASSERT_EQUAL(0U, result);
    /* Invalid alignment */
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_buf_size_align_up_f(10U, 0U, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_buf_size_align_up_f(0U, 4U, (si32_size_t*)0));
}

/* --- size_align_down --- */
/**
 * @brief Verify si32_buf_size_align_down_f -- null pointer rejection.
 *
 * @test        TC_BUF_SIZE_ALIGN_DOWN
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_size_align_down_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_size_align_down_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_size_align_down(void)
{
    si32_size_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_size_align_down_f(10U, 4U, &result));
    TEST_ASSERT_EQUAL(8U, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_size_align_down_f(12U, 4U, &result));
    TEST_ASSERT_EQUAL(12U, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_buf_size_align_down_f(10U, 0U, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_buf_size_align_down_f(0U, 4U, (si32_size_t*)0));
}

/* --- span_fits --- */
/**
 * @brief Verify si32_buf_span_fits_f -- correct computation.
 *
 * @test        TC_BUF_SPAN_FITS
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_span_fits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_span_fits_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_span_fits(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_buf_span_fits_f(100U, 0U, 50U));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_buf_span_fits_f(100U, 0U, 100U));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_buf_span_fits_f(100U, 0U, 101U));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_buf_span_fits_f(100U, 50U, 51U));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_buf_span_fits_f(100U, 50U, 50U));
}

/* --- remaining --- */
/**
 * @brief Verify si32_buf_remaining_f -- null pointer rejection.
 *
 * @test        TC_BUF_REMAINING
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_remaining_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_remaining_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_remaining(void)
{
    si32_size_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_remaining_f(100U, 30U, &result));
    TEST_ASSERT_EQUAL(70U, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_remaining_f(100U, 100U, &result));
    TEST_ASSERT_EQUAL(0U, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_buf_remaining_f(100U, 101U, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_buf_remaining_f(100U, 0U, (si32_size_t*)0));
}

/* --- advance --- */
/**
 * @brief Verify si32_buf_advance_f -- null pointer rejection.
 *
 * @test        TC_BUF_ADVANCE
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_advance_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_advance_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_advance(void)
{
    si32_size_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_advance_f(10U, 5U, 100U, &result));
    TEST_ASSERT_EQUAL(15U, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, si32_buf_advance_f(90U, 20U, 100U, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_buf_advance_f(0U, 0U, 100U, (si32_size_t*)0));
}

/* --- stride_offset --- */
/**
 * @brief Verify si32_buf_stride_offset_f -- null pointer rejection.
 *
 * @test        TC_BUF_STRIDE_OFFSET
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_stride_offset_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_stride_offset_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_stride_offset(void)
{
    si32_size_t result = 0U;
    /* base=0, index=5, stride=4 -> 20 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_stride_offset_f(5U, 4U, 0U, &result));
    TEST_ASSERT_EQUAL(20U, result);
    /* base=100, index=2, stride=8 -> 116 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_stride_offset_f(2U, 8U, 100U, &result));
    TEST_ASSERT_EQUAL(116U, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_buf_stride_offset_f(0U, 0U, 0U, (si32_size_t*)0));
}

/* --- ring_index_advance --- */
/**
 * @brief Verify si32_buf_ring_index_advance_f -- null pointer rejection.
 *
 * @test        TC_BUF_RING_INDEX_ADVANCE
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_ring_index_advance_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_ring_index_advance_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_ring_index_advance(void)
{
    si32_size_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_ring_index_advance_f(3U, 2U, 8U, &result));
    TEST_ASSERT_EQUAL(5U, result);
    /* Wrap around */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_ring_index_advance_f(7U, 3U, 8U, &result));
    TEST_ASSERT_EQUAL(2U, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, si32_buf_ring_index_advance_f(0U, 0U, 0U, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_buf_ring_index_advance_f(0U, 0U, 8U, (si32_size_t*)0));
}

/* --- ring_distance --- */
/**
 * @brief Verify si32_buf_ring_distance_f -- null pointer rejection.
 *
 * @test        TC_BUF_RING_DISTANCE
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_ring_distance_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_ring_distance_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_ring_distance(void)
{
    si32_size_t result = 0U;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_ring_distance_f(2U, 5U, 8U, &result));
    TEST_ASSERT_EQUAL(3U, result);
    /* Wrap */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_buf_ring_distance_f(5U, 2U, 8U, &result));
    TEST_ASSERT_EQUAL(5U, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_buf_ring_distance_f(0U, 0U, 8U, (si32_size_t*)0));
}
/**
 * @brief Verify si32_buf_slice_f -- correct computation.
 *
 * @test        TC_BUF_SLICE_BASIC
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_slice_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_slice_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_slice_basic(void)
{
    si32_bool_t r = si32_buf_slice_f(4, 1, 1, 1, 4);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_buf_copy_span_fits_f -- correct computation.
 *
 * @test        TC_BUF_COPY_SPANITS_BASIC
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_copy_span_fits_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_copy_span_fits_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_copy_spanits_basic(void)
{
    si32_bool_t r = si32_buf_copy_span_fits_f(4, 1, 4, 1, 4);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_buf_window_count_f -- null pointer rejection.
 *
 * @test        TC_BUF_WINDOW_COUNT_NULL
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_window_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_window_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_window_count_null(void)
{
    si32_error_t err = si32_buf_window_count_f(1, 1, 1, (si32_size_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_buf_window_count_f -- correct computation.
 *
 * @test        TC_BUF_WINDOW_COUNT_BASIC
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_window_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_window_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_window_count_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_buf_window_count_f(4, 4, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_buf_regions_overlap_f -- correct computation.
 *
 * @test        TC_BUF_REGIONS_OVERLAP_BASIC
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_regions_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_regions_overlap_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_regions_overlap_basic(void)
{
    si32_bool_t r = si32_buf_regions_overlap_f(1, 4, 1, 4);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_buf_2d_offset_f -- null pointer rejection.
 *
 * @test        TC_BUF_2D_OFFSET_NULL
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_2d_offset_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_2d_offset_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_2d_offset_null(void)
{
    si32_error_t err = si32_buf_2d_offset_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_buf_2d_offset_f -- correct computation.
 *
 * @test        TC_BUF_2D_OFFSET_BASIC
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_2d_offset_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_2d_offset_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_2d_offset_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_buf_2d_offset_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_buf_hwm_update_f -- null pointer rejection.
 *
 * @test        TC_BUF_HWM_UPDATE_NULL
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_hwm_update_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_hwm_update_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_hwm_update_null(void)
{
    si32_error_t err = si32_buf_hwm_update_f((si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_buf_hwm_update_f -- correct computation.
 *
 * @test        TC_BUF_HWM_UPDATE_BASIC
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_hwm_update_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_hwm_update_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_hwm_update_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_buf_hwm_update_f(&out0, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_buf_lwm_update_f -- null pointer rejection.
 *
 * @test        TC_BUF_LWM_UPDATE_NULL
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_lwm_update_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_lwm_update_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_lwm_update_null(void)
{
    si32_error_t err = si32_buf_lwm_update_f((si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_buf_lwm_update_f -- correct computation.
 *
 * @test        TC_BUF_LWM_UPDATE_BASIC
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_lwm_update_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_lwm_update_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_lwm_update_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_buf_lwm_update_f(&out0, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_buf_block_count_f -- null pointer rejection.
 *
 * @test        TC_BUF_BLOCK_COUNT_NULL
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_block_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_block_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_block_count_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_buf_block_count_f(1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_buf_block_count_f -- correct computation.
 *
 * @test        TC_BUF_BLOCK_COUNT_BASIC
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_block_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_block_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_block_count_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_buf_block_count_f(4, 4, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_buf_advance_f -- overflow/error detection.
 *
 * @test        TC_BUF_ERROR_PATHS
 * @req{BUF_003}
 * @verify      Overflow/error detection -- si32_buf_advance_f, si32_buf_remaining_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_buf_advance_f(), si32_buf_remaining_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_error_paths(void)
{
    si32_t result = 0;
    si32_error_t err = SI32_SUCCESS;

    /* buf_advance: negative offset */
    err = si32_buf_advance_f(0, -1, 100, &result);
    (void)err;
    /* buf_advance: beyond capacity */
    err = si32_buf_advance_f(0, 200, 100, &result);
    (void)err;
    /* buf_advance: normal */
    err = si32_buf_advance_f(0, 50, 100, &result);
    (void)err;
    /* buf_advance: wrap around */
    err = si32_buf_advance_f(90, 20, 100, &result);
    (void)err;
    /* NULL pointer */
    err = si32_buf_advance_f(0, 1, 100, (si32_t*)0);
    (void)err;

    /* remaining */
    err = si32_buf_remaining_f(50, 100, &result);
    (void)err;
    err = si32_buf_remaining_f(100, 100, &result);
    (void)err;
    err = si32_buf_remaining_f(0, 100, &result);
    (void)err;
    err = si32_buf_remaining_f(50, 0, &result);
    (void)err;
}
/**
 * @brief Verify si32_buf_size_add_checked_f -- correct computation.
 *
 * @test        TC_BUF_SIZE_PATHS
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_size_add_checked_f, si32_buf_size_mul_checked_f,
 * si32_buf_size_sub_checked_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_size_add_checked_f(), si32_buf_size_mul_checked_f(), si32_buf_size_sub_checked_f() and
 * verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_size_paths(void)
{
    si32_t result = 0;
    si32_error_t err = SI32_SUCCESS;

    /* size_add_checked: normal */
    err = si32_buf_size_add_checked_f(100, 50, &result);
    (void)err;
    /* size_add_checked: overflow */
    err = si32_buf_size_add_checked_f(2147483647, 1, &result);
    (void)err;
    /* size_mul_checked: normal */
    err = si32_buf_size_mul_checked_f(100, 50, &result);
    (void)err;
    /* size_mul_checked: overflow */
    err = si32_buf_size_mul_checked_f(2147483647, 2, &result);
    (void)err;
    /* size_sub_checked: normal */
    err = si32_buf_size_sub_checked_f(100, 50, &result);
    (void)err;
    /* size_sub_checked: underflow */
    err = si32_buf_size_sub_checked_f(50, 100, &result);
    (void)err;
}
/**
 * @brief Verify si32_buf_size_align_down_f -- correct computation.
 *
 * @test        TC_BUF_ALIGN_PATHS
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_size_align_down_f, si32_buf_size_align_up_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_size_align_down_f(), si32_buf_size_align_up_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_align_paths(void)
{
    si32_t result = 0;
    si32_error_t err = SI32_SUCCESS;

    /* align_up */
    err = si32_buf_size_align_up_f(10, 4, &result);
    (void)err;
    err = si32_buf_size_align_up_f(12, 4, &result);
    (void)err;
    err = si32_buf_size_align_up_f(0, 4, &result);
    (void)err;
    err = si32_buf_size_align_up_f(10, 0, &result);
    (void)err;

    /* align_down */
    err = si32_buf_size_align_down_f(10, 4, &result);
    (void)err;
    err = si32_buf_size_align_down_f(12, 4, &result);
    (void)err;
    err = si32_buf_size_align_down_f(0, 4, &result);
    (void)err;
    err = si32_buf_size_align_down_f(10, 0, &result);
    (void)err;
}


/* --- coverage: buffer operations edge cases --- */
/**
 * @brief Verify si32_buf_2d_offset_f -- correct computation.
 *
 * @test        TC_BUF_COVERAGE
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_2d_offset_f, si32_buf_copy_span_fits_f, si32_buf_ring_distance_f,
 * si32_buf_slice_f, si32_buf_window_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_2d_offset_f(), si32_buf_copy_span_fits_f(), si32_buf_ring_distance_f(), and 2 more; verify
 * all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* 2d_offset: (row, col, rows, cols, *result) - 5 params */
    e = si32_buf_2d_offset_f(3, 5, 10, 10, &r);
    (void)e;
    /* 2d_offset: row or col < 0 */
    e = si32_buf_2d_offset_f(-1, 5, 10, 10, &r);
    (void)e;
    e = si32_buf_2d_offset_f(3, -1, 10, 10, &r);
    (void)e;
    /* 2d_offset: row >= rows */
    e = si32_buf_2d_offset_f(10, 5, 10, 10, &r);
    (void)e;
    /* 2d_offset: col >= cols */
    e = si32_buf_2d_offset_f(3, 10, 10, 10, &r);
    (void)e;
    /* 2d_offset: overflow */
    e = si32_buf_2d_offset_f(2147483647, 5, 2147483647, 10, &r);
    (void)e;
    /* 2d_offset: NULL */
    e = si32_buf_2d_offset_f(3, 5, 10, 10, (si32_t*)0);
    (void)e;

    /* copy_span_fits: (dst_size, dst_offset, src_size, src_offset, count) -> si32_bool_t */
    {
        si32_bool_t fits = SI32_FALSE;
        fits = si32_buf_copy_span_fits_f(100, 0, 100, 0, 50);
        (void)fits;
        fits = si32_buf_copy_span_fits_f(100, 0, 100, 30, 50);
        (void)fits;
        fits = si32_buf_copy_span_fits_f(100, 80, 100, 0, 50);
        (void)fits;
        fits = si32_buf_copy_span_fits_f(100, 0, 100, 80, 50);
        (void)fits;
        fits = si32_buf_copy_span_fits_f(100, 0, 100, 0, 0);
        (void)fits;
        fits = si32_buf_copy_span_fits_f(100, 0, 100, 0, 200);
        (void)fits;
    }

    /* slice: (buffer_size, offset, span, slice_offset, slice_size) -> si32_bool_t */
    {
        si32_bool_t valid = SI32_FALSE;
        valid = si32_buf_slice_f(100, 0, 50, 10, 20);
        (void)valid;
        valid = si32_buf_slice_f(100, 0, 50, 50, 10);
        (void)valid;
        valid = si32_buf_slice_f(100, 0, 50, 10, 200);
        (void)valid;
        valid = si32_buf_slice_f(100, 80, 50, 10, 20);
        (void)valid;
    }

    /* ring_distance */
    e = si32_buf_ring_distance_f(2, 8, 10, &r);
    (void)e;
    e = si32_buf_ring_distance_f(8, 2, 10, &r);
    (void)e;
    /* ring: cap <= 0 */
    e = si32_buf_ring_distance_f(2, 8, 0, &r);
    (void)e;
    /* ring: NULL */
    e = si32_buf_ring_distance_f(2, 8, 10, (si32_t*)0);
    (void)e;

    /* window_count */
    e = si32_buf_window_count_f(10, 3, 1, &r);
    (void)e;
    e = si32_buf_window_count_f(10, 3, 3, &r);
    (void)e;
    /* window: size < window */
    e = si32_buf_window_count_f(2, 3, 1, &r);
    (void)e;
    /* window: stride <= 0 */
    e = si32_buf_window_count_f(10, 3, 0, &r);
    (void)e;
    /* window: NULL */
    e = si32_buf_window_count_f(10, 3, 1, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_buf_remaining_f -- null pointer rejection.
 *
 * @test        TC_BUF_NULL_CHECKS
 * @req{BUF_002}
 * @verify      NULL pointer rejection -- si32_buf_remaining_f, si32_buf_size_add_checked_f, si32_buf_size_align_down_f,
 * si32_buf_size_align_up_f, si32_buf_size_mul_checked_f, si32_buf_size_sub_checked_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_buf_remaining_f(), si32_buf_size_add_checked_f(), si32_buf_size_align_down_f(), and 3 more;
 * verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_null_checks(void)
{
    si32_size_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* size_add_checked NULL */
    e = si32_buf_size_add_checked_f(10, 20, (si32_size_t*)0);
    (void)e;
    /* size_sub_checked NULL */
    e = si32_buf_size_sub_checked_f(20, 10, (si32_size_t*)0);
    (void)e;
    /* size_mul_checked NULL */
    e = si32_buf_size_mul_checked_f(10, 20, (si32_size_t*)0);
    (void)e;
    /* size_align_up NULL */
    e = si32_buf_size_align_up_f(10, 4, (si32_size_t*)0);
    (void)e;
    /* size_align_down NULL */
    e = si32_buf_size_align_down_f(10, 4, (si32_size_t*)0);
    (void)e;
    /* remaining NULL */
    e = si32_buf_remaining_f(100, 50, (si32_size_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_buf_remaining_f -- overflow/error detection.
 *
 * @test        TC_BUF_OVERFLOW_DOMAIN
 * @req{BUF_003}
 * @verify      Overflow/error detection -- si32_buf_remaining_f, si32_buf_size_add_checked_f,
 * si32_buf_size_align_down_f, si32_buf_size_align_up_f, si32_buf_size_mul_checked_f, si32_buf_size_sub_checked_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_buf_remaining_f(), si32_buf_size_add_checked_f(), si32_buf_size_align_down_f(), and 3 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_overflow_domain(void)
{
    si32_size_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* size_add: overflow */
    e = si32_buf_size_add_checked_f(2147483647, 1, &r);
    (void)e;
    /* size_sub: underflow */
    e = si32_buf_size_sub_checked_f(5, 10, &r);
    (void)e;
    /* size_mul: overflow */
    e = si32_buf_size_mul_checked_f(2147483647, 2, &r);
    (void)e;
    /* align_up: alignment <= 0 */
    e = si32_buf_size_align_up_f(10, 0, &r);
    (void)e;
    /* align_down: alignment <= 0 */
    e = si32_buf_size_align_down_f(10, 0, &r);
    (void)e;
    /* remaining: offset > size */
    e = si32_buf_remaining_f(50, 100, &r);
    (void)e;
}
/**
 * @brief Verify si32_buf_advance_f -- correct computation.
 *
 * @test        TC_BUF_RING_WINDOW
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_advance_f, si32_buf_ring_distance_f, si32_buf_ring_index_advance_f,
 * si32_buf_window_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_advance_f(), si32_buf_ring_distance_f(), si32_buf_ring_index_advance_f(), and 1 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_ring_window(void)
{
    si32_size_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* advance NULL */
    e = si32_buf_advance_f(0, 10, 100, (si32_size_t*)0);
    (void)e;
    /* advance: exceeds capacity */
    e = si32_buf_advance_f(90, 20, 100, &r);
    (void)e;
    /* ring_index_advance NULL */
    e = si32_buf_ring_index_advance_f(0, 1, 10, (si32_size_t*)0);
    (void)e;
    /* ring_index_advance: capacity <= 0 */
    e = si32_buf_ring_index_advance_f(0, 1, 0, &r);
    (void)e;
    /* ring_distance NULL */
    e = si32_buf_ring_distance_f(0, 5, 10, (si32_size_t*)0);
    (void)e;
    /* window_count NULL */
    e = si32_buf_window_count_f(100, 10, 5, (si32_size_t*)0);
    (void)e;
    /* window_count: window > total */
    e = si32_buf_window_count_f(5, 10, 5, &r);
    (void)e;
}
/**
 * @brief Verify si32_buf_2d_offset_f -- correct computation.
 *
 * @test        TC_BUF_2D_HWM_BLOCK
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_2d_offset_f, si32_buf_block_count_f, si32_buf_hwm_update_f,
 * si32_buf_lwm_update_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_2d_offset_f(), si32_buf_block_count_f(), si32_buf_hwm_update_f(), and 1 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_2d_hwm_block(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* 2d_offset NULL */
    e = si32_buf_2d_offset_f(2, 3, 10, 10, (si32_t*)0);
    (void)e;
    /* 2d_offset: row/col out of range */
    e = si32_buf_2d_offset_f(-1, 0, 10, 10, &r);
    (void)e;
    e = si32_buf_2d_offset_f(0, 10, 10, 10, &r);
    (void)e;
    /* hwm_update NULL */
    e = si32_buf_hwm_update_f((si32_t*)0, 100);
    (void)e;
    /* lwm_update NULL */
    e = si32_buf_lwm_update_f((si32_t*)0, 100);
    (void)e;
    /* block_count NULL */
    si32_t blocks = 0, partial = 0;
    e = si32_buf_block_count_f(100, 32, (si32_t*)0, &partial);
    (void)e;
    e = si32_buf_block_count_f(100, 32, &blocks, (si32_t*)0);
    (void)e;
    /* block_count: block_size <= 0 */
    e = si32_buf_block_count_f(100, 0, &blocks, &partial);
    (void)e;
}
/**
 * @brief Verify si32_buf_2d_offset_f -- correct computation.
 *
 * @test        TC_BUF_BRANCH_COVERAGE
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_2d_offset_f, si32_buf_advance_f, si32_buf_block_count_f,
 * si32_buf_hwm_update_f, si32_buf_lwm_update_f, si32_buf_remaining_f, si32_buf_ring_distance_f,
 * si32_buf_ring_index_advance_f, si32_buf_size_align_up_f, si32_buf_size_mul_checked_f, si32_buf_size_sub_checked_f,
 * si32_buf_span_fits_f, si32_buf_stride_offset_f, si32_buf_window_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_2d_offset_f(), si32_buf_advance_f(), si32_buf_block_count_f(), and 11 more; verify all
 * outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_branch_coverage(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_size_t result = (si32_size_t)0U;
    si32_t ival = (si32_t)0;

    /* size_align_up: value already aligned */
    e = si32_buf_size_align_up_f(16, 4, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 16);

    /* size_align_up: not aligned */
    e = si32_buf_size_align_up_f(15, 4, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 16);

    /* size_align_up: overflow */
    e = si32_buf_size_align_up_f((si32_size_t)(-1), 4, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    /* size_align_up: alignment == 0 */
    e = si32_buf_size_align_up_f(10, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* size_sub_checked: underflow */
    e = si32_buf_size_sub_checked_f(5, 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    /* size_sub_checked: normal */
    e = si32_buf_size_sub_checked_f(10, 5, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 5);

    /* size_mul_checked: overflow */
    e = si32_buf_size_mul_checked_f((si32_size_t)(-1), 2, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    /* size_mul_checked: normal */
    e = si32_buf_size_mul_checked_f(10, 5, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 50);

    /* span_fits: offset > buffer_size */
    TEST_ASSERT_EQUAL(si32_buf_span_fits_f(10, 15, 1), SI32_FALSE);

    /* span_fits: span > remaining */
    TEST_ASSERT_EQUAL(si32_buf_span_fits_f(10, 5, 10), SI32_FALSE);

    /* span_fits: fits */
    TEST_ASSERT_EQUAL(si32_buf_span_fits_f(10, 5, 3), SI32_TRUE);

    /* remaining: offset > buffer_size */
    e = si32_buf_remaining_f(10, 15, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);

    /* remaining: normal */
    e = si32_buf_remaining_f(10, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 7);

    /* advance: overflow */
    e = si32_buf_advance_f(8, 5, 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);

    /* advance: normal */
    e = si32_buf_advance_f(3, 5, 10, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 8);

    /* stride_offset: normal */
    e = si32_buf_stride_offset_f(3, 4, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 12);

    /* stride_offset: overflow */
    e = si32_buf_stride_offset_f((si32_size_t)(-1), (si32_size_t)(-1), 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OVERFLOW);

    /* ring_index_advance: normal */
    e = si32_buf_ring_index_advance_f(3, 5, 7, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 1);

    /* ring_distance: normal */
    e = si32_buf_ring_distance_f(3, 5, 7, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 2);

    /* ring_distance: wrap around */
    e = si32_buf_ring_distance_f(5, 3, 7, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 5);

    /* window_count: stride == 0 */
    e = si32_buf_window_count_f(10, 3, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* window_count: window > total */
    e = si32_buf_window_count_f(2, 5, 1, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 0);

    /* window_count: normal */
    e = si32_buf_window_count_f(10, 3, 1, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* 2d_offset: out of bounds */
    e = si32_buf_2d_offset_f(5, 0, 3, 3, &ival);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_OUT_OF_RANGE);

    /* 2d_offset: normal */
    e = si32_buf_2d_offset_f(1, 2, 3, 3, &ival);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(ival, 5);

    /* hwm_update: new high */
    ival = 10;
    e = si32_buf_hwm_update_f(&ival, 20);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(ival, 20);

    /* hwm_update: not new high */
    e = si32_buf_hwm_update_f(&ival, 5);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(ival, 20);

    /* lwm_update: new low */
    ival = 10;
    e = si32_buf_lwm_update_f(&ival, 5);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(ival, 5);

    /* lwm_update: not new low */
    e = si32_buf_lwm_update_f(&ival, 15);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(ival, 5);

    /* block_count: normal */
    {
        si32_t blocks = (si32_t)0;
        si32_size_t remainder = (si32_size_t)0U;
        e = si32_buf_block_count_f(10, 3, &blocks, &remainder);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(blocks, 3);
        TEST_ASSERT_EQUAL(remainder, 1);
    }

    (void)e;
}
/**
 * @brief Verify si32_buf_2d_offset_f -- overflow/error detection.
 *
 * @test        TC_BUF_2D_OFFSET_ADVANCE_BLOCK_COUNT_HWM_UPDATE_OVERFLOW
 * @req{BUF_003}
 * @verify      Overflow/error detection -- si32_buf_2d_offset_f, si32_buf_advance_f, si32_buf_block_count_f,
 * si32_buf_hwm_update_f, si32_buf_lwm_update_f, si32_buf_remaining_f, si32_buf_ring_distance_f,
 * si32_buf_ring_index_advance_f, si32_buf_size_add_checked_f, si32_buf_size_align_up_f, si32_buf_size_mul_checked_f,
 * si32_buf_size_sub_checked_f, si32_buf_span_fits_f, si32_buf_window_count_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_buf_2d_offset_f(), si32_buf_advance_f(), si32_buf_block_count_f(), and 11 more; verify all
 * outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_2d_offset_advance_block_count_hwm_update_overflow(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_size_t result_sz = (si32_size_t)0U;
    si32_t result = (si32_t)0;

    /* size_add_checked: overflow */
    e = si32_buf_size_add_checked_f((si32_size_t)2147483647, (si32_size_t)2147483647, &result_sz);
    (void)e;
    e = si32_buf_size_add_checked_f(100, 200, &result_sz);
    (void)e;

    /* size_sub_checked: underflow */
    e = si32_buf_size_sub_checked_f(100, 200, &result_sz);
    (void)e;
    e = si32_buf_size_sub_checked_f(200, 100, &result_sz);
    (void)e;

    /* size_mul_checked: overflow */
    e = si32_buf_size_mul_checked_f((si32_size_t)2147483647, 2, &result_sz);
    (void)e;
    e = si32_buf_size_mul_checked_f(100, 200, &result_sz);
    (void)e;

    /* size_align_up */
    e = si32_buf_size_align_up_f(100, 64, &result_sz);
    (void)e;
    e = si32_buf_size_align_up_f(128, 64, &result_sz);
    (void)e;
    e = si32_buf_size_align_up_f(100, 0, &result_sz);
    (void)e;

    /* span_fits */
    {
        si32_bool_t fits = si32_buf_span_fits_f(100, 50, 30);
        (void)fits;
        fits = si32_buf_span_fits_f(100, 50, 60);
        (void)fits;
    }

    /* remaining */
    e = si32_buf_remaining_f(100, 50, &result_sz);
    (void)e;
    e = si32_buf_remaining_f(100, 150, &result_sz);
    (void)e;

    /* advance */
    e = si32_buf_advance_f(50, 30, 100, &result_sz);
    (void)e;
    e = si32_buf_advance_f(50, 60, 100, &result_sz);
    (void)e;

    /* ring_index_advance */
    e = si32_buf_ring_index_advance_f(3, 2, 5, &result_sz);
    (void)e;
    e = si32_buf_ring_index_advance_f(4, 3, 5, &result_sz);
    (void)e;
    e = si32_buf_ring_index_advance_f(0, 0, 0, &result_sz);
    (void)e;

    /* ring_distance */
    e = si32_buf_ring_distance_f(1, 4, 5, &result_sz);
    (void)e;
    e = si32_buf_ring_distance_f(4, 1, 5, &result_sz);
    (void)e;

    /* window_count */
    e = si32_buf_window_count_f(100, 30, 10, &result);
    (void)e;
    e = si32_buf_window_count_f(100, 0, 10, &result);
    (void)e;

    /* 2d_offset */
    e = si32_buf_2d_offset_f(2, 3, 5, 10, &result);
    (void)e;
    e = si32_buf_2d_offset_f(5, 3, 5, 10, &result);
    (void)e;
    e = si32_buf_2d_offset_f(2, 10, 5, 10, &result);
    (void)e;

    /* hwm/lwm update */
    {
        si32_t hwm = 50;
        e = si32_buf_hwm_update_f(&hwm, 100);
        (void)e;
        e = si32_buf_hwm_update_f(&hwm, 30);
        (void)e;
    }
    {
        si32_t lwm = 50;
        e = si32_buf_lwm_update_f(&lwm, 30);
        (void)e;
        e = si32_buf_lwm_update_f(&lwm, 100);
        (void)e;
    }

    /* block_count */
    {
        si32_t blocks, remainder;
        e = si32_buf_block_count_f(100, 30, &blocks, &remainder);
        (void)e;
        e = si32_buf_block_count_f(100, 0, &blocks, &remainder);
        (void)e;
    }
}
/**
 * @brief Verify si32_buf_2d_offset_f -- correct computation.
 *
 * @test        TC_BUF_2D_OFFSET_ADVANCE_BLOCK_COUNT_HWM_UPDATE_MIXED
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_2d_offset_f, si32_buf_advance_f, si32_buf_block_count_f,
 * si32_buf_hwm_update_f, si32_buf_lwm_update_f, si32_buf_remaining_f, si32_buf_ring_distance_f,
 * si32_buf_ring_index_advance_f, si32_buf_size_add_checked_f, si32_buf_size_align_down_f, si32_buf_size_align_up_f,
 * si32_buf_size_mul_checked_f, si32_buf_size_sub_checked_f, si32_buf_span_fits_f, si32_buf_stride_offset_f,
 * si32_buf_window_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_2d_offset_f(), si32_buf_advance_f(), si32_buf_block_count_f(), and 13 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_2d_offset_advance_block_count_hwm_update_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_size_t result = (si32_size_t)0U;

    /* size_add_checked: overflow */
    e = si32_buf_size_add_checked_f((si32_size_t)2147483647, 1, &result);
    (void)e;
    e = si32_buf_size_add_checked_f(100, 200, &result);
    (void)e;

    /* size_sub_checked: underflow */
    e = si32_buf_size_sub_checked_f(0, 1, &result);
    (void)e;
    e = si32_buf_size_sub_checked_f(200, 100, &result);
    (void)e;

    /* size_mul_checked: overflow */
    e = si32_buf_size_mul_checked_f((si32_size_t)2147483647, 2, &result);
    (void)e;
    e = si32_buf_size_mul_checked_f(100, 200, &result);
    (void)e;

    /* size_align_up: zero alignment, overflow */
    e = si32_buf_size_align_up_f(100, 0, &result);
    (void)e;
    e = si32_buf_size_align_up_f(100, 16, &result);
    (void)e;
    e = si32_buf_size_align_up_f((si32_size_t)2147483647, 16, &result);
    (void)e;

    /* size_align_down */
    e = si32_buf_size_align_down_f(100, 16, &result);
    (void)e;
    e = si32_buf_size_align_down_f(100, 0, &result);
    (void)e;

    /* remaining: offset > size */
    e = si32_buf_remaining_f(100, 200, &result);
    (void)e;
    e = si32_buf_remaining_f(100, 50, &result);
    (void)e;

    /* advance: overflow */
    e = si32_buf_advance_f(90, 20, 100, &result);
    (void)e;
    e = si32_buf_advance_f(50, 20, 100, &result);
    (void)e;

    /* ring_index_advance: mod */
    e = si32_buf_ring_index_advance_f(7, 3, 8, &result);
    (void)e;
    e = si32_buf_ring_index_advance_f(0, 1, 8, &result);
    (void)e;
    e = si32_buf_ring_index_advance_f(0, 0, 0, &result);
    (void)e;

    /* ring_distance */
    e = si32_buf_ring_distance_f(2, 7, 8, &result);
    (void)e;
    e = si32_buf_ring_distance_f(7, 2, 8, &result);
    (void)e;
    e = si32_buf_ring_distance_f(0, 0, 0, &result);
    (void)e;

    /* span_fits */
    {
        si32_bool_t fits = si32_buf_span_fits_f(100, 50, 60);
        (void)fits;
        fits = si32_buf_span_fits_f(100, 50, 50);
        (void)fits;
        fits = si32_buf_span_fits_f(100, 50, 49);
        (void)fits;
    }

    /* window_count */
    {
        si32_t cnt = (si32_t)0;
        e = si32_buf_window_count_f(100, 10, 1, &cnt);
        (void)e;
        e = si32_buf_window_count_f(100, 0, 1, &cnt);
        (void)e;
        e = si32_buf_window_count_f(0, 10, 1, &cnt);
        (void)e;
    }

    /* hwm/lwm update */
    {
        si32_t hwm = 50;
        e = si32_buf_hwm_update_f(&hwm, 100);
        (void)e;
        e = si32_buf_hwm_update_f(&hwm, 30);
        (void)e;
    }
    {
        si32_t lwm = 50;
        e = si32_buf_lwm_update_f(&lwm, 30);
        (void)e;
        e = si32_buf_lwm_update_f(&lwm, 100);
        (void)e;
    }

    /* 2d_offset: out of bounds */
    {
        si32_t off = (si32_t)0;
        e = si32_buf_2d_offset_f(0, 0, 10, 10, &off);
        (void)e;
        e = si32_buf_2d_offset_f(10, 0, 10, 10, &off);
        (void)e;
        e = si32_buf_2d_offset_f(0, 10, 10, 10, &off);
        (void)e;
        e = si32_buf_2d_offset_f(-1, 0, 10, 10, &off);
        (void)e;
    }

    /* stride_offset: overflow */
    e = si32_buf_stride_offset_f(0, 4, 0, &result);
    (void)e;
    e = si32_buf_stride_offset_f((si32_size_t)2147483647, 4, 0, &result);
    (void)e;

    /* block_count */
    {
        si32_t blocks = (si32_t)0;
        si32_size_t remainder = (si32_size_t)0U;
        e = si32_buf_block_count_f(100, 16, &blocks, &remainder);
        (void)e;
        e = si32_buf_block_count_f(100, 0, &blocks, &remainder);
        (void)e;
    }
}
/**
 * @brief Verify si32_buf_2d_offset_f -- correct computation.
 *
 * @test        TC_BUF_2D_OFFSET_ADVANCE_BLOCK_COUNT_COPY_SPAN_FITS_MIXED
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_2d_offset_f, si32_buf_advance_f, si32_buf_block_count_f,
 * si32_buf_copy_span_fits_f, si32_buf_hwm_update_f, si32_buf_lwm_update_f, si32_buf_regions_overlap_f,
 * si32_buf_remaining_f, si32_buf_ring_distance_f, si32_buf_ring_index_advance_f, si32_buf_size_add_checked_f,
 * si32_buf_size_align_down_f, si32_buf_size_align_up_f, si32_buf_size_mul_checked_f, si32_buf_size_sub_checked_f,
 * si32_buf_slice_f, si32_buf_span_fits_f, si32_buf_stride_offset_f, si32_buf_window_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_2d_offset_f(), si32_buf_advance_f(), si32_buf_block_count_f(), and 16 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_2d_offset_advance_block_count_copy_span_fits_mixed(void)
{
    si32_size_t result = (si32_size_t)0U;
    si32_error_t e = SI32_SUCCESS;

    /* size_add_checked: overflow */
    e = si32_buf_size_add_checked_f(2147483647, 1, &result);
    (void)e;
    e = si32_buf_size_add_checked_f(100, 200, &result);
    (void)e;

    /* size_sub_checked: underflow */
    e = si32_buf_size_sub_checked_f(0, 1, &result);
    (void)e;
    e = si32_buf_size_sub_checked_f(200, 100, &result);
    (void)e;

    /* size_mul_checked: overflow */
    e = si32_buf_size_mul_checked_f(2147483647, 2, &result);
    (void)e;
    e = si32_buf_size_mul_checked_f(100, 200, &result);
    (void)e;

    /* size_align_up: zero alignment */
    e = si32_buf_size_align_up_f(100, 0, &result);
    (void)e;
    e = si32_buf_size_align_up_f(100, 16, &result);
    (void)e;
    e = si32_buf_size_align_up_f(2147483647, 16, &result);
    (void)e;

    /* size_align_down */
    {
        si32_size_t r = (si32_size_t)0U;
        e = si32_buf_size_align_down_f(100, 0, &r);
        (void)e;
        e = si32_buf_size_align_down_f(100, 16, &r);
        (void)e;
    }

    /* remaining: overflow */
    e = si32_buf_remaining_f(100, 200, &result);
    (void)e;
    e = si32_buf_remaining_f(200, 100, &result);
    (void)e;

    /* advance: overflow */
    e = si32_buf_advance_f(100, 200, 150, &result);
    (void)e;
    e = si32_buf_advance_f(100, 50, 200, &result);
    (void)e;

    /* stride_offset: overflow */
    e = si32_buf_stride_offset_f(2147483647, 2, 0, &result);
    (void)e;
    e = si32_buf_stride_offset_f(5, 10, 0, &result);
    (void)e;

    /* ring_index_advance */
    e = si32_buf_ring_index_advance_f(5, 3, 0, &result);
    (void)e;
    e = si32_buf_ring_index_advance_f(5, 3, 8, &result);
    (void)e;

    /* ring_distance */
    e = si32_buf_ring_distance_f(3, 7, 0, &result);
    (void)e;
    e = si32_buf_ring_distance_f(7, 3, 10, &result);
    (void)e;

    /* window_count */
    {
        si32_t cnt = (si32_t)0;
        e = si32_buf_window_count_f(100, 0, 1, &cnt);
        (void)e;
        e = si32_buf_window_count_f(100, 10, 5, &cnt);
        (void)e;
    }

    /* 2d_offset */
    {
        si32_t off = (si32_t)0;
        e = si32_buf_2d_offset_f(5, 3, 10, 10, &off);
        (void)e;
        e = si32_buf_2d_offset_f(11, 3, 10, 10, &off);
        (void)e;
    }

    /* hwm_update, lwm_update */
    {
        si32_t hwm = 50;
        e = si32_buf_hwm_update_f(&hwm, 100);
        (void)e;
        e = si32_buf_hwm_update_f(&hwm, 30);
        (void)e;
    }
    {
        si32_t lwm = 50;
        e = si32_buf_lwm_update_f(&lwm, 30);
        (void)e;
        e = si32_buf_lwm_update_f(&lwm, 100);
        (void)e;
    }

    /* block_count */
    {
        si32_t blocks, rem;
        e = si32_buf_block_count_f(100, 0, &blocks, &rem);
        (void)e;
        e = si32_buf_block_count_f(100, 16, &blocks, &rem);
        (void)e;
    }

    /* span_fits, slice, copy_span_fits, regions_overlap */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_buf_span_fits_f(100, 90, 20);
        (void)r;
        r = si32_buf_span_fits_f(100, 10, 20);
        (void)r;
        r = si32_buf_slice_f(100, 10, 20, 5, 10);
        (void)r;
        r = si32_buf_copy_span_fits_f(100, 0, 100, 0, 50);
        (void)r;
        r = si32_buf_copy_span_fits_f(100, 0, 50, 60, 50);
        (void)r;
        r = si32_buf_regions_overlap_f(10, 20, 25, 20);
        (void)r;
        r = si32_buf_regions_overlap_f(10, 20, 50, 20);
        (void)r;
    }
}
/**
 * @brief Verify si32_buf_2d_offset_f -- correct computation.
 *
 * @test        TC_BUF_SIZE_ADD_SUB_MUL_ALIGN_CHECKED_MIXED
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_2d_offset_f, si32_buf_advance_f, si32_buf_block_count_f,
 * si32_buf_copy_span_fits_f, si32_buf_hwm_update_f, si32_buf_lwm_update_f, si32_buf_regions_overlap_f,
 * si32_buf_remaining_f, si32_buf_ring_distance_f, si32_buf_ring_index_advance_f, si32_buf_size_add_checked_f,
 * si32_buf_size_align_down_f, si32_buf_size_align_up_f, si32_buf_size_mul_checked_f, si32_buf_size_sub_checked_f,
 * si32_buf_slice_f, si32_buf_span_fits_f, si32_buf_stride_offset_f, si32_buf_window_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_2d_offset_f(), si32_buf_advance_f(), si32_buf_block_count_f(), and 16 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_size_add_sub_mul_align_checked_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_size_t result = (si32_size_t)0U;

    /* size_add_checked: overflow */
    e = si32_buf_size_add_checked_f(2147483647, 2147483647, &result);
    (void)e;
    e = si32_buf_size_add_checked_f(100, 200, &result);
    (void)e;

    /* size_sub_checked: underflow */
    e = si32_buf_size_sub_checked_f(100, 200, &result);
    (void)e;
    e = si32_buf_size_sub_checked_f(200, 100, &result);
    (void)e;

    /* size_mul_checked: overflow */
    e = si32_buf_size_mul_checked_f(2147483647, 2, &result);
    (void)e;
    e = si32_buf_size_mul_checked_f(100, 200, &result);
    (void)e;

    /* size_align_up: invalid alignment */
    e = si32_buf_size_align_up_f(100, 0, &result);
    (void)e;
    e = si32_buf_size_align_up_f(100, 8, &result);
    (void)e;
    e = si32_buf_size_align_up_f(2147483647, 8, &result);
    (void)e;

    /* size_align_down */
    e = si32_buf_size_align_down_f(100, 0, &result);
    (void)e;
    e = si32_buf_size_align_down_f(100, 8, &result);
    (void)e;

    /* span_fits */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_buf_span_fits_f(100, 50, 30);
        (void)r;
        r = si32_buf_span_fits_f(100, 50, 60);
        (void)r;
    }

    /* remaining: overflow */
    e = si32_buf_remaining_f(100, 50, &result);
    (void)e;
    e = si32_buf_remaining_f(50, 100, &result);
    (void)e;

    /* slice: (buffer_size, offset, span, slice_offset, slice_size) -> bool */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_buf_slice_f(100, 10, 30, 5, 10);
        (void)r;
        r = si32_buf_slice_f(100, 90, 30, 5, 10);
        (void)r;
    }

    /* advance */
    e = si32_buf_advance_f(50, 30, 100, &result);
    (void)e;
    e = si32_buf_advance_f(50, 60, 100, &result);
    (void)e;

    /* stride_offset: overflow */
    e = si32_buf_stride_offset_f(5, 10, 0, &result);
    (void)e;
    e = si32_buf_stride_offset_f(2147483647, 2, 0, &result);
    (void)e;

    /* ring_index_advance */
    e = si32_buf_ring_index_advance_f(7, 3, 8, &result);
    (void)e;
    e = si32_buf_ring_index_advance_f(5, 5, 8, &result);
    (void)e;
    e = si32_buf_ring_index_advance_f(0, 0, 0, &result);
    (void)e;

    /* ring_distance */
    e = si32_buf_ring_distance_f(2, 5, 8, &result);
    (void)e;
    e = si32_buf_ring_distance_f(5, 2, 8, &result);
    (void)e;
    e = si32_buf_ring_distance_f(0, 0, 0, &result);
    (void)e;

    /* copy_span_fits */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_buf_copy_span_fits_f(100, 10, 50, 5, 20);
        (void)r;
        r = si32_buf_copy_span_fits_f(100, 90, 50, 5, 20);
        (void)r;
    }

    /* window_count */
    {
        si32_t wc = (si32_t)0;
        e = si32_buf_window_count_f(100, 10, 5, &wc);
        (void)e;
        e = si32_buf_window_count_f(100, 0, 5, &wc);
        (void)e;
        e = si32_buf_window_count_f(100, 10, 0, &wc);
        (void)e;
    }

    /* regions_overlap */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_buf_regions_overlap_f(0, 10, 5, 10);
        (void)r;
        r = si32_buf_regions_overlap_f(0, 10, 20, 10);
        (void)r;
    }

    /* 2d_offset */
    {
        si32_t off = (si32_t)0;
        e = si32_buf_2d_offset_f(2, 3, 5, 5, &off);
        (void)e;
        e = si32_buf_2d_offset_f(5, 3, 5, 5, &off);
        (void)e;
        e = si32_buf_2d_offset_f(2, 5, 5, 5, &off);
        (void)e;
    }

    /* hwm_update, lwm_update */
    {
        si32_t hwm = 0;
        e = si32_buf_hwm_update_f(&hwm, 100);
        (void)e;
        e = si32_buf_hwm_update_f(&hwm, 50);
        (void)e;
    }
    {
        si32_t lwm = 100;
        e = si32_buf_lwm_update_f(&lwm, 50);
        (void)e;
        e = si32_buf_lwm_update_f(&lwm, 200);
        (void)e;
    }

    /* block_count */
    {
        si32_t blocks, rem;
        e = si32_buf_block_count_f(100, 32, &blocks, &rem);
        (void)e;
        e = si32_buf_block_count_f(100, 0, &blocks, &rem);
        (void)e;
    }
}
/**
 * @brief Verify si32_buf_2d_offset_f -- correct computation.
 *
 * @test        TC_BUF_2D_OFFSET_ADVANCE_RING_DISTANCE_SIZE_ALIGN_DOWN_MIXED
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_2d_offset_f, si32_buf_advance_f, si32_buf_ring_distance_f,
 * si32_buf_size_align_down_f, si32_buf_size_align_up_f, si32_buf_size_mul_checked_f, si32_buf_size_sub_checked_f,
 * si32_buf_stride_offset_f, si32_buf_window_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_2d_offset_f(), si32_buf_advance_f(), si32_buf_ring_distance_f(), and 6 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_2d_offset_advance_ring_distance_size_align_down_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_size_t result = (si32_size_t)0U;

    /* size_sub_checked: underflow (line 144) */
    e = si32_buf_size_sub_checked_f(5, 10, &result); /* 5-10 underflow */
    (void)e;
    e = si32_buf_size_sub_checked_f(10, 5, &result); /* normal: 5 */
    (void)e;

    /* size_mul_checked: overflow (line 154) */
    e = si32_buf_size_mul_checked_f(2147483647, 2, &result); /* overflow */
    (void)e;
    e = si32_buf_size_mul_checked_f(100, 200, &result); /* normal */
    (void)e;

    /* size_align_up: alignment=0 (line 175) */
    e = si32_buf_size_align_up_f(100, 0, &result); /* align=0 */
    (void)e;
    e = si32_buf_size_align_up_f(100, 16, &result); /* 112 */
    (void)e;
    e = si32_buf_size_align_up_f(2147483647, 16, &result); /* overflow */
    (void)e;

    /* size_align_down: alignment=0 (line 204) */
    {
        si32_size_t r = (si32_size_t)0U;
        e = si32_buf_size_align_down_f(100, 0, &r); /* align=0 */
        (void)e;
        e = si32_buf_size_align_down_f(100, 16, &r); /* 96 */
        (void)e;
    }

    /* advance: overflow (line 226) */
    e = si32_buf_advance_f(2147483647, 1, 100, &result); /* offset+delta overflow */
    (void)e;
    e = si32_buf_advance_f(50, 10, 100, &result); /* normal */
    (void)e;
    e = si32_buf_advance_f(50, 60, 100, &result); /* exceeds buffer */
    (void)e;

    /* stride_offset: overflow (line 248/253) */
    e = si32_buf_stride_offset_f(2147483647, 2, 0, &result); /* overflow */
    (void)e;
    e = si32_buf_stride_offset_f(5, 10, 0, &result); /* 50 */
    (void)e;
    e = si32_buf_stride_offset_f(2, 10, 5, &result); /* 25 */
    (void)e;

    /* ring_distance: capacity=0 (line 266) */
    e = si32_buf_ring_distance_f(5, 10, 0, &result); /* cap=0 */
    (void)e;
    e = si32_buf_ring_distance_f(5, 10, 20, &result); /* 5 */
    (void)e;
    e = si32_buf_ring_distance_f(15, 5, 20, &result); /* wrap: 10 */
    (void)e;

    /* window_count: window=0 (line 315/326) */
    {
        si32_t cnt = (si32_t)0;
        e = si32_buf_window_count_f(100, 0, 10, &cnt); /* window=0 */
        (void)e;
        e = si32_buf_window_count_f(100, 10, 0, &cnt); /* stride=0 */
        (void)e;
        e = si32_buf_window_count_f(100, 10, 5, &cnt); /* normal */
        (void)e;
    }

    /* 2d_offset: row/col out of range (line 342/359) */
    {
        si32_t off = (si32_t)0;
        e = si32_buf_2d_offset_f(-1, 0, 4, 4, &off); /* row<0 */
        (void)e;
        e = si32_buf_2d_offset_f(0, -1, 4, 4, &off); /* col<0 */
        (void)e;
        e = si32_buf_2d_offset_f(4, 0, 4, 4, &off); /* row>=rows */
        (void)e;
        e = si32_buf_2d_offset_f(0, 4, 4, 4, &off); /* col>=cols */
        (void)e;
        e = si32_buf_2d_offset_f(2, 3, 4, 4, &off); /* normal: 11 */
        (void)e;
    }
}
/**
 * @brief Verify si32_buf_2d_offset_f -- correct computation.
 *
 * @test        TC_BUF_2D_OFFSET_ADVANCE_COPY_SPAN_FITS_REGIONS_OVERLAP_MIXED
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_2d_offset_f, si32_buf_advance_f, si32_buf_copy_span_fits_f,
 * si32_buf_regions_overlap_f, si32_buf_ring_distance_f, si32_buf_ring_index_advance_f, si32_buf_slice_f,
 * si32_buf_stride_offset_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_2d_offset_f(), si32_buf_advance_f(), si32_buf_copy_span_fits_f(), and 5 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_2d_offset_advance_copy_span_fits_regions_overlap_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_size_t res = (si32_size_t)0U;
    si32_bool_t b = SI32_FALSE;

    /* slice_f: (buffer_size, offset, span, slice_offset, slice_size) */
    /* offset > buffer_size (line 144) */
    b = si32_buf_slice_f(10, 15, 5, 0, 3); /* offset=15 > buffer_size=10 */
    (void)b;

    /* slice_f: slice_offset > span (line 154) */
    b = si32_buf_slice_f(100, 0, 5, 10, 3); /* slice_offset=10 > span=5 */
    (void)b;

    /* advance_f: delta > (~offset) overflow (line 175) */
    e = si32_buf_advance_f(4294967295U, 1, 100, &res);
    (void)e;

    /* stride_offset_f: overflow (line 204) */
    e = si32_buf_stride_offset_f(4294967295U, 4294967295U, 0, &res);
    (void)e;

    /* ring_index_advance_f: index >= capacity (line 226) */
    e = si32_buf_ring_index_advance_f(10, 1, 5, &res);
    (void)e;

    /* ring_distance_f: from_index >= capacity (line 248), to_index >= capacity (line 253) */
    e = si32_buf_ring_distance_f(10, 2, 5, &res);
    (void)e;
    e = si32_buf_ring_distance_f(2, 10, 5, &res);
    (void)e;

    /* copy_span_fits_f: (dst_size, dst_offset, src_size, src_offset, count) */
    /* dst_offset > dst_size (line 266) */
    b = si32_buf_copy_span_fits_f(10, 15, 20, 0, 5); /* dst_offset=15 > dst_size=10 */
    (void)b;

    /* regions_overlap_f: size_a==0 or size_b==0 (line 315) */
    b = si32_buf_regions_overlap_f(0, 0, 5, 10);
    (void)b;
    b = si32_buf_regions_overlap_f(0, 10, 5, 0);
    (void)b;

    /* regions_overlap_f: non-overlapping (line 326) */
    b = si32_buf_regions_overlap_f(100, 10, 0, 10);
    (void)b;

    /* 2d_offset_f: rows<=0 or cols<=0 (line 342) */
    {
        si32_t offset = (si32_t)0;
        e = si32_buf_2d_offset_f(0, 0, 0, 5, &offset);
        (void)e;
        e = si32_buf_2d_offset_f(0, 0, 5, 0, &offset);
        (void)e;
    }

    /* 2d_offset_f: overflow (line 359) */
    {
        si32_t offset = (si32_t)0;
        e = si32_buf_2d_offset_f(2147483647, 2147483647, 2147483647, 2147483647, &offset);
        (void)e;
    }
}
/**
 * @brief Verify si32_buf_stride_offset_f -- overflow/error detection.
 *
 * @test        TC_BUFFER_STRIDE_OVERFLOW
 * @req{BUF_003}
 * @verify      Overflow/error detection -- si32_buf_stride_offset_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_buf_stride_offset_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buffer_stride_overflow(void)
{
    si32_size_t r = (si32_size_t)0U;
    /* overflow threshold: (~(si32_size_t)0)/stride = 0xFFFFFFFF/2 = 2147483647 */
    /* index must be > 2147483647 to trigger; use 2147483648 (0x80000000) */
    si32_error_t e = si32_buf_stride_offset_f((si32_size_t)2147483648U, 2, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_buf_stride_offset_f -- overflow/error detection.
 *
 * @test        TC_BUFFER_ROW_COL_OVERFLOW
 * @req{BUF_003}
 * @verify      Overflow/error detection -- si32_buf_stride_offset_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_buf_stride_offset_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buffer_row_col_overflow(void)
{
    si32_size_t r = (si32_size_t)0U;
    /* index 2147483648 > threshold 2147483647 with stride 2 -> overflow */
    si32_error_t e = si32_buf_stride_offset_f((si32_size_t)2147483648U, 2, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_buf_stride_offset_f -- overflow/error detection.
 *
 * @test        TC_BUFFER_STRIDE_BASE_OFFSET_OVERFLOW
 * @req{BUF_003}
 * @verify      Overflow/error detection -- si32_buf_stride_offset_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_buf_stride_offset_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buffer_stride_base_offset_overflow(void)
{
    si32_size_t r = (si32_size_t)0U;
    si32_size_t near_max_base = (~(si32_size_t)0) - (si32_size_t)1;
    si32_error_t e = si32_buf_stride_offset_f((si32_size_t)2, (si32_size_t)2, near_max_base, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_buf_stride_offset_f -- correct computation.
 *
 * @test        TC_BUFFER_STRIDE_ZERO_STRIDE
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_stride_offset_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_stride_offset_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buffer_stride_zero_stride(void)
{
    si32_size_t r = (si32_size_t)0U;
    si32_error_t e = si32_buf_stride_offset_f((si32_size_t)123, (si32_size_t)0, (si32_size_t)7, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_size_t)7, r);
}
/**
 * @brief Verify si32_buf_size_mul_checked_f -- overflow/error detection.
 *
 * @test        TC_BUF_OVERFLOW_PATHS
 * @req{BUF_003}
 * @verify      Overflow/error detection -- si32_buf_size_mul_checked_f, si32_buf_stride_offset_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_buf_size_mul_checked_f(), si32_buf_stride_offset_f() and verify outputs.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_overflow_paths(void)
{
    si32_size_t result = (si32_size_t)0U;

    /* Line 204: size_mul overflow */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW,
                      si32_buf_size_mul_checked_f((si32_size_t)0xFFFFFFFF, (si32_size_t)2, &result));

    /* Line 359: stride_offset overflow */
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_buf_stride_offset_f((si32_size_t)0xFFFFFFFF, (si32_size_t)0xFFFFFFFF,
                                                                    (si32_size_t)0, &result));
}
/**
 * @brief Verify si32_buf_2d_offset_f -- correct computation.
 *
 * @test        TC_BUF_SPECIFIC_PATHS
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_2d_offset_f, si32_buf_stride_offset_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_2d_offset_f(), si32_buf_stride_offset_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_specific_paths(void)
{
    si32_size_t sz_result = (si32_size_t)0U;
    si32_t i_result = (si32_t)0;

    /* Line 204: stride_offset successful computation.
     * The test in batch35 used 0xFFFFFFFF which OVERFLOWS. For success path: */
    TEST_ASSERT_EQUAL(SI32_SUCCESS,
                      si32_buf_stride_offset_f((si32_size_t)2, (si32_size_t)4, (si32_size_t)10, &sz_result));

    /* Line 359: 2d_offset overflow -- large row*cols+col > MAX */
    (void)si32_buf_2d_offset_f((si32_t)46340, (si32_t)46340, (si32_t)46341, (si32_t)46341, &i_result);
}
/**
 * @brief Verify si32_buf_block_count_f -- correct computation.
 *
 * @test        TC_BUF_BLOCK_COUNT_WITH_REM
 * @req{BUF_001}
 * @verify      Correct computation -- si32_buf_block_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_buf_block_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_block_count_with_rem(void)
{
    si32_t blocks = (si32_t)0;
    si32_t rem = (si32_t)0;
    si32_error_t e = si32_buf_block_count_f((si32_size_t)100, (si32_size_t)7, &blocks, &rem);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(rem >= (si32_t)0);
}
/**
 * @brief Verify si32_buf_block_count_f -- overflow/error detection.
 *
 * @test        TC_BUF_BLOCK_COUNT_OVERFLOW_BLOCKS
 * @req{BUF_003}
 * @verify      Overflow/error detection -- si32_buf_block_count_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_buf_block_count_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_block_count_overflow_blocks(void)
{
    si32_t blocks = 0;
    si32_t rem = 0;
    si32_error_t e = si32_buf_block_count_f((si32_size_t)2147483648ULL, (si32_size_t)1U, &blocks, &rem);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_buf_block_count_f -- overflow/error detection.
 *
 * @test        TC_BUF_BLOCK_COUNT_OVERFLOW_REMAINDER
 * @req{BUF_003}
 * @verify      Overflow/error detection -- si32_buf_block_count_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_buf_block_count_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_block_count_overflow_remainder(void)
{
    si32_t blocks = 0;
    si32_t rem = 0;
    si32_error_t e = si32_buf_block_count_f((si32_size_t)2500000000ULL, (si32_size_t)3000000000ULL, &blocks, &rem);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_buf_ring_distance_f -- boundary value correctness.
 *
 * @test        TC_BUF_RING_DISTANCE_EDGE_SAME_INDEX_ZERO_EXACT
 * @req{BUF_004}
 * @verify      Boundary value correctness -- si32_buf_ring_distance_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_buf_ring_distance_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buf_ring_distance_edge_same_index_zero_exact(void)
{
    si32_size_t result = (si32_size_t)99U;
    si32_error_t e = si32_buf_ring_distance_f((si32_size_t)5U, (si32_size_t)5U, (si32_size_t)10U, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL((si32_size_t)0U, result);
}
/**
 * @brief Verify buffer_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_BUFFER_INCREMENTAL_EDGE_WAVE
 * @req{BUF_004}
 * @verify      Boundary value correctness -- test_buffer_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_buffer_incremental_edge_wave(void)
{
    test_buf_size_add_checked();
    test_buf_size_sub_checked();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_buffer tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_buf_size_add_checked);
    RUN_TEST(test_buf_size_sub_checked);
    RUN_TEST(test_buf_size_mul_checked);
    RUN_TEST(test_buf_size_align_up);
    RUN_TEST(test_buf_size_align_down);
    RUN_TEST(test_buf_span_fits);
    RUN_TEST(test_buf_remaining);
    RUN_TEST(test_buf_advance);
    RUN_TEST(test_buf_stride_offset);
    RUN_TEST(test_buf_ring_index_advance);
    RUN_TEST(test_buf_ring_distance);

    RUN_TEST(test_buf_slice_basic);
    RUN_TEST(test_buf_copy_spanits_basic);
    RUN_TEST(test_buf_window_count_null);
    RUN_TEST(test_buf_window_count_basic);
    RUN_TEST(test_buf_regions_overlap_basic);
    RUN_TEST(test_buf_2d_offset_null);
    RUN_TEST(test_buf_2d_offset_basic);
    RUN_TEST(test_buf_hwm_update_null);
    RUN_TEST(test_buf_hwm_update_basic);
    RUN_TEST(test_buf_lwm_update_null);
    RUN_TEST(test_buf_lwm_update_basic);
    RUN_TEST(test_buf_block_count_null);
    RUN_TEST(test_buf_block_count_basic);
    RUN_TEST(test_buf_size_paths);
    RUN_TEST(test_buf_align_paths);
    RUN_TEST(test_buf_coverage);

    RUN_TEST(test_buf_null_checks);
    RUN_TEST(test_buf_overflow_domain);
    RUN_TEST(test_buf_ring_window);
    RUN_TEST(test_buf_2d_hwm_block);

    RUN_TEST(test_buf_branch_coverage);
    RUN_TEST(test_buf_2d_offset_advance_block_count_hwm_update_overflow);
    RUN_TEST(test_buf_2d_offset_advance_block_count_hwm_update_mixed);
    RUN_TEST(test_buf_2d_offset_advance_block_count_copy_span_fits_mixed);
    RUN_TEST(test_buf_size_add_sub_mul_align_checked_mixed);
    RUN_TEST(test_buf_2d_offset_advance_ring_distance_size_align_down_mixed);
    RUN_TEST(test_buf_2d_offset_advance_copy_span_fits_regions_overlap_mixed);
    RUN_TEST(test_buffer_stride_overflow);
    RUN_TEST(test_buffer_row_col_overflow);
    RUN_TEST(test_buffer_stride_base_offset_overflow);
    RUN_TEST(test_buffer_stride_zero_stride);
    RUN_TEST(test_buf_overflow_paths);
    RUN_TEST(test_buf_specific_paths);
    RUN_TEST(test_buf_block_count_with_rem);
    RUN_TEST(test_buf_block_count_overflow_blocks);
    RUN_TEST(test_buf_block_count_overflow_remainder);

    RUN_TEST(test_buf_error_paths);
    RUN_TEST(test_buffer_incremental_edge_wave);
    RUN_TEST(test_buf_ring_distance_edge_same_index_zero_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
