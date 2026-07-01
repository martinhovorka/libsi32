// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_number_theory.h
 * @brief GCD, LCM, modular arithmetic, primality, combinatorics, and sequences.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Classical number-theoretic algorithms for cryptographic key
 * generation, protocol parameter validation, and combinatorial
 * computations.  This header provides operations to:
 *
 *  - compute GCD and LCM via the Euclidean algorithm;
 *  - solve Bezout's identity via extended Euclidean algorithm;
 *  - compute modular inverse, modular exponentiation, and modular
 *    add/sub/multiply;
 *  - compute Euler's totient function;
 *  - test primality and find the next prime;
 *  - evaluate the Jacobi symbol;
 *  - generate Fibonacci numbers and binomial coefficients;
 *  - compute integer square root and test perfect squares;
 *  - test power-of-two and perform trial division steps.
 *
 * All operations use si32_t or si32_i64_t widening where needed and
 * avoid dynamic allocation.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_NUMBER_THEORY_H
#define SI32_NUMBER_THEORY_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup number_theory Number Theory
 *  @brief GCD, LCM, modular arithmetic, primality, combinatorics, and sequences.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  Complexity varies per function and is individually annotated with a
 *  @note Complexity entry. Functions without an annotation are O(1).
 *  @see si32_math.h
 *  @see si32_division.h
 *  @see si32_random.h  Pseudo-random number generation: LCG, XORshift, range mapping, and whitening.
 *  @see si32_rational.h  Rational number arithmetic with exact fractions.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                   | Effect                            | Detection                         | Mitigation                            |
 *  |--------------------------------|-----------------------------------|-----------------------------------|---------------------------------------|
 *  | GCD of zero inputs             | Undefined or zero result          | Special-case zero handling        | Return zero or operand per convention |
 *  | LCM overflow                   | Product of inputs exceeds 32 bits | 64-bit intermediate lcm = a/gcd*b | Return SI32_ERROR_OVERFLOW            |
 *  | NULL pointer passed            | No result written                 | NULL check at entry               | Return SI32_ERROR_NULL_POINTER        |
 *  | Modular inverse of non-coprime | No inverse exists                 | GCD check before inversion        | Return SI32_ERROR_DOMAIN              |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *  - Integer width: CHAR_BIT == 8; GF(256) arithmetic uses 8-bit byte semantics.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Greatest common divisor of a and b.
 *
 * Iterative Euclidean algorithm on |a| and |b|. gcd(0, 0) is defined as 0.
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[out] result Pointer to store gcd(|a|, |b|). gcd(0,0) = 0.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_gcd_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Extended Euclidean algorithm: compute g, x, y such that a*x + b*y = g = gcd(a,b).
 *
 * Computes the GCD together with Bezout coefficients x and y such that a*x +
 * b*y = gcd(a,b). Used for modular inverse computation and Diophantine
 * equation solving.
 *
 * @param[in]  a First operand.
 * @param[in]  b Second operand.
 * @param[out] g Pointer to store the GCD.
 * @param[out] x Pointer to store the Bezout coefficient for a.
 * @param[out] y Pointer to store the Bezout coefficient for b.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(log(min(a, b))).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_002}
 */
si32_error_t si32_nth_gcd_ext_f(const si32_t a, const si32_t b, si32_t* const g, si32_t* const x, si32_t* const y);

/**
 * @brief Least common multiple of a and b.
 *
 * Computes the least common multiple using lcm(a,b) = |a*b|/gcd(a,b). Overflow
 * is possible since the LCM can be large even for moderate inputs.
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[out] result Pointer to store lcm(|a|, |b|). lcm(0, x) = 0.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_003}
 */
si32_error_t si32_nth_lcm_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Modular multiplicative inverse: find x such that (a * x) == 1 (mod m).
 *
 * Performs the operation in modular arithmetic, reducing the result by the
 * specified modulus. Intermediate calculations use wider types where needed to
 * avoid premature overflow.
 *
 * @param[in]  a      Value to invert.
 * @param[in]  m      Modulus (must be > 0).
 * @param[out] result Pointer to store the inverse in [0, m).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN,
 *         SI32_ERROR_NOT_INVERTIBLE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_004}
 */
si32_error_t si32_nth_modinv_f(const si32_t a, const si32_t m, si32_t* const result);

/**
 * @brief Modular exponentiation: compute (base^exp) mod mod.
 *
 * Computes integer exponentiation by repeated squaring (binary
 * exponentiation). Each intermediate multiplication is overflow-checked, and
 * the function returns early if the result would exceed the 32-bit signed
 * range.
 *
 * @param[in]  base   Base value.
 * @param[in]  exp    Exponent (must be >= 0).
 * @param[in]  mod    Modulus (must be > 0).
 * @param[out] result Pointer to store the result in [0, mod).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_powmod_f(const si32_t base, const si32_t exp, const si32_t mod, si32_t* const result);

/**
 * @brief Modular multiplication: compute (a * b) mod mod without intermediate overflow.
 *
 * Performs the operation in modular arithmetic, reducing the result by the
 * specified modulus. Intermediate calculations use wider types where needed to
 * avoid premature overflow.
 *
 * @param[in]  a      First factor.
 * @param[in]  b      Second factor.
 * @param[in]  mod    Modulus (must be > 0).
 * @param[out] result Pointer to store the result in [0, mod).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_mulmod_f(const si32_t a, const si32_t b, const si32_t mod, si32_t* const result);

/**
 * @brief Compute n! (factorial).
 *
 * Computes the factorial with overflow detection. Factorials grow extremely
 * fast; only inputs up to 12 produce results that fit in a signed 32-bit
 * integer.
 *
 * @param[in]  n      Non-negative integer.
 * @param[out] result Pointer to store n!.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (n < 0),
 *         or SI32_ERROR_OVERFLOW (n > 12 for 32-bit).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_factorial_f(const si32_t n, si32_t* const result);

/**
 * @brief Compute the n-th Fibonacci number (F(0) = 0, F(1) = 1).
 *
 * Iterative summation with 64-bit overflow check at each step.
 * F(n) overflows INT32_MAX for n > 46.
 *
 * @param[in]  n      Non-negative index.
 * @param[out] result Pointer to store F(n).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (n < 0),
 *         or SI32_ERROR_OVERFLOW (n > 46 for 32-bit).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_fibonacci_f(const si32_t n, si32_t* const result);

/**
 * @brief Primality test.
 *
 * Uses trial division with 6k+/-1 optimization.
 *
 * @param[in]  n      Value to test.
 * @param[out] result Pointer to store SI32_TRUE if n is prime, SI32_FALSE otherwise.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result == SI32_TRUE or *result == SI32_FALSE.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_is_prime_f(const si32_t n, si32_bool_t* const result);

/**
 * @brief Find the smallest prime strictly greater than n.
 *
 * Searches sequentially upward from n+1 using trial-division primality.
 *
 * @param[in]  n      Starting value.
 * @param[out] result Pointer to store the next prime.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW.
 * @note Complexity: O(sqrt(n)) per primality test.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_next_prime_f(const si32_t n, si32_t* const result);

/**
 * @brief Find the largest prime strictly less than n.
 *
 * Searches sequentially downward from n-1 using trial-division primality.
 *
 * @param[in]  n      Starting value.
 * @param[out] result Pointer to store the previous prime.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_NOT_FOUND (n <= 2).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_prev_prime_f(const si32_t n, si32_t* const result);

/**
 * @brief Binomial coefficient C(n, k) with overflow checking.
 *
 * Performs the operation using a wider intermediate type where necessary to
 * detect overflow before writing the result. If the mathematical result cannot
 * be represented as a 32-bit signed integer, SI32_ERROR_OVERFLOW is returned
 * and the output pointer is left unchanged.
 *
 * @param[in]  n      Total items (must be >= 0).
 * @param[in]  k      Items chosen (must be in [0, n]).
 * @param[out] result Pointer to store C(n, k).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_binomial_f(const si32_t n, const si32_t k, si32_t* const result);

/**
 * @brief Check if two values are coprime (gcd(a, b) == 1).
 *
 * Computes the greatest common divisor using the Euclidean algorithm. The
 * result is always non-negative regardless of the signs of the inputs. gcd(0,
 * 0) is defined as 0.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @note Complexity: O(log min(|a|, |b|)); Euclidean GCD.
 * @return SI32_TRUE if gcd(|a|, |b|) == 1, SI32_FALSE otherwise.
 * @req{NTH_001}
 */
SI32_ATTR_CONST si32_bool_t si32_nth_is_coprime_f(const si32_t a, const si32_t b);

/**
 * @brief Euler's totient function: count integers in [1, n] coprime to n.
 *
 * Computes phi(n) by trial-division factorization and the product formula.
 *
 * @param[in]  n      Positive integer.
 * @param[out] result Pointer to store phi(n).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (n <= 0).
 * @note Complexity: O(sqrt(n)).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_euler_totient_f(const si32_t n, si32_t* const result);

/**
 * @brief Modular addition: (a + b) mod m without intermediate overflow.
 *
 * Performs the operation in modular arithmetic, reducing the result by the
 * specified modulus. Intermediate calculations use wider types where needed to
 * avoid premature overflow.
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[in]  mod    Modulus (must be > 0).
 * @param[out] result Pointer to store the result in [0, mod).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_addmod_f(const si32_t a, const si32_t b, const si32_t mod, si32_t* const result);

/**
 * @brief Modular subtraction: (a - b) mod m without intermediate overflow.
 *
 * Computes (a - b) mod m via 64-bit widening, adjusting a negative
 * remainder to [0, mod).
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[in]  mod    Modulus (must be > 0).
 * @param[out] result Pointer to store the result in [0, mod).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_submod_f(const si32_t a, const si32_t b, const si32_t mod, si32_t* const result);

/**
 * @brief Approximate prime-counting function: approximate pi(n) via n/ln(n).
 *
 * Approximates pi(n) using integer log2 and the formula n / ln(n).
 *
 * @param[in]  n      Upper bound (must be >= 2).
 * @param[out] result Pointer to store the approximation.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_prime_count_approx_f(const si32_t n, si32_t* const result);

/**
 * @brief Count the number of positive divisors of n.
 *
 * Trial-division factorisation; for each prime factor p^e, multiplies
 * the running count by (e + 1).
 *
 * @param[in]  n      Input value (n > 0).
 * @param[out] result Pointer to store the divisor count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (n <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_count_factors_f(const si32_t n, si32_t* const result);

/**
 * @brief GF(2^8) multiplication using the AES irreducible polynomial (0x11B).
 *
 * Carry-less multiplication with modular reduction by the polynomial
 * x^8 + x^4 + x^3 + x + 1 (0x11B). Inputs are masked to [0, 255].
 *
 * @param[in]  a      First operand (0..255).
 * @param[in]  b      Second operand (0..255).
 * @param[out] result Pointer to store the product in GF(2^8) (0..255).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_gf256_mul_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Jacobi symbol (a/n).
 *
 * Evaluates the Jacobi symbol by iterative reduction using the law of
 * quadratic reciprocity.
 *
 * @param[in]  a      Numerator.
 * @param[in]  n      Denominator (must be odd and > 0).
 * @param[out] result Pointer to store the Jacobi symbol (-1, 0, or 1).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (n <= 0 or n is even).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_jacobi_symbol_f(const si32_t a, const si32_t n, si32_t* const result);

/**
 * @brief Integer square root that errors if a is not a perfect square.
 *
 * Computes floor(sqrt(a)) and verifies r*r == a; returns
 * SI32_ERROR_DOMAIN if a is negative or not a perfect square.
 *
 * @param[in]  a      Non-negative operand.
 * @param[out] result Pointer to store the exact square root.
 * @note Complexity: O(log n); Newton iterations for floor(sqrt(a)).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_isqrt_exact_f(const si32_t a, si32_t* const result);

/**
 * @brief Mobius function mu(n).
 *
 * Trial-division factorisation. Returns 0 if any prime factor has
 * multiplicity > 1, otherwise (-1)^k where k is the number of distinct
 * prime factors.
 *
 * @param[in]  n      Positive integer.
 * @param[out] result Pointer to store mu(n): 0 if n has a squared factor,
 *                    (-1)^k if n is a product of k distinct primes.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (n <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_mobius_f(const si32_t n, si32_t* const result);

/**
 * @brief Sum of positive divisors sigma(n).
 *
 * Trial-division factorisation; sums all positive divisors of n.
 * Overflow-checked via 64-bit accumulation.
 *
 * @param[in]  n      Positive integer.
 * @param[out] result Pointer to store sigma(n).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (n <= 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_sum_of_divisors_f(const si32_t n, si32_t* const result);

/**
 * @brief Check if n has no repeated prime factors (is squarefree).
 *
 * Tests divisibility by p^2 for small primes via trial division.
 *
 * @param[in] n Value to test.
 * @note Complexity: O(sqrt(n)); trial division over primes up to sqrt(|n|).
 * @return SI32_TRUE if |n| is squarefree, SI32_FALSE otherwise.
 * @req{NTH_001}
 */
SI32_ATTR_CONST si32_bool_t si32_nth_is_squarefree_f(const si32_t n);

/**
 * @brief Constant-time modular exponentiation: (base^exp) mod mod.
 *
 * Uses square-and-multiply with a dummy variable so both branches perform
 * the same operations, resisting timing side-channel attacks.
 *
 * @param[in]  base   Base value.
 * @param[in]  exp    Exponent (must be >= 0).
 * @param[in]  mod    Modulus (must be > 0).
 * @param[out] result Pointer to store the result in [0, mod).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_modpow_ct_f(const si32_t base, const si32_t exp, const si32_t mod, si32_t* const result);

/**
 * @brief Chinese Remainder Theorem for two congruences: x == a1 (mod m1), x == a2 (mod m2).
 *
 * Solves the system of two simultaneous congruences using the extended
 * Euclidean algorithm. Returns the unique solution x in [0, lcm(m1,m2)).
 *
 * @param[in]  a1     First residue.
 * @param[in]  m1     First modulus (must be > 0).
 * @param[in]  a2     Second residue.
 * @param[in]  m2     Second modulus (must be > 0).
 * @param[out] result Pointer to store the solution x in [0, lcm(m1, m2)).
 * @param[out] mod    Pointer to store the combined modulus lcm(m1, m2).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (m1 or m2 <= 0),
 *         SI32_ERROR_NOT_INVERTIBLE (no solution), or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_chinese_remainder_f(const si32_t a1, const si32_t m1, const si32_t a2, const si32_t m2,
                                          si32_t* const result, si32_t* const mod);

/**
 * @brief Discrete logarithm via baby-step giant-step: find x such that base^x == target (mod mod).
 *
 * Baby-step giant-step algorithm with a flat table (no dynamic allocation).
 * Returns SI32_ERROR_NOT_FOUND if no solution exists within the order.
 *
 * @param[in]  base   Base (must be coprime to mod).
 * @param[in]  target Target value.
 * @param[in]  mod    Modulus (must be > 0).
 * @param[out] result Pointer to store x.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN, SI32_ERROR_NOT_FOUND.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_discrete_log_f(const si32_t base, const si32_t target, const si32_t mod, si32_t* const result);

/**
 * @brief Legendre symbol (a/p) for odd prime p.
 *
 * Computes the Legendre symbol via Euler's criterion: a^((p-1)/2) mod p.
 *
 * @param[in]  a      Value to test.
 * @param[in]  p      Odd prime modulus (must be an odd prime > 0).
 * @param[out] result Pointer to store the Legendre symbol (-1, 0, or 1).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (p is not a valid odd prime).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_legendre_symbol_f(const si32_t a, const si32_t p, si32_t* const result);

/**
 * @brief Modular square root via Tonelli-Shanks: find x such that x^2 == n (mod p).
 *
 * Implements the Tonelli-Shanks algorithm for computing square roots
 * modulo an odd prime. Returns SI32_ERROR_DOMAIN if n is not a
 * quadratic residue mod p or if p is not prime.
 *
 * @param[in]  n      Value (must be a quadratic residue mod p).
 * @param[in]  p      Odd prime modulus.
 * @param[out] result Pointer to store x in [0, p).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_tonelli_shanks_f(const si32_t n, const si32_t p, si32_t* const result);

/**
 * @brief Compute the n-th Lucas number (L(0) = 2, L(1) = 1).
 *
 * Iterative summation with 64-bit overflow check at each step.
 *
 * @param[in]  n      Non-negative index.
 * @param[out] result Pointer to store L(n).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (n < 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_lucas_f(const si32_t n, si32_t* const result);

/**
 * @brief Stirling number of the second kind S(n, k) with overflow checking.
 *
 * Performs the operation using a wider intermediate type where necessary to
 * detect overflow before writing the result. If the mathematical result cannot
 * be represented as a 32-bit signed integer, SI32_ERROR_OVERFLOW is returned
 * and the output pointer is left unchanged.
 *
 * @param[in]  n      Total elements (must be >= 0).
 * @param[in]  k      Number of non-empty subsets (must be in [0, n]).
 * @param[out] result Pointer to store S(n, k).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_stirling2_f(const si32_t n, const si32_t k, si32_t* const result);

/**
 * @brief Number of integer partitions of n.
 *
 * Euler's pentagonal-number recurrence on a stack-allocated table
 * (n capped at 100).
 *
 * @param[in]  n      Non-negative integer.
 * @param[out] result Pointer to store p(n).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (n < 0),
 *         or SI32_ERROR_OVERFLOW.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_integer_partition_count_f(const si32_t n, si32_t* const result);

/**
 * @brief Falling factorial: n * (n-1) * ... * (n-k+1).
 *
 * Computes the product of k consecutive descending integers starting at n.
 * Overflow-checked using 64-bit widening.
 *
 * @param[in]  n      Base value.
 * @param[in]  k      Number of factors (must be >= 0).
 * @param[out] result Pointer to store the falling factorial.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (k < 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_falling_factorial_f(const si32_t n, const si32_t k, si32_t* const result);

/**
 * @brief Rising factorial: n * (n+1) * ... * (n+k-1).
 *
 * Computes the product of k consecutive ascending integers starting at n.
 * Overflow-checked using 64-bit widening.
 *
 * @param[in]  n      Base value.
 * @param[in]  k      Number of factors (must be >= 0).
 * @param[out] result Pointer to store the rising factorial.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (k < 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_rising_factorial_f(const si32_t n, const si32_t k, si32_t* const result);

/**
 * @brief Number of derangements D(n): permutations with no fixed points.
 *
 * Iterative computation via the recurrence D(n) = (n-1)*(D(n-1)+D(n-2)),
 * with D(0) = 1, D(1) = 0. Overflow-checked via 64-bit widening.
 *
 * @param[in]  n      Non-negative integer.
 * @param[out] result Pointer to store D(n).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (n < 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_derangement_f(const si32_t n, si32_t* const result);

/**
 * @brief Bell number B(n): number of partitions of a set of n elements.
 *
 * Computes B(n) using the Bell triangle (triangle of second-kind
 * Stirling numbers).
 *
 * @param[in]  n      Non-negative integer.
 * @param[out] result Pointer to store B(n).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_DIVIDE_BY_ZERO, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_bell_number_f(const si32_t n, si32_t* const result);

/**
 * @brief N-th pentagonal number: n*(3n-1)/2.
 *
 * Computed via 64-bit widening: n*(3n-1)/2.
 *
 * @param[in]  n      Non-negative integer.
 * @param[out] result Pointer to store the pentagonal number.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_pentagonal_f(const si32_t n, si32_t* const result);

/**
 * @brief N-th tetrahedral number: n*(n+1)*(n+2)/6.
 *
 * Computed via 64-bit widening: n*(n+1)*(n+2)/6.
 *
 * @param[in]  n      Non-negative integer.
 * @param[out] result Pointer to store the tetrahedral number.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (n < 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_tetrahedral_f(const si32_t n, si32_t* const result);

/**
 * @brief Fibonacci number modulo m: F(n) mod m without overflow.
 *
 * Iterative F(n) with each step reduced mod m, preventing intermediate
 * overflow.
 *
 * @param[in]  n      Non-negative index.
 * @param[in]  m      Modulus (must be > 0).
 * @param[out] result Pointer to store F(n) mod m.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_fibonacci_mod_f(const si32_t n, const si32_t m, si32_t* const result);

/**
 * @brief GCD of three values.
 *
 * Computes the greatest common divisor using the Euclidean algorithm. The
 * result is always non-negative regardless of the signs of the inputs. gcd(0,
 * 0) is defined as 0.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @param[in] c Third value.
 * @note Complexity: O(log min(|a|, |b|, |c|)); two Euclidean GCD calls.
 * @return gcd(gcd(a, b), c).
 * @req{NTH_001}
 */
SI32_ATTR_CONST si32_t si32_nth_gcd3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief LCM of three values with overflow check.
 *
 * Performs the operation using a wider intermediate type where necessary to
 * detect overflow before writing the result. If the mathematical result cannot
 * be represented as a 32-bit signed integer, SI32_ERROR_OVERFLOW is returned
 * and the output pointer is left unchanged.
 *
 * @param[in]  a      First value.
 * @param[in]  b      Second value.
 * @param[in]  c      Third value.
 * @param[out] result Pointer to store lcm(lcm(a, b), c).
 * @note Complexity: O(log min(|a|, |b|, |c|)); two LCM calls each with GCD.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_lcm3_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result);

/**
 * @brief Check if n is a perfect number: sigma(n) == 2n.
 *
 * Computes the divisor sum and returns SI32_TRUE when it equals 2n.
 *
 * @param[in] n Value to check (must be > 0).
 * @note Complexity: O(sqrt(n)); divisor sum by trial division.
 * @return SI32_TRUE if n is a perfect number, SI32_FALSE otherwise.
 * @req{NTH_001}
 */
SI32_ATTR_CONST si32_bool_t si32_nth_is_perfect_number_f(const si32_t n);

/**
 * @brief Check if n is an abundant number: sigma(n) > 2n.
 *
 * Computes the divisor sum and returns SI32_TRUE when it exceeds 2n.
 *
 * @param[in] n Value to check (must be > 0).
 * @note Complexity: O(sqrt(n)); divisor sum by trial division.
 * @return SI32_TRUE if n is abundant, SI32_FALSE otherwise.
 * @req{NTH_001}
 */
SI32_ATTR_CONST si32_bool_t si32_nth_is_abundant_f(const si32_t n);

/**
 * @brief Check if n is a deficient number: sigma(n) < 2n.
 *
 * Computes the divisor sum and returns SI32_TRUE when it is less than 2n.
 *
 * @param[in] n Value to check (must be > 0).
 * @note Complexity: O(sqrt(n)); divisor sum by trial division.
 * @return SI32_TRUE if n is deficient, SI32_FALSE otherwise.
 * @req{NTH_001}
 */
SI32_ATTR_CONST si32_bool_t si32_nth_is_deficient_f(const si32_t n);

/**
 * @brief Compute the n-th Tribonacci number.
 *
 * Iterative summation: T(0)=0, T(1)=0, T(2)=1,
 * T(n)=T(n-1)+T(n-2)+T(n-3). Overflow-checked via 64-bit widening.
 *
 * @param[in]  n      Index (must be >= 0).
 * @param[out] result Pointer to store the Tribonacci number.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_tribonacci_f(const si32_t n, si32_t* const result);

/**
 * @brief Count of distinct prime factors omega(n).
 *
 * Counts distinct prime factors via trial division.
 *
 * @param[in]  n      Value (must be > 0).
 * @param[out] result Pointer to store the count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_omega_f(const si32_t n, si32_t* const result);

/**
 * @brief Modular negation: (-a) mod m, always non-negative.
 *
 * Computes the arithmetic negation. In two's-complement, INT32_MIN has no
 * representable positive counterpart, making it the sole overflow case for
 * this operation.
 *
 * @param[in]  a      Value.
 * @param[in]  m      Modulus (must be > 0).
 * @param[out] result Pointer to store the result.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_negmod_f(const si32_t a, const si32_t m, si32_t* const result);

/**
 * @brief Chinese Remainder Theorem for three congruences.
 *
 * Extends the two-congruence CRT by solving the first two, then combining
 * that result with the third congruence.
 *
 * @param[in]  a1     Remainder for first modulus.
 * @param[in]  m1     First modulus (must be > 0).
 * @param[in]  a2     Remainder for second modulus.
 * @param[in]  m2     Second modulus (must be > 0).
 * @param[in]  a3     Remainder for third modulus.
 * @param[in]  m3     Third modulus (must be > 0).
 * @param[out] result Pointer to store the combined result.
 * @param[out] mod    Pointer to store the combined modulus (m1*m2*m3).
 * @note Complexity: O(log min(|m1|, |m2|, |m3|)); two CRT calls each using GCD and modinv.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_DOMAIN, SI32_ERROR_NOT_INVERTIBLE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_crt3_f(const si32_t a1, const si32_t m1, const si32_t a2, const si32_t m2, const si32_t a3,
                             const si32_t m3, si32_t* const result, si32_t* const mod);

/**
 * @brief Smallest prime factor of |n|.
 *
 * Finds the smallest prime factor via trial division with 6k+/-1.
 *
 * @param[in]  n      Value (|n| must be > 1).
 * @param[out] result Pointer to store the smallest prime factor.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_smallest_factor_f(const si32_t n, si32_t* const result);

/**
 * @brief Multiplicative order of a modulo m.
 *
 * Finds the smallest positive k such that a^k == 1 (mod m) by iterative
 * modular multiplication, bounded by phi(m).
 *
 * @param[in]  a      Value (must be coprime to m).
 * @param[in]  m      Modulus (must be > 0).
 * @param[out] result Pointer to store the order.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN, SI32_ERROR_NOT_FOUND.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NTH_001}
 */
si32_error_t si32_nth_order_mod_f(const si32_t a, const si32_t m, si32_t* const result);

/** @} */

#endif /* SI32_NUMBER_THEORY_H */
