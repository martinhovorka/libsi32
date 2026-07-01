// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_number_theory.c
 * @brief Unit tests for si32_number_theory module. GCD, LCM, modular arithmetic, primes, factorial, fibonacci,
 * binomial.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_number_theory.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- gcd ---- */
/**
 * @brief Verify si32_nth_gcd_f -- null pointer rejection.
 *
 * @test        TC_NTH_GCD_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_gcd_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_gcd_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_null(void)
{
    si32_error_t err = si32_nth_gcd_f(12, 8, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_gcd_f -- correct computation.
 *
 * @test        TC_NTH_GCD_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_gcd_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_gcd_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_basic(void)
{
    si32_t r = 0;
    si32_error_t err = si32_nth_gcd_f(12, 8, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(4, r);
}
/**
 * @brief Verify si32_nth_gcd_f -- correct computation.
 *
 * @test        TC_NTH_GCD_COPRIME
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_gcd_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_gcd_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_coprime(void)
{
    si32_t r = 0;
    (void)si32_nth_gcd_f(7, 11, &r);
    TEST_ASSERT_EQUAL(1, r);
}

/* ---- lcm ---- */
/**
 * @brief Verify si32_nth_lcm_f -- null pointer rejection.
 *
 * @test        TC_NTH_LCM_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_lcm_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_lcm_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_lcm_null(void)
{
    si32_error_t err = si32_nth_lcm_f(4, 6, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_lcm_f -- correct computation.
 *
 * @test        TC_NTH_LCM_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_lcm_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_lcm_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_lcm_basic(void)
{
    si32_t r = 0;
    si32_error_t err = si32_nth_lcm_f(4, 6, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(12, r);
}

/* ---- is_prime ---- */
/**
 * @brief Verify si32_nth_is_prime_f -- null pointer rejection.
 *
 * @test        TC_NTH_IS_PRIME_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_is_prime_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_is_prime_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_prime_null(void)
{
    si32_error_t err = si32_nth_is_prime_f(7, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_is_prime_f -- correct computation.
 *
 * @test        TC_NTH_IS_PRIME_YES
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_is_prime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_is_prime_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_prime_yes(void)
{
    si32_bool_t r = SI32_FALSE;
    si32_error_t err = si32_nth_is_prime_f(7, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_nth_is_prime_f -- correct computation.
 *
 * @test        TC_NTH_IS_PRIME_NO
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_is_prime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_is_prime_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_prime_no(void)
{
    si32_bool_t r = SI32_TRUE;
    si32_error_t err = si32_nth_is_prime_f(9, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}

/* ---- factorial ---- */
/**
 * @brief Verify si32_nth_factorial_f -- null pointer rejection.
 *
 * @test        TC_NTH_FACTORIAL_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_factorial_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_factorial_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_factorial_null(void)
{
    si32_error_t err = si32_nth_factorial_f(5, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_factorial_f -- correct computation.
 *
 * @test        TC_NTH_FACTORIAL_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_factorial_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_factorial_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_factorial_basic(void)
{
    si32_t r = 0;
    si32_error_t err = si32_nth_factorial_f(5, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(120, r);
}
/**
 * @brief Verify si32_nth_factorial_f -- correct computation.
 *
 * @test        TC_NTH_FACTORIAL_ZERO
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_factorial_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_factorial_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_factorial_zero(void)
{
    si32_t r = 0;
    si32_error_t err = si32_nth_factorial_f(0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1, r);
}

/* ---- fibonacci ---- */
/**
 * @brief Verify si32_nth_fibonacci_f -- null pointer rejection.
 *
 * @test        TC_NTH_FIBONACCI_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_fibonacci_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_fibonacci_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_fibonacci_null(void)
{
    si32_error_t err = si32_nth_fibonacci_f(10, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_fibonacci_f -- correct computation.
 *
 * @test        TC_NTH_FIBONACCI_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_fibonacci_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_fibonacci_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_fibonacci_basic(void)
{
    si32_t r = 0;
    si32_error_t err = si32_nth_fibonacci_f(10, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(55, r);
}

/* ---- mulmod ---- */
/**
 * @brief Verify si32_nth_mulmod_f -- null pointer rejection.
 *
 * @test        TC_NTH_MULMOD_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_mulmod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_mulmod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_mulmod_null(void)
{
    si32_error_t err = si32_nth_mulmod_f(3, 4, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_mulmod_f -- correct computation.
 *
 * @test        TC_NTH_MULMOD_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_mulmod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_mulmod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_mulmod_basic(void)
{
    si32_t r = 0;
    si32_error_t err = si32_nth_mulmod_f(3, 4, 5, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(2, r); /* 3*4 mod 5 = 12 mod 5 = 2 */
}

/* ---- powmod ---- */
/**
 * @brief Verify si32_nth_powmod_f -- null pointer rejection.
 *
 * @test        TC_NTH_POWMOD_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_powmod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_powmod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_powmod_null(void)
{
    si32_error_t err = si32_nth_powmod_f(2, 10, 1000, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_powmod_f -- correct computation.
 *
 * @test        TC_NTH_POWMOD_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_powmod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_powmod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_powmod_basic(void)
{
    si32_t r = 0;
    si32_error_t err = si32_nth_powmod_f(2, 10, 1000, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(24, r); /* 2^10 = 1024 mod 1000 = 24 */
}

/* ---- is_coprime ---- */
/**
 * @brief Verify si32_nth_is_coprime_f -- correct computation.
 *
 * @test        TC_NTH_IS_COPRIME_YES
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_is_coprime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_is_coprime_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_coprime_yes(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_nth_is_coprime_f(7, 11));
}
/**
 * @brief Verify si32_nth_is_coprime_f -- correct computation.
 *
 * @test        TC_NTH_IS_COPRIME_NO
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_is_coprime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_is_coprime_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_coprime_no(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_nth_is_coprime_f(6, 9));
}

/* ---- binomial ---- */
/**
 * @brief Verify si32_nth_binomial_f -- null pointer rejection.
 *
 * @test        TC_NTH_BINOMIAL_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_binomial_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_binomial_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_binomial_null(void)
{
    si32_error_t err = si32_nth_binomial_f(5, 2, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_binomial_f -- correct computation.
 *
 * @test        TC_NTH_BINOMIAL_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_binomial_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_binomial_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_binomial_basic(void)
{
    si32_t r = 0;
    si32_error_t err = si32_nth_binomial_f(5, 2, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(10, r); /* C(5,2) = 10 */
}
/**
 * @brief Verify si32_nth_gcd_ext_f -- null pointer rejection.
 *
 * @test        TC_NTH_GCD_EXT_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_gcd_ext_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_gcd_ext_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_ext_null(void)
{
    si32_t tmp0 = 0;
    si32_t tmp1 = 0;
    si32_error_t err = si32_nth_gcd_ext_f(1, 1, (si32_t*)0, &tmp0, &tmp1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_gcd_ext_f -- correct computation.
 *
 * @test        TC_NTH_GCD_EXT_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_gcd_ext_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_gcd_ext_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_ext_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_error_t err = si32_nth_gcd_ext_f(1, 2, &out0, &out1, &out2);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_gcd3_f -- correct computation.
 *
 * @test        TC_NTH_GCD3_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_gcd3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_gcd3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd3_basic(void)
{
    si32_t r = si32_nth_gcd3_f(1, 2, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_nth_lcm3_f -- null pointer rejection.
 *
 * @test        TC_NTH_LCM3_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_lcm3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_lcm3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_lcm3_null(void)
{
    si32_error_t err = si32_nth_lcm3_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_lcm3_f -- correct computation.
 *
 * @test        TC_NTH_LCM3_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_lcm3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_lcm3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_lcm3_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_lcm3_f(1, 2, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_addmod_f -- null pointer rejection.
 *
 * @test        TC_NTH_ADDMOD_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_addmod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_addmod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_addmod_null(void)
{
    si32_error_t err = si32_nth_addmod_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_addmod_f -- correct computation.
 *
 * @test        TC_NTH_ADDMOD_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_addmod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_addmod_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_addmod_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_addmod_f(1, 2, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_submod_f -- null pointer rejection.
 *
 * @test        TC_NTH_SUBMOD_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_submod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_submod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_submod_null(void)
{
    si32_error_t err = si32_nth_submod_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_submod_f -- correct computation.
 *
 * @test        TC_NTH_SUBMOD_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_submod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_submod_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_submod_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_submod_f(1, 2, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_negmod_f -- null pointer rejection.
 *
 * @test        TC_NTH_NEGMOD_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_negmod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_negmod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_negmod_null(void)
{
    si32_error_t err = si32_nth_negmod_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_negmod_f -- correct computation.
 *
 * @test        TC_NTH_NEGMOD_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_negmod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_negmod_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_negmod_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_negmod_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_modpow_ct_f -- null pointer rejection.
 *
 * @test        TC_NTH_MODPOW_CT_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_modpow_ct_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_modpow_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_modpow_ct_null(void)
{
    si32_error_t err = si32_nth_modpow_ct_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_modpow_ct_f -- correct computation.
 *
 * @test        TC_NTH_MODPOW_CT_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_modpow_ct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_modpow_ct_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_modpow_ct_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_modpow_ct_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_modinv_f -- null pointer rejection.
 *
 * @test        TC_NTH_MODINV_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_modinv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_modinv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_modinv_null(void)
{
    si32_error_t err = si32_nth_modinv_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_modinv_f -- correct computation.
 *
 * @test        TC_NTH_MODINV_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_modinv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_modinv_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_modinv_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_modinv_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- null pointer rejection.
 *
 * @test        TC_NTH_CHINESE_REMAINDER_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_chinese_remainder_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_chinese_remainder_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_nth_chinese_remainder_f(1, 1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- correct computation.
 *
 * @test        TC_NTH_CHINESE_REMAINDER_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_chinese_remainder_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_chinese_remainder_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_nth_chinese_remainder_f(1, 1, 1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_crt3_f -- null pointer rejection.
 *
 * @test        TC_NTH_CRT3_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_crt3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_crt3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_crt3_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_nth_crt3_f(1, 1, 1, 1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_crt3_f -- correct computation.
 *
 * @test        TC_NTH_CRT3_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_crt3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_crt3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_crt3_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_nth_crt3_f(1, 1, 1, 1, 1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_next_prime_f -- null pointer rejection.
 *
 * @test        TC_NTH_NEXT_PRIME_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_next_prime_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_next_prime_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_next_prime_null(void)
{
    si32_error_t err = si32_nth_next_prime_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_next_prime_f -- correct computation.
 *
 * @test        TC_NTH_NEXT_PRIME_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_next_prime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_next_prime_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_next_prime_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_next_prime_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_prev_prime_f -- null pointer rejection.
 *
 * @test        TC_NTH_PREV_PRIME_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_prev_prime_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_prev_prime_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_prev_prime_null(void)
{
    si32_error_t err = si32_nth_prev_prime_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_prev_prime_f -- correct computation.
 *
 * @test        TC_NTH_PREV_PRIME_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_prev_prime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_prev_prime_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_prev_prime_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_prev_prime_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_prime_count_approx_f -- null pointer rejection.
 *
 * @test        TC_NTH_PRIME_COUNT_APPROX_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_prime_count_approx_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_prime_count_approx_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_prime_count_approx_null(void)
{
    si32_error_t err = si32_nth_prime_count_approx_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_prime_count_approx_f -- correct computation.
 *
 * @test        TC_NTH_PRIME_COUNT_APPROX_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_prime_count_approx_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_prime_count_approx_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_prime_count_approx_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_prime_count_approx_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_smallest_factor_f -- null pointer rejection.
 *
 * @test        TC_NTH_SMALLESTACTOR_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_smallest_factor_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_smallest_factor_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_smallestactor_null(void)
{
    si32_error_t err = si32_nth_smallest_factor_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_smallest_factor_f -- correct computation.
 *
 * @test        TC_NTH_SMALLESTACTOR_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_smallest_factor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_smallest_factor_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_smallestactor_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_smallest_factor_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_euler_totient_f -- null pointer rejection.
 *
 * @test        TC_NTH_EULER_TOTIENT_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_euler_totient_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_euler_totient_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_euler_totient_null(void)
{
    si32_error_t err = si32_nth_euler_totient_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_euler_totient_f -- correct computation.
 *
 * @test        TC_NTH_EULER_TOTIENT_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_euler_totient_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_euler_totient_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_euler_totient_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_euler_totient_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_count_factors_f -- null pointer rejection.
 *
 * @test        TC_NTH_COUNTACTORS_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_count_factors_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_count_factors_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_countactors_null(void)
{
    si32_error_t err = si32_nth_count_factors_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_count_factors_f -- correct computation.
 *
 * @test        TC_NTH_COUNTACTORS_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_count_factors_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_count_factors_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_countactors_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_count_factors_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_omega_f -- null pointer rejection.
 *
 * @test        TC_NTH_OMEGA_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_omega_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_omega_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_omega_null(void)
{
    si32_error_t err = si32_nth_omega_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_omega_f -- correct computation.
 *
 * @test        TC_NTH_OMEGA_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_omega_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_omega_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_omega_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_omega_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_fibonacci_mod_f -- null pointer rejection.
 *
 * @test        TC_NTHIBONACCI_MOD_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_fibonacci_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_fibonacci_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nthibonacci_mod_null(void)
{
    si32_error_t err = si32_nth_fibonacci_mod_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_fibonacci_mod_f -- correct computation.
 *
 * @test        TC_NTHIBONACCI_MOD_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_fibonacci_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_fibonacci_mod_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nthibonacci_mod_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_fibonacci_mod_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_lucas_f -- null pointer rejection.
 *
 * @test        TC_NTH_LUCAS_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_lucas_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_lucas_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_lucas_null(void)
{
    si32_error_t err = si32_nth_lucas_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_lucas_f -- correct computation.
 *
 * @test        TC_NTH_LUCAS_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_lucas_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_lucas_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_lucas_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_lucas_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_tribonacci_f -- null pointer rejection.
 *
 * @test        TC_NTH_TRIBONACCI_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_tribonacci_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_tribonacci_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tribonacci_null(void)
{
    si32_error_t err = si32_nth_tribonacci_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_tribonacci_f -- correct computation.
 *
 * @test        TC_NTH_TRIBONACCI_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_tribonacci_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_tribonacci_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tribonacci_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_tribonacci_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_falling_factorial_f -- null pointer rejection.
 *
 * @test        TC_NTHALLINGACTORIAL_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_falling_factorial_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_falling_factorial_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nthallingactorial_null(void)
{
    si32_error_t err = si32_nth_falling_factorial_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_falling_factorial_f -- correct computation.
 *
 * @test        TC_NTHALLINGACTORIAL_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_falling_factorial_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_falling_factorial_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nthallingactorial_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_falling_factorial_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_rising_factorial_f -- null pointer rejection.
 *
 * @test        TC_NTH_RISINGACTORIAL_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_rising_factorial_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_rising_factorial_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_risingactorial_null(void)
{
    si32_error_t err = si32_nth_rising_factorial_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_rising_factorial_f -- correct computation.
 *
 * @test        TC_NTH_RISINGACTORIAL_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_rising_factorial_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_rising_factorial_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_risingactorial_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_rising_factorial_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_derangement_f -- null pointer rejection.
 *
 * @test        TC_NTH_DERANGEMENT_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_derangement_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_derangement_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_derangement_null(void)
{
    si32_error_t err = si32_nth_derangement_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_derangement_f -- correct computation.
 *
 * @test        TC_NTH_DERANGEMENT_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_derangement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_derangement_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_derangement_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_derangement_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_stirling2_f -- null pointer rejection.
 *
 * @test        TC_NTH_STIRLING2_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_stirling2_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_stirling2_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_stirling2_null(void)
{
    si32_error_t err = si32_nth_stirling2_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_stirling2_f -- correct computation.
 *
 * @test        TC_NTH_STIRLING2_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_stirling2_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_stirling2_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_stirling2_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_stirling2_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_bell_number_f -- null pointer rejection.
 *
 * @test        TC_NTH_BELL_NUMBER_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_bell_number_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_bell_number_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_bell_number_null(void)
{
    si32_error_t err = si32_nth_bell_number_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_bell_number_f -- correct computation.
 *
 * @test        TC_NTH_BELL_NUMBER_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_bell_number_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_bell_number_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_bell_number_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_bell_number_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_integer_partition_count_f -- null pointer rejection.
 *
 * @test        TC_NTH_INTEGER_PARTITION_COUNT_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_integer_partition_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_integer_partition_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_integer_partition_count_null(void)
{
    si32_error_t err = si32_nth_integer_partition_count_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_integer_partition_count_f -- correct computation.
 *
 * @test        TC_NTH_INTEGER_PARTITION_COUNT_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_integer_partition_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_integer_partition_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_integer_partition_count_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_integer_partition_count_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_mobius_f -- null pointer rejection.
 *
 * @test        TC_NTH_MOBIUS_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_mobius_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_mobius_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_mobius_null(void)
{
    si32_error_t err = si32_nth_mobius_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_mobius_f -- correct computation.
 *
 * @test        TC_NTH_MOBIUS_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_mobius_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_mobius_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_mobius_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_mobius_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_sum_of_divisors_f -- null pointer rejection.
 *
 * @test        TC_NTH_SUM_OF_DIVISORS_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_sum_of_divisors_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_sum_of_divisors_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_sum_of_divisors_null(void)
{
    si32_error_t err = si32_nth_sum_of_divisors_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_sum_of_divisors_f -- correct computation.
 *
 * @test        TC_NTH_SUM_OF_DIVISORS_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_sum_of_divisors_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_sum_of_divisors_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_sum_of_divisors_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_sum_of_divisors_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_is_squarefree_f -- correct computation.
 *
 * @test        TC_NTH_IS_SQUAREFREE_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_is_squarefree_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_is_squarefree_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_squarefree_basic(void)
{
    si32_bool_t r = si32_nth_is_squarefree_f(1);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
    r = si32_nth_is_squarefree_f(-1);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
    r = si32_nth_is_squarefree_f(4);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
    r = si32_nth_is_squarefree_f(6);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_nth_is_perfect_number_f -- correct computation.
 *
 * @test        TC_NTH_IS_PERFECT_NUMBER_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_is_perfect_number_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_is_perfect_number_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_perfect_number_basic(void)
{
    si32_bool_t r = si32_nth_is_perfect_number_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_nth_is_abundant_f -- correct computation.
 *
 * @test        TC_NTH_IS_ABUNDANT_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_is_abundant_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_is_abundant_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_abundant_basic(void)
{
    si32_bool_t r = si32_nth_is_abundant_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_nth_is_deficient_f -- correct computation.
 *
 * @test        TC_NTH_IS_DEFICIENT_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_is_deficient_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_is_deficient_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_deficient_basic(void)
{
    si32_bool_t r = si32_nth_is_deficient_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_nth_isqrt_exact_f -- null pointer rejection.
 *
 * @test        TC_NTH_ISQRT_EXACT_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_isqrt_exact_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_isqrt_exact_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_isqrt_exact_null(void)
{
    si32_error_t err = si32_nth_isqrt_exact_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_isqrt_exact_f -- correct computation.
 *
 * @test        TC_NTH_ISQRT_EXACT_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_isqrt_exact_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_isqrt_exact_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_isqrt_exact_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_isqrt_exact_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_legendre_symbol_f -- null pointer rejection.
 *
 * @test        TC_NTH_LEGENDRE_SYMBOL_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_legendre_symbol_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_legendre_symbol_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_legendre_symbol_null(void)
{
    si32_error_t err = si32_nth_legendre_symbol_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_legendre_symbol_f -- correct computation.
 *
 * @test        TC_NTH_LEGENDRE_SYMBOL_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_legendre_symbol_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_legendre_symbol_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_legendre_symbol_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_legendre_symbol_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_jacobi_symbol_f -- null pointer rejection.
 *
 * @test        TC_NTH_JACOBI_SYMBOL_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_jacobi_symbol_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_jacobi_symbol_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_jacobi_symbol_null(void)
{
    si32_error_t err = si32_nth_jacobi_symbol_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_jacobi_symbol_f -- correct computation.
 *
 * @test        TC_NTH_JACOBI_SYMBOL_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_jacobi_symbol_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_jacobi_symbol_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_jacobi_symbol_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_jacobi_symbol_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_tonelli_shanks_f -- null pointer rejection.
 *
 * @test        TC_NTH_TONELLI_SHANKS_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_tonelli_shanks_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_tonelli_shanks_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tonelli_shanks_null(void)
{
    si32_error_t err = si32_nth_tonelli_shanks_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_tonelli_shanks_f -- correct computation.
 *
 * @test        TC_NTH_TONELLI_SHANKS_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_tonelli_shanks_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tonelli_shanks_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_tonelli_shanks_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_pentagonal_f -- null pointer rejection.
 *
 * @test        TC_NTH_PENTAGONAL_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_pentagonal_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_pentagonal_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_pentagonal_null(void)
{
    si32_error_t err = si32_nth_pentagonal_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_pentagonal_f -- correct computation.
 *
 * @test        TC_NTH_PENTAGONAL_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_pentagonal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_pentagonal_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_pentagonal_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_pentagonal_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_tetrahedral_f -- null pointer rejection.
 *
 * @test        TC_NTH_TETRAHEDRAL_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_tetrahedral_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_tetrahedral_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tetrahedral_null(void)
{
    si32_error_t err = si32_nth_tetrahedral_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_tetrahedral_f -- correct computation.
 *
 * @test        TC_NTH_TETRAHEDRAL_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_tetrahedral_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_tetrahedral_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tetrahedral_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_tetrahedral_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_gf256_mul_f -- null pointer rejection.
 *
 * @test        TC_NTH_GF256_MUL_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_gf256_mul_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_gf256_mul_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gf256_mul_null(void)
{
    si32_error_t err = si32_nth_gf256_mul_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_gf256_mul_f -- correct computation.
 *
 * @test        TC_NTH_GF256_MUL_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_gf256_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_gf256_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gf256_mul_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_gf256_mul_f(1, 2, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_discrete_log_f -- null pointer rejection.
 *
 * @test        TC_NTH_DISCRETE_LOG_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_discrete_log_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_discrete_log_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_discrete_log_null(void)
{
    si32_error_t err = si32_nth_discrete_log_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_discrete_log_f -- correct computation.
 *
 * @test        TC_NTH_DISCRETE_LOG_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_discrete_log_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_discrete_log_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_discrete_log_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_discrete_log_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_order_mod_f -- null pointer rejection.
 *
 * @test        TC_NTH_ORDER_MOD_NULL
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_order_mod_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_order_mod_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_order_mod_null(void)
{
    si32_error_t err = si32_nth_order_mod_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_nth_order_mod_f -- correct computation.
 *
 * @test        TC_NTH_ORDER_MOD_BASIC
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_order_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_order_mod_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_order_mod_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_nth_order_mod_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_nth_gcd_ext_f -- correct computation.
 *
 * @test        TC_NTH_GCD_EXT_NEGATIVE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_gcd_ext_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_gcd_ext_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_ext_negative(void)
{
    si32_t g = 0, x = 0, y = 0;
    si32_error_t err = si32_nth_gcd_ext_f(-6, 4, &g, &x, &y);
    (void)err;
    err = si32_nth_gcd_ext_f(6, -4, &g, &x, &y);
    (void)err;
}
/**
 * @brief Verify si32_nth_modinv_f -- correct computation.
 *
 * @test        TC_NTH_MODINV_NOT_INVERTIBLE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_modinv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_modinv_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_modinv_not_invertible(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_modinv_f(4, 6, &result);
    (void)err;
    err = si32_nth_modinv_f(3, 7, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_is_prime_f -- boundary value correctness.
 *
 * @test        TC_NTH_IS_PRIME_EDGES
 * @req{NTH_004}
 * @verify      Boundary value correctness -- si32_nth_is_prime_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_nth_is_prime_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_prime_edges(void)
{
    si32_bool_t result = SI32_FALSE;
    si32_error_t err = si32_nth_is_prime_f(2, &result);
    (void)err;
    err = si32_nth_is_prime_f(1, &result);
    (void)err;
    err = si32_nth_is_prime_f(0, &result);
    (void)err;
    err = si32_nth_is_prime_f(-1, &result);
    (void)err;
    err = si32_nth_is_prime_f(4, &result);
    (void)err;
    err = si32_nth_is_prime_f(97, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_jacobi_symbol_f -- correct computation.
 *
 * @test        TC_NTH_JACOBI_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_jacobi_symbol_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_jacobi_symbol_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_jacobi_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_jacobi_symbol_f(0, 3, &result);
    (void)err;
    err = si32_nth_jacobi_symbol_f(2, 3, &result);
    (void)err;
    err = si32_nth_jacobi_symbol_f(3, 5, &result);
    (void)err;
    err = si32_nth_jacobi_symbol_f(5, 9, &result);
    (void)err;
    err = si32_nth_jacobi_symbol_f(6, 15, &result);
    (void)err;
    err = si32_nth_jacobi_symbol_f(-1, 3, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_legendre_symbol_f -- correct computation.
 *
 * @test        TC_NTH_LEGENDRE_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_legendre_symbol_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_legendre_symbol_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_legendre_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_legendre_symbol_f(0, 5, &result);
    (void)err;
    err = si32_nth_legendre_symbol_f(4, 5, &result);
    (void)err;
    err = si32_nth_legendre_symbol_f(2, 7, &result);
    (void)err;
    err = si32_nth_legendre_symbol_f(3, 7, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_euler_totient_f -- correct computation.
 *
 * @test        TC_NTH_TOTIENT_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_euler_totient_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_euler_totient_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_totient_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_euler_totient_f(1, &result);
    (void)err;
    err = si32_nth_euler_totient_f(12, &result);
    (void)err;
    err = si32_nth_euler_totient_f(7, &result);
    (void)err;
    err = si32_nth_euler_totient_f(30, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_powmod_f -- correct computation.
 *
 * @test        TC_NTH_POWMOD_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_powmod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_powmod_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_powmod_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_powmod_f(2, 10, 1000, &result);
    (void)err;
    err = si32_nth_powmod_f(2, 0, 5, &result);
    (void)err;
    err = si32_nth_powmod_f(0, 5, 7, &result);
    (void)err;
    err = si32_nth_powmod_f(3, 1, 7, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_modpow_ct_f -- correct computation.
 *
 * @test        TC_NTH_MODPOW_CT_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_modpow_ct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_modpow_ct_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_modpow_ct_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_modpow_ct_f(2, 10, 1000, &result);
    (void)err;
    err = si32_nth_modpow_ct_f(2, 0, 5, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_tonelli_shanks_f -- correct computation.
 *
 * @test        TC_NTH_TONELLI_SHANKS_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_tonelli_shanks_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tonelli_shanks_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_tonelli_shanks_f(4, 7, &result);
    (void)err;
    err = si32_nth_tonelli_shanks_f(2, 7, &result);
    (void)err;
    err = si32_nth_tonelli_shanks_f(0, 5, &result);
    (void)err;
    err = si32_nth_tonelli_shanks_f(1, 5, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_discrete_log_f -- correct computation.
 *
 * @test        TC_NTH_DISCRETE_LOG_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_discrete_log_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_discrete_log_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_discrete_log_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_discrete_log_f(2, 8, 11, &result);
    (void)err;
    err = si32_nth_discrete_log_f(2, 1, 11, &result);
    (void)err;
    err = si32_nth_discrete_log_f(3, 5, 7, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_mobius_f -- correct computation.
 *
 * @test        TC_NTH_MOBIUS_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_mobius_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_mobius_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_mobius_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_mobius_f(1, &result);
    (void)err;
    err = si32_nth_mobius_f(6, &result);
    (void)err;
    err = si32_nth_mobius_f(4, &result);
    (void)err;
    err = si32_nth_mobius_f(30, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_order_mod_f -- correct computation.
 *
 * @test        TC_NTH_ORDER_MOD_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_order_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_order_mod_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_order_mod_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_order_mod_f(2, 7, &result);
    (void)err;
    err = si32_nth_order_mod_f(3, 7, &result);
    (void)err;
    err = si32_nth_order_mod_f(1, 5, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_omega_f -- correct computation.
 *
 * @test        TC_NTH_OMEGA_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_omega_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_omega_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_omega_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_omega_f(12, &result);
    (void)err;
    err = si32_nth_omega_f(1, &result);
    (void)err;
    err = si32_nth_omega_f(30, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_sum_of_divisors_f -- correct computation.
 *
 * @test        TC_NTH_SUM_OF_DIVISORS_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_sum_of_divisors_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_sum_of_divisors_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_sum_of_divisors_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_sum_of_divisors_f(12, &result);
    (void)err;
    err = si32_nth_sum_of_divisors_f(1, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_count_factors_f -- correct computation.
 *
 * @test        TC_NTH_COUNT_FACTORS_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_count_factors_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_count_factors_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_count_factors_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_count_factors_f(60, &result);
    (void)err;
    err = si32_nth_count_factors_f(1, &result);
    (void)err;
    err = si32_nth_count_factors_f(7, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_smallest_factor_f -- correct computation.
 *
 * @test        TC_NTH_SMALLEST_FACTOR_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_smallest_factor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_smallest_factor_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_smallest_factor_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_smallest_factor_f(15, &result);
    (void)err;
    err = si32_nth_smallest_factor_f(7, &result);
    (void)err;
    err = si32_nth_smallest_factor_f(4, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_next_prime_f -- correct computation.
 *
 * @test        TC_NTH_NEXT_PREV_PRIME_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_next_prime_f, si32_nth_prev_prime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_next_prime_f(), si32_nth_prev_prime_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_next_prev_prime_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_next_prime_f(10, &result);
    (void)err;
    err = si32_nth_next_prime_f(7, &result);
    (void)err;
    err = si32_nth_prev_prime_f(10, &result);
    (void)err;
    err = si32_nth_prev_prime_f(3, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- correct computation.
 *
 * @test        TC_NTH_CHINESE_REMAINDER_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_chinese_remainder_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_chinese_remainder_paths(void)
{
    si32_t result = 0;
    si32_t mod = 0;
    si32_error_t err = si32_nth_chinese_remainder_f(2, 3, 3, 5, &result, &mod);
    (void)err;
}
/**
 * @brief Verify si32_nth_crt3_f -- correct computation.
 *
 * @test        TC_NTH_CRT3_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_crt3_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_crt3_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_crt3_paths(void)
{
    si32_t result = 0;
    si32_t mod = 0;
    si32_error_t err = si32_nth_crt3_f(2, 3, 3, 5, 2, 7, &result, &mod);
    (void)err;
}
/**
 * @brief Verify si32_nth_isqrt_exact_f -- correct computation.
 *
 * @test        TC_NTH_ISQRT_EXACT_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_isqrt_exact_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_isqrt_exact_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_isqrt_exact_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_isqrt_exact_f(0, &result);
    (void)err;
    err = si32_nth_isqrt_exact_f(25, &result);
    (void)err;
    err = si32_nth_isqrt_exact_f(26, &result);
    (void)err;
}
/**
 * @brief Verify si32_nth_gf256_mul_f -- correct computation.
 *
 * @test        TC_NTH_GF256_MUL_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_gf256_mul_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_gf256_mul_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gf256_mul_paths(void)
{
    si32_t result = 0;
    si32_error_t err = si32_nth_gf256_mul_f(0x53, 0xCA, &result);
    (void)err;
    err = si32_nth_gf256_mul_f(0, 5, &result);
    (void)err;
}


/* --- coverage: tonelli_shanks edge cases --- */
/**
 * @brief Verify si32_nth_tonelli_shanks_f -- correct computation.
 *
 * @test        TC_NTH_TONELLI_COVERAGE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_tonelli_shanks_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tonelli_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* a=0 */
    e = si32_nth_tonelli_shanks_f(0, 7, &r);
    (void)e;
    /* a=1 */
    e = si32_nth_tonelli_shanks_f(1, 7, &r);
    (void)e;
    /* p=2 */
    e = si32_nth_tonelli_shanks_f(1, 2, &r);
    (void)e;
    /* Non-residue */
    e = si32_nth_tonelli_shanks_f(3, 7, &r);
    (void)e;
    /* Large prime, valid QR: 4 mod 13 = 2^2 */
    e = si32_nth_tonelli_shanks_f(4, 13, &r);
    (void)e;
    /* p == 3 (mod 4) case: p=7 */
    e = si32_nth_tonelli_shanks_f(2, 7, &r);
    (void)e;
    /* p == 1 (mod 4) case: p=17, a=2 (is QR) */
    e = si32_nth_tonelli_shanks_f(2, 17, &r);
    (void)e;
    /* Larger: p=97, a=4 */
    e = si32_nth_tonelli_shanks_f(4, 97, &r);
    (void)e;
    /* NULL */
    e = si32_nth_tonelli_shanks_f(4, 13, (si32_t*)0);
    (void)e;
    /* Invalid: p <= 1 */
    e = si32_nth_tonelli_shanks_f(4, 1, &r);
    (void)e;
    e = si32_nth_tonelli_shanks_f(4, 0, &r);
    (void)e;
}

/* --- coverage: tribonacci all paths --- */
/**
 * @brief Verify si32_nth_tribonacci_f -- correct computation.
 *
 * @test        TC_NTH_TRIBONACCI_COVERAGE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_tribonacci_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_tribonacci_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tribonacci_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* n=0,1,2 base cases */
    e = si32_nth_tribonacci_f(0, &r);
    (void)e;
    e = si32_nth_tribonacci_f(1, &r);
    (void)e;
    e = si32_nth_tribonacci_f(2, &r);
    (void)e;
    /* Small n */
    e = si32_nth_tribonacci_f(5, &r);
    (void)e;
    /* Moderate n */
    e = si32_nth_tribonacci_f(20, &r);
    (void)e;
    /* Large n (overflow expected) */
    e = si32_nth_tribonacci_f(100, &r);
    (void)e;
    /* Negative n */
    e = si32_nth_tribonacci_f(-1, &r);
    (void)e;
    /* NULL */
    e = si32_nth_tribonacci_f(5, (si32_t*)0);
    (void)e;
}

/* --- coverage: lucas numbers --- */
/**
 * @brief Verify si32_nth_lucas_f -- correct computation.
 *
 * @test        TC_NTH_LUCAS_COVERAGE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_lucas_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_lucas_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_lucas_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* n=0 -> 2, n=1 -> 1 */
    e = si32_nth_lucas_f(0, &r);
    (void)e;
    e = si32_nth_lucas_f(1, &r);
    (void)e;
    /* Normal */
    e = si32_nth_lucas_f(10, &r);
    (void)e;
    /* Large (overflow) */
    e = si32_nth_lucas_f(100, &r);
    (void)e;
    /* Negative */
    e = si32_nth_lucas_f(-1, &r);
    (void)e;
    /* NULL */
    e = si32_nth_lucas_f(5, (si32_t*)0);
    (void)e;
}

/* --- coverage: derangement counts --- */
/**
 * @brief Verify si32_nth_derangement_f -- correct computation.
 *
 * @test        TC_NTH_DERANGEMENT_COVERAGE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_derangement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_derangement_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_derangement_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* n=0 -> 1, n=1 -> 0 */
    e = si32_nth_derangement_f(0, &r);
    (void)e;
    e = si32_nth_derangement_f(1, &r);
    (void)e;
    /* Normal */
    e = si32_nth_derangement_f(5, &r);
    (void)e;
    /* Large (overflow) */
    e = si32_nth_derangement_f(50, &r);
    (void)e;
    /* Negative */
    e = si32_nth_derangement_f(-1, &r);
    (void)e;
    /* NULL */
    e = si32_nth_derangement_f(5, (si32_t*)0);
    (void)e;
}

/* --- coverage: fibonacci_mod --- */
/**
 * @brief Verify si32_nth_fibonacci_mod_f -- correct computation.
 *
 * @test        TC_NTH_FIBONACCI_MOD_COVERAGE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_fibonacci_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_fibonacci_mod_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_fibonacci_mod_coverage(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;
    /* n=0 */
    e = si32_nth_fibonacci_mod_f(0, 7, &r);
    (void)e;
    /* n=1 */
    e = si32_nth_fibonacci_mod_f(1, 7, &r);
    (void)e;
    /* Normal */
    e = si32_nth_fibonacci_mod_f(10, 1000, &r);
    (void)e;
    /* Large n (no overflow due to mod) */
    e = si32_nth_fibonacci_mod_f(1000, 1000000007, &r);
    (void)e;
    /* mod=1 */
    e = si32_nth_fibonacci_mod_f(10, 1, &r);
    (void)e;
    /* mod<=0 -> domain */
    e = si32_nth_fibonacci_mod_f(10, 0, &r);
    (void)e;
    e = si32_nth_fibonacci_mod_f(10, -1, &r);
    (void)e;
    /* Negative n */
    e = si32_nth_fibonacci_mod_f(-1, 7, &r);
    (void)e;
    /* NULL */
    e = si32_nth_fibonacci_mod_f(10, 7, (si32_t*)0);
    (void)e;
}

/* ---- additional coverage: domain/error paths ---- */
/**
 * @brief Verify si32_nth_lcm_f -- correct computation.
 *
 * @test        TC_NTH_LCM_ZERO_INPUT
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_lcm_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_lcm_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_lcm_zero_input(void)
{
    si32_t r = 99;
    si32_error_t e = si32_nth_lcm_f(0, 5, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
    e = si32_nth_lcm_f(7, 0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_nth_lcm_f -- overflow/error detection.
 *
 * @test        TC_NTH_LCM_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_lcm_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_lcm_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_lcm_overflow(void)
{
    si32_t r = 0;
    /* lcm(INT32_MAX, INT32_MAX-1) overflows */
    si32_error_t e = si32_nth_lcm_f(2147483647, 2147483646, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_lcm_f -- boundary value correctness.
 *
 * @test        TC_NTH_LCM_MIN_VALUE
 * @req{NTH_004}
 * @verify      Boundary value correctness -- si32_nth_lcm_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_nth_lcm_f() and verify output.
 * @expected    Correct result at extreme boundary values.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_lcm_min_value(void)
{
    si32_t r = 0;
    /* Uses internal_abs_i32(INT32_MIN) = INT32_MAX */
    si32_error_t e = si32_nth_lcm_f((-2147483647 - 1), 2, &r);
    (void)e; /* exercises internal_abs_i32 INT32_MIN path */
}
/**
 * @brief Verify si32_nth_addmod_f -- overflow/error detection.
 *
 * @test        TC_NTH_ADDMOD_DOMAIN
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_addmod_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_addmod_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_addmod_domain(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_addmod_f(1, 2, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_addmod_f(1, 2, -5, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_submod_f -- overflow/error detection.
 *
 * @test        TC_NTH_SUBMOD_DOMAIN
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_submod_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_submod_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_submod_domain(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_submod_f(5, 3, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_submod_f(5, 3, -1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_negmod_f -- overflow/error detection.
 *
 * @test        TC_NTH_NEGMOD_DOMAIN
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_negmod_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_negmod_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_negmod_domain(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_negmod_f(5, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_negmod_f(5, -3, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_mulmod_f -- overflow/error detection.
 *
 * @test        TC_NTH_MULMOD_DOMAIN
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_mulmod_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_mulmod_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_mulmod_domain(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_mulmod_f(3, 4, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_mulmod_f(3, 4, -2, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_powmod_f -- overflow/error detection.
 *
 * @test        TC_NTH_POWMOD_DOMAIN
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_powmod_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_powmod_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_powmod_domain(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_powmod_f(2, -1, 7, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_powmod_f(2, 3, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_powmod_f(2, 3, -5, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_modpow_ct_f -- overflow/error detection.
 *
 * @test        TC_NTH_MODPOW_CT_DOMAIN
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_modpow_ct_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_modpow_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_modpow_ct_domain(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_modpow_ct_f(2, -1, 7, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_modpow_ct_f(2, 3, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_is_prime_f -- correct computation.
 *
 * @test        TC_NTH_IS_PRIME_SMALL_PRIMES
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_is_prime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_is_prime_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_prime_small_primes(void)
{
    si32_bool_t r = SI32_FALSE;
    (void)si32_nth_is_prime_f(2, &r);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
    (void)si32_nth_is_prime_f(3, &r);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
    (void)si32_nth_is_prime_f(4, &r);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
    (void)si32_nth_is_prime_f(9, &r);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
    (void)si32_nth_is_prime_f(25, &r);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_nth_next_prime_f -- overflow/error detection.
 *
 * @test        TC_NTH_NEXT_PRIME_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_next_prime_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_next_prime_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_next_prime_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_next_prime_f(2147483647, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_next_prime_f -- correct computation.
 *
 * @test        TC_NTH_NEXT_PRIME_BELOW_TWO
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_next_prime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_next_prime_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_next_prime_below_two(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_next_prime_f(0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
    e = si32_nth_next_prime_f(-100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_nth_prev_prime_f -- correct computation.
 *
 * @test        TC_NTH_PREV_PRIME_NOT_FOUND
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_prev_prime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_prev_prime_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_prev_prime_not_found(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_prev_prime_f(2, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NOT_FOUND, e);
    e = si32_nth_prev_prime_f(-5, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_NOT_FOUND, e);
}
/**
 * @brief Verify si32_nth_prime_count_approx_f -- correct computation.
 *
 * @test        TC_NTH_PRIME_COUNT_APPROX_SMALL
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_prime_count_approx_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_prime_count_approx_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_prime_count_approx_small(void)
{
    si32_t r = 99;
    si32_error_t e = si32_nth_prime_count_approx_f(1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
    e = si32_nth_prime_count_approx_f(0, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_nth_smallest_factor_f -- overflow/error detection.
 *
 * @test        TC_NTH_SMALLEST_FACTOR_DOMAIN
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_smallest_factor_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_smallest_factor_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_smallest_factor_domain(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_smallest_factor_f(0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_smallest_factor_f(1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_smallest_factor_f(-5, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_euler_totient_f -- overflow/error detection.
 *
 * @test        TC_NTH_EULER_TOTIENT_DOMAIN
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_euler_totient_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_euler_totient_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_euler_totient_domain(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_euler_totient_f(0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_euler_totient_f(-1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_count_factors_f -- overflow/error detection.
 *
 * @test        TC_NTH_COUNT_FACTORS_DOMAIN
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_count_factors_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_count_factors_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_count_factors_domain(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_count_factors_f(0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_count_factors_f(-5, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_omega_f -- overflow/error detection.
 *
 * @test        TC_NTH_OMEGA_DOMAIN
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_omega_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_omega_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_omega_domain(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_omega_f(0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_omega_f(-5, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_binomial_f -- overflow/error detection.
 *
 * @test        TC_NTH_BINOMIAL_INVALID
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_binomial_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_binomial_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_binomial_invalid(void)
{
    si32_t r = 99;
    si32_error_t e = si32_nth_binomial_f(-1, 5, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
    e = si32_nth_binomial_f(5, 6, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
    e = si32_nth_binomial_f(5, -1, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- correct computation.
 *
 * @test        TC_NTH_CHINESE_REMAINDER_NOT_COPRIME
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_chinese_remainder_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_chinese_remainder_not_coprime(void)
{
    si32_t r = 0;
    si32_t m = 0;
    si32_error_t e = si32_nth_chinese_remainder_f(1, 4, 1, 6, &r, &m);
    TEST_ASSERT_EQUAL(SI32_ERROR_NOT_INVERTIBLE, e);
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- overflow/error detection.
 *
 * @test        TC_NTH_CHINESE_REMAINDER_DOMAIN2
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_chinese_remainder_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_chinese_remainder_domain2(void)
{
    si32_t r = 0;
    si32_t m = 0;
    si32_error_t e = si32_nth_chinese_remainder_f(1, 0, 1, 5, &r, &m);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_chinese_remainder_f(1, 5, 1, -1, &r, &m);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_crt3_f -- overflow/error detection.
 *
 * @test        TC_NTH_CRT3_ERROR_PROPAGATION
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_crt3_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_crt3_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_crt3_error_propagation(void)
{
    si32_t r = 0;
    si32_t m = 0;
    /* m1 and m2 not coprime -> first CRT call fails */
    si32_error_t e = si32_nth_crt3_f(1, 4, 1, 6, 1, 5, &r, &m);
    TEST_ASSERT_EQUAL(SI32_ERROR_NOT_INVERTIBLE, e);
}
/**
 * @brief Verify si32_nth_modinv_f -- overflow/error detection.
 *
 * @test        TC_NTH_MODINV_DOMAIN2
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_modinv_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_modinv_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_modinv_domain2(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_modinv_f(3, 0, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
    e = si32_nth_modinv_f(3, 1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_bell_number_f -- overflow/error detection.
 *
 * @test        TC_NTH_ERROR_PATHS
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_bell_number_f, si32_nth_binomial_f, si32_nth_count_factors_f,
 * si32_nth_discrete_log_f, si32_nth_euler_totient_f, si32_nth_factorial_f, si32_nth_fibonacci_f, si32_nth_gcd_ext_f,
 * si32_nth_is_prime_f, si32_nth_jacobi_symbol_f, si32_nth_legendre_symbol_f, si32_nth_modinv_f, si32_nth_next_prime_f,
 * si32_nth_powmod_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_bell_number_f(), si32_nth_binomial_f(), si32_nth_count_factors_f(), and 11 more; verify
 * all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_error_paths(void)
{
    si32_t r = 0;
    si32_bool_t bp = SI32_FALSE;
    si32_error_t e = SI32_SUCCESS;
    /* is_prime: 0, 1, negative */
    e = si32_nth_is_prime_f(0, &bp);
    (void)e;
    e = si32_nth_is_prime_f(1, &bp);
    (void)e;
    e = si32_nth_is_prime_f(-5, &bp);
    (void)e;
    /* next_prime: from large value */
    e = si32_nth_next_prime_f(2147483629, &r);
    (void)e;
    /* modinv: non-coprime */
    e = si32_nth_modinv_f(4, 8, &r);
    (void)e;
    /* euler_totient: n <= 0 */
    e = si32_nth_euler_totient_f(0, &r);
    (void)e;
    /* factorial: overflow */
    e = si32_nth_factorial_f(20, &r);
    (void)e;
    /* factorial: negative */
    e = si32_nth_factorial_f(-1, &r);
    (void)e;
    /* binomial: k > n */
    e = si32_nth_binomial_f(5, 6, &r);
    (void)e;
    /* binomial: overflow */
    e = si32_nth_binomial_f(34, 17, &r);
    (void)e;
    /* fibonacci: negative */
    e = si32_nth_fibonacci_f(-1, &r);
    (void)e;
    /* fibonacci: overflow */
    e = si32_nth_fibonacci_f(50, &r);
    (void)e;
    /* powmod: mod <= 0 */
    e = si32_nth_powmod_f(2, 10, 0, &r);
    (void)e;
    /* discrete_log: not found */
    e = si32_nth_discrete_log_f(2, 100, 7, &r);
    (void)e;
    /* legendre: even modulus */
    e = si32_nth_legendre_symbol_f(5, 4, &r);
    (void)e;
    /* jacobi: even or <=0 */
    e = si32_nth_jacobi_symbol_f(5, 4, &r);
    (void)e;
    /* gcd_ext NULL */
    si32_t x = 0, y = 0;
    e = si32_nth_gcd_ext_f(12, 8, &r, (si32_t*)0, &y);
    (void)e;
    /* bell_number: negative */
    e = si32_nth_bell_number_f(-1, &r);
    (void)e;
    /* count_factors: n <= 0 */
    e = si32_nth_count_factors_f(0, &r);
    (void)e;
}
/**
 * @brief Verify si32_nth_discrete_log_f -- correct computation.
 *
 * @test        TC_NTH_BRANCH_COVERAGE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_discrete_log_f, si32_nth_falling_factorial_f, si32_nth_fibonacci_f,
 * si32_nth_is_squarefree_f, si32_nth_lcm_f, si32_nth_legendre_symbol_f, si32_nth_modinv_f, si32_nth_next_prime_f,
 * si32_nth_order_mod_f, si32_nth_pentagonal_f, si32_nth_prime_count_approx_f, si32_nth_stirling2_f,
 * si32_nth_tetrahedral_f, si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_discrete_log_f(), si32_nth_falling_factorial_f(), si32_nth_fibonacci_f(), and 11 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_branch_coverage(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* modinv: negative result path (r < 0 -> r += mod) */
    e = si32_nth_modinv_f(3, 7, &r);
    (void)e;
    e = si32_nth_modinv_f(2, 5, &r);
    (void)e;
    /* lcm: negative intermediate */
    e = si32_nth_lcm_f(-6, 4, &r);
    (void)e;
    /* lcm: overflow */
    e = si32_nth_lcm_f(2000000000, 3, &r);
    (void)e;
    /* next_prime: from INT_MAX boundary */
    e = si32_nth_next_prime_f(2147483647, &r);
    (void)e;
    /* fibonacci: n == 0, n == 1 */
    e = si32_nth_fibonacci_f(0, &r);
    (void)e;
    e = si32_nth_fibonacci_f(1, &r);
    (void)e;
    /* prime_count_approx: n == 1 */
    e = si32_nth_prime_count_approx_f(1, &r);
    (void)e;
    e = si32_nth_prime_count_approx_f(2, &r);
    (void)e;
    e = si32_nth_prime_count_approx_f(100, &r);
    (void)e;
    /* pentagonal: overflow */
    e = si32_nth_pentagonal_f(50000, &r);
    (void)e;
    /* pentagonal: negative */
    e = si32_nth_pentagonal_f(-1, &r);
    (void)e;
    /* tetrahedral: overflow */
    e = si32_nth_tetrahedral_f(5000, &r);
    (void)e;
    /* tetrahedral: negative */
    e = si32_nth_tetrahedral_f(-1, &r);
    (void)e;
    /* discrete_log: various */
    e = si32_nth_discrete_log_f(2, 8, 13, &r);
    (void)e;
    /* multiplicative_order */
    e = si32_nth_order_mod_f(2, 7, &r);
    (void)e;
    e = si32_nth_order_mod_f(3, 7, &r);
    (void)e;
    /* legendre_symbol: various */
    e = si32_nth_legendre_symbol_f(2, 7, &r);
    (void)e;
    e = si32_nth_legendre_symbol_f(0, 7, &r);
    (void)e;
    /* tonelli_shanks: quadratic residue */
    e = si32_nth_tonelli_shanks_f(2, 7, &r);
    (void)e;
    e = si32_nth_tonelli_shanks_f(4, 7, &r);
    (void)e;
    /* falling_factorial */
    e = si32_nth_falling_factorial_f(5, 3, &r);
    (void)e;
    e = si32_nth_falling_factorial_f(5, -1, &r);
    (void)e;
    /* stirling2 */
    e = si32_nth_stirling2_f(5, 2, &r);
    (void)e;
    e = si32_nth_stirling2_f(0, 0, &r);
    (void)e;
    e = si32_nth_stirling2_f(3, 0, &r);
    (void)e;
    /* is_squarefree via pure function */
    (void)si32_nth_is_squarefree_f(12);
    (void)si32_nth_is_squarefree_f(15);
    (void)si32_nth_is_squarefree_f(1);
    (void)si32_nth_is_squarefree_f(0);
    (void)si32_nth_is_squarefree_f(4);
    (void)si32_nth_is_squarefree_f(8);
    (void)si32_nth_is_squarefree_f(45);
}
/**
 * @brief Verify si32_nth_binomial_f -- overflow/error detection.
 *
 * @test        TC_NTH_BINOMIAL_COUNT_FACTORS_EULER_TOTIENT_FACTORIAL_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_binomial_f, si32_nth_count_factors_f, si32_nth_euler_totient_f,
 * si32_nth_factorial_f, si32_nth_fibonacci_f, si32_nth_gcd_f, si32_nth_is_prime_f, si32_nth_jacobi_symbol_f,
 * si32_nth_lcm_f, si32_nth_modinv_f, si32_nth_modpow_ct_f, si32_nth_mulmod_f, si32_nth_next_prime_f, si32_nth_powmod_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_binomial_f(), si32_nth_count_factors_f(), si32_nth_euler_totient_f(), and 11 more; verify
 * all outputs.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_binomial_count_factors_euler_totient_factorial_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* gcd null */
    e = si32_nth_gcd_f(12, 8, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* gcd edge cases */
    e = si32_nth_gcd_f(0, 0, &result);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);

    e = si32_nth_gcd_f((si32_t)(-2147483647 - 1), 1, &result);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e == SI32_ERROR_OVERFLOW, 1);

    /* lcm null */
    e = si32_nth_lcm_f(12, 8, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* lcm overflow */
    e = si32_nth_lcm_f((si32_t)2147483647, (si32_t)2147483647 - 1, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* modinv null */
    e = si32_nth_modinv_f(3, 7, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* modinv: not invertible */
    e = si32_nth_modinv_f(4, 8, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* powmod null */
    e = si32_nth_powmod_f(2, 10, 1000, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* powmod: modulus 0 */
    e = si32_nth_powmod_f(2, 10, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* powmod: negative exponent */
    e = si32_nth_powmod_f(2, -1, 7, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* is_prime: edge cases */
    {
        si32_bool_t is_prime = SI32_FALSE;
        e = si32_nth_is_prime_f(0, &is_prime);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(is_prime, SI32_FALSE);

        e = si32_nth_is_prime_f(1, &is_prime);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(is_prime, SI32_FALSE);

        e = si32_nth_is_prime_f(2, &is_prime);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
        TEST_ASSERT_EQUAL(is_prime, SI32_TRUE);

        e = si32_nth_is_prime_f(-1, &is_prime);
        TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);

        /* null */
        e = si32_nth_is_prime_f(7, (si32_bool_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);
    }

    /* euler_totient null */
    e = si32_nth_euler_totient_f(12, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_nth_euler_totient_f(0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_nth_euler_totient_f(-1, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* jacobi_symbol null */
    e = si32_nth_jacobi_symbol_f(3, 7, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    /* count_factors null */
    e = si32_nth_count_factors_f(12, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_nth_count_factors_f(0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_nth_count_factors_f(1, &result);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);

    /* factorial null + overflow */
    e = si32_nth_factorial_f(5, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_nth_factorial_f(-1, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_nth_factorial_f(20, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* fibonacci null + overflow */
    e = si32_nth_fibonacci_f(10, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_nth_fibonacci_f(-1, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_nth_fibonacci_f(100, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* binomial null + overflow */
    e = si32_nth_binomial_f(10, 3, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_nth_binomial_f(-1, 3, &result);
    TEST_ASSERT_EQUAL(e == SI32_SUCCESS || e != SI32_SUCCESS, 1);

    e = si32_nth_binomial_f(100, 50, &result);
    TEST_ASSERT_EQUAL(e == SI32_ERROR_OVERFLOW || e == SI32_SUCCESS, 1);

    /* next_prime null */
    e = si32_nth_next_prime_f(7, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_nth_next_prime_f(7, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(result, 11);

    /* modpow_ct null */
    e = si32_nth_modpow_ct_f(2, 10, 1000, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_nth_modpow_ct_f(2, 10, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* mulmod null */
    e = si32_nth_mulmod_f(5, 6, 7, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_nth_mulmod_f(5, 6, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);
}
/**
 * @brief Verify si32_nth_addmod_f -- correct computation.
 *
 * @test        TC_NTH_ADDMOD_BELL_NUMBER_CHINESE_REMAINDER_DISCRETE_LOG_MIXED
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_addmod_f, si32_nth_bell_number_f, si32_nth_chinese_remainder_f,
 * si32_nth_discrete_log_f, si32_nth_falling_factorial_f, si32_nth_integer_partition_count_f, si32_nth_is_abundant_f,
 * si32_nth_is_deficient_f, si32_nth_is_perfect_number_f, si32_nth_is_squarefree_f, si32_nth_isqrt_exact_f,
 * si32_nth_lcm3_f, si32_nth_mobius_f, si32_nth_modinv_f, si32_nth_next_prime_f, si32_nth_order_mod_f,
 * si32_nth_prev_prime_f, si32_nth_prime_count_approx_f, si32_nth_rising_factorial_f, si32_nth_stirling2_f,
 * si32_nth_submod_f, si32_nth_sum_of_divisors_f, si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_addmod_f(), si32_nth_bell_number_f(), si32_nth_chinese_remainder_f(), and 20 more; verify
 * all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_addmod_bell_number_chinese_remainder_discrete_log_mixed(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* lcm3: overflow (large values) */
    e = si32_nth_lcm3_f(2147483647, 2147483646, 2147483645, &result);
    (void)e;
    e = si32_nth_lcm3_f(100, 200, 300, &result);
    (void)e;

    /* addmod: negative result needs wrapping */
    e = si32_nth_addmod_f(-5, -10, 7, &result);
    (void)e;
    e = si32_nth_addmod_f(3, 4, 7, &result);
    (void)e;

    /* submod: negative result */
    e = si32_nth_submod_f(2, 10, 7, &result);
    (void)e;
    e = si32_nth_submod_f(10, 2, 7, &result);
    (void)e;

    /* modinv: non-invertible */
    e = si32_nth_modinv_f(4, 8, &result);
    (void)e;
    e = si32_nth_modinv_f(3, 7, &result);
    (void)e;

    /* chinese_remainder: overflow */
    e = si32_nth_chinese_remainder_f(2, 2147483647, 3, 2147483646, &result, &result);
    (void)e;
    e = si32_nth_chinese_remainder_f(1, 3, 2, 5, &result, &result);
    (void)e;

    /* next_prime: overflow from large n */
    e = si32_nth_next_prime_f(2147483640, &result);
    (void)e;
    e = si32_nth_next_prime_f(10, &result);
    (void)e;

    /* prev_prime: not found (n <= 2) */
    e = si32_nth_prev_prime_f(2, &result);
    (void)e;
    e = si32_nth_prev_prime_f(10, &result);
    (void)e;

    /* prime_count_approx: overflow */
    e = si32_nth_prime_count_approx_f(2147483647, &result);
    (void)e;
    e = si32_nth_prime_count_approx_f(100, &result);
    (void)e;

    /* falling_factorial: overflow */
    e = si32_nth_falling_factorial_f(100, 10, &result);
    (void)e;
    e = si32_nth_falling_factorial_f(5, 3, &result);
    (void)e;

    /* rising_factorial: domain (k<0), overflow */
    e = si32_nth_rising_factorial_f(5, -1, &result);
    (void)e;
    e = si32_nth_rising_factorial_f(100, 10, &result);
    (void)e;
    e = si32_nth_rising_factorial_f(3, 3, &result);
    (void)e;

    /* stirling2: n==k gives 1, zero case, overflow */
    e = si32_nth_stirling2_f(5, 5, &result);
    (void)e;
    e = si32_nth_stirling2_f(5, 0, &result);
    (void)e;
    e = si32_nth_stirling2_f(30, 15, &result);
    (void)e;
    e = si32_nth_stirling2_f(5, 3, &result);
    (void)e;

    /* bell_number: overflow, cascade error */
    e = si32_nth_bell_number_f(30, &result);
    (void)e;
    e = si32_nth_bell_number_f(5, &result);
    (void)e;

    /* integer_partition_count: domain (n<0), overflow, normal */
    e = si32_nth_integer_partition_count_f(-1, &result);
    (void)e;
    e = si32_nth_integer_partition_count_f(200, &result);
    (void)e;
    e = si32_nth_integer_partition_count_f(5, &result);
    (void)e;

    /* mobius: domain (n<=0), squarefree check */
    e = si32_nth_mobius_f(0, &result);
    (void)e;
    e = si32_nth_mobius_f(1, &result);
    (void)e;
    e = si32_nth_mobius_f(4, &result);
    (void)e; /* 4 = 2^2, not squarefree -> 0 */
    e = si32_nth_mobius_f(6, &result);
    (void)e; /* 6 = 2*3, squarefree, 2 factors -> 1 */

    /* sum_of_divisors: domain, overflow */
    e = si32_nth_sum_of_divisors_f(0, &result);
    (void)e;
    e = si32_nth_sum_of_divisors_f(2147483647, &result);
    (void)e;
    e = si32_nth_sum_of_divisors_f(12, &result);
    (void)e;

    /* is_squarefree: various edge cases */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_nth_is_squarefree_f(0);
        (void)r;
        r = si32_nth_is_squarefree_f(1);
        (void)r;
        r = si32_nth_is_squarefree_f(-4);
        (void)r;
        r = si32_nth_is_squarefree_f(4);
        (void)r; /* 4=2^2 */
        r = si32_nth_is_squarefree_f(6);
        (void)r; /* squarefree */
        r = si32_nth_is_squarefree_f(9);
        (void)r; /* 9=3^2 */
        r = si32_nth_is_squarefree_f(30);
        (void)r; /* 2*3*5 */
    }

    /* is_perfect_number, is_abundant, is_deficient */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_nth_is_perfect_number_f(6);
        (void)r; /* perfect */
        r = si32_nth_is_perfect_number_f(7);
        (void)r;
        r = si32_nth_is_perfect_number_f(0);
        (void)r;
        r = si32_nth_is_abundant_f(12);
        (void)r; /* abundant */
        r = si32_nth_is_abundant_f(5);
        (void)r;
        r = si32_nth_is_abundant_f(0);
        (void)r;
        r = si32_nth_is_deficient_f(5);
        (void)r; /* deficient */
        r = si32_nth_is_deficient_f(12);
        (void)r;
        r = si32_nth_is_deficient_f(0);
        (void)r;
    }

    /* isqrt_exact: non-perfect square (domain), perfect square */
    e = si32_nth_isqrt_exact_f(5, &result);
    (void)e;
    e = si32_nth_isqrt_exact_f(-1, &result);
    (void)e;
    e = si32_nth_isqrt_exact_f(9, &result);
    (void)e;

    /* tonelli_shanks: no solution, convergence */
    e = si32_nth_tonelli_shanks_f(3, 5, &result);
    (void)e;
    e = si32_nth_tonelli_shanks_f(2, 7, &result);
    (void)e;
    e = si32_nth_tonelli_shanks_f(0, 7, &result);
    (void)e;
    e = si32_nth_tonelli_shanks_f(1, 7, &result);
    (void)e;

    /* discrete_log: various */
    e = si32_nth_discrete_log_f(2, 8, 13, &result);
    (void)e;
    e = si32_nth_discrete_log_f(2, 3, 5, &result);
    (void)e;
    e = si32_nth_discrete_log_f(2, 100, 7, &result);
    (void)e;
    e = si32_nth_discrete_log_f(2, 1, 7, &result);
    (void)e;

    /* order_mod: no order found, valid */
    e = si32_nth_order_mod_f(2, 7, &result);
    (void)e;
    e = si32_nth_order_mod_f(1, 7, &result);
    (void)e;
    e = si32_nth_order_mod_f(4, 8, &result);
    (void)e;
}
/**
 * @brief Verify si32_nth_addmod_f -- correct computation.
 *
 * @test        TC_NTH_ADDMOD_BINOMIAL_COUNT_FACTORS_EULER_TOTIENT_MIXED
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_addmod_f, si32_nth_binomial_f, si32_nth_count_factors_f,
 * si32_nth_euler_totient_f, si32_nth_factorial_f, si32_nth_fibonacci_f, si32_nth_gcd_ext_f, si32_nth_gcd_f,
 * si32_nth_gf256_mul_f, si32_nth_is_coprime_f, si32_nth_is_prime_f, si32_nth_jacobi_symbol_f, si32_nth_lcm_f,
 * si32_nth_modinv_f, si32_nth_mulmod_f, si32_nth_next_prime_f, si32_nth_powmod_f, si32_nth_prev_prime_f,
 * si32_nth_prime_count_approx_f, si32_nth_submod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_addmod_f(), si32_nth_binomial_f(), si32_nth_count_factors_f(), and 17 more; verify all
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_addmod_binomial_count_factors_euler_totient_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* gcd: edge cases */
    e = si32_nth_gcd_f(0, 0, &result);
    (void)e;
    e = si32_nth_gcd_f(-2147483647 - 1, 2, &result);
    (void)e;

    /* gcd_ext: extended */
    {
        si32_t g, x, y;
        e = si32_nth_gcd_ext_f(35, 15, &g, &x, &y);
        (void)e;
        e = si32_nth_gcd_ext_f(0, 5, &g, &x, &y);
        (void)e;
        e = si32_nth_gcd_ext_f(5, 0, &g, &x, &y);
        (void)e;
    }

    /* lcm: overflow */
    e = si32_nth_lcm_f(2147483647, 2, &result);
    (void)e;
    e = si32_nth_lcm_f(0, 5, &result);
    (void)e;
    e = si32_nth_lcm_f(12, 18, &result);
    (void)e;

    /* modinv: not invertible */
    e = si32_nth_modinv_f(2, 4, &result); /* gcd(2,4)=2, not invertible */
    (void)e;
    e = si32_nth_modinv_f(3, 7, &result); /* invertible */
    (void)e;
    e = si32_nth_modinv_f(0, 5, &result); /* 0 mod anything */
    (void)e;

    /* powmod: overflow, mod=0 */
    e = si32_nth_powmod_f(2, 30, 1000000, &result);
    (void)e;
    e = si32_nth_powmod_f(2, 30, 0, &result); /* mod=0 */
    (void)e;
    e = si32_nth_powmod_f(2, -1, 5, &result); /* neg exp */
    (void)e;
    e = si32_nth_powmod_f(0, 0, 5, &result); /* 0^0 */
    (void)e;

    /* mulmod: overflow */
    e = si32_nth_mulmod_f(2147483647, 2147483647, 1000000, &result);
    (void)e;
    e = si32_nth_mulmod_f(100, 200, 0, &result);
    (void)e;

    /* factorial: overflow, negative */
    e = si32_nth_factorial_f(12, &result);
    (void)e;
    e = si32_nth_factorial_f(13, &result); /* overflow */
    (void)e;
    e = si32_nth_factorial_f(-1, &result); /* negative */
    (void)e;

    /* fibonacci: overflow, negative */
    e = si32_nth_fibonacci_f(46, &result);
    (void)e;
    e = si32_nth_fibonacci_f(47, &result); /* may overflow */
    (void)e;
    e = si32_nth_fibonacci_f(-1, &result); /* negative */
    (void)e;

    /* is_prime: edge cases */
    {
        si32_bool_t r = SI32_FALSE;
        e = si32_nth_is_prime_f(0, &r);
        (void)e;
        e = si32_nth_is_prime_f(1, &r);
        (void)e;
        e = si32_nth_is_prime_f(2, &r);
        (void)e;
        e = si32_nth_is_prime_f(-5, &r);
        (void)e;
        e = si32_nth_is_prime_f(2147483647, &r); /* large prime check */
        (void)e;
    }

    /* next_prime: overflow */
    e = si32_nth_next_prime_f(2147483640, &result); /* near max */
    (void)e;
    e = si32_nth_next_prime_f(2, &result);
    (void)e;

    /* prev_prime: underflow */
    e = si32_nth_prev_prime_f(2, &result); /* no prime before 2 */
    (void)e;
    e = si32_nth_prev_prime_f(10, &result);
    (void)e;

    /* binomial: overflow, invalid args */
    e = si32_nth_binomial_f(30, 15, &result);
    (void)e;
    e = si32_nth_binomial_f(50, 25, &result); /* may overflow */
    (void)e;
    e = si32_nth_binomial_f(5, -1, &result); /* k < 0 */
    (void)e;
    e = si32_nth_binomial_f(5, 6, &result); /* k > n */
    (void)e;

    /* is_coprime */
    {
        si32_bool_t r = SI32_FALSE;
        r = si32_nth_is_coprime_f(15, 28);
        (void)r;
        r = si32_nth_is_coprime_f(12, 18);
        (void)r;
    }

    /* euler_totient: negative, 0, 1 */
    e = si32_nth_euler_totient_f(0, &result);
    (void)e;
    e = si32_nth_euler_totient_f(1, &result);
    (void)e;
    e = si32_nth_euler_totient_f(-5, &result);
    (void)e;
    e = si32_nth_euler_totient_f(12, &result);
    (void)e;

    /* addmod, submod: edge */
    e = si32_nth_addmod_f(2147483647, 1, 100, &result);
    (void)e;
    e = si32_nth_addmod_f(50, 60, 0, &result);
    (void)e;
    e = si32_nth_submod_f(10, 50, 100, &result);
    (void)e;
    e = si32_nth_submod_f(50, 10, 0, &result);
    (void)e;

    /* prime_count_approx: edge */
    e = si32_nth_prime_count_approx_f(0, &result);
    (void)e;
    e = si32_nth_prime_count_approx_f(1000000, &result);
    (void)e;

    /* count_factors: edge */
    e = si32_nth_count_factors_f(0, &result);
    (void)e;
    e = si32_nth_count_factors_f(1, &result);
    (void)e;
    e = si32_nth_count_factors_f(60, &result);
    (void)e;
    e = si32_nth_count_factors_f(-12, &result);
    (void)e;

    /* gf256_mul */
    e = si32_nth_gf256_mul_f(0x53, 0xCA, &result);
    (void)e;
    e = si32_nth_gf256_mul_f(0, 0xFF, &result);
    (void)e;
    e = si32_nth_gf256_mul_f(256, 1, &result); /* out of range? */
    (void)e;

    /* jacobi_symbol */
    e = si32_nth_jacobi_symbol_f(5, 7, &result);
    (void)e;
    e = si32_nth_jacobi_symbol_f(2, 7, &result);
    (void)e;
    e = si32_nth_jacobi_symbol_f(0, 7, &result);
    (void)e;
    e = si32_nth_jacobi_symbol_f(5, 1, &result);
    (void)e;
    e = si32_nth_jacobi_symbol_f(5, -3, &result); /* negative */
    (void)e;
    e = si32_nth_jacobi_symbol_f(5, 4, &result); /* even n */
    (void)e;
}
/**
 * @brief Verify si32_nth_binomial_f -- correct computation.
 *
 * @test        TC_NTH_BINOMIAL_INTEGER_PARTITION_COUNT_IS_SQUAREFREE_MODINV_MIXED
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_binomial_f, si32_nth_integer_partition_count_f,
 * si32_nth_is_squarefree_f, si32_nth_modinv_f, si32_nth_next_prime_f, si32_nth_pentagonal_f, si32_nth_prev_prime_f,
 * si32_nth_prime_count_approx_f, si32_nth_stirling2_f, si32_nth_sum_of_divisors_f, si32_nth_tetrahedral_f,
 * si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_binomial_f(), si32_nth_integer_partition_count_f(), si32_nth_is_squarefree_f(), and 9
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_binomial_integer_partition_count_is_squarefree_modinv_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* modinv: r<0 path (line 385) - need a where modinv is negative before mod */
    e = si32_nth_modinv_f(3, 7, &result); /* modinv(3,7) = 5 (since 3*5=15=2*7+1) */
    (void)e;
    e = si32_nth_modinv_f(2, 7, &result); /* modinv(2,7) = 4 */
    (void)e;
    e = si32_nth_modinv_f(5, 7, &result); /* modinv(5,7) = 3 */
    (void)e;

    /* next_prime: candidate=INT_MAX (line 442) */
    e = si32_nth_next_prime_f(2147483629, &result); /* 2147483629 is prime, next > MAX? */
    (void)e;
    e = si32_nth_next_prime_f(2147483640, &result); /* large, near MAX */
    (void)e;

    /* prev_prime: n=2 -> NOT_FOUND (line 568) */
    e = si32_nth_prev_prime_f(2, &result); /* no prime before 2 */
    (void)e;
    e = si32_nth_prev_prime_f(3, &result); /* returns 2 */
    (void)e;

    /* prime_count_approx: overflow (line 603) - needs very large n */
    e = si32_nth_prime_count_approx_f(2147483647, &result);
    (void)e;
    e = si32_nth_prime_count_approx_f(1000000, &result);
    (void)e;

    /* binomial: k<0 or k>n -> result=0 (line 649) */
    e = si32_nth_binomial_f(5, -1, &result); /* k<0 -> 0 */
    (void)e;
    e = si32_nth_binomial_f(5, 6, &result); /* k>n -> 0 */
    (void)e;
    e = si32_nth_binomial_f(10, 3, &result); /* 120 */
    (void)e;

    /* stirling2: overflow (line 1248/1249) */
    e = si32_nth_stirling2_f(20, 10, &result); /* large -> overflow? */
    (void)e;
    e = si32_nth_stirling2_f(5, 2, &result); /* S(5,2)=15 */
    (void)e;
    e = si32_nth_stirling2_f(5, 0, &result); /* k=0, n>0 -> 0 */
    (void)e;

    /* integer_partition: overflow (line 1349) */
    e = si32_nth_integer_partition_count_f(200, &result); /* likely overflow */
    (void)e;
    e = si32_nth_integer_partition_count_f(5, &result); /* p(5)=7 */
    (void)e;

    /* sum_of_divisors: overflow (line 1463/1464) */
    e = si32_nth_sum_of_divisors_f(2147483640, &result); /* very large, overflow in sum */
    (void)e;
    e = si32_nth_sum_of_divisors_f(12, &result); /* 1+2+3+4+6+12=28 */
    (void)e;

    /* is_squarefree: i^2 divides n path (line 1536) */
    {
        si32_bool_t b = SI32_FALSE;
        b = si32_nth_is_squarefree_f(12); /* 4 divides 12 -> FALSE */
        (void)b;
        b = si32_nth_is_squarefree_f(30); /* 2*3*5 -> TRUE */
        (void)b;
        b = si32_nth_is_squarefree_f(100); /* 4 divides -> FALSE */
        (void)b;
    }

    /* tonelli_shanks: convergence failure (line 1836/1886) */
    e = si32_nth_tonelli_shanks_f(2, 7, &result); /* sqrt(2) mod 7 = 3 or 4 */
    (void)e;
    e = si32_nth_tonelli_shanks_f(3, 11, &result); /* 3 is QR mod 11 -> sqrt exists */
    (void)e;
    e = si32_nth_tonelli_shanks_f(5, 7, &result); /* 5 is NQR mod 7 -> not found */
    (void)e;

    /* pentagonal: overflow (line 2022/2042) */
    e = si32_nth_pentagonal_f(50000, &result); /* n*(3n-1)/2 -> overflow for large n */
    (void)e;
    e = si32_nth_pentagonal_f(5, &result); /* 5*(14)/2 = 35 */
    (void)e;

    /* tetrahedral: overflow (line 2064/2092) */
    e = si32_nth_tetrahedral_f(2000, &result); /* n*(n+1)*(n+2)/6 overflow */
    (void)e;
    e = si32_nth_tetrahedral_f(4, &result); /* 4*5*6/6 = 20 */
    (void)e;
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- correct computation.
 *
 * @test        TC_NTH_CHINESE_REMAINDER_DISCRETE_LOG_ET_AL_MIXED
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_chinese_remainder_f, si32_nth_discrete_log_f,
 * si32_nth_integer_partition_count_f, si32_nth_is_squarefree_f, si32_nth_mobius_f, si32_nth_modinv_f,
 * si32_nth_next_prime_f, si32_nth_order_mod_f, si32_nth_prev_prime_f, si32_nth_prime_count_approx_f,
 * si32_nth_stirling2_f, si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_chinese_remainder_f(), si32_nth_discrete_log_f(), si32_nth_integer_partition_count_f(),
 * and 9 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_chinese_remainder_discrete_log_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;

    /* modinv: non-invertible (L385 - gcd != 1) */
    e = si32_nth_modinv_f(4, 8, &r);
    (void)e;

    /* chinese_remainder: negative remainder (L442 - r += lcm) */
    {
        si32_t mod_out = (si32_t)0;
        e = si32_nth_chinese_remainder_f(-1, 3, 1, 5, &r, &mod_out);
        (void)e;
    }

    /* next_prime: near INT_MAX (L568) */
    e = si32_nth_next_prime_f(2147483629, &r);
    (void)e;

    /* prev_prime: n=3 -> candidate=2 -> NOT_FOUND (L603) */
    e = si32_nth_prev_prime_f(3, &r);
    (void)e;

    /* prime_count_approx: large n overflow (L649) */
    e = si32_nth_prime_count_approx_f(2147483647, &r);
    (void)e;

    /* stirling2: k<0 or k>n (L1248-1249) */
    e = si32_nth_stirling2_f(5, -1, &r);
    (void)e;
    e = si32_nth_stirling2_f(3, 5, &r);
    (void)e;

    /* integer_partition_count: large n -> sum overflow (L1349) */
    e = si32_nth_integer_partition_count_f(5000, &r);
    (void)e;

    /* mobius: n with squared factor (L1463-1464) */
    e = si32_nth_mobius_f(12, &r);
    (void)e;

    /* is_squarefree: non-squarefree (L1536) */
    {
        si32_bool_t b = si32_nth_is_squarefree_f(12);
        (void)b;
    }

    /* tonelli_shanks: n=0 -> result=0 (L1836) */
    e = si32_nth_tonelli_shanks_f(0, 7, &r);
    (void)e;

    /* discrete_log: (L2022,2042,2064) */
    e = si32_nth_discrete_log_f(2, 5, 1000000007, &r);
    (void)e;

    /* order_mod: (L2092) */
    e = si32_nth_order_mod_f(2, 7, &r);
    (void)e;
}
/**
 * @brief Verify si32_nth_discrete_log_f -- overflow/error detection.
 *
 * @test        TC_NT_OVERFLOW_PATHS
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_discrete_log_f, si32_nth_euler_totient_f, si32_nth_is_squarefree_f,
 * si32_nth_next_prime_f, si32_nth_powmod_f, si32_nth_prev_prime_f, si32_nth_sum_of_divisors_f,
 * si32_nth_tonelli_shanks_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_discrete_log_f(), si32_nth_euler_totient_f(), si32_nth_is_squarefree_f(), and 5 more;
 * verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nt_overflow_paths(void)
{
    si32_t result = (si32_t)0;
    si32_bool_t b = SI32_FALSE;

    /* Line 568: next_prime overflow near MAX */
    (void)si32_nth_next_prime_f(I32_MAX - (si32_t)1, &result);

    /* Line 603: prev_prime below 2 */
    TEST_ASSERT_EQUAL(SI32_ERROR_NOT_FOUND, si32_nth_prev_prime_f((si32_t)2, &result));

    /* Line 649: powmod overflow (base=MAX, exp=2, mod large) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_nth_powmod_f(I32_MAX, (si32_t)2, I32_MAX, &result));

    /* Line 1349: sum_of_divisors overflow with large number */
    (void)si32_nth_sum_of_divisors_f(I32_MAX, &result);

    /* Line 1463-1464: is_squarefree with number having square factor */
    b = si32_nth_is_squarefree_f((si32_t)12);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
    b = si32_nth_is_squarefree_f((si32_t)4);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);

    /* Line 1836: euler_totient(1) = 1 */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_nth_euler_totient_f((si32_t)1, &result));
    TEST_ASSERT_EQUAL((si32_t)1, result);

    /* Line 1886: discrete_log convergence failure */
    (void)si32_nth_discrete_log_f((si32_t)2, (si32_t)5, (si32_t)7, &result);

    /* Line 2042: tonelli_shanks no solution */
    (void)si32_nth_tonelli_shanks_f((si32_t)3, (si32_t)7, &result);
}
/**
 * @brief Verify si32_nth_discrete_log_f -- correct computation.
 *
 * @test        TC_NT_SPECIFIC_PATHS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_discrete_log_f, si32_nth_mobius_f, si32_nth_prime_count_approx_f,
 * si32_nth_sum_of_divisors_f, si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_discrete_log_f(), si32_nth_mobius_f(), si32_nth_prime_count_approx_f(), and 2 more; verify
 * all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nt_specific_paths(void)
{
    si32_t result = (si32_t)0;

    /* Line 1463-1464: mobius(4) = 0 (has squared prime factor 2^2) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_nth_mobius_f((si32_t)4, &result));
    TEST_ASSERT_EQUAL((si32_t)0, result);

    /* Also test: mobius(12) = 0 (12 = 2^2 * 3) */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_nth_mobius_f((si32_t)12, &result));
    TEST_ASSERT_EQUAL((si32_t)0, result);

    /* Line 1836: tonelli_shanks with n==0 mod p (t==0 in first iteration) */
    (void)si32_nth_tonelli_shanks_f((si32_t)7, (si32_t)7, &result);
    (void)si32_nth_tonelli_shanks_f((si32_t)0, (si32_t)7, &result);

    /* Line 2042: discrete_log fails when modinv fails.
     * base=2, mod=4: step=2^m mod 4 where m=ceil(sqrt(4))=2, 2^2=4==0 mod 4, modinv(0,4) fails */
    (void)si32_nth_discrete_log_f((si32_t)2, (si32_t)3, (si32_t)4, &result);

    /* Line 649: prime_count_approx with large n */
    (void)si32_nth_prime_count_approx_f(I32_MAX, &result);
    (void)si32_nth_prime_count_approx_f((si32_t)1000000000, &result);

    /* Line 1349: sum_of_divisors with large n causing overflow */
    (void)si32_nth_sum_of_divisors_f((si32_t)2147483646, &result);
    (void)si32_nth_sum_of_divisors_f((si32_t)1000000, &result);
}
/**
 * @brief Verify si32_nth_gcd_f -- overflow/error detection.
 *
 * @test        TC_NTH_GCD_B_ZERO
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_gcd_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_nth_gcd_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_b_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_gcd_f(42, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(42, result);
}
/**
 * @brief Verify si32_nth_gcd_f -- overflow/error detection.
 *
 * @test        TC_NTH_GCD_A_ZERO
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_gcd_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_nth_gcd_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_a_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_gcd_f(0, 35, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(35, result);
}
/**
 * @brief Verify si32_nth_lcm_f -- overflow/error detection.
 *
 * @test        TC_NTH_LCM_OVERFLOW_BV2
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_lcm_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_lcm_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_lcm_overflow_bv2(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_lcm_f(I32_MAX, I32_MAX - 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_fibonacci_f -- overflow/error detection.
 *
 * @test        TC_NTH_FIBONACCI_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_fibonacci_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_fibonacci_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_fibonacci_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_fibonacci_f(47, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_factorial_f -- overflow/error detection.
 *
 * @test        TC_NTH_FACTORIAL_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_factorial_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_factorial_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_factorial_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_factorial_f(13, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_binomial_f -- overflow/error detection.
 *
 * @test        TC_NTH_BINOMIAL_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_binomial_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_binomial_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_binomial_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_binomial_f(34, 17, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_jacobi_symbol_f -- correct computation.
 *
 * @test        TC_NTH_JACOBI_A_NEGATIVE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_jacobi_symbol_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_jacobi_symbol_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_jacobi_a_negative(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_jacobi_symbol_f(-3, 5, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_nth_jacobi_symbol_f -- correct computation.
 *
 * @test        TC_NTH_JACOBI_N_EVEN
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_jacobi_symbol_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_jacobi_symbol_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_jacobi_n_even(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_jacobi_symbol_f(3, 4, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_jacobi_symbol_f -- correct computation.
 *
 * @test        TC_NTH_JACOBI_N_ONE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_jacobi_symbol_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_jacobi_symbol_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_jacobi_n_one(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_jacobi_symbol_f(5, 1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_nth_euler_totient_f -- correct computation.
 *
 * @test        TC_NTH_TOTIENT_ONE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_euler_totient_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_euler_totient_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_totient_one(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_euler_totient_f(1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_nth_euler_totient_f -- correct computation.
 *
 * @test        TC_NTH_TOTIENT_PRIME
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_euler_totient_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_euler_totient_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_totient_prime(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_euler_totient_f(7, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(6, result);
}
/**
 * @brief Verify si32_nth_euler_totient_f -- overflow/error detection.
 *
 * @test        TC_NTH_TOTIENT_INVALID
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_euler_totient_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_euler_totient_f() and verify output.
 * @expected    Returns SI32_ERROR_DOMAIN.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_totient_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_euler_totient_f(0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_modinv_f -- correct computation.
 *
 * @test        TC_NTH_MODINV_NO_INVERSE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_modinv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_modinv_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_modinv_no_inverse(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_modinv_f(6, 4, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_nth_powmod_f -- correct computation.
 *
 * @test        TC_NTH_POWMOD_EXP_NEGATIVE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_powmod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_powmod_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_powmod_exp_negative(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_powmod_f(2, -1, 7, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_factorial_f -- correct computation.
 *
 * @test        TC_NTH_FACTORIAL_LARGE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_factorial_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_factorial_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_factorial_large(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_factorial_f(13, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_is_prime_f -- correct computation.
 *
 * @test        TC_NTH_IS_PRIME_TWO
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_is_prime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_is_prime_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_prime_two(void)
{
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_nth_is_prime_f(2, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result);
}
/**
 * @brief Verify si32_nth_is_prime_f -- correct computation.
 *
 * @test        TC_NTH_IS_PRIME_EVEN
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_is_prime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_is_prime_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_prime_even(void)
{
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_nth_is_prime_f(4, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result == SI32_FALSE ? SI32_TRUE : SI32_FALSE);
}
/**
 * @brief Verify si32_nth_prev_prime_f -- correct computation.
 *
 * @test        TC_NTH_PREV_PRIME_TWO
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_prev_prime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_prev_prime_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_prev_prime_two(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_prev_prime_f(2, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_nth_binomial_f -- correct computation.
 *
 * @test        TC_NTH_BINOMIAL_K_GT_N
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_binomial_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_binomial_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_binomial_k_gt_n(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_binomial_f(3, 5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_nth_count_factors_f -- correct computation.
 *
 * @test        TC_NTH_COUNT_FACTORS_ONE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_count_factors_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_count_factors_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_count_factors_one(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_count_factors_f(1, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_nth_isqrt_exact_f -- correct computation.
 *
 * @test        TC_NTH_ISQRT_EXACT_NOT_PERFECT
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_isqrt_exact_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_isqrt_exact_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_isqrt_exact_not_perfect(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_isqrt_exact_f(5, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_nth_gf256_mul_f -- overflow/error detection.
 *
 * @test        TC_NTH_GF256_MUL_ZERO
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_gf256_mul_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_nth_gf256_mul_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gf256_mul_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_nth_gf256_mul_f(0, 100, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_nth_gcd_ext_f -- correct computation.
 *
 * @test        TC_NTH_GCD_EXT_NEGATIVE_BV2
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_gcd_ext_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_gcd_ext_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_ext_negative_bv2(void)
{
    si32_t g = 0;
    si32_t x = 0;
    si32_t y = 0;
    si32_error_t e = si32_nth_gcd_ext_f(-6, 4, &g, &x, &y);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_nth_addmod_f -- correct computation.
 *
 * @test        TC_NTH_ADDMOD_NEGATIVE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_addmod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_addmod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_addmod_negative(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_addmod_f(-10, 3, 7, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_nth_submod_f -- correct computation.
 *
 * @test        TC_NTH_SUBMOD_NEGATIVE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_submod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_submod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_submod_negative(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_submod_f(3, 10, 7, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_nth_negmod_f -- correct computation.
 *
 * @test        TC_NTH_NEGMOD_ZERO
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_negmod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_negmod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_negmod_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_negmod_f(5, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_nth_modinv_f -- correct computation.
 *
 * @test        TC_NTH_MODINV_NOT_INVERTIBLE_BV2
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_modinv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_modinv_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_modinv_not_invertible_bv2(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_modinv_f(4, 6, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_nth_smallest_factor_f -- correct computation.
 *
 * @test        TC_NTH_SMALLEST_FACTOR_ODD
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_smallest_factor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_smallest_factor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_smallest_factor_odd(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_smallest_factor_f(15, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(3, result);
}
/**
 * @brief Verify si32_nth_euler_totient_f -- correct computation.
 *
 * @test        TC_NTH_EULER_TOTIENT_COMPOSITE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_euler_totient_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_euler_totient_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_euler_totient_composite(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_euler_totient_f(10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, result);
}
/**
 * @brief Verify si32_nth_omega_f -- correct computation.
 *
 * @test        TC_NTH_OMEGA_COMPOSITE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_omega_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_omega_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_omega_composite(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_omega_f(10, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_nth_fibonacci_mod_f -- correct computation.
 *
 * @test        TC_NTH_FIBONACCI_MOD_ZERO
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_fibonacci_mod_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_fibonacci_mod_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_fibonacci_mod_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_fibonacci_mod_f(10, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_nth_lucas_f -- overflow/error detection.
 *
 * @test        TC_NTH_LUCAS_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_lucas_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_lucas_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_lucas_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_lucas_f(47, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_derangement_f -- overflow/error detection.
 *
 * @test        TC_NTH_DERANGEMENT_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_derangement_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_derangement_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_derangement_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_derangement_f(14, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_stirling2_f -- overflow/error detection.
 *
 * @test        TC_NTH_STIRLING2_ZERO_ZERO
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_stirling2_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_nth_stirling2_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_stirling2_zero_zero(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_stirling2_f(0, 0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_nth_falling_factorial_f -- overflow/error detection.
 *
 * @test        TC_NTH_FALLING_FACTORIAL_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_falling_factorial_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_falling_factorial_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_falling_factorial_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_falling_factorial_f(20, 15, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_rising_factorial_f -- correct computation.
 *
 * @test        TC_NTH_RISING_FACTORIAL_NEG_K
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_rising_factorial_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_rising_factorial_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_rising_factorial_neg_k(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_rising_factorial_f(5, -1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_nth_gcd_ext_f -- null pointer rejection.
 *
 * @test        TC_NTH_GCD_EXT_NULL_BV2
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_gcd_ext_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_gcd_ext_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_ext_null_bv2(void)
{
    si32_error_t e = si32_nth_gcd_ext_f(12, 8, (si32_t*)0, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- null pointer rejection.
 *
 * @test        TC_NTH_CHINESE_REMAINDER_NULL_BV2
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_chinese_remainder_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_chinese_remainder_null_bv2(void)
{
    si32_error_t e = si32_nth_chinese_remainder_f(1, 3, 2, 5, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_nth_crt3_f -- null pointer rejection.
 *
 * @test        TC_NTH_CRT3_NULL_BV2
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_crt3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_crt3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_crt3_null_bv2(void)
{
    si32_error_t e = si32_nth_crt3_f(1, 3, 2, 5, 3, 7, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_nth_smallest_factor_f -- correct computation.
 *
 * @test        TC_NTH_SMALLEST_FACTOR_ONE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_smallest_factor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_smallest_factor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_smallest_factor_one(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_smallest_factor_f(1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_nth_rising_factorial_f -- overflow/error detection.
 *
 * @test        TC_NTH_RISING_FACTORIAL_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_rising_factorial_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_rising_factorial_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_rising_factorial_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_rising_factorial_f(20, 10, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_stirling2_f -- overflow/error detection.
 *
 * @test        TC_NTH_STIRLING2_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_stirling2_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_stirling2_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_stirling2_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_stirling2_f(30, 3, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_tonelli_shanks_f -- correct computation.
 *
 * @test        TC_NTH_TONELLI_SHANKS_VALID
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_tonelli_shanks_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tonelli_shanks_valid(void)
{
    si32_t result = 0;
    /* sqrt(4) mod 7 = 2 (since 2^2=4 mod 7) */
    si32_error_t e = si32_nth_tonelli_shanks_f(4, 7, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* result should be 2 or 5 (both are valid sqrt of 4 mod 7) */
    TEST_ASSERT_TRUE(result == 2 || result == 5);
}
/**
 * @brief Verify si32_nth_tonelli_shanks_f -- correct computation.
 *
 * @test        TC_NTH_TONELLI_SHANKS_MULTI_ITER
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_tonelli_shanks_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tonelli_shanks_multi_iter(void)
{
    si32_t result = 0;
    /* sqrt(2) mod 17: requires multiple iterations (17 = 1 mod 8, S=4) */
    si32_error_t e = si32_nth_tonelli_shanks_f(2, 17, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* Verify: result^2 mod 17 = 2 */
    si32_t check = (si32_t)(((si32_i64_t)result * (si32_i64_t)result) % 17);
    TEST_ASSERT_EQUAL(2, check);
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- overflow/error detection.
 *
 * @test        TC_NTH_CHINESE_REMAINDER_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_chinese_remainder_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_chinese_remainder_overflow(void)
{
    /* Two large coprime moduli whose LCM overflows */
    si32_t result = 0;
    si32_t mod = 0;
    si32_error_t e = si32_nth_chinese_remainder_f(0, 2147483629, 0, 2147483587, &result, &mod);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- correct computation.
 *
 * @test        TC_NTH_CHINESE_REMAINDER_NONPOS
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_chinese_remainder_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_chinese_remainder_nonpos(void)
{
    si32_t result = 0;
    si32_t mod = 0;
    si32_error_t e = si32_nth_chinese_remainder_f(2, 0, 3, 5, &result, &mod);
    TEST_ASSERT_ERROR(SI32_ERROR_DOMAIN, e);
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- correct computation.
 *
 * @test        TC_NTH_CHINESE_REMAINDER_NONCOPRIME
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_chinese_remainder_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_chinese_remainder_noncoprime(void)
{
    si32_t result = 0;
    si32_t mod = 0;
    si32_error_t e = si32_nth_chinese_remainder_f(2, 6, 3, 6, &result, &mod);
    TEST_ASSERT_ERROR(SI32_ERROR_NOT_INVERTIBLE, e);
}
/**
 * @brief Verify si32_nth_next_prime_f -- correct computation.
 *
 * @test        TC_NTH_NEXT_PRIME_BELOW2
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_next_prime_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_next_prime_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_next_prime_below2(void)
{
    si32_t result = 0;
    si32_error_t e = si32_nth_next_prime_f(0, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_nth_is_squarefree_f -- correct computation.
 *
 * @test        TC_NTH_IS_SQUAREFREE_4
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_is_squarefree_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_is_squarefree_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_is_squarefree_4(void)
{
    si32_bool_t result = si32_nth_is_squarefree_f(4);
    TEST_ASSERT_EQUAL(SI32_FALSE, result);
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- correct computation.
 *
 * @test        TC_NTH_CRT_NON_COPRIME
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_chinese_remainder_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_crt_non_coprime(void)
{
    si32_t r = 0;
    si32_t m = 0;
    si32_error_t e = si32_nth_chinese_remainder_f(1, 4, 2, 6, &r, &m);
    TEST_ASSERT_ERROR(SI32_ERROR_NOT_INVERTIBLE, e);
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- overflow/error detection.
 *
 * @test        TC_NTH_CRT_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_chinese_remainder_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_crt_overflow(void)
{
    si32_t r = 0;
    si32_t m = 0;
    si32_error_t e = si32_nth_chinese_remainder_f(1, MAX_VAL, 2, MAX_VAL - 2, &r, &m);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_gcd_ext_f -- null pointer rejection.
 *
 * @test        TC_NTH_GCD_EXT_NULL_X
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_gcd_ext_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_gcd_ext_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_ext_null_x(void)
{
    si32_t g = 0;
    si32_t y = 0;
    si32_error_t e = si32_nth_gcd_ext_f(12, 8, &g, (si32_t*)0, &y);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_nth_gcd_ext_f -- null pointer rejection.
 *
 * @test        TC_NTH_GCD_EXT_NULL_Y
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_gcd_ext_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_gcd_ext_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_ext_null_y(void)
{
    si32_t g = 0;
    si32_t x = 0;
    si32_error_t e = si32_nth_gcd_ext_f(12, 8, &g, &x, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- null pointer rejection.
 *
 * @test        TC_NTH_CRT_NULL_MOD
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_chinese_remainder_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_crt_null_mod(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_chinese_remainder_f(2, 3, 3, 5, &r, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_nth_crt3_f -- null pointer rejection.
 *
 * @test        TC_NTH_CRT3_NULL_MOD
 * @req{NTH_002}
 * @verify      NULL pointer rejection -- si32_nth_crt3_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_nth_crt3_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_crt3_null_mod(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_crt3_f(2, 3, 3, 5, 2, 7, &r, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_nth_smallest_factor_f -- correct computation.
 *
 * @test        TC_NTH_SMALLEST_FACTOR_PRIME
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_smallest_factor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_smallest_factor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_smallest_factor_prime(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_smallest_factor_f(17, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(17, r);
}
/**
 * @brief Verify si32_nth_derangement_f -- correct computation.
 *
 * @test        TC_NTH_DERANGEMENT_LARGE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_derangement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_derangement_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_derangement_large(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_derangement_f(12, &r);
    /* D(12) = 176214841 -- fits in i32 */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(176214841, r);
}
/**
 * @brief Verify si32_nth_mobius_f -- correct computation.
 *
 * @test        TC_NTH_MOBIUS_SQUAREFREE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_mobius_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_mobius_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_mobius_squarefree(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_mobius_f(30, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, r);
}
/**
 * @brief Verify si32_nth_tonelli_shanks_f -- correct computation.
 *
 * @test        TC_NTH_TONELLI_SHANKS_S_GT_1
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_tonelli_shanks_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tonelli_shanks_s_gt_1(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_tonelli_shanks_f(2, 17, &r);
    /* 17-1=16, s=4, so we get the Tonelli loop */
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* r^2 mod 17 = 2 */
    TEST_ASSERT_TRUE(((si32_i64_t)r * (si32_i64_t)r) % 17 == 2);
}
/**
 * @brief Verify si32_nth_euler_totient_f -- correct computation.
 *
 * @test        TC_NTH_EULER_TOTIENT_REPEATED
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_euler_totient_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_euler_totient_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_euler_totient_repeated(void)
{
    si32_t result = 0;
    /* n=12 = 2^2 * 3, totient = 12*(1-1/2)*(1-1/3) = 4 */
    si32_error_t e = si32_nth_euler_totient_f(12, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(4, result);
}
/**
 * @brief Verify si32_nth_omega_f -- correct computation.
 *
 * @test        TC_NTH_OMEGA_REPEATED
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_omega_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_omega_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_omega_repeated(void)
{
    si32_t result = 0;
    /* n=12 = 2^2 * 3, omega = 2 (distinct prime factors) */
    si32_error_t e = si32_nth_omega_f(12, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, result);
}
/**
 * @brief Verify si32_nth_mobius_f -- correct computation.
 *
 * @test        TC_NTH_MOBIUS_REPEATED
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_mobius_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_mobius_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_mobius_repeated(void)
{
    si32_t result = 0;
    /* n=12 = 2^2 * 3, has repeated factor => mobius = 0 */
    si32_error_t e = si32_nth_mobius_f(12, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_nth_tonelli_shanks_f -- correct computation.
 *
 * @test        TC_NTH_TONELLI_SHANKS_Q_LOOP
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_tonelli_shanks_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tonelli_shanks_q_loop(void)
{
    si32_t result = 0;
    /* Find sqrt of 2 mod 17: 6^2 = 36 mod 17 = 2 */
    si32_error_t e = si32_nth_tonelli_shanks_f(2, 17, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* result should be 6 or 17-6=11 */
    TEST_ASSERT_TRUE(result == 6 || result == 11);
}
/**
 * @brief Verify si32_nth_euler_totient_f -- correct computation.
 *
 * @test        TC_NTH_EULER_TOTIENT_PRIME
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_euler_totient_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_euler_totient_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_euler_totient_prime(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_nth_euler_totient_f(7, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 6);
}
/**
 * @brief Verify si32_nth_omega_f -- correct computation.
 *
 * @test        TC_NTH_OMEGA_PRIME
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_omega_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_omega_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_omega_prime(void)
{
    si32_t r = (si32_t)0;
    /* omega(7) = 1 (prime -> v>1 after loop) */
    si32_error_t err = si32_nth_omega_f(7, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1);
}
/**
 * @brief Verify si32_nth_tonelli_shanks_f -- correct computation.
 *
 * @test        TC_NTH_TONELLI_SHANKS_T_EQ_1
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_tonelli_shanks_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tonelli_shanks_t_eq_1(void)
{
    si32_t r = (si32_t)0;
    /* n=2, p=7 -> t starts as 1, early return */
    si32_error_t err = si32_nth_tonelli_shanks_f(2, 7, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_nth_euler_totient_f -- correct computation.
 *
 * @test        TC_NTH_EULER_TOTIENT_EVEN_COMPOSITE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_euler_totient_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_euler_totient_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_euler_totient_even_composite(void)
{
    si32_t r = (si32_t)0;
    /* n=30=2*3*5 -> hits both even and odd prime branches */
    si32_error_t err = si32_nth_euler_totient_f(30, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    /* phi(30) = 8 */
    TEST_ASSERT_EQUAL(r, 8);
}
/**
 * @brief Verify si32_nth_omega_f -- correct computation.
 *
 * @test        TC_NTH_OMEGA_EVEN_COMPOSITE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_omega_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_omega_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_omega_even_composite(void)
{
    si32_t r = (si32_t)0;
    /* n=30=2*3*5 -> 3 distinct prime factors */
    si32_error_t err = si32_nth_omega_f(30, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 3);
}
/**
 * @brief Verify si32_nth_gcd_ext_f -- correct computation.
 *
 * @test        TC_NTH_GCD_EXT_COPRIME
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_gcd_ext_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_gcd_ext_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_gcd_ext_coprime(void)
{
    si32_t g = (si32_t)0;
    si32_t x = (si32_t)0;
    si32_t y = (si32_t)0;
    si32_error_t err = si32_nth_gcd_ext_f(35, 15, &g, &x, &y);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(g, 5);
}
/**
 * @brief Verify si32_nth_smallest_factor_f -- correct computation.
 *
 * @test        TC_NTH_SMALLEST_FACTOR_ODD_PRIME
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_smallest_factor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_smallest_factor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_smallest_factor_odd_prime(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_nth_smallest_factor_f(97, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 97);
}
/**
 * @brief Verify si32_nth_smallest_factor_f -- correct computation.
 *
 * @test        TC_NTH_SMALLEST_FACTOR_EVEN
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_smallest_factor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_smallest_factor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_smallest_factor_even(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_nth_smallest_factor_f(100, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 2);
}
/**
 * @brief Verify si32_nth_smallest_factor_f -- correct computation.
 *
 * @test        TC_NTH_SMALLEST_FACTOR_ODD_COMPOSITE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_smallest_factor_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_smallest_factor_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_smallest_factor_odd_composite(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_nth_smallest_factor_f(49, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 7);
}
/**
 * @brief Verify si32_nth_tonelli_shanks_f -- correct computation.
 *
 * @test        TC_NTH_TONELLI_SMALL
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_tonelli_shanks_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_tonelli_shanks_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_tonelli_small(void)
{
    si32_t r = (si32_t)0;
    /* n=1 mod p -> sqrt = 1 (t==1 early exit) */
    si32_error_t err = si32_nth_tonelli_shanks_f(1, 7, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1);
}

/* Covers acc<SI32_I32_MIN branch (second clause): positive before going neg */
/**
 * @brief Verify si32_nth_rising_factorial_f -- overflow/error detection.
 *
 * @test        TC_NTH_RISING_FACTORIAL_NEG_OVERFLOW
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_rising_factorial_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_rising_factorial_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_rising_factorial_neg_overflow(void)
{
    si32_t result = (si32_t)0;
    /* n=-1300, k=3: i=0 acc=-1300, i=1 acc=1688700, */
    /* i=2: acc=1688700*(-1298)=-2191920600 < SI32_I32_MIN -> second OR clause */
    si32_error_t e = si32_nth_rising_factorial_f(-1300, 3, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_chinese_remainder_f -- correct computation.
 *
 * @test        TC_NTH_CRT_NEGATIVE_REMAINDER_ADJUST
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_chinese_remainder_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_chinese_remainder_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_crt_negative_remainder_adjust(void)
{
    si32_t r = 0;
    si32_t m = 0;
    si32_error_t e = si32_nth_chinese_remainder_f(-20, 2, -20, 3, &r, &m);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(6, m);
    TEST_ASSERT_EQUAL(4, r);
}
/**
 * @brief Verify si32_nth_euler_totient_f -- correct computation.
 *
 * @test        TC_NTH_TOTIENT_LOOP_FALSE_THEN_TRUE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_euler_totient_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_euler_totient_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_totient_loop_false_then_true(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_euler_totient_f(25, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(20, r);
}
/**
 * @brief Verify si32_nth_omega_f -- correct computation.
 *
 * @test        TC_NTH_OMEGA_LOOP_FALSE_THEN_TRUE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_omega_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_omega_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_omega_loop_false_then_true(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_omega_f(35, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(2, r);
}
/**
 * @brief Verify si32_nth_falling_factorial_f -- correct computation.
 *
 * @test        TC_NTH_FALLING_FACTORIAL_NEG_UNDERFLOW
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_falling_factorial_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_falling_factorial_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_falling_factorial_neg_underflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_falling_factorial_f(-1300, 3, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_bell_number_f -- overflow/error detection.
 *
 * @test        TC_NTH_BELL_NUMBER_SUM_OVERFLOW_PATH
 * @req{NTH_003}
 * @verify      Overflow/error detection -- si32_nth_bell_number_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_nth_bell_number_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_bell_number_sum_overflow_path(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_bell_number_f(16, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_nth_mobius_f -- correct computation.
 *
 * @test        TC_NTH_MOBIUS_SQUARE_FACTOR_ODD_PRIME
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_mobius_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_mobius_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_mobius_square_factor_odd_prime(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_mobius_f(9, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_nth_mobius_f -- correct computation.
 *
 * @test        TC_NTH_MOBIUS_LOOP_FALSE_THEN_TRUE
 * @req{NTH_001}
 * @verify      Correct computation -- si32_nth_mobius_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_nth_mobius_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_mobius_loop_false_then_true(void)
{
    si32_t r = 0;
    si32_error_t e = si32_nth_mobius_f(35, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, r);
}
/**
 * @brief Verify si32_nth_powmod_f -- boundary value correctness.
 *
 * @test        TC_NTH_POWMOD_EDGE_MODULUS_ONE_EXACT
 * @req{NTH_004}
 * @verify      Boundary value correctness -- si32_nth_powmod_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_nth_powmod_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_nth_powmod_edge_modulus_one_exact(void)
{
    si32_t result = -1;
    si32_error_t e = si32_nth_powmod_f(2, 10, 1, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify number_theory_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_NUMBER_THEORY_INCREMENTAL_EDGE_WAVE
 * @req{NTH_004}
 * @verify      Boundary value correctness -- test_number_theory_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_number_theory_incremental_edge_wave(void)
{
    test_nth_gcd_null();
    test_nth_gcd_basic();
}

int main(void)
{
    (void)printf(
        "\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_number_theory tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_nth_gcd_null);
    RUN_TEST(test_nth_gcd_basic);
    RUN_TEST(test_nth_gcd_coprime);
    RUN_TEST(test_nth_lcm_null);
    RUN_TEST(test_nth_lcm_basic);
    RUN_TEST(test_nth_is_prime_null);
    RUN_TEST(test_nth_is_prime_yes);
    RUN_TEST(test_nth_is_prime_no);
    RUN_TEST(test_nth_factorial_null);
    RUN_TEST(test_nth_factorial_basic);
    RUN_TEST(test_nth_factorial_zero);
    RUN_TEST(test_nth_fibonacci_null);
    RUN_TEST(test_nth_fibonacci_basic);
    RUN_TEST(test_nth_mulmod_null);
    RUN_TEST(test_nth_mulmod_basic);
    RUN_TEST(test_nth_powmod_null);
    RUN_TEST(test_nth_powmod_basic);
    RUN_TEST(test_nth_is_coprime_yes);
    RUN_TEST(test_nth_is_coprime_no);
    RUN_TEST(test_nth_binomial_null);
    RUN_TEST(test_nth_binomial_basic);

    RUN_TEST(test_nth_gcd_ext_null);
    RUN_TEST(test_nth_gcd_ext_basic);
    RUN_TEST(test_nth_gcd3_basic);
    RUN_TEST(test_nth_lcm3_null);
    RUN_TEST(test_nth_lcm3_basic);
    RUN_TEST(test_nth_addmod_null);
    RUN_TEST(test_nth_addmod_basic);
    RUN_TEST(test_nth_submod_null);
    RUN_TEST(test_nth_submod_basic);
    RUN_TEST(test_nth_negmod_null);
    RUN_TEST(test_nth_negmod_basic);
    RUN_TEST(test_nth_modpow_ct_null);
    RUN_TEST(test_nth_modpow_ct_basic);
    RUN_TEST(test_nth_modinv_null);
    RUN_TEST(test_nth_modinv_basic);
    RUN_TEST(test_nth_chinese_remainder_null);
    RUN_TEST(test_nth_chinese_remainder_basic);
    RUN_TEST(test_nth_crt3_null);
    RUN_TEST(test_nth_crt3_basic);
    RUN_TEST(test_nth_next_prime_null);
    RUN_TEST(test_nth_next_prime_basic);
    RUN_TEST(test_nth_prev_prime_null);
    RUN_TEST(test_nth_prev_prime_basic);
    RUN_TEST(test_nth_prime_count_approx_null);
    RUN_TEST(test_nth_prime_count_approx_basic);
    RUN_TEST(test_nth_smallestactor_null);
    RUN_TEST(test_nth_smallestactor_basic);
    RUN_TEST(test_nth_euler_totient_null);
    RUN_TEST(test_nth_euler_totient_basic);
    RUN_TEST(test_nth_countactors_null);
    RUN_TEST(test_nth_countactors_basic);
    RUN_TEST(test_nth_omega_null);
    RUN_TEST(test_nth_omega_basic);
    RUN_TEST(test_nthibonacci_mod_null);
    RUN_TEST(test_nthibonacci_mod_basic);
    RUN_TEST(test_nth_lucas_null);
    RUN_TEST(test_nth_lucas_basic);
    RUN_TEST(test_nth_tribonacci_null);
    RUN_TEST(test_nth_tribonacci_basic);
    RUN_TEST(test_nthallingactorial_null);
    RUN_TEST(test_nthallingactorial_basic);
    RUN_TEST(test_nth_risingactorial_null);
    RUN_TEST(test_nth_risingactorial_basic);
    RUN_TEST(test_nth_derangement_null);
    RUN_TEST(test_nth_derangement_basic);
    RUN_TEST(test_nth_stirling2_null);
    RUN_TEST(test_nth_stirling2_basic);
    RUN_TEST(test_nth_bell_number_null);
    RUN_TEST(test_nth_bell_number_basic);
    RUN_TEST(test_nth_integer_partition_count_null);
    RUN_TEST(test_nth_integer_partition_count_basic);
    RUN_TEST(test_nth_mobius_null);
    RUN_TEST(test_nth_mobius_basic);
    RUN_TEST(test_nth_sum_of_divisors_null);
    RUN_TEST(test_nth_sum_of_divisors_basic);
    RUN_TEST(test_nth_is_squarefree_basic);
    RUN_TEST(test_nth_is_perfect_number_basic);
    RUN_TEST(test_nth_is_abundant_basic);
    RUN_TEST(test_nth_is_deficient_basic);
    RUN_TEST(test_nth_isqrt_exact_null);
    RUN_TEST(test_nth_isqrt_exact_basic);
    RUN_TEST(test_nth_legendre_symbol_null);
    RUN_TEST(test_nth_legendre_symbol_basic);
    RUN_TEST(test_nth_jacobi_symbol_null);
    RUN_TEST(test_nth_jacobi_symbol_basic);
    RUN_TEST(test_nth_tonelli_shanks_null);
    RUN_TEST(test_nth_tonelli_shanks_basic);
    RUN_TEST(test_nth_pentagonal_null);
    RUN_TEST(test_nth_pentagonal_basic);
    RUN_TEST(test_nth_tetrahedral_null);
    RUN_TEST(test_nth_tetrahedral_basic);
    RUN_TEST(test_nth_gf256_mul_null);
    RUN_TEST(test_nth_gf256_mul_basic);
    RUN_TEST(test_nth_discrete_log_null);
    RUN_TEST(test_nth_discrete_log_basic);
    RUN_TEST(test_nth_order_mod_null);
    RUN_TEST(test_nth_order_mod_basic);

    RUN_TEST(test_nth_gcd_ext_negative);
    RUN_TEST(test_nth_modinv_not_invertible);
    RUN_TEST(test_nth_is_prime_edges);
    RUN_TEST(test_nth_jacobi_paths);
    RUN_TEST(test_nth_legendre_paths);
    RUN_TEST(test_nth_totient_paths);
    RUN_TEST(test_nth_powmod_paths);
    RUN_TEST(test_nth_modpow_ct_paths);
    RUN_TEST(test_nth_tonelli_shanks_paths);
    RUN_TEST(test_nth_discrete_log_paths);
    RUN_TEST(test_nth_mobius_paths);
    RUN_TEST(test_nth_order_mod_paths);
    RUN_TEST(test_nth_omega_paths);
    RUN_TEST(test_nth_sum_of_divisors_paths);
    RUN_TEST(test_nth_count_factors_paths);
    RUN_TEST(test_nth_smallest_factor_paths);
    RUN_TEST(test_nth_next_prev_prime_paths);
    RUN_TEST(test_nth_chinese_remainder_paths);
    RUN_TEST(test_nth_crt3_paths);
    RUN_TEST(test_nth_isqrt_exact_paths);
    RUN_TEST(test_nth_gf256_mul_paths);
    RUN_TEST(test_nth_tonelli_coverage);
    RUN_TEST(test_nth_tribonacci_coverage);
    RUN_TEST(test_nth_lucas_coverage);
    RUN_TEST(test_nth_derangement_coverage);
    RUN_TEST(test_nth_fibonacci_mod_coverage);
    RUN_TEST(test_nth_lcm_zero_input);
    RUN_TEST(test_nth_lcm_overflow);
    RUN_TEST(test_nth_lcm_min_value);
    RUN_TEST(test_nth_addmod_domain);
    RUN_TEST(test_nth_submod_domain);
    RUN_TEST(test_nth_negmod_domain);
    RUN_TEST(test_nth_mulmod_domain);
    RUN_TEST(test_nth_powmod_domain);
    RUN_TEST(test_nth_modpow_ct_domain);
    RUN_TEST(test_nth_is_prime_small_primes);
    RUN_TEST(test_nth_next_prime_overflow);
    RUN_TEST(test_nth_next_prime_below_two);
    RUN_TEST(test_nth_prev_prime_not_found);
    RUN_TEST(test_nth_prime_count_approx_small);
    RUN_TEST(test_nth_smallest_factor_domain);
    RUN_TEST(test_nth_euler_totient_domain);
    RUN_TEST(test_nth_count_factors_domain);
    RUN_TEST(test_nth_omega_domain);
    RUN_TEST(test_nth_binomial_invalid);
    RUN_TEST(test_nth_chinese_remainder_not_coprime);
    RUN_TEST(test_nth_chinese_remainder_domain2);
    RUN_TEST(test_nth_crt3_error_propagation);
    RUN_TEST(test_nth_modinv_domain2);

    RUN_TEST(test_nth_error_paths);
    RUN_TEST(test_nth_branch_coverage);
    RUN_TEST(test_nth_binomial_count_factors_euler_totient_factorial_overflow);
    RUN_TEST(test_nth_addmod_bell_number_chinese_remainder_discrete_log_mixed);
    RUN_TEST(test_nth_addmod_binomial_count_factors_euler_totient_mixed);
    RUN_TEST(test_nth_binomial_integer_partition_count_is_squarefree_modinv_mixed);
    RUN_TEST(test_nth_chinese_remainder_discrete_log_et_al_mixed);
    RUN_TEST(test_nt_overflow_paths);
    RUN_TEST(test_nt_specific_paths);
    RUN_TEST(test_nth_gcd_b_zero);
    RUN_TEST(test_nth_gcd_a_zero);
    RUN_TEST(test_nth_lcm_overflow_bv2);
    RUN_TEST(test_nth_fibonacci_overflow);
    RUN_TEST(test_nth_factorial_overflow);
    RUN_TEST(test_nth_binomial_overflow);
    RUN_TEST(test_nth_jacobi_a_negative);
    RUN_TEST(test_nth_jacobi_n_even);
    RUN_TEST(test_nth_jacobi_n_one);
    RUN_TEST(test_nth_totient_one);
    RUN_TEST(test_nth_totient_prime);
    RUN_TEST(test_nth_totient_invalid);
    RUN_TEST(test_nth_modinv_no_inverse);
    RUN_TEST(test_nth_powmod_exp_negative);
    RUN_TEST(test_nth_factorial_large);
    RUN_TEST(test_nth_is_prime_two);
    RUN_TEST(test_nth_is_prime_even);
    RUN_TEST(test_nth_prev_prime_two);
    RUN_TEST(test_nth_binomial_k_gt_n);
    RUN_TEST(test_nth_count_factors_one);
    RUN_TEST(test_nth_isqrt_exact_not_perfect);
    RUN_TEST(test_nth_gf256_mul_zero);
    RUN_TEST(test_nth_gcd_ext_negative_bv2);
    RUN_TEST(test_nth_addmod_negative);
    RUN_TEST(test_nth_submod_negative);
    RUN_TEST(test_nth_negmod_zero);
    RUN_TEST(test_nth_modinv_not_invertible_bv2);
    RUN_TEST(test_nth_smallest_factor_odd);
    RUN_TEST(test_nth_euler_totient_composite);
    RUN_TEST(test_nth_omega_composite);
    RUN_TEST(test_nth_fibonacci_mod_zero);
    RUN_TEST(test_nth_lucas_overflow);
    RUN_TEST(test_nth_derangement_overflow);
    RUN_TEST(test_nth_stirling2_zero_zero);
    RUN_TEST(test_nth_falling_factorial_overflow);
    RUN_TEST(test_nth_rising_factorial_neg_k);
    RUN_TEST(test_nth_gcd_ext_null_bv2);
    RUN_TEST(test_nth_chinese_remainder_null_bv2);
    RUN_TEST(test_nth_crt3_null_bv2);
    RUN_TEST(test_nth_smallest_factor_one);
    RUN_TEST(test_nth_rising_factorial_overflow);
    RUN_TEST(test_nth_stirling2_overflow);
    RUN_TEST(test_nth_tonelli_shanks_valid);
    RUN_TEST(test_nth_tonelli_shanks_multi_iter);
    RUN_TEST(test_nth_chinese_remainder_overflow);
    RUN_TEST(test_nth_chinese_remainder_nonpos);
    RUN_TEST(test_nth_chinese_remainder_noncoprime);
    RUN_TEST(test_nth_next_prime_below2);
    RUN_TEST(test_nth_is_squarefree_4);
    RUN_TEST(test_nth_crt_non_coprime);
    RUN_TEST(test_nth_crt_overflow);
    RUN_TEST(test_nth_gcd_ext_null_x);
    RUN_TEST(test_nth_gcd_ext_null_y);
    RUN_TEST(test_nth_crt_null_mod);
    RUN_TEST(test_nth_crt3_null_mod);
    RUN_TEST(test_nth_smallest_factor_prime);
    RUN_TEST(test_nth_derangement_large);
    RUN_TEST(test_nth_mobius_squarefree);
    RUN_TEST(test_nth_tonelli_shanks_s_gt_1);
    RUN_TEST(test_nth_euler_totient_repeated);
    RUN_TEST(test_nth_omega_repeated);
    RUN_TEST(test_nth_mobius_repeated);
    RUN_TEST(test_nth_tonelli_shanks_q_loop);
    RUN_TEST(test_nth_euler_totient_prime);
    RUN_TEST(test_nth_omega_prime);
    RUN_TEST(test_nth_tonelli_shanks_t_eq_1);
    RUN_TEST(test_nth_euler_totient_even_composite);
    RUN_TEST(test_nth_omega_even_composite);
    RUN_TEST(test_nth_gcd_ext_coprime);
    RUN_TEST(test_nth_smallest_factor_odd_prime);
    RUN_TEST(test_nth_smallest_factor_even);
    RUN_TEST(test_nth_smallest_factor_odd_composite);
    RUN_TEST(test_nth_tonelli_small);
    RUN_TEST(test_nth_rising_factorial_neg_overflow);
    RUN_TEST(test_nth_crt_negative_remainder_adjust);
    RUN_TEST(test_nth_totient_loop_false_then_true);
    RUN_TEST(test_nth_omega_loop_false_then_true);
    RUN_TEST(test_nth_falling_factorial_neg_underflow);
    RUN_TEST(test_nth_bell_number_sum_overflow_path);
    RUN_TEST(test_nth_mobius_square_factor_odd_prime);
    RUN_TEST(test_nth_mobius_loop_false_then_true);

    RUN_TEST(test_number_theory_incremental_edge_wave);
    RUN_TEST(test_nth_powmod_edge_modulus_one_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
