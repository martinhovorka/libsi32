// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_harness.h
 * @brief Test execution harness with timeout/hang detection for libsi32.
 *
 * Provides fork-based test isolation with configurable timeouts to prevent
 * infinite loops from blocking test execution. Each test runs in a child
 * process; if it exceeds the timeout, the child is killed and the test
 * is reported as TIMEOUT/FAIL.
 *
 * Compliance: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4
 * Requirement: All tests SHALL complete in bounded time.
 */

#ifndef SI32_TEST_HARNESS_H
#define SI32_TEST_HARNESS_H

#include <stdio.h>
#include <stdlib.h>

/* --- Platform Detection ------------------------------------------------- */

#if defined(__unix__) || defined(__unix) || defined(__APPLE__) || defined(__linux__)
#define SI32_TEST_POSIX 1
#else
#define SI32_TEST_POSIX 0
#endif

#if SI32_TEST_POSIX
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

/* --- Configuration ------------------------------------------------------ */

/** Default timeout per test function in seconds. */
#ifndef SI32_TEST_TIMEOUT_SECONDS
#define SI32_TEST_TIMEOUT_SECONDS 5
#endif

/** Maximum timeout allowed (sanity guard). */
#define SI32_TEST_MAX_TIMEOUT_SECONDS 60

/* --- Timeout Statistics ------------------------------------------------- */

static int si32_tests_timed_out = 0;

/* --- POSIX Fork-Based Isolation ----------------------------------------- */

#if SI32_TEST_POSIX

/**
 * @brief Run a test function in an isolated child process with timeout.
 *
 * The child process executes the test function. If it does not exit within
 * the specified timeout, the parent kills it with SIGKILL and reports a
 * timeout failure.
 *
 * @param test_func       Test function pointer (void -> void).
 * @param test_name       Name string for reporting.
 * @param timeout_sec     Maximum allowed execution time in seconds.
 * @return 0 if test passed, 1 if failed, 2 if timed out.
 */
static int si32_test_run_with_timeout(void (*test_func)(void), const char* test_name, int timeout_sec)
{
    int result = 0;
    pid_t pid;
    int status = 0;
    pid_t wait_result;
    int elapsed = 0;

    if(timeout_sec <= 0)
    {
        timeout_sec = SI32_TEST_TIMEOUT_SECONDS;
    }
    if(timeout_sec > SI32_TEST_MAX_TIMEOUT_SECONDS)
    {
        timeout_sec = SI32_TEST_MAX_TIMEOUT_SECONDS;
    }

    (void)fflush(stdout);
    (void)fflush(stderr);

    pid = fork();

    if(pid < 0)
    {
        /* fork failed -- run inline as fallback */
        (void)printf("  WARNING: fork() failed for %s, running inline\n", test_name);
        test_func();
        return 0;
    }

    if(pid == 0)
    {
        /* Child process: run the test */
        /* Set alarm as self-kill backstop */
        (void)alarm((unsigned int)(timeout_sec + 1));
        test_func();
        _exit(0);
    }

    /* Parent process: wait for child with polling timeout */
    while(elapsed < timeout_sec)
    {
        wait_result = waitpid(pid, &status, WNOHANG);
        if(wait_result > 0)
        {
            /* Child exited */
            if(WIFEXITED(status))
            {
                result = WEXITSTATUS(status);
            }
            else if(WIFSIGNALED(status))
            {
                (void)printf("  \033[1;31mSIGNAL\033[0m %s: killed by signal %d\n", test_name, WTERMSIG(status));
                result = 1;
            }
            return result;
        }
        if(wait_result < 0)
        {
            /* waitpid error */
            return 1;
        }
        /* Child still running -- sleep 1 second and retry */
        (void)sleep(1);
        elapsed++;
    }

    /* Timeout reached -- kill the child */
    (void)kill(pid, SIGKILL);
    (void)waitpid(pid, &status, 0); /* Reap zombie */

    (void)printf("  \033[1;31mTIMEOUT\033[0m %s: exceeded %d second limit\n", test_name, timeout_sec);
    si32_tests_timed_out++;
    return 2;
}

/**
 * @brief Run a test with fork-based timeout isolation and record result.
 *
 * This macro replaces RUN_TEST when timeout protection is desired.
 * It forks a child process for each test, preventing hangs from blocking
 * the entire test suite.
 */
#define RUN_TEST_TIMEOUT(test_func, timeout_sec)                                                                       \
    do                                                                                                                 \
    {                                                                                                                  \
        int _tres;                                                                                                     \
        si32_tests_run++;                                                                                              \
        _tres = si32_test_run_with_timeout(test_func, #test_func, timeout_sec);                                        \
        if(_tres == 0)                                                                                                 \
        {                                                                                                              \
            si32_tests_passed++;                                                                                       \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            si32_tests_failed++;                                                                                       \
            if(_tres == 2)                                                                                             \
            {                                                                                                          \
                (void)printf("  \033[1;31m[TIMEOUT]\033[0m %s\n", #test_func);                                         \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                (void)printf("  \033[1;31m[FAIL]\033[0m %s\n", #test_func);                                            \
            }                                                                                                          \
        }                                                                                                              \
    } while(0)

#else /* !SI32_TEST_POSIX */

/**
 * @brief Non-POSIX fallback: run test without isolation.
 * Relies on CTest TIMEOUT property for hang detection.
 */
#define RUN_TEST_TIMEOUT(test_func, timeout_sec) RUN_TEST(test_func)

#endif /* SI32_TEST_POSIX */

/**
 * @brief Convenience macro: run test with default timeout.
 */
#define RUN_TEST_SAFE(test_func) RUN_TEST_TIMEOUT(test_func, SI32_TEST_TIMEOUT_SECONDS)

/**
 * @brief Print harness summary including timeout statistics.
 */
#define TEST_HARNESS_REPORT()                                                                                          \
    do                                                                                                                 \
    {                                                                                                                  \
        if(si32_tests_timed_out > 0)                                                                                   \
        {                                                                                                              \
            (void)printf("  \033[1;31mTimeouts: %d\033[0m\n", si32_tests_timed_out);                                   \
        }                                                                                                              \
    } while(0)

#endif /* SI32_TEST_HARNESS_H */
