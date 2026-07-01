// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_algorithm.h
 * @brief Sorting, searching, and integer sequence utilities.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * General-purpose algorithmic building blocks for integer data.  This
 * header provides the single-step and multi-element operations needed to:
 *
 *  - sort small sets (3, 4, 5 elements) via optimal comparison networks;
 *  - perform single-step binary search, insertion sort, and partitioning;
 *  - merge sorted streams and manage binary heaps (sift-up / sift-down);
 *  - generate arithmetic and geometric sequences with overflow checking;
 *  - compute byte-level reductions (XOR, sum, min, max) on packed words;
 *  - query digit properties (palindrome, reversal, minimum encoding bits).
 *
 * All algorithms are bounded-iteration and data-oblivious where possible,
 * suitable for hard-real-time contexts with predictable WCET.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_ALGORITHM_H
#define SI32_ALGORITHM_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup algorithm_utilities General Algorithm Utilities
 *  @brief Sorting, reduction, sequence generation, and numeric utilities.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_array.h
 *  @see si32_comparison.h
 *  @see si32_stats.h  Integer statistics: min/max, mean, variance (Welford), median, and histogram.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                          | Effect                            | Detection                        | Mitigation                     |
 *  |---------------------------------------|-----------------------------------|----------------------------------|--------------------------------|
 *  | Sort comparator inconsistency         | Non-deterministic element order   | Unit tests with all permutations | Stable sort guarantees         |
 *  | Array index exceeds bounds            | Memory corruption or invalid read | Size validation at entry         | Return SI32_ERROR_OUT_OF_RANGE |
 *  | Index or position outside valid range | Incorrect result or memory fault  | Bounds check at entry            | Return SI32_ERROR_OUT_OF_RANGE |
 *  | NULL pointer passed                   | No result written                 | NULL check at entry              | Return SI32_ERROR_NULL_POINTER |
 *  | Overflow in reduction accumulator     | Silently wrapped partial sum      | Widening to 64-bit intermediate  | Check overflow before store    |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Char width: CHAR_BIT == 8 assumed throughout.
 *  - Widening: A 64-bit signed integer type (si32_i64_t) is available for widening operations.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required.
 *  - Compiler flags: -std=c99 -Wall -Wextra -Werror -Wconversion -Wsign-conversion assumed.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 */
/* clang-format on */

/**
 * @brief Sort three values in place using an optimal comparison network.
 *
 * Applies an optimal comparison-based sorting network that minimizes the
 * number of compare-and-swap operations for three elements. The network is
 * data-oblivious, executing the same sequence of comparisons regardless of
 * input values.
 *
 * @param[in,out] a Pointer to first value (will hold minimum).
 * @param[in,out] b Pointer to second value (will hold median).
 * @param[in,out] c Pointer to third value (will hold maximum).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all pointer-reachable values are unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_sort3_f(si32_t* const a, si32_t* const b, si32_t* const c);

/**
 * @brief XOR all 4 bytes of a 32-bit value into a single byte.
 *
 * Treats the 32-bit word as four packed unsigned bytes and XORs them together
 * into a single byte result. This is useful for generating simple checksums or
 * hash digests over packed data.
 *
 * @param[in] a Value to reduce.
 * @return XOR of all 4 bytes in [0, 255].
 * @req{ALG_002}
 */
SI32_ATTR_CONST si32_u8_t si32_alg_reduce_xor_bytes_f(const si32_t a);

/**
 * @brief Sum all 4 bytes of a 32-bit value (unsigned byte sum).
 *
 * Treats the 32-bit word as four packed unsigned bytes and sums them. The
 * result is always in the range [0, 1020], which fits comfortably in a 32-bit
 * integer.
 *
 * @param[in] a Value to reduce.
 * @return Sum of all 4 unsigned bytes (0..1020).
 * @req{ALG_001}
 */
SI32_ATTR_CONST si32_t si32_alg_reduce_add_bytes_f(const si32_t a);

/**
 * @brief N-th term of arithmetic sequence: a + n * d with overflow check.
 *
 * Computes a + n*d via 64-bit intermediate and returns
 * SI32_ERROR_OVERFLOW if the result exceeds the 32-bit range.
 *
 * @param[in]  a      First term.
 * @param[in]  d      Common difference.
 * @param[in]  n      Term index; SI32_ERROR_INVALID_ARGUMENT is returned for n < 0.
 * @param[out] result Pointer to store the n-th term.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ALG_003}
 */
si32_error_t si32_alg_sequence_arith_f(const si32_t a, const si32_t d, const si32_t n, si32_t* const result);

/**
 * @brief N-th term of geometric sequence: a * r^n with overflow check.
 *
 * Computes the n-th term of a geometric sequence: a * r^n. Uses 64-bit
 * intermediate arithmetic and checks for overflow on each multiplication.
 * If any intermediate product exceeds 32-bit range, SI32_ERROR_OVERFLOW is
 * returned and the output pointer is left unchanged.
 *
 * @param[in]  a      First term.
 * @param[in]  r      Common ratio.
 * @param[in]  n      Term index; SI32_ERROR_INVALID_ARGUMENT is returned for n < 0.
 * @param[out] result Pointer to store the n-th term.
 * @note Complexity: O(n).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ALG_004}
 */
si32_error_t si32_alg_sequence_geom_f(const si32_t a, const si32_t r, const si32_t n, si32_t* const result);

/**
 * @brief Check if the decimal representation of |n| is a palindrome.
 *
 * Checks whether the base-10 digit sequence of n reads the same forwards and
 * backwards. Returns SI32_FALSE for negative inputs without examining their
 * digits.
 *
 * @param[in] n Value to test.
 * @return SI32_TRUE if the decimal digits form a palindrome, SI32_FALSE otherwise.
 * @req{ALG_001}
 */
SI32_ATTR_CONST si32_bool_t si32_alg_is_palindrome10_f(const si32_t n);

/**
 * @brief Reverse the decimal digits of |n|.
 *
 * Reverses the order of decimal digits in |n|. Leading zeros in the reversed
 * result are dropped. Reports overflow if the reversed value exceeds
 * INT32_MAX.
 *
 * @param[in]  n      Value whose digits are reversed.
 * @param[out] result Pointer to store the reversed-digit value (sign preserved).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_reverse_digits10_f(const si32_t n, si32_t* const result);

/**
 * @brief Total number of 1-bits across all integers in [lo, hi] inclusive.
 *
 * Sums the population count of every integer in the specified range. This is
 * useful for combinatorial counting and Hamming-weight analysis over ranges.
 *
 * @param[in]  lo     Start of range.
 * @param[in]  hi     End of range; when lo > hi the function returns 0 with SI32_SUCCESS.
 * @param[out] result Pointer to store the total popcount.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(hi - lo + 1).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_count_ones_range_f(const si32_t lo, const si32_t hi, si32_t* const result);

/**
 * @brief Minimum number of bits required to encode n distinct values.
 *
 * Returns the minimum number of bits needed to encode @p n distinct values,
 * with a minimum of 1. For n <= 1 returns 1 (one bit minimum); for n > 1
 * returns ceil(log2(n)).
 *
 * @param[in]  n      Number of distinct values; for n <= 0 returns *result = 1
 *                    with SI32_SUCCESS (minimum 1-bit clamping).
 * @param[out] result Pointer to store the bit count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_choose_min_bits_f(const si32_t n, si32_t* const result);

/**
 * @brief Signum function returning -1, 0, or +1 as si32_t.
 *
 * Classifies the sign of the input, returning a compact three-valued result
 * suitable for use as a direction multiplier in arithmetic expressions or
 * lookup-table indices.
 *
 * @param[in] a Value to classify.
 * @return -1 if a < 0, 0 if a == 0, 1 if a > 0.
 * @req{ALG_001}
 */
SI32_ATTR_CONST si32_t si32_alg_signum_f(const si32_t a);

/**
 * @brief Sort four values in place using an optimal 5-comparison sorting network.
 *
 * Applies an optimal comparison-based sorting network that minimizes the
 * number of compare-and-swap operations for four elements. The network is
 * data-oblivious, executing the same sequence of comparisons regardless of
 * input values.
 *
 * @param[in,out] a Pointer to first value.
 * @param[in,out] b Pointer to second value.
 * @param[in,out] c Pointer to third value.
 * @param[in,out] d Pointer to fourth value.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all pointer-reachable values are unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_sort4_f(si32_t* const a, si32_t* const b, si32_t* const c, si32_t* const d);

/**
 * @brief Sort five values in place using an optimal 9-comparison sorting network.
 *
 * Applies an optimal comparison-based sorting network that minimizes the
 * number of compare-and-swap operations for five elements. The network is
 * data-oblivious, executing the same sequence of comparisons regardless of
 * input values.
 *
 * @param[in,out] a Pointer to first value.
 * @param[in,out] b Pointer to second value.
 * @param[in,out] c Pointer to third value.
 * @param[in,out] d Pointer to fourth value.
 * @param[in,out] e Pointer to fifth value.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, all pointer-reachable values are unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_sort5_f(si32_t* const a, si32_t* const b, si32_t* const c, si32_t* const d, si32_t* const e);

/**
 * @brief Minimum of the 4 bytes in a 32-bit word.
 *
 * Treats the 32-bit word as four packed unsigned bytes and returns the
 * smallest among them. This is useful for SIMD-style parallel minimum
 * operations on packed byte data.
 *
 * @param[in] a Packed 4-byte value.
 * @return Minimum unsigned byte value in [0, 255].
 * @req{ALG_001}
 */
SI32_ATTR_CONST si32_u8_t si32_alg_reduce_min_bytes_f(const si32_t a);

/**
 * @brief Maximum of the 4 bytes in a 32-bit word.
 *
 * Treats the 32-bit word as four packed unsigned bytes and returns the largest
 * among them. This is useful for SIMD-style parallel maximum operations on
 * packed byte data.
 *
 * @param[in] a Packed 4-byte value.
 * @return Maximum unsigned byte value in [0, 255].
 * @req{ALG_001}
 */
SI32_ATTR_CONST si32_u8_t si32_alg_reduce_max_bytes_f(const si32_t a);

/**
 * @brief Single step of binary search: compute midpoint, narrow bounds.
 *
 * Performs a single iteration of binary search by computing the midpoint and
 * narrowing the bounds based on the comparison. The caller drives the outer
 * loop, enabling instrumentation or integration with asynchronous data
 * sources.
 *
 * @param[in]  lo        Current lower bound.
 * @param[in]  hi        Current upper bound.
 * @param[in]  target    Search target.
 * @param[in]  mid_value Value at the midpoint.
 * @param[out] new_lo    Pointer to store updated lower bound.
 * @param[out] new_hi    Pointer to store updated upper bound.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *new_lo and *new_hi are unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_binary_search_step_f(const si32_t lo, const si32_t hi, const si32_t target,
                                           const si32_t mid_value, si32_t* const new_lo, si32_t* const new_hi);

/**
 * @brief Count distinct values in a sorted array.
 *
 * Counts the number of unique values in an already-sorted array by detecting
 * value transitions between adjacent elements. The input must be in
 * non-decreasing order for correct results.
 *
 * @param[in]  arr    Pointer to sorted array.
 * @param[in]  n      Number of elements.
 * @param[out] result Pointer to store the count of distinct values.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_count_distinct_sorted_f(const si32_t* const arr, const si32_t n, si32_t* const result);

/**
 * @brief Single step of insertion sort: insert element at position pos.
 *
 * Performs one step of insertion sort, shifting elements rightward to place
 * the element at the given position into its correct sorted location. The
 * caller controls the outer loop for incremental or interruptible sorting.
 *
 * @param[in,out] arr Array to sort.
 * @param[in]     n   Number of elements.
 * @param[in]     pos Position of the element to insert; SI32_ERROR_OUT_OF_RANGE
 *                   is returned when pos < 1 or pos >= n.
 * @note Complexity: O(n).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, arr[] is unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_insertion_sort_step_f(si32_t* const arr, const si32_t n, const si32_t pos);

/**
 * @brief Partition an array around a pivot value.
 *
 * Rearranges elements so that all values less than the pivot precede all
 * values greater than or equal to the pivot. The relative order within each
 * partition is not preserved (unstable). Useful as a building block for
 * quicksort or order-statistic selection.
 *
 * @param[in,out] arr         Array to partition.
 * @param[in]     n           Number of elements.
 * @param[in]     pivot       Pivot value.
 * @param[out]    split_index Pointer to store first index of the upper partition.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, arr[] and *split_index are unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_partition_around_pivot_f(si32_t* const arr, const si32_t n, const si32_t pivot,
                                               si32_t* const split_index);

/**
 * @brief Merge a single step from two sorted inputs into an output stream.
 *
 * Produces the next element from the merged sequence of two sorted inputs by
 * advancing the appropriate index pointer. The caller manages the merge loop
 * externally, enabling incremental merging with bounded per-call execution
 * time.
 *
 * @param[in]      left       Left input array.
 * @param[in]      left_len   Number of left elements.
 * @param[in]      right      Right input array.
 * @param[in]      right_len  Number of right elements.
 * @param[in,out]  left_index Current index into left input; values of *left_index >= left_len
 *                            are valid when right elements remain (reads from right side).
 * @param[in,out]  right_index Current index into right input.
 * @param[out]     out_value  Pointer to store the next merged value.
 * @note SI32_ERROR_OUT_OF_RANGE is returned only when both streams are exhausted.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *left_index, *right_index, and *out_value are unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_merge_sorted_step_f(const si32_t* const left, const si32_t left_len, const si32_t* const right,
                                          const si32_t right_len, si32_t* const left_index, si32_t* const right_index,
                                          si32_t* const out_value);

/**
 * @brief Sift an element down in a binary heap.
 *
 * Swaps arr[index] with its larger child while it is
 * smaller, restoring the max-heap property.
 *
 * @param[in,out] arr   Heap array.
 * @param[in]     n     Number of elements in the heap (must be > 0);
 *                      SI32_ERROR_OUT_OF_RANGE is returned for n <= 0.
 * @param[in]     index Start index to sift down; SI32_ERROR_OUT_OF_RANGE is
 *                      returned for index < 0 or index >= n.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(log n).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, arr[] is unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_heap_sift_down_f(si32_t* const arr, const si32_t n, const si32_t index);

/**
 * @brief Sift an element up in a binary heap.
 *
 * Swaps arr[index] with its parent while it is larger, restoring
 * the max-heap property.
 *
 * @param[in,out] arr   Heap array.
 * @param[in]     n     Number of elements in the heap (must be > 0);
 *                      SI32_ERROR_OUT_OF_RANGE is returned for n <= 0.
 * @param[in]     index Start index to sift up; SI32_ERROR_OUT_OF_RANGE is
 *                      returned for index < 0 or index >= n.
 * @note Complexity: O(log n).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, arr[] is unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_heap_sift_up_f(si32_t* const arr, const si32_t n, const si32_t index);

/**
 * @brief Rotate an array left by a given number of positions.
 *
 * Performs an in-place left rotation of the array elements by the specified
 * number of positions. Elements shifted past the beginning wrap around to the
 * end. The rotation amount is normalized modulo the array length.
 *
 * @param[in,out] arr    Array to rotate.
 * @param[in]     n      Number of elements.
 * @param[in]     amount Number of positions to rotate left;
 *                       SI32_ERROR_INVALID_ARGUMENT is returned for amount < 0.
 * @note Complexity: O(n).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, arr[] is unchanged.
 * @req{ALG_001}
 */
si32_error_t si32_alg_rotate_left_array_f(si32_t* const arr, const si32_t n, const si32_t amount);

/** @} */

#endif /* SI32_ALGORITHM_H */
