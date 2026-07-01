// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_multiprecision.h
 * @brief Multi-limb integer arithmetic: add, subtract, multiply, shift, and compare.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Arbitrary-width integer arithmetic on arrays of 32-bit limbs for
 * cryptographic key operations and high-precision computations.  This
 * header provides operations to:
 *
 *  - test for zero, compare, and compute effective limb length;
 *  - add, subtract, and multiply multi-limb integers (schoolbook);
 *  - divide and compute remainder by a single-word divisor;
 *  - square multi-limb values;
 *  - shift left and right by arbitrary bit counts;
 *  - import/export between limb arrays and big-endian or little-endian
 *    byte strings;
 *  - perform constant-time equality, conditional swap, and select;
 *  - zero and copy limb arrays;
 *  - perform modular addition and subtraction;
 *  - reduce via Montgomery and Barrett methods;
 *  - compute GCD, bit length, and single-bit tests;
 *  - perform modular exponentiation.
 *
 * All multi-limb buffers are caller-allocated with explicit length
 * parameters; no dynamic allocation is used.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_MULTIPRECISION_H
#define SI32_MULTIPRECISION_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup multiprecision Multiprecision Limb Arithmetic
 *  @brief Multiword arithmetic on arrays of `si32_t` limbs.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  Complexity is O(n) in the number of limbs for most operations; O(n*m) for
 *  schoolbook multiplication; O(n^2) for squaring and GCD; O(1) for single-word
 *  operations (test_bit_f, powmod_word_f).  Each function carries an explicit
 *  @note Complexity annotation.
 *  @see si32_math.h
 *  @see si32_bit_operations.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                         | Effect                        | Detection                           | Mitigation                         |
 *  |--------------------------------------|-------------------------------|-------------------------------------|------------------------------------|
 *  | Carry propagation error              | Multi-limb result incorrect   | Unit test with known large products | Carry chain validated per limb     |
 *  | Limb array length mismatch           | Out-of-bounds access          | Length parameter validation         | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | NULL pointer passed                  | No multi-limb result stored   | NULL check at entry                 | Return SI32_ERROR_NULL_POINTER     |
 *  | Shift amount exceeds total bit width | All limbs zeroed unexpectedly | Shift vs. total-width check         | Return SI32_ERROR_OUT_OF_RANGE     |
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
 *  - Integer width: CHAR_BIT == 8; byte-packing functions use 8-bit shifts.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Test whether a multiprecision number is zero.
 *
 * OR-reduces all limbs and returns SI32_TRUE when the result is zero.
 *
 * @param[in] limbs Array of limbs.
 * @param[in] count Number of limbs.
 * @return SI32_TRUE if all limbs are zero, SI32_FALSE otherwise.
 * @note Complexity: O(n) where n is the input count/size.
 * @req{MP_001}
 */
SI32_ATTR_PURE si32_bool_t si32_mp_is_zero_f(const si32_t* const limbs, const si32_t count);

/**
 * @brief Compare two multiprecision numbers.
 *
 * Iterates from the most-significant limb downward, comparing unsigned
 * 32-bit limb pairs and returning on the first difference.
 *
 * @param[in]  left        First number (array of limbs, little-endian).
 * @param[in]  left_count  Number of limbs in left.
 * @param[in]  right       Second number (array of limbs, little-endian).
 * @param[in]  right_count Number of limbs in right.
 * @param[out] result      Pointer to store the comparison result.
 * @note Complexity: O(n) where n is the larger of left_count and right_count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_002}
 */
si32_error_t si32_mp_cmp_f(const si32_t* const left, const si32_t left_count, const si32_t* const right,
                           const si32_t right_count, si32_comparison_t* const result);

/**
 * @brief Compute the effective (non-zero) length of a multiprecision number.
 *
 * Scans from the most-significant limb downward to find the first
 * non-zero limb, returning its 1-based index as the effective length.
 *
 * @param[in]  limbs  Array of limbs.
 * @param[in]  count  Number of limbs.
 * @param[out] result Pointer to store the effective length (index of highest non-zero limb + 1).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_003}
 */
si32_error_t si32_mp_effective_len_f(const si32_t* const limbs, const si32_t count, si32_t* const result);

/**
 * @brief Add two multiprecision numbers.
 *
 * Accumulates limb sums from LSB to MSB using 64-bit intermediates
 * to chain carries between limbs.
 *
 * @param[in]  left         First addend (limb array).
 * @param[in]  left_count   Number of limbs in left.
 * @param[in]  right        Second addend (limb array).
 * @param[in]  right_count  Number of limbs in right.
 * @param[out] result       Output limb array.
 * @param[in]  result_count Capacity of the output array.
 * @param[out] carry_out    Pointer to store the final carry (0 or 1).
 * @note Complexity: O(n) where n is max(left_count, right_count, result_count).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_004}
 */
si32_error_t si32_mp_add_f(const si32_t* const left, const si32_t left_count, const si32_t* const right,
                           const si32_t right_count, si32_t* const result, const si32_t result_count,
                           si32_t* const carry_out);

/**
 * @brief Subtract two multiprecision numbers.
 *
 * Subtracts limbs from LSB to MSB using signed 64-bit intermediates
 * with borrow propagation.
 *
 * @param[in]  left         Minuend (limb array).
 * @param[in]  left_count   Number of limbs in left.
 * @param[in]  right        Subtrahend (limb array).
 * @param[in]  right_count  Number of limbs in right.
 * @param[out] result       Output limb array.
 * @param[in]  result_count Capacity of the output array.
 * @param[out] borrow_out   Pointer to store the final borrow (0 or 1).
 * @note Complexity: O(n) where n is max(left_count, right_count, result_count).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_sub_f(const si32_t* const left, const si32_t left_count, const si32_t* const right,
                           const si32_t right_count, si32_t* const result, const si32_t result_count,
                           si32_t* const borrow_out);

/**
 * @brief Multiply two multiprecision numbers using schoolbook algorithm.
 *
 * O(n*m) nested-loop multiplication: each left limb is multiplied against
 * all right limbs via 64-bit widening, accumulating with chained carries.
 *
 * @param[in]  left         First factor (limb array).
 * @param[in]  left_count   Number of limbs in left.
 * @param[in]  right        Second factor (limb array).
 * @param[in]  right_count  Number of limbs in right.
 * @param[out] result       Output limb array (must hold at least left_count + right_count limbs).
 * @param[in]  result_count Capacity of the output array.
 * @note Complexity: O(n*m) where n = left_count and m = right_count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_mul_schoolbook_f(const si32_t* const left, const si32_t left_count, const si32_t* const right,
                                      const si32_t right_count, si32_t* const result, const si32_t result_count);

/**
 * @brief Divide a multiprecision number by a single-word divisor.
 *
 * Long-divides the multi-limb numerator by a single-word divisor
 * from MSB to LSB, chaining remainders via 64-bit intermediates.
 *
 * @param[in]  numerator       Dividend (limb array).
 * @param[in]  numerator_count Number of limbs in the dividend.
 * @param[in]  divisor         Single-word divisor (must not be zero).
 * @param[out] quotient        Output quotient (limb array).
 * @param[in]  quotient_count  Capacity of the quotient array.
 * @param[out] remainder       Pointer to store the single-word remainder.
 * @note Complexity: O(n) where n is numerator_count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_divrem_word_f(const si32_t* const numerator, const si32_t numerator_count, const si32_t divisor,
                                   si32_t* const quotient, const si32_t quotient_count, si32_t* const remainder);

/**
 * @brief Compute the remainder of a multiprecision number divided by a single word.
 *
 * Delegates to divrem_word with NULL quotient to obtain only the remainder
 * of the multi-limb dividend divided by a single-word divisor.
 *
 * @param[in]  numerator       Dividend (limb array).
 * @param[in]  numerator_count Number of limbs in the dividend.
 * @param[in]  divisor         Single-word divisor (must not be zero).
 * @param[out] remainder       Pointer to store the remainder.
 * @note Complexity: O(n) where n is numerator_count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_mod_word_f(const si32_t* const numerator, const si32_t numerator_count, const si32_t divisor,
                                si32_t* const remainder);

/**
 * @brief Import a big-endian byte array into a multiprecision limb array.
 *
 * Reads a big-endian byte sequence and packs it into an array of 32-bit limbs
 * in little-endian word order for use in multiprecision arithmetic.
 *
 * @param[in]  bytes      Source byte array (big-endian).
 * @param[in]  byte_count Number of source bytes; ceil(byte_count / 4) must
 *                        not exceed limb_count (returns SI32_ERROR_INVALID_ARGUMENT).
 * @param[out] limbs      Output limb array (little-endian word order).
 * @param[in]  limb_count Capacity of the output limb array.
 * @note Complexity: O(n) where n is byte_count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_from_be_bytes_f(const si32_u8_t* const bytes, const si32_t byte_count, si32_t* const limbs,
                                     const si32_t limb_count);

/**
 * @brief Export a multiprecision limb array to little-endian bytes.
 *
 * Serializes the internal limb representation into a byte array in
 * little-endian byte order, suitable for wire formats that expect LE layout.
 *
 * @param[in]  limbs      Source limb array (little-endian word order).
 * @param[in]  limb_count Number of limbs.
 * @param[out] bytes      Output byte array (little-endian).
 * @param[in]  byte_count Number of output bytes; must equal limb_count * 4
 *                        (returns SI32_ERROR_INVALID_ARGUMENT otherwise).
 * @note Complexity: O(n) where n is byte_count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_to_le_bytes_f(const si32_t* const limbs, const si32_t limb_count, si32_u8_t* const bytes,
                                   const si32_t byte_count);

/**
 * @brief Constant-time equality comparison of two limb arrays.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] left  First limb array.
 * @param[in] right Second limb array.
 * @param[in] count Number of limbs in each array.
 * @return SI32_TRUE if all limbs are equal, SI32_FALSE otherwise.
 * @note Complexity: O(n) where n is the input count/size.
 * @req{MP_001}
 */
SI32_ATTR_PURE si32_bool_t si32_mp_ct_eq_f(const si32_t* const left, const si32_t* const right, const si32_t count);

/**
 * @brief Constant-time conditional swap of two limb arrays.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in,out] left  First limb array.
 * @param[in,out] right Second limb array.
 * @param[in]     count Number of limbs in each array.
 * @param[in]     swap  If SI32_TRUE, swap the arrays; otherwise no-op.
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_ct_swap_f(si32_t* const left, si32_t* const right, const si32_t count, const si32_bool_t swap);

/**
 * @brief Constant-time conditional select between two limb arrays.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in]  left      First limb array.
 * @param[in]  right     Second limb array.
 * @param[in]  count     Number of limbs in each array.
 * @param[in]  take_left If SI32_TRUE, copy left to result; otherwise copy right.
 * @param[out] result    Output limb array.
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_ct_select_f(const si32_t* const left, const si32_t* const right, const si32_t count,
                                 const si32_bool_t take_left, si32_t* const result);

/**
 * @brief Zero a limb array.
 *
 * Sets all limbs to zero.
 *
 * @param[out] limbs  Limb array to clear.
 * @param[in]  count  Number of limbs.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_zero_f(si32_t* const limbs, const si32_t count);

/**
 * @brief Copy one limb array to another.
 *
 * Copies count limbs from src to dst.
 *
 * @param[in]  src    Source limb array.
 * @param[out] dst    Destination limb array.
 * @param[in]  count  Number of limbs.
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_copy_f(const si32_t* const src, si32_t* const dst, const si32_t count);

/**
 * @brief Shift a multiprecision integer left by a bit count.
 *
 * Shifts each limb left by 0-31 bits and chains overflow from the
 * previous limb via rightward bit extraction.
 *
 * @param[in]  limbs       Source limbs.
 * @param[in]  count       Number of limbs.
 * @param[in]  shift       Shift amount in bits (0-31).
 * @param[out] result      Destination limbs.
 * @param[out] carry_out   Pointer to store shifted-out high bits.
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_shift_left_bits_f(const si32_t* const limbs, const si32_t count, const si32_t shift,
                                       si32_t* const result, si32_t* const carry_out);

/**
 * @brief Shift a multiprecision integer right by a bit count.
 *
 * Shifts each limb right by 0-31 bits from MSB to LSB, chaining
 * underflow via leftward bit extraction from the next limb.
 *
 * @param[in]  limbs    Source limbs.
 * @param[in]  count    Number of limbs.
 * @param[in]  shift    Shift amount in bits (0-31).
 * @param[out] result   Destination limbs.
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_shift_right_bits_f(const si32_t* const limbs, const si32_t count, const si32_t shift,
                                        si32_t* const result);

/**
 * @brief Square a multiprecision integer using schoolbook multiplication.
 *
 * Delegates to si32_mp_mul_schoolbook_f with both operands identical.
 *
 * @param[in]  limbs         Source limb array.
 * @param[in]  count         Number of source limbs.
 * @param[out] result        Destination limb array.
 * @param[in]  result_count  Capacity of destination.
 * @note Complexity: O(n^2) where n is count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_square_schoolbook_f(const si32_t* const limbs, const si32_t count, si32_t* const result,
                                         const si32_t result_count);

/**
 * @brief Add two limb arrays modulo a common modulus.
 *
 * Adds left + right; if carry occurred or result >= modulus,
 * subtracts modulus to reduce.
 *
 * @param[in]  left      First operand.
 * @param[in]  right     Second operand.
 * @param[in]  modulus   Modulus limb array.
 * @param[in]  count     Number of limbs in each array.
 * @param[out] result    Destination result array.
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_add_mod_f(const si32_t* const left, const si32_t* const right, const si32_t* const modulus,
                               const si32_t count, si32_t* const result);

/**
 * @brief Subtract two limb arrays modulo a common modulus.
 *
 * Subtracts left - right; if borrow occurred, adds modulus back
 * to produce a non-negative result.
 *
 * @param[in]  left      First operand.
 * @param[in]  right     Second operand.
 * @param[in]  modulus   Modulus limb array.
 * @param[in]  count     Number of limbs in each array.
 * @param[out] result    Destination result array.
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_sub_mod_f(const si32_t* const left, const si32_t* const right, const si32_t* const modulus,
                               const si32_t count, si32_t* const result);

/**
 * @brief Montgomery-reduce a temporary multiprecision value.
 *
 * Copies temp, compares against modulus, and conditionally subtracts
 * to produce the reduced value.
 *
 * @param[in]  temp      Temporary/input limbs.
 * @param[in]  modulus   Modulus limbs.
 * @param[in]  count     Number of limbs in modulus/result.
 * @param[out] result    Destination reduced value.
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_montgomery_reduce_f(const si32_t* const temp, const si32_t* const modulus, const si32_t count,
                                         si32_t* const result);

/**
 * @brief Barrett-reduce a temporary multiprecision value.
 *
 * Copies temp, compares against modulus, and conditionally subtracts
 * to produce the reduced value.
 *
 * @param[in]  temp        Temporary/input limbs.
 * @param[in]  modulus     Modulus limbs.
 * @param[in]  reciprocal  Precomputed reciprocal limbs.
 * @param[in]  count       Number of limbs in modulus/result.
 * @param[out] result      Destination reduced value.
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_barrett_reduce_f(const si32_t* const temp, const si32_t* const modulus,
                                      const si32_t* const reciprocal, const si32_t count, si32_t* const result);

/**
 * @brief Export a limb array to big-endian byte order.
 *
 * Serializes the internal limb representation into a byte array in
 * big-endian byte order, suitable for network protocols and standards that
 * expect MSB-first encoding.
 *
 * @param[in]  limbs       Source limbs.
 * @param[in]  limb_count  Number of limbs.
 * @param[out] bytes       Destination byte array.
 * @param[in]  byte_count  Capacity of destination byte array.
 * @note Complexity: O(n) where n is limb_count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_to_be_bytes_f(const si32_t* const limbs, const si32_t limb_count, si32_u8_t* const bytes,
                                   const si32_t byte_count);

/**
 * @brief Import little-endian bytes into a limb array.
 *
 * Reads a little-endian byte sequence and packs it into an array of 32-bit
 * limbs for use in multiprecision arithmetic operations.
 *
 * @param[in]  bytes       Source byte array.
 * @param[in]  byte_count  Number of source bytes.
 * @param[out] limbs       Destination limb array.
 * @param[in]  limb_count  Capacity of destination limbs.
 * @note Complexity: O(n) where n is byte_count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_from_le_bytes_f(const si32_u8_t* const bytes, const si32_t byte_count, si32_t* const limbs,
                                     const si32_t limb_count);

/**
 * @brief Compute normalized effective length of a limb array.
 *
 * Delegates to si32_mp_effective_len_f to count limbs after
 * trimming leading zeros.
 *
 * @param[in]  limbs         Source limb array.
 * @param[in]  count         Number of limbs.
 * @param[out] result_count  Pointer to store normalized length.
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_normalize_f(const si32_t* const limbs, const si32_t count, si32_t* const result_count);

/**
 * @brief Constant-time test for zero limb array.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] limbs  Limb array.
 * @param[in] count  Number of limbs.
 * @return SI32_TRUE if all limbs are zero, SI32_FALSE otherwise.
 * @note Complexity: O(n) where n is the input count/size.
 * @req{MP_001}
 */
SI32_ATTR_PURE si32_bool_t si32_mp_ct_is_zero_f(const si32_t* const limbs, const si32_t count);

/**
 * @brief Compute the greatest common divisor of two multi-limb integers.
 *
 * Uses the binary GCD (Stein's) algorithm, which avoids division and is
 * efficient on word-granular integers.  Both inputs are treated as unsigned
 * non-negative values.  The result is stored in @p result (same limb count).
 *
 * @param[in]  a       First operand (limb array, length @p count).
 * @param[in]  b       Second operand (limb array, length @p count).
 * @param[in]  count   Number of limbs in each operand (must be > 0).
 * @param[out] result  Output limb array (length @p count) for the GCD.
 * @note Complexity: O(n^2) where n is count (binary Stein algorithm).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_gcd_f(const si32_t* const a, const si32_t* const b, const si32_t count, si32_t* const result);

/**
 * @brief Compute the bit length (floor(log_2(x)) + 1) of a multi-limb integer.
 *
 * Returns the position of the most-significant set bit plus one, or 0 if the
 * value is zero.  Equivalent to the minimum number of bits required to
 * represent @p limbs as an unsigned integer.
 *
 * @param[in]  limbs   Limb array (little-endian limb order).
 * @param[in]  count   Number of limbs (must be > 0).
 * @param[out] result  Pointer to store the bit length.
 * @note Complexity: O(n) where n is count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_bit_len_f(const si32_t* const limbs, const si32_t count, si32_t* const result);

/**
 * @brief Test whether a specific bit is set in a multi-limb integer.
 *
 * Returns SI32_TRUE if bit @p bit_index is set in the little-endian limb
 * array @p limbs.
 *
 * @param[in] limbs      Limb array (little-endian limb order).
 * @param[in] count      Number of limbs.
 * @param[in] bit_index  Bit position to test (0 = LSB of limbs[0]).
 * @return SI32_TRUE if the bit is set, SI32_FALSE if clear or out of range.
 * @req{MP_001}
 */
SI32_ATTR_PURE si32_bool_t si32_mp_test_bit_f(const si32_t* const limbs, const si32_t count, const si32_t bit_index);

/**
 * @brief Modular exponentiation: result = base^exp mod m (word operands).
 *
 * Computes base^exp mod m using the square-and-multiply algorithm for
 * single-word (si32_t) operands.  All values are treated as unsigned 32-bit.
 * This is a convenience wrapper for protocol and certificate validation
 * scenarios that do not require multi-limb exponents.
 *
 * @param[in]  base    Base value (unsigned 32-bit range).
 * @param[in]  exp     Exponent (unsigned 32-bit range).
 * @param[in]  m       Modulus (must be > 1).
 * @param[out] result  Pointer to store base^exp mod m.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{MP_001}
 */
si32_error_t si32_mp_powmod_word_f(const si32_t base, const si32_t exp, const si32_t m, si32_t* const result);

/** @} */

#endif /* SI32_MULTIPRECISION_H */
