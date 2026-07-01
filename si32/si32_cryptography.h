// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_cryptography.h
 * @brief Cryptographic primitives: block cipher rounds, hash functions, key derivation, and modular arithmetic.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Integer building blocks for symmetric and asymmetric cryptographic
 * algorithms.  This header provides single-round and single-step
 * operations for:
 *
 *  - stream ciphers: ChaCha20 quarter-round, RC4 swap step, Trivium mix;
 *  - block ciphers: AES S-box/MixColumns, XTEA, SPECK-64, SIMON-64,
 *    PRESENT, GIFT, DES P-box, Ascon, balanced Feistel rounds;
 *  - hash functions: SHA-256 (Sigma, Ch, Maj, schedule, compression),
 *    SHA-1 auxiliary, BLAKE2s G, Keccak theta, SipHash rounds;
 *  - authentication: HMAC ipad/opad XOR, Poly1305 accumulation;
 *  - key derivation: XOR-based mixer (HKDF-style), MGF1 counter mix;
 *  - modular arithmetic: Montgomery reduction, Barrett reduction,
 *    modular multiply, modular inverse, modular exponentiation;
 *  - LFSR: Galois step with polynomial check;
 *  - utility: zeroize buffer with compiler barrier, big-endian
 *    import/export for multi-limb RSA workflows.
 *
 * Each primitive operates on one round, one byte, or one word at a time
 * so the caller retains full control of scheduling and state management.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_CRYPTOGRAPHY_H
#define SI32_CRYPTOGRAPHY_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup cryptography Cryptographic Primitives
 *  @brief Stream cipher primitives, block cipher building blocks, hash round
 *         functions, public-key support utilities, MAC helpers, and constant-time
 *         cryptographic operations.
 *
 *  @warning These are low-level building blocks. Correct cryptographic security
 *           requires proper composition, key management, and side-channel
 *           mitigation beyond what individual functions can guarantee.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_constant_time.h
 *  @see si32_random.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                      | Effect                             | Detection                            | Mitigation                       |
 *  |-----------------------------------|------------------------------------|--------------------------------------|----------------------------------|
 *  | Key schedule corruption           | Ciphertext produced with wrong key | Round-trip encrypt/decrypt self-test | BIST on known-answer vectors     |
 *  | Side-channel via timing variation | Key material leaked                | Constant-time implementation         | No data-dependent branches       |
 *  | NULL pointer passed               | No cipher operation performed      | NULL check at entry                  | Return SI32_ERROR_NULL_POINTER   |
 *  | Round count incorrect             | Weak or invalid cipher output      | Static round-count constant          | Compile-time assertion on rounds |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required. Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *  - CHAR_BIT == 8; type widths match stdint.h definitions.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/* --- Stream Cipher Primitives -------------------------------------------- */

/**
 * @brief ChaCha20 quarter-round: in-place update of four state words.
 *
 * Applies the standard ARX (add-rotate-XOR) quarter-round transform:
 * a+=b; d^=a; d<<<16; c+=d; b^=c; b<<<12; a+=b; d^=a; d<<<8; c+=d; b^=c; b<<<7.
 *
 * @param[in,out] a Pointer to state word a;
 *                  shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in,out] b Pointer to state word b;
 *                  shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in,out] c Pointer to state word c;
 *                  shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in,out] d Pointer to state word d;
 *                  shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters are unchanged.
 * @req{CRY_001}
 */
si32_error_t si32_cry_chacha20_quarter_round_f(si32_t* const a, si32_t* const b, si32_t* const c, si32_t* const d);

/**
 * @brief SipHash mixing round: in-place update of four state words v0..v3.
 *
 * Applies one SipHash ARX compression round with rotations 13, 16, 17, 21
 * and a half-word rotation on v0 and v2.
 *
 * @param[in,out] v0 Pointer to state word v0;
 *                   shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in,out] v1 Pointer to state word v1;
 *                   shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in,out] v2 Pointer to state word v2;
 *                   shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in,out] v3 Pointer to state word v3;
 *                   shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters are unchanged.
 * @req{CRY_002}
 */
si32_error_t si32_cry_siphash_round_f(si32_t* const v0, si32_t* const v1, si32_t* const v2, si32_t* const v3);

/**
 * @brief RC4 KSA/PRGA swap step: swap elements i and j of the S-array.
 *
 * Exchanges the values stored at two memory locations. Both pointers are
 * validated before the exchange is performed.
 *
 * @param[in,out] s Pointer to the S-array (256 si32_t elements, low 8 bits used);
 *                  shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]     i First index (0..255).
 * @param[in]     j Second index (0..255).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters are unchanged.
 * @req{CRY_003}
 */
si32_error_t si32_cry_rc4_swap_f(si32_t* const s, const si32_t i, const si32_t j);

/**
 * @brief Trivium-style state mixing: XOR three register words.
 *
 * Computes s1 ^ s2 ^ s3 via unsigned XOR and returns the result.
 * This is a single combinational step, not a full Trivium clock cycle.
 *
 * @param[in] s1 State register 1 word.
 * @param[in] s2 State register 2 word.
 * @param[in] s3 State register 3 word.
 * @return Output keystream word.
 * @req{CRY_058}
 */
SI32_ATTR_CONST si32_t si32_cry_trivium_step_f(const si32_t s1, const si32_t s2, const si32_t s3);

/**
 * @brief Galois LFSR step with maximal-length polynomial check.
 *
 * Shifts state right by 1; if the outgoing bit is 1, XORs with poly.
 * Sets is_maximal to SI32_TRUE when next != state.
 *
 * @param[in]  state       Current LFSR state; must be non-zero
 *                         (returns SI32_ERROR_INVALID_ARGUMENT if zero).
 * @param[in]  poly        Feedback polynomial (bit 0 is implicit, set feedback taps).
 * @param[out] next        Pointer to store the next LFSR state;
 *                         shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] is_maximal  Pointer to store SI32_TRUE if the next state differs from
 *                         the current state (no immediate fixed point detected);
 *                         shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters are unchanged.
 * @req{CRY_004}
 */
si32_error_t si32_cry_lfsr_maximal_f(const si32_t state, const si32_t poly, si32_t* const next,
                                     si32_bool_t* const is_maximal);

/* --- Block Cipher Primitives --------------------------------------------- */

/**
 * @brief XTEA encrypt single round (two Feistel steps with delta 0x9E3779B9).
 *
 * Computes one forward XTEA round: v0 is updated using v1, k0, and sum;
 * then sum is advanced by the golden-ratio delta; then v1 is updated
 * using the new v0, k1, and the new sum.
 *
 * @param[in]  v0      Left half of the 64-bit block.
 * @param[in]  v1      Right half of the 64-bit block.
 * @param[in]  k0      Key word 0.
 * @param[in]  k1      Key word 1.
 * @param[in]  sum     Running sum (delta-based round constant).
 * @param[out] new_v0  Pointer to store updated left half;
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] new_v1  Pointer to store updated right half;
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *new_v0 and *new_v1 are unchanged.
 * @req{CRY_005}
 */
si32_error_t si32_cry_xtea_round_f(const si32_t v0, const si32_t v1, const si32_t k0, const si32_t k1, const si32_t sum,
                                   si32_t* const new_v0, si32_t* const new_v1);

/**
 * @brief SPECK-64 encryption round (alpha=8, beta=3 on 32-bit words).
 *
 * Applies one round of SPECK-64:
 * x = (ROR(x,8) + y) XOR k; y = ROL(y,3) XOR x.
 *
 * @param[in]  x   Left word.
 * @param[in]  y   Right word.
 * @param[in]  k   Round key.
 * @param[out] xo  Pointer to store updated left word;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] yo  Pointer to store updated right word;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *xo and *yo are unchanged.
 * @req{CRY_006}
 */
si32_error_t si32_cry_speck32_round_f(const si32_t x, const si32_t y, const si32_t k, si32_t* const xo,
                                      si32_t* const yo);

/**
 * @brief SIMON-64 encryption round (32-bit word Feistel step).
 *
 * Applies one round of SIMON-64:
 * f = (ROL(x,1) AND ROL(x,8)) XOR ROL(x,2) XOR y XOR k;
 * output: (y, x XOR f).
 *
 * @param[in]  x   Left word.
 * @param[in]  y   Right word.
 * @param[in]  k   Round key.
 * @param[out] xo  Pointer to store updated left word;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] yo  Pointer to store updated right word;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *xo and *yo are unchanged.
 * @req{CRY_007}
 */
si32_error_t si32_cry_simon32_round_f(const si32_t x, const si32_t y, const si32_t k, si32_t* const xo,
                                      si32_t* const yo);

/**
 * @brief PRESENT cipher 4-bit S-box lookup.
 *
 * Returns the PRESENT cipher's substitution value for a 4-bit nibble
 * (0-15).  Returns SI32_ERROR_OUT_OF_RANGE for nibble < 0 or > 15.
 *
 * @param[in]  nibble  Input value (0..15); returns SI32_ERROR_OUT_OF_RANGE if outside [0, 15].
 * @param[out] result  Pointer to store the substituted nibble (0..15);
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (nibble > 15).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_008}
 */
si32_error_t si32_cry_present_sbox_f(const si32_t nibble, si32_t* const result);

/**
 * @brief Balanced Feistel network round with XOR round function.
 *
 * new_left = right; new_right = left XOR (right XOR round_key).
 *
 * @param[in]  left       Left half of the block.
 * @param[in]  right      Right half of the block.
 * @param[in]  round_key  Round key.
 * @param[out] new_left   Pointer to store updated left half (= right);
 *                        shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] new_right  Pointer to store updated right half (= left XOR f(right, key));
 *                        shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *new_left and *new_right are unchanged.
 * @req{CRY_009}
 */
si32_error_t si32_cry_feistel_balanced_f(const si32_t left, const si32_t right, const si32_t round_key,
                                         si32_t* const new_left, si32_t* const new_right);

/* --- Hash Primitives ----------------------------------------------------- */

/**
 * @brief SHA-1 auxiliary function F for rounds 0-79.
 *
 * Selects Ch (rounds 0-19), Parity (20-39, 60-79), or Maj (40-59)
 * based on the round index, applying the corresponding bitwise formula.
 *
 * @param[in] b     State word B.
 * @param[in] c     State word C.
 * @param[in] d     State word D.
 * @param[in] round Round index (0..79); selects Ch, Parity, or Maj function.
 * @return Result of the auxiliary function.
 * @req{CRY_059}
 */
SI32_ATTR_CONST si32_t si32_cry_sha1_f_f(const si32_t b, const si32_t c, const si32_t d, const si32_t round);

/**
 * @brief SHA-256 lower-case sigma0: ROTR(x,7) ^ ROTR(x,18) ^ SHR(x,3).
 *
 * Computes the three rotation/shift terms and XORs them together
 * per FIPS 180-4 section 4.1.2.
 *
 * @param[in] x Input word.
 * @return sigma0(x).
 * @req{CRY_060}
 */
SI32_ATTR_CONST si32_t si32_cry_sha256_sigma0_f(const si32_t x);

/**
 * @brief SHA-256 lower-case sigma1: ROTR(x,17) ^ ROTR(x,19) ^ SHR(x,10).
 *
 * Computes the three rotation/shift terms and XORs them together
 * per FIPS 180-4 section 4.1.2.
 *
 * @param[in] x Input word.
 * @return sigma1(x).
 * @req{CRY_042}
 */
SI32_ATTR_CONST si32_t si32_cry_sha256_sigma1_f(const si32_t x);

/**
 * @brief SHA-256 upper-case Sigma0: ROTR(x,2) ^ ROTR(x,13) ^ ROTR(x,22).
 *
 * Computes the three rotation terms and XORs them together
 * per FIPS 180-4 section 4.1.2.
 *
 * @param[in] x Input word.
 * @return Sigma0(x).
 * @req{CRY_043}
 */
SI32_ATTR_CONST si32_t si32_cry_sha256_Sigma0_f(const si32_t x);

/**
 * @brief SHA-256 upper-case Sigma1: ROTR(x,6) ^ ROTR(x,11) ^ ROTR(x,25).
 *
 * Computes the three rotation terms and XORs them together
 * per FIPS 180-4 section 4.1.2.
 *
 * @param[in] x Input word.
 * @return Sigma1(x).
 * @req{CRY_061}
 */
SI32_ATTR_CONST si32_t si32_cry_sha256_Sigma1_f(const si32_t x);

/**
 * @brief SHA-256 compression round step: update d and h in place.
 *
 * Computes T1 = h + Sigma1(e) + Ch(e,f,g) + k + w and T2 = Sigma0(a) + Maj(a,b,c).
 * Updates: h = old_d + T1; d = T1 + T2.
 *
 * @param[in]     a  State word a.
 * @param[in]     b  State word b.
 * @param[in]     c  State word c.
 * @param[in,out] d  Pointer to state word d (updated: d = T1 + T2);
 *                   shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]     e  State word e.
 * @param[in]     f  State word f.
 * @param[in]     g  State word g.
 * @param[in,out] h  Pointer to state word h (updated: h = old_d + T1);
 *                   shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]     w  Message schedule word.
 * @param[in]     k  Round constant.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *d and *h are unchanged.
 * @req{CRY_010}
 */
si32_error_t si32_cry_sha256_round_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const d, const si32_t e,
                                     const si32_t f, const si32_t g, si32_t* const h, const si32_t w, const si32_t k);

/**
 * @brief Keccak theta plane-parity D computation for a single lane.
 *
 * Returns c_xm1 XOR ROL(c_xp1, 1), combining the column parities
 * for the Keccak-f theta step.
 *
 * @param[in] c_xm1  Column parity of column x-1 (mod 5).
 * @param[in] c_xp1  Column parity of column x+1 (mod 5), ROTL by 1.
 * @return D value to XOR into column x.
 * @req{CRY_062}
 */
SI32_ATTR_CONST si32_t si32_cry_keccak_theta_d_f(const si32_t c_xm1, const si32_t c_xp1);

/**
 * @brief SipHash finalization step: XOR the four state words into a 32-bit tag.
 *
 * XORs v2 with 0xFF, applies four SipHash rounds, then returns
 * v0 XOR v1 XOR v2 XOR v3 as the digest.
 *
 * @param[in]  v0     State word v0.
 * @param[in]  v1     State word v1.
 * @param[in]  v2     State word v2.
 * @param[in]  v3     State word v3.
 * @param[out] result Pointer to store the finalized 32-bit hash;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_011}
 */
si32_error_t si32_cry_siphash_finalize_f(const si32_t v0, const si32_t v1, const si32_t v2, const si32_t v3,
                                         si32_t* const result);

/* --- Public-Key Support -------------------------------------------------- */

/**
 * @brief Montgomery reduction: compute t * R^{-1} mod m (single-word approximation).
 *
 * Uses the Montgomery REDC algorithm with R = 2^16: q = t * m_inv (mod 2^32),
 * then r = (t + q*m) >> 16.  Returns SI32_ERROR_DIVIDE_BY_ZERO if m == 0.
 *
 * @param[in]  t      Value to reduce (must satisfy 0 <= t < m*R).
 * @param[in]  m      Modulus (odd, positive).
 * @param[in]  m_inv  Precomputed -m^{-1} mod 2^32.
 * @param[out] result Pointer to store the Montgomery-reduced value;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_012}
 */
si32_error_t si32_cry_montgomery_reduce_f(const si32_t t, const si32_t m, const si32_t m_inv, si32_t* const result);

/**
 * @brief Modular multiplication step: compute (a * b) mod m.
 *
 * Uses 64-bit widening to compute the product without overflow, then
 * reduces modulo m.  Returns SI32_ERROR_DIVIDE_BY_ZERO if m == 0.
 *
 * @param[in]  a      First factor.
 * @param[in]  b      Second factor.
 * @param[in]  m      Modulus (positive).
 * @param[out] result Pointer to store (a * b) mod m;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_013}
 */
si32_error_t si32_cry_montgomery_mul_step_f(const si32_t a, const si32_t b, const si32_t m, si32_t* const result);

/**
 * @brief Barrett reduction: compute a mod m using a precomputed reciprocal.
 *
 * Estimates the quotient via q = (a * m_recip) >> 32, computes
 * r = a - q*m, then conditionally adjusts r into [0, m).
 * Returns SI32_ERROR_DIVIDE_BY_ZERO if m == 0.
 *
 * @param[in]  a        Value to reduce (0 <= a < m^2).
 * @param[in]  m        Modulus (positive).
 * @param[in]  m_recip  Precomputed floor(2^32 / m).
 * @param[out] result   Pointer to store the reduced value in [0, m);
 *                      shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_014}
 */
si32_error_t si32_cry_barrett_reduce_f(const si32_t a, const si32_t m, const si32_t m_recip, si32_t* const result);

/**
 * @brief Small-subgroup check: verify that x^order == 1 (mod mod).
 *
 * Computes modular exponentiation via square-and-multiply and checks
 * whether the result equals 1.  Sets *safe to SI32_TRUE if so.
 *
 * @param[in]  x      Element to test.
 * @param[in]  order  Expected multiplicative order.
 * @param[in]  mod    Modulus.
 * @param[out] safe   Pointer to store SI32_TRUE if x has the expected order;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @note Complexity: O(log order) square-and-multiply iterations.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *safe is SI32_TRUE if the small-subgroup check passes, SI32_FALSE otherwise.
 * @post On any error return, *safe is unchanged.
 * @req{CRY_015}
 */
si32_error_t si32_cry_dh_small_subgroup_check_f(const si32_t x, const si32_t order, const si32_t mod,
                                                si32_bool_t* const safe);

/* --- Key Derivation / MAC ------------------------------------------------ */

/**
 * @brief HMAC ipad: XOR a key word with the ipad constant (0x36363636).
 *
 * Performs key_word ^ 0x36363636 in unsigned arithmetic.
 *
 * @param[in] key_word Key word.
 * @return key_word ^ 0x36363636.
 * @req{CRY_046}
 */
SI32_ATTR_CONST si32_t si32_cry_hmac_ipad_f(const si32_t key_word);

/**
 * @brief HMAC opad: XOR a key word with the opad constant (0x5C5C5C5C).
 *
 * Performs key_word ^ 0x5C5C5C5C in unsigned arithmetic.
 *
 * @param[in] key_word Key word.
 * @return key_word ^ 0x5C5C5C5C.
 * @req{CRY_063}
 */
SI32_ATTR_CONST si32_t si32_cry_hmac_opad_f(const si32_t key_word);

/**
 * @brief Poly1305 key clamp step: apply a simplified 28-bit mask.
 *
 * Clamps @p r to 28 bits via r & 0x0FFFFFFF.  This is a simplified
 * single-word clamp, not the full RFC 7539 four-word r-clamp.
 *
 * @param[in] r  Key word (one of four 32-bit r words, 0-indexed).
 * @return Clamped key word.
 * @req{CRY_047}
 */
SI32_ATTR_CONST si32_t si32_cry_poly1305_clamp_f(const si32_t r);

/**
 * @brief XOR-based mixer: combines prk, info, and counter via bitwise XOR.
 *
 * Computes prk ^ info ^ counter.  This is a simplified single-word mixing
 * step, not a full HKDF-Expand per RFC 5869.
 *
 * @param[in] prk     Pseudo-random key word.
 * @param[in] info    Context/info word.
 * @param[in] counter Block counter (1-based per RFC 5869).
 * @return Mixed output word.
 * @req{CRY_048}
 */
SI32_ATTR_CONST si32_t si32_cry_hkdf_mix_f(const si32_t prk, const si32_t info, const si32_t counter);

/* --- Utility ------------------------------------------------------------- */

/**
 * @brief AES S-box lookup (single byte, table-driven).
 *
 * Looks up the AES SubBytes value for the low 8 bits of @p in using a
 * 256-entry constant table.  Despite the name, this is NOT a bitsliced
 * implementation.
 *
 * @param[in]  in     Input byte (low 8 bits used; bits [31:8] masked off).
 * @param[out] result Pointer to store the S-box output (0-255);
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_016}
 */
si32_error_t si32_cry_aes_sbox_bitslice_f(const si32_t in, si32_t* const result);

/**
 * @brief DES 32-bit P-box permutation (applied after the S-box layer).
 *
 * Rearranges bits according to the standard DES permutation table,
 * extracting each input bit at its permuted position.
 *
 * @param[in] a Input word.
 * @return Permuted output word.
 * @req{CRY_050}
 */
SI32_ATTR_CONST si32_t si32_cry_des_pbox_f(const si32_t a);

/**
 * @brief Modular multiplicative inverse: find x such that a*x == 1 (mod m).
 *
 * Uses an extended-GCD algorithm to compute the modular inverse.
 *
 * @warning Not constant-time: execution time varies with input values.
 *          Not suitable for paths involving secret operands.
 * @note Complexity: O(log min(|a|, |m|)).
 *
 * @param[in]  a      Value to invert.
 * @param[in]  m      Modulus; must be > 0 (returns SI32_ERROR_DIVIDE_BY_ZERO if zero).
 * @param[out] result Pointer to store the inverse in [0, m);
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         SI32_ERROR_NOT_INVERTIBLE.
 * @post On success, *result contains the modular inverse in [0, m).
 * @post On any error return, *result is unchanged.
 * @req{CRY_017}
 */
si32_error_t si32_cry_modinv_f(const si32_t a, const si32_t m, si32_t* const result);

/**
 * @brief XTEA decrypt single round.
 *
 * Inverse of si32_cry_xtea_round_f(): reverses the two Feistel half-round
 * updates.  v1 is restored using (sum + delta) as the key selector (the
 * value that was current when v1 was encrypted); v0 is restored using sum
 * as the key selector.
 *
 * @param[in]  v0      First half of ciphertext block.
 * @param[in]  v1      Second half of ciphertext block.
 * @param[in]  k0      First round key.
 * @param[in]  k1      Second round key.
 * @param[in]  sum     Current round sum.
 * @param[out] new_v0  Pointer to store decrypted first half;
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] new_v1  Pointer to store decrypted second half;
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *new_v0 and *new_v1 are unchanged.
 * @req{CRY_018}
 */
si32_error_t si32_cry_xtea_round_decrypt_f(const si32_t v0, const si32_t v1, const si32_t k0, const si32_t k1,
                                           const si32_t sum, si32_t* const new_v0, si32_t* const new_v1);

/**
 * @brief SPECK-64 decryption round (inverse).
 *
 * Inverse of si32_cry_speck32_round_f(): reverses the ROL/ROR and
 * add/subtract steps to recover the plaintext half-words.
 *
 * @param[in]  x  First half of ciphertext.
 * @param[in]  y  Second half of ciphertext.
 * @param[in]  k  Round key.
 * @param[out] xo Pointer to store decrypted first half;
 *                shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] yo Pointer to store decrypted second half;
 *                shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *xo and *yo are unchanged.
 * @req{CRY_019}
 */
si32_error_t si32_cry_speck32_round_inv_f(const si32_t x, const si32_t y, const si32_t k, si32_t* const xo,
                                          si32_t* const yo);

/**
 * @brief SIMON-64 decryption round (inverse).
 *
 * Inverse of si32_cry_simon32_round_f(): recovers the original (x, y)
 * from the ciphertext half-words.  Because g(v) = v XOR f(v) is not a
 * bijection, recovery uses a bounded 256-trial bit-serial preimage search
 * (outer loop over all 256 low-byte candidates; inner loop of 24 bit
 * derivations; total bounded at 6144 operations).  The lexicographically
 * first preimage is returned, which is guaranteed to equal x_orig for
 * any ciphertext produced by si32_cry_simon32_round_f().
 *
 * @param[in]  x  First half of ciphertext.
 * @param[in]  y  Second half of ciphertext.
 * @param[in]  k  Round key.
 * @param[out] xo Pointer to store decrypted first half;
 *                shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] yo Pointer to store decrypted second half;
 *                shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *xo and *yo are unchanged.
 * @req{CRY_020}
 */
si32_error_t si32_cry_simon32_round_inv_f(const si32_t x, const si32_t y, const si32_t k, si32_t* const xo,
                                          si32_t* const yo);

/**
 * @brief PRESENT inverse S-box lookup for decryption.
 *
 * Returns the inverse of the PRESENT cipher S-box for a 4-bit nibble
 * (0-15).  Returns SI32_ERROR_OUT_OF_RANGE for nibble < 0 or > 15.
 *
 * @param[in]  nibble Input value (0..15); returns SI32_ERROR_OUT_OF_RANGE if outside [0, 15].
 * @param[out] result Pointer to store the inverse S-box output;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_021}
 */
si32_error_t si32_cry_present_sbox_inv_f(const si32_t nibble, si32_t* const result);

/**
 * @brief Ascon AEAD permutation round (NIST lightweight standard).
 *
 * Applies one round of the Ascon permutation: round-constant addition,
 * 5-bit S-box substitution layer, and linear diffusion layer on the
 * five 32-bit state words.
 *
 * @param[in]  x0  First state word.
 * @param[in]  x1  Second state word.
 * @param[in]  x2  Third state word.
 * @param[in]  x3  Fourth state word.
 * @param[in]  x4  Fifth state word.
 * @param[in]  rnd Round constant.
 * @param[out] o0  Pointer to store first output word;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] o1  Pointer to store second output word;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] o2  Pointer to store third output word;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] o3  Pointer to store fourth output word;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] o4  Pointer to store fifth output word;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters are unchanged.
 * @req{CRY_022}
 */
si32_error_t si32_cry_ascon_round_f(const si32_t x0, const si32_t x1, const si32_t x2, const si32_t x3, const si32_t x4,
                                    const si32_t rnd, si32_t* const o0, si32_t* const o1, si32_t* const o2,
                                    si32_t* const o3, si32_t* const o4);

/**
 * @brief GIFT cipher 4-bit S-box lookup.
 *
 * Returns the GIFT-128 cipher S-box output for a 4-bit nibble (0-15).
 * Returns SI32_ERROR_OUT_OF_RANGE for nibble < 0 or > 15.
 *
 * @param[in]  nibble Input value (0..15); returns SI32_ERROR_OUT_OF_RANGE if outside [0, 15].
 * @param[out] result Pointer to store the S-box output;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_023}
 */
si32_error_t si32_cry_gift_sbox_f(const si32_t nibble, si32_t* const result);

/**
 * @brief GF(2^32) carry-less multiplication step using CRC-32 polynomial.
 *
 * Performs a 32-bit carry-less (XOR-based) multiplication of @p h and @p x
 * with reduction by the CRC-32 polynomial 0xEDB88320.  This is a 32-bit
 * approximation, not a true GF(2^128) GHASH multiplication.
 *
 * @param[in]  h      First operand (multiplicand).
 * @param[in]  x      Second operand (multiplier).
 * @param[out] result Pointer to store the GF(2^32) product;
 *                    shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_024}
 */
si32_error_t si32_cry_ghash_mul_step_f(const si32_t h, const si32_t x, si32_t* const result);

/**
 * @brief SHA-256 Ch function: (e & f) ^ (~e & g).
 *
 * Conditional selection: returns f bits where e is 1 and g bits where
 * e is 0, implementing the FIPS 180-4 Ch operation.
 *
 * @param[in] e First input.
 * @param[in] f Second input.
 * @param[in] g Third input.
 * @return Ch(e, f, g).
 * @req{CRY_053}
 */
SI32_ATTR_CONST si32_t si32_cry_sha256_ch_f(const si32_t e, const si32_t f, const si32_t g);

/**
 * @brief SHA-256 Maj function: (a & b) ^ (a & c) ^ (b & c).
 *
 * Majority vote: returns bits that are set in at least two of the
 * three inputs, implementing the FIPS 180-4 Maj operation.
 *
 * @param[in] a First input.
 * @param[in] b Second input.
 * @param[in] c Third input.
 * @return Maj(a, b, c).
 * @req{CRY_064}
 */
SI32_ATTR_CONST si32_t si32_cry_sha256_maj_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Zeroize an arbitrary byte buffer with a compiler barrier.
 * @param[out] arr Pointer to the buffer to zeroize.
 * @param[in]  len Number of bytes to zero.
 * @req{CRY_057}
 * @post *arr[0..len-1] are set to 0x00.
 */
void si32_cry_constant_time_memzero_f(volatile si32_u8_t* const arr, const si32_t len);

/**
 * @brief Import a big-endian byte string into a limb array for RSA-style workflows.
 *
 * Reads a big-endian byte sequence and packs it into an array of 32-bit limbs
 * in little-endian word order, suitable for multiprecision RSA computations.
 *
 * @param[in]  bytes      Source byte buffer;
 *                        shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]  byte_count Number of bytes; must be > 0 (returns SI32_ERROR_INVALID_ARGUMENT if zero).
 * @param[out] limbs      Destination limb buffer;
 *                        shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]  limb_count Number of limbs available in @p limbs; must be > 0 (returns SI32_ERROR_INVALID_ARGUMENT if zero).
 * @note Complexity: O(byte_count) byte reads.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *limbs is unchanged.
 * @req{CRY_025}
 */
si32_error_t si32_cry_rsa_import_be_f(const si32_u8_t* const bytes, const si32_t byte_count, si32_t* const limbs,
                                      const si32_t limb_count);

/**
 * @brief Export a limb array to a fixed-width big-endian byte string.
 *
 * Serializes a multiprecision limb array into a fixed-width big-endian byte
 * buffer, zero-padding as necessary to fill the destination.
 *
 * @param[in]  limbs      Source limb buffer;
 *                        shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]  limb_count Number of limbs; must be > 0 (returns SI32_ERROR_INVALID_ARGUMENT if zero).
 * @param[out] bytes      Destination byte buffer;
 *                        shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]  byte_count Number of bytes to write; must be > 0 (returns SI32_ERROR_INVALID_ARGUMENT if zero).
 * @note Complexity: O(byte_count) byte writes.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *bytes is unchanged.
 * @req{CRY_026}
 */
si32_error_t si32_cry_rsa_export_be_f(const si32_t* const limbs, const si32_t limb_count, si32_u8_t* const bytes,
                                      const si32_t byte_count);

/**
 * @brief Public-key modular exponentiation using explicit limb arrays.
 *
 * Computes base^exponent mod modulus via square-and-multiply over
 * multiprecision limb arrays.  Not constant-time; use
 * si32_cry_rsa_modexp_private_ct_f() for secret exponents.
 *
 * @param[in]  base         Base limbs;
 *                          shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]  base_count   Number of base limbs; must be >= 1.
 * @param[in]  exponent     Exponent limbs;
 *                          shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]  exp_count    Number of exponent limbs; must be >= 1.
 * @param[in]  modulus      Modulus limbs (modulus[0] must be non-zero);
 *                          shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]  mod_count    Number of modulus limbs; must be >= 1.
 * @param[out] result       Output limb buffer;
 *                          shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]  result_count Number of limbs available in @p result; must be >= 1.
 * @note Complexity: O(exp_count * mod_count^2) limb multiplications.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_027}
 */
si32_error_t si32_cry_rsa_modexp_public_f(const si32_t* const base, const si32_t base_count,
                                          const si32_t* const exponent, const si32_t exp_count,
                                          const si32_t* const modulus, const si32_t mod_count, si32_t* const result,
                                          const si32_t result_count);

/**
 * @brief Constant-time private-key modular exponentiation using limb arrays.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in]  base         Base limbs;
 *                          shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]  base_count   Number of base limbs.
 * @param[in]  exponent     Private exponent limbs;
 *                          shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]  exp_count    Number of exponent limbs.
 * @param[in]  modulus      Modulus limbs;
 *                          shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]  mod_count    Number of modulus limbs.
 * @param[out] result       Output limb buffer;
 *                          shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[in]  result_count Number of limbs available in @p result.
 * @note Complexity: O(exp_count * mod_count^2) limb multiplications (constant-time branch pattern).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_028}
 */
si32_error_t si32_cry_rsa_modexp_private_ct_f(const si32_t* const base, const si32_t base_count,
                                              const si32_t* const exponent, const si32_t exp_count,
                                              const si32_t* const modulus, const si32_t mod_count, si32_t* const result,
                                              const si32_t result_count);

/**
 * @brief One-word MGF1-style counter mix helper.
 *
 * Computes seed_word XOR counter to derive a pseudo-random mask word
 * from a seed and counter.
 *
 * @param[in]  seed_word Seed / digest word.
 * @param[in]  counter   Counter value.
 * @param[out] result    Pointer to store mixed output;
 *                       shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_029}
 */
si32_error_t si32_cry_crypto_mgf1_counter_mix_f(const si32_t seed_word, const si32_t counter, si32_t* const result);

/**
 * @brief HChaCha20 core transformation over a 16-word state.
 *
 * Applies 10 column-round + diagonal-round pairs (20 quarter-rounds total)
 * to the 16 input words and outputs 8 words (first 4 and last 4 of the
 * final state).
 *
 * @param[in]  input   Pointer to 16 input words;
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] output  Pointer to 8 output words;
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *output is unchanged.
 * @req{CRY_030}
 */
si32_error_t si32_cry_hchacha20_core_f(const si32_t* const input, si32_t* const output);

/**
 * @brief BLAKE2s G mixing function.
 *
 * Applies the BLAKE2s quarter-round G transform with rotations 16, 12, 8, 7
 * to four state words, mixing in two message words x and y.
 *
 * @param[in]  a   State word a.
 * @param[in]  b   State word b.
 * @param[in]  c   State word c.
 * @param[in]  d   State word d.
 * @param[in]  x   Message word x.
 * @param[in]  y   Message word y.
 * @param[out] oa  Pointer to mixed a;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] ob  Pointer to mixed b;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] oc  Pointer to mixed c;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @param[out] od  Pointer to mixed d;
 *                 shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters are unchanged.
 * @req{CRY_031}
 */
si32_error_t si32_cry_blake2s_g_f(const si32_t a, const si32_t b, const si32_t c, const si32_t d, const si32_t x,
                                  const si32_t y, si32_t* const oa, si32_t* const ob, si32_t* const oc,
                                  si32_t* const od);

/**
 * @brief Compute one SHA-256 message-schedule word.
 *
 * W[t] = sigma1(W[t-2]) + W[t-7] + sigma0(W[t-15]) + W[t-16].
 *
 * @param[in]  wm2     W[t-2].
 * @param[in]  wm7     W[t-7].
 * @param[in]  wm15    W[t-15].
 * @param[in]  wm16    W[t-16].
 * @param[out] result  Pointer to store next schedule word;
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_032}
 */
si32_error_t si32_cry_sha256_schedule_step_f(const si32_t wm2, const si32_t wm7, const si32_t wm15, const si32_t wm16,
                                             si32_t* const result);

/**
 * @brief Poly1305 single-block accumulation step.
 *
 * Computes result = acc + block + r + s (wrapping 32-bit addition).
 * This is a simplified single-word lane step, not a full Poly1305 block.
 *
 * @param[in]  acc     Current accumulator word/lane.
 * @param[in]  r       Clamped key word/lane.
 * @param[in]  s       Pad/addition word/lane.
 * @param[in]  block   Message block word/lane.
 * @param[out] result  Pointer to store updated accumulator;
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_033}
 */
si32_error_t si32_cry_poly1305_block_step_f(const si32_t acc, const si32_t r, const si32_t s, const si32_t block,
                                            si32_t* const result);

/**
 * @brief AES MixColumns transform for one packed state word.
 *
 * Applies the AES MixColumns GF(2^8) matrix multiply to a single column
 * packed as a 32-bit word [b0|b1|b2|b3], using the xtime doubling
 * operation with reduction polynomial 0x1B.
 *
 * @param[in]  word    Packed input word.
 * @param[out] result  Pointer to store transformed word;
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_034}
 */
si32_error_t si32_cry_aes_mixcolumns_word_f(const si32_t word, si32_t* const result);

/**
 * @brief AES inverse MixColumns transform for one packed state word.
 *
 * Applies the inverse AES MixColumns matrix (coefficients {0e, 0b, 0d, 09})
 * via successive xtime steps to recover the original column.
 *
 * @param[in]  word    Packed input word.
 * @param[out] result  Pointer to store inverse-transformed word;
 *                     shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_035}
 */
si32_error_t si32_cry_aes_inv_mixcolumns_word_f(const si32_t word, si32_t* const result);

/**
 * @brief Increment low 32 bits of a GCM counter block.
 *
 * Adds 1 to the counter word with 32-bit wrapping (mod 2^32).
 *
 * @param[in]  counter  Counter word/block fragment.
 * @param[out] result   Pointer to store incremented counter;
 *                      shall not be SI32_NULL_PTR (returns SI32_ERROR_NULL_POINTER if null).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{CRY_036}
 */
si32_error_t si32_cry_gcm_inc32_f(const si32_t counter, si32_t* const result);

/** @} */

#endif /* SI32_CRYPTOGRAPHY_H */
