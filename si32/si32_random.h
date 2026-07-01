// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_random.h
 * @brief Pseudo-random number generation: LCG, XORshift, range mapping, and whitening.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Deterministic pseudo-random number generators and distribution
 * helpers for testing, simulation, and non-cryptographic randomness.
 * This header provides operations to:
 *
 *  - step a 32-bit linear congruential generator (LCG);
 *  - step a 32-bit XORshift generator;
 *  - map raw generator output to a bounded integer range;
 *  - whiten raw bits via a Von Neumann-like extraction step;
 *  - generate bitmasks of a given width from random state;
 *  - combine two seeds into a mixed seed;
 *  - produce uniform values in [0, bound) without bias;
 *  - step a Fisher-Yates permutation (one swap per call);
 *  - simulate a fair coin flip;
 *  - select a weighted random index from an array of weights.
 *
 * All generators are stateless single-step functions; the caller owns
 * and persists the PRNG state word.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_RANDOM_H
#define SI32_RANDOM_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup random Randomness and Bounded Sampling
 *  @brief Deterministic random helpers that keep state explicit.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_cryptography.h
 *  @see si32_number_theory.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                 | Effect                                 | Detection                              | Mitigation                            |
 *  |------------------------------|----------------------------------------|----------------------------------------|---------------------------------------|
 *  | PRNG state stuck at zero     | All-zero output forever (XORshift)     | Seed != 0 validation                   | Return SI32_ERROR_INVALID_ARGUMENT    |
 *  | Range mapping bias           | Non-uniform distribution over [lo, hi] | Rejection sampling for unbiased range  | Document bias bound when using modulo |
 *  | NULL pointer passed          | No random value generated              | NULL check at entry                    | Return SI32_ERROR_NULL_POINTER        |
 *  | Period exhaustion undetected | Sequence repeats                       | Period guarantee from algorithm choice | Use full-period LCG or 64-bit state   |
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
 *  - Integer width: CHAR_BIT == 8.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Mix a seed value to improve bit distribution.
 *
 * This random number generation function is infallible and returns the
 * computed value directly. No error conditions are possible for the given
 * input domain.
 *
 * @param[in] seed Raw seed value.
 * @return Mixed seed suitable for use as PRNG initial state.
 * @req{RND_012}
 */
SI32_ATTR_CONST si32_t si32_rnd_seed_mix_f(const si32_t seed);

/**
 * @brief Advance a SplitMix32 PRNG by one step.
 *
 * This random number generation function is infallible and returns the
 * computed value directly. No error conditions are possible for the given
 * input domain.
 *
 * @param[in] state Current PRNG state.
 * @return Next pseudo-random value (also the new state).
 * @req{RND_013}
 */
SI32_ATTR_CONST si32_t si32_rnd_splitmix32_step_f(const si32_t state);

/**
 * @brief Jump a PCG-style PRNG state forward by delta steps.
 *
 * This random number generation function is infallible and returns the
 * computed value directly. No error conditions are possible for the given
 * input domain.
 *
 * @param[in] state Current PRNG state.
 * @param[in] delta Number of steps to advance.
 * @return PRNG state after delta advances.
 * @req{RND_017}
 */
SI32_ATTR_CONST si32_t si32_rnd_pcg_jump_f(const si32_t state, const si32_t delta);

/**
 * @brief Generate a uniformly distributed random value in [0, bound).
 *
 * Advances the PRNG and maps the output into [0, bound) using
 * rejection-free modular reduction.
 *
 * @param[in]  state      Current PRNG state.
 * @param[in]  bound      Exclusive upper bound (must be > 0).
 * @param[out] next_state Pointer to store the updated PRNG state.
 * @param[out] result     Pointer to store the random value in [0, bound).
 * @pre bound > 0 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (bound <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RND_001}
 */
si32_error_t si32_rnd_rand_bounded_f(const si32_t state, const si32_t bound, si32_t* const next_state,
                                     si32_t* const result);

/**
 * @brief Generate a uniformly distributed random value in [minimum, maximum].
 *
 * Computes the span (maximum - minimum + 1) and delegates to the
 * bounded sampler, then shifts the result by minimum.
 *
 * @param[in]  state      Current PRNG state.
 * @param[in]  minimum    Inclusive lower bound.
 * @param[in]  maximum    Inclusive upper bound.
 * @param[out] next_state Pointer to store the updated PRNG state.
 * @param[out] result     Pointer to store the random value.
 * @pre minimum <= maximum (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (minimum > maximum or span exceeds 2^32).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RND_002}
 */
si32_error_t si32_rnd_rand_range_f(const si32_t state, const si32_t minimum, const si32_t maximum,
                                   si32_t* const next_state, si32_t* const result);

/**
 * @brief Generate a random boolean value.
 *
 * Advances the PRNG by one step and extracts the least-significant bit
 * to produce SI32_TRUE or SI32_FALSE with equal probability.
 *
 * @param[in]  state      Current PRNG state.
 * @param[out] next_state Pointer to store the updated PRNG state.
 * @param[out] result     Pointer to store SI32_TRUE or SI32_FALSE.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, *result is SI32_TRUE or SI32_FALSE.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RND_003}
 */
si32_error_t si32_rnd_rand_bool_f(const si32_t state, si32_t* const next_state, si32_bool_t* const result);

/**
 * @brief Generate a random value with a given bit width.
 *
 * Advances the PRNG and masks the output to the lower width bits.
 *
 * @param[in]  state      Current PRNG state.
 * @param[in]  width      Number of random bits (1..31).
 * @param[out] next_state Pointer to store the updated PRNG state.
 * @param[out] result     Pointer to store the random value (masked to width bits).
 * @pre width in [1, 31] (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RND_004}
 */
si32_error_t si32_rnd_rand_mask_f(const si32_t state, const si32_t width, si32_t* const next_state,
                                  si32_t* const result);

/**
 * @brief Perform one step of a Fisher-Yates shuffle at a given index.
 *
 * Generates a random swap target j in [0, index] from the PRNG state,
 * then swaps values[index] with values[j].
 *
 * @param[in,out] values     Array to shuffle.
 * @param[in]     count      Total number of elements.
 * @param[in]     index      Current shuffle index (from count-1 down to 1).
 * @param[in]     state      Current PRNG state.
 * @param[out]    next_state Pointer to store the updated PRNG state.
 * @pre index in [1, count-1] (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RND_005}
 */
si32_error_t si32_rnd_shuffle_step_f(si32_t* const values, const si32_t count, const si32_t index, const si32_t state,
                                     si32_t* const next_state);

/**
 * @brief Sample from a discrete distribution given cumulative probabilities.
 *
 * Performs a linear scan of the cumulative Q16 array and returns the
 * first index where cumulative_q16[i] > ticket_q16.
 *
 * @param[in]  cumulative_q16 Sorted array of cumulative probabilities (Q16, last >= 1.0).
 * @param[in]  count          Number of entries.
 * @param[in]  ticket_q16     Random ticket value in [0, 65536) Q16.
 * @param[out] result         Pointer to store the selected index.
 * @pre count >= 1 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RND_006}
 */
si32_error_t si32_rnd_sample_discrete_q16_f(const si32_t* const cumulative_q16, const si32_t count,
                                            const si32_t ticket_q16, si32_t* const result);

/**
 * @brief Choose an array index deterministically from a hash value.
 *
 * Maps hash into [0, count) via unsigned modulo reduction.
 *
 * @param[in]  hash   Hash value used for selection.
 * @param[in]  count  Number of possible indices (must be > 0).
 * @param[out] result Pointer to store the chosen index in [0, count).
 * @pre count > 0 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (count <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RND_007}
 */
si32_error_t si32_rnd_choose_index_from_hash_f(const si32_t hash, const si32_t count, si32_t* const result);

/**
 * @brief Single step of the XORshift32 PRNG.
 *
 * Implements Marsaglia's 32-bit XORshift PRNG using the maximal-period shift
 * triple (13, 17, 5).  If @p state is zero on entry it is silently replaced
 * with 1 before the shift sequence (zero is a fixed point of XORshift).
 *
 * Suitable for fast entropy stretching and deterministic test vector
 * generation in resource-constrained environments.
 *
 * @param[in,out] state  Pointer to the 32-bit PRNG state (must be non-zero).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RND_008}
 */
si32_error_t si32_rnd_xorshift32_step_f(si32_t* const state);

/**
 * @brief von Neumann whitening step for raw hardware entropy.
 *
 * Processes two bits from @p raw_bits at positions @p bit_a and @p bit_b and
 * returns a de-biased output bit using the von Neumann extractor:
 *   (0,1) -> output 0 ;  (1,0) -> output 1 ;  (0,0) or (1,1) -> no output.
 *
 * @param[in]  raw_bits  Word containing the two raw entropy bits.
 * @param[in]  bit_a     Bit position of first sample; if bit_a < 0 or bit_a > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  bit_b     Bit position of second sample; if bit_b < 0 or bit_b > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] out_bit   Pointer to store the extracted bit (0 or 1), or -1 if
 *                       the pair is discarded.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE (bit_a or bit_b outside [0, 31]).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RND_009}
 */
si32_error_t si32_rnd_whitening_step_f(const si32_t raw_bits, const si32_t bit_a, const si32_t bit_b,
                                       si32_t* const out_bit);

/**
 * @brief Bernoulli trial with Q16 probability.
 *
 * Returns SI32_TRUE with probability @p prob_q16 / 65536, using @p ticket as
 * the uniform random word.  The comparison is @p ticket < @p prob_q16 * 65536
 * scaled to the full 32-bit range, implemented as a simple threshold on
 * the lower 16 bits of @p ticket.
 *
 * @param[in]  ticket    Uniform random word in [0, 65535].
 * @param[in]  prob_q16  Probability in Q16 (0 = never, 65536 = always).
 * @return SI32_TRUE with the specified probability, SI32_FALSE otherwise.
 * @req{RND_010}
 */
SI32_ATTR_CONST si32_bool_t si32_rnd_bernoulli_q16_f(const si32_t ticket, const si32_t prob_q16);

/**
 * @brief Reservoir sampling step (Algorithm R, k=1).
 *
 * Performs one step of Knuth's reservoir sampling with a single-element
 * reservoir.  The reservoir is updated to @p candidate with probability
 * 1 / @p n.  The caller provides a uniform random word @p ticket (in [0, n-1]
 * range) to avoid requiring an internal PRNG.
 *
 * @param[in,out] reservoir  Pointer to the current reservoir value.
 * @param[in]     candidate  The candidate value for this step.
 * @param[in]     n          Current item ordinal (1-based, must be > 0).
 * @param[in]     ticket     Uniform random value in [0, n-1].
 * @pre n > 0 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 *
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (n <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{RND_011}
 */
si32_error_t si32_rnd_reservoir_step_f(si32_t* const reservoir, const si32_t candidate, const si32_t n,
                                       const si32_t ticket);

/** @} */

#endif /* SI32_RANDOM_H */
