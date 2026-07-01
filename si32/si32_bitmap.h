// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_bitmap.h
 * @brief Flat bitmap set, clear, toggle, test, and population-count operations.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Multi-word flat bitmap operations for managing sets of up to N flags
 * in a contiguous array of 32-bit words.  This header provides
 * operations to:
 *
 *  - test, set, clear, and toggle individual bits by index;
 *  - compute union (OR), intersection (AND), and symmetric difference (XOR);
 *  - count set bits (population count) across the entire bitmap;
 *  - find the first set or first clear bit;
 *  - perform rank-1 queries (count of set bits before a given index);
 *  - select the Nth set bit by rank;
 *  - set or clear contiguous bit ranges;
 *  - test any, none, all, subset, and equality predicates;
 *  - iterate set/clear bits via next-set and next-clear queries;
 *  - count set bits within a sub-range of the bitmap.
 *
 * Bitmaps are stored as arrays of si32_t words with bit 0 of word 0
 * representing the lowest-index bit.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_BITMAP_H
#define SI32_BITMAP_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup bitmap Bitmap and Bitset Arrays
 *  @brief Bit operations over arrays of words.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_bit_operations.h
 *  @see si32_array.h
 *  @see si32_graphics.h  Integer graphics primitives: line drawing, clipping, colour blending, and Z-buffer.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                 | Effect                                 | Detection                           | Mitigation                          |
 *  |------------------------------|----------------------------------------|-------------------------------------|-------------------------------------|
 *  | Bit index exceeds word count | Write to out-of-bounds memory          | Index vs. capacity check at entry   | Return SI32_ERROR_OUT_OF_RANGE      |
 *  | Word-boundary miscalculation | Wrong bit set/cleared in adjacent word | Division and modulus unit tests     | Shift-and-mask with validated index |
 *  | NULL pointer passed          | No bitmap accessed                     | NULL check at entry                 | Return SI32_ERROR_NULL_POINTER      |
 *  | Popcount on corrupted word   | Incorrect count of set bits            | Cross-check with complementary mask | Application-level parity validation |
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
 *  - CHAR_BIT == 8: required for correct byte/word width correspondence.
 *  - Compiler flags: -std=c99 -Wall -Wextra -Werror -Wconversion -Wsign-conversion.
 *
 *  @{
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 */
/* clang-format on */

/**
 * @brief Test whether a specific bit is set in a bitmap.
 *
 * Indexes the word at bit_index / 32 and tests bit (bit_index % 32).
 *
 * @param[in]  words      Array of words forming the bitmap.
 * @param[in]  word_count Number of words in the array.
 * @param[in]  bit_index  Zero-based index of the bit to test; if bit_index < 0 or (bit_index / 32) >= word_count, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result     Pointer to store the bit value (SI32_BIT_HIGH or SI32_BIT_LOW); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the bit value.
 * @post On any error return, *result is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_test_f(const si32_t* const words, const si32_t word_count, const si32_t bit_index,
                             si32_bit_t* const result);

/**
 * @brief Set a specific bit to 1 in a bitmap.
 *
 * ORs the target word with a single-bit mask at bit_index % 32.
 *
 * @param[in,out] words      Array of words forming the bitmap.
 * @param[in]     word_count Number of words in the array.
 * @param[in]     bit_index  Zero-based index of the bit to set; if bit_index < 0 or (bit_index / 32) >= word_count, returns SI32_ERROR_OUT_OF_RANGE.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, the words array contains the updated bitmap.
 * @post On any error return, the words array is unchanged.
 * @req{BMP_002}
 */
si32_error_t si32_bmp_set_f(si32_t* const words, const si32_t word_count, const si32_t bit_index);

/**
 * @brief Clear a specific bit to 0 in a bitmap.
 *
 * ANDs the target word with the complement of a single-bit mask
 * at bit_index % 32.
 *
 * @param[in,out] words      Array of words forming the bitmap.
 * @param[in]     word_count Number of words in the array.
 * @param[in]     bit_index  Zero-based index of the bit to clear; if bit_index < 0 or (bit_index / 32) >= word_count, returns SI32_ERROR_OUT_OF_RANGE.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, the words array contains the updated bitmap.
 * @post On any error return, the words array is unchanged.
 * @req{BMP_003}
 */
si32_error_t si32_bmp_clear_f(si32_t* const words, const si32_t word_count, const si32_t bit_index);

/**
 * @brief Toggle a specific bit in a bitmap.
 *
 * XORs the target word with a single-bit mask at bit_index % 32.
 *
 * @param[in,out] words      Array of words forming the bitmap.
 * @param[in]     word_count Number of words in the array.
 * @param[in]     bit_index  Zero-based index of the bit to flip; if bit_index < 0 or (bit_index / 32) >= word_count, returns SI32_ERROR_OUT_OF_RANGE.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, the words array contains the updated bitmap.
 * @post On any error return, the words array is unchanged.
 * @req{BMP_004}
 */
si32_error_t si32_bmp_flip_f(si32_t* const words, const si32_t word_count, const si32_t bit_index);

/**
 * @brief Compute the bitwise OR (union) of two bitmaps.
 *
 * Computes the bitwise OR of two 32-bit values. Each result bit is 1 when at
 * least one corresponding input bit is 1.
 *
 * @param[in]  left       First bitmap.
 * @param[in]  right      Second bitmap.
 * @param[in]  word_count Number of words in each bitmap (must be equal).
 * @param[out] result     Output bitmap (can alias left or right).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(word_count).
 * @post On success, the result array contains the bitwise union.
 * @post On any error return, the result array is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_union_f(const si32_t* const left, const si32_t* const right, const si32_t word_count,
                              si32_t* const result);

/**
 * @brief Compute the bitwise AND (intersection) of two bitmaps.
 *
 * Computes the bitwise AND of two 32-bit values. Each result bit is 1 only
 * when both corresponding input bits are 1.
 *
 * @param[in]  left       First bitmap.
 * @param[in]  right      Second bitmap.
 * @param[in]  word_count Number of words in each bitmap (must be equal).
 * @param[out] result     Output bitmap (can alias left or right).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(word_count).
 * @post On success, the result array contains the bitwise intersection.
 * @post On any error return, the result array is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_intersection_f(const si32_t* const left, const si32_t* const right, const si32_t word_count,
                                     si32_t* const result);

/**
 * @brief Compute the bitwise XOR of two bitmaps.
 *
 * Computes the bitwise exclusive-OR of two 32-bit values. Each result bit is 1
 * when the corresponding input bits differ.
 *
 * @param[in]  left       First bitmap.
 * @param[in]  right      Second bitmap.
 * @param[in]  word_count Number of words in each bitmap (must be equal).
 * @param[out] result     Output bitmap (can alias left or right).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(word_count).
 * @post On success, the result array contains the bitwise XOR.
 * @post On any error return, the result array is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_xor_f(const si32_t* const left, const si32_t* const right, const si32_t word_count,
                            si32_t* const result);

/**
 * @brief Count the number of set bits (population count) in a bitmap.
 *
 * Iterates over all words in the bitmap array and sums their individual
 * population counts to obtain the total number of bits that are set to 1
 * across the entire bitmap.
 *
 * @param[in]  words      Array of words forming the bitmap.
 * @param[in]  word_count Number of words in the array.
 * @param[out] result     Pointer to store the total number of set bits.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, *result contains the population count.
 * @post On any error return, *result is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_popcount_f(const si32_t* const words, const si32_t word_count, si32_t* const result);

/**
 * @brief Find the index of the first set bit in a bitmap.
 *
 * Scans words from lowest to highest and returns the position of the
 * first 1-bit found.
 *
 * @param[in]  words      Array of words forming the bitmap.
 * @param[in]  word_count Number of words in the array.
 * @param[out] result     Pointer to store the 0-based bit index (written only on success).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_NOT_FOUND (if no bit is set).
 * @note Complexity: O(word_count) worst case.
 * @post On success, *result contains the 0-based index of the first set bit.
 * @post On any error return, *result is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_find_first_set_f(const si32_t* const words, const si32_t word_count, si32_t* const result);

/**
 * @brief Find the index of the first clear bit in a bitmap.
 *
 * Scans words from lowest to highest and returns the position of the
 * first 0-bit found.
 *
 * @param[in]  words      Array of words forming the bitmap.
 * @param[in]  word_count Number of words in the array.
 * @param[out] result     Pointer to store the 0-based bit index (written only on success).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_NOT_FOUND (if no bit is clear).
 * @note Complexity: O(word_count) worst case.
 * @post On success, *result contains the 0-based index of the first clear bit.
 * @post On any error return, *result is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_find_first_clear_f(const si32_t* const words, const si32_t word_count, si32_t* const result);

/**
 * @brief Count set bits up to (but not including) a given bit index (rank-1 query).
 *
 * Counts the number of 1-bits in the bitmap at positions strictly less than
 * the specified bit index. This is the rank-1 operation used in succinct data
 * structures and compressed bitvector queries.
 *
 * @param[in]  words      Array of words forming the bitmap.
 * @param[in]  word_count Number of words in the array.
 * @param[in]  bit_index  Exclusive upper bound for the rank query; if bit_index < 0, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result     Pointer to store the rank (number of 1-bits before bit_index); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(bit_index / 32).
 * @post On success, *result contains the rank value.
 * @post On any error return, *result is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_rank1_f(const si32_t* const words, const si32_t word_count, const si32_t bit_index,
                              si32_t* const result);

/**
 * @brief Set a contiguous bit range in a bitmap.
 *
 * Sets bit_count consecutive bits starting at first_bit using
 * per-word OR masks.
 *
 * @param[in,out] words       Bitmap words; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[in]     word_count  Number of words.
 * @param[in]     first_bit   First bit index in the range; if first_bit < 0 or (first_bit / 32) >= word_count, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]     bit_count   Number of bits to set.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(bit_count / 32).
 * @post On success, the words array contains the updated bitmap.
 * @post On any error return, the words array is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_set_range_f(si32_t* const words, const si32_t word_count, const si32_t first_bit,
                                  const si32_t bit_count);

/**
 * @brief Clear a contiguous bit range in a bitmap.
 *
 * Clears bit_count consecutive bits starting at first_bit using
 * per-word AND-complement masks.
 *
 * @param[in,out] words       Bitmap words.
 * @param[in]     word_count  Number of words.
 * @param[in]     first_bit   First bit index in the range; if first_bit < 0 or (first_bit / 32) >= word_count, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]     bit_count   Number of bits to clear.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(bit_count / 32).
 * @post On success, the words array contains the updated bitmap.
 * @post On any error return, the words array is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_clear_range_f(si32_t* const words, const si32_t word_count, const si32_t first_bit,
                                    const si32_t bit_count);

/**
 * @brief Test whether any bit is set in a bitmap.
 *
 * OR-reduces all words; returns SI32_TRUE when the result is non-zero.
 *
 * @param[in] words       Bitmap words.
 * @param[in] word_count  Number of words.
 * @return SI32_TRUE if any valid bit is set.
 * @note Complexity: O(n) where n is the input count/size.
 * @req{BMP_001}
 */
SI32_ATTR_PURE si32_bool_t si32_bmp_any_f(const si32_t* const words, const si32_t word_count);

/**
 * @brief Test whether no bits are set in a bitmap.
 *
 * OR-reduces all words; returns SI32_TRUE when the result is zero.
 *
 * @param[in] words       Bitmap words.
 * @param[in] word_count  Number of words.
 * @return SI32_TRUE if all bits are clear.
 * @note Complexity: O(word_count).
 * @req{BMP_001}
 */
SI32_ATTR_PURE si32_bool_t si32_bmp_none_f(const si32_t* const words, const si32_t word_count);

/**
 * @brief Test whether all valid bits are set in a bitmap.
 *
 * Checks that every bit in [0, valid_bits) is set, masking the
 * last word to the valid range.
 *
 * @param[in] words       Bitmap words.
 * @param[in] word_count  Number of words.
 * @param[in] valid_bits  Number of valid bits inside the bitmap.
 * @return SI32_TRUE if all valid bits are set.
 * @note Complexity: O(word_count).
 * @req{BMP_001}
 */
SI32_ATTR_PURE si32_bool_t si32_bmp_all_f(const si32_t* const words, const si32_t word_count, const si32_t valid_bits);

/**
 * @brief Test whether left bitmap is a subset of right bitmap.
 *
 * Returns SI32_TRUE when (left[i] & ~right[i]) == 0 for all words.
 *
 * @param[in] left        Candidate subset bitmap.
 * @param[in] right       Candidate superset bitmap.
 * @param[in] word_count  Number of words.
 * @return SI32_TRUE if every set bit in left is also set in right.
 * @note Complexity: O(word_count).
 * @req{BMP_001}
 */
SI32_ATTR_PURE si32_bool_t si32_bmp_subset_f(const si32_t* const left, const si32_t* const right,
                                             const si32_t word_count);

/**
 * @brief Test whether two bitmaps are equal.
 *
 * Returns SI32_TRUE when left[i] == right[i] for all words.
 *
 * @param[in] left        First bitmap.
 * @param[in] right       Second bitmap.
 * @param[in] word_count  Number of words.
 * @return SI32_TRUE if the bitmaps are identical.
 * @note Complexity: O(word_count).
 * @req{BMP_001}
 */
SI32_ATTR_PURE si32_bool_t si32_bmp_equal_f(const si32_t* const left, const si32_t* const right,
                                            const si32_t word_count);

/**
 * @brief Find next set bit at or after a start index.
 *
 * Scans from start_bit forward through the bitmap words to find
 * the next 1-bit.
 *
 * @param[in]  words       Bitmap words.
 * @param[in]  word_count  Number of words.
 * @param[in]  start_bit   Start index for the search.
 * @param[out] result      Pointer to store found bit index or -1.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @pre word_count <= (2147483647 / 32)
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_NOT_FOUND.
 * @note Complexity: O(word_count) worst case.
 * @post On success, *result contains the bit index or -1.
 * @post On any error return, *result is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_find_next_set_f(const si32_t* const words, const si32_t word_count, const si32_t start_bit,
                                      si32_t* const result);

/**
 * @brief Find next clear bit at or after a start index.
 *
 * Scans from start_bit forward through the bitmap words to find
 * the next 0-bit.
 *
 * @param[in]  words       Bitmap words.
 * @param[in]  word_count  Number of words.
 * @param[in]  start_bit   Start index for the search.
 * @param[out] result      Pointer to store found bit index or -1.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @pre word_count <= (2147483647 / 32)
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_NOT_FOUND.
 * @note Complexity: O(word_count) worst case.
 * @post On success, *result contains the bit index or -1.
 * @post On any error return, *result is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_find_next_clear_f(const si32_t* const words, const si32_t word_count, const si32_t start_bit,
                                        si32_t* const result);

/**
 * @brief Select the bit index of the given 1-bit rank.
 *
 * Scans the bitmap accumulating population counts until the rank-th
 * set bit is found, then returns its 0-based index.
 *
 * @param[in]  words       Bitmap words.
 * @param[in]  word_count  Number of words.
 * @param[in]  rank        1-based rank among set bits (must be >= 1); if rank <= 0, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result      Pointer to store bit index; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @pre word_count <= (2147483647 / 32)
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_NOT_FOUND.
 * @note Complexity: O(word_count) worst case.
 * @post On success, *result contains the 0-based bit index of the rank-th set bit.
 * @post On any error return, *result is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_select1_f(const si32_t* const words, const si32_t word_count, const si32_t rank,
                                si32_t* const result);

/**
 * @brief Count set bits in a contiguous bitmap range.
 *
 * Counts the number of bits that are set to 1 within the specified contiguous
 * range of the bitmap. Bits outside the range are ignored, allowing efficient
 * partial-population queries.
 *
 * @param[in]  words       Bitmap words.
 * @param[in]  word_count  Number of words.
 * @param[in]  first_bit   First bit in the range; if first_bit < 0 or (first_bit / 32) >= word_count, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  bit_count   Number of bits in the range.
 * @param[out] result      Pointer to store range popcount; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(bit_count / 32).
 * @post On success, *result contains the population count of bits in the range.
 * @post On any error return, *result is unchanged.
 * @req{BMP_001}
 */
si32_error_t si32_bmp_range_popcount_f(const si32_t* const words, const si32_t word_count, const si32_t first_bit,
                                       const si32_t bit_count, si32_t* const result);

/** @} */

#endif /* SI32_BITMAP_H */
