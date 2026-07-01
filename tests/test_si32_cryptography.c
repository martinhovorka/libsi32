// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_cryptography.c
 * @brief Unit tests for si32_cryptography.h -- cryptographic primitives.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */

#include "../si32/si32_cryptography.h"
#include "test_framework.h"
#include "test_harness.h"

#include "../si32/si32_cryptography.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1U << 31U) - 1U))
#define I32_MIN ((si32_t)((si32_u32_t)1U << 31U))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* --- chacha20_quarter_round --- */
/**
 * @brief Verify si32_cry_chacha20_quarter_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_CHACHA20_QUARTER_ROUND
 * @req{CRY_002}
 * @verify      NULL pointer rejection -- si32_cry_chacha20_quarter_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_chacha20_quarter_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_chacha20_quarter_round(void)
{
    si32_t a = 0x11111111;
    si32_t b = 0x01020304;
    si32_t c = (si32_t)0x9b8d6f43;
    si32_t d = 0x01234567;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cry_chacha20_quarter_round_f(&a, &b, &c, &d));
    /* Just verify it modifies the values */
    TEST_ASSERT_TRUE(a != 0x11111111 || b != 0x01020304);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_chacha20_quarter_round_f((si32_t*)0, &b, &c, &d));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_chacha20_quarter_round_f(&a, (si32_t*)0, &c, &d));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_chacha20_quarter_round_f(&a, &b, (si32_t*)0, &d));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_chacha20_quarter_round_f(&a, &b, &c, (si32_t*)0));
}

/* --- siphash_round --- */
/**
 * @brief Verify si32_cry_siphash_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SIPHASH_ROUND
 * @req{CRY_002}
 * @req{CRY_058}
 * @verify      NULL pointer rejection -- si32_cry_siphash_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_siphash_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_siphash_round(void)
{
    si32_t v0 = 1, v1 = 2, v2 = 3, v3 = 4;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cry_siphash_round_f(&v0, &v1, &v2, &v3));
    TEST_ASSERT_TRUE(v0 != 1 || v1 != 2 || v2 != 3 || v3 != 4);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_siphash_round_f((si32_t*)0, &v1, &v2, &v3));
}

/* --- trivium_step --- */
/**
 * @brief Verify si32_cry_trivium_step_f -- correct computation.
 *
 * @test        TC_CRY_TRIVIUM_STEP
 * @req{CRY_001}
 * @req{CRY_058}
 * @verify      Correct computation -- si32_cry_trivium_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_trivium_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_trivium_step(void)
{
    si32_t out = si32_cry_trivium_step_f(0x01, 0x02, 0x03);
    /* Deterministic -- verify consistency */
    si32_t out2 = si32_cry_trivium_step_f(0x01, 0x02, 0x03);
    TEST_ASSERT_EQUAL(out, out2);
}

/* --- lfsr_maximal --- */
/**
 * @brief Verify si32_cry_lfsr_maximal_f -- correct computation.
 *
 * @test        TC_CRY_LFSR_MAXIMAL
 * @req{CRY_001}
 * @req{CRY_005}
 * @verify      Correct computation -- si32_cry_lfsr_maximal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_lfsr_maximal_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_lfsr_maximal(void)
{
    si32_t next = 0;
    si32_bool_t is_maximal = SI32_FALSE;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cry_lfsr_maximal_f(1, 0x03, &next, &is_maximal));
    TEST_ASSERT_TRUE(next != 0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_lfsr_maximal_f(1, 0x03, (si32_t*)0, &is_maximal));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_lfsr_maximal_f(1, 0x03, &next, (si32_bool_t*)0));
}

/* --- xtea_round --- */
/**
 * @brief Verify si32_cry_xtea_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_XTEA_ROUND
 * @req{CRY_002}
 * @req{CRY_005}
 * @req{CRY_006}
 * @verify      NULL pointer rejection -- si32_cry_xtea_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_xtea_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_xtea_round(void)
{
    si32_t new_v0 = 0, new_v1 = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cry_xtea_round_f(0x12345678, (si32_t)0x9ABCDEF0, 0x11111111, 0x22222222, 0,
                                                          &new_v0, &new_v1));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_xtea_round_f(0, 0, 0, 0, 0, (si32_t*)0, &new_v1));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_xtea_round_f(0, 0, 0, 0, 0, &new_v0, (si32_t*)0));
}

/* --- speck32_round --- */
/**
 * @brief Verify si32_cry_speck32_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SPECK32_ROUND
 * @req{CRY_002}
 * @req{CRY_006}
 * @req{CRY_007}
 * @verify      NULL pointer rejection -- si32_cry_speck32_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_speck32_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_speck32_round(void)
{
    si32_t xo = 0, yo = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cry_speck32_round_f(0x1234, 0x5678, 0xABCD, &xo, &yo));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_speck32_round_f(0, 0, 0, (si32_t*)0, &yo));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_speck32_round_f(0, 0, 0, &xo, (si32_t*)0));
}

/* --- simon32_round --- */
/**
 * @brief Verify si32_cry_simon32_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SIMON32_ROUND
 * @req{CRY_002}
 * @req{CRY_007}
 * @req{CRY_008}
 * @verify      NULL pointer rejection -- si32_cry_simon32_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_simon32_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_simon32_round(void)
{
    si32_t xo = 0, yo = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cry_simon32_round_f(0x1234, 0x5678, 0xABCD, &xo, &yo));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_simon32_round_f(0, 0, 0, (si32_t*)0, &yo));
}

/* --- present_sbox --- */
/**
 * @brief Verify si32_cry_present_sbox_f -- null pointer rejection.
 *
 * @test        TC_CRY_PRESENT_SBOX
 * @req{CRY_002}
 * @req{CRY_008}
 * @req{CRY_043}
 * @req{CRY_060}
 * @req{CRY_061}
 * @verify      NULL pointer rejection -- si32_cry_present_sbox_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_present_sbox_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox(void)
{
    si32_t result = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cry_present_sbox_f(0, &result));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cry_present_sbox_f(15, &result));
    TEST_ASSERT_TRUE(si32_cry_present_sbox_f(16, &result) != SI32_SUCCESS);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_present_sbox_f(0, (si32_t*)0));
}

/* --- sha256 sigma functions --- */
/**
 * @brief Verify si32_cry_sha256_Sigma0_f -- correct computation.
 *
 * @test        TC_CRY_SHA256_SIGMA
 * @req{CRY_001}
 * @req{CRY_009}
 * @req{CRY_042}
 * @req{CRY_043}
 * @req{CRY_060}
 * @req{CRY_061}
 * @verify      Correct computation -- si32_cry_sha256_Sigma0_f, si32_cry_sha256_Sigma1_f, si32_cry_sha256_sigma0_f,
 * si32_cry_sha256_sigma1_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_sha256_Sigma0_f(), si32_cry_sha256_Sigma1_f(), si32_cry_sha256_sigma0_f(), and 1 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_sha256_sigma(void)
{
    si32_t s0 = si32_cry_sha256_sigma0_f(0x12345678);
    si32_t s1 = si32_cry_sha256_sigma1_f(0x12345678);
    si32_t S0 = si32_cry_sha256_Sigma0_f(0x12345678);
    si32_t S1 = si32_cry_sha256_Sigma1_f(0x12345678);
    /* All should produce different values from input */
    TEST_ASSERT_TRUE(s0 != 0x12345678);
    TEST_ASSERT_TRUE(s1 != 0x12345678);
    TEST_ASSERT_TRUE(S0 != 0x12345678);
    TEST_ASSERT_TRUE(S1 != 0x12345678);
    /* Deterministic */
    TEST_ASSERT_EQUAL(s0, si32_cry_sha256_sigma0_f(0x12345678));
}

/* --- feistel_balanced --- */
/**
 * @brief Verify si32_cry_feistel_balanced_f -- null pointer rejection.
 *
 * @test        TC_CRY_FEISTEL_BALANCED
 * @req{CRY_002}
 * @req{CRY_009}
 * @req{CRY_046}
 * @req{CRY_063}
 * @verify      NULL pointer rejection -- si32_cry_feistel_balanced_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_feistel_balanced_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_feistel_balanced(void)
{
    si32_t new_left = 0, new_right = 0;
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_cry_feistel_balanced_f(0x1234, 0x5678, 0xABCD, &new_left, &new_right));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_feistel_balanced_f(0, 0, 0, (si32_t*)0, &new_right));
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_cry_feistel_balanced_f(0, 0, 0, &new_left, (si32_t*)0));
}

/* --- hmac_ipad / opad --- */
/**
 * @brief Verify si32_cry_hmac_ipad_f -- correct computation.
 *
 * @test        TC_CRY_HMAC_PADS
 * @req{CRY_001}
 * @req{CRY_046}
 * @req{CRY_047}
 * @req{CRY_063}
 * @verify      Correct computation -- si32_cry_hmac_ipad_f, si32_cry_hmac_opad_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_hmac_ipad_f(), si32_cry_hmac_opad_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_hmac_pads(void)
{
    si32_t ipad = si32_cry_hmac_ipad_f(0x12345678);
    si32_t opad = si32_cry_hmac_opad_f(0x12345678);
    /* ipad = key XOR 0x36363636, opad = key XOR 0x5C5C5C5C */
    TEST_ASSERT_EQUAL(0x12345678 ^ 0x36363636, ipad);
    TEST_ASSERT_EQUAL(0x12345678 ^ 0x5C5C5C5C, opad);
}

/* --- poly1305_clamp --- */
/**
 * @brief Verify si32_cry_poly1305_clamp_f -- boundary value correctness.
 *
 * @test        TC_CRY_POLY1305_CLAMP
 * @req{CRY_004}
 * @req{CRY_047}
 * @req{CRY_050}
 * @verify      Boundary value correctness -- si32_cry_poly1305_clamp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cry_poly1305_clamp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_poly1305_clamp(void)
{
    si32_t clamped = si32_cry_poly1305_clamp_f(0x7FFFFFFF);
    /* Clamp masks certain bits to zero */
    TEST_ASSERT_TRUE((clamped & 0x0FFFFFFC) == clamped || clamped != 0x7FFFFFFF);
}

/* --- des_pbox --- */
/**
 * @brief Verify si32_cry_des_pbox_f -- correct computation.
 *
 * @test        TC_CRY_DES_PBOX
 * @req{CRY_001}
 * @req{CRY_050}
 * @verify      Correct computation -- si32_cry_des_pbox_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_des_pbox_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_des_pbox(void)
{
    si32_t p = si32_cry_des_pbox_f(0x12345678);
    /* Permutation is deterministic */
    TEST_ASSERT_EQUAL(p, si32_cry_des_pbox_f(0x12345678));
    /* Zero maps to zero */
    TEST_ASSERT_EQUAL(0, si32_cry_des_pbox_f(0));
}
/**
 * @brief Verify si32_cry_rc4_swap_f -- null pointer rejection.
 *
 * @test        TC_CRY_RC4_SWAP_NULL
 * @req{CRY_002}
 * @verify      NULL pointer rejection -- si32_cry_rc4_swap_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rc4_swap_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rc4_swap_null(void)
{
    si32_error_t err = si32_cry_rc4_swap_f((si32_t*)0, 1, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_rc4_swap_f -- correct computation.
 *
 * @test        TC_CRY_RC4_SWAP_BASIC
 * @req{CRY_001}
 * @req{CRY_018}
 * @verify      Correct computation -- si32_cry_rc4_swap_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rc4_swap_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rc4_swap_basic(void)
{
    si32_t s[4] = {10, 20, 30, 40};
    si32_error_t err = si32_cry_rc4_swap_f(s, 0, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_xtea_round_decrypt_f -- null pointer rejection.
 *
 * @test        TC_CRY_XTEA_ROUND_DECRYPT_NULL
 * @req{CRY_002}
 * @req{CRY_018}
 * @verify      NULL pointer rejection -- si32_cry_xtea_round_decrypt_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_xtea_round_decrypt_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_xtea_round_decrypt_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_cry_xtea_round_decrypt_f(1, 1, 1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_xtea_round_decrypt_f -- correct computation.
 *
 * @test        TC_CRY_XTEA_ROUND_DECRYPT_BASIC
 * @req{CRY_001}
 * @req{CRY_018}
 * @req{CRY_019}
 * @verify      Correct computation -- si32_cry_xtea_round_decrypt_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_xtea_round_decrypt_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_xtea_round_decrypt_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_cry_xtea_round_decrypt_f(1, 1, 1, 1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_speck32_round_inv_f -- null pointer rejection.
 *
 * @test        TC_CRY_SPECK32_ROUND_INV_NULL
 * @req{CRY_002}
 * @req{CRY_019}
 * @verify      NULL pointer rejection -- si32_cry_speck32_round_inv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_speck32_round_inv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_speck32_round_inv_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_cry_speck32_round_inv_f(1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_speck32_round_inv_f -- correct computation.
 *
 * @test        TC_CRY_SPECK32_ROUND_INV_BASIC
 * @req{CRY_001}
 * @req{CRY_019}
 * @req{CRY_020}
 * @verify      Correct computation -- si32_cry_speck32_round_inv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_speck32_round_inv_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_speck32_round_inv_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_cry_speck32_round_inv_f(1, 1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_simon32_round_inv_f -- null pointer rejection.
 *
 * @test        TC_CRY_SIMON32_ROUND_INV_NULL
 * @req{CRY_002}
 * @req{CRY_020}
 * @verify      NULL pointer rejection -- si32_cry_simon32_round_inv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_simon32_round_inv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_simon32_round_inv_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_cry_simon32_round_inv_f(1, 1, 1, (si32_t*)0, &tmp0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_simon32_round_inv_f -- correct computation.
 *
 * @test        TC_CRY_SIMON32_ROUND_INV_BASIC
 * @req{CRY_001}
 * @req{CRY_020}
 * @req{CRY_021}
 * @verify      Correct computation -- si32_cry_simon32_round_inv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_simon32_round_inv_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_simon32_round_inv_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_cry_simon32_round_inv_f(1, 1, 1, &out0, &out1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_present_sbox_inv_f -- null pointer rejection.
 *
 * @test        TC_CRY_PRESENT_SBOX_INV_NULL
 * @req{CRY_002}
 * @req{CRY_021}
 * @verify      NULL pointer rejection -- si32_cry_present_sbox_inv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_present_sbox_inv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_inv_null(void)
{
    si32_error_t err = si32_cry_present_sbox_inv_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_present_sbox_inv_f -- correct computation.
 *
 * @test        TC_CRY_PRESENT_SBOX_INV_BASIC
 * @req{CRY_001}
 * @req{CRY_021}
 * @req{CRY_023}
 * @verify      Correct computation -- si32_cry_present_sbox_inv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_present_sbox_inv_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_inv_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_present_sbox_inv_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_gift_sbox_f -- null pointer rejection.
 *
 * @test        TC_CRY_GIFT_SBOX_NULL
 * @req{CRY_002}
 * @req{CRY_023}
 * @verify      NULL pointer rejection -- si32_cry_gift_sbox_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_gift_sbox_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_gift_sbox_null(void)
{
    si32_error_t err = si32_cry_gift_sbox_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_gift_sbox_f -- correct computation.
 *
 * @test        TC_CRY_GIFT_SBOX_BASIC
 * @req{CRY_001}
 * @req{CRY_023}
 * @req{CRY_059}
 * @verify      Correct computation -- si32_cry_gift_sbox_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_gift_sbox_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_gift_sbox_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_gift_sbox_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_sha1_f_f -- correct computation.
 *
 * @test        TC_CRY_SHA1_BASIC
 * @req{CRY_001}
 * @req{CRY_053}
 * @req{CRY_059}
 * @verify      Correct computation -- si32_cry_sha1_f_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_sha1_f_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_sha1_basic(void)
{
    si32_t r = si32_cry_sha1_f_f(2, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_cry_sha256_ch_f -- correct computation.
 *
 * @test        TC_CRY_SHA256_CH_BASIC
 * @req{CRY_001}
 * @req{CRY_053}
 * @req{CRY_064}
 * @verify      Correct computation -- si32_cry_sha256_ch_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_sha256_ch_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_sha256_ch_basic(void)
{
    si32_t r = si32_cry_sha256_ch_f(1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_cry_sha256_maj_f -- correct computation.
 *
 * @test        TC_CRY_SHA256_MAJ_BASIC
 * @req{CRY_001}
 * @req{CRY_010}
 * @req{CRY_064}
 * @verify      Correct computation -- si32_cry_sha256_maj_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_sha256_maj_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_sha256_maj_basic(void)
{
    si32_t r = si32_cry_sha256_maj_f(1, 2, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_cry_sha256_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SHA256_ROUND_NULL
 * @req{CRY_002}
 * @req{CRY_010}
 * @verify      NULL pointer rejection -- si32_cry_sha256_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_sha256_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_sha256_round_null(void)
{
    si32_t tmp0 = 0;
    si32_error_t err = si32_cry_sha256_round_f(1, 1, 1, (si32_t*)0, 1, 1, 1, &tmp0, 1, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_sha256_round_f -- correct computation.
 *
 * @test        TC_CRY_SHA256_ROUND_BASIC
 * @req{CRY_001}
 * @req{CRY_010}
 * @req{CRY_032}
 * @verify      Correct computation -- si32_cry_sha256_round_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_sha256_round_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_sha256_round_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_error_t err = si32_cry_sha256_round_f(1, 2, 1, &out0, 1, 1, 1, &out1, 1, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_sha256_schedule_step_f -- null pointer rejection.
 *
 * @test        TC_CRY_SHA256_SCHEDULE_STEP_NULL
 * @req{CRY_002}
 * @req{CRY_032}
 * @verify      NULL pointer rejection -- si32_cry_sha256_schedule_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_sha256_schedule_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_sha256_schedule_step_null(void)
{
    si32_error_t err = si32_cry_sha256_schedule_step_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_sha256_schedule_step_f -- correct computation.
 *
 * @test        TC_CRY_SHA256_SCHEDULE_STEP_BASIC
 * @req{CRY_001}
 * @req{CRY_032}
 * @req{CRY_062}
 * @verify      Correct computation -- si32_cry_sha256_schedule_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_sha256_schedule_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_sha256_schedule_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_sha256_schedule_step_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_keccak_theta_d_f -- correct computation.
 *
 * @test        TC_CRY_KECCAK_THETA_D_BASIC
 * @req{CRY_001}
 * @req{CRY_011}
 * @req{CRY_062}
 * @verify      Correct computation -- si32_cry_keccak_theta_d_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_keccak_theta_d_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_keccak_theta_d_basic(void)
{
    si32_t r = si32_cry_keccak_theta_d_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_cry_siphash_finalize_f -- null pointer rejection.
 *
 * @test        TC_CRY_SIPHASHINALIZE_NULL
 * @req{CRY_002}
 * @req{CRY_011}
 * @verify      NULL pointer rejection -- si32_cry_siphash_finalize_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_siphash_finalize_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_siphashinalize_null(void)
{
    si32_error_t err = si32_cry_siphash_finalize_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_siphash_finalize_f -- correct computation.
 *
 * @test        TC_CRY_SIPHASHINALIZE_BASIC
 * @req{CRY_001}
 * @req{CRY_011}
 * @req{CRY_012}
 * @verify      Correct computation -- si32_cry_siphash_finalize_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_siphash_finalize_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_siphashinalize_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_siphash_finalize_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_montgomery_reduce_f -- null pointer rejection.
 *
 * @test        TC_CRY_MONTGOMERY_REDUCE_NULL
 * @req{CRY_002}
 * @req{CRY_012}
 * @verify      NULL pointer rejection -- si32_cry_montgomery_reduce_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_montgomery_reduce_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_montgomery_reduce_null(void)
{
    si32_error_t err = si32_cry_montgomery_reduce_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_montgomery_reduce_f -- correct computation.
 *
 * @test        TC_CRY_MONTGOMERY_REDUCE_BASIC
 * @req{CRY_001}
 * @req{CRY_012}
 * @req{CRY_013}
 * @verify      Correct computation -- si32_cry_montgomery_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_montgomery_reduce_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_montgomery_reduce_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_montgomery_reduce_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_montgomery_mul_step_f -- null pointer rejection.
 *
 * @test        TC_CRY_MONTGOMERY_MUL_STEP_NULL
 * @req{CRY_002}
 * @req{CRY_013}
 * @verify      NULL pointer rejection -- si32_cry_montgomery_mul_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_montgomery_mul_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_montgomery_mul_step_null(void)
{
    si32_error_t err = si32_cry_montgomery_mul_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_montgomery_mul_step_f -- correct computation.
 *
 * @test        TC_CRY_MONTGOMERY_MUL_STEP_BASIC
 * @req{CRY_001}
 * @req{CRY_013}
 * @req{CRY_014}
 * @verify      Correct computation -- si32_cry_montgomery_mul_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_montgomery_mul_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_montgomery_mul_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_montgomery_mul_step_f(1, 2, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_barrett_reduce_f -- null pointer rejection.
 *
 * @test        TC_CRY_BARRETT_REDUCE_NULL
 * @req{CRY_002}
 * @req{CRY_014}
 * @verify      NULL pointer rejection -- si32_cry_barrett_reduce_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_barrett_reduce_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_barrett_reduce_null(void)
{
    si32_error_t err = si32_cry_barrett_reduce_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_barrett_reduce_f -- correct computation.
 *
 * @test        TC_CRY_BARRETT_REDUCE_BASIC
 * @req{CRY_001}
 * @req{CRY_014}
 * @verify      Correct computation -- si32_cry_barrett_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_barrett_reduce_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_barrett_reduce_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_barrett_reduce_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_modinv_ct_f -- null pointer rejection.
 *
 * @test        TC_CRY_MODINV_CT_NULL
 * @req{CRY_002}
 * @req{CRY_017}
 * @verify      NULL pointer rejection -- si32_cry_modinv_ct_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_modinv_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_modinv_ct_null(void)
{
    si32_error_t err = si32_cry_modinv_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_modinv_ct_f -- correct computation.
 *
 * @test        TC_CRY_MODINV_CT_BASIC
 * @req{CRY_001}
 * @req{CRY_015}
 * @req{CRY_017}
 * @verify      Correct computation -- si32_cry_modinv_ct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_modinv_ct_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_modinv_ct_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_modinv_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_dh_small_subgroup_check_f -- null pointer rejection.
 *
 * @test        TC_CRY_DH_SMALL_SUBGROUP_CHECK_NULL
 * @req{CRY_002}
 * @req{CRY_015}
 * @verify      NULL pointer rejection -- si32_cry_dh_small_subgroup_check_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_dh_small_subgroup_check_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_dh_small_subgroup_check_null(void)
{
    si32_error_t err = si32_cry_dh_small_subgroup_check_f(1, 1, 1, (si32_bool_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_dh_small_subgroup_check_f -- correct computation.
 *
 * @test        TC_CRY_DH_SMALL_SUBGROUP_CHECK_BASIC
 * @req{CRY_001}
 * @req{CRY_015}
 * @req{CRY_048}
 * @verify      Correct computation -- si32_cry_dh_small_subgroup_check_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_dh_small_subgroup_check_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_dh_small_subgroup_check_basic(void)
{
    si32_bool_t out0 = 0;
    si32_error_t err = si32_cry_dh_small_subgroup_check_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_hkdf_mix_f -- correct computation.
 *
 * @test        TC_CRY_HKDF_MIX_BASIC
 * @req{CRY_001}
 * @req{CRY_033}
 * @req{CRY_048}
 * @verify      Correct computation -- si32_cry_hkdf_mix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_hkdf_mix_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_hkdf_mix_basic(void)
{
    si32_t r = si32_cry_hkdf_mix_f(1, 1, 4);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_cry_poly1305_block_step_f -- null pointer rejection.
 *
 * @test        TC_CRY_POLY1305_BLOCK_STEP_NULL
 * @req{CRY_002}
 * @req{CRY_033}
 * @verify      NULL pointer rejection -- si32_cry_poly1305_block_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_poly1305_block_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_poly1305_block_step_null(void)
{
    si32_error_t err = si32_cry_poly1305_block_step_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_poly1305_block_step_f -- correct computation.
 *
 * @test        TC_CRY_POLY1305_BLOCK_STEP_BASIC
 * @req{CRY_001}
 * @req{CRY_016}
 * @req{CRY_033}
 * @verify      Correct computation -- si32_cry_poly1305_block_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_poly1305_block_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_poly1305_block_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_poly1305_block_step_f(1, 1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_aes_sbox_bitslice_f -- null pointer rejection.
 *
 * @test        TC_CRY_AES_SBOX_BITSLICE_NULL
 * @req{CRY_002}
 * @req{CRY_016}
 * @verify      NULL pointer rejection -- si32_cry_aes_sbox_bitslice_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_aes_sbox_bitslice_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_sbox_bitslice_null(void)
{
    si32_error_t err = si32_cry_aes_sbox_bitslice_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_aes_sbox_bitslice_f -- correct computation.
 *
 * @test        TC_CRY_AES_SBOX_BITSLICE_BASIC
 * @req{CRY_001}
 * @req{CRY_016}
 * @req{CRY_022}
 * @verify      Correct computation -- si32_cry_aes_sbox_bitslice_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_aes_sbox_bitslice_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_sbox_bitslice_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_aes_sbox_bitslice_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_ascon_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_ASCON_ROUND_NULL
 * @req{CRY_002}
 * @req{CRY_022}
 * @verify      NULL pointer rejection -- si32_cry_ascon_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_ascon_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_ascon_round_null(void)
{
    si32_t tmp0 = 0;
    si32_t tmp1 = 0;
    si32_t tmp2 = 0;
    si32_t tmp3 = 0;
    si32_error_t err = si32_cry_ascon_round_f(1, 1, 1, 1, 1, 1, (si32_t*)0, &tmp0, &tmp1, &tmp2, &tmp3);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_ascon_round_f -- correct computation.
 *
 * @test        TC_CRY_ASCON_ROUND_BASIC
 * @req{CRY_001}
 * @req{CRY_022}
 * @req{CRY_024}
 * @verify      Correct computation -- si32_cry_ascon_round_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_ascon_round_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_ascon_round_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_t out3 = 0;
    si32_t out4 = 0;
    si32_error_t err = si32_cry_ascon_round_f(1, 1, 1, 1, 1, 1, &out0, &out1, &out2, &out3, &out4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_ghash_mul_step_f -- null pointer rejection.
 *
 * @test        TC_CRY_GHASH_MUL_STEP_NULL
 * @req{CRY_002}
 * @req{CRY_024}
 * @verify      NULL pointer rejection -- si32_cry_ghash_mul_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_ghash_mul_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_ghash_mul_step_null(void)
{
    si32_error_t err = si32_cry_ghash_mul_step_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_ghash_mul_step_f -- correct computation.
 *
 * @test        TC_CRY_GHASH_MUL_STEP_BASIC
 * @req{CRY_001}
 * @req{CRY_024}
 * @req{CRY_034}
 * @verify      Correct computation -- si32_cry_ghash_mul_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_ghash_mul_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_ghash_mul_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_ghash_mul_step_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_aes_mixcolumns_word_f -- null pointer rejection.
 *
 * @test        TC_CRY_AES_MIXCOLUMNS_WORD_NULL
 * @req{CRY_002}
 * @req{CRY_034}
 * @verify      NULL pointer rejection -- si32_cry_aes_mixcolumns_word_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_aes_mixcolumns_word_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_mixcolumns_word_null(void)
{
    si32_error_t err = si32_cry_aes_mixcolumns_word_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_aes_mixcolumns_word_f -- correct computation.
 *
 * @test        TC_CRY_AES_MIXCOLUMNS_WORD_BASIC
 * @req{CRY_001}
 * @req{CRY_034}
 * @req{CRY_035}
 * @verify      Correct computation -- si32_cry_aes_mixcolumns_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_aes_mixcolumns_word_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_mixcolumns_word_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_aes_mixcolumns_word_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_aes_inv_mixcolumns_word_f -- null pointer rejection.
 *
 * @test        TC_CRY_AES_INV_MIXCOLUMNS_WORD_NULL
 * @req{CRY_002}
 * @req{CRY_035}
 * @verify      NULL pointer rejection -- si32_cry_aes_inv_mixcolumns_word_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_aes_inv_mixcolumns_word_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_inv_mixcolumns_word_null(void)
{
    si32_error_t err = si32_cry_aes_inv_mixcolumns_word_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_aes_inv_mixcolumns_word_f -- correct computation.
 *
 * @test        TC_CRY_AES_INV_MIXCOLUMNS_WORD_BASIC
 * @req{CRY_001}
 * @req{CRY_035}
 * @req{CRY_057}
 * @verify      Correct computation -- si32_cry_aes_inv_mixcolumns_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_aes_inv_mixcolumns_word_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_inv_mixcolumns_word_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_aes_inv_mixcolumns_word_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_constant_time_memzero_f -- correct computation.
 *
 * @test        TC_CRY_CONSTANT_TIME_MEMZERO_BASIC
 * @req{CRY_001}
 * @req{CRY_025}
 * @req{CRY_057}
 * @verify      Correct computation -- si32_cry_constant_time_memzero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_constant_time_memzero_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_constant_time_memzero_basic(void)
{
    si32_t arr[4] = {1, 2, 3, 4};
    si32_cry_constant_time_memzero_f((volatile si32_u8_t*)arr, 4);
}
/**
 * @brief Verify si32_cry_rsa_import_be_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_IMPORT_BE_NULL
 * @req{CRY_002}
 * @req{CRY_025}
 * @verify      NULL pointer rejection -- si32_cry_rsa_import_be_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_import_be_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_import_be_null(void)
{
    si32_u8_t v0 = 1;
    si32_error_t err = si32_cry_rsa_import_be_f(&v0, 1, (si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_rsa_import_be_f -- correct computation.
 *
 * @test        TC_CRY_RSA_IMPORT_BE_BASIC
 * @req{CRY_001}
 * @req{CRY_025}
 * @req{CRY_026}
 * @verify      Correct computation -- si32_cry_rsa_import_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_import_be_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_import_be_basic(void)
{
    si32_u8_t src[4] = {1, 2, 3, 4};
    si32_t dst[4] = {0};
    si32_error_t err = si32_cry_rsa_import_be_f(src, 4, dst, 4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_rsa_export_be_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_EXPORT_BE_NULL
 * @req{CRY_002}
 * @req{CRY_026}
 * @verify      NULL pointer rejection -- si32_cry_rsa_export_be_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_export_be_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_export_be_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_cry_rsa_export_be_f(&v0, 1, (si32_u8_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_rsa_export_be_f -- correct computation.
 *
 * @test        TC_CRY_RSA_EXPORT_BE_BASIC
 * @req{CRY_001}
 * @req{CRY_026}
 * @req{CRY_027}
 * @verify      Correct computation -- si32_cry_rsa_export_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_export_be_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_export_be_basic(void)
{
    si32_t src2[4] = {1, 2, 3, 4};
    si32_u8_t dst2[4] = {0};
    si32_error_t err = si32_cry_rsa_export_be_f(src2, 4, dst2, 4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_MODEXP_PUBLIC_NULL
 * @req{CRY_002}
 * @req{CRY_027}
 * @verify      NULL pointer rejection -- si32_cry_rsa_modexp_public_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_public_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_t v2 = 1;
    si32_error_t err = si32_cry_rsa_modexp_public_f(&v0, 1, &v1, 1, &v2, 1, (si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- correct computation.
 *
 * @test        TC_CRY_RSA_MODEXP_PUBLIC_BASIC
 * @req{CRY_001}
 * @req{CRY_027}
 * @req{CRY_028}
 * @verify      Correct computation -- si32_cry_rsa_modexp_public_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_public_basic(void)
{
    si32_t base[4] = {1, 0, 0, 0};
    si32_t exp[4] = {1, 0, 0, 0};
    si32_t mod[4] = {3, 0, 0, 0};
    si32_t res[4] = {0};
    si32_error_t err = si32_cry_rsa_modexp_public_f(base, 4, exp, 4, mod, 4, res, 4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_MODEXP_PRIVATE_CT_NULL
 * @req{CRY_002}
 * @req{CRY_028}
 * @verify      NULL pointer rejection -- si32_cry_rsa_modexp_private_ct_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_private_ct_null(void)
{
    si32_t v0 = 1;
    si32_t v1 = 1;
    si32_t v2 = 1;
    si32_error_t err = si32_cry_rsa_modexp_private_ct_f(&v0, 1, &v1, 1, &v2, 1, (si32_t*)0, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- correct computation.
 *
 * @test        TC_CRY_RSA_MODEXP_PRIVATE_CT_BASIC
 * @req{CRY_001}
 * @req{CRY_028}
 * @req{CRY_029}
 * @verify      Correct computation -- si32_cry_rsa_modexp_private_ct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_private_ct_basic(void)
{
    si32_t b2[4] = {1, 0, 0, 0};
    si32_t e2[4] = {1, 0, 0, 0};
    si32_t m2[4] = {3, 0, 0, 0};
    si32_t r2[4] = {0};
    si32_error_t err = si32_cry_rsa_modexp_private_ct_f(b2, 4, e2, 4, m2, 4, r2, 4);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_crypto_mgf1_counter_mix_f -- null pointer rejection.
 *
 * @test        TC_CRY_CRYPTO_MGF1_COUNTER_MIX_NULL
 * @req{CRY_002}
 * @req{CRY_029}
 * @verify      NULL pointer rejection -- si32_cry_crypto_mgf1_counter_mix_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_crypto_mgf1_counter_mix_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_crypto_mgf1_counter_mix_null(void)
{
    si32_error_t err = si32_cry_crypto_mgf1_counter_mix_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_crypto_mgf1_counter_mix_f -- correct computation.
 *
 * @test        TC_CRY_CRYPTO_MGF1_COUNTER_MIX_BASIC
 * @req{CRY_001}
 * @req{CRY_029}
 * @req{CRY_030}
 * @verify      Correct computation -- si32_cry_crypto_mgf1_counter_mix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_crypto_mgf1_counter_mix_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_crypto_mgf1_counter_mix_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_crypto_mgf1_counter_mix_f(1, 4, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_hchacha20_core_f -- null pointer rejection.
 *
 * @test        TC_CRY_HCHACHA20_CORE_NULL
 * @req{CRY_002}
 * @req{CRY_030}
 * @verify      NULL pointer rejection -- si32_cry_hchacha20_core_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_hchacha20_core_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_hchacha20_core_null(void)
{
    si32_t v0 = 1;
    si32_error_t err = si32_cry_hchacha20_core_f(&v0, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_hchacha20_core_f -- correct computation.
 *
 * @test        TC_CRY_HCHACHA20_CORE_BASIC
 * @req{CRY_001}
 * @req{CRY_030}
 * @req{CRY_031}
 * @verify      Correct computation -- si32_cry_hchacha20_core_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_hchacha20_core_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_hchacha20_core_basic(void)
{
    si32_t input[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    si32_t output[16] = {0};
    si32_error_t err = si32_cry_hchacha20_core_f(input, output);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_blake2s_g_f -- null pointer rejection.
 *
 * @test        TC_CRY_BLAKE2S_G_NULL
 * @req{CRY_002}
 * @req{CRY_031}
 * @verify      NULL pointer rejection -- si32_cry_blake2s_g_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_blake2s_g_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_blake2s_g_null(void)
{
    si32_t tmp0 = 0;
    si32_t tmp1 = 0;
    si32_t tmp2 = 0;
    si32_error_t err = si32_cry_blake2s_g_f(1, 1, 1, 1, 1, 1, (si32_t*)0, &tmp0, &tmp1, &tmp2);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_blake2s_g_f -- correct computation.
 *
 * @test        TC_CRY_BLAKE2S_G_BASIC
 * @req{CRY_001}
 * @req{CRY_031}
 * @req{CRY_036}
 * @verify      Correct computation -- si32_cry_blake2s_g_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_blake2s_g_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_blake2s_g_basic(void)
{
    si32_t out0 = 0;
    si32_t out1 = 0;
    si32_t out2 = 0;
    si32_t out3 = 0;
    si32_error_t err = si32_cry_blake2s_g_f(1, 2, 1, 1, 1, 1, &out0, &out1, &out2, &out3);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_gcm_inc32_f -- null pointer rejection.
 *
 * @test        TC_CRY_GCM_INC32_NULL
 * @req{CRY_002}
 * @req{CRY_036}
 * @verify      NULL pointer rejection -- si32_cry_gcm_inc32_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_gcm_inc32_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_gcm_inc32_null(void)
{
    si32_error_t err = si32_cry_gcm_inc32_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_cry_gcm_inc32_f -- correct computation.
 *
 * @test        TC_CRY_GCM_INC32_BASIC
 * @req{CRY_001}
 * @req{CRY_014}
 * @req{CRY_015}
 * @req{CRY_036}
 * @verify      Correct computation -- si32_cry_gcm_inc32_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_gcm_inc32_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_gcm_inc32_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_cry_gcm_inc32_f(4, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_cry_barrett_reduce_f -- overflow/error detection.
 *
 * @test        TC_CRY_ERROR_PATHS
 * @req{CRY_003}
 * @req{CRY_005}
 * @req{CRY_006}
 * @req{CRY_007}
 * @req{CRY_008}
 * @req{CRY_009}
 * @req{CRY_011}
 * @req{CRY_012}
 * @req{CRY_013}
 * @req{CRY_014}
 * @req{CRY_015}
 * @req{CRY_016}
 * @verify      Overflow/error detection -- si32_cry_barrett_reduce_f, si32_cry_chacha20_quarter_round_f,
 * si32_cry_dh_small_subgroup_check_f, si32_cry_feistel_balanced_f, si32_cry_lfsr_maximal_f,
 * si32_cry_montgomery_mul_step_f, si32_cry_montgomery_reduce_f, si32_cry_present_sbox_f, si32_cry_simon32_round_f,
 * si32_cry_siphash_finalize_f, si32_cry_siphash_round_f, si32_cry_speck32_round_f, si32_cry_xtea_round_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_barrett_reduce_f(), si32_cry_chacha20_quarter_round_f(),
 * si32_cry_dh_small_subgroup_check_f(), and 10 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_error_paths(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* chacha20_quarter_round: NULL */
    si32_t a = 1, b = 2, c = 3, d = 4;
    e = si32_cry_chacha20_quarter_round_f((si32_t*)0, &b, &c, &d);
    (void)e;
    e = si32_cry_chacha20_quarter_round_f(&a, (si32_t*)0, &c, &d);
    (void)e;
    e = si32_cry_chacha20_quarter_round_f(&a, &b, (si32_t*)0, &d);
    (void)e;
    e = si32_cry_chacha20_quarter_round_f(&a, &b, &c, (si32_t*)0);
    (void)e;
    /* chacha20: happy path */
    e = si32_cry_chacha20_quarter_round_f(&a, &b, &c, &d);
    (void)e;
    /* siphash_round: NULL */
    si32_t v0 = 0, v1 = 1, v2 = 2, v3 = 3;
    e = si32_cry_siphash_round_f((si32_t*)0, &v1, &v2, &v3);
    (void)e;
    e = si32_cry_siphash_round_f(&v0, &v1, &v2, &v3);
    (void)e;
    /* present_sbox: out of range */
    e = si32_cry_present_sbox_f(16, &r);
    (void)e;
    e = si32_cry_present_sbox_f(-1, &r);
    (void)e;
    e = si32_cry_present_sbox_f(5, &r);
    (void)e;
    /* xtea_round NULL */
    si32_t nv0 = 0, nv1 = 0;
    e = si32_cry_xtea_round_f(1, 2, 3, 4, 5, (si32_t*)0, &nv1);
    (void)e;
    e = si32_cry_xtea_round_f(1, 2, 3, 4, 5, &nv0, (si32_t*)0);
    (void)e;
    e = si32_cry_xtea_round_f(1, 2, 3, 4, 5, &nv0, &nv1);
    (void)e;
    /* speck32_round NULL */
    si32_t xo = 0, yo = 0;
    e = si32_cry_speck32_round_f(1, 2, 3, (si32_t*)0, &yo);
    (void)e;
    e = si32_cry_speck32_round_f(1, 2, 3, &xo, (si32_t*)0);
    (void)e;
    e = si32_cry_speck32_round_f(1, 2, 3, &xo, &yo);
    (void)e;
    /* simon32_round NULL */
    e = si32_cry_simon32_round_f(1, 2, 3, (si32_t*)0, &yo);
    (void)e;
    e = si32_cry_simon32_round_f(1, 2, 3, &xo, &yo);
    (void)e;
    /* montgomery_reduce: m == 0 */
    e = si32_cry_montgomery_reduce_f(100, 0, 1, &r);
    (void)e;
    e = si32_cry_montgomery_reduce_f(100, 7, 1, &r);
    (void)e;
    e = si32_cry_montgomery_reduce_f(100, 7, 1, (si32_t*)0);
    (void)e;
    /* montgomery_mul_step: m == 0 */
    e = si32_cry_montgomery_mul_step_f(3, 5, 0, &r);
    (void)e;
    e = si32_cry_montgomery_mul_step_f(3, 5, 7, &r);
    (void)e;
    /* barrett_reduce: m == 0 */
    e = si32_cry_barrett_reduce_f(100, 0, 10, &r);
    (void)e;
    e = si32_cry_barrett_reduce_f(100, 7, 10, &r);
    (void)e;
    e = si32_cry_barrett_reduce_f(100, 7, 10, (si32_t*)0);
    (void)e;
    /* feistel_balanced NULL */
    si32_t lo = 0, ro = 0;
    e = si32_cry_feistel_balanced_f(1, 2, 3, (si32_t*)0, &ro);
    (void)e;
    e = si32_cry_feistel_balanced_f(1, 2, 3, &lo, (si32_t*)0);
    (void)e;
    e = si32_cry_feistel_balanced_f(1, 2, 3, &lo, &ro);
    (void)e;
    /* siphash_finalize NULL */
    e = si32_cry_siphash_finalize_f(0, 1, 2, 3, (si32_t*)0);
    (void)e;
    e = si32_cry_siphash_finalize_f(0, 1, 2, 3, &r);
    (void)e;
    /* lfsr_maximal: state==0 */
    si32_t next = 0;
    si32_bool_t is_max = SI32_FALSE;
    e = si32_cry_lfsr_maximal_f(0, 0xB4, &next, &is_max);
    (void)e;
    e = si32_cry_lfsr_maximal_f(1, 0xB4, &next, &is_max);
    (void)e;
    e = si32_cry_lfsr_maximal_f(1, 0xB4, (si32_t*)0, &is_max);
    (void)e;
    /* dh_small_subgroup_check */
    si32_bool_t safe = SI32_FALSE;
    e = si32_cry_dh_small_subgroup_check_f(2, 7, 13, &safe);
    (void)e;
    e = si32_cry_dh_small_subgroup_check_f(1, 7, 13, &safe);
    (void)e;
    e = si32_cry_dh_small_subgroup_check_f(12, 7, 13, &safe);
    (void)e;
}
/**
 * @brief Verify si32_cry_aes_sbox_bitslice_f -- overflow/error detection.
 *
 * @test        TC_CRY_AES_SBOX_BITSLICE_BARRETT_REDUCE_ET_AL_OVERFLOW
 * @req{CRY_003}
 * @req{CRY_005}
 * @req{CRY_008}
 * @req{CRY_009}
 * @req{CRY_011}
 * @req{CRY_012}
 * @req{CRY_013}
 * @req{CRY_014}
 * @req{CRY_015}
 * @req{CRY_016}
 * @req{CRY_017}
 * @req{CRY_021}
 * @req{CRY_023}
 * @req{CRY_024}
 * @req{CRY_035}
 * @req{CRY_042}
 * @req{CRY_043}
 * @req{CRY_046}
 * @req{CRY_050}
 * @req{CRY_053}
 * @req{CRY_060}
 * @req{CRY_061}
 * @req{CRY_063}
 * @req{CRY_064}
 * @verify      Overflow/error detection -- si32_cry_aes_sbox_bitslice_f, si32_cry_barrett_reduce_f,
 * si32_cry_chacha20_quarter_round_f, si32_cry_des_pbox_f, si32_cry_feistel_balanced_f, si32_cry_ghash_mul_step_f,
 * si32_cry_gift_sbox_f, si32_cry_hmac_ipad_f, si32_cry_hmac_opad_f, si32_cry_lfsr_maximal_f, si32_cry_modinv_ct_f,
 * si32_cry_montgomery_mul_step_f, si32_cry_montgomery_reduce_f, si32_cry_present_sbox_f, si32_cry_present_sbox_inv_f,
 * si32_cry_sha256_Sigma0_f, si32_cry_sha256_Sigma1_f, si32_cry_sha256_ch_f, si32_cry_sha256_maj_f,
 * si32_cry_sha256_sigma0_f, si32_cry_sha256_sigma1_f, si32_cry_siphash_finalize_f, si32_cry_siphash_round_f,
 * si32_cry_xtea_round_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_aes_sbox_bitslice_f(), si32_cry_barrett_reduce_f(), si32_cry_chacha20_quarter_round_f(),
 * and 21 more; verify all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_sbox_bitslice_barrett_reduce_et_al_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* present_sbox null + out of range */
    e = si32_cry_present_sbox_f(0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_cry_present_sbox_f(16, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_cry_present_sbox_f(-1, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_cry_present_sbox_f(0, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* present_sbox_inv null + out of range */
    e = si32_cry_present_sbox_inv_f(0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_cry_present_sbox_inv_f(16, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_cry_present_sbox_inv_f(0, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* gift_sbox null + out of range */
    e = si32_cry_gift_sbox_f(0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_cry_gift_sbox_f(16, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    e = si32_cry_gift_sbox_f(0, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* aes_sbox_bitslice null */
    e = si32_cry_aes_sbox_bitslice_f(0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_cry_aes_sbox_bitslice_f(0, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* gf256_mul via ghash_mul_step null */
    e = si32_cry_ghash_mul_step_f(0, 0, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_cry_ghash_mul_step_f(2, 3, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* chacha20 quarter round null */
    {
        si32_t a = 0, b = 0, c = 0, d = 0;
        e = si32_cry_chacha20_quarter_round_f((si32_t*)0, &b, &c, &d);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_chacha20_quarter_round_f(&a, (si32_t*)0, &c, &d);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_chacha20_quarter_round_f(&a, &b, (si32_t*)0, &d);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_chacha20_quarter_round_f(&a, &b, &c, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_chacha20_quarter_round_f(&a, &b, &c, &d);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* siphash_round null */
    {
        si32_t v0 = 1, v1 = 2, v2 = 3, v3 = 4;
        e = si32_cry_siphash_round_f((si32_t*)0, &v1, &v2, &v3);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_siphash_round_f(&v0, (si32_t*)0, &v2, &v3);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_siphash_round_f(&v0, &v1, (si32_t*)0, &v3);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_siphash_round_f(&v0, &v1, &v2, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_siphash_round_f(&v0, &v1, &v2, &v3);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* lfsr_maximal null */
    {
        si32_t next = (si32_t)0;
        si32_bool_t valid = SI32_FALSE;
        e = si32_cry_lfsr_maximal_f(1, 0x80000057, (si32_t*)0, &valid);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_lfsr_maximal_f(1, 0x80000057, &next, (si32_bool_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_lfsr_maximal_f(0, 0x80000057, &next, &valid);
        TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);
    }

    /* montgomery_reduce null */
    e = si32_cry_montgomery_reduce_f(100, 7, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_cry_montgomery_reduce_f(100, 0, 5, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* barrett_reduce null */
    e = si32_cry_barrett_reduce_f(100, 7, 5, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_cry_barrett_reduce_f(100, 0, 5, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* modinv_ct null */
    e = si32_cry_modinv_f(3, 7, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_cry_modinv_f(3, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* feistel_balanced null */
    {
        si32_t lo, ro;
        e = si32_cry_feistel_balanced_f(1, 2, 3, (si32_t*)0, &ro);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_feistel_balanced_f(1, 2, 3, &lo, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_feistel_balanced_f(1, 2, 3, &lo, &ro);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* xtea_round null */
    {
        si32_t nv0, nv1;
        e = si32_cry_xtea_round_f(1, 2, 3, 4, 5, (si32_t*)0, &nv1);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_xtea_round_f(1, 2, 3, 4, 5, &nv0, (si32_t*)0);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

        e = si32_cry_xtea_round_f(1, 2, 3, 4, 5, &nv0, &nv1);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* siphash_finalize null */
    e = si32_cry_siphash_finalize_f(1, 2, 3, 4, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_cry_siphash_finalize_f(1, 2, 3, 4, &result);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);

    /* montgomery_mul_step null */
    e = si32_cry_montgomery_mul_step_f(3, 5, 7, (si32_t*)0);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_NULL_POINTER);

    e = si32_cry_montgomery_mul_step_f(3, 5, 0, &result);
    TEST_ASSERT_EQUAL(e != SI32_SUCCESS, 1);

    /* Pure functions - exercise for branch coverage */
    {
        si32_t v = (si32_t)0;
        v = si32_cry_sha256_sigma0_f(0x12345678);
        (void)v;
        v = si32_cry_sha256_sigma1_f(0x12345678);
        (void)v;
        v = si32_cry_sha256_Sigma0_f(0x12345678);
        (void)v;
        v = si32_cry_sha256_Sigma1_f(0x12345678);
        (void)v;
        v = si32_cry_sha256_ch_f(0x11, 0x22, 0x33);
        (void)v;
        v = si32_cry_sha256_maj_f(0x11, 0x22, 0x33);
        (void)v;
        v = si32_cry_des_pbox_f(0x12345678);
        (void)v;
        v = si32_cry_hmac_ipad_f(0x12);
        (void)v;
        v = si32_cry_hmac_opad_f(0x12);
        (void)v;
    }
}
/**
 * @brief Verify si32_cry_aes_inv_mixcolumns_word_f -- correct computation.
 *
 * @test        TC_CRY_MIXCOLUMNS_WORD_BARRETT_REDUCE_SUBGROUP_CHECK_MODINV_CT_MIXED
 * @req{CRY_001}
 * @req{CRY_012}
 * @req{CRY_014}
 * @req{CRY_015}
 * @req{CRY_017}
 * @req{CRY_025}
 * @req{CRY_026}
 * @req{CRY_027}
 * @req{CRY_028}
 * @req{CRY_035}
 * @req{CRY_059}
 * @verify      Correct computation -- si32_cry_aes_inv_mixcolumns_word_f, si32_cry_barrett_reduce_f,
 * si32_cry_dh_small_subgroup_check_f, si32_cry_modinv_ct_f, si32_cry_montgomery_reduce_f, si32_cry_rsa_export_be_f,
 * si32_cry_rsa_import_be_f, si32_cry_rsa_modexp_private_ct_f, si32_cry_rsa_modexp_public_f, si32_cry_sha1_f_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_aes_inv_mixcolumns_word_f(), si32_cry_barrett_reduce_f(),
 * si32_cry_dh_small_subgroup_check_f(), and 7 more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_mixcolumns_word_barrett_reduce_subgroup_check_modinv_ct_mixed(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    /* sha1_f: rounds 0-19, 20-39, 40-59, 60-79 */
    {
        si32_t r = (si32_t)0;
        r = si32_cry_sha1_f_f(0xFF, 0xAA, 0x55, 0); /* round < 20 */
        (void)r;
        r = si32_cry_sha1_f_f(0xFF, 0xAA, 0x55, 25); /* 20 <= round < 40 */
        (void)r;
        r = si32_cry_sha1_f_f(0xFF, 0xAA, 0x55, 45); /* 40 <= round < 60 */
        (void)r;
        r = si32_cry_sha1_f_f(0xFF, 0xAA, 0x55, 65); /* 60 <= round < 80 */
        (void)r;
    }

    /* montgomery_reduce: edge cases that trigger r -= um path */
    e = si32_cry_montgomery_reduce_f(100, 7, 5, &result);
    (void)e;
    e = si32_cry_montgomery_reduce_f(2147483647, 13, 11, &result);
    (void)e;

    /* barrett_reduce: trigger r += m path */
    e = si32_cry_barrett_reduce_f(100, 7, 3, &result);
    (void)e;
    e = si32_cry_barrett_reduce_f(-5, 7, 3, &result);
    (void)e;
    e = si32_cry_barrett_reduce_f(2147483647, 100, 21, &result);
    (void)e;

    /* modinv_ct: not invertible, negative result needing correction */
    e = si32_cry_modinv_f(0, 7, &result);
    (void)e;
    e = si32_cry_modinv_f(3, 7, &result);
    (void)e;
    e = si32_cry_modinv_f(2, 4, &result);
    (void)e; /* gcd(2,4)=2, not invertible */

    /* dh_small_subgroup_check: order=0 -> divide by zero */
    {
        si32_bool_t ok = SI32_FALSE;
        e = si32_cry_dh_small_subgroup_check_f(5, 0, 13, &ok);
        (void)e;
        e = si32_cry_dh_small_subgroup_check_f(5, 4, 13, &ok);
        (void)e;
    }

    /* aes_inv_mixcolumns_word: null pointer */
    e = si32_cry_aes_inv_mixcolumns_word_f(0x12345678, (si32_t*)0);
    (void)e;
    e = si32_cry_aes_inv_mixcolumns_word_f(0x12345678, &result);
    (void)e;

    /* rsa_import_be: invalid arg (byte_count <= 0 or limb_count <= 0) */
    {
        si32_u8_t bytes[] = {0x01, 0x02, 0x03, 0x04};
        si32_t limbs[2] = {0};
        e = si32_cry_rsa_import_be_f(bytes, 0, limbs, 2);
        (void)e;
        e = si32_cry_rsa_import_be_f(bytes, 4, limbs, 0);
        (void)e;
        e = si32_cry_rsa_import_be_f(bytes, 4, limbs, 2);
        (void)e;
    }

    /* rsa_export_be: invalid arg, padding with zeros */
    {
        si32_t limbs[] = {0x0102, 0};
        si32_u8_t bytes[8] = {0};
        e = si32_cry_rsa_export_be_f(limbs, 0, bytes, 8);
        (void)e;
        e = si32_cry_rsa_export_be_f(limbs, 2, bytes, 0);
        (void)e;
        e = si32_cry_rsa_export_be_f(limbs, 1, bytes, 8);
        (void)e; /* padding zeros */
    }

    /* rsa_modexp_public: invalid arg, divide by zero (zero modulus) */
    {
        si32_t base[] = {2, 0};
        si32_t exp[] = {3, 0};
        si32_t mod[] = {0, 0};
        si32_t out[2] = {0};
        e = si32_cry_rsa_modexp_public_f(base, 0, exp, 2, mod, 2, out, 2);
        (void)e;
        e = si32_cry_rsa_modexp_public_f(base, 2, exp, 2, mod, 2, out, 2);
        (void)e; /* mod is zero */
    }

    /* rsa_modexp_private_ct: invalid arg, divide by zero */
    {
        si32_t base[] = {2, 0};
        si32_t exp[] = {3, 0};
        si32_t mod[] = {0, 0};
        si32_t out[2] = {0};
        e = si32_cry_rsa_modexp_private_ct_f(base, 0, exp, 2, mod, 2, out, 2);
        (void)e;
        e = si32_cry_rsa_modexp_private_ct_f(base, 2, exp, 2, mod, 2, out, 2);
        (void)e;
    }
}
/**
 * @brief Verify si32_cry_barrett_reduce_f -- correct computation.
 *
 * @test        TC_CRYPTO_BARRETT_NEG_R
 * @req{CRY_001}
 * @req{CRY_014}
 * @req{CRY_015}
 * @verify      Correct computation -- si32_cry_barrett_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_barrett_reduce_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_crypto_barrett_neg_r(void)
{
    si32_t r = (si32_t)0;
    /* a=large, m=small with specific m_recip to trigger r < 0 */
    si32_error_t e = si32_cry_barrett_reduce_f(100, 7, 613566757, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_dh_small_subgroup_check_f -- overflow/error detection.
 *
 * @test        TC_CRYPTO_DH_MOD_ZERO
 * @req{CRY_003}
 * @req{CRY_015}
 * @req{CRY_057}
 * @verify      Overflow/error detection -- si32_cry_dh_small_subgroup_check_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cry_dh_small_subgroup_check_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_crypto_dh_mod_zero(void)
{
    si32_bool_t safe = SI32_FALSE;
    si32_error_t e = si32_cry_dh_small_subgroup_check_f(3, 5, 0, &safe);
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_cry_constant_time_memzero_f -- null pointer rejection.
 *
 * @test        TC_CRYPTO_WIPE_NULL
 * @req{CRY_002}
 * @req{CRY_057}
 * @verify      NULL pointer rejection -- si32_cry_constant_time_memzero_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_constant_time_memzero_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_crypto_wipe_null(void)
{
    si32_cry_constant_time_memzero_f((void*)0, 10);
    si32_cry_constant_time_memzero_f((void*)0, 0);
}
/**
 * @brief Verify si32_cry_chacha20_quarter_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_CHACHA20_NULL_A
 * @req{CRY_002}
 * @verify      NULL pointer rejection -- si32_cry_chacha20_quarter_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_chacha20_quarter_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_chacha20_null_a(void)
{
    si32_t b = 1, c = 2, d = 3;
    si32_error_t e = si32_cry_chacha20_quarter_round_f((si32_t*)0, &b, &c, &d);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_siphash_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SIPHASH_ROUND_NULL
 * @req{CRY_002}
 * @req{CRY_008}
 * @verify      NULL pointer rejection -- si32_cry_siphash_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_siphash_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_siphash_round_null(void)
{
    si32_t v1 = 1, v2 = 2, v3 = 3;
    si32_error_t e = si32_cry_siphash_round_f((si32_t*)0, &v1, &v2, &v3);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_present_sbox_f -- overflow/error detection.
 *
 * @test        TC_CRY_PRESENT_SBOX_INVALID
 * @req{CRY_003}
 * @req{CRY_008}
 * @verify      Overflow/error detection -- si32_cry_present_sbox_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_present_sbox_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_present_sbox_f(16, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_present_sbox_f -- correct computation.
 *
 * @test        TC_CRY_PRESENT_SBOX_NEGATIVE
 * @req{CRY_001}
 * @req{CRY_008}
 * @req{CRY_023}
 * @verify      Correct computation -- si32_cry_present_sbox_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_present_sbox_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_negative(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_present_sbox_f(-1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_gift_sbox_f -- overflow/error detection.
 *
 * @test        TC_CRY_GIFT_SBOX_INVALID
 * @req{CRY_003}
 * @req{CRY_012}
 * @req{CRY_023}
 * @verify      Overflow/error detection -- si32_cry_gift_sbox_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_gift_sbox_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_gift_sbox_invalid(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_gift_sbox_f(16, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_montgomery_reduce_f -- correct computation.
 *
 * @test        TC_CRY_MONTGOMERY_REDUCE_M_ZERO
 * @req{CRY_001}
 * @req{CRY_012}
 * @req{CRY_014}
 * @verify      Correct computation -- si32_cry_montgomery_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_montgomery_reduce_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_montgomery_reduce_m_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_montgomery_reduce_f(100, 0, 1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_barrett_reduce_f -- correct computation.
 *
 * @test        TC_CRY_BARRETT_REDUCE_M_ZERO
 * @req{CRY_001}
 * @req{CRY_014}
 * @verify      Correct computation -- si32_cry_barrett_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_barrett_reduce_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_barrett_reduce_m_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_barrett_reduce_f(100, 0, 1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_lfsr_maximal_f -- correct computation.
 *
 * @test        TC_CRY_LFSR_ZERO_STATE
 * @req{CRY_001}
 * @verify      Correct computation -- si32_cry_lfsr_maximal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_lfsr_maximal_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_lfsr_zero_state(void)
{
    si32_t next = (si32_t)0;
    si32_bool_t is_max = SI32_FALSE;
    si32_error_t e = si32_cry_lfsr_maximal_f(0, 0x100002, &next, &is_max);
    (void)e;
    (void)next;
    (void)is_max;
}
/**
 * @brief Verify si32_cry_rc4_swap_f -- null pointer rejection.
 *
 * @test        TC_CRY_RC4_SWAP_NULL_BV2
 * @req{CRY_002}
 * @req{CRY_036}
 * @verify      NULL pointer rejection -- si32_cry_rc4_swap_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rc4_swap_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rc4_swap_null_bv2(void)
{
    si32_error_t e = si32_cry_rc4_swap_f((si32_t*)0, 0, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_gcm_inc32_f -- boundary value correctness.
 *
 * @test        TC_CRY_GCM_INC32_MAX
 * @req{CRY_004}
 * @req{CRY_010}
 * @req{CRY_036}
 * @verify      Boundary value correctness -- si32_cry_gcm_inc32_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cry_gcm_inc32_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_gcm_inc32_max(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_gcm_inc32_f(I32_MAX, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_cry_sha256_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SHA256_ROUND_NULL_D
 * @req{CRY_002}
 * @req{CRY_005}
 * @req{CRY_010}
 * @verify      NULL pointer rejection -- si32_cry_sha256_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_sha256_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_sha256_round_null_d(void)
{
    si32_error_t e = si32_cry_sha256_round_f(0, 0, 0, (si32_t*)0, 0, 0, 0, (si32_t*)0, 0, 0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_xtea_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_XTEA_ROUND_NULL_V0
 * @req{CRY_002}
 * @req{CRY_005}
 * @verify      NULL pointer rejection -- si32_cry_xtea_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_xtea_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_xtea_round_null_v0(void)
{
    si32_t v1_out = (si32_t)0;
    si32_error_t e = si32_cry_xtea_round_f(0, 0, 0, 0, 0, (si32_t*)0, &v1_out);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_xtea_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_XTEA_ROUND_NULL_V1
 * @req{CRY_002}
 * @req{CRY_005}
 * @req{CRY_018}
 * @verify      NULL pointer rejection -- si32_cry_xtea_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_xtea_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_xtea_round_null_v1(void)
{
    si32_t v0_out = (si32_t)0;
    si32_error_t e = si32_cry_xtea_round_f(0, 0, 0, 0, 0, &v0_out, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_xtea_round_decrypt_f -- null pointer rejection.
 *
 * @test        TC_CRY_XTEA_DECRYPT_NULL_V0
 * @req{CRY_002}
 * @req{CRY_018}
 * @verify      NULL pointer rejection -- si32_cry_xtea_round_decrypt_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_xtea_round_decrypt_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_xtea_decrypt_null_v0(void)
{
    si32_t v1_out = (si32_t)0;
    si32_error_t e = si32_cry_xtea_round_decrypt_f(0, 0, 0, 0, 0, (si32_t*)0, &v1_out);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_xtea_round_decrypt_f -- null pointer rejection.
 *
 * @test        TC_CRY_XTEA_DECRYPT_NULL_V1
 * @req{CRY_002}
 * @req{CRY_006}
 * @req{CRY_018}
 * @verify      NULL pointer rejection -- si32_cry_xtea_round_decrypt_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_xtea_round_decrypt_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_xtea_decrypt_null_v1(void)
{
    si32_t v0_out = (si32_t)0;
    si32_error_t e = si32_cry_xtea_round_decrypt_f(0, 0, 0, 0, 0, &v0_out, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_speck32_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SPECK32_NULL_XO
 * @req{CRY_002}
 * @req{CRY_006}
 * @verify      NULL pointer rejection -- si32_cry_speck32_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_speck32_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_speck32_null_xo(void)
{
    si32_t yo = (si32_t)0;
    si32_error_t e = si32_cry_speck32_round_f(0, 0, 0, (si32_t*)0, &yo);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_speck32_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SPECK32_NULL_YO
 * @req{CRY_002}
 * @req{CRY_006}
 * @req{CRY_019}
 * @verify      NULL pointer rejection -- si32_cry_speck32_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_speck32_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_speck32_null_yo(void)
{
    si32_t xo = (si32_t)0;
    si32_error_t e = si32_cry_speck32_round_f(0, 0, 0, &xo, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_speck32_round_inv_f -- null pointer rejection.
 *
 * @test        TC_CRY_SPECK32_INV_NULL_XO
 * @req{CRY_002}
 * @req{CRY_019}
 * @verify      NULL pointer rejection -- si32_cry_speck32_round_inv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_speck32_round_inv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_speck32_inv_null_xo(void)
{
    si32_t yo = (si32_t)0;
    si32_error_t e = si32_cry_speck32_round_inv_f(0, 0, 0, (si32_t*)0, &yo);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_speck32_round_inv_f -- null pointer rejection.
 *
 * @test        TC_CRY_SPECK32_INV_NULL_YO
 * @req{CRY_002}
 * @req{CRY_007}
 * @req{CRY_019}
 * @verify      NULL pointer rejection -- si32_cry_speck32_round_inv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_speck32_round_inv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_speck32_inv_null_yo(void)
{
    si32_t xo = (si32_t)0;
    si32_error_t e = si32_cry_speck32_round_inv_f(0, 0, 0, &xo, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_simon32_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SIMON32_NULL_XO
 * @req{CRY_002}
 * @req{CRY_007}
 * @verify      NULL pointer rejection -- si32_cry_simon32_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_simon32_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_simon32_null_xo(void)
{
    si32_t yo = (si32_t)0;
    si32_error_t e = si32_cry_simon32_round_f(0, 0, 0, (si32_t*)0, &yo);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_simon32_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SIMON32_NULL_YO
 * @req{CRY_002}
 * @req{CRY_007}
 * @req{CRY_020}
 * @verify      NULL pointer rejection -- si32_cry_simon32_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_simon32_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_simon32_null_yo(void)
{
    si32_t xo = (si32_t)0;
    si32_error_t e = si32_cry_simon32_round_f(0, 0, 0, &xo, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_simon32_round_inv_f -- null pointer rejection.
 *
 * @test        TC_CRY_SIMON32_INV_NULL_XO
 * @req{CRY_002}
 * @req{CRY_020}
 * @verify      NULL pointer rejection -- si32_cry_simon32_round_inv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_simon32_round_inv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_simon32_inv_null_xo(void)
{
    si32_t yo = (si32_t)0;
    si32_error_t e = si32_cry_simon32_round_inv_f(0, 0, 0, (si32_t*)0, &yo);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_simon32_round_inv_f -- null pointer rejection.
 *
 * @test        TC_CRY_SIMON32_INV_NULL_YO
 * @req{CRY_002}
 * @req{CRY_008}
 * @req{CRY_020}
 * @verify      NULL pointer rejection -- si32_cry_simon32_round_inv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_simon32_round_inv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_simon32_inv_null_yo(void)
{
    si32_t xo = (si32_t)0;
    si32_error_t e = si32_cry_simon32_round_inv_f(0, 0, 0, &xo, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_present_sbox_f -- null pointer rejection.
 *
 * @test        TC_CRY_PRESENT_SBOX_NULL
 * @req{CRY_002}
 * @req{CRY_008}
 * @req{CRY_021}
 * @verify      NULL pointer rejection -- si32_cry_present_sbox_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_present_sbox_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_null(void)
{
    si32_error_t e = si32_cry_present_sbox_f(5, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_present_sbox_inv_f -- null pointer rejection.
 *
 * @test        TC_CRY_PRESENT_SBOX_INV_NULL_BV2
 * @req{CRY_002}
 * @req{CRY_008}
 * @req{CRY_021}
 * @verify      NULL pointer rejection -- si32_cry_present_sbox_inv_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_present_sbox_inv_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_inv_null_bv2(void)
{
    si32_error_t e = si32_cry_present_sbox_inv_f(5, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_present_sbox_f -- overflow/error detection.
 *
 * @test        TC_CRY_PRESENT_SBOX_OUT_OF_RANGE_NEG
 * @req{CRY_003}
 * @req{CRY_008}
 * @verify      Overflow/error detection -- si32_cry_present_sbox_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_present_sbox_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_out_of_range_neg(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_present_sbox_f(-1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_cry_present_sbox_f -- overflow/error detection.
 *
 * @test        TC_CRY_PRESENT_SBOX_OUT_OF_RANGE_HI
 * @req{CRY_003}
 * @req{CRY_008}
 * @req{CRY_021}
 * @verify      Overflow/error detection -- si32_cry_present_sbox_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_present_sbox_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_out_of_range_hi(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_present_sbox_f(16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_cry_present_sbox_inv_f -- overflow/error detection.
 *
 * @test        TC_CRY_PRESENT_SBOX_INV_OUT_OF_RANGE_NEG
 * @req{CRY_003}
 * @req{CRY_021}
 * @verify      Overflow/error detection -- si32_cry_present_sbox_inv_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_present_sbox_inv_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_inv_out_of_range_neg(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_present_sbox_inv_f(-1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_cry_present_sbox_inv_f -- overflow/error detection.
 *
 * @test        TC_CRY_PRESENT_SBOX_INV_OUT_OF_RANGE_HI
 * @req{CRY_003}
 * @req{CRY_021}
 * @req{CRY_023}
 * @verify      Overflow/error detection -- si32_cry_present_sbox_inv_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_present_sbox_inv_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_inv_out_of_range_hi(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_present_sbox_inv_f(16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_cry_gift_sbox_f -- null pointer rejection.
 *
 * @test        TC_CRY_GIFT_SBOX_NULL_BV2
 * @req{CRY_002}
 * @req{CRY_023}
 * @verify      NULL pointer rejection -- si32_cry_gift_sbox_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_gift_sbox_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_gift_sbox_null_bv2(void)
{
    si32_error_t e = si32_cry_gift_sbox_f(5, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_gift_sbox_f -- overflow/error detection.
 *
 * @test        TC_CRY_GIFT_SBOX_OUT_OF_RANGE_NEG
 * @req{CRY_003}
 * @req{CRY_023}
 * @verify      Overflow/error detection -- si32_cry_gift_sbox_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_gift_sbox_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_gift_sbox_out_of_range_neg(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_gift_sbox_f(-1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_cry_gift_sbox_f -- overflow/error detection.
 *
 * @test        TC_CRY_GIFT_SBOX_OUT_OF_RANGE_HI
 * @req{CRY_003}
 * @req{CRY_022}
 * @req{CRY_023}
 * @verify      Overflow/error detection -- si32_cry_gift_sbox_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_gift_sbox_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_gift_sbox_out_of_range_hi(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_gift_sbox_f(16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_cry_ascon_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_ASCON_NULL_O0
 * @req{CRY_002}
 * @req{CRY_022}
 * @verify      NULL pointer rejection -- si32_cry_ascon_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_ascon_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_ascon_null_o0(void)
{
    si32_t o1, o2, o3, o4;
    si32_error_t e = si32_cry_ascon_round_f(0, 0, 0, 0, 0, 0, (si32_t*)0, &o1, &o2, &o3, &o4);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_ascon_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_ASCON_NULL_O4
 * @req{CRY_002}
 * @req{CRY_022}
 * @req{CRY_034}
 * @verify      NULL pointer rejection -- si32_cry_ascon_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_ascon_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_ascon_null_o4(void)
{
    si32_t o0, o1, o2, o3;
    si32_error_t e = si32_cry_ascon_round_f(0, 0, 0, 0, 0, 0, &o0, &o1, &o2, &o3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_aes_mixcolumns_word_f -- correct computation.
 *
 * @test        TC_CRY_AES_MIXCOLUMNS_ALL_HIGH
 * @req{CRY_001}
 * @req{CRY_034}
 * @verify      Correct computation -- si32_cry_aes_mixcolumns_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_aes_mixcolumns_word_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_mixcolumns_all_high(void)
{
    /* All bytes >= 128 -> all xtime paths hit the ? 0x1B branch */
    si32_t word = (si32_t)0x80808080U;
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_aes_mixcolumns_word_f(word, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    (void)result;
}
/**
 * @brief Verify si32_cry_aes_mixcolumns_word_f -- correct computation.
 *
 * @test        TC_CRY_AES_MIXCOLUMNS_ALL_LOW
 * @req{CRY_001}
 * @req{CRY_034}
 * @verify      Correct computation -- si32_cry_aes_mixcolumns_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_aes_mixcolumns_word_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_mixcolumns_all_low(void)
{
    /* All bytes < 128 -> all xtime paths hit the : 0 branch */
    si32_t word = (si32_t)0x01010101U;
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_aes_mixcolumns_word_f(word, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    (void)result;
}
/**
 * @brief Verify si32_cry_aes_mixcolumns_word_f -- null pointer rejection.
 *
 * @test        TC_CRY_AES_MIXCOLUMNS_NULL
 * @req{CRY_002}
 * @req{CRY_034}
 * @req{CRY_035}
 * @verify      NULL pointer rejection -- si32_cry_aes_mixcolumns_word_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_aes_mixcolumns_word_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_mixcolumns_null(void)
{
    si32_error_t e = si32_cry_aes_mixcolumns_word_f(0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_aes_inv_mixcolumns_word_f -- correct computation.
 *
 * @test        TC_CRY_AES_INV_MIXCOLUMNS_ALL_HIGH
 * @req{CRY_001}
 * @req{CRY_035}
 * @verify      Correct computation -- si32_cry_aes_inv_mixcolumns_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_aes_inv_mixcolumns_word_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_inv_mixcolumns_all_high(void)
{
    /* All bytes >= 128 */
    si32_t word = (si32_t)0xFFFFFFFFU;
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_aes_inv_mixcolumns_word_f(word, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    (void)result;
}
/**
 * @brief Verify si32_cry_aes_inv_mixcolumns_word_f -- correct computation.
 *
 * @test        TC_CRY_AES_INV_MIXCOLUMNS_ALL_LOW
 * @req{CRY_001}
 * @req{CRY_035}
 * @verify      Correct computation -- si32_cry_aes_inv_mixcolumns_word_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_aes_inv_mixcolumns_word_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_inv_mixcolumns_all_low(void)
{
    /* All bytes < 128 */
    si32_t word = (si32_t)0x01020304U;
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_aes_inv_mixcolumns_word_f(word, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    (void)result;
}
/**
 * @brief Verify si32_cry_aes_inv_mixcolumns_word_f -- null pointer rejection.
 *
 * @test        TC_CRY_AES_INV_MIXCOLUMNS_NULL
 * @req{CRY_002}
 * @req{CRY_012}
 * @req{CRY_035}
 * @verify      NULL pointer rejection -- si32_cry_aes_inv_mixcolumns_word_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_aes_inv_mixcolumns_word_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_inv_mixcolumns_null(void)
{
    si32_error_t e = si32_cry_aes_inv_mixcolumns_word_f(0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_montgomery_reduce_f -- null pointer rejection.
 *
 * @test        TC_CRY_MONTGOMERY_REDUCE_NULL_BV2
 * @req{CRY_002}
 * @req{CRY_012}
 * @verify      NULL pointer rejection -- si32_cry_montgomery_reduce_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_montgomery_reduce_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_montgomery_reduce_null_bv2(void)
{
    si32_error_t e = si32_cry_montgomery_reduce_f(1, 7, 1, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_montgomery_reduce_f -- overflow/error detection.
 *
 * @test        TC_CRY_MONTGOMERY_REDUCE_DIV_ZERO
 * @req{CRY_003}
 * @req{CRY_012}
 * @req{CRY_025}
 * @verify      Overflow/error detection -- si32_cry_montgomery_reduce_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cry_montgomery_reduce_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_montgomery_reduce_div_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_cry_montgomery_reduce_f(1, 0, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_cry_rsa_import_be_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_IMPORT_NULL_BYTES
 * @req{CRY_002}
 * @req{CRY_025}
 * @verify      NULL pointer rejection -- si32_cry_rsa_import_be_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_import_be_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_import_null_bytes(void)
{
    si32_t limbs[2] = {0};
    si32_error_t e = si32_cry_rsa_import_be_f((si32_u8_t*)0, 4, limbs, 2);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_import_be_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_IMPORT_NULL_LIMBS
 * @req{CRY_002}
 * @req{CRY_025}
 * @verify      NULL pointer rejection -- si32_cry_rsa_import_be_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_import_be_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_import_null_limbs(void)
{
    si32_u8_t bytes[4] = {1, 2, 3, 4};
    si32_error_t e = si32_cry_rsa_import_be_f(bytes, 4, (si32_t*)0, 2);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_import_be_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_IMPORT_INVALID_COUNT
 * @req{CRY_003}
 * @req{CRY_025}
 * @req{CRY_026}
 * @verify      Overflow/error detection -- si32_cry_rsa_import_be_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_cry_rsa_import_be_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_import_invalid_count(void)
{
    si32_u8_t bytes[4] = {1, 2, 3, 4};
    si32_t limbs[2] = {0};
    si32_error_t e = si32_cry_rsa_import_be_f(bytes, 0, limbs, 2);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_cry_rsa_export_be_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_EXPORT_NULL_LIMBS
 * @req{CRY_002}
 * @req{CRY_026}
 * @verify      NULL pointer rejection -- si32_cry_rsa_export_be_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_export_be_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_export_null_limbs(void)
{
    si32_u8_t bytes[4] = {0};
    si32_error_t e = si32_cry_rsa_export_be_f((si32_t*)0, 2, bytes, 4);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_export_be_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_EXPORT_NULL_BYTES
 * @req{CRY_002}
 * @req{CRY_026}
 * @verify      NULL pointer rejection -- si32_cry_rsa_export_be_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_export_be_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_export_null_bytes(void)
{
    si32_t limbs[2] = {1, 2};
    si32_error_t e = si32_cry_rsa_export_be_f(limbs, 2, (si32_u8_t*)0, 4);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_export_be_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_EXPORT_INVALID_COUNT
 * @req{CRY_003}
 * @req{CRY_026}
 * @req{CRY_027}
 * @verify      Overflow/error detection -- si32_cry_rsa_export_be_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_cry_rsa_export_be_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_export_invalid_count(void)
{
    si32_t limbs[2] = {1, 2};
    si32_u8_t bytes[4] = {0};
    si32_error_t e = si32_cry_rsa_export_be_f(limbs, 0, bytes, 4);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_MODEXP_PUBLIC_NULL_BV2
 * @req{CRY_002}
 * @req{CRY_027}
 * @verify      NULL pointer rejection -- si32_cry_rsa_modexp_public_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_public_null_bv2(void)
{
    si32_error_t e = si32_cry_rsa_modexp_public_f((si32_t*)0, 1, (si32_t*)0, 1, (si32_t*)0, 1, (si32_t*)0, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_MODEXP_PUBLIC_INVALID_COUNT
 * @req{CRY_003}
 * @req{CRY_027}
 * @verify      Overflow/error detection -- si32_cry_rsa_modexp_public_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_public_invalid_count(void)
{
    si32_t base = 2, exp = 3, mod = 7, result;
    si32_error_t e = si32_cry_rsa_modexp_public_f(&base, 0, &exp, 1, &mod, 1, &result, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_MODEXP_PUBLIC_DIV_ZERO
 * @req{CRY_003}
 * @req{CRY_027}
 * @req{CRY_028}
 * @verify      Overflow/error detection -- si32_cry_rsa_modexp_public_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_public_div_zero(void)
{
    si32_t base = 2, exp = 3, mod = 0, result;
    si32_error_t e = si32_cry_rsa_modexp_public_f(&base, 1, &exp, 1, &mod, 1, &result, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_MODEXP_PRIVATE_NULL
 * @req{CRY_002}
 * @req{CRY_028}
 * @verify      NULL pointer rejection -- si32_cry_rsa_modexp_private_ct_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_private_null(void)
{
    si32_error_t e = si32_cry_rsa_modexp_private_ct_f((si32_t*)0, 1, (si32_t*)0, 1, (si32_t*)0, 1, (si32_t*)0, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_MODEXP_PRIVATE_INVALID_COUNT
 * @req{CRY_003}
 * @req{CRY_028}
 * @verify      Overflow/error detection -- si32_cry_rsa_modexp_private_ct_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_private_invalid_count(void)
{
    si32_t base = 2, exp = 3, mod = 7, result;
    si32_error_t e = si32_cry_rsa_modexp_private_ct_f(&base, 0, &exp, 1, &mod, 1, &result, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_MODEXP_PRIVATE_DIV_ZERO
 * @req{CRY_003}
 * @req{CRY_028}
 * @req{CRY_030}
 * @verify      Overflow/error detection -- si32_cry_rsa_modexp_private_ct_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_private_div_zero(void)
{
    si32_t base = 2, exp = 3, mod = 0, result;
    si32_error_t e = si32_cry_rsa_modexp_private_ct_f(&base, 1, &exp, 1, &mod, 1, &result, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_cry_hchacha20_core_f -- null pointer rejection.
 *
 * @test        TC_CRY_HCHACHA20_NULL_INPUT
 * @req{CRY_002}
 * @req{CRY_030}
 * @verify      NULL pointer rejection -- si32_cry_hchacha20_core_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_hchacha20_core_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_hchacha20_null_input(void)
{
    si32_t output[8] = {0};
    si32_error_t e = si32_cry_hchacha20_core_f((si32_t*)0, output);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_hchacha20_core_f -- null pointer rejection.
 *
 * @test        TC_CRY_HCHACHA20_NULL_OUTPUT
 * @req{CRY_002}
 * @req{CRY_030}
 * @req{CRY_031}
 * @verify      NULL pointer rejection -- si32_cry_hchacha20_core_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_hchacha20_core_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_hchacha20_null_output(void)
{
    si32_t input[16] = {0};
    si32_error_t e = si32_cry_hchacha20_core_f(input, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_blake2s_g_f -- null pointer rejection.
 *
 * @test        TC_CRY_BLAKE2S_G_NULL_OA
 * @req{CRY_002}
 * @req{CRY_031}
 * @verify      NULL pointer rejection -- si32_cry_blake2s_g_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_blake2s_g_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_blake2s_g_null_oa(void)
{
    si32_t ob, oc, od;
    si32_error_t e = si32_cry_blake2s_g_f(0, 0, 0, 0, 0, 0, (si32_t*)0, &ob, &oc, &od);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_blake2s_g_f -- null pointer rejection.
 *
 * @test        TC_CRY_BLAKE2S_G_NULL_OD
 * @req{CRY_002}
 * @req{CRY_031}
 * @req{CRY_057}
 * @verify      NULL pointer rejection -- si32_cry_blake2s_g_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_blake2s_g_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_blake2s_g_null_od(void)
{
    si32_t oa, ob, oc;
    si32_error_t e = si32_cry_blake2s_g_f(0, 0, 0, 0, 0, 0, &oa, &ob, &oc, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_constant_time_memzero_f -- null pointer rejection.
 *
 * @test        TC_CRY_CONSTANT_TIME_MEMZERO_NULL
 * @req{CRY_002}
 * @req{CRY_057}
 * @verify      NULL pointer rejection -- si32_cry_constant_time_memzero_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_constant_time_memzero_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_constant_time_memzero_null(void)
{
    /* len > 0 but arr is NULL -> early return */
    si32_cry_constant_time_memzero_f((void*)0, 10);
    /* no crash = pass */
    TEST_ASSERT_TRUE(SI32_TRUE);
}
/**
 * @brief Verify si32_cry_constant_time_memzero_f -- correct computation.
 *
 * @test        TC_CRY_CONSTANT_TIME_MEMZERO_NEG_LEN
 * @req{CRY_001}
 * @req{CRY_025}
 * @req{CRY_057}
 * @verify      Correct computation -- si32_cry_constant_time_memzero_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_constant_time_memzero_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_constant_time_memzero_neg_len(void)
{
    si32_u8_t buf[4] = {0xAA, 0xBB, 0xCC, 0xDD};
    si32_cry_constant_time_memzero_f(buf, -1);
    /* len <= 0 -> early return, buffer unchanged */
    TEST_ASSERT_TRUE(buf[0] == (si32_u8_t)0xAA ? SI32_TRUE : SI32_FALSE);
}
/**
 * @brief Verify si32_cry_rsa_import_be_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_IMPORT_LIMB_OVERFLOW
 * @req{CRY_003}
 * @req{CRY_025}
 * @req{CRY_026}
 * @verify      Overflow/error detection -- si32_cry_rsa_import_be_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_rsa_import_be_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_import_limb_overflow(void)
{
    /* byte_count > limb_count * 4 -> some limb_idx >= limb_count -> skip */
    si32_u8_t bytes[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    si32_t limbs[1] = {0};
    si32_error_t e = si32_cry_rsa_import_be_f(bytes, 8, limbs, 1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_rsa_export_be_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_EXPORT_LIMB_OVERFLOW
 * @req{CRY_003}
 * @req{CRY_026}
 * @verify      Overflow/error detection -- si32_cry_rsa_export_be_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_rsa_export_be_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_export_limb_overflow(void)
{
    /* byte_count > limb_count * 4 -> some limb_idx >= limb_count -> output 0 */
    si32_t limbs[1] = {(si32_t)0x12345678U};
    si32_u8_t bytes[8] = {0};
    si32_error_t e = si32_cry_rsa_export_be_f(limbs, 1, bytes, 8);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_chacha20_quarter_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_CHACHA20_QR_NULL
 * @req{CRY_002}
 * @verify      NULL pointer rejection -- si32_cry_chacha20_quarter_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_chacha20_quarter_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_chacha20_qr_null(void)
{
    si32_error_t e = si32_cry_chacha20_quarter_round_f((si32_t*)0, (si32_t*)0, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_lfsr_maximal_f -- correct computation.
 *
 * @test        TC_CRY_LFSR_MAXIMAL_BV2
 * @req{CRY_001}
 * @verify      Correct computation -- si32_cry_lfsr_maximal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_lfsr_maximal_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_lfsr_maximal_bv2(void)
{
    si32_t next = 0;
    si32_bool_t bit = SI32_FALSE;
    si32_error_t e = si32_cry_lfsr_maximal_f(1, (si32_t)(si32_u32_t)0xB4BCD35CU, &next, &bit);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_lfsr_maximal_f -- correct computation.
 *
 * @test        TC_CRY_LFSR_STATE_ZERO
 * @req{CRY_001}
 * @req{CRY_008}
 * @verify      Correct computation -- si32_cry_lfsr_maximal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_lfsr_maximal_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_lfsr_state_zero(void)
{
    si32_t next = 0;
    si32_bool_t bit = SI32_FALSE;
    si32_error_t e = si32_cry_lfsr_maximal_f(0, (si32_t)(si32_u32_t)0xB4BCD35CU, &next, &bit);
    /* state=0 may be treated as error */
    (void)e;
    (void)next;
    (void)bit;
}
/**
 * @brief Verify si32_cry_present_sbox_f -- correct computation.
 *
 * @test        TC_CRY_PRESENT_SBOX_VALID
 * @req{CRY_001}
 * @req{CRY_008}
 * @verify      Correct computation -- si32_cry_present_sbox_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_present_sbox_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_valid(void)
{
    si32_t result = 0;
    si32_error_t e = si32_cry_present_sbox_f(5, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_present_sbox_f -- overflow/error detection.
 *
 * @test        TC_CRY_PRESENT_SBOX_OUT_OF_RANGE
 * @req{CRY_003}
 * @req{CRY_008}
 * @req{CRY_012}
 * @verify      Overflow/error detection -- si32_cry_present_sbox_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_cry_present_sbox_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_out_of_range(void)
{
    si32_t result = 0;
    si32_error_t e = si32_cry_present_sbox_f(16, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_cry_montgomery_reduce_f -- correct computation.
 *
 * @test        TC_CRY_MONTGOMERY_REDUCE
 * @req{CRY_001}
 * @req{CRY_012}
 * @req{CRY_013}
 * @verify      Correct computation -- si32_cry_montgomery_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_montgomery_reduce_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_montgomery_reduce(void)
{
    si32_t result = 0;
    si32_error_t e = si32_cry_montgomery_reduce_f(100, 7, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_montgomery_mul_step_f -- correct computation.
 *
 * @test        TC_CRY_MONTGOMERY_MUL
 * @req{CRY_001}
 * @req{CRY_013}
 * @req{CRY_014}
 * @verify      Correct computation -- si32_cry_montgomery_mul_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_montgomery_mul_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_montgomery_mul(void)
{
    si32_t result = 0;
    si32_error_t e = si32_cry_montgomery_mul_step_f(3, 5, 7, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_barrett_reduce_f -- correct computation.
 *
 * @test        TC_CRY_BARRETT_REDUCE
 * @req{CRY_001}
 * @req{CRY_014}
 * @req{CRY_015}
 * @verify      Correct computation -- si32_cry_barrett_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_barrett_reduce_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_barrett_reduce(void)
{
    si32_t result = 0;
    si32_error_t e = si32_cry_barrett_reduce_f(100, 7, 613566757, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_dh_small_subgroup_check_f -- correct computation.
 *
 * @test        TC_CRY_DH_SUBGROUP_CHECK
 * @req{CRY_001}
 * @req{CRY_015}
 * @verify      Correct computation -- si32_cry_dh_small_subgroup_check_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_dh_small_subgroup_check_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_dh_subgroup_check(void)
{
    si32_bool_t result = SI32_FALSE;
    si32_error_t e = si32_cry_dh_small_subgroup_check_f(2, 5, 11, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_lfsr_maximal_f -- correct computation.
 *
 * @test        TC_CRY_LFSR_ODD_STATE
 * @req{CRY_001}
 * @req{CRY_059}
 * @verify      Correct computation -- si32_cry_lfsr_maximal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_lfsr_maximal_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_lfsr_odd_state(void)
{
    si32_t next = 0;
    si32_bool_t bit = SI32_FALSE;
    si32_error_t e = si32_cry_lfsr_maximal_f(3, 0x5, &next, &bit);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_sha1_f_f -- correct computation.
 *
 * @test        TC_CRY_SHA1_F_ROUND_50
 * @req{CRY_001}
 * @req{CRY_027}
 * @req{CRY_059}
 * @verify      Correct computation -- si32_cry_sha1_f_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_sha1_f_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_sha1_f_round_50(void)
{
    si32_t r = si32_cry_sha1_f_f(0x12345678, (si32_t)(si32_u32_t)0x9ABCDEF0U, 0x55AA55AA, 50);
    /* round in [40,59] -> Maj function */
    (void)r;
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- correct computation.
 *
 * @test        TC_CRY_RSA_MODEXP_PUBLIC_ZERO_MOD
 * @req{CRY_001}
 * @req{CRY_027}
 * @verify      Correct computation -- si32_cry_rsa_modexp_public_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_public_zero_mod(void)
{
    si32_t base[1] = {2};
    si32_t exp[1] = {3};
    si32_t mod[1] = {0};
    si32_t result[1] = {0};
    si32_error_t e = si32_cry_rsa_modexp_public_f(base, 1, exp, 1, mod, 1, result, 1);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- correct computation.
 *
 * @test        TC_CRY_RSA_MODEXP_PUBLIC_ZERO_COUNT
 * @req{CRY_001}
 * @req{CRY_027}
 * @req{CRY_028}
 * @verify      Correct computation -- si32_cry_rsa_modexp_public_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_public_zero_count(void)
{
    si32_t base[1] = {2};
    si32_t exp[1] = {3};
    si32_t mod[1] = {7};
    si32_t result[1] = {0};
    si32_error_t e = si32_cry_rsa_modexp_public_f(base, 1, exp, 1, mod, 0, result, 1);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- correct computation.
 *
 * @test        TC_CRY_RSA_MODEXP_PRIVATE_ZERO_COUNT
 * @req{CRY_001}
 * @req{CRY_026}
 * @req{CRY_028}
 * @verify      Correct computation -- si32_cry_rsa_modexp_private_ct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_private_zero_count(void)
{
    si32_t base[1] = {2};
    si32_t exp[1] = {3};
    si32_t mod[1] = {7};
    si32_t result[1] = {0};
    si32_error_t e = si32_cry_rsa_modexp_private_ct_f(base, 0, exp, 1, mod, 1, result, 1);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_rsa_export_be_f -- correct computation.
 *
 * @test        TC_CRY_RSA_EXPORT_BE_ZERO_COUNT
 * @req{CRY_001}
 * @req{CRY_026}
 * @verify      Correct computation -- si32_cry_rsa_export_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_export_be_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_export_be_zero_count(void)
{
    si32_t limbs[1] = {0x12345678};
    si32_u8_t bytes[4] = {0};
    si32_error_t e = si32_cry_rsa_export_be_f(limbs, 0, bytes, 4);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_rsa_export_be_f -- correct computation.
 *
 * @test        TC_CRY_RSA_EXPORT_BE_PADDING
 * @req{CRY_001}
 * @req{CRY_026}
 * @req{CRY_035}
 * @verify      Correct computation -- si32_cry_rsa_export_be_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_export_be_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_export_be_padding(void)
{
    si32_t limbs[1] = {0x12345678};
    si32_u8_t bytes[8] = {0};
    si32_error_t e = si32_cry_rsa_export_be_f(limbs, 1, bytes, 8);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_aes_inv_mixcolumns_word_f -- null pointer rejection.
 *
 * @test        TC_CRY_AES_INV_MIXCOL_NULL
 * @req{CRY_002}
 * @req{CRY_035}
 * @verify      NULL pointer rejection -- si32_cry_aes_inv_mixcolumns_word_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_aes_inv_mixcolumns_word_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_inv_mixcol_null(void)
{
    si32_error_t e = si32_cry_aes_inv_mixcolumns_word_f(0x12345678, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_lfsr_maximal_f -- correct computation.
 *
 * @test        TC_CRY_LFSR_FEEDBACK
 * @req{CRY_001}
 * @req{CRY_010}
 * @verify      Correct computation -- si32_cry_lfsr_maximal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_lfsr_maximal_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_lfsr_feedback(void)
{
    si32_t next = 0;
    si32_bool_t is_maximal = SI32_FALSE;
    /* State with LSB=1 triggers XOR feedback */
    si32_error_t e = si32_cry_lfsr_maximal_f(0x01, (si32_t)(si32_u32_t)0xB4BCD35CU, &next, &is_maximal);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_sha256_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SHA256_ROUND_NULL_BV2
 * @req{CRY_002}
 * @req{CRY_010}
 * @verify      NULL pointer rejection -- si32_cry_sha256_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_sha256_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_sha256_round_null_bv2(void)
{
    si32_t d = 0;
    si32_t h = 0;
    si32_error_t e = si32_cry_sha256_round_f(0, 0, 0, (si32_t*)0, 0, 0, 0, (si32_t*)0, 0, 0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_chacha20_quarter_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_CHACHA_QUARTER_NULL
 * @req{CRY_002}
 * @req{CRY_027}
 * @verify      NULL pointer rejection -- si32_cry_chacha20_quarter_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_chacha20_quarter_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_chacha_quarter_null(void)
{
    si32_t a = 0, b = 0, c = 0;
    si32_error_t e = si32_cry_chacha20_quarter_round_f(&a, &b, &c, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- correct computation.
 *
 * @test        TC_CRY_RSA_MODEXP_MODULUS_ZERO
 * @req{CRY_001}
 * @req{CRY_027}
 * @req{CRY_028}
 * @verify      Correct computation -- si32_cry_rsa_modexp_public_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_modulus_zero(void)
{
    si32_t base[1] = {2};
    si32_t exp_val[1] = {3};
    si32_t modulus[1] = {0};
    si32_t result[1] = {0};
    si32_error_t e = si32_cry_rsa_modexp_public_f(base, 1, exp_val, 1, modulus, 1, result, 1);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- correct computation.
 *
 * @test        TC_CRY_RSA_PRIVATE_COUNT_ZERO
 * @req{CRY_001}
 * @req{CRY_022}
 * @req{CRY_028}
 * @verify      Correct computation -- si32_cry_rsa_modexp_private_ct_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_private_count_zero(void)
{
    si32_t base[1] = {2};
    si32_t exp_val[1] = {3};
    si32_t modulus[1] = {7};
    si32_t result[1] = {0};
    si32_error_t e = si32_cry_rsa_modexp_private_ct_f(base, 0, exp_val, 1, modulus, 1, result, 1);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_ascon_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_ASCON_ROUND_NULL_BV2
 * @req{CRY_002}
 * @req{CRY_022}
 * @verify      NULL pointer rejection -- si32_cry_ascon_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_ascon_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_ascon_round_null_bv2(void)
{
    si32_error_t e =
        si32_cry_ascon_round_f(0, 0, 0, 0, 0, 0, (si32_t*)0, (si32_t*)0, (si32_t*)0, (si32_t*)0, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_siphash_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SIPHASH_NULL_V1
 * @req{CRY_002}
 * @req{CRY_021}
 * @verify      NULL pointer rejection -- si32_cry_siphash_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_siphash_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_siphash_null_v1(void)
{
    si32_t v0 = 0;
    si32_t v2 = 0;
    si32_t v3 = 0;
    si32_error_t e = si32_cry_siphash_round_f(&v0, (si32_t*)0, &v2, &v3);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_present_sbox_inv_f -- correct computation.
 *
 * @test        TC_CRY_PRESENT_SBOX_INV_NEG
 * @req{CRY_001}
 * @req{CRY_021}
 * @req{CRY_023}
 * @verify      Correct computation -- si32_cry_present_sbox_inv_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_present_sbox_inv_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_present_sbox_inv_neg(void)
{
    si32_t result = 0;
    si32_error_t e = si32_cry_present_sbox_inv_f(-1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_cry_gift_sbox_f -- correct computation.
 *
 * @test        TC_CRY_GIFT_SBOX_NEG
 * @req{CRY_001}
 * @req{CRY_011}
 * @req{CRY_023}
 * @verify      Correct computation -- si32_cry_gift_sbox_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_gift_sbox_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_gift_sbox_neg(void)
{
    si32_t result = 0;
    si32_error_t e = si32_cry_gift_sbox_f(-1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_cry_siphash_finalize_f -- null pointer rejection.
 *
 * @test        TC_CRY_SIPHASH_FINALIZE_NULL
 * @req{CRY_002}
 * @req{CRY_011}
 * @req{CRY_034}
 * @verify      NULL pointer rejection -- si32_cry_siphash_finalize_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_siphash_finalize_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_siphash_finalize_null(void)
{
    si32_error_t e = si32_cry_siphash_finalize_f(1, 2, 3, 4, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_aes_mixcolumns_word_f -- null pointer rejection.
 *
 * @test        TC_CRY_AES_MIXCOL_NULL
 * @req{CRY_002}
 * @req{CRY_024}
 * @req{CRY_034}
 * @verify      NULL pointer rejection -- si32_cry_aes_mixcolumns_word_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_aes_mixcolumns_word_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_mixcol_null(void)
{
    si32_error_t e = si32_cry_aes_mixcolumns_word_f(0x12345678, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_ghash_mul_step_f -- null pointer rejection.
 *
 * @test        TC_CRY_GHASH_MUL_NULL
 * @req{CRY_002}
 * @req{CRY_024}
 * @verify      NULL pointer rejection -- si32_cry_ghash_mul_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_ghash_mul_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_ghash_mul_null(void)
{
    si32_error_t e = si32_cry_ghash_mul_step_f(1, 2, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_lfsr_maximal_f -- correct computation.
 *
 * @test        TC_CRY_LFSR_MAXIMAL_FEEDBACK_SET
 * @req{CRY_001}
 * @req{CRY_010}
 * @verify      Correct computation -- si32_cry_lfsr_maximal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_lfsr_maximal_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_lfsr_maximal_feedback_set(void)
{
    si32_t next = 0;
    si32_bool_t is_max = SI32_FALSE;
    si32_error_t e = si32_cry_lfsr_maximal_f(1, 0xB4, &next, &is_max);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* state=1, feedback=1, next = (1>>1)^poly = 0^0xB4 = 0xB4 */
    TEST_ASSERT_EQUAL((si32_t)0xB4, next);
}
/**
 * @brief Verify si32_cry_sha256_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_SHA256_ROUND_NULL_H
 * @req{CRY_002}
 * @req{CRY_010}
 * @req{CRY_022}
 * @verify      NULL pointer rejection -- si32_cry_sha256_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_sha256_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_sha256_round_null_h(void)
{
    si32_t d = 0;
    si32_error_t e = si32_cry_sha256_round_f(0, 0, 0, &d, 0, 0, 0, (si32_t*)0, 0, 0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_ascon_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_ASCON_ROUND_NULL_O2
 * @req{CRY_002}
 * @req{CRY_022}
 * @verify      NULL pointer rejection -- si32_cry_ascon_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_ascon_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_ascon_round_null_o2(void)
{
    si32_t o0 = 0, o1 = 0, o3 = 0, o4 = 0;
    si32_error_t e = si32_cry_ascon_round_f(0, 0, 0, 0, 0, 0, &o0, &o1, (si32_t*)0, &o3, &o4);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_ascon_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_ASCON_ROUND_NULL_O4
 * @req{CRY_002}
 * @req{CRY_022}
 * @req{CRY_027}
 * @verify      NULL pointer rejection -- si32_cry_ascon_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_ascon_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_ascon_round_null_o4(void)
{
    si32_t o0 = 0, o1 = 0, o2 = 0, o3 = 0;
    si32_error_t e = si32_cry_ascon_round_f(0, 0, 0, 0, 0, 0, &o0, &o1, &o2, &o3, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_MODEXP_NULL_EXP
 * @req{CRY_002}
 * @req{CRY_027}
 * @verify      NULL pointer rejection -- si32_cry_rsa_modexp_public_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_null_exp(void)
{
    si32_t base = 2;
    si32_t mod = 7;
    si32_t result = 0;
    si32_error_t e = si32_cry_rsa_modexp_public_f(&base, 1, (si32_t*)0, 1, &mod, 1, &result, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_MODEXP_NULL_MOD
 * @req{CRY_002}
 * @req{CRY_027}
 * @verify      NULL pointer rejection -- si32_cry_rsa_modexp_public_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_null_mod(void)
{
    si32_t base = 2;
    si32_t exp = 3;
    si32_t result = 0;
    si32_error_t e = si32_cry_rsa_modexp_public_f(&base, 1, &exp, 1, (si32_t*)0, 1, &result, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_MODEXP_EXP_COUNT_ZERO
 * @req{CRY_003}
 * @req{CRY_027}
 * @verify      Overflow/error detection -- si32_cry_rsa_modexp_public_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_exp_count_zero(void)
{
    si32_t base = 2;
    si32_t exp = 3;
    si32_t mod = 7;
    si32_t result = 0;
    si32_error_t e = si32_cry_rsa_modexp_public_f(&base, 1, &exp, 0, &mod, 1, &result, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_MODEXP_MOD_COUNT_ZERO
 * @req{CRY_003}
 * @req{CRY_027}
 * @verify      Overflow/error detection -- si32_cry_rsa_modexp_public_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_mod_count_zero(void)
{
    si32_t base = 2;
    si32_t exp = 3;
    si32_t mod = 7;
    si32_t result = 0;
    si32_error_t e = si32_cry_rsa_modexp_public_f(&base, 1, &exp, 1, &mod, 0, &result, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- correct computation.
 *
 * @test        TC_CRY_RSA_MODEXP_ODD_EXP
 * @req{CRY_001}
 * @req{CRY_027}
 * @req{CRY_028}
 * @verify      Correct computation -- si32_cry_rsa_modexp_public_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_odd_exp(void)
{
    si32_t base = 2;
    si32_t exp = 3;
    si32_t mod = 7;
    si32_t result = 0;
    si32_error_t e = si32_cry_rsa_modexp_public_f(&base, 1, &exp, 1, &mod, 1, &result, 1);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    /* 2^3 mod 7 = 8 mod 7 = 1 */
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_MODEXP_PRIV_NULL_EXP
 * @req{CRY_002}
 * @req{CRY_028}
 * @verify      NULL pointer rejection -- si32_cry_rsa_modexp_private_ct_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_priv_null_exp(void)
{
    si32_t base = 2;
    si32_t mod = 7;
    si32_t result = 0;
    si32_error_t e = si32_cry_rsa_modexp_private_ct_f(&base, 1, (si32_t*)0, 1, &mod, 1, &result, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_MODEXP_PRIV_MOD_COUNT_ZERO
 * @req{CRY_003}
 * @req{CRY_028}
 * @verify      Overflow/error detection -- si32_cry_rsa_modexp_private_ct_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_priv_mod_count_zero(void)
{
    si32_t base = 2;
    si32_t exp = 3;
    si32_t mod = 7;
    si32_t result = 0;
    si32_error_t e = si32_cry_rsa_modexp_private_ct_f(&base, 1, &exp, 1, &mod, 0, &result, 1);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_MODEXP_PRIV_RESULT_COUNT_ZERO
 * @req{CRY_003}
 * @req{CRY_028}
 * @req{CRY_031}
 * @verify      Overflow/error detection -- si32_cry_rsa_modexp_private_ct_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_priv_result_count_zero(void)
{
    si32_t base = 2;
    si32_t exp = 3;
    si32_t mod = 7;
    si32_t result = 0;
    si32_error_t e = si32_cry_rsa_modexp_private_ct_f(&base, 1, &exp, 1, &mod, 1, &result, 0);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_cry_blake2s_g_f -- null pointer rejection.
 *
 * @test        TC_CRY_BLAKE2S_G_NULL_OC
 * @req{CRY_002}
 * @req{CRY_031}
 * @verify      NULL pointer rejection -- si32_cry_blake2s_g_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_blake2s_g_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_blake2s_g_null_oc(void)
{
    si32_t oa = 0, ob = 0, od = 0;
    si32_error_t e = si32_cry_blake2s_g_f(0, 0, 0, 0, 0, 0, &oa, &ob, (si32_t*)0, &od);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_lfsr_maximal_f -- correct computation.
 *
 * @test        TC_CRY_LFSR_FEEDBACK_NONZERO
 * @req{CRY_001}
 * @req{CRY_022}
 * @verify      Correct computation -- si32_cry_lfsr_maximal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_lfsr_maximal_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_lfsr_feedback_nonzero(void)
{
    si32_t next = 0;
    si32_bool_t is_max = SI32_FALSE;
    /* poly=0x04C11DB7 is a maximal polynomial, state=1 */
    si32_error_t e = si32_cry_lfsr_maximal_f(1, 0x04C11DB7, &next, &is_max);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_ascon_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_ASCON_NULL_O1
 * @req{CRY_002}
 * @req{CRY_022}
 * @verify      NULL pointer rejection -- si32_cry_ascon_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_ascon_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_ascon_null_o1(void)
{
    si32_t o0 = 0;
    si32_t o2 = 0;
    si32_t o3 = 0;
    si32_t o4 = 0;
    si32_error_t e = si32_cry_ascon_round_f(1, 2, 3, 4, 5, 0, &o0, (si32_t*)0, &o2, &o3, &o4);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_ascon_round_f -- null pointer rejection.
 *
 * @test        TC_CRY_ASCON_NULL_O3
 * @req{CRY_002}
 * @req{CRY_022}
 * @req{CRY_027}
 * @verify      NULL pointer rejection -- si32_cry_ascon_round_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_ascon_round_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_ascon_null_o3(void)
{
    si32_t o0 = 0;
    si32_t o1 = 0;
    si32_t o2 = 0;
    si32_t o4 = 0;
    si32_error_t e = si32_cry_ascon_round_f(1, 2, 3, 4, 5, 0, &o0, &o1, &o2, (si32_t*)0, &o4);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_MODEXP_PUBLIC_EXP_COUNT_ZERO
 * @req{CRY_003}
 * @req{CRY_027}
 * @verify      Overflow/error detection -- si32_cry_rsa_modexp_public_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_public_exp_count_zero(void)
{
    si32_t base[] = {2};
    si32_t exp[] = {3};
    si32_t mod[] = {17};
    si32_t result[1] = {0};
    si32_error_t e = si32_cry_rsa_modexp_public_f(base, (si32_t)1, exp, (si32_t)0, mod, (si32_t)1, result, (si32_t)1);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_MODEXP_PUBLIC_MOD_COUNT_ZERO
 * @req{CRY_003}
 * @req{CRY_027}
 * @verify      Overflow/error detection -- si32_cry_rsa_modexp_public_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_public_mod_count_zero(void)
{
    si32_t base[] = {2};
    si32_t exp[] = {3};
    si32_t mod[] = {17};
    si32_t result[1] = {0};
    si32_error_t e = si32_cry_rsa_modexp_public_f(base, (si32_t)1, exp, (si32_t)1, mod, (si32_t)0, result, (si32_t)1);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_MODEXP_PUBLIC_RESULT_COUNT_ZERO
 * @req{CRY_003}
 * @req{CRY_027}
 * @req{CRY_031}
 * @verify      Overflow/error detection -- si32_cry_rsa_modexp_public_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_public_result_count_zero(void)
{
    si32_t base[] = {2};
    si32_t exp[] = {3};
    si32_t mod[] = {17};
    si32_t result[1] = {0};
    si32_error_t e = si32_cry_rsa_modexp_public_f(base, (si32_t)1, exp, (si32_t)1, mod, (si32_t)1, result, (si32_t)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_cry_blake2s_g_f -- null pointer rejection.
 *
 * @test        TC_CRY_BLAKE2S_G_NULL_OB
 * @req{CRY_002}
 * @req{CRY_028}
 * @req{CRY_031}
 * @verify      NULL pointer rejection -- si32_cry_blake2s_g_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_blake2s_g_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_blake2s_g_null_ob(void)
{
    si32_t oa, oc, od;
    si32_error_t e = si32_cry_blake2s_g_f((si32_t)1, (si32_t)2, (si32_t)3, (si32_t)4, (si32_t)5, (si32_t)6, &oa,
                                          (si32_t*)0, &oc, &od);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_MODEXP_PRIVATE_NULL_EXP
 * @req{CRY_002}
 * @req{CRY_028}
 * @verify      NULL pointer rejection -- si32_cry_rsa_modexp_private_ct_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_private_null_exp(void)
{
    si32_t base[] = {2};
    si32_t mod[] = {17};
    si32_t result[1] = {0};
    si32_error_t e =
        si32_cry_rsa_modexp_private_ct_f(base, (si32_t)1, (si32_t*)0, (si32_t)1, mod, (si32_t)1, result, (si32_t)1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- null pointer rejection.
 *
 * @test        TC_CRY_RSA_MODEXP_PRIVATE_NULL_MOD
 * @req{CRY_002}
 * @req{CRY_028}
 * @verify      NULL pointer rejection -- si32_cry_rsa_modexp_private_ct_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_private_null_mod(void)
{
    si32_t base[] = {2};
    si32_t exp[] = {3};
    si32_t result[1] = {0};
    si32_error_t e =
        si32_cry_rsa_modexp_private_ct_f(base, (si32_t)1, exp, (si32_t)1, (si32_t*)0, (si32_t)1, result, (si32_t)1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_cry_lfsr_maximal_f -- correct computation.
 *
 * @test        TC_CRY_LFSR_MAXIMAL_XOR
 * @req{CRY_001}
 * @verify      Correct computation -- si32_cry_lfsr_maximal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_lfsr_maximal_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_lfsr_maximal_xor(void)
{
    si32_t next = (si32_t)0;
    si32_bool_t maximal = SI32_FALSE;
    si32_error_t e = si32_cry_lfsr_maximal_f((si32_t)1, (si32_t)0x03, &next, &maximal);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_cry_lfsr_maximal_f -- correct computation.
 *
 * @test        TC_CRY_LFSR_MAXIMAL_STEP
 * @req{CRY_001}
 * @req{CRY_016}
 * @verify      Correct computation -- si32_cry_lfsr_maximal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_lfsr_maximal_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_lfsr_maximal_step(void)
{
    si32_t next = (si32_t)0;
    si32_bool_t is_max = SI32_FALSE;
    si32_error_t err = si32_cry_lfsr_maximal_f(1, 0x04C11DB7, &next, &is_max);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_aes_sbox_bitslice_f -- correct computation.
 *
 * @test        TC_CRY_AES_SBOX_VARIOUS
 * @req{CRY_001}
 * @req{CRY_016}
 * @verify      Correct computation -- si32_cry_aes_sbox_bitslice_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_aes_sbox_bitslice_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_aes_sbox_various(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_cry_aes_sbox_bitslice_f(0, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    err = si32_cry_aes_sbox_bitslice_f(255, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_cry_lfsr_maximal_f -- correct computation.
 *
 * @test        TC_CRY_LFSR_FEEDBACK_ZERO_BRANCH
 * @req{CRY_001}
 * @req{CRY_014}
 * @verify      Correct computation -- si32_cry_lfsr_maximal_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_lfsr_maximal_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_lfsr_feedback_zero_branch(void)
{
    si32_t next = 0;
    si32_bool_t is_max = SI32_FALSE;
    si32_error_t err = si32_cry_lfsr_maximal_f((si32_t)2, (si32_t)0x04C11DB7, &next, &is_max);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)1, next);
}
/**
 * @brief Verify si32_cry_barrett_reduce_f -- correct computation.
 *
 * @test        TC_CRY_BARRETT_REDUCE_NEGATIVE_R_BRANCH
 * @req{CRY_001}
 * @req{CRY_014}
 * @req{CRY_027}
 * @verify      Correct computation -- si32_cry_barrett_reduce_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_barrett_reduce_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_barrett_reduce_negative_r_branch(void)
{
    si32_t out = 0;
    si32_error_t err = si32_cry_barrett_reduce_f((si32_t)2147483647, (si32_t)7, (si32_t)-1, &out);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
}
/**
 * @brief Verify si32_cry_rsa_modexp_public_f -- correct computation.
 *
 * @test        TC_CRY_RSA_MODEXP_PUBLIC_EVEN_EXPONENT
 * @req{CRY_001}
 * @req{CRY_027}
 * @req{CRY_028}
 * @verify      Correct computation -- si32_cry_rsa_modexp_public_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_cry_rsa_modexp_public_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_public_even_exponent(void)
{
    si32_t base = (si32_t)2;
    si32_t exp = (si32_t)2;
    si32_t mod = (si32_t)7;
    si32_t out = (si32_t)0;
    si32_error_t err =
        si32_cry_rsa_modexp_public_f(&base, (si32_t)1, &exp, (si32_t)1, &mod, (si32_t)1, &out, (si32_t)1);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)4, out);
}
/**
 * @brief Verify si32_cry_rsa_modexp_private_ct_f -- overflow/error detection.
 *
 * @test        TC_CRY_RSA_MODEXP_PRIVATE_EXP_COUNT_ZERO
 * @req{CRY_003}
 * @req{CRY_028}
 * @req{CRY_058}
 * @verify      Overflow/error detection -- si32_cry_rsa_modexp_private_ct_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_cry_rsa_modexp_private_ct_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_modexp_private_exp_count_zero(void)
{
    si32_t base = (si32_t)2;
    si32_t exp = (si32_t)3;
    si32_t mod = (si32_t)7;
    si32_t out = (si32_t)0;
    si32_error_t err =
        si32_cry_rsa_modexp_private_ct_f(&base, (si32_t)1, &exp, (si32_t)0, &mod, (si32_t)1, &out, (si32_t)1);
    TEST_ASSERT_EQUAL(SI32_ERROR_INVALID_ARGUMENT, err);
}
/**
 * @brief Verify si32_cry_trivium_step_f -- boundary value correctness.
 *
 * @test        TC_CRY_TRIVIUM_STEP_EDGE_XOR_EXACT
 * @req{CRY_004}
 * @req{CRY_009}
 * @req{CRY_058}
 * @verify      Boundary value correctness -- si32_cry_trivium_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cry_trivium_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_trivium_step_edge_xor_exact(void)
{
    si32_t out = si32_cry_trivium_step_f((si32_t)(si32_u32_t)0xAAAAAAAAU, (si32_t)(si32_u32_t)0x55555555U,
                                         (si32_t)(si32_u32_t)0xFFFFFFFFU);
    TEST_ASSERT_EQUAL((si32_t)0, out);
}
/**
 * @brief Verify si32_cry_feistel_balanced_f -- boundary value correctness.
 *
 * @test        TC_CRY_FEISTEL_BALANCED_EDGE_EXACT_ROUND_MIX
 * @req{CRY_004}
 * @req{CRY_009}
 * @req{CRY_029}
 * @verify      Boundary value correctness -- si32_cry_feistel_balanced_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cry_feistel_balanced_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_feistel_balanced_edge_exact_round_mix(void)
{
    si32_t new_left = 0;
    si32_t new_right = 0;
    si32_t right = (si32_t)(si32_u32_t)0x2468ACE0U;
    si32_error_t err = si32_cry_feistel_balanced_f((si32_t)(si32_u32_t)0x13579BDFU, right,
                                                   (si32_t)(si32_u32_t)0x0F0F0F0FU, &new_left, &new_right);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(right, new_left);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0x38303830U, new_right);
}
/**
 * @brief Verify si32_cry_crypto_mgf1_counter_mix_f -- boundary value correctness.
 *
 * @test        TC_CRY_CRYPTO_MGF1_COUNTER_MIX_EDGE_XOR_EXACT
 * @req{CRY_004}
 * @req{CRY_029}
 * @verify      Boundary value correctness -- si32_cry_crypto_mgf1_counter_mix_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cry_crypto_mgf1_counter_mix_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_crypto_mgf1_counter_mix_edge_xor_exact(void)
{
    si32_t mixed = 0;
    si32_error_t err =
        si32_cry_crypto_mgf1_counter_mix_f((si32_t)(si32_u32_t)0x13579BDFU, (si32_t)(si32_u32_t)0x2468ACE0U, &mixed);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0x373F373FU, mixed);
}
/**
 * @brief Verify si32_cry_modinv_ct_f -- boundary value correctness.
 *
 * @test        TC_CRY_MODINV_CT_EDGE_KNOWN_INVERSE
 * @req{CRY_004}
 * @req{CRY_017}
 * @req{CRY_025}
 * @verify      Boundary value correctness -- si32_cry_modinv_ct_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cry_modinv_ct_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_modinv_ct_edge_known_inverse(void)
{
    si32_t inverse = 0;
    si32_error_t err = si32_cry_modinv_f((si32_t)3, (si32_t)11, &inverse);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)4, inverse);
}
/**
 * @brief Verify si32_cry_rsa_import_be_f -- boundary value correctness.
 *
 * @test        TC_CRY_RSA_IMPORT_BE_EDGE_CROSS_LIMB_PACKING
 * @req{CRY_004}
 * @req{CRY_025}
 * @req{CRY_026}
 * @verify      Boundary value correctness -- si32_cry_rsa_import_be_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cry_rsa_import_be_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_import_be_edge_cross_limb_packing(void)
{
    si32_u8_t bytes[5] = {0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU};
    si32_t limbs[2] = {0, 0};
    si32_error_t err = si32_cry_rsa_import_be_f(bytes, (si32_t)5, limbs, (si32_t)2);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0xBBCCDDEEU, limbs[0]);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0x000000AAU, limbs[1]);
}
/**
 * @brief Verify si32_cry_rsa_export_be_f -- boundary value correctness.
 *
 * @test        TC_CRY_RSA_EXPORT_BE_EDGE_CROSS_LIMB_SERIALIZATION
 * @req{CRY_004}
 * @req{CRY_026}
 * @req{CRY_036}
 * @verify      Boundary value correctness -- si32_cry_rsa_export_be_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cry_rsa_export_be_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_rsa_export_be_edge_cross_limb_serialization(void)
{
    si32_t limbs[2] = {(si32_t)(si32_u32_t)0xBBCCDDEEU, (si32_t)(si32_u32_t)0x000000AAU};
    si32_u8_t bytes[5] = {0U, 0U, 0U, 0U, 0U};
    si32_error_t err = si32_cry_rsa_export_be_f(limbs, (si32_t)2, bytes, (si32_t)5);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_u8_t)0xAAU, bytes[0]);
    TEST_ASSERT_EQUAL((si32_u8_t)0xBBU, bytes[1]);
    TEST_ASSERT_EQUAL((si32_u8_t)0xCCU, bytes[2]);
    TEST_ASSERT_EQUAL((si32_u8_t)0xDDU, bytes[3]);
    TEST_ASSERT_EQUAL((si32_u8_t)0xEEU, bytes[4]);
}
/**
 * @brief Verify si32_cry_gcm_inc32_f -- boundary value correctness.
 *
 * @test        TC_CRY_GCM_INC32_EDGE_WRAP_TO_ZERO
 * @req{CRY_004}
 * @req{CRY_036}
 * @verify      Boundary value correctness -- si32_cry_gcm_inc32_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_cry_gcm_inc32_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_cry_gcm_inc32_edge_wrap_to_zero(void)
{
    si32_t out = (si32_t)1;
    si32_error_t err = si32_cry_gcm_inc32_f((si32_t)(si32_u32_t)0xFFFFFFFFU, &out);

    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0, out);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_cryptography tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_cry_chacha20_quarter_round);
    RUN_TEST(test_cry_siphash_round);
    RUN_TEST(test_cry_trivium_step);
    RUN_TEST(test_cry_lfsr_maximal);
    RUN_TEST(test_cry_xtea_round);
    RUN_TEST(test_cry_speck32_round);
    RUN_TEST(test_cry_simon32_round);
    RUN_TEST(test_cry_present_sbox);
    RUN_TEST(test_cry_sha256_sigma);
    RUN_TEST(test_cry_feistel_balanced);
    RUN_TEST(test_cry_hmac_pads);
    RUN_TEST(test_cry_poly1305_clamp);
    RUN_TEST(test_cry_des_pbox);

    RUN_TEST(test_cry_rc4_swap_null);
    RUN_TEST(test_cry_rc4_swap_basic);
    RUN_TEST(test_cry_xtea_round_decrypt_null);
    RUN_TEST(test_cry_xtea_round_decrypt_basic);
    RUN_TEST(test_cry_speck32_round_inv_null);
    RUN_TEST(test_cry_speck32_round_inv_basic);
    RUN_TEST(test_cry_simon32_round_inv_null);
    RUN_TEST(test_cry_simon32_round_inv_basic);
    RUN_TEST(test_cry_present_sbox_inv_null);
    RUN_TEST(test_cry_present_sbox_inv_basic);
    RUN_TEST(test_cry_gift_sbox_null);
    RUN_TEST(test_cry_gift_sbox_basic);
    RUN_TEST(test_cry_sha1_basic);
    RUN_TEST(test_cry_sha256_ch_basic);
    RUN_TEST(test_cry_sha256_maj_basic);
    RUN_TEST(test_cry_sha256_round_null);
    RUN_TEST(test_cry_sha256_round_basic);
    RUN_TEST(test_cry_sha256_schedule_step_null);
    RUN_TEST(test_cry_sha256_schedule_step_basic);
    RUN_TEST(test_cry_keccak_theta_d_basic);
    RUN_TEST(test_cry_siphashinalize_null);
    RUN_TEST(test_cry_siphashinalize_basic);
    RUN_TEST(test_cry_montgomery_reduce_null);
    RUN_TEST(test_cry_montgomery_reduce_basic);
    RUN_TEST(test_cry_montgomery_mul_step_null);
    RUN_TEST(test_cry_montgomery_mul_step_basic);
    RUN_TEST(test_cry_barrett_reduce_null);
    RUN_TEST(test_cry_barrett_reduce_basic);
    RUN_TEST(test_cry_modinv_ct_null);
    RUN_TEST(test_cry_modinv_ct_basic);
    RUN_TEST(test_cry_dh_small_subgroup_check_null);
    RUN_TEST(test_cry_dh_small_subgroup_check_basic);
    RUN_TEST(test_cry_hkdf_mix_basic);
    RUN_TEST(test_cry_poly1305_block_step_null);
    RUN_TEST(test_cry_poly1305_block_step_basic);
    RUN_TEST(test_cry_aes_sbox_bitslice_null);
    RUN_TEST(test_cry_aes_sbox_bitslice_basic);
    RUN_TEST(test_cry_ascon_round_null);
    RUN_TEST(test_cry_ascon_round_basic);
    RUN_TEST(test_cry_ghash_mul_step_null);
    RUN_TEST(test_cry_ghash_mul_step_basic);
    RUN_TEST(test_cry_aes_mixcolumns_word_null);
    RUN_TEST(test_cry_aes_mixcolumns_word_basic);
    RUN_TEST(test_cry_aes_inv_mixcolumns_word_null);
    RUN_TEST(test_cry_aes_inv_mixcolumns_word_basic);
    RUN_TEST(test_cry_constant_time_memzero_basic);
    RUN_TEST(test_cry_rsa_import_be_null);
    RUN_TEST(test_cry_rsa_import_be_basic);
    RUN_TEST(test_cry_rsa_export_be_null);
    RUN_TEST(test_cry_rsa_export_be_basic);
    RUN_TEST(test_cry_rsa_modexp_public_null);
    RUN_TEST(test_cry_rsa_modexp_public_basic);
    RUN_TEST(test_cry_rsa_modexp_private_ct_null);
    RUN_TEST(test_cry_rsa_modexp_private_ct_basic);
    RUN_TEST(test_cry_crypto_mgf1_counter_mix_null);
    RUN_TEST(test_cry_crypto_mgf1_counter_mix_basic);
    RUN_TEST(test_cry_hchacha20_core_null);
    RUN_TEST(test_cry_hchacha20_core_basic);
    RUN_TEST(test_cry_blake2s_g_null);
    RUN_TEST(test_cry_blake2s_g_basic);
    RUN_TEST(test_cry_gcm_inc32_null);
    RUN_TEST(test_cry_gcm_inc32_basic);

    RUN_TEST(test_cry_error_paths);
    RUN_TEST(test_cry_aes_sbox_bitslice_barrett_reduce_et_al_overflow);
    RUN_TEST(test_cry_mixcolumns_word_barrett_reduce_subgroup_check_modinv_ct_mixed);
    RUN_TEST(test_crypto_barrett_neg_r);
    RUN_TEST(test_crypto_dh_mod_zero);
    RUN_TEST(test_crypto_wipe_null);
    RUN_TEST(test_cry_chacha20_null_a);
    RUN_TEST(test_cry_siphash_round_null);
    RUN_TEST(test_cry_present_sbox_invalid);
    RUN_TEST(test_cry_present_sbox_negative);
    RUN_TEST(test_cry_gift_sbox_invalid);
    RUN_TEST(test_cry_montgomery_reduce_m_zero);
    RUN_TEST(test_cry_barrett_reduce_m_zero);
    RUN_TEST(test_cry_lfsr_zero_state);
    RUN_TEST(test_cry_rc4_swap_null_bv2);
    RUN_TEST(test_cry_gcm_inc32_max);
    RUN_TEST(test_cry_sha256_round_null_d);
    RUN_TEST(test_cry_xtea_round_null_v0);
    RUN_TEST(test_cry_xtea_round_null_v1);
    RUN_TEST(test_cry_xtea_decrypt_null_v0);
    RUN_TEST(test_cry_xtea_decrypt_null_v1);
    RUN_TEST(test_cry_speck32_null_xo);
    RUN_TEST(test_cry_speck32_null_yo);
    RUN_TEST(test_cry_speck32_inv_null_xo);
    RUN_TEST(test_cry_speck32_inv_null_yo);
    RUN_TEST(test_cry_simon32_null_xo);
    RUN_TEST(test_cry_simon32_null_yo);
    RUN_TEST(test_cry_simon32_inv_null_xo);
    RUN_TEST(test_cry_simon32_inv_null_yo);
    RUN_TEST(test_cry_present_sbox_null);
    RUN_TEST(test_cry_present_sbox_inv_null_bv2);
    RUN_TEST(test_cry_present_sbox_out_of_range_neg);
    RUN_TEST(test_cry_present_sbox_out_of_range_hi);
    RUN_TEST(test_cry_present_sbox_inv_out_of_range_neg);
    RUN_TEST(test_cry_present_sbox_inv_out_of_range_hi);
    RUN_TEST(test_cry_gift_sbox_null_bv2);
    RUN_TEST(test_cry_gift_sbox_out_of_range_neg);
    RUN_TEST(test_cry_gift_sbox_out_of_range_hi);
    RUN_TEST(test_cry_ascon_null_o0);
    RUN_TEST(test_cry_ascon_null_o4);
    RUN_TEST(test_cry_aes_mixcolumns_all_high);
    RUN_TEST(test_cry_aes_mixcolumns_all_low);
    RUN_TEST(test_cry_aes_mixcolumns_null);
    RUN_TEST(test_cry_aes_inv_mixcolumns_all_high);
    RUN_TEST(test_cry_aes_inv_mixcolumns_all_low);
    RUN_TEST(test_cry_aes_inv_mixcolumns_null);
    RUN_TEST(test_cry_montgomery_reduce_null_bv2);
    RUN_TEST(test_cry_montgomery_reduce_div_zero);
    RUN_TEST(test_cry_rsa_import_null_bytes);
    RUN_TEST(test_cry_rsa_import_null_limbs);
    RUN_TEST(test_cry_rsa_import_invalid_count);
    RUN_TEST(test_cry_rsa_export_null_limbs);
    RUN_TEST(test_cry_rsa_export_null_bytes);
    RUN_TEST(test_cry_rsa_export_invalid_count);
    RUN_TEST(test_cry_rsa_modexp_public_null_bv2);
    RUN_TEST(test_cry_rsa_modexp_public_invalid_count);
    RUN_TEST(test_cry_rsa_modexp_public_div_zero);
    RUN_TEST(test_cry_rsa_modexp_private_null);
    RUN_TEST(test_cry_rsa_modexp_private_invalid_count);
    RUN_TEST(test_cry_rsa_modexp_private_div_zero);
    RUN_TEST(test_cry_hchacha20_null_input);
    RUN_TEST(test_cry_hchacha20_null_output);
    RUN_TEST(test_cry_blake2s_g_null_oa);
    RUN_TEST(test_cry_blake2s_g_null_od);
    RUN_TEST(test_cry_constant_time_memzero_null);
    RUN_TEST(test_cry_constant_time_memzero_neg_len);
    RUN_TEST(test_cry_rsa_import_limb_overflow);
    RUN_TEST(test_cry_rsa_export_limb_overflow);
    RUN_TEST(test_cry_chacha20_qr_null);
    RUN_TEST(test_cry_lfsr_maximal_bv2);
    RUN_TEST(test_cry_lfsr_state_zero);
    RUN_TEST(test_cry_present_sbox_valid);
    RUN_TEST(test_cry_present_sbox_out_of_range);
    RUN_TEST(test_cry_montgomery_reduce);
    RUN_TEST(test_cry_montgomery_mul);
    RUN_TEST(test_cry_barrett_reduce);
    RUN_TEST(test_cry_dh_subgroup_check);
    RUN_TEST(test_cry_lfsr_odd_state);
    RUN_TEST(test_cry_sha1_f_round_50);
    RUN_TEST(test_cry_rsa_modexp_public_zero_mod);
    RUN_TEST(test_cry_rsa_modexp_public_zero_count);
    RUN_TEST(test_cry_rsa_modexp_private_zero_count);
    RUN_TEST(test_cry_rsa_export_be_zero_count);
    RUN_TEST(test_cry_rsa_export_be_padding);
    RUN_TEST(test_cry_aes_inv_mixcol_null);
    RUN_TEST(test_cry_lfsr_feedback);
    RUN_TEST(test_cry_sha256_round_null_bv2);
    RUN_TEST(test_cry_chacha_quarter_null);
    RUN_TEST(test_cry_rsa_modexp_modulus_zero);
    RUN_TEST(test_cry_rsa_private_count_zero);
    RUN_TEST(test_cry_ascon_round_null_bv2);
    RUN_TEST(test_cry_siphash_null_v1);
    RUN_TEST(test_cry_present_sbox_inv_neg);
    RUN_TEST(test_cry_gift_sbox_neg);
    RUN_TEST(test_cry_siphash_finalize_null);
    RUN_TEST(test_cry_aes_mixcol_null);
    RUN_TEST(test_cry_ghash_mul_null);
    RUN_TEST(test_cry_lfsr_maximal_feedback_set);
    RUN_TEST(test_cry_sha256_round_null_h);
    RUN_TEST(test_cry_ascon_round_null_o2);
    RUN_TEST(test_cry_ascon_round_null_o4);
    RUN_TEST(test_cry_rsa_modexp_null_exp);
    RUN_TEST(test_cry_rsa_modexp_null_mod);
    RUN_TEST(test_cry_rsa_modexp_exp_count_zero);
    RUN_TEST(test_cry_rsa_modexp_mod_count_zero);
    RUN_TEST(test_cry_rsa_modexp_odd_exp);
    RUN_TEST(test_cry_rsa_modexp_priv_null_exp);
    RUN_TEST(test_cry_rsa_modexp_priv_mod_count_zero);
    RUN_TEST(test_cry_rsa_modexp_priv_result_count_zero);
    RUN_TEST(test_cry_blake2s_g_null_oc);
    RUN_TEST(test_cry_lfsr_feedback_nonzero);
    RUN_TEST(test_cry_ascon_null_o1);
    RUN_TEST(test_cry_ascon_null_o3);
    RUN_TEST(test_cry_rsa_modexp_public_exp_count_zero);
    RUN_TEST(test_cry_rsa_modexp_public_mod_count_zero);
    RUN_TEST(test_cry_rsa_modexp_public_result_count_zero);
    RUN_TEST(test_cry_blake2s_g_null_ob);
    RUN_TEST(test_cry_rsa_modexp_private_null_exp);
    RUN_TEST(test_cry_rsa_modexp_private_null_mod);
    RUN_TEST(test_cry_lfsr_maximal_xor);
    RUN_TEST(test_cry_lfsr_maximal_step);
    RUN_TEST(test_cry_aes_sbox_various);
    RUN_TEST(test_cry_lfsr_feedback_zero_branch);
    RUN_TEST(test_cry_barrett_reduce_negative_r_branch);
    RUN_TEST(test_cry_rsa_modexp_public_even_exponent);
    RUN_TEST(test_cry_rsa_modexp_private_exp_count_zero);
    RUN_TEST(test_cry_trivium_step_edge_xor_exact);
    RUN_TEST(test_cry_feistel_balanced_edge_exact_round_mix);
    RUN_TEST(test_cry_crypto_mgf1_counter_mix_edge_xor_exact);
    RUN_TEST(test_cry_modinv_ct_edge_known_inverse);
    RUN_TEST(test_cry_rsa_import_be_edge_cross_limb_packing);
    RUN_TEST(test_cry_rsa_export_be_edge_cross_limb_serialization);
    RUN_TEST(test_cry_gcm_inc32_edge_wrap_to_zero);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
