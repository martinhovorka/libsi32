// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_number_theory.c
 * @brief Implementation of si32_number_theory.h -- number-theoretic algorithms
 * @version 1.0.0
 * @date 2026-05-20
 * (si32_nth_
 * API).
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_number_theory.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_I32_MAX ((si32_t)2147483647)
#define SI32_I32_MIN (((si32_t)0 - (si32_t)2147483647) - (si32_t)1)
#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)

/* ------------------------------------------------------------------------- * Internal helpers *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST static si32_t internal_abs_i32(const si32_t v)
{
    if(v == SI32_I32_MIN)
    {
        return SI32_I32_MAX;
    }

    return (v < (si32_t)0) ? -v : v;
}

/* Euclidean GCD on non-negative i64 values */

/** @endcond */

SI32_ATTR_CONST static si32_i64_t internal_gcd64(si32_i64_t a, si32_i64_t b)
{
    si32_i64_t tmp = (si32_i64_t)0;
    si32_i64_t na = a;
    si32_i64_t nb = b;

    while(nb != (si32_i64_t)0)
    {
        tmp = nb;
        nb = na % nb;
        na = tmp;
    }

    return na;
}

SI32_ATTR_CONST static si32_u64_t internal_normalize_mod_u64(const si32_t value, const si32_t mod)
{
    const si32_i64_t modulus = (si32_i64_t)mod;
    const si32_i64_t remainder = (si32_i64_t)value % modulus;
    const si32_i64_t normalized = (remainder + modulus) % modulus;

    return (si32_u64_t)normalized;
}

SI32_ATTR_CONST static si32_t internal_powmod_u32(const si32_t base, const si32_u32_t exp_init, const si32_t mod)
{
    si32_u64_t base_mod = internal_normalize_mod_u64(base, mod);
    si32_u64_t modulus_u = (si32_u64_t)(si32_u32_t)mod;
    si32_u64_t acc = (si32_u64_t)1U % modulus_u;
    si32_u32_t exp_bits = exp_init;

    while(exp_bits > 0U)
    {
        if((exp_bits & 1U) != 0U)
        {
            acc = (acc * base_mod) % modulus_u;
        }

        base_mod = (base_mod * base_mod) % modulus_u;
        exp_bits >>= 1U;
    }

    return (si32_t)acc;
}

/* ------------------------------------------------------------------------- * GCD / LCM *
 * ---------------------------------------------------------------------- */

si32_error_t si32_nth_gcd_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t g = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    g = internal_gcd64((si32_i64_t)internal_abs_i32(a), (si32_i64_t)internal_abs_i32(b));
    *result = (si32_t)g;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_gcd_ext_f(const si32_t a, const si32_t b, si32_t* const g, si32_t* const x, si32_t* const y)
{
    si32_i64_t old_r = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_i64_t old_s = (si32_i64_t)0;
    si32_i64_t s = (si32_i64_t)0;
    si32_i64_t old_t = (si32_i64_t)0;
    si32_i64_t t = (si32_i64_t)0;
    si32_i64_t q = (si32_i64_t)0;
    si32_i64_t tmp = (si32_i64_t)0;

    if((g == SI32_NULL_PTR) || (x == SI32_NULL_PTR) || (y == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    old_r = (si32_i64_t)a;
    r = (si32_i64_t)b;
    old_s = (si32_i64_t)1;
    s = (si32_i64_t)0;
    old_t = (si32_i64_t)0;
    t = (si32_i64_t)1;

    while(r != (si32_i64_t)0)
    {
        q = old_r / r;

        tmp = r;
        r = old_r - (q * r);
        old_r = tmp;

        tmp = s;
        s = old_s - (q * s);
        old_s = tmp;

        tmp = t;
        t = old_t - (q * t);
        old_t = tmp;
    }

    *g = (si32_t)old_r;
    *x = (si32_t)old_s;
    *y = (si32_t)old_t;

    if(old_r < (si32_i64_t)0)
    {
        *g = (si32_t)(-old_r);
        *x = (si32_t)(-old_s);
        *y = (si32_t)(-old_t);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_nth_lcm_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t g = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((a == (si32_t)0) || (b == (si32_t)0))
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    g = internal_gcd64((si32_i64_t)internal_abs_i32(a), (si32_i64_t)internal_abs_i32(b));
    r = ((si32_i64_t)internal_abs_i32(a) / g) * (si32_i64_t)internal_abs_i32(b);

    if(r > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_nth_gcd3_f(const si32_t a, const si32_t b, const si32_t c)
{
    si32_i64_t g = (si32_i64_t)0;

    g = internal_gcd64((si32_i64_t)internal_abs_i32(a), (si32_i64_t)internal_abs_i32(b));
    g = internal_gcd64(g, (si32_i64_t)internal_abs_i32(c));

    return (si32_t)g;
}

si32_error_t si32_nth_lcm3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result)
{
    si32_t lab = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    e = si32_nth_lcm_f(a, b, &lab);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    return si32_nth_lcm_f(lab, c, result);
}

/* ------------------------------------------------------------------------- * Modular arithmetic *
 * ---------------------------------------------------------------------- */

si32_error_t si32_nth_addmod_f(const si32_t a, const si32_t b, const si32_t mod, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(mod <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    r = ((si32_i64_t)a + (si32_i64_t)b) % (si32_i64_t)mod;
    if(r < (si32_i64_t)0)
    {
        r += (si32_i64_t)mod;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_submod_f(const si32_t a, const si32_t b, const si32_t mod, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(mod <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    r = ((si32_i64_t)a - (si32_i64_t)b) % (si32_i64_t)mod;
    if(r < (si32_i64_t)0)
    {
        r += (si32_i64_t)mod;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_negmod_f(const si32_t a, const si32_t m, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(m <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    r = (si32_i64_t)m - ((si32_i64_t)a % (si32_i64_t)m);
    r = r % (si32_i64_t)m;

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_mulmod_f(const si32_t a, const si32_t b, const si32_t mod, si32_t* const result)
{
    si32_u64_t left_mod = (si32_u64_t)0U;
    si32_u64_t right_mod = (si32_u64_t)0U;
    si32_u64_t modulus_u = (si32_u64_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(mod <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    modulus_u = (si32_u64_t)(si32_u32_t)mod;
    left_mod = internal_normalize_mod_u64(a, mod);
    right_mod = internal_normalize_mod_u64(b, mod);
    {
        const si32_u64_t mul_mod = (left_mod * right_mod) % modulus_u;

        *result = (si32_t)mul_mod;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_nth_powmod_f(const si32_t base, const si32_t exp, const si32_t mod, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(mod <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(exp < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = internal_powmod_u32(base, (si32_u32_t)exp, mod);
    return SI32_SUCCESS;
}

/* Constant-time modular exponentiation */
si32_error_t si32_nth_modpow_ct_f(const si32_t base, const si32_t exp, const si32_t mod, si32_t* const result)
{
    si32_i64_t b = (si32_i64_t)0;
    si32_i64_t m = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_i64_t dummy = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(mod <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(exp < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    m = (si32_i64_t)mod;
    b = ((((si32_i64_t)base % m) + m) % m);
    r = (si32_i64_t)1;
    dummy = (si32_i64_t)1;

    for(i = (si32_t)31; i >= (si32_t)0; i--)
    {
        const si32_u32_t bit_mask = (si32_u32_t)1U << (si32_u32_t)i;
        si32_i64_t bit = (((si32_u32_t)exp & bit_mask) != 0U) ? (si32_i64_t)1 : (si32_i64_t)0;
        si32_i64_t prod = (si32_i64_t)0;

        /* Square first, then conditionally multiply */
        r = r * r % m;
        prod = (r * b) % m;

        r = r + (bit * (prod - r));
        dummy = dummy + (((si32_i64_t)1 - bit) * (prod - dummy));
    }

    *result = (si32_t)r;
    (void)dummy;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_modinv_f(const si32_t a, const si32_t m, si32_t* const result)
{
    si32_t g = (si32_t)0;
    si32_t x = (si32_t)0;
    si32_t y = (si32_t)0;
    si32_i64_t inv = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(m <= (si32_t)1)
    {
        return SI32_ERROR_DOMAIN;
    }

    (void)si32_nth_gcd_ext_f(a, m, &g, &x, &y);

    if(g != (si32_t)1)
    {
        return SI32_ERROR_NOT_INVERTIBLE;
    }

    inv = ((((si32_i64_t)x % (si32_i64_t)m) + (si32_i64_t)m) % (si32_i64_t)m);

    *result = (si32_t)inv;
    (void)y;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Chinese Remainder Theorem *
 * ---------------------------------------------------------------------- */

si32_error_t si32_nth_chinese_remainder_f(const si32_t a1, const si32_t m1, const si32_t a2, const si32_t m2,
                                          si32_t* const result, si32_t* const mod)
{
    si32_t g = (si32_t)0;
    si32_t x = (si32_t)0;
    si32_t y = (si32_t)0;
    si32_i64_t lcm = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;

    if((result == SI32_NULL_PTR) || (mod == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((m1 <= (si32_t)0) || (m2 <= (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    /* Extended GCD: g = gcd(m1, m2) = m1*x + m2*y */
    (void)si32_nth_gcd_ext_f(m1, m2, &g, &x, &y);

    if(g != (si32_t)1)
    {
        return SI32_ERROR_NOT_INVERTIBLE;
    }

    /* x == a1 + m1 * ((a2 - a1) * x mod m2) */
    lcm = ((si32_i64_t)m1 / (si32_i64_t)g) * (si32_i64_t)m2;

    {
        const si32_i64_t delta_mod =
            ((((si32_i64_t)a2 - (si32_i64_t)a1) % (si32_i64_t)m2) + (si32_i64_t)m2) % (si32_i64_t)m2;
        const si32_i64_t x_mod = ((((si32_i64_t)x % (si32_i64_t)m2) + (si32_i64_t)m2) % (si32_i64_t)m2);
        r = (((si32_i64_t)a1) + ((si32_i64_t)m1 * ((delta_mod * x_mod) % (si32_i64_t)m2))) % lcm;
    }

    if(r < (si32_i64_t)0)
    {
        r += lcm;
    }

    if((r > SI32_I64_BOUND_MAX) || (lcm > SI32_I64_BOUND_MAX))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    *mod = (si32_t)lcm;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_crt3_f(const si32_t a1, const si32_t m1, const si32_t a2, const si32_t m2, const si32_t a3,
                             const si32_t m3, si32_t* const result, si32_t* const mod)
{
    si32_t r12 = (si32_t)0;
    si32_t m12 = (si32_t)0;
    si32_error_t e = SI32_SUCCESS;

    if((result == SI32_NULL_PTR) || (mod == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    e = si32_nth_chinese_remainder_f(a1, m1, a2, m2, &r12, &m12);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    return si32_nth_chinese_remainder_f(r12, m12, a3, m3, result, mod);
}

/* ------------------------------------------------------------------------- * Primality and primes *
 * ---------------------------------------------------------------------- */

si32_error_t si32_nth_is_prime_f(const si32_t n, si32_bool_t* const result)
{
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)2)
    {
        *result = SI32_FALSE;
        return SI32_SUCCESS;
    }

    if(n == (si32_t)2)
    {
        *result = SI32_TRUE;
        return SI32_SUCCESS;
    }

    if(n == (si32_t)3)
    {
        *result = SI32_TRUE;
        return SI32_SUCCESS;
    }

    if((n & (si32_t)1) == (si32_t)0)
    {
        *result = SI32_FALSE;
        return SI32_SUCCESS;
    }

    if(n % (si32_t)3 == (si32_t)0)
    {
        *result = SI32_FALSE;
        return SI32_SUCCESS;
    }

    for(i = (si32_t)5; (si32_i64_t)i * (si32_i64_t)i <= (si32_i64_t)n; i += (si32_t)6)
    {
        if(((n % i) == (si32_t)0) || ((n % (i + (si32_t)2)) == (si32_t)0))
        {
            *result = SI32_FALSE;
            return SI32_SUCCESS;
        }
    }

    *result = SI32_TRUE;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_next_prime_f(const si32_t n, si32_t* const result)
{
    si32_t candidate = (si32_t)0;
    si32_u32_t candidate_u = (si32_u32_t)0U;
    const si32_u32_t i32_max_u = (si32_u32_t)SI32_I32_MAX;
    si32_bool_t is_p = SI32_FALSE;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)2)
    {
        candidate_u = (si32_u32_t)2U;
    }

    else
    {
        if((si32_u32_t)n >= i32_max_u)
        {
            return SI32_ERROR_OVERFLOW;
        }

        candidate_u = (si32_u32_t)n + (si32_u32_t)1U;
    }

    for(;;)
    {
        candidate = (si32_t)candidate_u;
        (void)si32_nth_is_prime_f(candidate, &is_p);
        if(is_p == SI32_TRUE)
        {
            *result = candidate;
            return SI32_SUCCESS;
        }
        /*
         * candidate_u is initialized in [2, SI32_I32_MAX].
         * The upper endpoint SI32_I32_MAX is prime, so the loop returns
         * before unsigned wrap can occur.
         */
        candidate_u += (si32_u32_t)1U;
    }
}

si32_error_t si32_nth_prev_prime_f(const si32_t n, si32_t* const result)
{
    si32_t candidate = (si32_t)0;
    si32_u32_t candidate_u = (si32_u32_t)0U;
    si32_bool_t is_p = SI32_FALSE;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)2)
    {
        return SI32_ERROR_NOT_FOUND;
    }

    candidate_u = (si32_u32_t)n - (si32_u32_t)1U;

    for(;;)
    {
        candidate = (si32_t)candidate_u;
        (void)si32_nth_is_prime_f(candidate, &is_p);
        if(is_p == SI32_TRUE)
        {
            *result = candidate;
            return SI32_SUCCESS;
        }
        /*
         * candidate_u is initialized as n-1 with n > 2.
         * The lower endpoint 2 is prime, so the loop returns
         * before unsigned wrap can occur.
         */
        candidate_u -= (si32_u32_t)1U;
    }
}

SI32_ATTR_CONST si32_bool_t si32_nth_is_coprime_f(const si32_t a, const si32_t b)
{
    return (internal_gcd64((si32_i64_t)internal_abs_i32(a), (si32_i64_t)internal_abs_i32(b)) == (si32_i64_t)1)
               ? SI32_TRUE
               : SI32_FALSE;
}

si32_error_t si32_nth_prime_count_approx_f(const si32_t n, si32_t* const result)
{
    si32_i64_t approx = (si32_i64_t)0;
    si32_t bits = (si32_t)0;
    si32_t v = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)2)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    /* Approximate ln(n): count bits, multiply by ln(2) ~= 45426/65536 */
    v = n;
    bits = (si32_t)0;

    while(v > (si32_t)1)
    {
        v >>= (si32_t)1;
        bits++;
    }

    /* ln(n) ~= bits * 45426 / 65536 (Q16 representation of ln(2)) */
    approx = (si32_i64_t)n * (si32_i64_t)65536 / ((si32_i64_t)bits * (si32_i64_t)45426);

    *result = (si32_t)approx;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_smallest_factor_f(const si32_t n, si32_t* const result)
{
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)1)
    {
        return SI32_ERROR_DOMAIN;
    }

    if((n & (si32_t)1) == (si32_t)0)
    {
        *result = (si32_t)2;
        return SI32_SUCCESS;
    }

    for(i = (si32_t)3; (si32_i64_t)i * (si32_i64_t)i <= (si32_i64_t)n; i += (si32_t)2)
    {
        if((n % i) == (si32_t)0)
        {
            *result = i;
            return SI32_SUCCESS;
        }
    }

    /* n itself is prime */
    *result = n;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Euler totient, factor counting *
 * ---------------------------------------------------------------------- */

si32_error_t si32_nth_euler_totient_f(const si32_t n, si32_t* const result)
{
    si32_t v = (si32_t)0;
    si32_t phi = (si32_t)0;
    si32_t p = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    v = n;
    phi = n;

    /* Trial-division formula */
    if((v & (si32_t)1) == (si32_t)0)
    {
        phi -= phi / (si32_t)2;
        while((v & (si32_t)1) == (si32_t)0)
        {
            v >>= (si32_t)1;
        }
    }

    for(p = (si32_t)3; (si32_i64_t)p * (si32_i64_t)p <= (si32_i64_t)v; p += (si32_t)2)
    {
        if((v % p) == (si32_t)0)
        {
            phi -= phi / p;

            while((v % p) == (si32_t)0)
            {
                v /= p;
            }
        }
    }

    if(v > (si32_t)1)
    {
        phi -= phi / v;
    }

    *result = phi;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_count_factors_f(const si32_t n, si32_t* const result)
{
    si32_t v = (si32_t)0;
    si32_t count = (si32_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    count = (si32_t)1;
    v = n;

    /* Count divisors via factorisation */
    for(i = (si32_t)2; (si32_i64_t)i * (si32_i64_t)i <= (si32_i64_t)v; i++)
    {
        if((v % i) == (si32_t)0)
        {
            si32_t exp = (si32_t)0;

            while((v % i) == (si32_t)0)
            {
                exp++;
                v /= i;
            }

            count *= (exp + (si32_t)1);
        }
    }

    if(v > (si32_t)1)
    {
        count *= (si32_t)2;
    }

    *result = count;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_omega_f(const si32_t n, si32_t* const result)
{
    si32_t v = (si32_t)0;
    si32_t count = (si32_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    v = n;
    count = (si32_t)0;

    if((v & (si32_t)1) == (si32_t)0)
    {
        count++;
        while((v & (si32_t)1) == (si32_t)0)
        {
            v >>= (si32_t)1;
        }
    }

    for(i = (si32_t)3; (si32_i64_t)i * (si32_i64_t)i <= (si32_i64_t)v; i += (si32_t)2)
    {
        if((v % i) == (si32_t)0)
        {
            count++;
            while((v % i) == (si32_t)0)
            {
                v /= i;
            }
        }
    }

    if(v > (si32_t)1)
    {
        count++;
    }

    *result = count;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Sequences *
 * ---------------------------------------------------------------------- */

si32_error_t si32_nth_factorial_f(const si32_t n, si32_t* const result)
{
    si32_t acc = (si32_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    acc = (si32_t)1;

    for(i = (si32_t)2; i <= n; i++)
    {
        if((si32_i64_t)acc * (si32_i64_t)i > SI32_I64_BOUND_MAX)
        {
            return SI32_ERROR_OVERFLOW;
        }

        acc *= i;
    }

    *result = acc;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_fibonacci_f(const si32_t n, si32_t* const result)
{
    si32_t a = (si32_t)0;
    si32_t b = (si32_t)0;
    si32_t c = (si32_t)0;
    si32_t i = (si32_t)0;
    si32_i64_t sum = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(n == (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    if(n == (si32_t)1)
    {
        *result = (si32_t)1;
        return SI32_SUCCESS;
    }

    a = (si32_t)0;
    b = (si32_t)1;

    for(i = (si32_t)2; i <= n; i++)
    {
        sum = (si32_i64_t)a + (si32_i64_t)b;
        if(sum > SI32_I64_BOUND_MAX)
        {
            return SI32_ERROR_OVERFLOW;
        }

        c = (si32_t)sum;
        a = b;
        b = c;
    }

    *result = b;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_fibonacci_mod_f(const si32_t n, const si32_t m, si32_t* const result)
{
    si32_i64_t a = (si32_i64_t)0;
    si32_i64_t b = (si32_i64_t)0;
    si32_i64_t c = (si32_i64_t)0;
    si32_i64_t md = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(m <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    md = (si32_i64_t)m;

    if(n == (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    if(n == (si32_t)1)
    {
        *result = (si32_t)(1 % m);
        return SI32_SUCCESS;
    }

    a = (si32_i64_t)0;
    b = (si32_i64_t)1;

    for(i = (si32_t)2; i <= n; i++)
    {
        c = (a + b) % md;
        a = b;
        b = c;
    }

    *result = (si32_t)b;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_lucas_f(const si32_t n, si32_t* const result)
{
    si32_t a = (si32_t)0;
    si32_t b = (si32_t)0;
    si32_t c = (si32_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(n == (si32_t)0)
    {
        *result = (si32_t)2;
        return SI32_SUCCESS;
    }

    if(n == (si32_t)1)
    {
        *result = (si32_t)1;
        return SI32_SUCCESS;
    }

    a = (si32_t)2;
    b = (si32_t)1;

    for(i = (si32_t)2; i <= n; i++)
    {
        if((si32_i64_t)a + (si32_i64_t)b > SI32_I64_BOUND_MAX)
        {
            return SI32_ERROR_OVERFLOW;
        }

        c = a + b;
        a = b;
        b = c;
    }

    *result = b;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_tribonacci_f(const si32_t n, si32_t* const result)
{
    si32_t a = (si32_t)0;
    si32_t b = (si32_t)0;
    si32_t c = (si32_t)0;
    si32_t d = (si32_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(n == (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    if(n == (si32_t)1)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    if(n == (si32_t)2)
    {
        *result = (si32_t)1;
        return SI32_SUCCESS;
    }

    a = (si32_t)0;
    b = (si32_t)0;
    c = (si32_t)1;

    for(i = (si32_t)3; i <= n; i++)
    {
        si32_i64_t sum = (si32_i64_t)a + (si32_i64_t)b + (si32_i64_t)c;

        if(sum > SI32_I64_BOUND_MAX)
        {
            return SI32_ERROR_OVERFLOW;
        }

        d = (si32_t)sum;
        a = b;
        b = c;
        c = d;
    }

    *result = c;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Combinatorics *
 * ---------------------------------------------------------------------- */

si32_error_t si32_nth_binomial_f(const si32_t n, const si32_t k, si32_t* const result)
{
    si32_t r = (si32_t)0;
    si32_t i = (si32_t)0;
    si32_t eff_k = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((n < (si32_t)0) || (k < (si32_t)0) || (k > n))
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    /* Use symmetry C(n,k) == C(n, n-k) */
    eff_k = (k < (n - k)) ? k : (n - k);

    r = (si32_t)1;

    for(i = (si32_t)0; i < eff_k; i++)
    {
        const si32_i64_t numerator = (si32_i64_t)r * (((si32_i64_t)n) - ((si32_i64_t)i));
        const si32_i64_t denominator = ((si32_i64_t)i + (si32_i64_t)1);
        si32_i64_t new_r = numerator / denominator;

        if(new_r > SI32_I64_BOUND_MAX)
        {
            return SI32_ERROR_OVERFLOW;
        }

        r = (si32_t)new_r;
    }

    *result = r;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_falling_factorial_f(const si32_t n, const si32_t k, si32_t* const result)
{
    si32_i64_t acc = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(k < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    acc = (si32_i64_t)1;

    for(i = (si32_t)0; i < k; i++)
    {
        acc *= ((si32_i64_t)n - (si32_i64_t)i);

        if((acc > SI32_I64_BOUND_MAX) || (acc < SI32_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }
    }

    *result = (si32_t)acc;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_rising_factorial_f(const si32_t n, const si32_t k, si32_t* const result)
{
    si32_i64_t acc = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(k < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    acc = (si32_i64_t)1;

    for(i = (si32_t)0; i < k; i++)
    {
        acc *= ((si32_i64_t)n + (si32_i64_t)i);

        if((acc > SI32_I64_BOUND_MAX) || (acc < SI32_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }
    }

    *result = (si32_t)acc;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_derangement_f(const si32_t n, si32_t* const result)
{
    si32_i64_t prev_prev = (si32_i64_t)0;
    si32_i64_t prev = (si32_i64_t)0;
    si32_i64_t curr = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(n == (si32_t)0)
    {
        *result = (si32_t)1;
        return SI32_SUCCESS;
    }

    if(n == (si32_t)1)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    prev_prev = (si32_i64_t)1;
    prev = (si32_i64_t)0;

    for(i = (si32_t)2; i <= n; i++)
    {
        curr = (((si32_i64_t)i - (si32_i64_t)1) * (prev_prev + prev));

        if(curr > SI32_I64_BOUND_MAX)
        {
            return SI32_ERROR_OVERFLOW;
        }

        prev_prev = prev;
        prev = curr;
    }

    *result = (si32_t)prev;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST static si32_i64_t internal_pow_i64(const si32_t base, const si32_t exp)
{
    si32_i64_t power = (si32_i64_t)1;
    si32_t i = (si32_t)0;

    for(i = (si32_t)0; i < exp; i++)
    {
        power *= (si32_i64_t)base;
    }

    return power;
}

si32_error_t si32_nth_stirling2_f(const si32_t n, const si32_t k, si32_t* const result)
{
    /* S(n,k) = (1/k!) * sum_{j=0}^{k} (-1)^(k-j) * C(k,j) * j^n */
    si32_i64_t sum = (si32_i64_t)0;
    si32_t j = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((k < (si32_t)0) || (k > n))
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    if(k == (si32_t)0)
    {
        *result = (n == (si32_t)0) ? (si32_t)1 : (si32_t)0;
        return SI32_SUCCESS;
    }

    sum = (si32_i64_t)0;

    for(j = (si32_t)0; j <= k; j++)
    {
        si32_t binom = 0;
        si32_i64_t jp_n = (si32_i64_t)0;
        si32_i64_t term = (si32_i64_t)0;
        si32_t dummy = (si32_t)0;

        (void)si32_nth_binomial_f(k, j, &binom);

        jp_n = internal_pow_i64(j, n);

        term = (si32_i64_t)binom * jp_n;

        dummy = (k - j);
        if((dummy & (si32_t)1) != (si32_t)0)
        {
            sum -= term;
        }

        else
        {
            sum += term;
        }
    }

    /* Divide by k! */
    {
        si32_t kfact = 0;

        (void)si32_nth_factorial_f(k, &kfact);

        if(kfact == (si32_t)0)
        {
            return SI32_ERROR_DIVIDE_BY_ZERO;
        }

        sum /= (si32_i64_t)kfact;
    }

    if(sum > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)sum;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_bell_number_f(const si32_t n, si32_t* const result)
{
    /* B(n) = sum_{k=0}^{n} S(n,k) */
    si32_i64_t sum = (si32_i64_t)0;
    si32_t k = (si32_t)0;
    si32_t s = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    sum = (si32_i64_t)0;

    for(k = (si32_t)0; k <= n; k++)
    {
        si32_error_t e = si32_nth_stirling2_f(n, k, &s);
        if(e != SI32_SUCCESS)
        {
            return e;
        }

        sum += (si32_i64_t)s;
    }

    *result = (si32_t)sum;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_integer_partition_count_f(const si32_t n, si32_t* const result)
{
    /* p(n) via pentagonal recurrence (Euler's pentagonal theorem). * We allocate a local table up to n = 100 max to
     * stay stack-safe. */
    si32_t table[101] = {0};
    si32_t i = (si32_t)0;
    si32_t k = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(n > (si32_t)100)
    {
        return SI32_ERROR_OVERFLOW;
    }

    table[0] = (si32_t)1;

    for(i = (si32_t)1; i <= n; i++)
    {
        table[i] = (si32_t)0;
    }

    for(i = (si32_t)1; i <= n; i++)
    {
        /* Pentagonal numbers: g_k = k*(3k-1)/2 and k*(3k+1)/2 for k=1,2,... */
        k = (si32_t)1;

        for(;;)
        {
            si32_t g1 = (k * ((3 * k) - 1)) / 2;
            si32_t g2 = (k * ((3 * k) + 1)) / 2;
            si32_t sign = ((k & (si32_t)1) != (si32_t)0) ? (si32_t)1 : (si32_t)(-1);

            if(g1 > i)
            {
                break;
            }

            table[i] += sign * table[i - g1];

            if(g2 <= i)
            {
                table[i] += sign * table[i - g2];
            }

            k++;
        }
    }

    *result = table[n];
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Number properties *
 * ---------------------------------------------------------------------- */

si32_error_t si32_nth_mobius_f(const si32_t n, si32_t* const result)
{
    si32_t v = (si32_t)0;
    si32_t count = (si32_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    v = n;
    count = (si32_t)0;

    if((v & (si32_t)1) == (si32_t)0)
    {
        v >>= (si32_t)1;
        count++;

        if((v & (si32_t)1) == (si32_t)0)
        {
            /* Square factor */
            *result = (si32_t)0;
            return SI32_SUCCESS;
        }
    }

    for(i = (si32_t)3; (si32_i64_t)i * (si32_i64_t)i <= (si32_i64_t)v; i += (si32_t)2)
    {
        if((v % i) == (si32_t)0)
        {
            v /= i;
            count++;

            if((v % i) == (si32_t)0)
            {
                *result = (si32_t)0;
                return SI32_SUCCESS;
            }
        }
    }

    if(v > (si32_t)1)
    {
        count++;
    }

    *result = ((count & (si32_t)1) != (si32_t)0) ? (si32_t)(-1) : (si32_t)1;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_sum_of_divisors_f(const si32_t n, si32_t* const result)
{
    si32_i64_t sum = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    sum = (si32_i64_t)0;

    for(i = (si32_t)1; (si32_i64_t)i * (si32_i64_t)i <= (si32_i64_t)n; i++)
    {
        if((n % i) == (si32_t)0)
        {
            sum += (si32_i64_t)i;

            if(i != (n / i))
            {
                sum += ((si32_i64_t)n / (si32_i64_t)i);
            }
        }
    }

    if(sum > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)sum;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_nth_is_squarefree_f(const si32_t n)
{
    si32_u32_t n_abs = (si32_u32_t)0U;
    si32_t i = (si32_t)0;

    if(n == (si32_t)0)
    {
        return SI32_FALSE;
    }

    if((n == (si32_t)1) || (n == (si32_t)(-1)))
    {
        return SI32_TRUE;
    }

    n_abs = (n < (si32_t)0) ? ((si32_u32_t)0U - (si32_u32_t)n) : (si32_u32_t)n;

    if((n_abs & 3U) == 0U)
    {
        return SI32_FALSE;
    }

    /* Check all odd squares */
    for(i = (si32_t)3; (si32_i64_t)i * (si32_i64_t)i <= (si32_i64_t)n_abs; i += (si32_t)2)
    {
        if((si32_i64_t)n_abs % ((si32_i64_t)i * (si32_i64_t)i) == (si32_i64_t)0)
        {
            return SI32_FALSE;
        }
    }

    return SI32_TRUE;
}

SI32_ATTR_CONST si32_bool_t si32_nth_is_perfect_number_f(const si32_t n)
{
    si32_t s = 0;

    if(n <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    (void)si32_nth_sum_of_divisors_f(n, &s);

    /* sum of divisors == 2n (includes n itself) */
    return ((si32_i64_t)s == (si32_i64_t)2 * (si32_i64_t)n) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_nth_is_abundant_f(const si32_t n)
{
    si32_t s = 0;

    if(n <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    (void)si32_nth_sum_of_divisors_f(n, &s);

    return ((si32_i64_t)s > (si32_i64_t)2 * (si32_i64_t)n) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_nth_is_deficient_f(const si32_t n)
{
    si32_t s = 0;

    if(n <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    (void)si32_nth_sum_of_divisors_f(n, &s);

    return ((si32_i64_t)s < (si32_i64_t)2 * (si32_i64_t)n) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_nth_isqrt_exact_f(const si32_t a, si32_t* const result)
{
    si32_t r = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(a == (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    /* Newton's method integer sqrt */
    {
        si32_t x0 = (si32_t)0;
        si32_t x1 = (si32_t)0;

        x0 = a;
        x1 = (x0 + (si32_t)1) / (si32_t)2;

        while(x1 < x0)
        {
            x0 = x1;
            x1 = (x0 + (a / x0)) / (si32_t)2;
        }

        r = x0;
    }

    if((si32_i64_t)r * (si32_i64_t)r != (si32_i64_t)a)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Number-theoretic symbols *
 * ---------------------------------------------------------------------- */

si32_error_t si32_nth_legendre_symbol_f(const si32_t a, const si32_t p, si32_t* const result)
{
    si32_t r = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_bool_t is_p = SI32_FALSE;
        (void)si32_nth_is_prime_f(p, &is_p);
        if(is_p == SI32_FALSE)
        {
            return SI32_ERROR_DOMAIN;
        }
    }

    if(p == (si32_t)2)
    {
        *result = (si32_t)1;
        return SI32_SUCCESS;
    }

    /* Euler criterion: (a/p) = a^((p-1)/2) mod p */
    (void)si32_nth_powmod_f(((a % p) + p) % p, (p - 1) / 2, p, &r);

    if(r == (si32_t)0)
    {
        *result = (si32_t)0;
    }

    else if(r == (si32_t)1)
    {
        *result = (si32_t)1;
    }

    else
    {
        *result = (si32_t)(-1);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_nth_jacobi_symbol_f(const si32_t a, const si32_t n, si32_t* const result)
{
    si32_i64_t aa = (si32_i64_t)0;
    si32_i64_t nn = (si32_i64_t)0;
    si32_t j = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((n <= (si32_t)0) || ((n & (si32_t)1) == (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    aa = ((((si32_i64_t)a % (si32_i64_t)n) + (si32_i64_t)n) % (si32_i64_t)n);
    nn = (si32_i64_t)n;
    j = (si32_t)1;

    while(aa != (si32_i64_t)0)
    {
        while((aa & (si32_i64_t)1) == (si32_i64_t)0)
        {
            aa >>= (si32_i64_t)1;

            {
                si32_i64_t nr = nn % (si32_i64_t)8;

                if((nr == (si32_i64_t)3) || (nr == (si32_i64_t)5))
                {
                    j = -j;
                }
            }
        }

        {
            si32_i64_t tmp = aa;
            aa = nn;
            nn = tmp;
        }

        if(((aa % (si32_i64_t)4) == (si32_i64_t)3) && ((nn % (si32_i64_t)4) == (si32_i64_t)3))
        {
            j = -j;
        }

        aa = aa % nn;
    }

    *result = (nn == (si32_i64_t)1) ? j : (si32_t)0;
    return SI32_SUCCESS;
}

static void internal_factor_twos(const si32_t value, si32_t* const odd_part, si32_t* const shift_count)
{
    si32_t q_val = value;
    si32_t s_val = (si32_t)0;

    while((q_val & (si32_t)1) == (si32_t)0)
    {
        q_val >>= (si32_t)1;
        s_val++;
    }

    *odd_part = q_val;
    *shift_count = s_val;
}

SI32_ATTR_PURE static si32_t internal_find_quadratic_non_residue(const si32_t p)
{
    si32_t z = (si32_t)2;
    si32_t leg = (si32_t)0;

    do
    {
        (void)si32_nth_legendre_symbol_f(z, p, &leg);
        if(leg != (si32_t)(-1))
        {
            z++;
        }
    } while(leg != (si32_t)(-1));

    return z;
}

static si32_error_t internal_tonelli_shanks_step(const si32_t p, si32_t* const m, si32_t* const c, si32_t* const t,
                                                 si32_t* const r)
{
    si32_t b = (si32_t)0;
    si32_t j = (si32_t)0;
    si32_t ls = (si32_t)0;
    si32_t tmp = (si32_t)0;
    si32_t tt = *t;

    for(j = (si32_t)1; j < *m; j++)
    {
        (void)si32_nth_mulmod_f(tt, tt, p, &tt);
        if(tt == (si32_t)1)
        {
            ls = j;
            break;
        }
    }

    if(ls == (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    b = *c;
    {
        si32_u32_t pow_count = (si32_u32_t)(*m) - (si32_u32_t)ls - 1U;
        si32_u32_t pw = (si32_u32_t)0U;

        for(pw = 0U; pw < pow_count; pw++)
        {
            (void)si32_nth_mulmod_f(b, b, p, &b);
        }
    }

    *m = ls;
    (void)si32_nth_mulmod_f(*c, b, p, &tmp);
    *c = tmp;
    (void)si32_nth_mulmod_f(*t, b, p, &tmp);
    (void)si32_nth_mulmod_f(tmp, b, p, t);
    (void)si32_nth_mulmod_f(*r, b, p, r);

    return SI32_SUCCESS;
}

si32_error_t si32_nth_tonelli_shanks_f(const si32_t n, const si32_t p, si32_t* const result)
{
    si32_t q_val = (si32_t)0;
    si32_t sqrt_exp = (si32_t)0;
    si32_t s_val = (si32_t)0;
    si32_t z = (si32_t)0;
    si32_t m = (si32_t)0;
    si32_t c = (si32_t)0;
    si32_t t = (si32_t)0;
    si32_t r = (si32_t)0;
    si32_t leg = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_bool_t is_p = SI32_FALSE;
        (void)si32_nth_is_prime_f(p, &is_p);
        if(is_p == SI32_FALSE)
        {
            return SI32_ERROR_DOMAIN;
        }
    }

    if((n % p) == (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    (void)si32_nth_legendre_symbol_f(n, p, &leg);
    if(leg != (si32_t)1)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(p == (si32_t)2)
    {
        *result = (si32_t)1;
        return SI32_SUCCESS;
    }

    /* Factor p-1 = Q * 2^S */
    internal_factor_twos(p - (si32_t)1, &q_val, &s_val);

    if(s_val == (si32_t)1)
    {
        sqrt_exp = (si32_t)(((si32_i64_t)p + (si32_i64_t)1) / (si32_i64_t)4);
        *result = internal_powmod_u32(n, (si32_u32_t)sqrt_exp, p);
        return SI32_SUCCESS;
    }

    z = internal_find_quadratic_non_residue(p);

    m = s_val;
    c = internal_powmod_u32(z, (si32_u32_t)q_val, p);
    t = internal_powmod_u32(n, (si32_u32_t)q_val, p);
    sqrt_exp = (si32_t)(((si32_i64_t)q_val + (si32_i64_t)1) / (si32_i64_t)2);
    r = internal_powmod_u32(n, (si32_u32_t)sqrt_exp, p);

    /* Each iteration reduces m because 1 <= ls < m whenever t != 1, so the * loop terminates in at most s_val - 1
     * iterations. */
    while(t != (si32_t)1)
    {
        si32_error_t step_err = internal_tonelli_shanks_step(p, &m, &c, &t, &r);
        if(step_err != SI32_SUCCESS)
        {
            return step_err;
        }
    }

    *result = r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Polygonal numbers *
 * ---------------------------------------------------------------------- */

si32_error_t si32_nth_pentagonal_f(const si32_t n, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    r = (si32_i64_t)n * (((si32_i64_t)3 * (si32_i64_t)n) - (si32_i64_t)1) / (si32_i64_t)2;

    if(r > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_nth_tetrahedral_f(const si32_t n, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    r = (si32_i64_t)n * ((si32_i64_t)n + (si32_i64_t)1) * ((si32_i64_t)n + (si32_i64_t)2) / (si32_i64_t)6;

    if(r > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * GF(2^8) operations *
 * ---------------------------------------------------------------------- */

si32_error_t si32_nth_gf256_mul_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_u32_t aa = (si32_u32_t)0U;
    si32_u32_t bb = (si32_u32_t)0U;
    si32_u32_t prod = (si32_u32_t)0U;
    si32_u32_t mask = (si32_u32_t)0U;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    aa = (si32_u32_t)a & 0xFFU;
    bb = (si32_u32_t)b & 0xFFU;
    prod = 0U;

    for(i = (si32_t)0; i < (si32_t)8; i++)
    {
        if((bb & 1U) != 0U)
        {
            prod ^= aa;
        }

        mask = (aa & 0x80U) ? 0xFFU : 0U;
        aa = (aa << 1U) ^ (mask & 0x1BU); /* poly 0x11B reduced mod 0x100 */
        bb >>= 1U;
    }

    {
        const si32_u32_t prod_byte = prod & 0xFFU;

        *result = (si32_t)prod_byte;
    }
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Discrete logarithm (baby-step giant-step)
 * * ---------------------------------------------------------------------- */

static si32_t internal_discrete_log_step_limit(const si32_t mod)
{
    si32_t m_step = (si32_t)1;
    const si32_i64_t sq = (si32_i64_t)mod;

    while((si32_i64_t)m_step * (si32_i64_t)m_step < sq)
    {
        m_step++;
    }

    if(m_step > (si32_t)200)
    {
        m_step = (si32_t)200;
    }

    return m_step;
}

static void internal_discrete_log_init_baby_table(const si32_t base, const si32_t mod, const si32_t m_step,
                                                  si32_t* const baby, si32_t* const baby_val)
{
    si32_t baby_cur = (si32_t)1;
    si32_t j = (si32_t)0;

    for(j = (si32_t)0; j < m_step; j++)
    {
        baby[j] = j;
        baby_val[j] = baby_cur;
        (void)si32_nth_mulmod_f(baby_cur, base, mod, &baby_cur);
    }
}

si32_error_t si32_nth_discrete_log_f(const si32_t base, const si32_t target, const si32_t mod, si32_t* const result)
{
    /* Baby-step giant-step. Requires O(sqrt(mod)) space: cap at sqrt(2^31) ~= 46341. * We use a flat walk instead of a
     * hash table to keep zero-alloc constraint. * For large mod this is slow but correct and safe. */

    si32_t baby[200] = {0};
    si32_t baby_val[200] = {0};
    si32_t m_step = (si32_t)0;
    si32_t giant = (si32_t)0;
    si32_t step = (si32_t)0;
    si32_t i = (si32_t)0;
    si32_t j = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(mod <= (si32_t)1)
    {
        return SI32_ERROR_DOMAIN;
    }

    m_step = internal_discrete_log_step_limit(mod);

    internal_discrete_log_init_baby_table(base, mod, m_step, baby, baby_val);

    /* Giant step: base^(-m) mod p */
    step = internal_powmod_u32(base, (si32_u32_t)m_step, mod);

    {
        si32_t inv_step = (si32_t)0;
        si32_error_t err = si32_nth_modinv_f(step, mod, &inv_step);
        if(err != SI32_SUCCESS)
        {
            return SI32_ERROR_NOT_FOUND;
        }
        step = inv_step;
    }
    giant = target;

    for(i = (si32_t)0; i < m_step; i++)
    {
        /* Search baby table */
        for(j = (si32_t)0; j < m_step; j++)
        {
            if(baby_val[j] == giant)
            {
                *result = (i * m_step) + baby[j];
                return SI32_SUCCESS;
            }
        }

        /* giant = target * (base^m)^(-i) = target * (base^m)^(p-1-i) */
        (void)si32_nth_mulmod_f(giant, step, mod, &giant);
    }

    return SI32_ERROR_NOT_FOUND;
}

/* ------------------------------------------------------------------------- * Multiplicative order *
 * ---------------------------------------------------------------------- */

si32_error_t si32_nth_order_mod_f(const si32_t a, const si32_t m, si32_t* const result)
{
    si32_t base_mod = (si32_t)0;
    si32_t r = (si32_t)0;
    si32_t k = (si32_t)0;
    si32_t phi = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(m <= (si32_t)1)
    {
        return SI32_ERROR_DOMAIN;
    }

    (void)si32_nth_euler_totient_f(m, &phi);

    base_mod = (si32_t)internal_normalize_mod_u64(a, m);
    r = (si32_t)1;

    for(k = (si32_t)1; k <= phi; k++)
    {
        (void)si32_nth_mulmod_f(r, base_mod, m, &r);

        if(r == (si32_t)1)
        {
            *result = k;
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_NOT_FOUND;
}
