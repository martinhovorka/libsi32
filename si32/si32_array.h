// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_array.h
 * @brief Array operations: fill, copy, search, sort, and element-wise arithmetic.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Fixed-size array algorithms operating on contiguous si32_t buffers
 * without dynamic allocation.  This header provides operations to:
 *
 *  - search sorted arrays via binary search (lower bound, upper bound, exact);
 *  - merge two sorted arrays into a single sorted output;
 *  - compute prefix sums and adjacent differences;
 *  - remove consecutive duplicates in-place;
 *  - push/pop elements on a min-heap stored in an array;
 *  - rotate array elements left by a given amount;
 *  - find indices of minimum and maximum elements;
 *  - test whether all/any elements fall inside a value range;
 *  - accumulate a saturating sum of all elements;
 *  - step a run-length encoding state machine.
 *
 * All operations validate index bounds and pointer parameters at entry.
 * Complexity is O(n) or O(log n) as annotated per function.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_ARRAY_H
#define SI32_ARRAY_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup array Array Algorithms and Reductions
 *  @brief Search, merge, heap, and reduction helpers for integer arrays.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_algorithm.h
 *  @see si32_buffer.h
 *  @see si32_bitmap.h  Flat bitmap set, clear, toggle, test, and population-count operations.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                         | Effect                                | Detection                                    | Mitigation                                            |
 *  |--------------------------------------|---------------------------------------|----------------------------------------------|-------------------------------------------------------|
 *  | Array index out of bounds            | Read/write to invalid memory          | Index < count check at entry                 | Return SI32_ERROR_OUT_OF_RANGE                        |
 *  | NULL pointer passed                  | No array operation performed          | NULL check at entry                          | Return SI32_ERROR_NULL_POINTER                        |
 *  | Prefix-sum partial write on overflow | Output array partially overwritten    | 64-bit accumulator with overflow check       | Return SI32_ERROR_OVERFLOW; partial results written   |
 *  | Saturating sum silently clamps       | Accumulated sum clamped without error | Application-level range monitoring post-call | Use si32_arr_prefix_sum_f when error detection needed |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - CHAR_BIT: Exactly 8 bits per byte (CHAR_BIT == 8).
 *  - Compiler: ISO C99 conformant; compiled with -std=c99 -Wall -Wextra -Werror -Wconversion -Wsign-conversion; no extensions required.
 *  - Widening: si32_i64_t provides at least 64 bits for overflow-detection intermediates.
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
 * @brief Find the first position where target could be inserted in sorted order.
 *
 * Binary search on a sorted (ascending) array: returns the index of the
 * first element that is not less than the target.
 *
 * @param[in]  values Pointer to sorted (ascending) array.
 * @param[in]  count  Number of elements in the array. If count < 0, SI32_ERROR_INVALID_ARGUMENT is returned.
 * @param[in]  target Value to search for.
 * @param[out] result Pointer to store the lower-bound index.
 * @pre Array must be sorted in ascending order.
 * @note Returns count if target is greater than all elements.
 * @note Complexity: O(log n) where n is count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the lower-bound index.
 * @post On any error return, *result is unchanged.
 * @req{ARR_001}
 */
si32_error_t si32_arr_lower_bound_f(const si32_t* const values, const si32_t count, const si32_t target,
                                    si32_t* const result);

/**
 * @brief Find the first position past the last element equal to target.
 *
 * Binary search on a sorted (ascending) array: returns the index of the
 * first element that is strictly greater than the target.
 *
 * @param[in]  values Pointer to sorted (ascending) array.
 * @param[in]  count  Number of elements in the array. If count < 0, SI32_ERROR_INVALID_ARGUMENT is returned.
 * @param[in]  target Value to search for.
 * @param[out] result Pointer to store the upper-bound index.
 * @pre Array must be sorted in ascending order.
 * @note Returns count if target is greater than or equal to all elements.
 * @note Complexity: O(log n) where n is count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the upper-bound index.
 * @post On any error return, *result is unchanged.
 * @req{ARR_002}
 */
si32_error_t si32_arr_upper_bound_f(const si32_t* const values, const si32_t count, const si32_t target,
                                    si32_t* const result);

/**
 * @brief Compute inclusive prefix sum (partial sums) of an array.
 *
 * Computes cumulative prefix sums with overflow detection via
 * 64-bit widening.
 *
 * @param[in]  values Input array.
 * @param[in]  count  Number of elements.
 * @param[out] output Output array (can alias input); must hold at least count elements.
 * @warning Returns SI32_ERROR_OVERFLOW if any partial sum exceeds INT32 range.
 * @warning On SI32_ERROR_OVERFLOW, the output array is partially written up to the overflowing index.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output[0..count-1] contains the inclusive prefix sums.
 * @post On SI32_ERROR_OVERFLOW, output[0..k-1] for k < count contains valid partial sums; the remainder is indeterminate.
 * @post On SI32_ERROR_NULL_POINTER, output is unchanged.
 * @req{ARR_003}
 */
si32_error_t si32_arr_prefix_sum_f(const si32_t* const values, const si32_t count, si32_t* const output);

/**
 * @brief Compute adjacent differences: output[i] = values[i] - values[i-1].
 *
 * Computes consecutive differences where output[0] = values[0] and
 * output[i] = values[i] - values[i-1] for i > 0.
 *
 * @param[in]  values Input array (at least count elements).
 * @param[in]  count  Number of elements.
 * @param[out] output Output array (can alias input); output[0] = values[0].
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is count.
 * @post On success, output[0..count-1] contains the adjacent differences.
 * @post On any error return, output is unchanged.
 * @req{ARR_001}
 */
si32_error_t si32_arr_adjacent_difference_f(const si32_t* const values, const si32_t count, si32_t* const output);

/**
 * @brief Merge two sorted arrays into a single sorted output.
 *
 * Merges all elements from both sorted input arrays into the output array
 * in ascending order. The output must have capacity for at least
 * left_count + right_count elements and must not overlap the inputs.
 *
 * @param[in]  left         First sorted array.
 * @param[in]  left_count   Number of elements in left.
 * @param[in]  right        Second sorted array.
 * @param[in]  right_count  Number of elements in right.
 * @param[out] output       Destination array (must not overlap inputs).
 * @param[in]  output_count Capacity of the output array. Must be >= left_count + right_count.
 * @pre left_count >= 0 AND right_count >= 0 AND output_count >= left_count + right_count
 * @note Complexity: O(m+n) where m is left_count and n is right_count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output[0..left_count+right_count-1] contains the merged sorted result.
 * @post On any error return, output is unchanged.
 * @req{ARR_001}
 */
si32_error_t si32_arr_merge_sorted_f(const si32_t* const left, const si32_t left_count, const si32_t* const right,
                                     const si32_t right_count, si32_t* const output, const si32_t output_count);

/**
 * @brief Remove consecutive duplicates in a sorted array in-place.
 *
 * Scans the sorted array and collapses consecutive runs of equal elements
 * to a single representative, preserving relative order. The resulting
 * unique count is written to the output parameter.
 *
 * @param[in,out] values       Sorted array to deduplicate.
 * @param[in]     count        Number of elements.
 * @param[out]    unique_count Pointer to store the number of unique elements remaining.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, *unique_count contains the number of unique elements; values[0..*unique_count-1] holds them.
 * @post On any error return, values and *unique_count are unchanged.
 * @req{ARR_001}
 */
si32_error_t si32_arr_dedup_sorted_f(si32_t* const values, const si32_t count, si32_t* const unique_count);

/**
 * @brief Single step of a run-length encoder state machine.
 *
 * Compares current_value with next_value: increments run_length if
 * equal, otherwise resets run_length to 1 and sets run_ended.
 *
 * @param[in]     current_value Current element value.
 * @param[in]     next_value    Next element value.
 * @param[in,out] run_length    Pointer to current run length (incremented or reset).
 * @param[out]    run_ended     Pointer to flag indicating if the run ended.
 * @note run_length must be initialized before first call (typically to 1).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *run_length and *run_ended are updated.
 * @post On any error return, *run_length and *run_ended are unchanged.
 * @req{ARR_001}
 */
si32_error_t si32_arr_run_length_step_f(const si32_t current_value, const si32_t next_value, si32_t* const run_length,
                                        si32_bool_t* const run_ended);

/**
 * @brief Push a value onto a min-heap stored in an array.
 *
 * Inserts the value at the end and restores the heap property via
 * upward sift using parent index = (i - 1) / 2.
 *
 * @param[in,out] heap     Array backing the heap.
 * @param[in,out] count    Pointer to current number of elements in the heap.
 * @param[in]     capacity Maximum capacity of the heap array. If capacity <= 0, SI32_ERROR_INVALID_ARGUMENT is returned.
 * @param[in]     value    Value to insert.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_INVALID_ARGUMENT.
 * @note Complexity: O(log n) where n is *count.
 * @post On success, heap[0..*count-1] satisfies min-heap property and *count is incremented by 1.
 * @post On any error return, heap and *count are unchanged.
 * @req{ARR_001}
 */
si32_error_t si32_arr_heap_push_min_f(si32_t* const heap, si32_t* const count, const si32_t capacity,
                                      const si32_t value);

/**
 * @brief Pop the minimum value from a min-heap.
 *
 * Extracts heap[0], moves the last element to the root, decrements
 * *count, and restores the min-heap property via downward sift.
 *
 * @param[in,out] heap   Array backing the heap.
 * @param[in,out] count  Pointer to current number of elements in the heap.
 * @param[out]    result Pointer to store the popped minimum value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (heap empty).
 * @note Complexity: O(log n) where n is *count.
 * @post On success, *result contains the minimum element, heap is re-heapified, and *count is decremented by 1.
 * @post On any error return, heap, *count, and *result are unchanged.
 * @req{ARR_001}
 */
si32_error_t si32_arr_heap_pop_min_f(si32_t* const heap, si32_t* const count, si32_t* const result);

/**
 * @brief Rotate array elements to the left by a given amount.
 *
 * Performs an in-place left rotation of the array elements by the specified
 * number of positions. Elements shifted past the beginning wrap around to the
 * end. The rotation amount is normalized modulo the array length.
 *
 * @param[in,out] values Array to rotate.
 * @param[in]     count  Number of elements.
 * @param[in]     amount Number of positions to rotate left (taken modulo count).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @note Complexity: O(n) where n is count.
 * @post On success, values[0..count-1] is cyclically shifted left by (amount mod count) positions.
 * @post On any error return, values is unchanged.
 * @req{ARR_001}
 */
si32_error_t si32_arr_rotate_left_f(si32_t* const values, const si32_t count, const si32_t amount);

/**
 * @brief Find the index of the minimum element in an array.
 *
 * Linear scan returning the index of the first minimum element.
 *
 * @param[in]  values         Input array.
 * @param[in]  count          Number of elements.
 * @param[out] result_index   Pointer to store minimum element index.
 * @note Returns index of first occurrence if duplicates exist.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, *result_index contains the index of the minimum element.
 * @post On any error return, *result_index is unchanged.
 * @req{ARR_001}
 */
si32_error_t si32_arr_argmin_array_f(const si32_t* const values, const si32_t count, si32_t* const result_index);

/**
 * @brief Find the index of the maximum element in an array.
 *
 * Linear scan returning the index of the first maximum element.
 *
 * @param[in]  values         Input array.
 * @param[in]  count          Number of elements.
 * @param[out] result_index   Pointer to store maximum element index.
 * @note Returns index of first occurrence if duplicates exist.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, *result_index contains the index of the maximum element.
 * @post On any error return, *result_index is unchanged.
 * @req{ARR_001}
 */
si32_error_t si32_arr_argmax_array_f(const si32_t* const values, const si32_t count, si32_t* const result_index);

/**
 * @brief Binary search a sorted array for an exact target.
 *
 * Searches the entire sorted array and returns the index of the target if
 * found, or SI32_ERROR_NOT_FOUND otherwise.
 *
 * @param[in]  values         Sorted input array.
 * @param[in]  count          Number of elements.
 * @param[in]  target         Value to find.
 * @param[out] result_index   Pointer to store found index.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_NOT_FOUND.
 * @note Complexity: O(log n) where n is count.
 * @post On success, *result_index contains the found index.
 * @post On any error return, *result_index is unchanged.
 * @req{ARR_001}
 */
si32_error_t si32_arr_binary_search_f(const si32_t* const values, const si32_t count, const si32_t target,
                                      si32_t* const result_index);

/**
 * @brief Test whether all array elements lie inside an inclusive range.
 *
 * Returns SI32_TRUE when every element satisfies minimum <= v <= maximum.
 *
 * @param[in] values   Input array.
 * @param[in] count    Number of elements.
 * @param[in] minimum  Inclusive minimum bound.
 * @param[in] maximum  Inclusive maximum bound.
 * @return SI32_TRUE if all values are in range.
 * @note Complexity: O(n) where n is count.
 * @req{ARR_001}
 */
SI32_ATTR_PURE si32_bool_t si32_arr_all_in_range_f(const si32_t* const values, const si32_t count, const si32_t minimum,
                                                   const si32_t maximum);

/**
 * @brief Test whether any array element lies inside an inclusive range.
 *
 * Returns SI32_TRUE when at least one element satisfies
 * minimum <= v <= maximum.
 *
 * @param[in] values   Input array.
 * @param[in] count    Number of elements.
 * @param[in] minimum  Inclusive minimum bound.
 * @param[in] maximum  Inclusive maximum bound.
 * @return SI32_TRUE if at least one value is in range.
 * @note Complexity: O(n) where n is count.
 * @req{ARR_001}
 */
SI32_ATTR_PURE si32_bool_t si32_arr_any_of_range_f(const si32_t* const values, const si32_t count, const si32_t minimum,
                                                   const si32_t maximum);

/**
 * @brief Compute a saturating sum of array elements.
 *
 * Adds all elements in the array using saturating arithmetic so that the
 * running total is clamped to [INT32_MIN, INT32_MAX] on overflow rather than
 * exhibiting undefined behavior.
 *
 * @param[in]  values   Input array.
 * @param[in]  count    Number of elements.
 * @param[out] result   Pointer to store saturated sum.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, *result contains the saturated sum.
 * @post On any error return, *result is unchanged.
 * @req{ARR_001}
 */
si32_error_t si32_arr_sum_array_sat_f(const si32_t* const values, const si32_t count, si32_t* const result);

/** @} */

#endif /* SI32_ARRAY_H */
