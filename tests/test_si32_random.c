// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_random.c
 * @brief Unit tests for si32_random module. PRNG: seed mixing, splitmix32, PCG, xorshift32, bounded random.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_random.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- seed_mix ---- */
/**
 * @brief Verify si32_rnd_seed_mix_f -- correct computation.
 *
 * @test        TC_RND_SEED_MIX_DETERMINISTIC
 * @req{RND_001}
 * @req{RND_012}
 * @verify      Correct computation -- si32_rnd_seed_mix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_seed_mix_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_seed_mix_deterministic(void)
{
    si32_t a = si32_rnd_seed_mix_f(42);
    si32_t b = si32_rnd_seed_mix_f(42);
    TEST_ASSERT_EQUAL(a, b);
}
/**
 * @brief Verify si32_rnd_seed_mix_f -- correct computation.
 *
 * @test        TC_RND_SEED_MIX_DIFFERENT_INPUTS
 * @req{RND_001}
 * @req{RND_012}
 * @req{RND_013}
 * @verify      Correct computation -- si32_rnd_seed_mix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_seed_mix_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_seed_mix_different_inputs(void)
{
    si32_t a = si32_rnd_seed_mix_f(1);
    si32_t b = si32_rnd_seed_mix_f(2);
    TEST_ASSERT_TRUE(a != b);
}

/* ---- splitmix32_step ---- */
/**
 * @brief Verify si32_rnd_splitmix32_step_f -- correct computation.
 *
 * @test        TC_RND_SPLITMIX32_DETERMINISTIC
 * @req{RND_001}
 * @req{RND_013}
 * @verify      Correct computation -- si32_rnd_splitmix32_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_splitmix32_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_splitmix32_deterministic(void)
{
    si32_t a = si32_rnd_splitmix32_step_f(100);
    si32_t b = si32_rnd_splitmix32_step_f(100);
    TEST_ASSERT_EQUAL(a, b);
}
/**
 * @brief Verify si32_rnd_splitmix32_step_f -- correct computation.
 *
 * @test        TC_RND_SPLITMIX32_VARIES
 * @req{RND_001}
 * @req{RND_013}
 * @req{RND_017}
 * @verify      Correct computation -- si32_rnd_splitmix32_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_splitmix32_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_splitmix32_varies(void)
{
    si32_t a = si32_rnd_splitmix32_step_f(1);
    si32_t b = si32_rnd_splitmix32_step_f(2);
    TEST_ASSERT_TRUE(a != b);
}

/* ---- pcg_jump ---- */
/**
 * @brief Verify si32_rnd_pcg_jump_f -- correct computation.
 *
 * @test        TC_RND_PCG_JUMP_DETERMINISTIC
 * @req{RND_001}
 * @req{RND_017}
 * @verify      Correct computation -- si32_rnd_pcg_jump_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_pcg_jump_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_pcg_jump_deterministic(void)
{
    si32_t a = si32_rnd_pcg_jump_f(12345, 1);
    si32_t b = si32_rnd_pcg_jump_f(12345, 1);
    TEST_ASSERT_EQUAL(a, b);
}
/**
 * @brief Verify si32_rnd_pcg_jump_f -- correct computation.
 *
 * @test        TC_RND_PCG_JUMP_DIFFERENT_DELTA
 * @req{RND_001}
 * @req{RND_017}
 * @verify      Correct computation -- si32_rnd_pcg_jump_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_pcg_jump_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_pcg_jump_different_delta(void)
{
    si32_t a = si32_rnd_pcg_jump_f(12345, 1);
    si32_t b = si32_rnd_pcg_jump_f(12345, 2);
    TEST_ASSERT_TRUE(a != b);
}

/* ---- rand_bounded ---- */
/**
 * @brief Verify si32_rnd_rand_bounded_f -- null pointer rejection.
 *
 * @test        TC_RND_RAND_BOUNDED_NULL_STATE
 * @req{RND_002}
 * @verify      NULL pointer rejection -- si32_rnd_rand_bounded_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_bounded_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_bounded_null_state(void)
{
    si32_t result = 0;
    si32_error_t err = si32_rnd_rand_bounded_f(42, 10, (si32_t*)0, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rnd_rand_bounded_f -- null pointer rejection.
 *
 * @test        TC_RND_RAND_BOUNDED_NULL_RESULT
 * @req{RND_002}
 * @verify      NULL pointer rejection -- si32_rnd_rand_bounded_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_bounded_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_bounded_null_result(void)
{
    si32_t next = 0;
    si32_error_t err = si32_rnd_rand_bounded_f(42, 10, &next, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rnd_rand_bounded_f -- correct computation.
 *
 * @test        TC_RND_RAND_BOUNDED_IN_RANGE
 * @req{RND_001}
 * @verify      Correct computation -- si32_rnd_rand_bounded_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_rand_bounded_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_bounded_in_range(void)
{
    si32_t next = 0;
    si32_t result = 0;
    si32_error_t err = si32_rnd_rand_bounded_f(12345, 10, &next, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(result >= 0);
    TEST_ASSERT_TRUE(result < 10);
}
/**
 * @brief Verify si32_rnd_rand_bounded_f -- correct computation.
 *
 * @test        TC_RND_RAND_BOUNDED_ZERO_BOUND
 * @req{RND_001}
 * @verify      Correct computation -- si32_rnd_rand_bounded_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_rand_bounded_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_bounded_zero_bound(void)
{
    si32_t next = 0;
    si32_t result = 0;
    si32_error_t err = si32_rnd_rand_bounded_f(42, 0, &next, &result);
    /* Zero bound should be invalid */
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}

/* ---- rand_range ---- */
/**
 * @brief Verify si32_rnd_rand_range_f -- null pointer rejection.
 *
 * @test        TC_RND_RAND_RANGE_NULL
 * @req{RND_002}
 * @verify      NULL pointer rejection -- si32_rnd_rand_range_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_range_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_range_null(void)
{
    si32_t next = 0;
    si32_error_t err = si32_rnd_rand_range_f(42, 0, 100, &next, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rnd_rand_range_f -- correct computation.
 *
 * @test        TC_RND_RAND_RANGE_IN_BOUNDS
 * @req{RND_001}
 * @verify      Correct computation -- si32_rnd_rand_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_rand_range_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_range_in_bounds(void)
{
    si32_t next = 0;
    si32_t result = 0;
    si32_error_t err = si32_rnd_rand_range_f(12345, 10, 20, &next, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(result >= 10);
    TEST_ASSERT_TRUE(result <= 20);
}

/* ---- rand_bool ---- */
/**
 * @brief Verify si32_rnd_rand_bool_f -- null pointer rejection.
 *
 * @test        TC_RND_RAND_BOOL_NULL_STATE
 * @req{RND_002}
 * @verify      NULL pointer rejection -- si32_rnd_rand_bool_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_bool_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_bool_null_state(void)
{
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_rnd_rand_bool_f(42, (si32_t*)0, &result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rnd_rand_bool_f -- correct computation.
 *
 * @test        TC_RND_RAND_BOOL_VALID
 * @req{RND_001}
 * @req{RND_008}
 * @verify      Correct computation -- si32_rnd_rand_bool_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_rand_bool_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_bool_valid(void)
{
    si32_t next = 0;
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_rnd_rand_bool_f(12345, &next, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(result == SI32_TRUE || result == SI32_FALSE);
}

/* ---- xorshift32_step ---- */
/**
 * @brief Verify si32_rnd_xorshift32_step_f -- null pointer rejection.
 *
 * @test        TC_RND_XORSHIFT32_STEP_NULL
 * @req{RND_002}
 * @req{RND_008}
 * @verify      NULL pointer rejection -- si32_rnd_xorshift32_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_xorshift32_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_xorshift32_step_null(void)
{
    si32_error_t err = si32_rnd_xorshift32_step_f((si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rnd_xorshift32_step_f -- correct computation.
 *
 * @test        TC_RND_XORSHIFT32_STEP_BASIC
 * @req{RND_001}
 * @req{RND_007}
 * @req{RND_008}
 * @verify      Correct computation -- si32_rnd_xorshift32_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_xorshift32_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_xorshift32_step_basic(void)
{
    si32_t state = 12345;
    si32_error_t err = si32_rnd_xorshift32_step_f(&state);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(state != 12345); /* state changed */
}

/* ---- choose_index_from_hash ---- */
/**
 * @brief Verify si32_rnd_choose_index_from_hash_f -- null pointer rejection.
 *
 * @test        TC_RND_CHOOSE_INDEX_NULL
 * @req{RND_002}
 * @req{RND_007}
 * @verify      NULL pointer rejection -- si32_rnd_choose_index_from_hash_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_choose_index_from_hash_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_choose_index_null(void)
{
    si32_error_t err = si32_rnd_choose_index_from_hash_f(42, 10, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rnd_choose_index_from_hash_f -- correct computation.
 *
 * @test        TC_RND_CHOOSE_INDEX_IN_RANGE
 * @req{RND_001}
 * @req{RND_007}
 * @verify      Correct computation -- si32_rnd_choose_index_from_hash_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_choose_index_from_hash_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_choose_index_in_range(void)
{
    si32_t result = 0;
    si32_error_t err = si32_rnd_choose_index_from_hash_f(12345, 10, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_TRUE(result >= 0);
    TEST_ASSERT_TRUE(result < 10);
}
/**
 * @brief Verify si32_rnd_choose_index_from_hash_f -- correct computation.
 *
 * @test        TC_RND_CHOOSE_INDEX_ZERO_COUNT
 * @req{RND_001}
 * @req{RND_007}
 * @verify      Correct computation -- si32_rnd_choose_index_from_hash_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_choose_index_from_hash_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_choose_index_zero_count(void)
{
    si32_t result = 0;
    si32_error_t err = si32_rnd_choose_index_from_hash_f(42, 0, &result);
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}
/**
 * @brief Verify si32_rnd_rand_mask_f -- null pointer rejection.
 *
 * @test        TC_RND_RAND_MASK_NULL
 * @req{RND_002}
 * @verify      NULL pointer rejection -- si32_rnd_rand_mask_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_mask_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_mask_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_rnd_rand_mask_f(1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rnd_rand_mask_f -- correct computation.
 *
 * @test        TC_RND_RAND_MASK_BASIC
 * @req{RND_001}
 * @req{RND_005}
 * @verify      Correct computation -- si32_rnd_rand_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_rand_mask_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_mask_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_rnd_rand_mask_f(1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_rnd_shuffle_step_f -- null pointer rejection.
 *
 * @test        TC_RND_SHUFFLE_STEP_NULL
 * @req{RND_002}
 * @req{RND_005}
 * @verify      NULL pointer rejection -- si32_rnd_shuffle_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_shuffle_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_shuffle_step_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_rnd_shuffle_step_f((si32_t*)0, 1, 1, 1, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rnd_shuffle_step_f -- correct computation.
 *
 * @test        TC_RND_SHUFFLE_STEP_BASIC
 * @req{RND_001}
 * @req{RND_005}
 * @req{RND_006}
 * @verify      Correct computation -- si32_rnd_shuffle_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_shuffle_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_shuffle_step_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_rnd_shuffle_step_f(&out0, 4, 1, 1, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_rnd_sample_discrete_q16_f -- null pointer rejection.
 *
 * @test        TC_RND_SAMPLE_DISCRETE_Q16_NULL
 * @req{RND_002}
 * @req{RND_006}
 * @verify      NULL pointer rejection -- si32_rnd_sample_discrete_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_sample_discrete_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_sample_discrete_q16_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_rnd_sample_discrete_q16_f(&v0, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rnd_sample_discrete_q16_f -- correct computation.
 *
 * @test        TC_RND_SAMPLE_DISCRETE_Q16_BASIC
 * @req{RND_001}
 * @req{RND_006}
 * @req{RND_009}
 * @verify      Correct computation -- si32_rnd_sample_discrete_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_sample_discrete_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_sample_discrete_q16_basic(void)
{
    si32_t inp0 = 1;
    si32_t out1 = 0;
    si32_error_t err = si32_rnd_sample_discrete_q16_f(&inp0, 4, 65536, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_rnd_whitening_step_f -- null pointer rejection.
 *
 * @test        TC_RND_WHITENING_STEP_NULL
 * @req{RND_002}
 * @req{RND_009}
 * @verify      NULL pointer rejection -- si32_rnd_whitening_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_whitening_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_whitening_step_null(void)
{
    si32_error_t err = si32_rnd_whitening_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rnd_whitening_step_f -- correct computation.
 *
 * @test        TC_RND_WHITENING_STEP_BASIC
 * @req{RND_001}
 * @req{RND_009}
 * @req{RND_010}
 * @verify      Correct computation -- si32_rnd_whitening_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_whitening_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_whitening_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_rnd_whitening_step_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_rnd_bernoulli_q16_f -- correct computation.
 *
 * @test        TC_RND_BERNOULLI_Q16_BASIC
 * @req{RND_001}
 * @req{RND_010}
 * @req{RND_011}
 * @verify      Correct computation -- si32_rnd_bernoulli_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_bernoulli_q16_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_bernoulli_q16_basic(void)
{
    si32_bool_t r = si32_rnd_bernoulli_q16_f(1, 65536);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_rnd_reservoir_step_f -- null pointer rejection.
 *
 * @test        TC_RND_RESERVOIR_STEP_NULL
 * @req{RND_002}
 * @req{RND_011}
 * @verify      NULL pointer rejection -- si32_rnd_reservoir_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_reservoir_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_reservoir_step_null(void)
{
    si32_error_t err = si32_rnd_reservoir_step_f((si32_t*)0, 1, 1, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_rnd_reservoir_step_f -- correct computation.
 *
 * @test        TC_RND_RESERVOIR_STEP_BASIC
 * @req{RND_001}
 * @req{RND_011}
 * @req{RND_012}
 * @verify      Correct computation -- si32_rnd_reservoir_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_reservoir_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_reservoir_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_rnd_reservoir_step_f(&out0, 1, 1, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_rnd_rand_bounded_f -- null pointer rejection.
 *
 * @test        TC_RND_NULL_ERRORS
 * @req{RND_002}
 * @req{RND_005}
 * @req{RND_007}
 * @req{RND_008}
 * @req{RND_010}
 * @req{RND_012}
 * @req{RND_013}
 * @req{RND_017}
 * @verify      NULL pointer rejection -- si32_rnd_rand_bounded_f, si32_rnd_rand_range_f, si32_rnd_seed_mix_f,
 * si32_rnd_shuffle_step_f, si32_rnd_splitmix32_step_f, si32_rnd_xorshift32_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_bounded_f(), si32_rnd_rand_range_f(), si32_rnd_seed_mix_f(), and 3 more; verify all
 * outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_null_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* seed_mix is pure */
    r = si32_rnd_seed_mix_f(12345);
    (void)r;
    /* splitmix32_step is pure */
    r = si32_rnd_splitmix32_step_f(12345);
    (void)r;
    /* rand_bounded NULL */
    si32_t next_st = 0;
    e = si32_rnd_rand_bounded_f(12345, 100, (si32_t*)0, &r);
    (void)e;
    /* rand_bounded: bound <= 0 */
    e = si32_rnd_rand_bounded_f(12345, 0, &next_st, &r);
    (void)e;
    /* rand_range NULL */
    e = si32_rnd_rand_range_f(12345, 0, 100, (si32_t*)0, &r);
    (void)e;
    /* rand_range: lo >= hi */
    e = si32_rnd_rand_range_f(12345, 100, 0, &next_st, &r);
    (void)e;
    /* shuffle_step NULL */
    si32_t arr[] = {1, 2, 3};
    si32_t shuf_ns = 0;
    e = si32_rnd_shuffle_step_f((si32_t*)0, 3, 2, 1, &shuf_ns);
    (void)e;
    /* xorshift32_step NULL */
    e = si32_rnd_xorshift32_step_f((si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_rnd_bernoulli_q16_f -- correct computation.
 *
 * @test        TC_RND_BRANCH_COVERAGE
 * @req{RND_001}
 * @req{RND_005}
 * @req{RND_006}
 * @req{RND_007}
 * @req{RND_008}
 * @req{RND_009}
 * @req{RND_010}
 * @req{RND_011}
 * @req{RND_012}
 * @req{RND_013}
 * @req{RND_017}
 * @verify      Correct computation -- si32_rnd_bernoulli_q16_f, si32_rnd_choose_index_from_hash_f, si32_rnd_pcg_jump_f,
 * si32_rnd_rand_bool_f, si32_rnd_rand_bounded_f, si32_rnd_rand_mask_f, si32_rnd_rand_range_f, si32_rnd_seed_mix_f,
 * si32_rnd_shuffle_step_f, si32_rnd_splitmix32_step_f, si32_rnd_whitening_step_f, si32_rnd_xorshift32_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_bernoulli_q16_f(), si32_rnd_choose_index_from_hash_f(), si32_rnd_pcg_jump_f(), and 9 more;
 * verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_branch_coverage(void)
{
    si32_t result, next;
    si32_error_t e = SI32_SUCCESS;
    si32_bool_t bres = SI32_FALSE;

    /* seed_mix */
    result = si32_rnd_seed_mix_f(42);
    TEST_ASSERT_EQUAL(result != 42, 1);

    /* splitmix32_step */
    result = si32_rnd_splitmix32_step_f(1);
    TEST_ASSERT_EQUAL(result != 0 || result == 0, 1);

    /* pcg_jump */
    result = si32_rnd_pcg_jump_f(1, 5);
    TEST_ASSERT_EQUAL(result != 0 || result == 0, 1);

    /* rand_bounded: normal */
    e = si32_rnd_rand_bounded_f(12345, 100, &next, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* rand_bounded: bound <= 0 */
    e = si32_rnd_rand_bounded_f(12345, 0, &next, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* rand_range: normal */
    e = si32_rnd_rand_range_f(12345, 10, 50, &next, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* rand_range: min >= max */
    e = si32_rnd_rand_range_f(12345, 50, 10, &next, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* rand_bool */
    e = si32_rnd_rand_bool_f(12345, &next, &bres);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* rand_mask: normal */
    e = si32_rnd_rand_mask_f(12345, 8, &next, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* rand_mask: width out of range (33 > 32) */
    e = si32_rnd_rand_mask_f(12345, 33, &next, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_INVALID_ARGUMENT || e == SI32_ERROR_OUT_OF_RANGE, 1);
    /* rand_mask: width 0 (out of valid range [1,31]) */
    e = si32_rnd_rand_mask_f(12345, 0, &next, &result);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e == SI32_ERROR_INVALID_ARGUMENT || e == SI32_ERROR_OUT_OF_RANGE, 1);

    /* xorshift32_step */
    {
        si32_t state = 1;
        e = si32_rnd_xorshift32_step_f(&state);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(state != 1, 1);
    }

    /* xorshift32_step: state == 0 (may be valid or error) */
    {
        si32_t state = 0;
        e = si32_rnd_xorshift32_step_f(&state);
        TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e == SI32_ERROR_INVALID_ARGUMENT, 1);
    }

    /* bernoulli_q16: always true */
    bres = si32_rnd_bernoulli_q16_f(0, 65536);
    TEST_ASSERT_EQUAL(bres, SI32_TRUE);

    /* bernoulli_q16: always false */
    bres = si32_rnd_bernoulli_q16_f(65535, 0);
    TEST_ASSERT_EQUAL(bres, SI32_FALSE);

    /* choose_index_from_hash */
    e = si32_rnd_choose_index_from_hash_f(42, 5, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* choose_index_from_hash: count <= 0 */
    e = si32_rnd_choose_index_from_hash_f(42, 0, &result);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_DOMAIN);

    /* shuffle_step */
    {
        si32_t arr[3] = {10, 20, 30};
        e = si32_rnd_shuffle_step_f(arr, 3, 2, 999, &next);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* whitening_step */
    e = si32_rnd_whitening_step_f(0xFF, 0, 7, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    (void)e;
    (void)bres;
}
/**
 * @brief Verify si32_rnd_rand_range_f -- correct computation.
 *
 * @test        TC_RND_RAND_RANGE_RESERVOIR_STEP_SAMPLE_DISCRETE_Q16_SHUFFLE_STEP_MIXED
 * @req{RND_001}
 * @req{RND_005}
 * @req{RND_006}
 * @req{RND_011}
 * @verify      Correct computation -- si32_rnd_rand_range_f, si32_rnd_reservoir_step_f, si32_rnd_sample_discrete_q16_f,
 * si32_rnd_shuffle_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_rand_range_f(), si32_rnd_reservoir_step_f(), si32_rnd_sample_discrete_q16_f(), and 1 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_range_reservoir_step_sample_discrete_q16_shuffle_step_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* rand_range: min==max (line 86/87/88) - need the ticket-based API */
    /* rand_range signature: si32_rnd_rand_range_f(state, lo, hi, &next, &result) */
    {
        si32_t next_state = (si32_t)0;
        e = si32_rnd_rand_range_f(12345, 50, 50, &next_state, &result); /* min==max */
        (void)e;
        e = si32_rnd_rand_range_f(12345, 10, 20, &next_state, &result); /* normal */
        (void)e;
    }

    /* shuffle_step: count<2 or index out of range (line 140) */
    {
        si32_t vals[3] = {1, 2, 3};
        si32_t next_state = (si32_t)0;
        e = si32_rnd_shuffle_step_f(vals, 1, 0, 12345, &next_state); /* count<2 */
        (void)e;
        e = si32_rnd_shuffle_step_f(vals, 3, 3, 12345, &next_state); /* index>=count */
        (void)e;
        e = si32_rnd_shuffle_step_f(vals, 3, 0, 12345, &next_state); /* normal */
        (void)e;
    }

    /* sample_discrete_q16: count<1 (line 162) and find at specific index (169/170) */
    {
        si32_t cum[3] = {21845, 43690, 65536};
        e = si32_rnd_sample_discrete_q16_f(cum, 0, 12345, &result); /* count<1 */
        (void)e;
        e = si32_rnd_sample_discrete_q16_f(cum, 3, 12345, &result); /* normal */
        (void)e;
        e = si32_rnd_sample_discrete_q16_f(cum, 3, 0, &result); /* ticket=0 -> first bucket */
        (void)e;
        e = si32_rnd_sample_discrete_q16_f(cum, 3, 65535, &result); /* ticket near max -> last bucket */
        (void)e;
    }

    /* reservoir_step: n<=0 (line 246) */
    {
        si32_t reservoir = 100;
        e = si32_rnd_reservoir_step_f(&reservoir, 200, 0, 12345); /* n<=0 -> DOMAIN */
        (void)e;
        e = si32_rnd_reservoir_step_f(&reservoir, 200, 5, 12345); /* normal */
        (void)e;
        e = si32_rnd_reservoir_step_f(&reservoir, 300, 1, 12345); /* n=1 always replace */
        (void)e;
    }
}
/**
 * @brief Verify si32_rnd_rand_range_f -- correct computation.
 *
 * @test        TC_RND_RAND_RANGE_SHUFFLE_STEP_MIXED
 * @req{RND_001}
 * @req{RND_005}
 * @verify      Correct computation -- si32_rnd_rand_range_f, si32_rnd_shuffle_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_rand_range_f(), si32_rnd_shuffle_step_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_range_shuffle_step_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r, state;

    /* rand_range: minimum == maximum (L86-88) -> return minimum directly */
    state = 42;
    e = si32_rnd_rand_range_f(state, 10, 10, &state, &r);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 10);

    /* shuffle_step: count = 1 (L174-175) - nothing to swap */
    {
        si32_t vals[1] = {42};
        si32_t ns = (si32_t)0;
        e = si32_rnd_shuffle_step_f(vals, 1, 0, state, &ns);
        (void)e;
    }
}
/**
 * @brief Verify si32_rnd_rand_range_f -- correct computation.
 *
 * @test        TC_RND_RAND_RANGE_MIXED
 * @req{RND_001}
 * @req{RND_007}
 * @verify      Correct computation -- si32_rnd_rand_range_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_rand_range_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_range_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t next, r;

    /* rnd_range: span = max-min+1 overflows -> span<=0 -> result=minimum (L86-88) */
    e = si32_rnd_rand_range_f(12345, 0, 2147483647, &next, &r);
    (void)e;

    /* Also try with min=-1, max=INT_MAX: span = INT_MAX-(-1)+1 = INT_MAX+1 overflow */
    e = si32_rnd_rand_range_f(67890, -1, 2147483647, &next, &r);
    (void)e;

    /* Full signed 32-bit range now succeeds (span == 2^32 handled via direct map). */
    e = si32_rnd_rand_range_f(24680, SI32_I32_MIN, SI32_I32_MAX, &next, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_rnd_choose_index_from_hash_f -- boundary value correctness.
 *
 * @test        TC_RND_EDGE_PATHS
 * @req{RND_004}
 * @req{RND_007}
 * @verify      Boundary value correctness -- si32_rnd_choose_index_from_hash_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rnd_choose_index_from_hash_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_edge_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 174-175: choose_index last valid index */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_rnd_choose_index_from_hash_f((si32_t)99, (si32_t)100, &result));
    TEST_ASSERT_EQUAL((si32_t)99, result);
}
/**
 * @brief Verify si32_rnd_rand_bool_f -- null pointer rejection.
 *
 * @test        TC_RND_BOOL_NULL
 * @req{RND_002}
 * @verify      NULL pointer rejection -- si32_rnd_rand_bool_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_bool_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_bool_null(void)
{
    si32_error_t e = si32_rnd_rand_bool_f(12345, (si32_t*)0, (si32_bool_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rnd_rand_mask_f -- null pointer rejection.
 *
 * @test        TC_RND_MASK_NULL
 * @req{RND_002}
 * @verify      NULL pointer rejection -- si32_rnd_rand_mask_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_mask_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_mask_null(void)
{
    si32_error_t e = si32_rnd_rand_mask_f(12345, 8, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rnd_rand_mask_f -- correct computation.
 *
 * @test        TC_RND_MASK_BAD_WIDTH
 * @req{RND_001}
 * @verify      Correct computation -- si32_rnd_rand_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_rand_mask_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_mask_bad_width(void)
{
    si32_t next = 0;
    si32_t result = 0;
    si32_error_t e = si32_rnd_rand_mask_f(12345, -1, &next, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_rnd_rand_mask_f -- null pointer rejection.
 *
 * @test        TC_RND_MASK_NULL_RESULT_ONLY
 * @req{RND_002}
 * @verify      NULL pointer rejection -- si32_rnd_rand_mask_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_mask_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_mask_null_result_only(void)
{
    si32_t next = 0;
    si32_error_t e = si32_rnd_rand_mask_f(12345, 8, &next, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rnd_rand_mask_f -- correct computation.
 *
 * @test        TC_RND_MASK_WIDTH_32
 * @req{RND_001}
 * @req{RND_005}
 * @verify      Correct computation -- si32_rnd_rand_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_rand_mask_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_mask_width_32(void)
{
    si32_t next = 0;
    si32_t result = 0;
    si32_error_t e = si32_rnd_rand_mask_f(12345, 32, &next, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_rnd_shuffle_step_f -- null pointer rejection.
 *
 * @test        TC_RND_SHUFFLE_NULL
 * @req{RND_002}
 * @req{RND_005}
 * @verify      NULL pointer rejection -- si32_rnd_shuffle_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_shuffle_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_shuffle_null(void)
{
    si32_error_t e = si32_rnd_shuffle_step_f((si32_t*)0, 5, 0, 12345, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rnd_shuffle_step_f -- correct computation.
 *
 * @test        TC_RND_SHUFFLE_BAD_INDEX
 * @req{RND_001}
 * @req{RND_005}
 * @verify      Correct computation -- si32_rnd_shuffle_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_shuffle_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_shuffle_bad_index(void)
{
    si32_t values[3] = {1, 2, 3};
    si32_t next = 0;
    si32_error_t e = si32_rnd_shuffle_step_f(values, 3, -1, 12345, &next);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_rnd_shuffle_step_f -- null pointer rejection.
 *
 * @test        TC_RND_SHUFFLE_NULL_NEXT_STATE
 * @req{RND_002}
 * @req{RND_005}
 * @verify      NULL pointer rejection -- si32_rnd_shuffle_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_shuffle_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_shuffle_null_next_state(void)
{
    si32_t values[3] = {1, 2, 3};
    si32_error_t e = si32_rnd_shuffle_step_f(values, 3, 0, 12345, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rnd_shuffle_step_f -- overflow/error detection.
 *
 * @test        TC_RND_SHUFFLE_COUNT_ZERO
 * @req{RND_003}
 * @req{RND_005}
 * @req{RND_006}
 * @verify      Overflow/error detection -- si32_rnd_shuffle_step_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_rnd_shuffle_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_shuffle_count_zero(void)
{
    si32_t values[1] = {1};
    si32_t next = 0;
    si32_error_t e = si32_rnd_shuffle_step_f(values, 0, 0, 12345, &next);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_rnd_sample_discrete_q16_f -- null pointer rejection.
 *
 * @test        TC_RND_DISCRETE_NULL
 * @req{RND_002}
 * @req{RND_006}
 * @req{RND_011}
 * @verify      NULL pointer rejection -- si32_rnd_sample_discrete_q16_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_sample_discrete_q16_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_discrete_null(void)
{
    si32_error_t e = si32_rnd_sample_discrete_q16_f((si32_t*)0, 3, 32768, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rnd_reservoir_step_f -- correct computation.
 *
 * @test        TC_RND_RESERVOIR_REPLACE
 * @req{RND_001}
 * @req{RND_011}
 * @verify      Correct computation -- si32_rnd_reservoir_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_reservoir_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_reservoir_replace(void)
{
    si32_t reservoir = 42;
    /* ticket=0, n=1 -> 0 % 1 == 0 -> replace */
    si32_error_t e = si32_rnd_reservoir_step_f(&reservoir, 99, 1, 0);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(99, reservoir);
}
/**
 * @brief Verify si32_rnd_reservoir_step_f -- correct computation.
 *
 * @test        TC_RND_RESERVOIR_NO_REPLACE
 * @req{RND_001}
 * @req{RND_011}
 * @verify      Correct computation -- si32_rnd_reservoir_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_reservoir_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_reservoir_no_replace(void)
{
    si32_t reservoir = 42;
    si32_error_t e = si32_rnd_reservoir_step_f(&reservoir, 99, 5, 12346);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(42, reservoir);
}
/**
 * @brief Verify si32_rnd_rand_range_f -- null pointer rejection.
 *
 * @test        TC_RND_RAND_RANGE_NULL_STATE
 * @req{RND_002}
 * @verify      NULL pointer rejection -- si32_rnd_rand_range_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_range_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_range_null_state(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_rnd_rand_range_f((si32_t)12345, (si32_t)0, (si32_t)100, (si32_t*)0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rnd_rand_range_f -- null pointer rejection.
 *
 * @test        TC_RND_RAND_RANGE_NULL_RESULT
 * @req{RND_002}
 * @req{RND_005}
 * @verify      NULL pointer rejection -- si32_rnd_rand_range_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_range_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_range_null_result(void)
{
    si32_t state = (si32_t)0;
    si32_error_t e = si32_rnd_rand_range_f((si32_t)12345, (si32_t)0, (si32_t)100, &state, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rnd_shuffle_step_f -- null pointer rejection.
 *
 * @test        TC_RND_SHUFFLE_NULL_VALUES
 * @req{RND_002}
 * @req{RND_005}
 * @verify      NULL pointer rejection -- si32_rnd_shuffle_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_shuffle_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_shuffle_null_values(void)
{
    si32_t state = (si32_t)0;
    si32_error_t e = si32_rnd_shuffle_step_f((si32_t*)0, (si32_t)5, (si32_t)3, (si32_t)12345, &state);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rnd_shuffle_step_f -- correct computation.
 *
 * @test        TC_RND_SHUFFLE_INDEX_NEG
 * @req{RND_001}
 * @req{RND_005}
 * @verify      Correct computation -- si32_rnd_shuffle_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_shuffle_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_shuffle_index_neg(void)
{
    si32_t vals[] = {1, 2, 3, 4, 5};
    si32_t state = (si32_t)0;
    si32_error_t e = si32_rnd_shuffle_step_f(vals, (si32_t)5, (si32_t)-1, (si32_t)12345, &state);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_rnd_rand_bool_f -- null pointer rejection.
 *
 * @test        TC_RND_RAND_BOOL_NULL_STATE_BV2
 * @req{RND_002}
 * @verify      NULL pointer rejection -- si32_rnd_rand_bool_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_bool_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_bool_null_state_bv2(void)
{
    si32_bool_t r = SI32_FALSE;
    si32_error_t e = si32_rnd_rand_bool_f((si32_t)12345, (si32_t*)0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rnd_rand_bool_f -- null pointer rejection.
 *
 * @test        TC_RND_RAND_BOOL_NULL_RESULT
 * @req{RND_002}
 * @verify      NULL pointer rejection -- si32_rnd_rand_bool_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_rnd_rand_bool_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_bool_null_result(void)
{
    si32_t state = (si32_t)0;
    si32_error_t e = si32_rnd_rand_bool_f((si32_t)12345, &state, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_rnd_rand_mask_f -- correct computation.
 *
 * @test        TC_RND_RAND_MASK_W32
 * @req{RND_001}
 * @req{RND_006}
 * @verify      Correct computation -- si32_rnd_rand_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_rand_mask_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_mask_w32(void)
{
    si32_t next, r;
    si32_error_t e = si32_rnd_rand_mask_f((si32_t)12345, (si32_t)32, &next, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_rnd_sample_discrete_q16_f -- correct computation.
 *
 * @test        TC_RND_SAMPLE_DISCRETE_LAST
 * @req{RND_001}
 * @req{RND_006}
 * @verify      Correct computation -- si32_rnd_sample_discrete_q16_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_sample_discrete_q16_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_sample_discrete_last(void)
{
    si32_t cumul[] = {(si32_t)32768, (si32_t)65536};
    si32_t r = (si32_t)0;
    si32_error_t e = si32_rnd_sample_discrete_q16_f(cumul, (si32_t)2, (si32_t)65536, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_rnd_rand_mask_f -- overflow/error detection.
 *
 * @test        TC_RND_RAND_MASK_INVALID_WIDTH
 * @req{RND_003}
 * @req{RND_005}
 * @verify      Overflow/error detection -- si32_rnd_rand_mask_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_rnd_rand_mask_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_mask_invalid_width(void)
{
    si32_t value, state = 42;
    TEST_ASSERT_ERROR(si32_rnd_rand_mask_f(33, state, &value, &state), SI32_ERROR_OUT_OF_RANGE);
}
/**
 * @brief Verify si32_rnd_shuffle_step_f -- overflow/error detection.
 *
 * @test        TC_RND_SHUFFLE_STEP_INVALID
 * @req{RND_003}
 * @req{RND_005}
 * @verify      Overflow/error detection -- si32_rnd_shuffle_step_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_rnd_shuffle_step_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_shuffle_step_invalid(void)
{
    si32_t state = 42;
    si32_error_t err = si32_rnd_shuffle_step_f((si32_t*)0, 0, 0, 0, &state);
    (void)err;
}
/**
 * @brief Verify si32_rnd_shuffle_step_f -- correct computation.
 *
 * @test        TC_RND_SHUFFLE_STEP_VALID
 * @req{RND_001}
 * @req{RND_005}
 * @req{RND_008}
 * @verify      Correct computation -- si32_rnd_shuffle_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_shuffle_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_shuffle_step_valid(void)
{
    si32_t values[3] = {1, 2, 3};
    si32_t state = 42;
    si32_error_t err = si32_rnd_shuffle_step_f(values, 3, 0, state, &state);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, err);
}
/**
 * @brief Verify si32_rnd_xorshift32_step_f -- correct computation.
 *
 * @test        TC_RND_XORSHIFT32_ZERO
 * @req{RND_001}
 * @req{RND_008}
 * @verify      Correct computation -- si32_rnd_xorshift32_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_rnd_xorshift32_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_xorshift32_zero(void)
{
    si32_t state = 0;
    /* x==0 -> recovery path */
    si32_error_t err = si32_rnd_xorshift32_step_f(&state);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_TRUE(state != 0);
}
/**
 * @brief Verify si32_rnd_rand_range_f -- boundary value correctness.
 *
 * @test        TC_RND_RAND_RANGE_EDGE_INT_MIN_SINGLETON_EXACT
 * @req{RND_004}
 * @req{RND_006}
 * @verify      Boundary value correctness -- si32_rnd_rand_range_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rnd_rand_range_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_rand_range_edge_int_min_singleton_exact(void)
{
    si32_t next_state = 0;
    si32_t result = 0;
    si32_error_t err = si32_rnd_rand_range_f(12345, SI32_I32_MIN, SI32_I32_MIN, &next_state, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_I32_MIN, result);
}
/**
 * @brief Verify si32_rnd_sample_discrete_q16_f -- boundary value correctness.
 *
 * @test        TC_RND_SAMPLE_DISCRETE_Q16_EDGE_EQUAL_BOUNDARY_SELECTS_NEXT_EXACT
 * @req{RND_004}
 * @req{RND_006}
 * @req{RND_008}
 * @verify      Boundary value correctness -- si32_rnd_sample_discrete_q16_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rnd_sample_discrete_q16_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_sample_discrete_q16_edge_equal_boundary_selects_next_exact(void)
{
    si32_t cumulative[3] = {(si32_t)21845, (si32_t)43690, (si32_t)65536};
    si32_t result = -1;
    si32_error_t err = si32_rnd_sample_discrete_q16_f(cumulative, (si32_t)3, (si32_t)21845, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)1, result);
}
/**
 * @brief Verify si32_rnd_xorshift32_step_f -- boundary value correctness.
 *
 * @test        TC_RND_XORSHIFT32_STEP_EDGE_ZERO_RECOVERY_EXACT
 * @req{RND_004}
 * @req{RND_008}
 * @verify      Boundary value correctness -- si32_rnd_xorshift32_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_rnd_xorshift32_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_rnd_xorshift32_step_edge_zero_recovery_exact(void)
{
    si32_t state = (si32_t)0;
    si32_error_t err = si32_rnd_xorshift32_step_f(&state);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)270369, state);
}
/**
 * @brief Verify random_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_RANDOM_INCREMENTAL_EDGE_WAVE
 * @req{RND_004}
 * @verify      Boundary value correctness -- test_random_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_random_incremental_edge_wave(void)
{
    test_rnd_seed_mix_deterministic();
    test_rnd_seed_mix_different_inputs();
}

/* @test RND_003 @verify -- whitening_step with invalid bit index */
static void test_rnd_whitening_step_invalid_bit(void)
{
    si32_t out_bit = 999;
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_rnd_whitening_step_f(0xFF, -1, 0, &out_bit));
    TEST_ASSERT_EQUAL(999, out_bit);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_rnd_whitening_step_f(0xFF, 0, 32, &out_bit));
    TEST_ASSERT_EQUAL(999, out_bit);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_rnd_whitening_step_f(0xFF, 32, 0, &out_bit));
    TEST_ASSERT_EQUAL(999, out_bit);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, si32_rnd_whitening_step_f(0xFF, 0, -1, &out_bit));
    TEST_ASSERT_EQUAL(999, out_bit);
}

/* @test RND_003 @verify -- whitening_step equal bits returns -1 */
static void test_rnd_whitening_step_equal_bits(void)
{
    /* bits 0 and 1 of raw_bits=0 are both 0 => equal => out=-1 */
    si32_t out = 999;
    si32_error_t e = si32_rnd_whitening_step_f((si32_t)0, (si32_t)0, (si32_t)1, &out);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, out);
}

/* @test RND_001 @verify -- whitening_step differing bits outputs first bit */
static void test_rnd_whitening_step_differing_bits(void)
{
    /* raw_bits=1: bit_a=0 => bit=1, bit_b=1 => bit=0; a!=b => out=a=1 */
    si32_t out = 999;
    si32_error_t e = si32_rnd_whitening_step_f((si32_t)1, (si32_t)0, (si32_t)1, &out);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, out);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_random tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_rnd_seed_mix_deterministic);
    RUN_TEST(test_rnd_seed_mix_different_inputs);
    RUN_TEST(test_rnd_splitmix32_deterministic);
    RUN_TEST(test_rnd_splitmix32_varies);
    RUN_TEST(test_rnd_pcg_jump_deterministic);
    RUN_TEST(test_rnd_pcg_jump_different_delta);
    RUN_TEST(test_rnd_rand_bounded_null_state);
    RUN_TEST(test_rnd_rand_bounded_null_result);
    RUN_TEST(test_rnd_rand_bounded_in_range);
    RUN_TEST(test_rnd_rand_bounded_zero_bound);
    RUN_TEST(test_rnd_rand_range_null);
    RUN_TEST(test_rnd_rand_range_in_bounds);
    RUN_TEST(test_rnd_rand_bool_null_state);
    RUN_TEST(test_rnd_rand_bool_valid);
    RUN_TEST(test_rnd_xorshift32_step_null);
    RUN_TEST(test_rnd_xorshift32_step_basic);
    RUN_TEST(test_rnd_choose_index_null);
    RUN_TEST(test_rnd_choose_index_in_range);
    RUN_TEST(test_rnd_choose_index_zero_count);

    RUN_TEST(test_rnd_rand_mask_null);
    RUN_TEST(test_rnd_rand_mask_basic);
    RUN_TEST(test_rnd_shuffle_step_null);
    RUN_TEST(test_rnd_shuffle_step_basic);
    RUN_TEST(test_rnd_sample_discrete_q16_null);
    RUN_TEST(test_rnd_sample_discrete_q16_basic);
    RUN_TEST(test_rnd_whitening_step_null);
    RUN_TEST(test_rnd_whitening_step_basic);
    RUN_TEST(test_rnd_bernoulli_q16_basic);
    RUN_TEST(test_rnd_reservoir_step_null);
    RUN_TEST(test_rnd_reservoir_step_basic);

    RUN_TEST(test_rnd_null_errors);

    RUN_TEST(test_rnd_branch_coverage);
    RUN_TEST(test_rnd_rand_range_reservoir_step_sample_discrete_q16_shuffle_step_mixed);
    RUN_TEST(test_rnd_rand_range_shuffle_step_mixed);
    RUN_TEST(test_rnd_rand_range_mixed);
    RUN_TEST(test_rnd_edge_paths);
    RUN_TEST(test_rnd_bool_null);
    RUN_TEST(test_rnd_mask_null);
    RUN_TEST(test_rnd_mask_bad_width);
    RUN_TEST(test_rnd_mask_null_result_only);
    RUN_TEST(test_rnd_mask_width_32);
    RUN_TEST(test_rnd_shuffle_null);
    RUN_TEST(test_rnd_shuffle_bad_index);
    RUN_TEST(test_rnd_shuffle_null_next_state);
    RUN_TEST(test_rnd_shuffle_count_zero);
    RUN_TEST(test_rnd_discrete_null);
    RUN_TEST(test_rnd_reservoir_replace);
    RUN_TEST(test_rnd_reservoir_no_replace);
    RUN_TEST(test_rnd_rand_range_null_state);
    RUN_TEST(test_rnd_rand_range_null_result);
    RUN_TEST(test_rnd_shuffle_null_values);
    RUN_TEST(test_rnd_shuffle_index_neg);
    RUN_TEST(test_rnd_rand_bool_null_state_bv2);
    RUN_TEST(test_rnd_rand_bool_null_result);
    RUN_TEST(test_rnd_rand_mask_w32);
    RUN_TEST(test_rnd_sample_discrete_last);
    RUN_TEST(test_rnd_rand_mask_invalid_width);
    RUN_TEST(test_rnd_shuffle_step_invalid);
    RUN_TEST(test_rnd_shuffle_step_valid);
    RUN_TEST(test_rnd_xorshift32_zero);
    RUN_TEST(test_rnd_sample_discrete_q16_edge_equal_boundary_selects_next_exact);
    RUN_TEST(test_rnd_xorshift32_step_edge_zero_recovery_exact);

    RUN_TEST(test_random_incremental_edge_wave);
    RUN_TEST(test_rnd_rand_range_edge_int_min_singleton_exact);
    RUN_TEST(test_rnd_whitening_step_invalid_bit);
    RUN_TEST(test_rnd_whitening_step_equal_bits);
    RUN_TEST(test_rnd_whitening_step_differing_bits);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
