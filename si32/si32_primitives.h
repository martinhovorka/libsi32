// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_primitives.h
 * @brief Low-level primitives: S-box lookup, bit manipulation, and building blocks.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Lowest-level building blocks used internally by other libsi32 modules
 * and available for direct use in application code.  This header
 * provides operations to:
 *
 *  - look up S-box values by index (constant-time variant available);
 *  - perform identity and bitwise complement transforms;
 *  - multiplex and demultiplex values by selector;
 *  - fold 32-bit words down to 16 or 8 bits via XOR;
 *  - extract and replace individual byte lanes;
 *  - perform saturating logical shifts;
 *  - advance and wrap around counters within a modular range;
 *  - rotate-through-carry a word by one bit;
 *  - conditionally zero a value without branching.
 *
 * These primitives are branchless, constant-time, and free of
 * implementation-defined behavior.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_PRIMITIVES_H
#define SI32_PRIMITIVES_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup primitives Primitives / Hash / Multi-Precision
 *  @brief Building blocks for multi-precision arithmetic, hashing, PRNG, and crypto primitives.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  Functions that operate on fixed-size words execute in constant time (O(1))
 *  with no data-dependent branches; functions that iterate over arrays or
 *  buffers are individually annotated with @note Complexity.
 *  @see si32_types.h
 *  @see si32_constants.h
 *  @see si32_embedded.h  Embedded utilities: register masking, debounce, watchdog feed, and stack painting.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                 | Effect                              | Detection                            | Mitigation                          |
 *  |------------------------------|-------------------------------------|--------------------------------------|-------------------------------------|
 *  | S-box table corruption       | Cipher output incorrect             | CRC of S-box table at startup        | BIST with known-answer vector       |
 *  | Bit-manipulation width error | Wrong bits extracted or inserted    | Width parameter validation           | Return SI32_ERROR_INVALID_ARGUMENT  |
 *  | NULL pointer passed          | No primitive result stored          | NULL check at entry                  | Return SI32_ERROR_NULL_POINTER      |
 *  | Hash collision undetected    | Distinct inputs produce same output | Application-level collision handling | Use hash size appropriate to domain |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Integer width: CHAR_BIT == 8.
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Addition with carry in/out for multi-precision arithmetic.
 *
 * Casts a, b, and carry_in to unsigned 64-bit, sums them, stores the low
 * 32 bits in result and bit 32 of the sum as carry_out (0 or 1).
 *
 * @param[in]  a         First operand.
 * @param[in]  b         Second operand.
 * @param[in]  carry_in  Input carry (0 or 1).
 * @param[out] result    Pointer to store the low 32 bits of the sum.
 * @param[out] carry_out Pointer to store the output carry (0 or 1).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_001}
 */
si32_error_t si32_low_carry_add_f(const si32_t a, const si32_t b, const si32_t carry_in, si32_t* const result,
                                  si32_t* const carry_out);

/**
 * @brief Subtraction with borrow in/out for multi-precision arithmetic.
 *
 * Casts a, b, and borrow_in to unsigned 64-bit, computes a - b - borrow_in,
 * stores the low 32 bits in result and bit 63 of the difference as
 * borrow_out (0 or 1).
 *
 * @param[in]  a          Minuend.
 * @param[in]  b          Subtrahend.
 * @param[in]  borrow_in  Input borrow (0 or 1).
 * @param[out] result     Pointer to store the result.
 * @param[out] borrow_out Pointer to store the output borrow (0 or 1).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_002}
 */
si32_error_t si32_low_borrow_sub_f(const si32_t a, const si32_t b, const si32_t borrow_in, si32_t* const result,
                                   si32_t* const borrow_out);

/**
 * @brief Bijective integer hash/mixing function (avalanche mixer).
 *
 * Applies Murmur3-inspired XOR-shift cascades with multiplicative
 * constants for full avalanche diffusion.
 *
 * @param[in] a Input value.
 * @return Mixed/hashed value.
 * @req{LOW_025}
 */
SI32_ATTR_CONST si32_t si32_low_mix_hash_f(const si32_t a);

/**
 * @brief Inverse of si32_low_mix_hash_f (bijective inverse).
 *
 * Reverses the mix_hash XOR-shift cascade using modular multiplicative
 * inverses to recover the original value.
 *
 * @param[in] a Hashed value.
 * @return Original value before mixing.
 * @req{LOW_046}
 */
SI32_ATTR_CONST si32_t si32_low_unmix_hash_f(const si32_t a);

/**
 * @brief Combine two hash values with mixing (like Boost hash_combine).
 *
 * XORs the second hash with the first plus the golden-ratio constant
 * 0x9E3779B9 and bit-shifted copies for diffusion.
 *
 * @param[in] h1 First hash value.
 * @param[in] h2 Second hash value.
 * @return Combined hash.
 * @req{LOW_047}
 */
SI32_ATTR_CONST si32_t si32_low_hash_combine_f(const si32_t h1, const si32_t h2);

/**
 * @brief Replicate a byte to all 4 positions: 0x01010101 * byte.
 *
 * ORs shifted copies of the byte at offsets 0, 8, 16, and 24 bits
 * to fill all four byte lanes.
 *
 * @param[in] byte Byte value (0..255).
 * @return Splatted 32-bit value.
 * @req{LOW_026}
 */
SI32_ATTR_CONST si32_t si32_low_splat_byte_f(const si32_u8_t byte);

/**
 * @brief Three-input bitwise logic with 8-bit truth table (like x86 vpternlogd).
 *
 * Evaluates each of the 32 bit positions independently by indexing
 * the 8-bit truth table with (a_bit << 2 | b_bit << 1 | c_bit).
 *
 * @param[in] a           First input.
 * @param[in] b           Second input.
 * @param[in] c           Third input.
 * @param[in] truth_table 8-bit truth table encoding the desired logic function.
 * @return Result of applying the truth table to each bit position.
 * @req{LOW_027}
 */
SI32_ATTR_CONST si32_t si32_low_ternary_logic_f(const si32_t a, const si32_t b, const si32_t c,
                                                const si32_u8_t truth_table);

/**
 * @brief 3-way bit interleave of three 10-bit inputs into a 30-bit Morton code.
 *
 * Spreads x into bits 2,5,8,...; y into bits 1,4,7,...; z into bits 0,3,6,...
 * to form a 30-bit Morton code. Validates each input is in [0, 1023].
 *
 * @param[in]  x      First 10-bit value (0..1023).
 * @param[in]  y      Second 10-bit value (0..1023).
 * @param[in]  z      Third 10-bit value (0..1023).
 * @param[out] result Pointer to store the 30-bit interleaved value.
 * @pre x >= 0 AND x <= 1023 AND y >= 0 AND y <= 1023 AND z >= 0 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_003}
 */
si32_error_t si32_low_bit_interleave3_f(const si32_t x, const si32_t y, const si32_t z, si32_t* const result);

/**
 * @brief Double-width left shift: extract 32 bits from (hi:lo) << shift.
 *
 * Concatenates hi and lo into a 64-bit value and shifts left by the given
 * amount, returning the upper 32 bits of the result. This is the classic
 * funnel-shift-left operation.
 *
 * @param[in] hi    High 32 bits.
 * @param[in] lo    Low 32 bits.
 * @param[in] shift Shift amount (masked to 0..31).
 * @return Extracted 32-bit result.
 * @req{LOW_028}
 */
SI32_ATTR_CONST si32_t si32_low_funnel_shl_f(const si32_t hi, const si32_t lo, const si32_t shift);

/**
 * @brief Double-width right shift: extract 32 bits from (hi:lo) >> shift.
 *
 * Concatenates hi and lo into a 64-bit value and shifts right by the given
 * amount, returning the lower 32 bits of the result. This is the classic
 * funnel-shift-right operation.
 *
 * @param[in] hi    High 32 bits.
 * @param[in] lo    Low 32 bits.
 * @param[in] shift Shift amount (masked to 0..31).
 * @return Extracted 32-bit result.
 * @req{LOW_029}
 */
SI32_ATTR_CONST si32_t si32_low_funnel_shr_f(const si32_t hi, const si32_t lo, const si32_t shift);

/**
 * @brief FNV-1a 32-bit hash single-byte step.
 *
 * XORs the byte into the hash state, then multiplies by the FNV
 * prime 16777619.
 *
 * @param[in] hash Current hash state (start with 2166136261u for FNV offset basis).
 * @param[in] byte Byte value to fold in (bits 0..7 used).
 * @return Updated hash state.
 * @req{LOW_048}
 */
SI32_ATTR_CONST si32_t si32_low_fnv1a_step_f(const si32_t hash, const si32_t byte);

/**
 * @brief MurmurHash3 32-bit finalization mixer (fmix32).
 *
 * Applies XOR-shift cascades (>> 16, >> 13, >> 16) interleaved with
 * multiplicative constants for avalanche mixing.
 *
 * @param[in] a Input value.
 * @return Mixed value (bijective).
 * @req{LOW_049}
 */
SI32_ATTR_CONST si32_t si32_low_murmur3_fmix_f(const si32_t a);

/**
 * @brief Thomas Wang's integer hash (bijective 32-bit mixer).
 *
 * Applies bitwise inversion, addition, and XOR-shift cascades
 * for bijective integer hashing.
 *
 * @param[in] a Input value.
 * @return Hashed value.
 * @req{LOW_030}
 */
SI32_ATTR_CONST si32_t si32_low_wang_hash_f(const si32_t a);

/**
 * @brief Xorshift32 PRNG step: advance state and return new value.
 *
 * Applies three XOR-shift stages (<< 13, >> 17, << 5) to advance
 * the PRNG state.
 *
 * @param[in] state Current PRNG state (must not be 0).
 * @return Next pseudo-random state.
 * @req{LOW_031}
 */
SI32_ATTR_CONST si32_t si32_low_xorshift32_f(const si32_t state);

/**
 * @brief Arbitrary bit permutation defined by a position table.
 *
 * Copies bit i of value to bit perm_table[i] of the output, for
 * i in [0, n). Each perm_table entry must be in [0, 31].
 *
 * @param[in]  value      Source value.
 * @param[in]  perm_table Array of n destination bit positions (each 0..31).
 * @param[in]  n          Number of bits to permute (1..32).
 * @param[out] result     Pointer to store the permuted value.
 * @pre n >= 1 AND n <= 32 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @pre dst >= 0 AND dst <= 31 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(n) where n is the number of bits to permute.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_004}
 */
si32_error_t si32_low_bit_permute_f(const si32_t value, const si32_t* const perm_table, const si32_t n,
                                    si32_t* const result);

/**
 * @brief Constant-time S-box lookup (scans all entries to avoid cache side-channels).
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] sbox     S-box array.
 * @param[in] sbox_len Number of entries in S-box.
 * @param[in] index    Index to look up (must be in [0, sbox_len-1]).
 * @return sbox[index] fetched in constant time.
 * @note Complexity: O(n) where n is the input count/size.
 * @req{LOW_050}
 */
SI32_ATTR_PURE si32_t si32_low_sbox_lookup_ct_f(const si32_t* const sbox, const si32_t sbox_len, const si32_t index);

/**
 * @brief One generic Feistel round: L'=R, R'=L^f(R, key) using mix_hash.
 *
 * Computes new_left = right, new_right = left XOR mix_hash(right XOR key).
 *
 * @param[in]  left      Left half.
 * @param[in]  right     Right half.
 * @param[in]  key       Round key.
 * @param[out] new_left  Pointer to store new left half.
 * @param[out] new_right Pointer to store new right half.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_005}
 */
si32_error_t si32_low_feistel_round_f(const si32_t left, const si32_t right, const si32_t key, si32_t* const new_left,
                                      si32_t* const new_right);

/**
 * @brief Galois LFSR step with feedback polynomial.
 *
 * Right-shifts the state by 1 and conditionally XORs with the feedback
 * polynomial when the outgoing LSB is 1.
 *
 * @param[in] state      Current LFSR state.
 * @param[in] polynomial Feedback polynomial (bit positions of taps).
 * @return Next LFSR state.
 * @req{LOW_034}
 */
SI32_ATTR_CONST si32_t si32_low_galois_lfsr_step_f(const si32_t state, const si32_t polynomial);

/**
 * @brief Full multiply-add with carry, split to hi:lo (for multi-precision).
 *        Computes a * b + carry as a 64-bit result.
 *
 * Widens a, b, and carry to unsigned 64-bit, computes a * b + carry, then
 * splits the 64-bit product into lo (bits 0-31) and hi (bits 32-63).
 *
 * @param[in]  a     First factor.
 * @param[in]  b     Second factor.
 * @param[in]  carry Carry-in addend.
 * @param[out] lo    Pointer to store the low 32 bits of the result.
 * @param[out] hi    Pointer to store the high 32 bits of the result.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_006}
 */
si32_error_t si32_low_carrying_mul_f(const si32_t a, const si32_t b, const si32_t carry, si32_t* const lo,
                                     si32_t* const hi);

/**
 * @brief Left-shift a multi-word number (little-endian word order) by shift bits.
 *
 * Shifts the entire multi-word value left by the specified number of bits,
 * propagating carry between adjacent words. The array is stored in
 * little-endian word order (arr[0] is the least-significant word).
 *
 * @param[in,out] arr   Array of si32_t words (little-endian: arr[0] is LSW).
 * @param[in]     len   Number of words.
 * @param[in]     shift Shift amount in bits (must be >= 0).
 * @pre len >= 0 AND shift >= 0 (checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_007}
 */
si32_error_t si32_low_shift_left_array_f(si32_t* const arr, const si32_t len, const si32_t shift);

/**
 * @brief Right-shift a multi-word number (little-endian word order) by shift bits.
 *
 * Shifts the entire multi-word value right by the specified number of bits,
 * propagating borrow between adjacent words. The array is stored in
 * little-endian word order (arr[0] is the least-significant word).
 *
 * @param[in,out] arr   Array of si32_t words (little-endian: arr[0] is LSW).
 * @param[in]     len   Number of words.
 * @param[in]     shift Shift amount in bits (must be >= 0).
 * @pre len >= 0 AND shift >= 0 (checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_008}
 */
si32_error_t si32_low_shift_right_array_f(si32_t* const arr, const si32_t len, const si32_t shift);

/**
 * @brief Linear congruential generator step: state * a + c.
 *
 * Computes (state * a + c) using unsigned wrapping arithmetic to
 * advance the LCG state.
 *
 * @param[in] state Current PRNG state.
 * @param[in] a     Multiplier.
 * @param[in] c     Increment.
 * @return Next PRNG state.
 * @req{LOW_036}
 */
SI32_ATTR_CONST si32_t si32_low_lcg_step_f(const si32_t state, const si32_t a, const si32_t c);

/**
 * @brief PCG-XSH-RR step (higher quality than xorshift32).
 *
 * Advances the LCG state with (state * 747796405 + inc) then applies
 * XSH-RR output permutation for improved distribution.
 *
 * @param[in] state Current PRNG state.
 * @param[in] inc   Stream increment (must be odd).
 * @return Next PRNG output.
 * @req{LOW_051}
 */
SI32_ATTR_CONST si32_t si32_low_pcg_step_f(const si32_t state, const si32_t inc);

/**
 * @brief Element-wise checked array addition.
 *
 * Adds a[i] + b[i] for each element using 64-bit widening. Stops and
 * returns SI32_ERROR_OVERFLOW on the first element whose sum exceeds
 * 32-bit signed range.
 *
 * @param[in]  a      Pointer to first input array.
 * @param[in]  b      Pointer to second input array.
 * @param[out] result Pointer to output array.
 * @param[in]  n      Number of elements.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_009}
 */
si32_error_t si32_low_add_array_f(const si32_t* const a, const si32_t* const b, si32_t* const result, const si32_t n);

/**
 * @brief Element-wise checked array subtraction.
 *
 * Subtracts a[i] - b[i] for each element using 64-bit widening. Stops and
 * returns SI32_ERROR_OVERFLOW on the first element whose difference exceeds
 * 32-bit signed range.
 *
 * @param[in]  a      Pointer to first input array.
 * @param[in]  b      Pointer to second input array.
 * @param[out] result Pointer to output array.
 * @param[in]  n      Number of elements.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_010}
 */
si32_error_t si32_low_sub_array_f(const si32_t* const a, const si32_t* const b, si32_t* const result, const si32_t n);

/**
 * @brief Dot product of two arrays with overflow check via 64-bit accumulator.
 *
 * Accumulates a[i] * b[i] in a 64-bit accumulator, checking for overflow
 * after each term. If the running sum exceeds 32-bit signed range,
 * SI32_ERROR_OVERFLOW is returned and the output pointer is left unchanged.
 *
 * @param[in]  a      Pointer to first input array.
 * @param[in]  b      Pointer to second input array.
 * @param[in]  n      Number of elements.
 * @param[out] result Pointer to store the dot product.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_011}
 */
si32_error_t si32_low_dot_product_f(const si32_t* const a, const si32_t* const b, const si32_t n, si32_t* const result);

/**
 * @brief Generic hash finalization (avalanche mixing).
 *
 * Delegates to the Murmur3 fmix32 mixer to improve avalanche
 * properties of the input hash.
 *
 * @param[in] hash Input hash value.
 * @return Finalized hash with improved avalanche properties.
 * @req{LOW_038}
 */
SI32_ATTR_CONST si32_t si32_low_hash_finalize_f(const si32_t hash);

/**
 * @brief Multi-word addition of two n-element arrays with carry propagation.
 *
 * Iterates from LSW to MSW, adding corresponding unsigned words and
 * propagating carry between adjacent positions via 64-bit accumulation.
 *
 * @param[in]  a         Pointer to first input array (little-endian word order).
 * @param[in]  b         Pointer to second input array.
 * @param[in]  n         Number of 32-bit words.
 * @param[out] result    Pointer to output array.
 * @param[out] carry_out Pointer to store the final carry (0 or 1).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_012}
 */
si32_error_t si32_low_carrying_add_chain_f(const si32_t* const a, const si32_t* const b, const si32_t n,
                                           si32_t* const result, si32_t* const carry_out);

/**
 * @brief Multi-word subtraction of two n-element arrays with borrow propagation.
 *
 * Iterates from LSW to MSW, subtracting corresponding unsigned words and
 * propagating borrow between adjacent positions.
 *
 * @param[in]  a          Pointer to first input array (little-endian word order).
 * @param[in]  b          Pointer to second input array.
 * @param[in]  n          Number of 32-bit words.
 * @param[out] result     Pointer to output array.
 * @param[out] borrow_out Pointer to store the final borrow (0 or 1).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_013}
 */
si32_error_t si32_low_borrow_sub_chain_f(const si32_t* const a, const si32_t* const b, const si32_t n,
                                         si32_t* const result, si32_t* const borrow_out);

/**
 * @brief Divide a double-word numerator (hi:lo) by a single-word divisor.
 *
 * Assembles (hi:lo) as unsigned 64-bit, divides by the unsigned divisor,
 * and stores the truncated quotient and remainder.
 *
 * @param[in]  hi       High word of the numerator.
 * @param[in]  lo       Low word of the numerator.
 * @param[in]  divisor  Divisor (must be non-zero).
 * @param[out] quotient Pointer to store the quotient word.
 * @param[out] rem      Pointer to store the remainder word.
 * @pre divisor != 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_014}
 */
si32_error_t si32_low_div_word_rem_f(const si32_t hi, const si32_t lo, const si32_t divisor, si32_t* const quotient,
                                     si32_t* const rem);

/**
 * @brief Multiply two words and add a third word using widened arithmetic.
 *
 * Widens a and b to unsigned 64-bit, computes a * b + add, then splits
 * the 64-bit result into lo (bits 0-31) and hi (bits 32-63).
 *
 * @param[in]  a   First multiplicand.
 * @param[in]  b   Second multiplicand.
 * @param[in]  add Addend.
 * @param[out] lo  Pointer to store low word.
 * @param[out] hi  Pointer to store high word.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_015}
 */
si32_error_t si32_low_mul_word_add_word_f(const si32_t a, const si32_t b, const si32_t add, si32_t* const lo,
                                          si32_t* const hi);

/**
 * @brief Load an unsigned 24-bit little-endian value into si32_t.
 *
 * Reads three consecutive bytes in little-endian order and assembles them
 * into a 32-bit integer with the upper byte zeroed.
 *
 * @param[in]  bytes  Three-byte source buffer.
 * @param[out] result Pointer to store the loaded value.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_016}
 */
si32_error_t si32_low_load_u24_le_f(const si32_u8_t bytes[3], si32_t* const result);

/**
 * @brief Store the low 24 bits of a value in little-endian byte order.
 *
 * Writes the lowest three bytes of the value into the destination buffer in
 * little-endian order, discarding the upper byte.
 *
 * @param[in]  value Value to store.
 * @param[out] bytes Three-byte destination buffer.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_017}
 */
si32_error_t si32_low_store_u24_le_f(const si32_t value, si32_u8_t bytes[3]);

/**
 * @brief XOR one byte buffer into another.
 *
 * XORs len bytes from src into dst: dst[i] ^= src[i] for i in [0, len).
 *
 * @param[in,out] dst  Destination buffer.
 * @param[in]     src  Source b
 uffer.
 * @param[in]     len  Number of bytes.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_018}
 */
si32_error_t si32_low_memxor_bytes_f(si32_u8_t* const dst, const si32_u8_t* const src, const si32_t len);

/**
 * @brief Fill an si32_t array with a single value.
 *
 * Sets values[i] = value for i in [0, count).
 *
 * @param[out] values Destination array.
 * @param[in]  count  Number of elements.
 * @param[in]  value  Value to store into each element.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_019}
 */
si32_error_t si32_low_fill_array_f(si32_t* const values, const si32_t count, const si32_t value);

/**
 * @brief XOR a window from source bytes into a destination window.
 *
 * XORs count bytes: dst[dst_offset + i] ^= src[src_offset + i] for
 * i in [0, count). Validates that offset + count does not exceed INT32_MAX.
 *
 * @param[in,out] dst         Destination byte buffer.
 * @param[in]     dst_offset  Destination window start.
 * @param[in]     src         Source byte buffer.
 * @param[in]     src_offset  Source window start.
 * @param[in]     count       Number of bytes to XOR.
 * @pre dst_offset >= 0 AND src_offset >= 0 AND count >= 0 (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre dst_start <= (max_index - index_span AND src_start <= (max_index - index_span (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_020}
 */
si32_error_t si32_low_memxor_window_f(si32_u8_t* const dst, const si32_t dst_offset, const si32_u8_t* const src,
                                      const si32_t src_offset, const si32_t count);

/**
 * @brief Lexicographically compare two arrays.
 *
 * Compares element-by-element from index 0; returns SI32_LESS or SI32_GREATER
 * at the first differing position, or SI32_EQUAL if all elements match.
 *
 * @param[in]  left    First array.
 * @param[in]  right   Second array.
 * @param[in]  count   Number of elements.
 * @param[out] result  Pointer to store comparison result.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_021}
 */
si32_error_t si32_low_compare_array_f(const si32_t* const left, const si32_t* const right, const si32_t count,
                                      si32_comparison_t* const result);

/**
 * @brief Reverse an array in place.
 *
 * Swaps symmetric pairs from bo
 th ends toward the centre until the
 * entire array is reversed.
 *
 * @param[in,out] values  Array to reverse.
 * @param[in]     count   Number of elements.
 * @pre count >= 0 (checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_022}
 */
si32_error_t si32_low_reverse_array_f(si32_t* const values, const si32_t count);

/**
 * @brief Swap two words in an array.
 *
 * Exchanges the values stored at two memory locations. Both pointers are
 * validated before the exchange is performed.
 *
 * @param[in,out] values  Array containing the words.
 * @param[in]     i       First index.
 * @param[in]     j       Second index.
 * @pre i >= 0 AND j >= 0 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{LOW_023}
 */
si32_error_t si32_low_swap_array_words_f(si32_t* const values, const si32_t i, const si32_t j);

/** @} */

#endif /* SI32_PRIMITIVES_H */
