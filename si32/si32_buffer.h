// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_buffer.h
 * @brief Buffer utilities: span checks, overlap detection, watermark tracking, and 2-D offset.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Bounds-checked buffer and span arithmetic for managing offsets, sizes,
 * and indices within flat memory regions.  This header provides
 * operations to:
 *
 *  - add, subtract, and multiply ABI-width sizes with overflow detection;
 *  - align sizes up or down to a given power-of-two alignment;
 *  - validate that a span [offset, offset+length) fits within a buffer;
 *  - compute remaining capacity from an offset to buffer end;
 *  - advance offsets and compute strided element addresses safely;
 *  - manage ring-buffer index advancement and modular distance;
 *  - check that a copy operation fits in both source and destination;
 *  - count sliding windows or fixed-size blocks within a buffer;
 *  - detect overlap between two flat byte ranges;
 *  - compute flat offsets for 2-D row-major array elements;
 *  - track high-water-mark (peak occupancy) and low-water-mark (minimum
 *    free space) statistics.
 *
 * All operations return error codes on overflow or out-of-bounds access
 * rather than producing undefined behavior.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_BUFFER_H
#define SI32_BUFFER_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup buffer Buffer Safety and ABI-Width Size Helpers
 *  @brief Checked size arithmetic, span validation, alignment, and ring/window
 *         helpers for caller-managed buffers and ABI-boundary offsets.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_array.h
 *  @see si32_queue.h
 *  @see si32_comqueue.h  Communication queue helpers: deadline computation and timeout checking.
 *  @see si32_stack.h  Stack monitoring: canary words, high-water-mark tracking, and fill painting.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode               | Effect                                 | Detection                       | Mitigation                         |
 *  |----------------------------|----------------------------------------|---------------------------------|------------------------------------|
 *  | Size arithmetic overflow   | Computed span wraps to small value     | 64-bit widening for size math   | Return SI32_ERROR_OVERFLOW         |
 *  | Overlap not detected       | Source and dest aliasing corrupts data | Start/end range comparison      | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | NULL pointer passed        | No buffer accessed                     | NULL check at entry             | Return SI32_ERROR_NULL_POINTER     |
 *  | Watermark exceeds capacity | False full/empty indication            | Watermark <= capacity assertion | Clamp or return error              |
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
 *  - CHAR_BIT == 8: required for correct byte-span and buffer-size interpretation.
 *  - Compiler flags: -std=c99 -Wall -Wextra -Werror -Wconversion -Wsign-conversion.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Add two ABI-width size values with overflow detection.
 *
 * Computes left + right; returns SI32_ERROR_OVERFLOW if the sum
 * exceeds the maximum representable si32_size_t.
 *
 * @param[in]  left   First size value.
 * @param[in]  right  Second size value.
 * @param[out] result Pointer to store the sum.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *result contains the sum.
 * @post On any error return, *result is unchanged.
 * @req{BUF_001}
 */
si32_error_t si32_buf_size_add_checked_f(const si32_size_t left, const si32_size_t right, si32_size_t* const result);

/**
 * @brief Subtract two ABI-width size values with underflow detection.
 *
 * Computes left - right; returns SI32_ERROR_OVERFLOW if right > left
 * (underflow).
 *
 * @param[in]  left   Minuend.
 * @param[in]  right  Subtrahend.
 * @param[out] result Pointer to store the difference.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *result contains the difference.
 * @post On any error return, *result is unchanged.
 * @req{BUF_002}
 */
si32_error_t si32_buf_size_sub_checked_f(const si32_size_t left, const si32_size_t right, si32_size_t* const result);

/**
 * @brief Multiply two ABI-width size values with overflow detection.
 *
 * Computes left * right via widening multiplication; returns
 * SI32_ERROR_OVERFLOW if the product exceeds si32_size_t range.
 *
 * @param[in]  left   First factor.
 * @param[in]  right  Second factor.
 * @param[out] result Pointer to store the product.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *result contains the product.
 * @post On any error return, *result is unchanged.
 * @req{BUF_003}
 */
si32_error_t si32_buf_size_mul_checked_f(const si32_size_t left, const si32_size_t right, si32_size_t* const result);

/**
 * @brief Align a size value upward to the next positive alignment multiple.
 *
 * Rounds value up to the smallest multiple of alignment that is >= value.
 * Returns SI32_ERROR_OVERFLOW if the aligned value overflows.
 *
 * @param[in]  value      Value to align.
 * @param[in]  alignment  Alignment step; if alignment <= 0, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result     Pointer to store the aligned value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the aligned value.
 * @post On any error return, *result is unchanged.
 * @req{BUF_004}
 */
si32_error_t si32_buf_size_align_up_f(const si32_size_t value, const si32_size_t alignment, si32_size_t* const result);

/**
 * @brief Align a size value downward to the previous positive alignment multiple.
 *
 * Rounds value down to the largest multiple of alignment that is <= value
 * (value - value % alignment).
 *
 * @param[in]  value      Value to align.
 * @param[in]  alignment  Alignment step; if alignment <= 0, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result     Pointer to store the aligned value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the aligned value.
 * @post On any error return, *result is unchanged.
 * @req{BUF_001}
 */
si32_error_t si32_buf_size_align_down_f(const si32_size_t value, const si32_size_t alignment,
                                        si32_size_t* const result);

/**
 * @brief Check whether a span [offset, offset + span) fits inside a buffer.
 *
 * Returns SI32_TRUE when offset >= 0, span >= 0, and
 * offset + span <= buffer_size (with overflow check).
 *
 * @param[in] buffer_size Total available buffer size.
 * @param[in] offset      Starting offset into the buffer.
 * @param[in] span        Span length to validate.
 * @return SI32_TRUE if the span fits entirely inside the buffer, SI32_FALSE otherwise.
 * @req{BUF_001}
 */
SI32_ATTR_CONST si32_bool_t si32_buf_span_fits_f(const si32_size_t buffer_size, const si32_size_t offset,
                                                 const si32_size_t span);

/**
 * @brief Compute remaining capacity from an offset to the end of a buffer.
 *
 * Returns buffer_size - offset if offset <= buffer_size; otherwise
 * returns SI32_ERROR_OUT_OF_RANGE.
 *
 * @param[in]  buffer_size Total available buffer size.
 * @param[in]  offset      Current offset into the buffer; if offset > buffer_size, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result      Pointer to store the remaining capacity; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the remaining capacity.
 * @post On any error return, *result is unchanged.
 * @req{BUF_001}
 */
si32_error_t si32_buf_remaining_f(const si32_size_t buffer_size, const si32_size_t offset, si32_size_t* const result);

/**
 * @brief Check whether a sub-slice fits within a parent span inside a buffer.
 *
 * Validates that [sub_offset, sub_offset + sub_span) lies entirely
 * within [parent_offset, parent_offset + parent_span) and that the
 * parent span itself fits within buffer_size.
 *
 * @param[in] buffer_size   Total available buffer size.
 * @param[in] offset        Starting offset of the parent span.
 * @param[in] span          Size of the parent span.
 * @param[in] slice_offset  Offset of the slice relative to the parent span.
 * @param[in] slice_size    Size of the requested slice.
 * @return SI32_TRUE if the slice lies completely within the parent span and buffer.
 * @req{BUF_001}
 */
SI32_ATTR_CONST si32_bool_t si32_buf_slice_f(const si32_size_t buffer_size, const si32_size_t offset,
                                             const si32_size_t span, const si32_size_t slice_offset,
                                             const si32_size_t slice_size);

/**
 * @brief Advance an offset by a delta and validate the result against a buffer size.
 *
 * Computes offset + delta; returns SI32_ERROR_OVERFLOW if the addition
 * wraps, or SI32_ERROR_OUT_OF_RANGE if the result exceeds buffer_size.
 *
 * @param[in]  offset      Starting offset into the buffer.
 * @param[in]  delta       Distance to advance.
 * @param[in]  buffer_size Total available buffer size; if (offset + delta) > buffer_size, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result      Pointer to store the advanced offset; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the advanced offset.
 * @post On any error return, *result is unchanged.
 * @req{BUF_001}
 */
si32_error_t si32_buf_advance_f(const si32_size_t offset, const si32_size_t delta, const si32_size_t buffer_size,
                                si32_size_t* const result);

/**
 * @brief Compute base_offset + index * stride with overflow detection.
 *
 * Multiplies index by stride and adds base_offset; returns
 * SI32_ERROR_OVERFLOW if any intermediate computation overflows.
 *
 * @param[in]  index       Element index.
 * @param[in]  stride      Distance between adjacent elements.
 * @param[in]  base_offset Starting offset.
 * @param[out] result      Pointer to store the computed offset; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the computed offset.
 * @post On any error return, *result is unchanged.
 * @req{BUF_001}
 */
si32_error_t si32_buf_stride_offset_f(const si32_size_t index, const si32_size_t stride, const si32_size_t base_offset,
                                      si32_size_t* const result);

/**
 * @brief Advance a ring-buffer index by a delta modulo capacity.
 *
 * Computes (index + delta) % capacity.
 *
 * @param[in]  index     Current ring index.
 * @param[in]  delta     Advance distance.
 * @param[in]  capacity  Ring capacity; if capacity <= 0, returns SI32_ERROR_INVALID_ARGUMENT; if index >= capacity, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result    Pointer to store the wrapped ring index; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the wrapped ring index.
 * @post On any error return, *result is unchanged.
 * @req{BUF_001}
 */
si32_error_t si32_buf_ring_index_advance_f(const si32_size_t index, const si32_size_t delta, const si32_size_t capacity,
                                           si32_size_t* const result);

/**
 * @brief Compute the forward modular distance from one ring index to another.
 *
 * Computes (to_index - from_index + capacity) % capacity.
 *
 * @param[in]  from_index Starting ring index.
 * @param[in]  to_index   Destination ring index.
 * @param[in]  capacity   Ring capacity; if capacity <= 0, returns SI32_ERROR_INVALID_ARGUMENT; if from_index or to_index >= capacity, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result     Pointer to store the forward modular distance; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the forward modular distance.
 * @post On any error return, *result is unchanged.
 * @req{BUF_001}
 */
si32_error_t si32_buf_ring_distance_f(const si32_size_t from_index, const si32_size_t to_index,
                                      const si32_size_t capacity, si32_size_t* const result);

/**
 * @brief Check whether a copy span fits in both source and destination windows.
 *
 * Validates that [src_off, src_off + count) fits in src_size and
 * [dst_off, dst_off + count) fits in dst_size.
 *
 * @param[in] dst_size   Destination buffer size.
 * @param[in] dst_offset Destination start offset.
 * @param[in] src_size   Source buffer size.
 * @param[in] src_offset Source start offset.
 * @param[in] count      Number of units to copy.
 * @return SI32_TRUE if the copy span fits both buffers, SI32_FALSE otherwise.
 * @req{BUF_001}
 */
SI32_ATTR_CONST si32_bool_t si32_buf_copy_span_fits_f(const si32_size_t dst_size, const si32_size_t dst_offset,
                                                      const si32_size_t src_size, const si32_size_t src_offset,
                                                      const si32_size_t count);

/**
 * @brief Count how many fixed-size sliding windows fit into a buffer.
 *
 * Computes 1 + (total_size - window_size) / step when total_size >= window_size,
 * otherwise 0.
 *
 * @param[in]  total_size  Total span available.
 * @param[in]  window_size Size of each window; if window_size <= 0, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[in]  step        Distance between consecutive window starts; if step <= 0, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result      Pointer to store the number of windows that fit; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the number of windows.
 * @post On any error return, *result is unchanged.
 * @req{BUF_001}
 */
si32_error_t si32_buf_window_count_f(const si32_size_t total_size, const si32_size_t window_size,
                                     const si32_size_t step, si32_size_t* const result);

/**
 * @brief Test whether two byte ranges in a flat address space overlap.
 *
 * Returns SI32_TRUE if the ranges [base_a, base_a + size_a) and
 * [base_b, base_b + size_b) have any byte in common.
 *
 * Used to verify that DMA descriptors, stack allocations, and overlay
 * regions do not silently overlap -- a mandatory check in DO-178C DAL A
 * and ISO 26262 ASIL D memory layout analysis.
 *
 * @param[in] base_a  Start offset of region A.
 * @param[in] size_a  Byte length of region A (must be > 0).
 * @param[in] base_b  Start offset of region B.
 * @param[in] size_b  Byte length of region B (must be > 0).
 * @return SI32_TRUE if the regions overlap.
 * @req{BUF_001}
 */
SI32_ATTR_CONST si32_bool_t si32_buf_regions_overlap_f(const si32_size_t base_a, const si32_size_t size_a,
                                                       const si32_size_t base_b, const si32_size_t size_b);

/**
 * @brief Compute the flat offset for a 2-D row-major array element, with bounds check.
 *
 * result = row * cols + col
 *
 * Returns SI32_ERROR_OUT_OF_RANGE if (row >= rows) or (col >= cols).
 * Prevents out-of-bounds access in sensor arrays, image buffers, and
 * lookup tables that are laid out as flat 1-D arrays.
 *
 * @param[in]  row     Row index (0-based); if row >= rows, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  col     Column index (0-based); if col >= cols, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  rows    Number of rows; if rows <= 0, returns SI32_ERROR_DOMAIN.
 * @param[in]  cols    Number of columns; if cols <= 0, returns SI32_ERROR_DOMAIN.
 * @param[out] result  Pointer to store the flat element offset; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN
 *         (rows <= 0 or cols <= 0), SI32_ERROR_OUT_OF_RANGE (row >= rows or col >= cols),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the flat element offset.
 * @post On any error return, *result is unchanged.
 * @req{BUF_001}
 */
si32_error_t si32_buf_2d_offset_f(const si32_t row, const si32_t col, const si32_t rows, const si32_t cols,
                                  si32_t* const result);

/**
 * @brief Update a high-water-mark (maximum occupancy ever seen).
 *
 * Sets @p hwm to max(@p hwm, @p current).  Used to track peak ring-buffer
 * fill, stack usage, or heap occupancy across a mission.
 *
 * @param[in,out] hwm      Pointer to the high-water-mark value.
 * @param[in]     current  Current occupancy sample.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *hwm contains max(*hwm, current).
 * @post On any error return, *hwm is unchanged.
 * @req{BUF_001}
 */
si32_error_t si32_buf_hwm_update_f(si32_t* const hwm, const si32_t current);

/**
 * @brief Update a low-water-mark (minimum free space ever seen).
 *
 * Sets @p lwm to min(@p lwm, @p current).  Used to detect how close
 * a buffer came to exhaustion at its worst point.
 *
 * @param[in,out] lwm      Pointer to the low-water-mark value.
 * @param[in]     current  Current free-space sample.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *lwm contains min(*lwm, current).
 * @post On any error return, *lwm is unchanged.
 * @req{BUF_001}
 */
si32_error_t si32_buf_lwm_update_f(si32_t* const lwm, const si32_t current);

/**
 * @brief Compute the number of complete blocks in a byte count.
 *
 * result = byte_count / block_size  (integer division, rounded down)
 *
 * Also provides the remainder (trailing partial block byte count).
 *
 * @param[in]  byte_count   Total byte count (must be >= 0).
 * @param[in]  block_size   Block size in bytes (must be > 0).
 * @param[out] blocks       Pointer to store the number of complete blocks; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[out] remainder    Pointer to store the remainder in bytes; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN
 *         (block_size <= 0), or SI32_ERROR_OVERFLOW.
 * @post On success, *blocks and *remainder contain valid results.
 * @post On any error return, *blocks and *remainder are unchanged.
 * @req{BUF_001}
 */
si32_error_t si32_buf_block_count_f(const si32_size_t byte_count, const si32_size_t block_size, si32_t* const blocks,
                                    si32_t* const remainder);

/** @} */

#endif /* SI32_BUFFER_H */
