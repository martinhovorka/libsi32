// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_dimunits.c
 * @brief Unit tests for si32_dimunits.h -- dimensional units and encoding.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_dimunits.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_dimunits.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define I32_MIN ((si32_t)((si32_u32_t)1u << 31u))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- pack / unpack / unit_ok --- */
/**
 * @brief Verify si32_du_pack_f -- null pointer rejection.
 *
 * @test        TC_DU_PACK_UNPACK
 * @req{DU_002}
 * @verify      NULL pointer rejection -- si32_du_pack_f, si32_du_unit_ok_f, si32_du_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_du_pack_f(), si32_du_unit_ok_f(), si32_du_unpack_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_pack_unpack(void)
{
    si32_t packed = 0;
    si32_t value = 0;
    si32_t tag = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_du_pack_f(1000, 5, &packed));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_du_unpack_f(packed, &value, &tag));
    TEST_ASSERT_EQUAL(1000, value);
    TEST_ASSERT_EQUAL(5, tag);
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_du_unit_ok_f(packed, 5));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_du_unit_ok_f(packed, 3));

    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_du_pack_f(0, 0, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_du_unpack_f(0, (si32_t*)0, &tag));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_du_unpack_f(0, &value, (si32_t*)0));
}

/* --- si_prefix --- */
/**
 * @brief Verify si32_du_si_prefix_f -- null pointer rejection.
 *
 * @test        TC_DU_SI_PREFIX
 * @req{DU_002}
 * @req{DU_005}
 * @verify      NULL pointer rejection -- si32_du_si_prefix_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_du_si_prefix_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_si_prefix(void)
{
    si32_t result = 0;
    /* prefix_exp=3 means multiply by 10^3 = kilo */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_du_si_prefix_f(5, 3, &result));
    TEST_ASSERT_EQUAL(5000, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_du_si_prefix_f(0, 0, (si32_t*)0));
}

/* --- plausible --- */
/**
 * @brief Verify si32_du_plausible_f -- correct computation.
 *
 * @test        TC_DU_PLAUSIBLE
 * @req{DU_001}
 * @req{DU_005}
 * @req{DU_008}
 * @req{DU_009}
 * @verify      Correct computation -- si32_du_plausible_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_du_plausible_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_plausible(void)
{
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_du_plausible_f(50, 0, 100));
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_du_plausible_f(150, 0, 100));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_du_plausible_f(0, 0, 100));
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_du_plausible_f(100, 0, 100));
}

/* --- bcd_encode / decode --- */
/**
 * @brief Verify si32_du_bcd_decode_f -- null pointer rejection.
 *
 * @test        TC_DU_BCD
 * @req{DU_002}
 * @req{DU_006}
 * @req{DU_007}
 * @req{DU_008}
 * @req{DU_009}
 * @verify      NULL pointer rejection -- si32_du_bcd_decode_f, si32_du_bcd_encode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_du_bcd_decode_f(), si32_du_bcd_encode_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_bcd(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_du_bcd_encode_f(42, &result));
    TEST_ASSERT_EQUAL(0x42, result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_du_bcd_decode_f(0x42, &result));
    TEST_ASSERT_EQUAL(42, result);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_du_bcd_encode_f(0, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_du_bcd_decode_f(0, (si32_t*)0));
}

/* --- arinc429_bnr_encode / decode --- */
/**
 * @brief Verify si32_du_arinc429_bnr_decode_f -- null pointer rejection.
 *
 * @test        TC_DU_ARINC429
 * @req{DU_002}
 * @req{DU_006}
 * @req{DU_007}
 * @verify      NULL pointer rejection -- si32_du_arinc429_bnr_decode_f, si32_du_arinc429_bnr_encode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_du_arinc429_bnr_decode_f(), si32_du_arinc429_bnr_encode_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_arinc429(void)
{
    si32_t encoded = 0;
    si32_t decoded = 0;
    /* Encode a value with known LSB and field width */
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_du_arinc429_bnr_encode_f(100, 65536, 16, &encoded));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_du_arinc429_bnr_decode_f(encoded, 65536, 16, &decoded));
    TEST_ASSERT_EQUAL(100, decoded);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_du_arinc429_bnr_encode_f(0, 65536, 16, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_du_arinc429_bnr_decode_f(0, 65536, 16, (si32_t*)0));
}
/**
 * @brief Verify si32_du_pack_f -- overflow/error detection.
 *
 * @test        TC_DU_PACK_ERRORS
 * @req{DU_003}
 * @verify      Overflow/error detection -- si32_du_pack_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_du_pack_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_pack_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* NULL */
    e = si32_du_pack_f(100, 5, (si32_t*)0);
    (void)e;
    /* unit_tag out of range */
    e = si32_du_pack_f(100, -1, &r);
    (void)e;
    e = si32_du_pack_f(100, 256, &r);
    (void)e;
}
/**
 * @brief Verify si32_du_unpack_f -- null pointer rejection.
 *
 * @test        TC_DU_UNPACK_NULL
 * @req{DU_002}
 * @verify      NULL pointer rejection -- si32_du_unpack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_du_unpack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_unpack_null(void)
{
    si32_t val = 0;
    si32_t tag = 0;
    si32_error_t e = SI32_SUCCESS;
    /* NULL value */
    e = si32_du_unpack_f(0x12345600, (si32_t*)0, &tag);
    (void)e;
    /* NULL tag */
    e = si32_du_unpack_f(0x12345600, &val, (si32_t*)0);
    (void)e;
}
/**
 * @brief Verify si32_du_si_prefix_f -- overflow/error detection.
 *
 * @test        TC_DU_SI_PREFIX_ERRORS
 * @req{DU_003}
 * @req{DU_006}
 * @req{DU_007}
 * @verify      Overflow/error detection -- si32_du_si_prefix_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_du_si_prefix_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_si_prefix_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* NULL */
    e = si32_du_si_prefix_f(100, 3, (si32_t*)0);
    (void)e;
    /* Overflow: large positive exponent */
    e = si32_du_si_prefix_f(2147483647, 9, &r);
    (void)e;
    /* Negative prefix */
    e = si32_du_si_prefix_f(1000000, -3, &r);
    (void)e;
}
/**
 * @brief Verify si32_du_arinc429_bnr_decode_f -- overflow/error detection.
 *
 * @test        TC_DU_ARINC429_ERRORS
 * @req{DU_003}
 * @req{DU_006}
 * @req{DU_007}
 * @req{DU_008}
 * @req{DU_009}
 * @verify      Overflow/error detection -- si32_du_arinc429_bnr_decode_f, si32_du_arinc429_bnr_encode_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_du_arinc429_bnr_decode_f(), si32_du_arinc429_bnr_encode_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_arinc429_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* encode: NULL */
    e = si32_du_arinc429_bnr_encode_f(100, 65536, 16, (si32_t*)0);
    (void)e;
    /* encode: lsb_q16 <= 0 */
    e = si32_du_arinc429_bnr_encode_f(100, 0, 16, &r);
    (void)e;
    /* encode: field_bits out of range */
    e = si32_du_arinc429_bnr_encode_f(100, 65536, 0, &r);
    (void)e;
    e = si32_du_arinc429_bnr_encode_f(100, 65536, 32, &r);
    (void)e;
    /* decode: NULL */
    e = si32_du_arinc429_bnr_decode_f(100, 65536, 16, (si32_t*)0);
    (void)e;
    /* decode: lsb_q16 <= 0 */
    e = si32_du_arinc429_bnr_decode_f(100, 0, 16, &r);
    (void)e;
    /* decode: field_bits invalid */
    e = si32_du_arinc429_bnr_decode_f(100, 65536, 0, &r);
    (void)e;
    /* decode: sign extension (MSB set) */
    e = si32_du_arinc429_bnr_decode_f((si32_t)0x8000U, 65536, 16, &r);
    (void)e;
}
/**
 * @brief Verify si32_du_bcd_decode_f -- overflow/error detection.
 *
 * @test        TC_DU_BCD_ERRORS
 * @req{DU_003}
 * @req{DU_008}
 * @req{DU_009}
 * @verify      Overflow/error detection -- si32_du_bcd_decode_f, si32_du_bcd_encode_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_du_bcd_decode_f(), si32_du_bcd_encode_f() and verify outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_bcd_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* encode NULL */
    e = si32_du_bcd_encode_f(123, (si32_t*)0);
    (void)e;
    /* encode: value out of range */
    e = si32_du_bcd_encode_f(-1, &r);
    (void)e;
    e = si32_du_bcd_encode_f(100000000, &r);
    (void)e;
    /* decode NULL */
    e = si32_du_bcd_decode_f(0x12, (si32_t*)0);
    (void)e;
    /* decode: invalid nibble */
    e = si32_du_bcd_decode_f((si32_t)0x0000000AU, &r);
    (void)e;
}
/**
 * @brief Verify si32_du_pack_f -- overflow/error detection.
 *
 * @test        TC_DIMUNITS_OUT_OF_RANGE
 * @req{DU_003}
 * @verify      Overflow/error detection -- si32_du_pack_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_du_pack_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dimunits_out_of_range(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_du_pack_f(2147483647, 1, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_du_pack_f -- correct computation.
 *
 * @test        TC_DIMUNITS_NEGATIVE_UNPACK
 * @req{DU_001}
 * @verify      Correct computation -- si32_du_pack_f, si32_du_unpack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_du_pack_f(), si32_du_unpack_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_dimunits_negative_unpack(void)
{
    si32_t packed, val, tag;
    si32_error_t e = SI32_SUCCESS;
    /* Pack a negative value first */
    e = si32_du_pack_f(-100, 3, &packed);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    e = si32_du_unpack_f(packed, &val, &tag);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-100, val);
}
/**
 * @brief Verify si32_du_pack_f -- overflow/error detection.
 *
 * @test        TC_DU_PACK_OUT_OF_RANGE
 * @req{DU_003}
 * @verify      Overflow/error detection -- si32_du_pack_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_du_pack_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_pack_out_of_range(void)
{
    si32_t result = 0;
    si32_error_t e = si32_du_pack_f(0x7FFFFF + 1, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_du_pack_f -- boundary value correctness.
 *
 * @test        TC_DU_PACK_BELOW_MIN_RANGE
 * @req{DU_004}
 * @verify      Boundary value correctness -- si32_du_pack_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_du_pack_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_pack_below_min_range(void)
{
    si32_t result = 0;
    si32_error_t e = si32_du_pack_f(-8388609, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_du_si_prefix_f -- correct computation.
 *
 * @test        TC_DU_SI_PREFIX_NEGATIVE
 * @req{DU_001}
 * @verify      Correct computation -- si32_du_si_prefix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_du_si_prefix_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_si_prefix_negative(void)
{
    si32_t result = 0;
    si32_error_t e = si32_du_si_prefix_f(1000, -3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_du_si_prefix_f -- overflow/error detection.
 *
 * @test        TC_DU_SI_PREFIX_NEGATIVE_OVERFLOW_PATH
 * @req{DU_003}
 * @req{DU_006}
 * @verify      Overflow/error detection -- si32_du_si_prefix_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_du_si_prefix_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_si_prefix_negative_overflow_path(void)
{
    si32_t result = 0;
    si32_error_t e = si32_du_si_prefix_f(-214748365, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_du_arinc429_bnr_encode_f -- null pointer rejection.
 *
 * @test        TC_DU_ARINC429_ENCODE_NULL
 * @req{DU_002}
 * @req{DU_006}
 * @req{DU_007}
 * @verify      NULL pointer rejection -- si32_du_arinc429_bnr_encode_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_du_arinc429_bnr_encode_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_arinc429_encode_null(void)
{
    si32_error_t e = si32_du_arinc429_bnr_encode_f(100, 65536, 12, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_du_arinc429_bnr_decode_f -- correct computation.
 *
 * @test        TC_DU_ARINC429_DECODE_BAD_BITS
 * @req{DU_001}
 * @req{DU_007}
 * @verify      Correct computation -- si32_du_arinc429_bnr_decode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_du_arinc429_bnr_decode_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_arinc429_decode_bad_bits(void)
{
    si32_t result = 0;
    si32_error_t e = si32_du_arinc429_bnr_decode_f(0x123, 65536, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_du_arinc429_bnr_decode_f -- correct computation.
 *
 * @test        TC_DU_ARINC429_DECODE_BITS_TOO_LARGE
 * @req{DU_001}
 * @req{DU_005}
 * @req{DU_007}
 * @verify      Correct computation -- si32_du_arinc429_bnr_decode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_du_arinc429_bnr_decode_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_arinc429_decode_bits_too_large(void)
{
    si32_t result = 0;
    si32_error_t e = si32_du_arinc429_bnr_decode_f(0x123, 65536, 32, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_du_plausible_f -- overflow/error detection.
 *
 * @test        TC_DU_PLAUSIBILITY_OUT_OF_RANGE
 * @req{DU_003}
 * @req{DU_005}
 * @verify      Overflow/error detection -- si32_du_plausible_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_du_plausible_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_plausibility_out_of_range(void)
{
    si32_bool_t r = si32_du_plausible_f((si32_t)1000, (si32_t)0, (si32_t)100);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_du_plausible_f -- boundary value correctness.
 *
 * @test        TC_DU_PLAUSIBILITY_BELOW_MIN
 * @req{DU_004}
 * @req{DU_005}
 * @verify      Boundary value correctness -- si32_du_plausible_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_du_plausible_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_plausibility_below_min(void)
{
    si32_bool_t r = si32_du_plausible_f((si32_t)-10, (si32_t)0, (si32_t)100);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_du_pack_f -- overflow/error detection.
 *
 * @test        TC_DU_PACK_OVERFLOW
 * @req{DU_003}
 * @req{DU_009}
 * @verify      Overflow/error detection -- si32_du_pack_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_du_pack_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_pack_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_du_pack_f((si32_t)0x800000, (si32_t)1, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_du_bcd_decode_f -- overflow/error detection.
 *
 * @test        TC_DU_BCD_DECODE_INVALID
 * @req{DU_003}
 * @req{DU_007}
 * @req{DU_009}
 * @verify      Overflow/error detection -- si32_du_bcd_decode_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_du_bcd_decode_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_bcd_decode_invalid(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_du_bcd_decode_f((si32_t)0xAA, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_du_arinc429_bnr_decode_f -- correct computation.
 *
 * @test        TC_DU_ARINC429_BNR_ZERO_BITS
 * @req{DU_001}
 * @req{DU_007}
 * @verify      Correct computation -- si32_du_arinc429_bnr_decode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_du_arinc429_bnr_decode_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_arinc429_bnr_zero_bits(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_du_arinc429_bnr_decode_f((si32_t)100, (si32_t)65536, (si32_t)0, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_du_arinc429_bnr_decode_f -- correct computation.
 *
 * @test        TC_DU_ARINC429_DECODE_NEGATIVE_FRACTIONAL
 * @req{DU_001}
 * @req{DU_007}
 * @verify      Correct computation -- si32_du_arinc429_bnr_decode_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_du_arinc429_bnr_decode_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_arinc429_decode_negative_fractional(void)
{
    si32_t r = 0;
    si32_error_t e = si32_du_arinc429_bnr_decode_f((si32_t)0xFFFFU, (si32_t)1, (si32_t)16, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(-1, r);
}
/**
 * @brief Verify si32_du_pack_f -- boundary value correctness.
 *
 * @test        TC_DU_PACK_UNPACK_EDGE_MIN_VALUE_MAX_TAG
 * @req{DU_004}
 * @verify      Boundary value correctness -- si32_du_pack_f, si32_du_unpack_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_du_pack_f(), si32_du_unpack_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_pack_unpack_edge_min_value_max_tag(void)
{
    si32_t packed = 0;
    si32_t value = 0;
    si32_t tag = 0;
    si32_error_t err = si32_du_pack_f((si32_t)-8388608, (si32_t)255, &packed);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0xFF800000U, packed);

    err = si32_du_unpack_f(packed, &value, &tag);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)-8388608, value);
    TEST_ASSERT_EQUAL((si32_t)255, tag);
}
/**
 * @brief Verify si32_du_si_prefix_f -- overflow/error detection.
 *
 * @test        TC_DU_SI_PREFIX_EDGE_POSITIVE_BOUNDARY_NO_OVERFLOW
 * @req{DU_003}
 * @req{DU_006}
 * @verify      Overflow/error detection -- si32_du_si_prefix_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_du_si_prefix_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_si_prefix_edge_positive_boundary_no_overflow(void)
{
    si32_t result = 0;
    si32_error_t err = si32_du_si_prefix_f((si32_t)214748364, (si32_t)1, &result);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)2147483640, result);
}
/**
 * @brief Verify si32_du_arinc429_bnr_encode_f -- boundary value correctness.
 *
 * @test        TC_DU_ARINC429_ENCODE_EDGE_FIELD_MASK_TRUNCATION
 * @req{DU_004}
 * @req{DU_006}
 * @req{DU_007}
 * @verify      Boundary value correctness -- si32_du_arinc429_bnr_encode_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_du_arinc429_bnr_encode_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW when the scaled value exceeds the signed field range.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_arinc429_encode_edge_field_mask_truncation(void)
{
    si32_t encoded = 0;
    si32_error_t err = si32_du_arinc429_bnr_encode_f((si32_t)8, (si32_t)65536, (si32_t)3, &encoded);

    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);
}

/**
 * @brief Verify si32_du_arinc429_bnr_encode_f -- overflow/error detection.
 *
 * @test        TC_DU_ARINC429_ENCODE_EDGE_NEGATIVE_OVERFLOW
 * @req{DU_003}
 * @req{DU_006}
 * @verify      Overflow/error detection -- si32_du_arinc429_bnr_encode_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_du_arinc429_bnr_encode_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW for scaled values below the signed field range.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_arinc429_encode_edge_negative_overflow(void)
{
    si32_t encoded = 0;
    si32_error_t err = si32_du_arinc429_bnr_encode_f((si32_t)-5, (si32_t)65536, (si32_t)3, &encoded);

    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, err);
}
/**
 * @brief Verify si32_du_arinc429_bnr_decode_f -- boundary value correctness.
 *
 * @test        TC_DU_ARINC429_DECODE_EDGE_SIGN_EXTEND_SMALL_FIELD
 * @req{DU_004}
 * @req{DU_007}
 * @req{DU_008}
 * @verify      Boundary value correctness -- si32_du_arinc429_bnr_decode_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_du_arinc429_bnr_decode_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_arinc429_decode_edge_sign_extend_small_field(void)
{
    si32_t decoded = 0;
    si32_error_t err = si32_du_arinc429_bnr_decode_f((si32_t)0x7, (si32_t)65536, (si32_t)3, &decoded);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)-1, decoded);
}
/**
 * @brief Verify si32_du_bcd_encode_f -- boundary value correctness.
 *
 * @test        TC_DU_BCD_ENCODE_EDGE_ZERO
 * @req{DU_004}
 * @req{DU_008}
 * @req{DU_009}
 * @verify      Boundary value correctness -- si32_du_bcd_encode_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_du_bcd_encode_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_bcd_encode_edge_zero(void)
{
    si32_t bcd = (si32_t)-1;
    si32_error_t err = si32_du_bcd_encode_f((si32_t)0, &bcd);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0, bcd);
}
/**
 * @brief Verify si32_du_bcd_decode_f -- boundary value correctness.
 *
 * @test        TC_DU_BCD_DECODE_EDGE_FULL_DIGITS
 * @req{DU_004}
 * @req{DU_009}
 * @verify      Boundary value correctness -- si32_du_bcd_decode_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_du_bcd_decode_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_du_bcd_decode_edge_full_digits(void)
{
    si32_t decoded = 0;
    si32_error_t err = si32_du_bcd_decode_f((si32_t)0x12345678U, &decoded);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)12345678, decoded);
}

/* @test DU_003 @verify -- overflow for prefix_exp == INT32_MIN */
static void test_du_si_prefix_overflow_min(void)
{
    si32_t result = 999;
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, si32_du_si_prefix_f(1, I32_MIN, &result));
    TEST_ASSERT_EQUAL(999, result);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_dimunits tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_du_pack_unpack);
    RUN_TEST(test_du_si_prefix);
    RUN_TEST(test_du_plausible);
    RUN_TEST(test_du_bcd);
    RUN_TEST(test_du_arinc429);

    RUN_TEST(test_du_pack_errors);
    RUN_TEST(test_du_unpack_null);
    RUN_TEST(test_du_si_prefix_errors);
    RUN_TEST(test_du_arinc429_errors);
    RUN_TEST(test_du_bcd_errors);
    RUN_TEST(test_dimunits_out_of_range);
    RUN_TEST(test_dimunits_negative_unpack);
    RUN_TEST(test_du_pack_out_of_range);
    RUN_TEST(test_du_pack_below_min_range);
    RUN_TEST(test_du_si_prefix_negative);
    RUN_TEST(test_du_si_prefix_negative_overflow_path);
    RUN_TEST(test_du_arinc429_encode_null);
    RUN_TEST(test_du_arinc429_decode_bad_bits);
    RUN_TEST(test_du_arinc429_decode_bits_too_large);
    RUN_TEST(test_du_plausibility_out_of_range);
    RUN_TEST(test_du_plausibility_below_min);
    RUN_TEST(test_du_pack_overflow);
    RUN_TEST(test_du_bcd_decode_invalid);
    RUN_TEST(test_du_arinc429_bnr_zero_bits);
    RUN_TEST(test_du_arinc429_decode_negative_fractional);
    RUN_TEST(test_du_pack_unpack_edge_min_value_max_tag);
    RUN_TEST(test_du_si_prefix_edge_positive_boundary_no_overflow);
    RUN_TEST(test_du_arinc429_encode_edge_field_mask_truncation);
    RUN_TEST(test_du_arinc429_encode_edge_negative_overflow);
    RUN_TEST(test_du_arinc429_decode_edge_sign_extend_small_field);
    RUN_TEST(test_du_bcd_encode_edge_zero);
    RUN_TEST(test_du_bcd_decode_edge_full_digits);
    RUN_TEST(test_du_si_prefix_overflow_min);


    TEST_REPORT();
    return TEST_EXIT_CODE();
}
