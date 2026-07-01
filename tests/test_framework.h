// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_framework.h
 * @brief Minimal unit test framework for libsi32.
 *
 * Provides assertion macros, test registration, and result reporting.
 * Zero external dependencies -- suitable for safety-critical embedded targets.
 *
 * Compliance: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4
 */

#ifndef SI32_TEST_FRAMEWORK_H
#define SI32_TEST_FRAMEWORK_H

#include <stdio.h>
#include <string.h>

#include "../si32/si32_types.h"

/* --- Test Result Tracking ----------------------------------------------- */

static int si32_tests_run = 0;
static int si32_tests_passed = 0;
static int si32_tests_failed = 0;

/* --- ANSI Color Codes (optional, for terminal output) ------------------- */

#define SI32_TEST_COLOR_RED "\033[1;31m"
#define SI32_TEST_COLOR_GREEN "\033[1;32m"
#define SI32_TEST_COLOR_YELLOW "\033[1;33m"
#define SI32_TEST_COLOR_RESET "\033[0m"

/* --- Core Assertion Macros ---------------------------------------------- */

/**
 * @brief Assert that two si32_t values are equal.
 */
#define TEST_ASSERT_EQUAL(expected, actual)                                                                            \
    do                                                                                                                 \
    {                                                                                                                  \
        si32_t _exp = (si32_t)(expected);                                                                              \
        si32_t _act = (si32_t)(actual);                                                                                \
        if(_exp != _act)                                                                                               \
        {                                                                                                              \
            (void)printf("  " SI32_TEST_COLOR_RED "FAIL" SI32_TEST_COLOR_RESET " %s:%d: expected %d, got %d\n",        \
                         __FILE__, __LINE__, (int)_exp, (int)_act);                                                    \
            si32_test_current_failed = 1;                                                                              \
            return;                                                                                                    \
        }                                                                                                              \
    } while(0)

/**
 * @brief Assert that two si32_t values are NOT equal.
 */
#define TEST_ASSERT_NOT_EQUAL(a, b)                                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        si32_t _a = (si32_t)(a);                                                                                       \
        si32_t _b = (si32_t)(b);                                                                                       \
        if(_a == _b)                                                                                                   \
        {                                                                                                              \
            (void)printf("  " SI32_TEST_COLOR_RED "FAIL" SI32_TEST_COLOR_RESET " %s:%d: expected != %d, got %d\n",     \
                         __FILE__, __LINE__, (int)_a, (int)_b);                                                        \
            si32_test_current_failed = 1;                                                                              \
            return;                                                                                                    \
        }                                                                                                              \
    } while(0)

/**
 * @brief Assert that a condition is true.
 */
#define TEST_ASSERT_TRUE(cond)                                                                                         \
    do                                                                                                                 \
    {                                                                                                                  \
        if(!(cond))                                                                                                    \
        {                                                                                                              \
            (void)printf("  " SI32_TEST_COLOR_RED "FAIL" SI32_TEST_COLOR_RESET " %s:%d: condition false: %s\n",        \
                         __FILE__, __LINE__, #cond);                                                                   \
            si32_test_current_failed = 1;                                                                              \
            return;                                                                                                    \
        }                                                                                                              \
    } while(0)

/**
 * @brief Assert that a condition is false.
 */
#define TEST_ASSERT_FALSE(cond)                                                                                        \
    do                                                                                                                 \
    {                                                                                                                  \
        if((cond))                                                                                                     \
        {                                                                                                              \
            (void)printf("  " SI32_TEST_COLOR_RED "FAIL" SI32_TEST_COLOR_RESET                                         \
                         " %s:%d: condition true (expected false): %s\n",                                              \
                         __FILE__, __LINE__, #cond);                                                                   \
            si32_test_current_failed = 1;                                                                              \
            return;                                                                                                    \
        }                                                                                                              \
    } while(0)

/**
 * @brief Assert that an error code matches the expected value.
 */
#define TEST_ASSERT_ERROR(expected_err, actual_err)                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        si32_error_t _exp_e = (expected_err);                                                                          \
        si32_error_t _act_e = (actual_err);                                                                            \
        if(_exp_e != _act_e)                                                                                           \
        {                                                                                                              \
            (void)printf("  " SI32_TEST_COLOR_RED "FAIL" SI32_TEST_COLOR_RESET " %s:%d: expected error %d, got %d\n",  \
                         __FILE__, __LINE__, (int)_exp_e, (int)_act_e);                                                \
            si32_test_current_failed = 1;                                                                              \
            return;                                                                                                    \
        }                                                                                                              \
    } while(0)

/**
 * @brief Assert that a value is within [lo, hi] inclusive.
 */
#define TEST_ASSERT_IN_RANGE(value, lo, hi)                                                                            \
    do                                                                                                                 \
    {                                                                                                                  \
        si32_t _v = (si32_t)(value);                                                                                   \
        si32_t _lo = (si32_t)(lo);                                                                                     \
        si32_t _hi = (si32_t)(hi);                                                                                     \
        if((_v < _lo) || (_v > _hi))                                                                                   \
        {                                                                                                              \
            (void)printf("  " SI32_TEST_COLOR_RED "FAIL" SI32_TEST_COLOR_RESET " %s:%d: %d not in [%d, %d]\n",         \
                         __FILE__, __LINE__, (int)_v, (int)_lo, (int)_hi);                                             \
            si32_test_current_failed = 1;                                                                              \
            return;                                                                                                    \
        }                                                                                                              \
    } while(0)

/**
 * @brief Assert that a function call with NULL pointer returns SI32_ERROR_NULL_POINTER.
 */
#define TEST_ASSERT_NULL_REJECTED(func_call)                                                                           \
    do                                                                                                                 \
    {                                                                                                                  \
        si32_error_t _err = (func_call);                                                                               \
        if(_err != SI32_ERROR_NULL_POINTER)                                                                            \
        {                                                                                                              \
            (void)printf("  " SI32_TEST_COLOR_RED "FAIL" SI32_TEST_COLOR_RESET                                         \
                         " %s:%d: expected SI32_ERROR_NULL_POINTER (%d), got %d\n",                                    \
                         __FILE__, __LINE__, (int)SI32_ERROR_NULL_POINTER, (int)_err);                                 \
            si32_test_current_failed = 1;                                                                              \
            return;                                                                                                    \
        }                                                                                                              \
    } while(0)

/* --- Test Execution Infrastructure -------------------------------------- */

/** Flag set by assertions when the current test has failed. */
static int si32_test_current_failed = 0;

/**
 * @brief Run a single test function and record the result.
 * @param test_func  Pointer to void(void) test function.
 *
 * The test name is derived from @p test_func via stringification.
 */
#define RUN_TEST(test_func)                                                                                            \
    do                                                                                                                 \
    {                                                                                                                  \
        si32_test_current_failed = 0;                                                                                  \
        si32_tests_run++;                                                                                              \
        test_func();                                                                                                   \
        if(si32_test_current_failed == 0)                                                                              \
        {                                                                                                              \
            si32_tests_passed++;                                                                                       \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            si32_tests_failed++;                                                                                       \
            (void)printf("  " SI32_TEST_COLOR_RED "[FAIL]" SI32_TEST_COLOR_RESET " %s\n", #test_func);                 \
        }                                                                                                              \
    } while(0)

/**
 * @brief Print final test summary and return appropriate exit code.
 * @return 0 if all tests passed, 1 otherwise.
 */
#define TEST_REPORT()                                                                                                  \
    do                                                                                                                 \
    {                                                                                                                  \
        (void)printf("\n" SI32_TEST_COLOR_YELLOW "----------------------------------" SI32_TEST_COLOR_RESET "\n");     \
        (void)printf("  Tests run:    %d\n", si32_tests_run);                                                          \
        (void)printf("  Tests passed: %d\n", si32_tests_passed);                                                       \
        (void)printf("  Tests failed: %d\n", si32_tests_failed);                                                       \
        if(si32_tests_failed == 0)                                                                                     \
        {                                                                                                              \
            (void)printf("  " SI32_TEST_COLOR_GREEN "ALL TESTS PASSED" SI32_TEST_COLOR_RESET "\n");                    \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            (void)printf("  " SI32_TEST_COLOR_RED "%d TEST(S) FAILED" SI32_TEST_COLOR_RESET "\n", si32_tests_failed);  \
        }                                                                                                              \
        (void)printf(SI32_TEST_COLOR_YELLOW "----------------------------------" SI32_TEST_COLOR_RESET "\n");          \
    } while(0)

/**
 * @brief Return exit code based on test results.
 */
#define TEST_EXIT_CODE() (si32_tests_failed == 0 ? 0 : 1)

#endif /* SI32_TEST_FRAMEWORK_H */
