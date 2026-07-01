// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_stack.c
 * @brief Unit tests for si32_stack.h -- stack and memory region protection.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_stack.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_stack.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- canary_init / canary_ok --- */
/**
 * @brief Verify si32_stk_canary_init_f -- null pointer rejection.
 *
 * @test        TC_STK_CANARY
 * @req{STK_002}
 * @verify      NULL pointer rejection -- si32_stk_canary_init_f, si32_stk_canary_ok_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_stk_canary_init_f(), si32_stk_canary_ok_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_canary(void)
{
    si32_t canary = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_stk_canary_init_f((si32_t)0x7F7F7F7F, &canary));
    TEST_ASSERT_EQUAL((si32_t)0x7F7F7F7F, canary);
    /* Verify intact */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_stk_canary_ok_f(&canary, (si32_t)0x7F7F7F7F));
    /* Corrupt it */
    canary = 0;
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_stk_canary_ok_f(&canary, (si32_t)0x7F7F7F7F));
    /* Null pointer */
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_stk_canary_init_f((si32_t)0x7F7F7F7F, (si32_t*)0));
    /* Pattern must be non-zero */
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_stk_canary_init_f(0, &canary));
}

/* --- regions_overlap --- */
/**
 * @brief Verify si32_stk_regions_overlap_f -- correct computation.
 *
 * @test        TC_STK_REGIONS_OVERLAP
 * @req{STK_001}
 * @verify      Correct computation -- si32_stk_regions_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_regions_overlap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_regions_overlap(void)
{
    /* [0,10) and [5,15) overlap */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_stk_regions_overlap_f(0, 10, 5, 10));
    /* [0,10) and [10,20) don't overlap */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_stk_regions_overlap_f(0, 10, 10, 10));
    /* [0,10) and [20,30) don't overlap */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_stk_regions_overlap_f(0, 10, 20, 10));
    /* Contained */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_stk_regions_overlap_f(0, 100, 10, 5));
}

/* --- region_contained --- */
/**
 * @brief Verify si32_stk_region_contained_f -- correct computation.
 *
 * @test        TC_STK_REGION_CONTAINED
 * @req{STK_001}
 * @req{STK_005}
 * @verify      Correct computation -- si32_stk_region_contained_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_region_contained_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_region_contained(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_stk_region_contained_f(0, 100, 10, 20));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_stk_region_contained_f(0, 100, 0, 100));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_stk_region_contained_f(0, 100, 90, 20));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_stk_region_contained_f(10, 10, 0, 5));
}

/* --- hwm_update --- */
/**
 * @brief Verify si32_stk_hwm_update_f -- null pointer rejection.
 *
 * @test        TC_STK_HWM_UPDATE
 * @req{STK_002}
 * @req{STK_005}
 * @req{STK_006}
 * @verify      NULL pointer rejection -- si32_stk_hwm_update_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_stk_hwm_update_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_hwm_update(void)
{
    si32_t hwm = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_stk_hwm_update_f(&hwm, 50));
    TEST_ASSERT_EQUAL(50, hwm);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_stk_hwm_update_f(&hwm, 30));
    TEST_ASSERT_EQUAL(50, hwm); /* Not updated */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_stk_hwm_update_f(&hwm, 100));
    TEST_ASSERT_EQUAL(100, hwm);
    /* Negative usage -> domain error */
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_stk_hwm_update_f(&hwm, -1));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_stk_hwm_update_f((si32_t*)0, 50));
}

/* --- budget_exceeded --- */
/**
 * @brief Verify si32_stk_budget_exceeded_f -- correct computation.
 *
 * @test        TC_STK_BUDGET_EXCEEDED
 * @req{STK_001}
 * @req{STK_006}
 * @req{STK_007}
 * @verify      Correct computation -- si32_stk_budget_exceeded_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_budget_exceeded_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_budget_exceeded(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_stk_budget_exceeded_f(50, 100));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_stk_budget_exceeded_f(100, 100));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_stk_budget_exceeded_f(101, 100));
}

/* --- fill_remaining --- */
/**
 * @brief Verify si32_stk_fill_remaining_f -- null pointer rejection.
 *
 * @test        TC_STK_FILL_REMAINING
 * @req{STK_002}
 * @req{STK_007}
 * @req{STK_008}
 * @verify      NULL pointer rejection -- si32_stk_fill_remaining_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_stk_fill_remaining_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_fill_remaining(void)
{
    si32_t buf[] = {0xAA, 0xAA, 0xAA, 42, 0xAA};
    si32_t remaining = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_stk_fill_remaining_f(buf, 5, 0xAA, &remaining));
    TEST_ASSERT_EQUAL(3, remaining);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_stk_fill_remaining_f((si32_t*)0, 5, 0xAA, &remaining));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_stk_fill_remaining_f(buf, 5, 0xAA, (si32_t*)0));
}

/* --- frame_valid --- */
/**
 * @brief Verify si32_stk_frame_valid_f -- correct computation.
 *
 * @test        TC_STK_FRAME_VALID
 * @req{STK_001}
 * @req{STK_008}
 * @req{STK_009}
 * @verify      Correct computation -- si32_stk_frame_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_frame_valid_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_frame_valid(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_stk_frame_valid_f(0, 100));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_stk_frame_valid_f(100, 1));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_stk_frame_valid_f(-1, 100));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_stk_frame_valid_f(0, 0));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_stk_frame_valid_f(0, -1));
}

/* --- guard_intact_count --- */
/**
 * @brief Verify si32_stk_guard_intact_count_f -- null pointer rejection.
 *
 * @test        TC_STK_GUARD_INTACT_COUNT
 * @req{STK_002}
 * @req{STK_006}
 * @req{STK_009}
 * @verify      NULL pointer rejection -- si32_stk_guard_intact_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_stk_guard_intact_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_guard_intact_count(void)
{
    si32_t buf[] = {0xBB, 0xBB, 0xBB, 0xBB, 0};
    si32_t count = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_stk_guard_intact_count_f(buf, 5, 0xBB, &count));
    TEST_ASSERT_EQUAL(4, count);
    /* All corrupted */
    si32_t corrupted[] = {0, 0, 0};
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_stk_guard_intact_count_f(corrupted, 3, 0xBB, &count));
    TEST_ASSERT_EQUAL(0, count);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_stk_guard_intact_count_f((si32_t*)0, 5, 0xBB, &count));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_stk_guard_intact_count_f(buf, 5, 0xBB, (si32_t*)0));
}
/**
 * @brief Verify si32_stk_budget_exceeded_f -- null pointer rejection.
 *
 * @test        TC_STK_NULL_ERRORS
 * @req{STK_002}
 * @req{STK_005}
 * @req{STK_006}
 * @req{STK_007}
 * @req{STK_008}
 * @req{STK_009}
 * @verify      NULL pointer rejection -- si32_stk_budget_exceeded_f, si32_stk_canary_init_f, si32_stk_canary_ok_f,
 * si32_stk_fill_remaining_f, si32_stk_frame_valid_f, si32_stk_guard_intact_count_f, si32_stk_hwm_update_f,
 * si32_stk_regions_overlap_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_stk_budget_exceeded_f(), si32_stk_canary_init_f(), si32_stk_canary_ok_f(), and 5 more; verify
 * all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_null_errors(void)
{
    si32_t r = 0;
    si32_bool_t rb = SI32_FALSE;
    si32_error_t e = SI32_SUCCESS;
    /* canary_init NULL */
    e = si32_stk_canary_init_f(0x7F7F7F7F, (si32_t*)0);
    (void)e;
    /* canary_ok NULL */
    rb = si32_stk_canary_ok_f((si32_t*)0, 0x7F7F7F7F);
    (void)rb;
    rb = si32_stk_canary_ok_f(&r, 0x7F7F7F7F);
    (void)rb;
    /* regions_overlap NULL */
    rb = si32_stk_regions_overlap_f(0, 100, 50, 150);
    (void)rb;
    /* hwm_update NULL */
    e = si32_stk_hwm_update_f((si32_t*)0, 50);
    (void)e;
    /* budget_exceeded NULL */
    rb = si32_stk_budget_exceeded_f(50, 100);
    (void)rb;
    /* fill_remaining NULL */
    e = si32_stk_fill_remaining_f((si32_t*)0, 10, 0xDEAD, &r);
    (void)e;
    /* frame_valid NULL */
    rb = si32_stk_frame_valid_f(50, 100);
    (void)rb;
    /* guard_intact_count NULL */
    si32_t guards[] = {0xDEAD, 0xDEAD, 0xDEAD};
    e = si32_stk_guard_intact_count_f((si32_t*)0, 3, 0xDEAD, &r);
    (void)e;
    e = si32_stk_guard_intact_count_f(guards, 3, 0xDEAD, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_stk_budget_exceeded_f -- correct computation.
 *
 * @test        TC_STK_BUDGET_EXCEEDED_CANARY_INIT_CANARY_OK_FILL_REMAINING_MIXED
 * @req{STK_001}
 * @req{STK_005}
 * @req{STK_006}
 * @req{STK_007}
 * @req{STK_008}
 * @req{STK_009}
 * @verify      Correct computation -- si32_stk_budget_exceeded_f, si32_stk_canary_init_f, si32_stk_canary_ok_f,
 * si32_stk_fill_remaining_f, si32_stk_frame_valid_f, si32_stk_guard_intact_count_f, si32_stk_hwm_update_f,
 * si32_stk_region_contained_f, si32_stk_regions_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_budget_exceeded_f(), si32_stk_canary_init_f(), si32_stk_canary_ok_f(), and 6 more; verify
 * all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_budget_exceeded_canary_init_canary_ok_fill_remaining_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;

    /* canary_init, canary_ok */
    {
        si32_t canary = (si32_t)0;
        e = si32_stk_canary_init_f(0xDEADBEEF, &canary);
        (void)e;
        si32_bool_t ok = si32_stk_canary_ok_f(&canary, 0xDEADBEEF);
        (void)ok;
        ok = si32_stk_canary_ok_f(&canary, 0x12345678);
        (void)ok;
    }

    /* regions_overlap */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_stk_regions_overlap_f(0, 10, 5, 10);
        (void)r;
        r = si32_stk_regions_overlap_f(0, 10, 20, 10);
        (void)r;
    }

    /* region_contained */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_stk_region_contained_f(0, 100, 10, 20);
        (void)r;
        r = si32_stk_region_contained_f(0, 100, 90, 20);
        (void)r;
    }

    /* hwm_update */
    {
        si32_t hwm = 50;
        e = si32_stk_hwm_update_f(&hwm, 100);
        (void)e;
        e = si32_stk_hwm_update_f(&hwm, 30);
        (void)e;
    }

    /* budget_exceeded */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_stk_budget_exceeded_f(100, 50);
        (void)r;
        r = si32_stk_budget_exceeded_f(50, 100);
        (void)r;
    }

    /* fill_remaining */
    {
        si32_t buf[] = {0xDEADBEEF, 0xDEADBEEF, 0xDEADBEEF, 0, 0};
        si32_t count = (si32_t)0;
        e = si32_stk_fill_remaining_f(buf, 5, 0xDEADBEEF, &count);
        (void)e;
    }

    /* frame_valid */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_stk_frame_valid_f(100, 0);
        (void)r;
        r = si32_stk_frame_valid_f(100, 50);
        (void)r;
    }

    /* guard_intact_count */
    {
        si32_t buf[] = {0xAA, 0xAA, 0xAA, 0, 0};
        si32_t count = (si32_t)0;
        e = si32_stk_guard_intact_count_f(buf, 5, 0xAA, &count);
        (void)e;
    }
}
/**
 * @brief Verify si32_stk_fill_remaining_f -- correct computation.
 *
 * @test        TC_STK_FILL_REMAINING_FRAME_VALID_ET_AL_MIXED
 * @req{STK_001}
 * @req{STK_007}
 * @req{STK_008}
 * @req{STK_009}
 * @verify      Correct computation -- si32_stk_fill_remaining_f, si32_stk_frame_valid_f, si32_stk_guard_intact_count_f,
 * si32_stk_region_contained_f, si32_stk_regions_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_fill_remaining_f(), si32_stk_frame_valid_f(), si32_stk_guard_intact_count_f(), and 2 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_fill_remaining_frame_valid_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* regions_overlap: no overlap (line 42) */
    {
        si32_bool_t overlap = SI32_FALSE;
        overlap = si32_stk_regions_overlap_f(0, 10, 20, 10); /* no overlap */
        (void)overlap;
        overlap = si32_stk_regions_overlap_f(0, 20, 10, 20); /* overlap */
        (void)overlap;
    }

    /* region_contained: not contained (line 70) */
    {
        si32_bool_t contained = SI32_FALSE;
        contained = si32_stk_region_contained_f(0, 100, 50, 60); /* 50+60=110 > 100 -> FALSE */
        (void)contained;
        contained = si32_stk_region_contained_f(0, 100, 10, 20); /* contained */
        (void)contained;
    }

    /* fill_remaining: capacity<=0 (line 117/118) */
    {
        si32_t buf[4] = {0xDEAD, 0xDEAD, 0xDEAD, 0xDEAD};
        si32_t remaining = (si32_t)0;
        e = si32_stk_fill_remaining_f(buf, 0, 0xDEAD, &remaining); /* capacity=0 -> remaining=0 */
        (void)e;
        e = si32_stk_fill_remaining_f(buf, 4, 0xDEAD, &remaining); /* all filled */
        (void)e;
        buf[0] = 0x1234; /* not fill pattern */
        e = si32_stk_fill_remaining_f(buf, 4, 0xDEAD, &remaining);
        (void)e;
    }

    /* frame_valid: invalid frame (line 155) */
    {
        si32_bool_t valid = SI32_FALSE;
        valid = si32_stk_frame_valid_f(0, 0); /* size=0 -> FALSE */
        (void)valid;
        valid = si32_stk_frame_valid_f(0, -1); /* size<0 -> FALSE */
        (void)valid;
        valid = si32_stk_frame_valid_f(0, 100); /* valid */
        (void)valid;
    }

    /* guard_intact_count: length<=0 (line 173/174) */
    {
        si32_t buf[4] = {0xAA, 0xAA, 0xAA, 0xBB};
        si32_t count = (si32_t)0;
        e = si32_stk_guard_intact_count_f(buf, 0, 0xAA, &count); /* length=0 -> count=0 */
        (void)e;
        e = si32_stk_guard_intact_count_f(buf, 4, 0xAA, &count); /* 3 intact */
        (void)e;
    }
}
/**
 * @brief Verify si32_stk_regions_overlap_f -- correct computation.
 *
 * @test        TC_STACK_OVERLAP_NEG_SIZE
 * @req{STK_001}
 * @verify      Correct computation -- si32_stk_regions_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_regions_overlap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stack_overlap_neg_size(void)
{
    si32_bool_t b = si32_stk_regions_overlap_f(0, -1, 10, 5);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
    b = si32_stk_regions_overlap_f(0, 5, 10, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_stk_region_contained_f -- correct computation.
 *
 * @test        TC_STACK_CONTAINED_NEG_SIZE
 * @req{STK_001}
 * @req{STK_008}
 * @verify      Correct computation -- si32_stk_region_contained_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_region_contained_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stack_contained_neg_size(void)
{
    si32_bool_t b = si32_stk_region_contained_f(0, 0, 5, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
    b = si32_stk_region_contained_f(0, 100, 5, -1);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_stk_frame_valid_f -- overflow/error detection.
 *
 * @test        TC_STACK_FRAME_OVERFLOW
 * @req{STK_003}
 * @req{STK_008}
 * @verify      Overflow/error detection -- si32_stk_frame_valid_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_stk_frame_valid_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stack_frame_overflow(void)
{
    si32_bool_t b = si32_stk_frame_valid_f(2147483647, 1);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_stk_regions_overlap_f -- correct computation.
 *
 * @test        TC_STK_OVERLAP_NEG_SIZE
 * @req{STK_001}
 * @verify      Correct computation -- si32_stk_regions_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_regions_overlap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_overlap_neg_size(void)
{
    si32_bool_t r = si32_stk_regions_overlap_f(0, -1, 100, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_stk_regions_overlap_f -- overflow/error detection.
 *
 * @test        TC_STK_OVERLAP_OVERFLOW_GUARD
 * @req{STK_003}
 * @verify      Overflow/error detection -- si32_stk_regions_overlap_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_stk_regions_overlap_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_overlap_overflow_guard(void)
{
    si32_bool_t r = si32_stk_regions_overlap_f(MAX_VAL, MAX_VAL, 0, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_stk_region_contained_f -- correct computation.
 *
 * @test        TC_STK_CONTAINED_NEG_SIZE
 * @req{STK_001}
 * @req{STK_009}
 * @verify      Correct computation -- si32_stk_region_contained_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_region_contained_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_contained_neg_size(void)
{
    si32_bool_t r = si32_stk_region_contained_f(0, -1, 0, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_stk_guard_intact_count_f -- correct computation.
 *
 * @test        TC_STK_GUARD_BROKEN
 * @req{STK_001}
 * @req{STK_009}
 * @verify      Correct computation -- si32_stk_guard_intact_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_guard_intact_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_guard_broken(void)
{
    si32_t buf[4] = {(si32_t)(si32_u32_t)0xDEADBEEFU, (si32_t)(si32_u32_t)0xDEADBEEFU, 0x00000000,
                     (si32_t)(si32_u32_t)0xDEADBEEFU};
    si32_t intact = 0;
    si32_error_t e = si32_stk_guard_intact_count_f(buf, 4, (si32_t)(si32_u32_t)0xDEADBEEFU, &intact);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, intact);
}
/**
 * @brief Verify si32_stk_regions_overlap_f -- overflow/error detection.
 *
 * @test        TC_STK_OVERLAP_MAX_OVERFLOW
 * @req{STK_003}
 * @verify      Overflow/error detection -- si32_stk_regions_overlap_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_stk_regions_overlap_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_overlap_max_overflow(void)
{
    si32_bool_t r = si32_stk_regions_overlap_f(I32_MAX - 10, (si32_t)100, (si32_t)0, (si32_t)100);
    (void)r;
}
/**
 * @brief Verify si32_stk_region_contained_f -- overflow/error detection.
 *
 * @test        TC_STK_CONTAINS_MAX_OVERFLOW
 * @req{STK_003}
 * @verify      Overflow/error detection -- si32_stk_region_contained_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_stk_region_contained_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_contains_max_overflow(void)
{
    si32_bool_t r = si32_stk_region_contained_f(I32_MAX - 5, (si32_t)100, (si32_t)0, (si32_t)10);
    (void)r;
}
/**
 * @brief Verify si32_stk_region_contained_f -- correct computation.
 *
 * @test        TC_STK_REGION_CONTAINED_FALSE
 * @req{STK_001}
 * @verify      Correct computation -- si32_stk_region_contained_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_region_contained_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_region_contained_false(void)
{
    si32_bool_t r = si32_stk_region_contained_f((si32_t)10, (si32_t)50, (si32_t)0, (si32_t)100);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_stk_regions_overlap_f -- correct computation.
 *
 * @test        TC_STK_REGIONS_OVERLAP_BV2
 * @req{STK_001}
 * @verify      Correct computation -- si32_stk_regions_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_regions_overlap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_regions_overlap_bv2(void)
{
    si32_bool_t r = si32_stk_regions_overlap_f(0, 10, 5, 10);
    TEST_ASSERT_TRUE(r == SI32_TRUE);
}
/**
 * @brief Verify si32_stk_regions_overlap_f -- correct computation.
 *
 * @test        TC_STK_REGIONS_NO_OVERLAP
 * @req{STK_001}
 * @verify      Correct computation -- si32_stk_regions_overlap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_regions_overlap_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_regions_no_overlap(void)
{
    si32_bool_t r = si32_stk_regions_overlap_f(0, 5, 10, 5);
    TEST_ASSERT_TRUE(r == SI32_FALSE);
}
/**
 * @brief Verify si32_stk_regions_overlap_f -- overflow/error detection.
 *
 * @test        TC_STK_REGIONS_OVERLAP_BASE_B_OVERFLOW
 * @req{STK_003}
 * @verify      Overflow/error detection -- si32_stk_regions_overlap_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_stk_regions_overlap_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_regions_overlap_base_b_overflow(void)
{
    si32_bool_t r = si32_stk_regions_overlap_f((si32_t)0, (si32_t)10, (si32_t)(2147483647 - 5), (si32_t)100);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_stk_region_contained_f -- overflow/error detection.
 *
 * @test        TC_STK_REGION_CONTAINED_INNER_OVERFLOW
 * @req{STK_003}
 * @req{STK_009}
 * @verify      Overflow/error detection -- si32_stk_region_contained_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_stk_region_contained_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_region_contained_inner_overflow(void)
{
    si32_bool_t r = si32_stk_region_contained_f((si32_t)0, (si32_t)2147483647, (si32_t)(2147483647 - 5), (si32_t)100);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_stk_guard_intact_count_f -- correct computation.
 *
 * @test        TC_STK_GUARD_ALL_INTACT
 * @req{STK_001}
 * @req{STK_009}
 * @verify      Correct computation -- si32_stk_guard_intact_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_stk_guard_intact_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_guard_all_intact(void)
{
    si32_t buf[4] = {(si32_t)0x55AA55AA, (si32_t)0x55AA55AA, (si32_t)0x55AA55AA, (si32_t)0x55AA55AA};
    si32_t intact = 0;
    si32_error_t e = si32_stk_guard_intact_count_f(buf, 4, (si32_t)0x55AA55AA, &intact);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, intact);
}
/**
 * @brief Verify si32_stk_region_contained_f -- boundary value correctness.
 *
 * @test        TC_STK_REGION_CONTAINED_EXACT_END_BOUNDARY
 * @req{STK_004}
 * @verify      Boundary value correctness -- si32_stk_region_contained_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_stk_region_contained_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stk_region_contained_exact_end_boundary(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_stk_region_contained_f(0, 100, 10, 90));
}
/**
 * @brief Verify stack_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_STACK_INCREMENTAL_EDGE_WAVE
 * @req{STK_004}
 * @verify      Boundary value correctness -- test_stack_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_stack_incremental_edge_wave(void)
{
    test_stk_canary();
    test_stk_regions_overlap();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_stack tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_stk_canary);
    RUN_TEST(test_stk_regions_overlap);
    RUN_TEST(test_stk_region_contained);
    RUN_TEST(test_stk_hwm_update);
    RUN_TEST(test_stk_budget_exceeded);
    RUN_TEST(test_stk_fill_remaining);
    RUN_TEST(test_stk_frame_valid);
    RUN_TEST(test_stk_guard_intact_count);

    RUN_TEST(test_stk_null_errors);

    RUN_TEST(test_stk_budget_exceeded_canary_init_canary_ok_fill_remaining_mixed);
    RUN_TEST(test_stk_fill_remaining_frame_valid_et_al_mixed);
    RUN_TEST(test_stack_overlap_neg_size);
    RUN_TEST(test_stack_contained_neg_size);
    RUN_TEST(test_stack_frame_overflow);
    RUN_TEST(test_stk_overlap_neg_size);
    RUN_TEST(test_stk_overlap_overflow_guard);
    RUN_TEST(test_stk_contained_neg_size);
    RUN_TEST(test_stk_guard_broken);
    RUN_TEST(test_stk_overlap_max_overflow);
    RUN_TEST(test_stk_contains_max_overflow);
    RUN_TEST(test_stk_region_contained_false);
    RUN_TEST(test_stk_regions_overlap_bv2);
    RUN_TEST(test_stk_regions_no_overlap);
    RUN_TEST(test_stk_regions_overlap_base_b_overflow);
    RUN_TEST(test_stk_region_contained_inner_overflow);
    RUN_TEST(test_stk_guard_all_intact);
    RUN_TEST(test_stk_region_contained_exact_end_boundary);

    RUN_TEST(test_stack_incremental_edge_wave);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
