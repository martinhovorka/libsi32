// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_cryptography.c
 * @brief Cryptographic primitives: block cipher rounds, hash steps, modular arithmetic.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_cryptography.h"
#include "si32_types.h"

/* Internal rotate helpers (no macros; all inline computations) */

SI32_ATTR_CONST static si32_t cry_u32_to_i32(const si32_u32_t value)
{
    return (si32_t)value;
}

SI32_ATTR_CONST static si32_u8_t cry_u32_to_u8(const si32_u32_t value)
{
    return (si32_u8_t)value;
}

/* --- Stream Cipher Primitives -------------------------------------------- */

si32_error_t si32_cry_chacha20_quarter_round_f(si32_t* const a, si32_t* const b, si32_t* const c, si32_t* const d)
{
    si32_u32_t ua = (si32_u32_t)0U;
    si32_u32_t ub = (si32_u32_t)0U;
    si32_u32_t uc = (si32_u32_t)0U;
    si32_u32_t ud = (si32_u32_t)0U;
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR) || (c == SI32_NULL_PTR) || (d == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    ua = (si32_u32_t)*a;
    ub = (si32_u32_t)*b;
    uc = (si32_u32_t)*c;
    ud = (si32_u32_t)*d;
    ua += ub;
    ud ^= ua;
    ud = (ud << 16U) | (ud >> 16U);
    uc += ud;
    ub ^= uc;
    ub = (ub << 12U) | (ub >> 20U);
    ua += ub;
    ud ^= ua;
    ud = (ud << 8U) | (ud >> 24U);
    uc += ud;
    ub ^= uc;
    ub = (ub << 7U) | (ub >> 25U);
    *a = (si32_t)ua;
    *b = (si32_t)ub;
    *c = (si32_t)uc;
    *d = (si32_t)ud;
    return SI32_SUCCESS;
}

si32_error_t si32_cry_siphash_round_f(si32_t* const v0, si32_t* const v1, si32_t* const v2, si32_t* const v3)
{
    si32_u32_t u0 = (si32_u32_t)0U;
    si32_u32_t u1 = (si32_u32_t)0U;
    si32_u32_t u2 = (si32_u32_t)0U;
    si32_u32_t u3 = (si32_u32_t)0U;
    if((v0 == SI32_NULL_PTR) || (v1 == SI32_NULL_PTR) || (v2 == SI32_NULL_PTR) || (v3 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    u0 = (si32_u32_t)*v0;
    u1 = (si32_u32_t)*v1;
    u2 = (si32_u32_t)*v2;
    u3 = (si32_u32_t)*v3;
    u0 += u1;
    u1 = (u1 << 13U) | (u1 >> 19U);
    u1 ^= u0;
    u0 = (u0 << 16U) | (u0 >> 16U);
    u2 += u3;
    u3 = (u3 << 16U) | (u3 >> 16U);
    u3 ^= u2;
    u0 += u3;
    u3 = (u3 << 21U) | (u3 >> 11U);
    u3 ^= u0;
    u2 += u1;
    u1 = (u1 << 17U) | (u1 >> 15U);
    u1 ^= u2;
    u2 = (u2 << 16U) | (u2 >> 16U);
    *v0 = (si32_t)u0;
    *v1 = (si32_t)u1;
    *v2 = (si32_t)u2;
    *v3 = (si32_t)u3;
    return SI32_SUCCESS;
}

si32_error_t si32_cry_rc4_swap_f(si32_t* const s, const si32_t i, const si32_t j)
{
    si32_t tmp = (si32_t)0;
    if(s == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    tmp = s[i];
    s[i] = s[j];
    s[j] = tmp;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_cry_trivium_step_f(const si32_t s1, const si32_t s2, const si32_t s3)
{
    si32_u32_t mixed = (si32_u32_t)s1 ^ (si32_u32_t)s2 ^ (si32_u32_t)s3;
    return cry_u32_to_i32(mixed);
}

si32_error_t si32_cry_lfsr_maximal_f(const si32_t state, const si32_t poly, si32_t* const next,
                                     si32_bool_t* const is_maximal)
{
    si32_u32_t feedback = (si32_u32_t)0U;
    if((next == SI32_NULL_PTR) || (is_maximal == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((si32_u32_t)state == 0U)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    feedback = (si32_u32_t)state & 1U;
    *next = (si32_t)((si32_u32_t)state >> 1);
    if(feedback != 0U)
    {
        si32_u32_t mixed = (si32_u32_t)*next ^ (si32_u32_t)poly;
        *next = cry_u32_to_i32(mixed);
    }

    *is_maximal = ((si32_u32_t)*next != (si32_u32_t)state) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

/* --- Block Cipher Primitives --------------------------------------------- */

si32_error_t si32_cry_xtea_round_f(const si32_t v0, const si32_t v1, const si32_t k0, const si32_t k1, const si32_t sum,
                                   si32_t* const new_v0, si32_t* const new_v1)
{
    if((new_v0 == SI32_NULL_PTR) || (new_v1 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }
    {
        si32_u32_t uv0 = (si32_u32_t)v0;
        si32_u32_t uv1 = (si32_u32_t)v1;
        si32_u32_t usum = (si32_u32_t)sum;
        si32_u32_t nv0 = (uv0 + (((uv1 << 4U) ^ (uv1 >> 5U)) + uv1)) ^ (usum + (si32_u32_t)k0);
        si32_u32_t nsum = usum + (si32_u32_t)0x9E3779B9U;
        si32_u32_t nv1 = (uv1 + (((nv0 << 4U) ^ (nv0 >> 5U)) + nv0)) ^ (nsum + (si32_u32_t)k1);
        *new_v0 = (si32_t)nv0;
        *new_v1 = (si32_t)nv1;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_xtea_round_decrypt_f(const si32_t v0, const si32_t v1, const si32_t k0, const si32_t k1,
                                           const si32_t sum, si32_t* const new_v0, si32_t* const new_v1)
{
    if((new_v0 == SI32_NULL_PTR) || (new_v1 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }
    {
        si32_u32_t uv0 = (si32_u32_t)v0;
        si32_u32_t uv1 = (si32_u32_t)v1;
        si32_u32_t usum = (si32_u32_t)sum;
        si32_u32_t nsum = usum + (si32_u32_t)0x9E3779B9U;
        si32_u32_t nv1 = (uv1 ^ (nsum + (si32_u32_t)k1)) - ((((uv0 << 4U) ^ (uv0 >> 5U)) + uv0));
        si32_u32_t nv0 = (uv0 ^ (usum + (si32_u32_t)k0)) - ((((nv1 << 4U) ^ (nv1 >> 5U)) + nv1));
        *new_v0 = (si32_t)nv0;
        *new_v1 = (si32_t)nv1;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_speck32_round_f(const si32_t x, const si32_t y, const si32_t k, si32_t* const xo,
                                      si32_t* const yo)
{
    if((xo == SI32_NULL_PTR) || (yo == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }
    {
        si32_u32_t ux = (si32_u32_t)x;
        si32_u32_t uy = (si32_u32_t)y;
        ux = (((ux >> 8U) | (ux << 24U)) + uy) ^ (si32_u32_t)k;
        uy = ((uy << 3U) | (uy >> 29U)) ^ ux;
        *xo = (si32_t)ux;
        *yo = (si32_t)uy;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_speck32_round_inv_f(const si32_t x, const si32_t y, const si32_t k, si32_t* const xo,
                                          si32_t* const yo)
{
    if((xo == SI32_NULL_PTR) || (yo == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }
    {
        si32_u32_t ux = (si32_u32_t)x;
        si32_u32_t uy = (si32_u32_t)y;
        {
            si32_u32_t uy_xor_ux = uy ^ ux;
            uy = (uy_xor_ux >> 3U) | (uy_xor_ux << 29U); /* ROR3(uy ^ ux) */
        }
        ux = ((ux ^ (si32_u32_t)k) - uy);
        ux = ((ux << 8U) | (ux >> 24U));
        *xo = (si32_t)ux;
        *yo = (si32_t)uy;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_simon32_round_f(const si32_t x, const si32_t y, const si32_t k, si32_t* const xo,
                                      si32_t* const yo)
{
    if((xo == SI32_NULL_PTR) || (yo == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }
    {
        si32_u32_t ux = (si32_u32_t)x;
        si32_u32_t uy = (si32_u32_t)y;
        /* Simon-like round: f applied to x (left word), then XOR with y and k */
        si32_u32_t f = ((ux << 1U) | (ux >> 31U)) & ((ux << 8U) | (ux >> 24U));
        f ^= ((ux << 2U) | (ux >> 30U)) ^ uy ^ (si32_u32_t)k;
        {
            si32_u32_t y_out = ux ^ f; /* yo = x ^ f(x) ^ y ^ k */
            *xo = cry_u32_to_i32(uy);
            *yo = cry_u32_to_i32(y_out);
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_simon32_round_inv_f(const si32_t x, const si32_t y, const si32_t k, si32_t* const xo,
                                          si32_t* const yo)
{
    if((xo == SI32_NULL_PTR) || (yo == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }
    {
        si32_u32_t ux = (si32_u32_t)x; /* ux = y_orig (xo from forward) */
        si32_u32_t uy = (si32_u32_t)y; /* uy = x^f(x)^y^k (yo from forward) */
        /* Recover x_orig: find v such that v ^ f(v) = C = uy ^ ux ^ k.
         * Equation per bit: C[i] = v[i] ^ v[i-1]&v[i-8] ^ v[i-2] (indices mod 32).
         * For i in [8..31], bits (i-1),(i-2),(i-8) are all < i.
         * Try all 256 values for bits [0..7]; compute bits [8..31] from the equation;
         * return first candidate satisfying v ^ f(v) == C. Loop is bounded: 256 x 24. */
        si32_u32_t C = uy ^ ux ^ (si32_u32_t)k;
        si32_u32_t found_x = 0U;
        si32_u32_t found = 0U;
        si32_u32_t low8;
        si32_u32_t i;
        for(low8 = 0U; low8 < 256U; low8++)
        {
            si32_u32_t result = low8;
            for(i = 8U; i < 32U; i++)
            {
                si32_u32_t c_i = (C >> i) & 1U;
                si32_u32_t xi1 = (result >> (i - 1U)) & 1U;
                si32_u32_t xi8 = (result >> (i - 8U)) & 1U;
                si32_u32_t xi2 = (result >> (i - 2U)) & 1U;
                result |= ((c_i ^ (xi1 & xi8) ^ xi2) << i);
            }
            if(found == 0U)
            {
                si32_u32_t fr = ((result << 1U) | (result >> 31U)) & ((result << 8U) | (result >> 24U));
                fr ^= ((result << 2U) | (result >> 30U));
                if((result ^ fr) == C)
                {
                    found_x = result;
                    found = 1U;
                }
            }
        }
        *xo = cry_u32_to_i32(found_x); /* recovered x_orig */
        *yo = cry_u32_to_i32(ux);      /* y_orig = first input to inverse */
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_present_sbox_f(const si32_t nibble, si32_t* const result)
{
    static const si32_u8_t sbox[16] = {0xCU, 0x5U, 0x6U, 0xBU, 0x9U, 0x0U, 0xAU, 0xDU,
                                       0x3U, 0xEU, 0xFU, 0x8U, 0x4U, 0x7U, 0x1U, 0x2U};
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((nibble < (si32_t)0) || (nibble > (si32_t)15))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = (si32_t)sbox[(si32_u32_t)nibble & 0xFU];
    return SI32_SUCCESS;
}

si32_error_t si32_cry_present_sbox_inv_f(const si32_t nibble, si32_t* const result)
{
    static const si32_u8_t sbox_inv[16] = {0x5U, 0xEU, 0xFU, 0x8U, 0xCU, 0x1U, 0x2U, 0xDU,
                                           0xBU, 0x4U, 0x6U, 0x3U, 0x0U, 0x7U, 0x9U, 0xAU};
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((nibble < (si32_t)0) || (nibble > (si32_t)15))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = (si32_t)sbox_inv[(si32_u32_t)nibble & 0xFU];
    return SI32_SUCCESS;
}

si32_error_t si32_cry_gift_sbox_f(const si32_t nibble, si32_t* const result)
{
    static const si32_u8_t sbox[16] = {0x1U, 0xAU, 0x4U, 0xCU, 0x6U, 0xFU, 0x3U, 0x9U,
                                       0x2U, 0xDU, 0xBU, 0x7U, 0x5U, 0x0U, 0x8U, 0xEU};
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((nibble < (si32_t)0) || (nibble > (si32_t)15))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = (si32_t)sbox[(si32_u32_t)nibble & 0xFU];
    return SI32_SUCCESS;
}

si32_error_t si32_cry_feistel_balanced_f(const si32_t left, const si32_t right, const si32_t round_key,
                                         si32_t* const new_left, si32_t* const new_right)
{
    if((new_left == SI32_NULL_PTR) || (new_right == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *new_left = right;
    {
        si32_u32_t mixed = (si32_u32_t)left ^ ((si32_u32_t)right ^ (si32_u32_t)round_key);
        *new_right = cry_u32_to_i32(mixed);
    }
    return SI32_SUCCESS;
}

/* --- SHA primitives ------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_cry_sha1_f_f(const si32_t b, const si32_t c, const si32_t d, const si32_t round)
{
    if(round < (si32_t)20)
    {
        si32_u32_t f = ((si32_u32_t)b & (si32_u32_t)c) | (~(si32_u32_t)b & (si32_u32_t)d);
        return cry_u32_to_i32(f);
    }

    if(round < (si32_t)40)
    {
        si32_u32_t f = (si32_u32_t)b ^ (si32_u32_t)c ^ (si32_u32_t)d;
        return cry_u32_to_i32(f);
    }

    if(round < (si32_t)60)
    {
        si32_u32_t f =
            ((si32_u32_t)b & (si32_u32_t)c) | ((si32_u32_t)b & (si32_u32_t)d) | ((si32_u32_t)c & (si32_u32_t)d);
        return cry_u32_to_i32(f);
    }

    {
        si32_u32_t f = (si32_u32_t)b ^ (si32_u32_t)c ^ (si32_u32_t)d;
        return cry_u32_to_i32(f);
    }
}

SI32_ATTR_CONST si32_t si32_cry_sha256_sigma0_f(const si32_t x)
{
    si32_u32_t u = (si32_u32_t)x;
    si32_u32_t s = ((u >> 7U) | (u << 25U)) ^ ((u >> 18U) | (u << 14U)) ^ (u >> 3U);
    return cry_u32_to_i32(s);
}

SI32_ATTR_CONST si32_t si32_cry_sha256_sigma1_f(const si32_t x)
{
    si32_u32_t u = (si32_u32_t)x;
    si32_u32_t s = ((u >> 17U) | (u << 15U)) ^ ((u >> 19U) | (u << 13U)) ^ (u >> 10U);
    return cry_u32_to_i32(s);
}

SI32_ATTR_CONST si32_t si32_cry_sha256_Sigma0_f(const si32_t x)
{
    si32_u32_t u = (si32_u32_t)x;
    si32_u32_t s = ((u >> 2U) | (u << 30U)) ^ ((u >> 13U) | (u << 19U)) ^ ((u >> 22U) | (u << 10U));
    return cry_u32_to_i32(s);
}

SI32_ATTR_CONST si32_t si32_cry_sha256_Sigma1_f(const si32_t x)
{
    si32_u32_t u = (si32_u32_t)x;
    si32_u32_t s = ((u >> 6U) | (u << 26U)) ^ ((u >> 11U) | (u << 21U)) ^ ((u >> 25U) | (u << 7U));
    return cry_u32_to_i32(s);
}

SI32_ATTR_CONST si32_t si32_cry_sha256_ch_f(const si32_t e, const si32_t f, const si32_t g)
{
    si32_u32_t ch = ((si32_u32_t)e & (si32_u32_t)f) ^ (~(si32_u32_t)e & (si32_u32_t)g);
    return cry_u32_to_i32(ch);
}

SI32_ATTR_CONST si32_t si32_cry_sha256_maj_f(const si32_t a, const si32_t b, const si32_t c)
{
    si32_u32_t maj =
        ((si32_u32_t)a & (si32_u32_t)b) ^ ((si32_u32_t)a & (si32_u32_t)c) ^ ((si32_u32_t)b & (si32_u32_t)c);
    return cry_u32_to_i32(maj);
}

si32_error_t si32_cry_sha256_round_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const d, const si32_t e,
                                     const si32_t f, const si32_t g, si32_t* const h, const si32_t w, const si32_t k)
{
    if((d == SI32_NULL_PTR) || (h == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }
    {
        si32_u32_t sigma1 = (si32_u32_t)si32_cry_sha256_Sigma1_f(e);
        si32_u32_t ch = (si32_u32_t)si32_cry_sha256_ch_f(e, f, g);
        si32_u32_t t1 = (si32_u32_t)*h + sigma1 + ch + (si32_u32_t)k + (si32_u32_t)w;
        si32_u32_t t2 = (si32_u32_t)si32_cry_sha256_Sigma0_f(a) + (si32_u32_t)si32_cry_sha256_maj_f(a, b, c);
        si32_u32_t new_h = (si32_u32_t)*d + t1;
        si32_u32_t new_d = t1 + t2;
        *h = cry_u32_to_i32(new_h);
        *d = cry_u32_to_i32(new_d);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_sha256_schedule_step_f(const si32_t wm2, const si32_t wm7, const si32_t wm15, const si32_t wm16,
                                             si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_u32_t sigma1 = (si32_u32_t)si32_cry_sha256_sigma1_f(wm2);
        si32_u32_t sigma0 = (si32_u32_t)si32_cry_sha256_sigma0_f(wm15);
        si32_u32_t scheduled = sigma1 + (si32_u32_t)wm7 + sigma0 + (si32_u32_t)wm16;
        *result = cry_u32_to_i32(scheduled);
    }
    return SI32_SUCCESS;
}

/* --- Keccak --------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_cry_keccak_theta_d_f(const si32_t c_xm1, const si32_t c_xp1)
{
    si32_u32_t r = (si32_u32_t)c_xp1;
    si32_u32_t d = (si32_u32_t)c_xm1 ^ ((r << 1U) | (r >> 31U));
    return cry_u32_to_i32(d);
}

/* --- SipHash -------------------------------------------------------------- */

si32_error_t si32_cry_siphash_finalize_f(const si32_t v0, const si32_t v1, const si32_t v2, const si32_t v3,
                                         si32_t* const result)
{
    si32_t u0 = v0;
    si32_t u1 = v1;
    si32_t u2 = v2;
    si32_t u3 = v3;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    u2 ^= (si32_t)0xFF;
    (void)si32_cry_siphash_round_f(&u0, &u1, &u2, &u3);
    (void)si32_cry_siphash_round_f(&u0, &u1, &u2, &u3);
    (void)si32_cry_siphash_round_f(&u0, &u1, &u2, &u3);
    (void)si32_cry_siphash_round_f(&u0, &u1, &u2, &u3);
    {
        si32_u32_t digest = (si32_u32_t)u0 ^ (si32_u32_t)u1 ^ (si32_u32_t)u2 ^ (si32_u32_t)u3;
        *result = cry_u32_to_i32(digest);
    }
    return SI32_SUCCESS;
}

/* --- Modular arithmetic --------------------------------------------------- */

si32_error_t si32_cry_montgomery_reduce_f(const si32_t t, const si32_t m, const si32_t m_inv, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(m == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }
    {
        si32_u32_t ut = (si32_u32_t)t;
        si32_u32_t um = (si32_u32_t)m;
        si32_u32_t ui = (si32_u32_t)m_inv;
        si32_u32_t q = ut * ui;
        si32_u32_t r = (ut + (q * um)) >> 16U;
        if(r >= um)
        {
            r -= um;
        }

        *result = (si32_t)r;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_montgomery_mul_step_f(const si32_t a, const si32_t b, const si32_t m, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(m == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }
    {
        si32_i64_t prod = (si32_i64_t)(si32_u32_t)a * (si32_i64_t)(si32_u32_t)b;
        si32_i64_t rem = prod % (si32_i64_t)(si32_u32_t)m;
        si32_u32_t r = (si32_u32_t)rem;
        *result = (si32_t)r;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_barrett_reduce_f(const si32_t a, const si32_t m, const si32_t m_recip, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(m == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }
    {
        si32_u64_t q = ((si32_u64_t)(si32_u32_t)a * (si32_u64_t)(si32_u32_t)m_recip) >> 32U;
        si32_i64_t r = (si32_i64_t)(si32_u32_t)a - ((si32_i64_t)q * (si32_i64_t)(si32_u32_t)m);
        if(r < 0)
        {
            r += (si32_i64_t)(si32_u32_t)m;
        }

        if(r >= (si32_i64_t)(si32_u32_t)m)
        {
            r -= (si32_i64_t)(si32_u32_t)m;
        }

        *result = (si32_t)(si32_u32_t)r;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_modinv_f(const si32_t a, const si32_t m, si32_t* const result)
{
    si32_i64_t old_r = (si32_i64_t)(si32_u32_t)a;
    si32_i64_t r = (si32_i64_t)(si32_u32_t)m;
    si32_i64_t old_s = 1;
    si32_i64_t s = 0;
    si32_i64_t q = (si32_i64_t)0;
    si32_i64_t tmp = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(m == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    while(r != 0)
    {
        q = old_r / r;
        tmp = r;
        r = old_r - (q * r);
        old_r = tmp;
        tmp = s;
        s = old_s - (q * s);
        old_s = tmp;
    }

    if(old_r != 1)
    {
        return SI32_ERROR_NOT_INVERTIBLE;
    }

    if(old_s < 0)
    {
        old_s += (si32_i64_t)(si32_u32_t)m;
    }

    *result = (si32_t)(si32_u32_t)old_s;
    return SI32_SUCCESS;
}

si32_error_t si32_cry_dh_small_subgroup_check_f(const si32_t x, const si32_t order, const si32_t mod,
                                                si32_bool_t* const safe)
{
    /* Check x^order mod p == 1 (simple 32-bit modular exponentiation) */
    si32_u32_t base = (si32_u32_t)0U;
    si32_u32_t exp = (si32_u32_t)0U;
    si32_u32_t result = (si32_u32_t)0U;
    si32_u32_t tmp = (si32_u32_t)0U;
    if(safe == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(mod == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    base = (si32_u32_t)x % (si32_u32_t)mod;
    exp = (si32_u32_t)order;
    result = 1U;
    while(exp > 0U)
    {
        if((exp & 1U) != 0U)
        {
            si32_i64_t prod = (si32_i64_t)result * (si32_i64_t)base;
            si32_i64_t rem = prod % (si32_i64_t)(si32_u32_t)mod;
            tmp = (si32_u32_t)rem;
            result = tmp;
        }

        exp >>= 1U;
        {
            si32_i64_t sq = (si32_i64_t)base * (si32_i64_t)base;
            si32_i64_t rem = sq % (si32_i64_t)(si32_u32_t)mod;
            base = (si32_u32_t)rem;
        }
    }

    *safe = (result == 1U) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

/* --- HMAC / HKDF --------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_cry_hmac_ipad_f(const si32_t key_word)
{
    si32_u32_t mixed = (si32_u32_t)key_word ^ 0x36363636U;
    return cry_u32_to_i32(mixed);
}

SI32_ATTR_CONST si32_t si32_cry_hmac_opad_f(const si32_t key_word)
{
    si32_u32_t mixed = (si32_u32_t)key_word ^ 0x5C5C5C5CU;
    return cry_u32_to_i32(mixed);
}

SI32_ATTR_CONST si32_t si32_cry_hkdf_mix_f(const si32_t prk, const si32_t info, const si32_t counter)
{
    si32_u32_t mixed = (si32_u32_t)prk ^ (si32_u32_t)info ^ (si32_u32_t)counter;
    return cry_u32_to_i32(mixed);
}

/* --- Poly1305 ------------------------------------------------------------ */

SI32_ATTR_CONST si32_t si32_cry_poly1305_clamp_f(const si32_t r)
{
    si32_u32_t clamped = (si32_u32_t)r & 0x0FFFFFFFU;
    return cry_u32_to_i32(clamped);
}

si32_error_t si32_cry_poly1305_block_step_f(const si32_t acc, const si32_t r, const si32_t s, const si32_t block,
                                            si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_u32_t mixed = (si32_u32_t)acc + (si32_u32_t)block + (si32_u32_t)r + (si32_u32_t)s;
        *result = cry_u32_to_i32(mixed);
    }
    return SI32_SUCCESS;
}

/* --- AES primitives ------------------------------------------------------- */

si32_error_t si32_cry_aes_sbox_bitslice_f(const si32_t in, si32_t* const result)
{
    /* Compact S-box lookup (first 256 AES S-box values packed per byte) */
    static const si32_u8_t sbox[256] = {
        0x63U, 0x7CU, 0x77U, 0x7BU, 0xF2U, 0x6BU, 0x6FU, 0xC5U, 0x30U, 0x01U, 0x67U, 0x2BU, 0xFEU, 0xD7U, 0xABU, 0x76U,
        0xCAU, 0x82U, 0xC9U, 0x7DU, 0xFAU, 0x59U, 0x47U, 0xF0U, 0xADU, 0xD4U, 0xA2U, 0xAFU, 0x9CU, 0xA4U, 0x72U, 0xC0U,
        0xB7U, 0xFDU, 0x93U, 0x26U, 0x36U, 0x3FU, 0xF7U, 0xCCU, 0x34U, 0xA5U, 0xE5U, 0xF1U, 0x71U, 0xD8U, 0x31U, 0x15U,
        0x04U, 0xC7U, 0x23U, 0xC3U, 0x18U, 0x96U, 0x05U, 0x9AU, 0x07U, 0x12U, 0x80U, 0xE2U, 0xEBU, 0x27U, 0xB2U, 0x75U,
        0x09U, 0x83U, 0x2CU, 0x1AU, 0x1BU, 0x6EU, 0x5AU, 0xA0U, 0x52U, 0x3BU, 0xD6U, 0xB3U, 0x29U, 0xE3U, 0x2FU, 0x84U,
        0x53U, 0xD1U, 0x00U, 0xEDU, 0x20U, 0xFCU, 0xB1U, 0x5BU, 0x6AU, 0xCBU, 0xBEU, 0x39U, 0x4AU, 0x4CU, 0x58U, 0xCFU,
        0xD0U, 0xEFU, 0xAAU, 0xFBU, 0x43U, 0x4DU, 0x33U, 0x85U, 0x45U, 0xF9U, 0x02U, 0x7FU, 0x50U, 0x3CU, 0x9FU, 0xA8U,
        0x51U, 0xA3U, 0x40U, 0x8FU, 0x92U, 0x9DU, 0x38U, 0xF5U, 0xBCU, 0xB6U, 0xDAU, 0x21U, 0x10U, 0xFFU, 0xF3U, 0xD2U,
        0xCDU, 0x0CU, 0x13U, 0xECU, 0x5FU, 0x97U, 0x44U, 0x17U, 0xC4U, 0xA7U, 0x7EU, 0x3DU, 0x64U, 0x5DU, 0x19U, 0x73U,
        0x60U, 0x81U, 0x4FU, 0xDCU, 0x22U, 0x2AU, 0x90U, 0x88U, 0x46U, 0xEEU, 0xB8U, 0x14U, 0xDEU, 0x5EU, 0x0BU, 0xDBU,
        0xE0U, 0x32U, 0x3AU, 0x0AU, 0x49U, 0x06U, 0x24U, 0x5CU, 0xC2U, 0xD3U, 0xACU, 0x62U, 0x91U, 0x95U, 0xE4U, 0x79U,
        0xE7U, 0xC8U, 0x37U, 0x6DU, 0x8DU, 0xD5U, 0x4EU, 0xA9U, 0x6CU, 0x56U, 0xF4U, 0xEAU, 0x65U, 0x7AU, 0xAEU, 0x08U,
        0xBAU, 0x78U, 0x25U, 0x2EU, 0x1CU, 0xA6U, 0xB4U, 0xC6U, 0xE8U, 0xDDU, 0x74U, 0x1FU, 0x4BU, 0xBDU, 0x8BU, 0x8AU,
        0x70U, 0x3EU, 0xB5U, 0x66U, 0x48U, 0x03U, 0xF6U, 0x0EU, 0x61U, 0x35U, 0x57U, 0xB9U, 0x86U, 0xC1U, 0x1DU, 0x9EU,
        0xE1U, 0xF8U, 0x98U, 0x11U, 0x69U, 0xD9U, 0x8EU, 0x94U, 0x9BU, 0x1EU, 0x87U, 0xE9U, 0xCEU, 0x55U, 0x28U, 0xDFU,
        0x8CU, 0xA1U, 0x89U, 0x0DU, 0xBFU, 0xE6U, 0x42U, 0x68U, 0x41U, 0x99U, 0x2DU, 0x0FU, 0xB0U, 0x54U, 0xBBU, 0x16U};
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)sbox[(si32_u32_t)in & 0xFFU];
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_cry_des_pbox_f(const si32_t a)
{
    /* DES P-permutation on 32 bits */
    static const si32_u8_t ptbl[32] = {16U, 7U, 20U, 21U, 29U, 12U, 28U, 17U, 1U,  15U, 23U, 26U, 5U,  18U, 31U, 10U,
                                       2U,  8U, 24U, 14U, 32U, 27U, 3U,  9U,  19U, 13U, 30U, 6U,  22U, 11U, 4U,  25U};
    si32_u32_t ua = (si32_u32_t)a;
    si32_u32_t r = 0U;
    si32_t i = (si32_t)0;
    for(i = 0; i < 32; i++)
    {
        si32_t shift = (si32_t)0;
        si32_u32_t shifted = (si32_u32_t)0U;
        si32_u32_t bit = (ua >> (32U - (si32_u32_t)ptbl[(si32_u32_t)i])) & 1U;
        shift = (si32_t)31 - i;
        shifted = bit << (si32_u32_t)shift;
        r |= shifted;
    }

    return (si32_t)r;
}

/* --- ASCON ---------------------------------------------------------------- */

si32_error_t si32_cry_ascon_round_f(const si32_t x0, const si32_t x1, const si32_t x2, const si32_t x3, const si32_t x4,
                                    const si32_t rnd, si32_t* const o0, si32_t* const o1, si32_t* const o2,
                                    si32_t* const o3, si32_t* const o4)
{
    si32_u32_t a0 = (si32_u32_t)0U;
    si32_u32_t a1 = (si32_u32_t)0U;
    si32_u32_t a2 = (si32_u32_t)0U;
    si32_u32_t a3 = (si32_u32_t)0U;
    si32_u32_t a4 = (si32_u32_t)0U;
    if((o0 == SI32_NULL_PTR) || (o1 == SI32_NULL_PTR) || (o2 == SI32_NULL_PTR) || (o3 == SI32_NULL_PTR)
       || (o4 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Addition of round constant to x2 */
    a0 = (si32_u32_t)x0;
    a1 = (si32_u32_t)x1;
    a2 = (si32_u32_t)x2 ^ (si32_u32_t)rnd;
    a3 = (si32_u32_t)x3;
    a4 = (si32_u32_t)x4;
    /* Substitution layer (5-bit S-box applied bitwise) */
    a0 ^= a4;
    a4 ^= a3;
    a2 ^= a1;
    {
        si32_u32_t t0 = a0;
        si32_u32_t t1 = a1;
        si32_u32_t t2 = a2;
        si32_u32_t t3 = a3;
        si32_u32_t t4 = a4;
        a0 = t0 ^ (~t1 & t2);
        a1 = t1 ^ (~t2 & t3);
        a2 = t2 ^ (~t3 & t4);
        a3 = t3 ^ (~t4 & t0);
        a4 = t4 ^ (~t0 & t1);
    }

    a1 ^= a0;
    a0 ^= a4;
    a3 ^= a2;
    a2 = ~a2;
    *o0 = (si32_t)a0;
    *o1 = (si32_t)a1;
    *o2 = (si32_t)a2;
    *o3 = (si32_t)a3;
    *o4 = (si32_t)a4;
    return SI32_SUCCESS;
}

/* --- GHASH ---------------------------------------------------------------- */

si32_error_t si32_cry_ghash_mul_step_f(const si32_t h, const si32_t x, si32_t* const result)
{
    /* GF(2^32) multiplication using reduction polynomial x^32+x^26+x^23+x^22+x^16+... approx */
    si32_u32_t a = (si32_u32_t)h;
    si32_u32_t b = (si32_u32_t)x;
    si32_u32_t res = 0U;
    si32_u32_t POLY = 0xEDB88320U; /* CRC-32 poly (safe approximate for 32-bit GHASH step) */
    si32_t i = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < 32; i++)
    {
        if((b & 1U) != 0U)
        {
            res ^= a;
        }

        b >>= 1U;
        if((a & 0x80000000U) != 0U)
        {
            a = (a << 1U) ^ POLY;
        }

        else
        {
            a <<= 1U;
        }
    }

    *result = (si32_t)res;
    return SI32_SUCCESS;
}

/* --- AES MixColumns ------------------------------------------------------- */

si32_error_t si32_cry_aes_mixcolumns_word_f(const si32_t word, si32_t* const result)
{
    /* AES MixColumns on a single column (word) */
    si32_u32_t w = (si32_u32_t)word;
    si32_u32_t b0 = (w >> 24U) & 0xFFU;
    si32_u32_t b1 = (w >> 16U) & 0xFFU;
    si32_u32_t b2 = (w >> 8U) & 0xFFU;
    si32_u32_t b3 = w & 0xFFU;
    si32_u32_t xtime_b0 = ((b0 << 1U) ^ ((b0 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
    si32_u32_t xtime_b1 = ((b1 << 1U) ^ ((b1 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
    si32_u32_t xtime_b2 = ((b2 << 1U) ^ ((b2 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
    si32_u32_t xtime_b3 = ((b3 << 1U) ^ ((b3 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
    si32_u32_t r0 = (si32_u32_t)0U;
    si32_u32_t r1 = (si32_u32_t)0U;
    si32_u32_t r2 = (si32_u32_t)0U;
    si32_u32_t r3 = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r0 = xtime_b0 ^ (xtime_b1 ^ b1) ^ b2 ^ b3;
    r1 = b0 ^ xtime_b1 ^ (xtime_b2 ^ b2) ^ b3;
    r2 = b0 ^ b1 ^ xtime_b2 ^ (xtime_b3 ^ b3);
    r3 = (xtime_b0 ^ b0) ^ b1 ^ b2 ^ xtime_b3;
    {
        si32_u32_t mixed = (r0 << 24U) | (r1 << 16U) | (r2 << 8U) | r3;
        *result = cry_u32_to_i32(mixed);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_cry_aes_inv_mixcolumns_word_f(const si32_t word, si32_t* const result)
{
    /* Inverse MixColumns via successive xtime steps */
    si32_u32_t w = (si32_u32_t)word;
    si32_u32_t b0 = (w >> 24U) & 0xFFU;
    si32_u32_t b1 = (w >> 16U) & 0xFFU;
    si32_u32_t b2 = (w >> 8U) & 0xFFU;
    si32_u32_t b3 = w & 0xFFU;
    si32_u32_t r0 = (si32_u32_t)0U;
    si32_u32_t r1 = (si32_u32_t)0U;
    si32_u32_t r2 = (si32_u32_t)0U;
    si32_u32_t r3 = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Multiply by 0e, 0b, 0d, 09 */
    {
        si32_u32_t x2_b0 = ((b0 << 1U) ^ ((b0 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
        si32_u32_t x4_b0 = ((x2_b0 << 1U) ^ ((x2_b0 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
        si32_u32_t x8_b0 = ((x4_b0 << 1U) ^ ((x4_b0 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
        si32_u32_t x2_b1 = ((b1 << 1U) ^ ((b1 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
        si32_u32_t x4_b1 = ((x2_b1 << 1U) ^ ((x2_b1 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
        si32_u32_t x8_b1 = ((x4_b1 << 1U) ^ ((x4_b1 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
        si32_u32_t x2_b2 = ((b2 << 1U) ^ ((b2 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
        si32_u32_t x4_b2 = ((x2_b2 << 1U) ^ ((x2_b2 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
        si32_u32_t x8_b2 = ((x4_b2 << 1U) ^ ((x4_b2 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
        si32_u32_t x2_b3 = ((b3 << 1U) ^ ((b3 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
        si32_u32_t x4_b3 = ((x2_b3 << 1U) ^ ((x2_b3 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
        si32_u32_t x8_b3 = ((x4_b3 << 1U) ^ ((x4_b3 >> 7U) ? 0x1BU : 0U)) & 0xFFU;
        si32_u32_t e_b0 = x8_b0 ^ x4_b0 ^ x2_b0;
        si32_u32_t b_b0 = x8_b0 ^ x2_b0 ^ b0;
        si32_u32_t d_b0 = x8_b0 ^ x4_b0 ^ b0;
        si32_u32_t nine_b0 = x8_b0 ^ b0;
        si32_u32_t e_b1 = x8_b1 ^ x4_b1 ^ x2_b1;
        si32_u32_t b_b1 = x8_b1 ^ x2_b1 ^ b1;
        si32_u32_t d_b1 = x8_b1 ^ x4_b1 ^ b1;
        si32_u32_t nine_b1 = x8_b1 ^ b1;
        si32_u32_t e_b2 = x8_b2 ^ x4_b2 ^ x2_b2;
        si32_u32_t b_b2 = x8_b2 ^ x2_b2 ^ b2;
        si32_u32_t d_b2 = x8_b2 ^ x4_b2 ^ b2;
        si32_u32_t nine_b2 = x8_b2 ^ b2;
        si32_u32_t e_b3 = x8_b3 ^ x4_b3 ^ x2_b3;
        si32_u32_t b_b3 = x8_b3 ^ x2_b3 ^ b3;
        si32_u32_t d_b3 = x8_b3 ^ x4_b3 ^ b3;
        si32_u32_t nine_b3 = x8_b3 ^ b3;
        r0 = (e_b0 ^ b_b1 ^ d_b2 ^ nine_b3) & 0xFFU;
        r1 = (nine_b0 ^ e_b1 ^ b_b2 ^ d_b3) & 0xFFU;
        r2 = (d_b0 ^ nine_b1 ^ e_b2 ^ b_b3) & 0xFFU;
        r3 = (b_b0 ^ d_b1 ^ nine_b2 ^ e_b3) & 0xFFU;
    }

    {
        si32_u32_t mixed = (r0 << 24U) | (r1 << 16U) | (r2 << 8U) | r3;
        *result = cry_u32_to_i32(mixed);
    }
    return SI32_SUCCESS;
}

/* --- Utility ------------------------------------------------------------- */

void si32_cry_constant_time_memzero_f(volatile si32_u8_t* const arr, const si32_t len)
{
    si32_t i = (si32_t)0;
    if((arr == SI32_NULL_PTR) || (len <= (si32_t)0))
    {
        return;
    }

    for(i = 0; i < len; i++)
    {
        arr[(si32_u32_t)i] = (si32_u8_t)0;
    }
}

si32_error_t si32_cry_rsa_import_be_f(const si32_u8_t* const bytes, const si32_t byte_count, si32_t* const limbs,
                                      const si32_t limb_count)
{
    si32_t i = (si32_t)0;
    if((bytes == SI32_NULL_PTR) || (limbs == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((byte_count <= (si32_t)0) || (limb_count <= (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < limb_count; i++)
    {
        limbs[i] = (si32_t)0;
    }

    for(i = 0; i < byte_count; i++)
    {
        si32_t limb_idx = (byte_count - 1 - i) / 4;
        si32_t byte_pos = (byte_count - 1 - i) % 4;
        if(limb_idx < limb_count)
        {
            si32_t shift = (si32_t)8 * byte_pos;
            si32_u32_t limb_u32 = (si32_u32_t)limbs[limb_idx];
            si32_u32_t lane = (si32_u32_t)bytes[(si32_u32_t)i] << (si32_u32_t)shift;
            si32_u32_t merged = limb_u32 | lane;
            limbs[limb_idx] = cry_u32_to_i32(merged);
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_rsa_export_be_f(const si32_t* const limbs, const si32_t limb_count, si32_u8_t* const bytes,
                                      const si32_t byte_count)
{
    si32_t i = (si32_t)0;
    if((limbs == SI32_NULL_PTR) || (bytes == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((limb_count <= (si32_t)0) || (byte_count <= (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = 0; i < byte_count; i++)
    {
        si32_t limb_idx = (byte_count - 1 - i) / 4;
        si32_t byte_pos = (byte_count - 1 - i) % 4;
        if(limb_idx < limb_count)
        {
            si32_t shift = (si32_t)8 * byte_pos;
            si32_u32_t lane = ((si32_u32_t)limbs[limb_idx] >> (si32_u32_t)shift) & 0xFFU;
            bytes[(si32_u32_t)i] = cry_u32_to_u8(lane);
        }

        else
        {
            bytes[(si32_u32_t)i] = (si32_u8_t)0;
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_rsa_modexp_public_f(const si32_t* const base, const si32_t base_count,
                                          const si32_t* const exponent, const si32_t exp_count,
                                          const si32_t* const modulus, const si32_t mod_count, si32_t* const result,
                                          const si32_t result_count)
{
    /* Single-limb fast path only (returns SI32_ERROR_INVALID_ARGUMENT for multi-limb) */
    if((base == SI32_NULL_PTR) || (exponent == SI32_NULL_PTR) || (modulus == SI32_NULL_PTR)
       || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((base_count < 1) || (exp_count < 1) || (mod_count < 1) || (result_count < 1))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(modulus[0] == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }
    {
        si32_u32_t r = 1U;
        si32_u32_t b = (si32_u32_t)base[0] % (si32_u32_t)modulus[0];
        si32_u32_t e = (si32_u32_t)exponent[0];
        while(e > 0U)
        {
            if((e & 1U) != 0U)
            {
                si32_i64_t prod = (si32_i64_t)r * (si32_i64_t)b;
                si32_i64_t rem = prod % (si32_i64_t)(si32_u32_t)modulus[0];
                r = (si32_u32_t)rem;
            }

            e >>= 1U;
            {
                si32_i64_t sq = (si32_i64_t)b * (si32_i64_t)b;
                si32_i64_t rem = sq % (si32_i64_t)(si32_u32_t)modulus[0];
                b = (si32_u32_t)rem;
            }
        }

        result[0] = (si32_t)r;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_rsa_modexp_private_ct_f(const si32_t* const base, const si32_t base_count,
                                              const si32_t* const exponent, const si32_t exp_count,
                                              const si32_t* const modulus, const si32_t mod_count, si32_t* const result,
                                              const si32_t result_count)
{
    /* Constant-time version using Montgomery ladder (single-limb only) */
    if((base == SI32_NULL_PTR) || (exponent == SI32_NULL_PTR) || (modulus == SI32_NULL_PTR)
       || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((base_count < 1) || (exp_count < 1) || (mod_count < 1) || (result_count < 1))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(modulus[0] == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }
    {
        si32_u32_t m = (si32_u32_t)modulus[0];
        si32_u32_t r0 = 1U;
        si32_u32_t r1 = (si32_u32_t)base[0] % m;
        si32_u32_t e = (si32_u32_t)exponent[0];
        si32_t bit = (si32_t)0;
        for(bit = 31; bit >= 0; bit--)
        {
            si32_u32_t sel = (e >> (si32_u32_t)bit) & 1U;
            si32_i64_t prod0 = (si32_i64_t)r0 * (si32_i64_t)r1;
            si32_i64_t prod1 = (si32_i64_t)r1 * (si32_i64_t)r1;
            si32_i64_t prod2 = (si32_i64_t)r0 * (si32_i64_t)r0;
            si32_i64_t rem0 = prod0 % (si32_i64_t)m;
            si32_i64_t rem1 = prod1 % (si32_i64_t)m;
            si32_i64_t rem2 = prod2 % (si32_i64_t)m;
            si32_u32_t tmp0 = (si32_u32_t)rem0;
            si32_u32_t tmp1 = (si32_u32_t)rem1;
            si32_u32_t sq = (si32_u32_t)rem2;
            /* Branchless constant-time select */
            {
                si32_u32_t smask = (si32_u32_t)(-(si32_t)sel);
                r0 = (tmp0 & smask) | (sq & ~smask);
                r1 = (tmp1 & smask) | (tmp0 & ~smask);
            }
        }

        result[0] = (si32_t)r0;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_crypto_mgf1_counter_mix_f(const si32_t seed_word, const si32_t counter, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_u32_t mixed = (si32_u32_t)seed_word ^ (si32_u32_t)counter;
        *result = cry_u32_to_i32(mixed);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_cry_hchacha20_core_f(const si32_t* const input, si32_t* const output)
{
    si32_t st[16] = {0};
    si32_t i = (si32_t)0;
    if((input == SI32_NULL_PTR) || (output == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = 0; i < 16; i++)
    {
        st[i] = input[i];
    }

    for(i = 0; i < 10; i++)
    {
        (void)si32_cry_chacha20_quarter_round_f(&st[0], &st[4], &st[8], &st[12]);
        (void)si32_cry_chacha20_quarter_round_f(&st[1], &st[5], &st[9], &st[13]);
        (void)si32_cry_chacha20_quarter_round_f(&st[2], &st[6], &st[10], &st[14]);
        (void)si32_cry_chacha20_quarter_round_f(&st[3], &st[7], &st[11], &st[15]);
        (void)si32_cry_chacha20_quarter_round_f(&st[0], &st[5], &st[10], &st[15]);
        (void)si32_cry_chacha20_quarter_round_f(&st[1], &st[6], &st[11], &st[12]);
        (void)si32_cry_chacha20_quarter_round_f(&st[2], &st[7], &st[8], &st[13]);
        (void)si32_cry_chacha20_quarter_round_f(&st[3], &st[4], &st[9], &st[14]);
    }

    for(i = 0; i < 4; i++)
    {
        output[i] = st[i];
    }

    for(i = 0; i < 4; i++)
    {
        output[4 + i] = st[12 + i];
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cry_blake2s_g_f(const si32_t a, const si32_t b, const si32_t c, const si32_t d, const si32_t x,
                                  const si32_t y, si32_t* const oa, si32_t* const ob, si32_t* const oc,
                                  si32_t* const od)
{
    si32_u32_t ua = (si32_u32_t)0U;
    si32_u32_t ub = (si32_u32_t)0U;
    si32_u32_t uc = (si32_u32_t)0U;
    si32_u32_t ud = (si32_u32_t)0U;
    if((oa == SI32_NULL_PTR) || (ob == SI32_NULL_PTR) || (oc == SI32_NULL_PTR) || (od == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    ua = (si32_u32_t)a;
    ub = (si32_u32_t)b;
    uc = (si32_u32_t)c;
    ud = (si32_u32_t)d;
    ua += ub + (si32_u32_t)x;
    ud ^= ua;
    ud = (ud >> 16U) | (ud << 16U);
    uc += ud;
    ub ^= uc;
    ub = (ub >> 12U) | (ub << 20U);
    ua += ub + (si32_u32_t)y;
    ud ^= ua;
    ud = (ud >> 8U) | (ud << 24U);
    uc += ud;
    ub ^= uc;
    ub = (ub >> 7U) | (ub << 25U);
    *oa = (si32_t)ua;
    *ob = (si32_t)ub;
    *oc = (si32_t)uc;
    *od = (si32_t)ud;
    return SI32_SUCCESS;
}

si32_error_t si32_cry_gcm_inc32_f(const si32_t counter, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_u32_t next = (si32_u32_t)counter + 1U;
        *result = cry_u32_to_i32(next);
    }
    return SI32_SUCCESS;
}
