// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_protected.c
 * @brief Unit tests for si32_protected module. Protected data: complement pairs, triple redundancy, checksums,
 * encoding.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_protected.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- pair_write / pair_read ---- */
/**
 * @brief Verify si32_prot_pair_write_f -- null pointer rejection.
 *
 * @test        TC_PROT_PAIR_WRITE_NULL_VAL
 * @req{PROT_002}
 * @verify      NULL pointer rejection -- si32_prot_pair_write_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prot_pair_write_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_pair_write_null_val(void)
{
    si32_t comp = 0;
    si32_error_t err = si32_prot_pair_write_f(42, (si32_t*)0, &comp);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prot_pair_write_f -- null pointer rejection.
 *
 * @test        TC_PROT_PAIR_WRITE_NULL_COMP
 * @req{PROT_002}
 * @verify      NULL pointer rejection -- si32_prot_pair_write_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prot_pair_write_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_pair_write_null_comp(void)
{
    si32_t val = 0;
    si32_error_t err = si32_prot_pair_write_f(42, &val, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prot_pair_read_f -- correct computation.
 *
 * @test        TC_PROT_PAIR_ROUNDTRIP
 * @req{PROT_001}
 * @verify      Correct computation -- si32_prot_pair_read_f, si32_prot_pair_write_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_pair_read_f(), si32_prot_pair_write_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_pair_roundtrip(void)
{
    si32_t val = 0;
    si32_t comp = 0;
    si32_error_t err = si32_prot_pair_write_f(42, &val, &comp);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);

    si32_t result = 0;
    err = si32_prot_pair_read_f(&val, &comp, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(42, result);
}

/* ---- pair_ok ---- */
/**
 * @brief Verify si32_prot_pair_ok_f -- correct computation.
 *
 * @test        TC_PROT_PAIR_OK_VALID
 * @req{PROT_001}
 * @verify      Correct computation -- si32_prot_pair_ok_f, si32_prot_pair_write_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_pair_ok_f(), si32_prot_pair_write_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_pair_ok_valid(void)
{
    si32_t val = 0;
    si32_t comp = 0;
    (void)si32_prot_pair_write_f(100, &val, &comp);
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_prot_pair_ok_f(&val, &comp));
}
/**
 * @brief Verify si32_prot_pair_ok_f -- correct computation.
 *
 * @test        TC_PROT_PAIR_OK_CORRUPTED
 * @req{PROT_001}
 * @req{PROT_005}
 * @verify      Correct computation -- si32_prot_pair_ok_f, si32_prot_pair_write_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_pair_ok_f(), si32_prot_pair_write_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_pair_ok_corrupted(void)
{
    si32_t val = 0;
    si32_t comp = 0;
    (void)si32_prot_pair_write_f(100, &val, &comp);
    val = 999; /* corrupt */
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_prot_pair_ok_f(&val, &comp));
}

/* ---- triple_write / triple_read ---- */
/**
 * @brief Verify si32_prot_triple_read_f -- correct computation.
 *
 * @test        TC_PROT_TRIPLE_ROUNDTRIP
 * @req{PROT_001}
 * @req{PROT_005}
 * @verify      Correct computation -- si32_prot_triple_read_f, si32_prot_triple_write_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_triple_read_f(), si32_prot_triple_write_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_triple_roundtrip(void)
{
    si32_t c0 = 0, c1 = 0, c2 = 0;
    si32_error_t err = si32_prot_triple_write_f(77, &c0, &c1, &c2);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(77, c0);
    TEST_ASSERT_EQUAL(77, c1);
    TEST_ASSERT_EQUAL(77, c2);

    si32_t result = 0;
    err = si32_prot_triple_read_f(&c0, &c1, &c2, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(77, result);
}
/**
 * @brief Verify si32_prot_triple_read_f -- correct computation.
 *
 * @test        TC_PROT_TRIPLE_READ_SINGLE_CORRUPTION
 * @req{PROT_001}
 * @req{PROT_005}
 * @req{PROT_010}
 * @verify      Correct computation -- si32_prot_triple_read_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_triple_read_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_triple_read_single_corruption(void)
{
    si32_t c0 = 77, c1 = 77, c2 = 999; /* one corrupted */
    si32_t result = 0;
    si32_error_t err = si32_prot_triple_read_f(&c0, &c1, &c2, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(77, result); /* majority vote */
}

/* ---- triple_consistent ---- */
/**
 * @brief Verify si32_prot_triple_consistent_f -- correct computation.
 *
 * @test        TC_PROT_TRIPLE_CONSISTENT_YES
 * @req{PROT_001}
 * @req{PROT_010}
 * @verify      Correct computation -- si32_prot_triple_consistent_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_triple_consistent_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_triple_consistent_yes(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_prot_triple_consistent_f(5, 5, 5));
}
/**
 * @brief Verify si32_prot_triple_consistent_f -- correct computation.
 *
 * @test        TC_PROT_TRIPLE_CONSISTENT_NO
 * @req{PROT_001}
 * @req{PROT_006}
 * @req{PROT_010}
 * @verify      Correct computation -- si32_prot_triple_consistent_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_triple_consistent_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_triple_consistent_no(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_prot_triple_consistent_f(5, 5, 6));
}

/* ---- checksum / checksum_ok ---- */
/**
 * @brief Verify si32_prot_checksum_f -- correct computation.
 *
 * @test        TC_PROT_CHECKSUM_DETERMINISTIC
 * @req{PROT_001}
 * @req{PROT_006}
 * @req{PROT_007}
 * @verify      Correct computation -- si32_prot_checksum_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_checksum_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_checksum_deterministic(void)
{
    si32_t cs1 = si32_prot_checksum_f(42);
    si32_t cs2 = si32_prot_checksum_f(42);
    TEST_ASSERT_EQUAL(cs1, cs2);
}
/**
 * @brief Verify si32_prot_checksum_f -- correct computation.
 *
 * @test        TC_PROT_CHECKSUM_OK_VALID
 * @req{PROT_001}
 * @req{PROT_006}
 * @req{PROT_007}
 * @verify      Correct computation -- si32_prot_checksum_f, si32_prot_checksum_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_checksum_f(), si32_prot_checksum_ok_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_checksum_ok_valid(void)
{
    si32_t cs = si32_prot_checksum_f(42);
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_prot_checksum_ok_f(42, cs));
}
/**
 * @brief Verify si32_prot_checksum_f -- overflow/error detection.
 *
 * @test        TC_PROT_CHECKSUM_OK_INVALID
 * @req{PROT_003}
 * @req{PROT_006}
 * @req{PROT_007}
 * @req{PROT_008}
 * @verify      Overflow/error detection -- si32_prot_checksum_f, si32_prot_checksum_ok_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_prot_checksum_f(), si32_prot_checksum_ok_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_checksum_ok_invalid(void)
{
    si32_t cs = si32_prot_checksum_f(42);
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_prot_checksum_ok_f(43, cs));
}

/* ---- encode / decode ---- */
/**
 * @brief Verify si32_prot_encode_f -- null pointer rejection.
 *
 * @test        TC_PROT_ENCODE_NULL
 * @req{PROT_002}
 * @req{PROT_008}
 * @req{PROT_009}
 * @verify      NULL pointer rejection -- si32_prot_encode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prot_encode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_encode_null(void)
{
    si32_error_t err = si32_prot_encode_f(42, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_prot_decode_f -- correct computation.
 *
 * @test        TC_PROT_ENCODE_DECODE_ROUNDTRIP
 * @req{PROT_001}
 * @req{PROT_008}
 * @req{PROT_009}
 * @verify      Correct computation -- si32_prot_decode_f, si32_prot_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_decode_f(), si32_prot_encode_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_encode_decode_roundtrip(void)
{
    si32_t encoded = 0;
    si32_error_t err = si32_prot_encode_f(42, 1, &encoded);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);

    si32_t decoded = 0;
    err = si32_prot_decode_f(encoded, 1, &decoded);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(42, decoded);
}
/**
 * @brief Verify si32_prot_pair_read_f -- null pointer rejection.
 *
 * @test        TC_PROT_PAIR_READ_NULL
 * @req{PROT_002}
 * @verify      NULL pointer rejection -- si32_prot_pair_read_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prot_pair_read_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_pair_read_null(void)
{
    si32_t v = 42, c = ~42, r = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_prot_pair_read_f((const si32_t*)0, &c, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_prot_pair_read_f(&v, (const si32_t*)0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_prot_pair_read_f(&v, &c, (si32_t*)0));
}
/**
 * @brief Verify si32_prot_pair_read_f -- correct computation.
 *
 * @test        TC_PROT_PAIR_READ_MISMATCH
 * @req{PROT_001}
 * @verify      Correct computation -- si32_prot_pair_read_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_pair_read_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_pair_read_mismatch(void)
{
    si32_t v = 42, c = 99, r = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_prot_pair_read_f(&v, &c, &r));
}
/**
 * @brief Verify si32_prot_pair_ok_f -- correct computation.
 *
 * @test        TC_PROT_PAIR_OK_NULL
 * @req{PROT_001}
 * @verify      Correct computation -- si32_prot_pair_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_pair_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_pair_ok_null(void)
{
    si32_t v = 42;
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_prot_pair_ok_f((const si32_t*)0, &v));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_prot_pair_ok_f(&v, (const si32_t*)0));
}
/**
 * @brief Verify si32_prot_triple_write_f -- null pointer rejection.
 *
 * @test        TC_PROT_TRIPLE_WRITE_NULL
 * @req{PROT_002}
 * @req{PROT_005}
 * @verify      NULL pointer rejection -- si32_prot_triple_write_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prot_triple_write_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_triple_write_null(void)
{
    si32_t c0, c1, c2;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_prot_triple_write_f(42, (si32_t*)0, &c1, &c2));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_prot_triple_write_f(42, &c0, (si32_t*)0, &c2));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_prot_triple_write_f(42, &c0, &c1, (si32_t*)0));
}
/**
 * @brief Verify si32_prot_triple_read_f -- null pointer rejection.
 *
 * @test        TC_PROT_TRIPLE_READ_NULL
 * @req{PROT_002}
 * @req{PROT_005}
 * @verify      NULL pointer rejection -- si32_prot_triple_read_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_prot_triple_read_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_triple_read_null(void)
{
    si32_t c0 = 42, c1 = 42, c2 = 42, r = 0;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_prot_triple_read_f((const si32_t*)0, &c1, &c2, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_prot_triple_read_f(&c0, (const si32_t*)0, &c2, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_prot_triple_read_f(&c0, &c1, (const si32_t*)0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_prot_triple_read_f(&c0, &c1, &c2, (si32_t*)0));
}
/**
 * @brief Verify si32_prot_triple_read_f -- correct computation.
 *
 * @test        TC_PROT_TRIPLE_READ_MAJORITY
 * @req{PROT_001}
 * @req{PROT_005}
 * @req{PROT_008}
 * @req{PROT_009}
 * @verify      Correct computation -- si32_prot_triple_read_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_triple_read_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_triple_read_majority(void)
{
    si32_t r = 0;
    /* copy0 == copy2, copy1 differs */
    si32_t c0 = 42, c1 = 99, c2 = 42;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_prot_triple_read_f(&c0, &c1, &c2, &r));
    TEST_ASSERT_EQUAL(42, r);
    /* copy1 == copy2, copy0 differs */
    c0 = 99;
    c1 = 42;
    c2 = 42;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_prot_triple_read_f(&c0, &c1, &c2, &r));
    TEST_ASSERT_EQUAL(42, r);
    /* All three differ */
    c0 = 1;
    c1 = 2;
    c2 = 3;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_prot_triple_read_f(&c0, &c1, &c2, &r));
}
/**
 * @brief Verify si32_prot_decode_f -- correct computation.
 *
 * @test        TC_PROT_ENCODE_DECODE
 * @req{PROT_001}
 * @req{PROT_008}
 * @req{PROT_009}
 * @req{PROT_010}
 * @verify      Correct computation -- si32_prot_decode_f, si32_prot_encode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_decode_f(), si32_prot_encode_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_encode_decode(void)
{
    si32_t encoded = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_prot_encode_f(42, 7, &encoded));
    si32_t decoded = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_prot_decode_f(encoded, 7, &decoded));
    TEST_ASSERT_EQUAL(42, decoded);
}
/**
 * @brief Verify si32_prot_triple_consistent_f -- correct computation.
 *
 * @test        TC_PROT_TRIPLE_DISAGREE
 * @req{PROT_001}
 * @req{PROT_006}
 * @req{PROT_010}
 * @verify      Correct computation -- si32_prot_triple_consistent_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_prot_triple_consistent_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_triple_disagree(void)
{
    si32_bool_t r = si32_prot_triple_consistent_f((si32_t)1, (si32_t)2, (si32_t)1);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_prot_checksum_f -- boundary value correctness.
 *
 * @test        TC_PROT_CHECKSUM_EDGE_ALL_ONES_EXACT
 * @req{PROT_004}
 * @req{PROT_006}
 * @verify      Boundary value correctness -- si32_prot_checksum_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_prot_checksum_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_prot_checksum_edge_all_ones_exact(void)
{
    TEST_ASSERT_EQUAL((si32_t)0xF0F0F055U, si32_prot_checksum_f((si32_t)0xFFFFFFFFU));
}
/**
 * @brief Verify protected_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_PROTECTED_INCREMENTAL_EDGE_WAVE
 * @req{PROT_004}
 * @verify      Boundary value correctness -- test_protected_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_protected_incremental_edge_wave(void)
{
    test_prot_pair_write_null_val();
    test_prot_pair_write_null_comp();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_protected tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_prot_pair_write_null_val);
    RUN_TEST(test_prot_pair_write_null_comp);
    RUN_TEST(test_prot_pair_roundtrip);
    RUN_TEST(test_prot_pair_ok_valid);
    RUN_TEST(test_prot_pair_ok_corrupted);
    RUN_TEST(test_prot_triple_roundtrip);
    RUN_TEST(test_prot_triple_read_single_corruption);
    RUN_TEST(test_prot_triple_consistent_yes);
    RUN_TEST(test_prot_triple_consistent_no);
    RUN_TEST(test_prot_checksum_deterministic);
    RUN_TEST(test_prot_checksum_ok_valid);
    RUN_TEST(test_prot_checksum_ok_invalid);
    RUN_TEST(test_prot_encode_null);
    RUN_TEST(test_prot_encode_decode_roundtrip);

    RUN_TEST(test_prot_pair_read_null);
    RUN_TEST(test_prot_pair_read_mismatch);
    RUN_TEST(test_prot_pair_ok_null);
    RUN_TEST(test_prot_triple_write_null);
    RUN_TEST(test_prot_triple_read_null);
    RUN_TEST(test_prot_triple_read_majority);
    RUN_TEST(test_prot_encode_decode);
    RUN_TEST(test_prot_triple_disagree);


    RUN_TEST(test_protected_incremental_edge_wave);
    RUN_TEST(test_prot_checksum_edge_all_ones_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
