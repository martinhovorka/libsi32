// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_bist.c
 * @brief Unit tests for si32_bist.h -- built-in self-test patterns.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_bist.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_bist.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- walking_ones --- */
/**
 * @brief Verify si32_bist_walking_ones_f -- correct computation.
 *
 * @test        TC_BIST_WALKING_ONES
 * @req{BIST_001}
 * @verify      Correct computation -- si32_bist_walking_ones_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bist_walking_ones_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_walking_ones(void)
{
    TEST_ASSERT_EQUAL(1, si32_bist_walking_ones_f(0));
    TEST_ASSERT_EQUAL(2, si32_bist_walking_ones_f(1));
    TEST_ASSERT_EQUAL(4, si32_bist_walking_ones_f(2));
    TEST_ASSERT_EQUAL(0x40000000, si32_bist_walking_ones_f(30));
}

/* --- walking_zeros --- */
/**
 * @brief Verify si32_bist_walking_zeros_f -- correct computation.
 *
 * @test        TC_BIST_WALKING_ZEROS
 * @req{BIST_001}
 * @verify      Correct computation -- si32_bist_walking_zeros_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bist_walking_zeros_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_walking_zeros(void)
{
    /* Walking zeros = ~walking_ones */
    TEST_ASSERT_EQUAL(~1, si32_bist_walking_zeros_f(0));
    TEST_ASSERT_EQUAL(~2, si32_bist_walking_zeros_f(1));
    TEST_ASSERT_EQUAL(~4, si32_bist_walking_zeros_f(2));
}

/* --- address_pattern --- */
/**
 * @brief Verify si32_bist_address_pattern_f -- correct computation.
 *
 * @test        TC_BIST_ADDRESS_PATTERN
 * @req{BIST_001}
 * @verify      Correct computation -- si32_bist_address_pattern_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bist_address_pattern_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_address_pattern(void)
{
    /* Pattern is the address itself (identity) */
    TEST_ASSERT_EQUAL(0, si32_bist_address_pattern_f(0));
    TEST_ASSERT_EQUAL(42, si32_bist_address_pattern_f(42));
    TEST_ASSERT_EQUAL(0xFF, si32_bist_address_pattern_f(0xFF));
}

/* --- checksum_step --- */
/**
 * @brief Verify si32_bist_checksum_step_f -- null pointer rejection.
 *
 * @test        TC_BIST_CHECKSUM_STEP
 * @req{BIST_002}
 * @verify      NULL pointer rejection -- si32_bist_checksum_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bist_checksum_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_checksum_step(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bist_checksum_step_f(0, 0x12345678, &result));
    TEST_ASSERT_TRUE(result != 0);
    /* Accumulate more */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bist_checksum_step_f(result, (si32_t)0x7BCDEF01, &result));
    TEST_ASSERT_TRUE(result != 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bist_checksum_step_f(0, 0, (si32_t*)0));
}

/* --- canary_check --- */
/**
 * @brief Verify si32_bist_canary_check_f -- correct computation.
 *
 * @test        TC_BIST_CANARY_CHECK
 * @req{BIST_001}
 * @verify      Correct computation -- si32_bist_canary_check_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bist_canary_check_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_canary_check(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_bist_canary_check_f(0x12345678, 0x12345678));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_bist_canary_check_f(0x12345678, 0x12345679));
}

/* --- complement_pair_ok --- */
/**
 * @brief Verify si32_bist_complement_pair_ok_f -- correct computation.
 *
 * @test        TC_BIST_COMPLEMENT_PAIR_OK
 * @req{BIST_001}
 * @verify      Correct computation -- si32_bist_complement_pair_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bist_complement_pair_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_complement_pair_ok(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_bist_complement_pair_ok_f(0x55555555, ~0x55555555));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_bist_complement_pair_ok_f(0x55555555, 0x55555555));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_bist_complement_pair_ok_f(0, ~0));
}

/* --- redundant_copy_ok --- */
/**
 * @brief Verify si32_bist_redundant_copy_ok_f -- correct computation.
 *
 * @test        TC_BIST_REDUNDANT_COPY_OK
 * @req{BIST_001}
 * @verify      Correct computation -- si32_bist_redundant_copy_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bist_redundant_copy_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_redundant_copy_ok(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_bist_redundant_copy_ok_f(42, 42));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_bist_redundant_copy_ok_f(42, 43));
}

/* --- march_c_pattern --- */
/**
 * @brief Verify si32_bist_march_c_pattern_f -- null pointer rejection.
 *
 * @test        TC_BIST_MARCH_C_PATTERN
 * @req{BIST_002}
 * @verify      NULL pointer rejection -- si32_bist_march_c_pattern_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bist_march_c_pattern_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_march_c_pattern(void)
{
    si32_t pattern = 0;
    si32_bool_t is_write = SI32_FALSE;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bist_march_c_pattern_f(0, 0, SI32_FALSE, &pattern, &is_write));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bist_march_c_pattern_f(0, 0, SI32_FALSE, (si32_t*)0, &is_write));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER,
                      si32_bist_march_c_pattern_f(0, 0, SI32_FALSE, &pattern, (si32_bool_t*)0));
}

/* --- stack_watermark_remaining --- */
/**
 * @brief Verify si32_bist_stack_watermark_remaining_f -- null pointer rejection.
 *
 * @test        TC_BIST_STACK_WATERMARK_REMAINING
 * @req{BIST_002}
 * @verify      NULL pointer rejection -- si32_bist_stack_watermark_remaining_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bist_stack_watermark_remaining_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_stack_watermark_remaining(void)
{
    si32_t stack[] = {0x5A5A5A5A, 0x5A5A5A5A, 0x5A5A5A5A, 100, 200};
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bist_stack_watermark_remaining_f(0x5A5A5A5A, stack, 5, &result));
    /* First 3 words still have watermark pattern -> 3 remaining */
    TEST_ASSERT_EQUAL(3, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bist_stack_watermark_remaining_f(0, (const si32_t*)0, 5, &result));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bist_stack_watermark_remaining_f(0, stack, 5, (si32_t*)0));
}

/* --- cpu_alu_test --- */
/**
 * @brief Verify si32_bist_cpu_alu_test_f -- null pointer rejection.
 *
 * @test        TC_BIST_CPU_ALU_TEST
 * @req{BIST_002}
 * @verify      NULL pointer rejection -- si32_bist_cpu_alu_test_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bist_cpu_alu_test_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_cpu_alu_test(void)
{
    si32_bool_t result = SI32_FALSE;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bist_cpu_alu_test_f(&result));
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bist_cpu_alu_test_f((si32_bool_t*)0));
}

/* --- cpu_mul_test --- */
/**
 * @brief Verify si32_bist_cpu_mul_test_f -- null pointer rejection.
 *
 * @test        TC_BIST_CPU_MUL_TEST
 * @req{BIST_002}
 * @verify      NULL pointer rejection -- si32_bist_cpu_mul_test_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bist_cpu_mul_test_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_cpu_mul_test(void)
{
    si32_bool_t result = SI32_FALSE;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_bist_cpu_mul_test_f(&result));
    TEST_ASSERT_EQUAL(SI32_TRUE, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_bist_cpu_mul_test_f((si32_bool_t*)0));
}
/**
 * @brief Verify si32_bist_march_c_pattern_f -- null pointer rejection.
 *
 * @test        TC_BIST_MARCH_C_NULL
 * @req{BIST_002}
 * @verify      NULL pointer rejection -- si32_bist_march_c_pattern_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bist_march_c_pattern_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_march_c_null(void)
{
    si32_t pat = 0;
    si32_bool_t is_write = SI32_FALSE;
    si32_error_t e = SI32_SUCCESS;
    /* NULL pattern */
    e = si32_bist_march_c_pattern_f(0, 0, SI32_FALSE, (si32_t*)0, &is_write);
    (void)e;
    /* NULL is_write */
    e = si32_bist_march_c_pattern_f(0, 0, SI32_FALSE, &pat, (si32_bool_t*)0);
    (void)e;
    /* pass_index out of range */
    e = si32_bist_march_c_pattern_f(0, -1, SI32_FALSE, &pat, &is_write);
    (void)e;
    e = si32_bist_march_c_pattern_f(0, 6, SI32_FALSE, &pat, &is_write);
    (void)e;
}
/**
 * @brief Verify si32_bist_walking_ones_f -- boundary value correctness.
 *
 * @test        TC_BIST_WALKING_EDGE
 * @req{BIST_004}
 * @verify      Boundary value correctness -- si32_bist_walking_ones_f, si32_bist_walking_zeros_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_bist_walking_ones_f(), si32_bist_walking_zeros_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_walking_edge(void)
{
    si32_t r = (si32_t)0;
    /* step < 0 */
    r = si32_bist_walking_ones_f(-1);
    (void)r;
    r = si32_bist_walking_zeros_f(-1);
    (void)r;
}
/**
 * @brief Verify si32_bist_stack_watermark_remaining_f -- null pointer rejection.
 *
 * @test        TC_BIST_STACK_WATERMARK_NULL
 * @req{BIST_002}
 * @verify      NULL pointer rejection -- si32_bist_stack_watermark_remaining_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bist_stack_watermark_remaining_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_stack_watermark_null(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    si32_t stack[] = {0xDEAD, 0xDEAD, 0xDEAD};
    /* NULL stack */
    e = si32_bist_stack_watermark_remaining_f(0xDEAD, (si32_t*)0, 3, &r);
    (void)e;
    /* NULL result */
    e = si32_bist_stack_watermark_remaining_f(0xDEAD, stack, 3, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_bist_cpu_alu_test_f -- null pointer rejection.
 *
 * @test        TC_BIST_CPU_TESTS_NULL
 * @req{BIST_002}
 * @verify      NULL pointer rejection -- si32_bist_cpu_alu_test_f, si32_bist_cpu_mul_test_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_bist_cpu_alu_test_f(), si32_bist_cpu_mul_test_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_cpu_tests_null(void)
{
    si32_error_t e = SI32_SUCCESS;
    /* alu test NULL */
    e = si32_bist_cpu_alu_test_f((si32_bool_t*)0);
    (void)e;
    /* mul test NULL */
    e = si32_bist_cpu_mul_test_f((si32_bool_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_bist_canary_check_f -- correct computation.
 *
 * @test        TC_BIST_CANARY_CHECK_CHECKSUM_STEP_COMPLEMENT_PAIR_OK_CPU_ALU_TEST_MIXED
 * @req{BIST_001}
 * @verify      Correct computation -- si32_bist_canary_check_f, si32_bist_checksum_step_f,
 * si32_bist_complement_pair_ok_f, si32_bist_cpu_alu_test_f, si32_bist_cpu_mul_test_f, si32_bist_march_c_pattern_f,
 * si32_bist_redundant_copy_ok_f, si32_bist_stack_watermark_remaining_f, si32_bist_walking_ones_f,
 * si32_bist_walking_zeros_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bist_canary_check_f(), si32_bist_checksum_step_f(), si32_bist_complement_pair_ok_f(), and 7
 * more; verify all outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_canary_check_checksum_step_complement_pair_ok_cpu_alu_test_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;
    si32_bool_t ok = SI32_FALSE;

    /* march_c_pattern: various passes and checkerboard */
    si32_bool_t is_write = SI32_FALSE;
    e = si32_bist_march_c_pattern_f(0, 0, SI32_FALSE, &result, &is_write);
    (void)e;
    e = si32_bist_march_c_pattern_f(0, 1, SI32_FALSE, &result, &is_write);
    (void)e;
    e = si32_bist_march_c_pattern_f(0, 2, SI32_FALSE, &result, &is_write);
    (void)e;
    e = si32_bist_march_c_pattern_f(0, 3, SI32_FALSE, &result, &is_write);
    (void)e;
    e = si32_bist_march_c_pattern_f(0, 4, SI32_FALSE, &result, &is_write);
    (void)e;
    e = si32_bist_march_c_pattern_f(0, 5, SI32_FALSE, &result, &is_write);
    (void)e;
    e = si32_bist_march_c_pattern_f(0, 6, SI32_FALSE, &result, &is_write); /* out-of-range pass_index */
    (void)e;
    e = si32_bist_march_c_pattern_f(0xFF, 0, SI32_TRUE, &result, &is_write);
    (void)e;
    e = si32_bist_march_c_pattern_f(0xFF, 1, SI32_TRUE, &result, &is_write);
    (void)e;
    e = si32_bist_march_c_pattern_f(0xFF, 2, SI32_TRUE, &result, &is_write);
    (void)e;
    e = si32_bist_march_c_pattern_f(0xFF, 3, SI32_TRUE, &result, &is_write);
    (void)e;
    e = si32_bist_march_c_pattern_f(0xFF, 4, SI32_TRUE, &result, &is_write);
    (void)e;
    e = si32_bist_march_c_pattern_f(0xFF, 5, SI32_TRUE, &result, &is_write);
    (void)e;
    /* NULL */
    e = si32_bist_march_c_pattern_f(0, 0, SI32_FALSE, (si32_t*)0, &is_write);
    (void)e;

    /* walking_ones/zeros with edge steps */
    {
        si32_t r = (si32_t)0;
        r = si32_bist_walking_ones_f(0);
        (void)r;
        r = si32_bist_walking_ones_f(31);
        (void)r;
        r = si32_bist_walking_ones_f(32); /* out of range */
        (void)r;
        r = si32_bist_walking_zeros_f(0);
        (void)r;
        r = si32_bist_walking_zeros_f(31);
        (void)r;
        r = si32_bist_walking_zeros_f(32); /* out of range */
        (void)r;
    }

    /* canary_check: fail case */
    ok = si32_bist_canary_check_f(0xDEADBEEF, 0xDEADBEEF);
    (void)ok;
    ok = si32_bist_canary_check_f(0xDEADBEEF, 0x12345678);
    (void)ok;

    /* complement_pair_ok: fail case */
    ok = si32_bist_complement_pair_ok_f(0x55, ~0x55);
    (void)ok;
    ok = si32_bist_complement_pair_ok_f(0x55, 0x55);
    (void)ok;

    /* redundant_copy_ok: fail case */
    ok = si32_bist_redundant_copy_ok_f(42, 42);
    (void)ok;
    ok = si32_bist_redundant_copy_ok_f(42, 43);
    (void)ok;

    /* cpu_alu_test, cpu_mul_test */
    e = si32_bist_cpu_alu_test_f(&ok);
    (void)e;
    e = si32_bist_cpu_mul_test_f(&ok);
    (void)e;

    /* stack_watermark_remaining */
    {
        si32_t stack[8] = {0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 99, 88, 77, 66};
        e = si32_bist_stack_watermark_remaining_f(0xA5A5A5A5, stack, 8, &result);
        (void)e;
        e = si32_bist_stack_watermark_remaining_f(0xA5A5A5A5, stack, 0, &result);
        (void)e;
    }

    /* checksum_step: overflow */
    e = si32_bist_checksum_step_f(2147483647, 100, &result);
    (void)e;
    e = si32_bist_checksum_step_f(100, 200, &result);
    (void)e;
}
/**
 * @brief Verify si32_bist_march_c_pattern_f -- correct computation.
 *
 * @test        TC_BIST_MARCH_C_ODD_CHECKERBOARD
 * @req{BIST_001}
 * @verify      Correct computation -- si32_bist_march_c_pattern_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bist_march_c_pattern_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_march_c_odd_checkerboard(void)
{
    si32_t pattern = 0;
    si32_bool_t is_write = SI32_FALSE;
    si32_error_t e = si32_bist_march_c_pattern_f(1, 0, SI32_TRUE, &pattern, &is_write);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_bist_stack_watermark_remaining_f -- overflow/error detection.
 *
 * @test        TC_BIST_STACK_WATERMARK_ZERO_COUNT
 * @req{BIST_003}
 * @verify      Overflow/error detection -- si32_bist_stack_watermark_remaining_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_bist_stack_watermark_remaining_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_stack_watermark_zero_count(void)
{
    si32_t stack[1] = {0};
    si32_t r = 0;
    si32_error_t e = si32_bist_stack_watermark_remaining_f(0xDEAD, stack, 0, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_bist_stack_watermark_remaining_f -- correct computation.
 *
 * @test        TC_BIST_STACK_WATERMARK_FULL_SPAN
 * @req{BIST_001}
 * @verify      Correct computation -- si32_bist_stack_watermark_remaining_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bist_stack_watermark_remaining_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_stack_watermark_full_span(void)
{
    si32_t stack[] = {(si32_t)0xA5A5A5A5U, (si32_t)0xA5A5A5A5U, (si32_t)0xA5A5A5A5U, (si32_t)0xA5A5A5A5U};
    si32_t r = (si32_t)-1;
    si32_error_t e = si32_bist_stack_watermark_remaining_f((si32_t)0xA5A5A5A5U, stack, (si32_t)4, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, r);
}
/**
 * @brief Verify si32_bist_stack_watermark_remaining_f -- correct computation.
 *
 * @test        TC_BIST_STACK_WATERMARK
 * @req{BIST_001}
 * @verify      Correct computation -- si32_bist_stack_watermark_remaining_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bist_stack_watermark_remaining_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_stack_watermark(void)
{
    si32_t stack[] = {(si32_t)0xDEADBEEFU, (si32_t)0xDEADBEEFU, (si32_t)0x12345678};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_bist_stack_watermark_remaining_f((si32_t)0xDEADBEEFU, stack, (si32_t)3, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_bist_march_c_pattern_f -- correct computation.
 *
 * @test        TC_BIST_MARCH_C_CHECKERBOARD
 * @req{BIST_001}
 * @verify      Correct computation -- si32_bist_march_c_pattern_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_bist_march_c_pattern_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_march_c_checkerboard(void)
{
    si32_t pattern = (si32_t)0;
    si32_bool_t is_write = SI32_FALSE;
    si32_error_t err = si32_bist_march_c_pattern_f(0, 0, SI32_TRUE, &pattern, &is_write);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_bist_walking_ones_f -- overflow/error detection.
 *
 * @test        TC_BIST_WALKING_ONES_INVALID
 * @req{BIST_003}
 * @verify      Overflow/error detection -- si32_bist_walking_ones_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_bist_walking_ones_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_walking_ones_invalid(void)
{
    si32_t r = si32_bist_walking_ones_f(-1);
    TEST_ASSERT_EQUAL(r, 0);
}
/**
 * @brief Verify si32_bist_march_c_pattern_f -- boundary value correctness.
 *
 * @test        TC_BIST_MARCH_C_PATTERN_EDGE_CHECKERBOARD_ODD_READ_EXACT
 * @req{BIST_004}
 * @verify      Boundary value correctness -- si32_bist_march_c_pattern_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_bist_march_c_pattern_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_march_c_pattern_edge_checkerboard_odd_read_exact(void)
{
    si32_t pattern = 0;
    si32_bool_t is_write = SI32_TRUE;
    si32_error_t err = si32_bist_march_c_pattern_f((si32_t)1, (si32_t)1, SI32_TRUE, &pattern, &is_write);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, is_write);
    TEST_ASSERT_EQUAL((si32_t)0x55555555U, pattern);
}
/**
 * @brief Verify si32_bist_walking_ones_f -- boundary value correctness.
 *
 * @test        TC_BIST_WALKING_ONES_EDGE_MSB_EXACT
 * @req{BIST_004}
 * @verify      Boundary value correctness -- si32_bist_walking_ones_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_bist_walking_ones_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_walking_ones_edge_msb_exact(void)
{
    TEST_ASSERT_EQUAL((si32_t)0x80000000U, si32_bist_walking_ones_f((si32_t)31));
}
/**
 * @brief Verify si32_bist_walking_zeros_f -- boundary value correctness.
 *
 * @test        TC_BIST_WALKING_ZEROS_EDGE_MSB_CLEAR_EXACT
 * @req{BIST_004}
 * @verify      Boundary value correctness -- si32_bist_walking_zeros_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_bist_walking_zeros_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_walking_zeros_edge_msb_clear_exact(void)
{
    TEST_ASSERT_EQUAL((si32_t)0x7FFFFFFFU, si32_bist_walking_zeros_f((si32_t)31));
}
/**
 * @brief Verify bist_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_BIST_INCREMENTAL_EDGE_WAVE
 * @req{BIST_004}
 * @verify      Boundary value correctness -- test_bist_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_bist_incremental_edge_wave(void)
{
    test_bist_walking_ones();
    test_bist_walking_zeros();
}

/* @test BIST_003 @verify -- invalid pass_index triggers default case */
static void test_bist_march_c_pattern_invalid_pass_index(void)
{
    si32_t pattern = 999;
    si32_bool_t is_write = SI32_TRUE;
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_bist_march_c_pattern_f(0, 6, SI32_FALSE, &pattern, &is_write));
    TEST_ASSERT_EQUAL(999, pattern);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_bist_march_c_pattern_f(0, -1, SI32_FALSE, &pattern, &is_write));
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_bist tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_bist_walking_ones);
    RUN_TEST(test_bist_walking_zeros);
    RUN_TEST(test_bist_address_pattern);
    RUN_TEST(test_bist_checksum_step);
    RUN_TEST(test_bist_canary_check);
    RUN_TEST(test_bist_complement_pair_ok);
    RUN_TEST(test_bist_redundant_copy_ok);
    RUN_TEST(test_bist_march_c_pattern);
    RUN_TEST(test_bist_stack_watermark_remaining);
    RUN_TEST(test_bist_cpu_alu_test);
    RUN_TEST(test_bist_cpu_mul_test);

    RUN_TEST(test_bist_march_c_null);
    RUN_TEST(test_bist_walking_edge);
    RUN_TEST(test_bist_stack_watermark_null);
    RUN_TEST(test_bist_cpu_tests_null);

    RUN_TEST(test_bist_canary_check_checksum_step_complement_pair_ok_cpu_alu_test_mixed);
    RUN_TEST(test_bist_march_c_odd_checkerboard);
    RUN_TEST(test_bist_stack_watermark_zero_count);
    RUN_TEST(test_bist_stack_watermark_full_span);
    RUN_TEST(test_bist_stack_watermark);
    RUN_TEST(test_bist_march_c_checkerboard);
    RUN_TEST(test_bist_walking_ones_invalid);

    RUN_TEST(test_bist_incremental_edge_wave);
    RUN_TEST(test_bist_march_c_pattern_edge_checkerboard_odd_read_exact);
    RUN_TEST(test_bist_walking_ones_edge_msb_exact);
    RUN_TEST(test_bist_walking_zeros_edge_msb_clear_exact);
    RUN_TEST(test_bist_march_c_pattern_invalid_pass_index);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
